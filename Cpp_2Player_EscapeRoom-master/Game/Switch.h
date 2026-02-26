#pragma once
#include "utils.h"

class Switch {
    int x, y;
    char state;   // '/' = OFF , '\' = ON

public:
    Switch(int _x, int _y);

    void draw() const;
    void toggle();
    bool isOn() const;

    bool isAt(int px, int py) const;

    static void handleToggle(Switch& sw, bool& someoneOnSwitch, int px1, int py1, int px2, int py2);
    static int  computeBinaryValue(Switch sw[], int count);
    static bool checkBinaryCode(Switch sw[], int count, int target);
};
