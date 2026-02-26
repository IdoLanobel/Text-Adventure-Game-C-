#pragma once
#include <vector>
#include <utility>
#include "utils.h"
#include "Player.h"
#include <iostream>

class Player; 

class Bomb {
    int x, y;
    bool active;
    bool exploding;
    int timer;

public:
    Bomb();

    // --------- ground bombs ---------
    static void addGroundBomb(int x, int y);
    static bool removeGroundBombAt(int x, int y);
    static bool hasGroundBombAt(int x, int y);
    static void clearGroundBombs();

    void place(int px, int py);

    void tick(Player& p1, Player& p2,
        int p1StartX, int p1StartY,
        int p2StartX, int p2StartY);

    void explode(Player& p1, Player& p2,
        int p1StartX, int p1StartY,
        int p2StartX, int p2StartY);
};

void addBombToInventory(int playerNum);
void removeBombFromInventory(int playerNum);
