#include "Key.h"


std::vector<std::pair<int, int>> groundKeys;

/* ---------- GROUND KEY MANAGEMENT ---------- */

void Key::addGroundKey(int x, int y)
{
    for (auto& k : groundKeys)
        if (k.first == x && k.second == y)
            return;

    groundKeys.push_back({ x, y });
}

bool Key::removeGroundKeyAt(int x, int y)
{
    for (auto it = groundKeys.begin(); it != groundKeys.end(); ++it)
    {
        if (it->first == x && it->second == y)
        {
            groundKeys.erase(it);
            return true;
        }
    }
    return false;
}

bool Key::hasGroundKeyAt(int x, int y)
{
    for (auto& k : groundKeys)
        if (k.first == x && k.second == y)
            return true;

    return false;
}

/* ---------- INVENTORY UI ---------- */

void addKeyToInventory(int playerNumber)
{
    if (playerNumber == 1)
    {
        gotoxy(15, 2);
        printChar('K');
    }
    else
    {
        gotoxy(55, 2);
        printChar('K');
    }
}

void removeKeyFromInventory(int playerNumber)
{
    if (playerNumber == 1)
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

void Key::clearGroundKeys()
{
    groundKeys.clear();
}