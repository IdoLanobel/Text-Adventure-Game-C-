#include "Door.h"
#include <iostream>

Door::Door(int x, int y, DoorType type)
    : x(x), y(y), type(type)
{
}

void Door::draw() const
{
    gotoxy(x, y);

    if (type == DoorType::SWITCH)
        printChar('2');
    else if (type == DoorType::EXIT)
        printChar('7');
}

void Door::open() const
{
    gotoxy(x, y);
    std::cout << ' ';
}
