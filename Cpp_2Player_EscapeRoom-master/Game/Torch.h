#pragma once
#include "Player.h"
#include "utils.h"
#include <iostream>
#include <vector>
#include <algorithm>

class Player;

class Torch
{
    int radius;

    static std::vector<std::pair<int, int>> groundTorches;

public:
    Torch(int r = 1);

    static void addGroundTorch(int x, int y);
    static bool removeGroundTorchAt(int x, int y);
    static bool hasGroundTorchAt(int x, int y);

    void clearDarkArea(int minX, int minY, int maxX, int maxY) const;
    void applyLight(int minX, int minY, int maxX, int maxY, const Player& p) const;

    void applyLightFromTorch(int minX, int minY, int maxX, int maxY) const;

    static void clearGroundTorches();
};

void addTorchToInventory(int playerNum);
void removeTorchFromInventory(int playerNum);
