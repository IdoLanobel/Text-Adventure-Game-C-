#include "riddle.h"
#include <fstream>
#include <vector>
#include <ctime>

static int g_nextRiddle = 0;
extern int g_gameTime;
// Random messages shown after a wrong answer
static const char* wrongMessages[3] = {
    "Wrong! Try again...",
    "Nope, that's not it!",
    "Not even close..."
};

/* ---------- Replay ---------- */

struct RiddleReplay {
    int time;
    int player;
    bool solved;
};

static std::vector<RiddleReplay> g_riddleReplay;
static int g_riddleReplayPos = 0;

/* ---------- Riddle storage  ---------- */

static std::vector<riddle> riddles;

/* ---------- riddle class ---------- */

riddle::riddle(const std::string& q,
    const std::string& o1,
    const std::string& o2,
    const std::string& o3,
    int correctIndex)
{
    question = q;
    options[0] = o1;
    options[1] = o2;
    options[2] = o3;
    correct = correctIndex;
}

bool riddle::ask()
{
    gotoxy(3, 23);
    std::cout << "RIDDLE: " << question;

    gotoxy(60, 23);
    std::cout << "PRESS 1 / 2 / 3 ";

    gotoxy(3, 24);
    std::cout << "[1] " << options[0]
        << " [2] " << options[1]
        << " [3] " << options[2]
        << "                             ";

    char ans = _getch();
    while (ans < '1' || ans > '3')
        ans = _getch();

    return (ans - '0' == correct);
}

bool riddle::forceSolve(bool shouldSolve)
{
    // LOAD and LOAD_SILENT: no input, result comes from replay
    if (g_runMode == RunMode::LOAD || g_runMode == RunMode::LOAD_SILENT)
    {
        if (g_runMode == RunMode::LOAD)
        {
            gotoxy(3, 23);
            std::cout << "RIDDLE: " << question;

            gotoxy(3, 24);
            std::cout << "[1] " << options[0]
                << " [2] " << options[1]
                << " [3] " << options[2]
                << "                             ";

            gotoxy(45, 24);
            std::cout << (shouldSolve ? "Correct!" : wrongMessages[rand() % 3]);
            Sleep(500);
            clear();
        }

        return shouldSolve;
    }

    // NORMAL / SAVE – real question
    if (ask())
    {
        gotoxy(45, 24);
        std::cout << "Correct! Press any key to continue";
        _getch();
        clear();
        return true;
    }
    else
    {
        gotoxy(50, 24);
        std::cout << wrongMessages[rand() % 3] << "  ";
        _getch();
        clear();
        return false;
    }
}


void riddle::clear()
{
    for (int y = 23; y <= 24; y++)
    {
        gotoxy(2, y);
        std::cout << std::string(78, ' ');
    }
}

/* ---------- Load riddles from file  ---------- */

void loadRiddlesFromFile(const std::string& filename)
{
    riddles.clear();

    std::ifstream file(filename);
    if (!file)
        return;

    std::string line, q, a1, a2, a3;
    int correct;

    while (std::getline(file, line))
    {
        if (line == "[RIDDLE]")
        {
            std::getline(file, line); q = line.substr(9);
            std::getline(file, line); a1 = line.substr(3);
            std::getline(file, line); a2 = line.substr(3);
            std::getline(file, line); a3 = line.substr(3);
            std::getline(file, line); correct = stoi(line.substr(8));

            riddles.push_back(riddle(q, a1, a2, a3, correct));
        }
    }
}

/* ---------- Init ---------- */

void init_riddle_system()
{
    srand((unsigned int)time(nullptr));
    loadRiddlesFromFile("riddle.txt");
}

/* ---------- Trigger from screen '?' ---------- */

bool check_riddle_trigger(int nextX, int nextY, Player& p)
{
    bool triggeredByCell =
        (readFromScreen(nextX, nextY) == '?' && !riddles.empty());

    bool triggeredByReplay =
        (g_runMode != RunMode::NORMAL &&
            g_riddleReplayPos < g_riddleReplay.size() &&
            g_riddleReplay[g_riddleReplayPos].time == g_gameTime);

    if (!triggeredByCell && !triggeredByReplay)
        return false;

    if (triggeredByReplay &&
        (g_runMode == RunMode::LOAD || g_runMode == RunMode::LOAD_SILENT))
    {
        if (g_riddleReplay[g_riddleReplayPos].player != p.getPlayerNum())
            return false;
    }

    riddle& r = riddles[g_nextRiddle];
    bool solved = false;

    /* ---------- LOAD / LOAD_SILENT ---------- */
    if (g_runMode == RunMode::LOAD || g_runMode == RunMode::LOAD_SILENT)
    {
        solved = g_riddleReplay[g_riddleReplayPos].solved;
        g_riddleReplayPos++;

        r.forceSolve(solved);
    }
    /* ---------- NORMAL / SAVE ---------- */
    else
    {
        solved = r.forceSolve(false);
    }

    /* ---------- REPORT RIDDLE EVENT ---------- */
    if (g_runMode == RunMode::SAVE || g_runMode == RunMode::LOAD_SILENT)
    {
        result_riddle(
            g_gameTime,
            p.getPlayerNum(),
            r.getQuestion(),
            solved ? "CORRECT" : "WRONG",
            solved
        );
    }

    /* ---------- HANDLE RESULT ---------- */
    if (solved)
    {
        g_nextRiddle = (g_nextRiddle + 1) % riddles.size();

        if (triggeredByCell)
        {
            gotoxy(nextX, nextY);
            std::cout << ' ';
        }
    }
    else
    {
        p.loseLife();
    }

    return true;
}


/* ---------- Replay loading  ---------- */

void loadRiddleReplay()
{
    g_riddleReplay.clear();
    g_riddleReplayPos = 0;

    std::ifstream in("adv-world.result");
    std::string word;

    while (in >> word)
    {
        if (word == "RIDDLE")
        {
            RiddleReplay r;

            in >> word; // TIME=...
            r.time = stoi(word.substr(5));

            in >> word; // PLAYER=...
            r.player = stoi(word.substr(7));

            std::string rest;
            std::getline(in, rest);

            size_t pos = rest.find("RESULT=");
            if (pos != std::string::npos)
            {
                std::string val = rest.substr(pos + 7);
                while (!val.empty() && (val.back() == '\r' || val.back() == ' ' || val.back() == '\t'))
                    val.pop_back();

                r.solved = (val == "CORRECT");
            }
            else
            {
                r.solved = false; 
            }

            g_riddleReplay.push_back(r);
        }

    }
}


const std::string& riddle::getQuestion() const
{
    return question;
}

int getRiddleReplayCount()
{
    return static_cast<int>(g_riddleReplay.size());
}