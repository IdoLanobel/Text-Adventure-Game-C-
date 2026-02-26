#pragma once
#include <vector>
#include <utility>
#include "utils.h"
#include <iostream>
#include <algorithm>

class Key
{
public:
    // ground keys management
    static void addGroundKey(int x, int y);
    static bool removeGroundKeyAt(int x, int y);
    static bool hasGroundKeyAt(int x, int y);
    static void clearGroundKeys();
};

// inventory UI
void addKeyToInventory(int playerNumber);
void removeKeyFromInventory(int playerNumber);
