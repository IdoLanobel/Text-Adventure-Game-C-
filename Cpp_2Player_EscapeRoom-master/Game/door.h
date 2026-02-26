#pragma once
#include "utils.h"

enum class DoorType {
    SWITCH,   // '2'
    EXIT      // '7'
};

class Door {
    int x;
    int y;
    DoorType type;

public:

    Door(int x, int y, DoorType type);

    // draw door on screen
    void draw() const;

    // open (remove) door
    void open() const;

    int getX() const { return x; }
    int getY() const { return y; }
};
