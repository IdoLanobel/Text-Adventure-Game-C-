#pragma once
#include "Point.h"
#include <vector>
#include "player.h"
#include <algorithm> 

class Player; // forward declaration

class Portal
{
    Point pos;
    Portal* linkedPortal = nullptr;
    char symbol;

    static std::vector<Portal*> allPortals;

public:
    Portal(int x, int y, char sym);
    ~Portal(); // ? חדש – ניקוי מה־vector הגלובלי

    void setLinkedPortal(Portal* other);
    bool isOnPortal(int x, int y) const;
    Point getExitPosition() const;
    void draw() const;

    static bool tryTeleport(Player& player,
        Player& other,
        int x, int y);
};
