#include "gameFile.h"
#include <memory>
#include "InputProvider.h"
#include "FileInputProvider.h"

std::vector<Switch> g_screenSwitches;
std::vector<std::string> g_screen;
int g_legendX = -1;
int g_legendY = -1;

bool loadScreenFromFile(const std::string& filename)
{
    g_screen.clear();
    g_legendX = -1;
    g_legendY = -1;

    std::ifstream file(filename);
    if (!file.is_open())
        return false;

    std::string line;
    int y = 0;

    while (std::getline(file, line))
    {
        if (line.length() < 80)
            line += std::string(80 - line.length(), ' ');

        for (int x = 0; x < 80; x++)
        {
            if (line[x] == 'L')
            {
                g_legendX = x + 1;   
                g_legendY = y + 1;
                line[x] = ' ';      
            }
        }

        g_screen.push_back(line);
        y++;
    }

    return true;
}

void drawLoadedScreen()
{
    // Reset switches for the current screen
    g_screenSwitches.clear();

    // Start drawing from y=4 to keep UI/legend area untouched
    for (int y = 4; y < g_screen.size(); y++)
    {
        for (int x = 1; x < g_screen[y].size() - 1; x++)
        {
            char c = g_screen[y][x];

            // Create Switch objects directly from screen symbols
            if (c == '/' || c == '\\')
            {
                Switch sw(x + 1, y + 1);

                // Backslash represents an active (ON) switch
                if (c == '\\')
                    sw.toggle();

                g_screenSwitches.push_back(sw);
                sw.draw();
            }
            else
            {
                // Marker for dark room – do not draw
                if (c == 'D' || c == '1' || c == '3')
                    continue;
                // Draw static screen character
                gotoxy(x + 1, y + 1);
                printChar(c);
            }
        }
    }
}

static std::vector<Step> g_steps;
static size_t g_stepIndex = 0;
static std::ofstream g_stepsOut;

/* ---------- SAVE ---------- */

void steps_startSave()
{
    g_stepsOut.open("adv-world.steps");
    g_stepsOut << "# adv-world.steps\n";
}

void steps_save(int time, char key)
{
    if (g_stepsOut.is_open())
        g_stepsOut << time << " " << key << "\n";
}

/* ---------- LOAD ---------- */

void steps_load()
{
    g_steps.clear();
    g_stepIndex = 0;

    std::ifstream in("adv-world.steps");
    std::string line;

    while (std::getline(in, line))
    {
        if (line.empty() || line[0] == '#')
            continue;

        std::istringstream iss(line);
        int t;
        char k;

        if (iss >> t >> k)
            g_steps.push_back({ t, k });
    }
}

char steps_getKey(int time)
{
    if (g_stepIndex < g_steps.size() &&
        g_steps[g_stepIndex].time == time)
    {
        return g_steps[g_stepIndex++].key;
    }
    return 0;
}

bool stepsFinished()
{
    return g_stepIndex >= g_steps.size();
}

void startGameFromFiles()
{
    // reset game time
    g_gameTime = 0;

    // load recorded steps
    steps_load();

    // load expected results ONCE, before the game
    if (g_runMode == RunMode::LOAD_SILENT)
    {
        loadExpectedResults();
    }

    // reset actual events
    resetActualResults();

    // reset players
    p1.reset(7, 9, 3);
    p2.reset(7, 18, 3);

    // input provider
    std::unique_ptr<InputProvider> input = std::make_unique<FileInputProvider>();

    // run the game
    runGame(p1, p2, *input);

    // compare ONLY here
    if (g_runMode == RunMode::LOAD_SILENT)
    {
        compareResults();
    }
}


void steps_endSave()
{
    if (g_stepsOut.is_open())
        g_stepsOut.close();
}


