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


const char Y_SYMBOL = '-';
const char X_SYMBOL = '|';


struct Grid;


struct Object {
    ObjectType type;
    uint16_t speed;
    char symbol;

    Object(
        ObjectType _type = ObjectType::None, 
        uint16_t _speed = 0,
        char _symbol = ' '
    ) :
        type(_type), speed(_speed), symbol(_symbol) {};

    // Moves the object;
    // returns its new index position if valid, -1 if not.
    virtual int16_t move(Grid* grid, uint16_t index) const;
};


struct SandObject : Object {
    SandObject() : Object(ObjectType::Sand, 2, 'O') {};

    int16_t move(Grid* grid, uint16_t index) const override;
};


struct WaterObject : Object {
    WaterObject() : Object(ObjectType::Water, 3, '~') {};

    int16_t move(Grid* grid, uint16_t index) const override;
};


struct LavaObject : Object {
    LavaObject() : Object(ObjectType::Lava, 1, '=') {};

    int16_t move(Grid* grid, uint16_t index) const override;
};


struct StoneObject : Object {
    StoneObject() : Object(ObjectType::Stone, 0, '@') {};
};


struct WoodObject : Object {
    WoodObject() : Object(ObjectType::Wood, 0, '%') {};
};


struct Grid {
    uint16_t height;
    uint16_t width;
    int16_t gravity;
    std::vector<Object*> objects;

    Grid(uint16_t _height = 5, uint16_t _width = 10) :
        height(_height), width(_width), objects(_height * _width, new Object()) {};

    // Check if the input x and y position
    // is a valid coordinate of this grid.
    bool insideBounds(uint16_t x, uint16_t y) const {
        return ((0 <= x) && (x <= width) && (0 <= y) && (y <= height));
    }

    // Changes the object in (x, y).
    void setObject(Object* obj, uint16_t x, uint16_t y) {
        if (!insideBounds(x, y)) {
            std::cout << "!!! setObject coordinates out of bounds. !!!" << '\n';
            std::cout << "!!! x: " << x << ", y: " << y << " !!!";
            return;
        }

        uint16_t index = y * width + x;
        objects[index] = obj;
    }

    // Draws the entire grid.
    std::string draw() const {
        std::string grid;

        for (int16_t y = -1; y < height + 1; y++) {
            for (int16_t x = -1; x < width + 1; x++) {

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

                uint16_t index = y * width + x;
            
                Object& obj = *objects[index];
                grid += obj.symbol;

            } // width (x) loop
        } // height (y) loop

        return grid;
    };
};


int16_t Object::move(Grid* grid, uint16_t index) const {
    index += grid->width;
    uint16_t x = index / grid->width;
    uint16_t y = index % grid->height;

    return grid->insideBounds(x, y) ? index : -1;
}


int16_t SandObject::move(Grid* grid, uint16_t index) const {
    int16_t newPos = Object::move(grid, index);
}


int16_t WaterObject::move(Grid* grid, uint16_t index) const {
    int16_t newPos = Object::move(grid, index);
}


int16_t LavaObject::move(Grid* grid, uint16_t index) const {
    int16_t newPos = Object::move(grid, index);
}


int main() {

    Grid grid;
    
    grid.setObject(new SandObject(), 0, 0);
    grid.setObject(new WaterObject(), 1, 2);
    grid.setObject(new SandObject(), 1, 3);

    std::cout << "Before:" << grid.draw();

    // Predict where objects will go
    uint16_t iterations = 3;
    for (uint16_t i = 0; i < iterations; i++) {
        for (uint16_t index = 0; index < grid.objects.size(); index++) {

            Object* obj = grid.objects[index];
            int16_t newPos = (*obj).move(&grid, index);

            // Move if valid new position
            if (newPos != -1) {
                std::cout << "Moved " << index << " to " << newPos << ".";
            }
        }
    }

    std::cout << "After:" << grid.draw();

    return 0;
}
