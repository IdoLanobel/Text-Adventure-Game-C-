#include "Spring.h"


Spring::Spring(int _x, int _y, int _length, Direction _releaseDir)
    : x(_x), y(_y),
    length(_length),
    compressed(0),
    releaseDir(_releaseDir),
    owner(nullptr),
    lastX(0), lastY(0),
    readyToLaunch(false)
{
}

void Spring::stepVec(Direction d, int& dx, int& dy) const
{
    // Convert direction to delta vector
    dx = 0; dy = 0;
    if (d == Direction::RIGHT) dx = 1;
    else if (d == Direction::LEFT) dx = -1;
    else if (d == Direction::DOWN) dy = 1;
    else if (d == Direction::UP) dy = -1;
}

Direction Spring::wallDir() const
{
    // Direction of the wall the spring is pressed against
    if (releaseDir == Direction::RIGHT) return Direction::LEFT;
    if (releaseDir == Direction::LEFT)  return Direction::RIGHT;
    if (releaseDir == Direction::DOWN)  return Direction::UP;
    return Direction::DOWN;
}

void Spring::draw() const
{
    if (g_runMode == RunMode::LOAD_SILENT)
        return;
    // Draw full spring (uncompressed)
    int dx, dy;
    stepVec(releaseDir, dx, dy);
    for (int i = 0; i < length; i++)
    {
        gotoxy(x + i * dx, y + i * dy);
        std::cout << '#';
    }
}

void Spring::drawCollapsed() const
{
    if (g_runMode == RunMode::LOAD_SILENT)
        return;
    // Draw spring based on compression state
    int dx, dy;
    stepVec(releaseDir, dx, dy);

    for (int i = 0; i < length; i++)
    {
        int cx = x + i * dx;
        int cy = y + i * dy;

        // Do not overwrite the player standing on the spring
        if (owner && owner->getX() == cx && owner->getY() == cy)
            continue;

        gotoxy(cx, cy);
        if (i < length - compressed)
            std::cout << '#';
        else
            std::cout << ' ';
    }
}

bool Spring::isAt(int px, int py) const
{
    // Check if position is on any spring segment
    int dx, dy;
    stepVec(releaseDir, dx, dy);

    for (int i = 0; i < length; i++)
        if (px == x + i * dx && py == y + i * dy)
            return true;

    return false;
}

void Spring::update(Player& p)
{
    int px = p.getX();
    int py = p.getY();

    // Player left the spring completely
    if (owner == &p && !isAt(px, py))
    {
        owner = nullptr;
        compressed = 0;
        readyToLaunch = false;
        p.unlockSpring();
        draw();
        return;
    }

    // Another player already owns this spring
    if (owner && owner != &p)
        return;

    // Player not on spring
    if (!isAt(px, py))
    {
        if (owner == &p)
        {
            owner = nullptr;
            compressed = 0;
            readyToLaunch = false;
            p.unlockSpring();
            draw();
        }
        return;
    }

    // Player just stepped onto the spring
    if (!owner)
    {
        owner = &p;
        lastX = px;
        lastY = py;
        readyToLaunch = false;
        drawCollapsed();
        return;
    }

    // Detect wall behind the player
    int dxW, dyW;
    stepVec(wallDir(), dxW, dyW);
    char wallCell = readFromScreen(px + dxW, py + dyW);
    bool atWall = (wallCell == 'W' || wallCell == '-');

    int movedX = px - lastX;
    int movedY = py - lastY;

    // Compress spring while player pushes toward wall
    if (!readyToLaunch &&
        movedX == dxW && movedY == dyW &&
        compressed < length)
    {
        compressed++;
        drawCollapsed();
    }

    // Spring is fully pressed against wall and ready
    if (compressed > 0 && atWall && !readyToLaunch)
    {
        p.consumeInput();
        p.lockBySpring();
        readyToLaunch = true;
    }

    // Launch player when input is given
    if (compressed > 0 && atWall && readyToLaunch)
    {
        if (p.consumeInput() && p.pressedMovementKey())
        {
            p.unlockSpring();
            p.setSpringEffect(releaseDir, compressed, compressed * compressed);

            compressed = 0;
            readyToLaunch = false;
            owner = nullptr;

            draw();
            return;
        }
    }

    lastX = px;
    lastY = py;
}
