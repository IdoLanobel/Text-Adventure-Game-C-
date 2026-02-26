#pragma once
#include "utils.h"

class Obstacle {
    int x, y;        // top left corner for the obstacle room
    int width, height;
    bool destroyed;

public:
    Obstacle(int _x, int _y, int w, int h)
        : x(_x), y(_y), width(w), height(h), destroyed(false) {
    }

    void draw() const;                  

    int getX() const { return x; }
    int getY() const { return y; }
};
// Obstacles are represented as '*' tiles on the screen grid.
// Obstacle class is currently used for static obstacle rooms.