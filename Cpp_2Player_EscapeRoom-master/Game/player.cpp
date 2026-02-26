#include "Player.h"


// riddle
extern bool check_riddle_trigger(int nextX, int nextY, Player& p);

// dark room globals
extern char darkMap[9][9];
extern int g_darkMinX, g_darkMinY, g_darkMaxX, g_darkMaxY;
extern bool g_darkActive;


/* ---------- DARK HELPERS ---------- */

bool isInDarkZone(int x, int y)
{
    if (!g_darkActive) return false;
    return (x >= g_darkMinX && x <= g_darkMaxX &&
        y >= g_darkMinY && y <= g_darkMaxY);
}

static char getCellLogic(int x, int y)
{
    if (isInDarkZone(x, y))
    {
        int lx = x - g_darkMinX;
        int ly = y - g_darkMinY;

        if (lx < 0 || lx >= 9 || ly < 0 || ly >= 9)
            return 'W';

        return darkMap[ly][lx];
    }

    return readFromScreen(x, y);
}

/* ---------- CTOR ---------- */

Player::Player(int x, int y, char sym, const char(&control_keys)[6], int lives)
    : pos(Point(x, y, 0, 0, sym)),
    symbol(sym),
    lives(lives),
    springDir(Direction::STAY),
    springSpeed(0),
    springTicks(0),
    lockedBySpring(false),
    hadInput(false),
    lastMoveKey(0),
    hasTorch(false),
    hasBomb(false),
    hasKey(false)
{
    memcpy(keys, control_keys, 5 * sizeof(char));
    playerNum = (sym == '$') ? 1 : 2;
}

/* ---------- DRAW ---------- */

void Player::draw()
{
    pos.draw(symbol);
}

/* ---------- MOVE ---------- */

void Player::move(Player& other)
{
    prevX = pos.getX();
    prevY = pos.getY();
    /* ---------- SPRING MOVEMENT ---------- */
    if (springTicks > 0)
    {
        pos.setDirection(springDir);

        for (int i = 0; i < springSpeed; i++)
        {
            int dx = pos.getDiffX();
            int dy = pos.getDiffY();
            int nextX = pos.getX() + dx;
            int nextY = pos.getY() + dy;

            char cell = getCellLogic(nextX, nextY);

            if (cell == other.getSymbol())
            {
                other.setSpringEffect(springDir, springSpeed, springTicks);
                springTicks = 0;
                if (springTicks == 1)
                {
                    lockedBySpring = false;
                    pos.setDirection(Direction::STAY);
                }
                return;
            }

            if (cell == '!')
            {
                break;
            }

            if (cell == '*')
            {
                int tx = nextX;
                int ty = nextY;
                int count = 0;

                while (readFromScreen(tx, ty) == '*')
                {
                    tx += dx;
                    ty += dy;
                    count++;
                }

                if (readFromScreen(tx, ty) != ' ')
                    break;

                if (springSpeed < count)
                    break;

                for (int i = count; i > 0; i--)
                {
                    int fromX = nextX + (i - 1) * dx;
                    int fromY = nextY + (i - 1) * dy;
                    int toX = nextX + i * dx;
                    int toY = nextY + i * dy;

                    gotoxy(toX, toY);
                    printChar('*');

                    gotoxy(fromX, fromY);
                    std::cout << ' ';
                }

                cell = ' ';
            }
            else if (cell == 'W' || cell == '-' || cell == '2')
            {
                break;
            }

            gotoxy(pos.getX(), pos.getY());
            std::cout << ' ';
            pos.move();
            pos.draw(symbol);
        }

        springTicks--;
        return;
    }

    /* ---------- NORMAL MOVEMENT ---------- */

    int dx = pos.getDiffX();
    int dy = pos.getDiffY();
    if (dx == 0 && dy == 0)
        return;

    int nextX = pos.getX() + dx;
    int nextY = pos.getY() + dy;
    char cell = getCellLogic(nextX, nextY);

    if (nextX == other.getX() && nextY == other.getY())
    {
        pos.setDirection(Direction::STAY);
        return;
    }

    // FIX TORCH: אם כבר יש לשחקן פריט כלשהו, אסור לו לדרוך על לפיד
    if (cell == '!' && hasAnyItem())
    {
        pos.setDirection(Direction::STAY);
        return;
    }

    if (cell == '@')
    {
        if (hasAnyItem())
        {
            pos.setDirection(Direction::STAY);
            return;
        }

        Bomb::removeGroundBombAt(nextX, nextY);

        hasBomb = true;
        addBombToInventory(symbol == '$' ? 1 : 2);

        gotoxy(nextX, nextY);
        std::cout << ' ';

        if (isInDarkZone(nextX, nextY))
            darkMap[nextY - g_darkMinY][nextX - g_darkMinX] = ' ';

        cell = ' ';
    }

    // ---------- KEY ----------
    if (cell == 'K')
{
    if (hasAnyItem())
    {
        pos.setDirection(Direction::STAY);
        return;
    }

    if (!Key::hasGroundKeyAt(nextX, nextY))
        Key::addGroundKey(nextX, nextY);

    Key::removeGroundKeyAt(nextX, nextY);

    hasKey = true;
    addKeyToInventory(symbol == '$' ? 1 : 2);

    gotoxy(nextX, nextY);
    std::cout << ' ';

    if (isInDarkZone(nextX, nextY))
        darkMap[nextY - g_darkMinY][nextX - g_darkMinX] = ' ';

    cell = ' ';
}


    if (cell == '!')
    {
        Torch::removeGroundTorchAt(nextX, nextY);

        hasTorch = true;
        addTorchToInventory(symbol == '$' ? 1 : 2);

        gotoxy(nextX, nextY);
        std::cout << ' ';

        if (isInDarkZone(nextX, nextY))
            darkMap[nextY - g_darkMinY][nextX - g_darkMinX] = ' ';

        cell = ' ';
    }

    /* ---------- PORTAL ---------- */
    if (cell == '{' || cell == '}')
    {
        if (Portal::tryTeleport(*this, other, nextX, nextY))
        {
            pos.setDirection(Direction::STAY);
            return;
        }
    }

    /* ---------- RIDDLE ---------- */
    if (
        (cell == '?' && (g_runMode == RunMode::NORMAL || g_runMode == RunMode::SAVE)) ||
        (g_runMode == RunMode::LOAD || g_runMode == RunMode::LOAD_SILENT)
        )
    {
        if (check_riddle_trigger(nextX, nextY, *this))
        {
            pos.setDirection(Direction::STAY);
            return;
        }
    }

    /* ---------- SCORE ---------- */
    if (cell == '+')
    {
        extern int g_score;
        g_score += 100;

        gotoxy(35, 3);
        std::cout << "SCORE: " << g_score << "   ";

        gotoxy(nextX, nextY);
        std::cout << ' ';

        if (isInDarkZone(nextX, nextY))
            darkMap[nextY - g_darkMinY][nextX - g_darkMinX] = ' ';
    }

    /* ---------- PUSH BLOCK (supports combined push) ---------- */
    if (cell == '*')
    {
        // 1) count consecutive '*' blocks
        int len = 0;
        int tx = nextX;
        int ty = nextY;

        while (getCellLogic(tx, ty) == '*')
        {
            len++;
            tx += dx;
            ty += dy;
        }

        // must have empty space after chain
        if (getCellLogic(tx, ty) != ' ')
        {
            pos.setDirection(Direction::STAY);
            return;
        }

        // 2) compute push force
        int force = 1;

        // check if the other player is directly behind me (in push line)
        int behindX = pos.getX() - dx;
        int behindY = pos.getY() - dy;

        if (other.getX() == behindX && other.getY() == behindY)
        {
            force = 2;
        }

        // 3) require enough force
        if (force < len)
        {
            pos.setDirection(Direction::STAY);
            return;
        }

        // 4) shift chain
        for (int i = len; i >= 1; --i)
        {
            int fromX = nextX + (i - 1) * dx;
            int fromY = nextY + (i - 1) * dy;
            int toX = nextX + i * dx;
            int toY = nextY + i * dy;

            gotoxy(toX, toY);
            printChar('*');

            gotoxy(fromX, fromY);
            std::cout << ' ';
        }

        cell = ' ';
    }


    /* ---------- FINAL MOVE ---------- */
    if (canMove())
    {
        gotoxy(pos.getX(), pos.getY());
        std::cout << ' ';
        pos.move();
        pos.draw(symbol);
    }
    else
    {
        pos.setDirection(Direction::STAY);
    }
}


/* ---------- INPUT ---------- */

void Player::handleKey(char key)
{
    if (springTicks > 0)
        return;

    for (int i = 0; i < 5; i++)
    {
        if (std::tolower(key) == std::tolower(keys[i]))
        {
            lastMoveKey = key;
            hadInput = true;

            if (lockedBySpring)
                return;

            pos.setDirection((Direction)i);
            return;
        }
    }
}

bool Player::consumeInput()
{
    bool tmp = hadInput;
    hadInput = false;
    return tmp;
}

bool Player::pressedDirection(Direction d) const
{
    return std::tolower(lastMoveKey) == std::tolower(keys[(int)d]);
}

bool Player::pressedMovementKey() const
{
    if (lastMoveKey == 0)
        return false;

    for (int i = 0; i < 5; i++)
        if (std::tolower(lastMoveKey) == std::tolower(keys[i]))
            return true;

    return false;
}

/* ---------- MOVEMENT CHECK ---------- */

bool Player::canMove()
{
    int nextX = pos.getX() + pos.getDiffX();
    int nextY = pos.getY() + pos.getDiffY();

    if (nextX <= 2 || nextX >= 79)
        return false;
    if (nextY <= 4 || nextY >= 22)
        return false;

    char cell = getCellLogic(nextX, nextY);

    if (cell == 'W' || cell == '-' || cell == '2' ||
        cell == '{' || cell == '}')
        return false;

    if (cell == '$' || cell == '&')
        return false;
    if (hasAnyItem() && (cell == '!' || cell == '@' || cell == 'K'))
        return false;   
    return true;
}

/* ---------- SPRING ---------- */

void Player::setSpringEffect(Direction dir, int speed, int ticks)
{
    springDir = dir;
    springSpeed = speed;
    springTicks = ticks;
    lockedBySpring = false;
    pos.setDirection(dir);
}

bool Player::isUnderSpringEffect() const
{
    return springTicks > 0;
}

void Player::lockBySpring()
{
    lockedBySpring = true;
}

void Player::unlockSpring()
{
    lockedBySpring = false;
}

bool Player::isLocked() const
{
    return lockedBySpring;
}

/* ---------- TORCH ---------- */

bool Player::holdingTorch() const
{
    return hasTorch;
}

void Player::takeTorch()
{
    hasTorch = true;
}

void Player::dropTorch()
{
    hasTorch = false;
}

/* ---------- LIVES ---------- */

extern int g_gameTime;
extern RunMode g_runMode;

void Player::loseLife()
{
    if (lives <= 0)
        return;

    lives--;

    if (g_runMode == RunMode::SAVE || g_runMode == RunMode::LOAD_SILENT)
    {
        result_life(g_gameTime, playerNum, lives);
    }
    if (!g_silent)
    {
        printLives();
    }
}

void Player::addLife()
{
    lives++;
}

int Player::getLives() const
{
    return lives;
}

void Player::printLives()
{
    extern int g_legendX, g_legendY;

    int y = g_legendY;
    int x = (symbol == '$') ? g_legendX + 20 : g_legendX + 60;

    gotoxy(x, y);
    std::cout << "               ";

    gotoxy(x, y);
    for (int i = 0; i < lives; i++)
    {
        printChar('<');
        printChar('3');
    }
}

/* ---------- PORTAL ---------- */

void Player::forcePosition(int x, int y)
{
    gotoxy(pos.getX(), pos.getY());
    std::cout << ' ';

    pos = Point(x, y, 0, 0, symbol);
    pos.draw(symbol);
}

void Player::setPosition(int newX, int newY)
{
    gotoxy(pos.getX(), pos.getY());
    std::cout << ' ';

    forcePosition(newX, newY);

    gotoxy(newX, newY);
    printChar(symbol);
}

void Player::reset(int startX, int startY, int startLives)
{
    lives = startLives;
    forcePosition(startX, startY);
    printLives();
}

void Player::setBounds(int _minX, int _maxX, int _minY, int _maxY)
{
    minX = _minX;
    maxX = _maxX;
    minY = _minY;
    maxY = _maxY;
}
/* ---------- INVENTORY ---------- */
bool Player::hasAnyItem() const
{
    return hasTorch || hasBomb || hasKey;
}

bool Player::holdingKey() const
{
    return hasKey;
}

void Player::dropKey()
{
    hasKey = false;
}

bool Player::holdingBomb() const
{
    return hasBomb;
}

void Player::dropBomb()
{
    hasBomb = false;
}
void Player::resetInventory()
{
    hasKey = false;
    hasTorch = false;
    hasBomb = false;
}

/* ---------- POSITION CHECK ---------- */
bool Player::enteredCell(int x, int y) const
{
    
    return pos.getX() == x && pos.getY() == y &&
        (prevX != x || prevY != y);
}

static bool sameDirection(const Player& p, int dx, int dy)
{
    if (dx == 1 && dy == 0)
        return p.pressedDirection(Direction::RIGHT);
    if (dx == -1 && dy == 0)
        return p.pressedDirection(Direction::LEFT);
    if (dx == 0 && dy == -1)
        return p.pressedDirection(Direction::UP);
    if (dx == 0 && dy == 1)
        return p.pressedDirection(Direction::DOWN);

    return false;
}

int Player::getPlayerNum() const
{
    return playerNum;
}