#include <iostream>
#include <cstdint>
#include <vector>
#include <chrono>
#include <thread>


using namespace std;


enum struct ObjectType {
    None,   // Basically air
    Sand,   // O, Standard falling object
    Water,  // ~, Sand but faster and lighter
    Lava,   // =, Water but slower (slower than sand)
    Stone,  // @, The man who can't be moved, water + lava
    Wood,   // %, Stone but flammable by lava
};


typedef pair<ObjectType, ObjectType> objPair;
typedef vector<objPair> objMap;


const char Y_SYMBOL = '-';
const char X_SYMBOL = '|';


struct Grid;


struct Object {
    ObjectType type;
    uint32_t speed; // Steps needed for this Object to move.
    char symbol;
    uint32_t weight; // Heavier = prioritized down (???)

    objMap reactions;

    // Incremented every Grid step,
    // needs to be (>= speed) for this Object to move.
    uint32_t currentStep = 1;

    Object(
        ObjectType _type = ObjectType::None,
        uint32_t _speed = 0,
        char _symbol = ' ',
        uint32_t _weight = 0,
        objMap _reactions = objMap()
    ) :
        type(_type), speed(_speed), symbol(_symbol), weight(_weight), reactions(_reactions) {};

    virtual ~Object() = default;

    // Moves the object;
    // returns its new index position if valid, -1 if not.
    virtual int32_t canMove(Grid* grid, uint32_t index);

    // Checks to see if this object has a reaction with the object 'obj';
    // returns a new pointer to object of the derived type if valid.
    virtual Object* hasReaction(Grid* grid, Object* obj);

    // Returns a pointer to derived object of type 'type'.
    Object* createFromType(ObjectType type);
};

struct SandObject : Object {
    SandObject() :
        Object(ObjectType::Sand, 2, 'O', 2,
            objMap {
                objPair { ObjectType::Lava, ObjectType::None },
            }
        ) {};
};

struct WaterObject : Object {
    WaterObject() :
        Object(ObjectType::Water, 1, '~', 1,
            objMap {
                objPair { ObjectType::Lava, ObjectType::Stone },
            }
        ) {};
};

struct LavaObject : Object {
    LavaObject() :
        Object(ObjectType::Lava, 3, '=', 1,
            objMap {
                objPair { ObjectType::Water, ObjectType::Stone },
                objPair { ObjectType::Wood, ObjectType::None },
                objPair { ObjectType::Sand, ObjectType::None },
            }
        ) {};
};

struct StoneObject : Object {
    StoneObject() :
        Object(ObjectType::Stone, 0, '@', 100) {};
};

struct WoodObject : Object {
    WoodObject() :
        Object(ObjectType::Wood, 0, '%', 100) {};
};


struct Grid {
    int32_t width;
    int32_t height;
    int32_t gravity;
    vector<Object*> objects;

    Grid(int32_t _width = 10, int32_t _height = 5) :
        width(_width), height(_height) {
            if (_width <= 0 || _height <= 0) {
                cerr << "!!! Your Grid's input width and height are invalid !!!" << endl;
                return;
            }

            objects.resize(_width * _height);
            for (uint32_t i = 0; i < objects.size(); i++) {
                objects[i] = new Object();
            }
    };

    // Check if the input x and y position is a valid position in this Grid.
    bool insideBounds(uint32_t index) const {
        return index < objects.size();
    }

    // Check if the input x and y position has an Object with type not None.
    bool isObject(uint32_t index) const {
        if (0 < index && objects.size() < index) {
            cerr << "!!! isObject index out of bounds" << "!!!" << endl;
            return false;
        }
        return objects[index]->type != ObjectType::None;
    }

    void resize(int32_t _width, int32_t _height) {
        if (_width <= 0 || _height <= 0) {
            cerr << "!!! Your Grid's input width and height are invalid !!!" << endl;
            return;
        }

        uint32_t newSize = _width * _height;
        uint32_t prevSize = objects.size();

        // Delete all objects beyond the new size
        if (newSize < prevSize) {
            for (uint32_t index = 0; index < objects.size(); index++) {
                Object* obj = objects[index];
                uint32_t x = index / _width;
                uint32_t y = index % _height;

                if (x >= _width || y >= _height) {
                    delete obj;
                    objects[index] = nullptr;
                }
            }
        }

        width = _width;
        height = _height;
        objects.resize(newSize);

        // Fill new indices with new object pointers
        if (newSize > prevSize) {
            for (uint32_t index = prevSize - 1; index < newSize; index++) {
                objects[index] = new Object;
            }
        }
    }

    // Changes the object in position (x, y).
    void setObject(Object* obj, uint32_t x, uint32_t y) {
        if (!insideBounds(y * width + x)) {
            cerr << "!!! setObject coordinates out of bounds. !!!" << endl;
            cerr << "!!! x: " << x << ", y: " << y << " !!!" << endl;
            return;
        }

        uint32_t index = y * width + x;

        // Replace pointer
        delete objects[index];
        objects[index] = obj;
    }

    // Draws the entire grid.
    string draw() const {
        string grid;

        for (int32_t y = -1; y < height + 1; y++) {
            for (int32_t x = -1; x < width + 1; x++) {

                // Top and bottom borders
                if (y == -1 || y == height) {
                    if (x == -1 && y != height) {
                        grid += '\n';
                        grid += Y_SYMBOL;
                    } else if (x == width) {
                        grid += Y_SYMBOL;
                        grid += '\n';
                    } else {
                        grid += Y_SYMBOL;
                    }
                    continue;

                // Left borders
                } else if (x == -1) {
                    grid += X_SYMBOL;
                    continue;

                // Right borders
                } else if (x == width) {
                    grid += X_SYMBOL;
                    grid += '\n';
                    continue;
                }

                uint32_t index = y * width + x;
            
                Object* obj = objects[index];
                grid += obj->symbol;

            } // width (x) loop
        } // height (y) loop

        return grid;
    }

    // Simulate the physics for `iterations` steps.
    void step(uint32_t iterations) {
        for (uint32_t i = 0; i < iterations; i++) {
            for (int32_t index = objects.size() - 1; index >= 0; index--) {

                Object* obj = objects[index];

                if ((obj == nullptr) || (obj->type == ObjectType::None)) {
                    continue;
                }

                int32_t newPos = obj->canMove(this, index);

                // Move if valid new position
                if (newPos != -1) {

                    //cout << index << "\t->\t" << newPos << endl;

                    Object* reaction = obj->hasReaction(this, objects[newPos]);

                    // If valid reaction,
                    // delete both objects and place the new reaction object
                    if (reaction != nullptr) {
                        delete obj;
                        delete objects[newPos];
                        objects[newPos] = reaction;
                        objects[index] = new Object();
                    }

                    // If newPos is occupied,
                    // try to:
                    // - swap places if current object is heavier
                    // - move to the left or right of newPos if not heavier
                    else if (isObject(newPos)) {

                        // Swap if heavier, weight or something
                        if (obj->weight > objects[newPos]->weight) {
                            objects[index] = objects[newPos];
                            objects[newPos] = obj;
                            continue;
                        }

                        uint32_t newX = newPos / width;
                        uint32_t leftPos = newPos - 1;
                        uint32_t rightPos = newPos + 1;
                        uint32_t leftX = leftPos / width;
                        uint32_t rightX = rightPos / width;

                        // Only move if empty and same x level
                        if (!isObject(leftPos) && (leftX == newX)) {
                            delete objects[leftPos];
                            objects[leftPos] = obj;
                            objects[index] = new Object();
                        } else if (!isObject(rightPos) && rightX == newX) {
                            delete objects[rightPos];
                            objects[rightPos] = obj;
                            objects[index] = new Object();
                        }
                    }

                    // newPos is not occupied
                    else if (!isObject(newPos)) {
                        delete objects[newPos];
                        objects[newPos] = obj;
                        objects[index] = new Object();
                    }

                    else {
                        cerr << "Dawg I don't even know how you got here" << endl;
                    }
                }
            }
        }
    }

    ~Grid() {
        for (Object* obj : objects) {
            delete obj;
        }
    }
};


int32_t Object::canMove(Grid* grid, uint32_t index) {
    if (speed <= 0) {
        return -1;
    }

    if (currentStep >= speed) {
        currentStep = 1;
        index += grid->width;
        return grid->insideBounds(index) ? index : -1;

    } else {
        currentStep++;
        return -1;
    }    
}

Object* Object::hasReaction(Grid* grid, Object* obj) {
    if (reactions.empty()) {
        return nullptr;
    }

    for (pair p : reactions) {
        ObjectType type = p.first;
        ObjectType reaction = p.second;

        if (type == obj->type) {
            return Object::createFromType(reaction);
        }
    }

    return nullptr;
}

Object* Object::createFromType(ObjectType type) {
    switch (type) {
        case ObjectType::None : return new Object();
        case ObjectType::Sand : return new SandObject();
        case ObjectType::Water : return new WaterObject();
        case ObjectType::Lava : return new LavaObject();
        case ObjectType::Stone : return new StoneObject();
        case ObjectType::Wood : return new WoodObject();            
    }

   cerr << "!!! createFromType received an invalid type !!!" << endl;
    return nullptr;
}


void drawGrid(Grid* grid) {
    // "Clear" terminal
    cout << "\033[2J\033[1;1H";
    cout.flush();

    cout << grid->draw();
    cout << "Width: " << grid->width << endl;
    cout << "Height: " << grid->height << endl << endl;
}


void gridAddObject(Grid* grid) {
    drawGrid(grid);

    cout << "===== ADD OBJECT =====" << endl;
    cout << "1 - Sand" << endl;
    cout << "2 - Water" << endl;
    cout << "3 - Lava" << endl;
    cout << "4 - Stone" << endl;
    cout << "5 - Wood" << endl;
    cout << "0 - Exit" << endl << endl;

    cout << "Choice: ";

    uint16_t option;
    cin >> option;

    if (option == 0) {
        return;
    }

    cout << endl << "Where? (x, y): ";

    uint32_t x;
    uint32_t y;
    cin >> x;
    cin >> y;

    switch (option) {
        case 0: return;
        case 1:
            grid->setObject(new SandObject, x, y);
            break;
        case 2:
            grid->setObject(new WaterObject, x, y);
            break;
        case 3:
            grid->setObject(new LavaObject, x, y);
            break;
        case 4:
            grid->setObject(new StoneObject, x, y);
            break;
        case 5:
            grid->setObject(new WoodObject, x, y);
            break;

        default:
            cerr << "!!! ADD OBJECT invalid choice !!!" << endl;
            break;
    }
}


void gridSimulate(Grid* grid) {
    drawGrid(grid);

    cout << "===== SIMULATE PHYSICS =====" << endl;
    cout << "How many steps? ";

    uint32_t steps;
    cin >> steps;

    if (steps == 0) {
        return;
    }

    cout << "Do you want to see the simulation? Y/y = watch, N/n = skip: ";

    char shouldDraw;
    cin >> shouldDraw;

    if (tolower(shouldDraw) == 'y') {
        cout << "Interval between each step? (milliseconds): ";

        uint32_t interval;
        cin >> interval;

        for (uint16_t i; i < steps; i++) {
            grid->step(1);
            cout << "Step #" << i + 1;
            cout << grid->draw() << endl;
            this_thread::sleep_for(chrono::milliseconds(interval));
        }
    }
    
    else if (tolower(shouldDraw) == 'n') {
        grid->step(steps);
    }

    else {
        cerr << "!!! SIMULATE PHYSICS invalid option of something !!!" << endl;
    }
}


void gridResize(Grid* grid) {
    drawGrid(grid);

    cout << "===== GRID RESIZE ===== " << endl;
    cout << "What's the new width and height? (x, y): ";

    uint32_t newWidth;
    uint32_t newHeight;
    cin >> newWidth;
    cin >> newHeight;

    if (grid->width == newWidth && grid->height == newHeight) {
        return;
    }

    grid->resize(newWidth, newHeight);
}


int main() {

    Grid* grid = new Grid();

    while (true) {
        bool shouldExit = false;

        drawGrid(grid);

        // Options prompt
        cout << "===== OPTIONS =====" << endl;
        cout << "1 - Add object" << endl;
        cout << "2 - Step/simulate" << endl;
        cout << "3 - Resize" << endl;
        cout << "0 - Exit" << endl;

        cout << endl << "Choice: ";

        uint16_t option;
        cin >> option;

        switch (option) {
            case 0:
                shouldExit = true;
                break;
            case 1:
                gridAddObject(grid);
                break;
            case 2:
                gridSimulate(grid);
                break;
            case 3:
                gridResize(grid);
                break;

            default:
                cerr << "!!! OPTIONS invalid choice !!!" << endl;
                break;
        }

        if (shouldExit) {
            break;
        }
    }

    delete grid;
    return 0;
}