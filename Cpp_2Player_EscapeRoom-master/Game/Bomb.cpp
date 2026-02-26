#include "Bomb.h"
#include "utils.h"

// External wall check specific to second screen
extern bool isWallAtSecondScrn(int x, int y);

// Keeps track of bombs placed on the ground to avoid duplicates
static std::vector<std::pair<int, int>> groundBombs;

void Bomb::addGroundBomb(int x, int y)
{
    // Prevent placing multiple bombs on the same cell
    for (auto& b : groundBombs)
        if (b.first == x && b.second == y)
            return;

    groundBombs.push_back({ x, y });
}

bool Bomb::removeGroundBombAt(int x, int y)
{
    // Remove bomb record once it explodes or is cleared
    for (auto it = groundBombs.begin(); it != groundBombs.end(); ++it)
    {
        if (it->first == x && it->second == y)
        {
            groundBombs.erase(it);
            return true;
        }
    }
    return false;
}

bool Bomb::hasGroundBombAt(int x, int y)
{
    // Check if a bomb already exists on this position
    for (auto& b : groundBombs)
        if (b.first == x && b.second == y)
            return true;

    return false;
}

void Bomb::clearGroundBombs()
{
    // Used when resetting a screen or restarting the game
    groundBombs.clear();
}

Bomb::Bomb()
    : x(0), y(0), active(false), exploding(false), timer(0)
{
}

void Bomb::place(int px, int py)
{
    // Initialize bomb state and countdown
    x = px;
    y = py;
    active = true;
    exploding = false;
    timer = 12;

    gotoxy(x, y);
    printChar('@');
}

void Bomb::tick(Player& p1, Player& p2,
    int p1StartX, int p1StartY,
    int p2StartX, int p2StartY)
{
    // Do nothing if bomb is inactive or already exploding
    if (!active || exploding)
        return;

    // Avoid drawing the bomb over a player standing on it
    bool playerOnBomb =
        (p1.getX() == x && p1.getY() == y) ||
        (p2.getX() == x && p2.getY() == y);

    if (!playerOnBomb)
    {
        gotoxy(x, y);
        printChar('@');
    }

    // Countdown logic
    if (--timer <= 0)
    {
        explode(p1, p2,
            p1StartX, p1StartY,
            p2StartX, p2StartY);
    }
}

void Bomb::explode(Player& p1, Player& p2,
    int p1StartX, int p1StartY,
    int p2StartX, int p2StartY)
{

    // Mark bomb as exploding to prevent re-entry
    exploding = true;

    // Clear bomb center
    gotoxy(x, y);
    std::cout << ' ';

    // Explosion radius: square of 7x7 centered on bomb
    for (int dx = -3; dx <= 3; dx++)
    {
        for (int dy = -3; dy <= 3; dy++)
        {
            int ex = x + dx;
            int ey = y + dy;

            // Screen bounds protection
            if (ex <= 1 || ex >= 80 || ey <= 4 || ey >= 22)
                continue;

            // Skip static walls defined by screen logic
            if (isWallAtSecondScrn(ex, ey))
                continue;

            // Player 1 hit by explosion
            if (p1.getX() == ex && p1.getY() == ey)
            {
                gotoxy(p1.getX(), p1.getY());
                std::cout << ' ';
                p1.setPosition(p1StartX, p1StartY);
                p1.loseLife();
                p1.draw();
                p1.printLives();
                continue;
            }

            // Player 2 hit by explosion
            if (p2.getX() == ex && p2.getY() == ey)
            {
                gotoxy(p2.getX(), p2.getY());
                std::cout << ' ';
                p2.setPosition(p2StartX, p2StartY);
                p2.loseLife();
                p2.draw();
                p2.printLives();
                continue;
            }

            // Read current screen cell to preserve solid walls
            char cell = readFromScreen(ex, ey);

            if (cell == 'W')
                continue;

            // Clear destructible or empty cells
            gotoxy(ex, ey);
            std::cout << ' ';
        }
    }

    // Bomb is fully consumed after explosion
    active = false;
}

void addBombToInventory(int playerNum)
{
    // Draw bomb icon in player inventory area
    if (playerNum == 1)
    {
        gotoxy(16, 2);
        printChar('@');
    }
    else
    {
        gotoxy(56, 2);
        printChar('@');
    }
}

void removeBombFromInventory(int playerNum)
{
    // Remove bomb icon after usage
    if (playerNum == 1)
    {
        gotoxy(16, 2);
        std::cout << ' ';
    }
    else
    {
        gotoxy(56, 2);
        std::cout << ' ';
    }
}
