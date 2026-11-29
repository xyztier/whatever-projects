#include <iostream>
#include <cstdint>
#include <vector>


using std::vector;


enum class ObjectType {
    None,   // Basically air
    Sand,   // O, Standard falling object
    Water,  // ~, Sand but faster and more dense
    Lava,   // =, Water but slower (slower than sand)
    Stone,  // @, The man who can't be moved, water + lava
    Wood,   // %, Stone but flammable by lava
};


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

struct SandObject : Object {
    SandObject() : Object(ObjectType::Sand, 2, 'O') {};
};

struct WaterObject : Object {
    WaterObject() : Object(ObjectType::Water, 3, '~') {};
};

struct LavaObject : Object {
    LavaObject() : Object(ObjectType::Lava, 1, '=') {};
};

struct StoneObject : Object {
    StoneObject() : Object(ObjectType::Stone, 0, '@') {};
};

struct WoodObject : Object {
    WoodObject() : Object(ObjectType::Wood, 0, '%') {};
};


const uint16_t GRID_Y = 5; // Height
const uint16_t GRID_X = 10; // Width

const int16_t GRAVITY = 1;  // Characters per second, maybe

const char Y_SYMBOL = '-';
const char X_SYMBOL = '|';


vector<Object> objects(GRID_Y * GRID_X);


// Exclusive of GRID_Y and GRID_X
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

            Object obj = objects[index];
            world += obj.symbol;

        } // width (x) loop
    } // height (y) loop

    return world;
}


void setObject(Object obj, uint16_t x, uint16_t y) {
    if (x < 0 || x > GRID_X || y < 0 || y > GRID_Y) {
        std::cout << "setObject coordinates out of bounds.";
        return;
    }

    uint16_t index = y * GRID_X + x;
    objects[index] = obj;
}


int main() {

    std::cout << drawGrid();

    return 0;
}
