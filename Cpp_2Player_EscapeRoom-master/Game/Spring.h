#pragma once
#include "utils.h"
#include "player.h"

class Spring
{
    int x, y;
    int length;
    int compressed;
    Direction releaseDir;

    Player* owner;
    int lastX, lastY;
    bool readyToLaunch;

    void stepVec(Direction d, int& dx, int& dy) const;
    Direction wallDir() const;
    void drawCollapsed() const;

public:
    Spring(int _x, int _y, int _length, Direction _releaseDir);

    void draw() const;
    bool isAt(int px, int py) const;
    void update(Player& p);
};
