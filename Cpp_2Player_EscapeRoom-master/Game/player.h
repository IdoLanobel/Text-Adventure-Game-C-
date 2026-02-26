#pragma once
#include "utils.h"
#include "Point.h"
#include "Direction.h"
#include "Portal.h"
#include "Key.h"
#include "Torch.h"
#include "Bomb.h"
#include <cstring>
#include <cctype>
#include <iostream>
#include "gameResult.h"
#include "run_mode.h"

class Player
{
    Point pos;
    char symbol;
    char keys[6];
    int lives;
    int minX = 0, maxX = 79;
    int minY = 0, maxY = 24;
    int prevX = 0;
    int prevY = 0;


    // spring
    Direction springDir;
    int springSpeed;
    int springTicks;
    bool lockedBySpring;

    // input
    bool hadInput;
    char lastMoveKey;

    // torch
    bool hasTorch;
    bool hasBomb;
    bool hasKey;

    int playerNum;

public:
    Player(int x, int y, char sym, const char(&control_keys)[6], int lives );

    void setPosition(int newX, int newY);
    void reset(int startX, int startY, int startLives);

    // draw & move
    void draw();
    void move(Player& other);

    // input
    void handleKey(char key);
    bool consumeInput();
    bool pressedDirection(Direction d) const;
    bool pressedMovementKey() const;

    // movement
    bool canMove();

    // spring
    void setSpringEffect(Direction dir, int speed, int ticks);
    bool isUnderSpringEffect() const;
    void lockBySpring();
    void unlockSpring();
    bool isLocked() const;

    // torch
    bool holdingTorch() const;
    void takeTorch();
    void dropTorch();
    

    // lives
    void loseLife();
    void addLife();
    int getLives() const;
    void printLives();


    // getters
    int getX() const { return pos.getX(); }
    int getY() const { return pos.getY(); }
    char getSymbol() const { return symbol; }

    // portal helper
    void forcePosition(int x, int y);

    //Set Bounds
    void setBounds(int _minX, int _maxX, int _minY, int _maxY);
    bool hasAnyItem() const;

    // key
    bool holdingKey() const;
    void dropKey();

    // bomb
    bool holdingBomb() const;
    void dropBomb();

    void resetInventory();
    bool enteredCell(int x, int y) const;

    int getPlayerNum() const;
};
bool isInDarkZone(int x, int y);
static bool sameDirection(const Player& p, int dx, int dy);
