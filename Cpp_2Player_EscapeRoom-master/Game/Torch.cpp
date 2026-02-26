#include "Torch.h"

// Dark room shared data
extern char darkMap[9][9];
extern int darkMinX, darkMinY;

// Positions of torches placed on the ground
std::vector<std::pair<int, int>> Torch::groundTorches;

Torch::Torch(int r)
    : radius(r)
{
}

/* ---------- GROUND TORCH MANAGEMENT ---------- */

void Torch::addGroundTorch(int x, int y)
{
    // Prevent duplicate torches on the same position
    for (auto& t : groundTorches)
        if (t.first == x && t.second == y)
            return;

    groundTorches.push_back({ x, y });
}

bool Torch::removeGroundTorchAt(int x, int y)
{
    // Remove torch after pickup
    for (auto it = groundTorches.begin(); it != groundTorches.end(); ++it)
    {
        if (it->first == x && it->second == y)
        {
            groundTorches.erase(it);
            return true;
        }
    }
    return false;
}

bool Torch::hasGroundTorchAt(int x, int y)
{
    // Check if torch exists on ground
    for (auto& t : groundTorches)
        if (t.first == x && t.second == y)
            return true;

    return false;
}

/* ---------- DARK CLEAR ---------- */

void Torch::clearDarkArea(int minX, int minY, int maxX, int maxY) const
{
    // Clear entire dark area before re-lighting
    for (int yy = minY; yy <= maxY; yy++)
        for (int xx = minX; xx <= maxX; xx++)
        {
            gotoxy(xx, yy);
            std::cout << ' ';
        }
}

/* ---------- PLAYER LIGHT ---------- */

void Torch::applyLight(int minX, int minY, int maxX, int maxY, const Player& p) const
{
    // Apply light only if player holds a torch
    if (!p.holdingTorch())
        return;

    int px = p.getX();
    int py = p.getY();

    // Reveal cells in a square radius around the player
    for (int yy = py - radius; yy <= py + radius; yy++)
        for (int xx = px - radius; xx <= px + radius; xx++)
        {
            if (xx < minX || xx > maxX || yy < minY || yy > maxY)
                continue;

            int mx = xx - darkMinX;
            int my = yy - darkMinY;

            // Stay inside darkMap bounds
            if (mx < 0 || mx >= 9 || my < 0 || my >= 9)
                continue;

            gotoxy(xx, yy);
            printChar(darkMap[my][mx]);
        }
}

/* ---------- LIGHT FROM TORCHES ON FLOOR ---------- */

void Torch::applyLightFromTorch(int minX, int minY, int maxX, int maxY) const
{
    // Apply light around each torch placed on the ground
    for (const auto& t : groundTorches)
    {
        int x = t.first;
        int y = t.second;

        for (int yy = y - radius; yy <= y + radius; yy++)
            for (int xx = x - radius; xx <= x + radius; xx++)
            {
                if (xx < minX || xx > maxX || yy < minY || yy > maxY)
                    continue;

                int mx = xx - darkMinX;
                int my = yy - darkMinY;

                if (mx < 0 || mx >= 9 || my < 0 || my >= 9)
                    continue;

                gotoxy(xx, yy);
                printChar(darkMap[my][mx]);
            }
    }
}

/* ---------- INVENTORY UI ---------- */

void addTorchToInventory(int playerNum)
{
    // Draw torch icon in player inventory
    if (playerNum == 1)
    {
        gotoxy(15, 2);
        printChar('!');
    }
    else
    {
        gotoxy(55, 2);
        printChar('!');
    }
}

void removeTorchFromInventory(int playerNum)
{
    // Remove torch icon from inventory
    if (playerNum == 1)
    {
        gotoxy(15, 2);
        std::cout << ' ';
    }
    else
    {
        gotoxy(55, 2);
        std::cout << ' ';
    }
}

void Torch::clearGroundTorches()
{
    // Clear all ground torches on level reset
    groundTorches.clear();
}
