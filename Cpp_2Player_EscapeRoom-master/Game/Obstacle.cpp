#include "Obstacle.h"

void Obstacle::draw() const {
    if (destroyed) return;

    // prints top and bottom line of the room
    for (int i = 0; i < width; i++) {
        gotoxy(x + i, y);
        printChar('*');
        gotoxy(x + i, y + height - 1);
        printChar('*');
    }

    // prints side walls of the room
    for (int j = 0; j < height; j++) {
        gotoxy(x, y + j);
        printChar('*');
        gotoxy(x + width - 1, y + j);
        printChar('*');
    }
}
