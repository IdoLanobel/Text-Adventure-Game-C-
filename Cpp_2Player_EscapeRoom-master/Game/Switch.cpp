#include "Switch.h"

// ================= BASIC =================

Switch::Switch(int _x, int _y)
    : x(_x), y(_y), state('/')
{
}

void Switch::draw() const
{
    gotoxy(x, y);
    printChar(state);
}

void Switch::toggle()
{
    state = (state == '/') ? '\\' : '/';
    draw();
}

bool Switch::isOn() const
{
    return state == '\\';
}

bool Switch::isAt(int px, int py) const
{
    return px == x && py == y;
}


void Switch::handleToggle(Switch& sw, bool& someoneOnSwitch,
    int px1, int py1, int px2, int py2)
{
    bool onSwitch =sw.isAt(px1, py1) ||sw.isAt(px2, py2);
    if (onSwitch && !someoneOnSwitch)
        sw.toggle();
    someoneOnSwitch = onSwitch;
    if (!onSwitch)
        sw.draw();
}


int Switch::computeBinaryValue(Switch sw[], int count)
{
    int value = 0;
    for (int i = 0; i < count; i++)
    {
        if (sw[i].isOn())
            value += (1 << (count - 1 - i));
    }
    return value;
}

bool Switch::checkBinaryCode(Switch sw[], int count, int target)
{
    return computeBinaryValue(sw, count) == target;
}
