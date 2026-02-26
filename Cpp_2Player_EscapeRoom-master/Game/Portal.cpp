#include "Portal.h"


// Global list of all active portals in the game
std::vector<Portal*> Portal::allPortals;

Portal::Portal(int x, int y, char sym)
    : pos(x, y, 0, 0, sym), symbol(sym)
{
    // Register this portal instance
    allPortals.push_back(this);
}

Portal::~Portal()
{
    // Remove portal from global list on destruction
    auto it = std::find(allPortals.begin(), allPortals.end(), this);
    if (it != allPortals.end())
        allPortals.erase(it);
}

void Portal::setLinkedPortal(Portal* other)
{
    // Define paired portal for teleport exit
    linkedPortal = other;
}

bool Portal::isOnPortal(int x, int y) const
{
    // Check if given coordinates match this portal
    return pos.getX() == x && pos.getY() == y;
}

Point Portal::getExitPosition() const
{
    // Fallback to self if not linked
    if (!linkedPortal)
        return pos;

    return linkedPortal->pos;
}

void Portal::draw() const
{
    gotoxy(pos.getX(), pos.getY());
    printChar(symbol);
}

/* ---------- TELEPORT ---------- */

bool Portal::tryTeleport(Player& player, Player& other, int x, int y)
{
    // Search for portal at the given position
    for (Portal* p : allPortals)
    {
        if (p && p->isOnPortal(x, y) && p->linkedPortal != nullptr)
        {
            Portal* exitPortal = p->linkedPortal;

            int exitX = exitPortal->pos.getX();
            int exitY = exitPortal->pos.getY();

            // Exit position depends on portal direction symbol
            if (exitPortal->symbol == '{')
                exitX += 1;
            else if (exitPortal->symbol == '}')
                exitX -= 1;

            // Prevent teleport if exit area is occupied by players
            auto blocks = [&](const Player& pl)
                {
                    int dx = abs(pl.getX() - exitX);
                    int dy = abs(pl.getY() - exitY);
                    return (dx + dy) <= 1;
                };

            if (blocks(player) || blocks(other))
                return false;

            // Force player position without collision checks
            player.forcePosition(exitX, exitY);
            exitPortal->draw();

            return true;
        }
    }
    return false;
}
