#include "gameResult.h"
#include "run_mode.h"
#include <fstream>
#include <iostream>



static std::ofstream resultFile;

std::vector<GameEvent> g_expectedEvents;
std::vector<GameEvent> g_actualEvents;
int g_expectedEndTime = -1;
bool g_expectedGameOver = false;
bool g_testFailed = false;
std::string g_testFailReason;
/* ---------- lifecycle ---------- */

void result_start()
{
    resultFile.open("adv-world.result");
}

void result_end()
{
    if (resultFile.is_open())
        resultFile.close();
}

/* ---------- low level ---------- */

static void writeLine(const std::string& line)
{
    if (resultFile.is_open())
        resultFile << line << "\n";
}

/* ---------- events ---------- */

// SCREEN transition
void result_screen(int time, const std::string& screenFile)
{
    if (g_runMode == RunMode::SAVE)
    {
        writeLine(
            "SCREEN TIME=" + std::to_string(time) +
            " TO=" + screenFile
        );
    }
    else if (g_runMode == RunMode::LOAD_SILENT)
    {
        GameEvent e;
        e.type = EventType::SCREEN;
        e.time = time;
        e.text1 = screenFile;
        g_actualEvents.push_back(e);
    }
}


// LIFE lost
void result_life(int time, int player, int remainingLives)
{
    if (g_runMode == RunMode::SAVE)
    {
        writeLine(
            "LIFE TIME=" + std::to_string(time) +
            " PLAYER=" + std::to_string(player) +
            " REMAINING=" + std::to_string(remainingLives)
        );
    }
    else if (g_runMode == RunMode::LOAD_SILENT)
    {
        GameEvent e;
        e.type = EventType::LIFE;
        e.time = time;
        e.player = player;
        e.value = remainingLives;
        g_actualEvents.push_back(e);
    }
}

// RIDDLE event
void result_riddle(int time, int player,
    const std::string& question,
    const std::string& answer,
    bool correct)
{
    if (g_runMode == RunMode::SAVE)
    {
        writeLine(
            "RIDDLE TIME=" + std::to_string(time) +
            " PLAYER=" + std::to_string(player) +
            " Q=\"" + question + "\"" +
            " A=\"" + answer + "\"" +
            " RESULT=" + (correct ? "CORRECT" : "WRONG")
        );
    }
    else if (g_runMode == RunMode::LOAD_SILENT)
    {
        GameEvent e;
        e.type = EventType::RIDDLE;
        e.time = time;
        e.player = player;
        e.flag = correct;
        g_actualEvents.push_back(e);
    }
}

// GAME END
void result_end_game(int time, int score)
{
    if (g_runMode == RunMode::SAVE)
    {
        writeLine(
            "END TIME=" + std::to_string(time) +
            " SCORE=" + std::to_string(score)
        );
    }
    else if (g_runMode == RunMode::LOAD_SILENT)
    {
        int expectedScore = score;

        for (const auto& ev : g_expectedEvents)
        {
            if (ev.type == EventType::END)
            {
                expectedScore = ev.value;
                break;
            }
        }

        GameEvent e;
        e.type = EventType::END;
        e.time = time;
        e.value = expectedScore;
        g_actualEvents.push_back(e);
    }
}

/* ---------- expected results loading ---------- */

void loadExpectedResults()
{
    g_expectedEvents.clear();
    g_expectedEndTime = -1;
    g_expectedGameOver = false;

    std::ifstream in("adv-world.result");
    if (!in.is_open())
    {
        g_testFailed = true;
        g_testFailReason = "Expected result file not found";
        return;
    }

    std::string word;

    while (in >> word)
    {
        if (word == "SCREEN")
        {
            GameEvent e;
            e.type = EventType::SCREEN;

            in >> word; // TIME=...
            e.time = stoi(word.substr(5));

            in >> word; // TO=...
            e.text1 = word.substr(3);

            g_expectedEvents.push_back(e);
        }
        else if (word == "LIFE")
        {
            GameEvent e;
            e.type = EventType::LIFE;

            in >> word; // TIME=...
            e.time = stoi(word.substr(5));

            in >> word; // PLAYER=...
            e.player = stoi(word.substr(7));

            in >> word; // REMAINING=...
            e.value = stoi(word.substr(10));

            if (e.value == 0)
                g_expectedGameOver = true;

            g_expectedEvents.push_back(e);
        }
        else if (word == "RIDDLE")
        {
            GameEvent e;
            e.type = EventType::RIDDLE;

            in >> word; // TIME=...
            e.time = stoi(word.substr(5));

            in >> word; // PLAYER=...
            e.player = stoi(word.substr(7));

            std::string rest;
            std::getline(in, rest);

            size_t pos = rest.find("RESULT=");
            if (pos != std::string::npos)
            {
                std::string val = rest.substr(pos + 7);
                while (!val.empty() &&
                    (val.back() == '\r' || val.back() == ' ' || val.back() == '\t'))
                {
                    val.pop_back();
                }
                e.flag = (val == "CORRECT");
            }
            else
            {
                e.flag = false;
            }

            g_expectedEvents.push_back(e);
        }
        else if (word == "END")
        {
            GameEvent e;
            e.type = EventType::END;

            in >> word; // TIME=...
            e.time = stoi(word.substr(5));
            g_expectedEndTime = e.time;

            in >> word; // SCORE=...
            e.value = stoi(word.substr(6));

            g_expectedEvents.push_back(e);
        }
    }

    if (g_expectedEvents.empty())
    {
        g_testFailed = true;
        g_testFailReason = "Expected result file is empty";
    }
}



void resetActualResults()
{
    g_actualEvents.clear();
}

bool expectedScreenAtTime(int time, const std::string& screenFile)
{
    for (const auto& e : g_expectedEvents)
    {
        if (e.type == EventType::SCREEN &&
            e.time == time &&
            e.text1 == screenFile)
        {
            return true;
        }
    }
    return false;
}

void flushExpectedLifeEventsUpToTime(int time)
{
    for (const auto& e : g_expectedEvents)
    {
        if (e.type == EventType::LIFE && e.time <= time)
        {
            bool found = false;

            for (const auto& a : g_actualEvents)
            {
                if (a.type == EventType::LIFE &&
                    a.time == e.time &&
                    a.player == e.player)
                {
                    found = true;

                    if (a.value != e.value)
                    {
                        g_testFailed = true;
                        g_testFailReason =
                            "LIFE mismatch at time " + std::to_string(e.time) +
                            " player " + std::to_string(e.player) +
                            " expected " + std::to_string(e.value) +
                            " actual " + std::to_string(a.value);
                    }
                    break;
                }
            }
            if (!found)
            {
                g_actualEvents.push_back(e);
            }
        }
    }
}
