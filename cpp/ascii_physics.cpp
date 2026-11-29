#include <iostream>
#include <cstdint>
#include <vector>


enum class ObjectType {
    None,   // Basically air
    Sand,   // O, Standard falling object
    Water,  // ~, Sand but faster and more dense
    Lava,   // =, Water but slower (slower than sand)
    Stone,  // @, The man who can't be moved, water + lava
    Wood,   // %, Stone but flammable by lava
};


const uint16_t GRID_Y = 5; // Height
const uint16_t GRID_X = 10; // Width

const int16_t GRAVITY = 1;  // Default character descent per second, maybe

const char Y_SYMBOL = '-';
const char X_SYMBOL = '|';


bool insideBounds(uint16_t x, uint16_t y) {
    return (
        (0 <= x) && (x <= GRID_X) && (0 <= y) && (y <= GRID_Y) 
            ||
        ((y * GRID_X + x) <= (GRID_Y * GRID_X))
    );
}


struct Object {
    ObjectType type;
    uint16_t speed;
    char symbol;

    Object(
        ObjectType _type = ObjectType::None, 
        uint16_t _speed = 0,
        char _symbol = ' '
    ) :
        type(_type), 
        speed(_speed),
        symbol(_symbol) {};
};


struct DynamicObject : Object {
    DynamicObject(ObjectType _type, uint16_t _speed, char _symbol) :
        Object(_type, _speed, _symbol) {};

    // Moves the object;
    // returns its new index position if valid, -1 if not.
    virtual int16_t move(uint16_t index) {};
};


struct StaticObject : Object {
    StaticObject(ObjectType _type, char _symbol) :
        Object(_type, 0, _symbol) {};
};


struct SandObject : DynamicObject {
    SandObject() : DynamicObject(ObjectType::Sand, 2, 'O') {};

    int16_t move(uint16_t index) override {
        index += GRID_X;
        uint16_t x = index / GRID_X;
        uint16_t y = index % GRID_Y;

        return insideBounds(x, y) ? index : -1;     
    }
};

struct WaterObject : DynamicObject {
    WaterObject() : DynamicObject(ObjectType::Water, 3, '~') {};

    int16_t move(uint16_t index) override {

    }
};

struct LavaObject : DynamicObject {
    LavaObject() : DynamicObject(ObjectType::Lava, 1, '=') {};

    int16_t move(uint16_t index) override {

    }
};

struct StoneObject : StaticObject {
    StoneObject() : StaticObject(ObjectType::Stone, '@') {};
};

struct WoodObject : StaticObject {
    WoodObject() : StaticObject(ObjectType::Wood, '%') {};
};


std::vector<Object*> objects(GRID_Y * GRID_X);


std::string drawGrid() {
    std::string world;

    for (int16_t y = -1; y < GRID_Y + 1; y++) {
        for (int16_t x = -1; x < GRID_X + 1; x++) {

            // Top and bottom borders
            if (y == -1 || y == GRID_Y) {
                if (x == GRID_X) {
                    world += Y_SYMBOL;
                    world += '\n';
                } else {
                    world += Y_SYMBOL;
                }
                continue;

            // Left borders
            } else if (x == -1) {
                world += X_SYMBOL;
                continue;

            // Right borders
            } else if (x == GRID_X) {
                world += X_SYMBOL;
                world += '\n';
                continue;
            }

            uint16_t index = y * GRID_X + x;

            Object& obj = *objects[index];
            world += obj.symbol;

        } // width (x) loop
    } // height (y) loop

    return world;
}


void setObject(Object* obj, uint16_t x, uint16_t y) {
    if (!insideBounds(x, y)) {
        std::cout << "!!! setObject coordinates out of bounds. !!!" << '\n';
        std::cout << "!!! x: " << x << ", y: " << y;
        std::cout << ", calculated index: " << (y * GRID_X + x) << " !!!\n";
        return;
    }

    uint16_t index = y * GRID_X + x;
    objects[index] = obj;
}


int main() {

    setObject(&SandObject(), 0, 0);
    setObject(&SandObject(), 0, 3);

    std::cout << drawGrid();

    // Move objects
    uint16_t iterations = 2;
    for (uint16_t i = 0; i < iterations; i++) {
        for (uint16_t index = 0; index < (GRID_Y * GRID_X); index++) {
            if (DynamicObject* d_obj = dynamic_cast<DynamicObject*>(&objects[index])) {
                DynamicObject& obj = *d_obj;
                int16_t move = obj.move(index);
                if (move != -1) {
                    
                }
            }
        }
    }

    return 0;
}
