#include <iostream>
#include <cstdint>
#include <vector>
#include <chrono>
#include <thread>


enum struct ObjectType {
    None,   // Basically air
    Sand,   // O, Standard falling object
    Water,  // ~, Sand but faster and more dense
    Lava,   // =, Water but slower (slower than sand)
    Stone,  // @, The man who can't be moved, water + lava
    Wood,   // %, Stone but flammable by lava
};


const char Y_SYMBOL = '-';
const char X_SYMBOL = '|';


struct Grid;


struct Object {
    ObjectType type;
    uint32_t speed; // Steps needed for this Object to move.
    char symbol;

    std::vector<std::pair<ObjectType, ObjectType>> reactions;

    // Incremented every Grid step,
    // needs to be (>= speed) for this Object to move.
    uint32_t currentStep = 1;

    Object(
        ObjectType _type = ObjectType::None,
        uint32_t _speed = 0,
        char _symbol = ' '
    ) :
        type(_type), speed(_speed), symbol(_symbol) {};

    virtual ~Object() = default;

    // Moves the object;
    // returns its new index position if valid, -1 if not.
    virtual int32_t canMove(Grid* grid, uint32_t index);

    // Checks to see if this object has a reaction with the object 'obj';
    // returns a new object of the derived type if valid.
    virtual Object* hasReaction(Grid* grid, Object* obj);
};


struct SandObject : Object {
    SandObject() : Object(ObjectType::Sand, 2, 'O') {};
};


struct WaterObject : Object {
    WaterObject() : Object(ObjectType::Water, 1, '~') {};
};


struct LavaObject : Object {
    LavaObject() : Object(ObjectType::Lava, 3, '=') {};
};


struct StoneObject : Object {
    StoneObject() : Object(ObjectType::Stone, 0, '@') {};
};


struct WoodObject : Object {
    WoodObject() : Object(ObjectType::Wood, 0, '%') {};
};


struct Grid {
    uint32_t width;
    uint32_t height;
    int32_t gravity;
    std::vector<Object*> objects;

    Grid(uint32_t _width = 10, uint32_t _height = 5) :
        width(_width), height(_height), objects(_width * _height) {
            for (uint32_t i = 0; i < objects.size(); i++) {
                objects[i] = new Object();
            }
        };

    // Check if the input x and y position is a valid position in this grid.
    bool insideBounds(uint32_t x, uint32_t y) const {
        return ((0 <= x) && (x < width) && (0 <= y) && (y < height));
    }

    // Check if the input x and y position has an Object with type not None.
    bool isObject(int32_t index) const {
        if ((0 < index) && (objects.size() < index)) {
            std::cerr << "!!! isObject index out of bounds" << "!!!" << std::endl;
            return false;
        }
        return (*objects[index]).type != ObjectType::None;
    }

    // Changes the object in position (x, y).
    void setObject(Object* obj, uint32_t x, uint32_t y) {
        if (!insideBounds(x, y)) {
            std::cerr << "!!! setObject coordinates out of bounds. !!!" << std::endl;
            std::cerr << "!!! x: " << x << ", y: " << y << " !!!" << std::endl;
            return;
        }

        uint32_t index = y * width + x;

        // Replace pointer
        delete objects[index];
        objects[index] = obj;
    }

    // Draws the entire grid.
    std::string draw() const {
        std::string grid;

        for (int32_t y = -1; y < static_cast<int32_t>(height) + 1; y++) {
            for (int32_t x = -1; x < static_cast<int32_t>(width) + 1; x++) {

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

                if ((*obj).type == ObjectType::None) {
                    continue;
                }

                int32_t newPos = (*obj).canMove(this, index);

                //std::cout << index << '\t' << newPos << std::endl;

                // Move if valid new position
                if (newPos != -1) {

                    Object* reaction = obj->hasReaction(this, objects[newPos]);

                    if (reaction != nullptr) {
                        delete obj;
                        delete objects[newPos];
                        objects[newPos] = reaction;
                        return;
                    }

                    uint32_t newX = newPos / width;

                    // newPos is occupied,
                    // try to move to the left or right of newPos
                    if (isObject(newPos)) {
                        uint32_t leftPos = newPos - 1;
                        uint32_t rightPos = newPos + 1;
                        uint32_t leftX = leftPos / width;
                        uint32_t rightX = rightPos / width;

                        // Only move if empty and same x level
                        if (!isObject(leftPos) && (leftX == newX)) {
                            delete objects[leftPos];
                            objects[leftPos] = obj;
                            objects[index] = new Object();
                        } else if (!isObject(rightPos) && (rightX == newX)) {
                            delete objects[rightPos];
                            objects[rightPos] = obj;
                            objects[index] = new Object();
                        }

                    // newPos is not occupied
                    } else {
                        delete objects[newPos];
                        objects[newPos] = obj;
                        objects[index] = new Object();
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
        uint32_t x = index / grid->width;
        uint32_t y = index % grid->height;
        return grid->insideBounds(x, y) ? index : -1;

    } else {
        currentStep++;
        return -1;
    }    
}

Object* Object::hasReaction(Grid* grid, Object* obj) {
    for (std::pair reaction : reactions) {
        ObjectType type = reaction.first;

        if (type == obj->type) {
            return new Object(); // to do: create function that do polymorphism or something
        }
    }

    return nullptr;
}


int main() {

    Grid* grid = new Grid(15, 15);

    grid->setObject(new SandObject(), 0, 0);
    grid->setObject(new WaterObject(), 1, 1);
    grid->setObject(new LavaObject(), 4, 3);
    grid->setObject(new StoneObject(), 0, 5);
    grid->setObject(new StoneObject(), 1, 10);

    std::cout << "Init: ";
    std::cout << grid->draw();

    uint32_t iterations = 50;
    for (uint32_t i = 0; i < iterations; i++) {
        std::cout << "Step #" << i + 1;
        std::cout << grid->draw();

        grid->step(1);

        // Wait
        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        // "Clear" terminal
        std::cout << "\033[2J\033[1;1H";
        std::cout.flush();
    }

    delete grid;
    return 0;
}
