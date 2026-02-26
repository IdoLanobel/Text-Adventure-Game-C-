#pragma once
#include <fstream>
#include <string>
#include "gameEvent.h"
#include <vector>
#include "run_mode.h"

extern int g_expectedEndTime;
extern bool g_expectedGameOver;

extern std::vector<GameEvent> g_expectedEvents;
extern std::vector<GameEvent> g_actualEvents;
extern int g_expectedEndTime;
extern bool g_expectedGameOver;
extern bool g_testFailed;
extern std::string g_testFailReason;

/* ---------- lifecycle ---------- */

// Open adv-world.result (called at game start in SAVE mode)
void result_start();

// Close adv-world.result (called at game end in SAVE mode)
void result_end();

/* ---------- events ---------- */

// Screen transition event
void result_screen(int time, const std::string& screenFile);

// Life lost event
void result_life(int time, int player, int remainingLives);

// Riddle event
void result_riddle(int time,
    int player,
    const std::string& question,
    const std::string& answer,
    bool correct);

// Game end event
void result_end_game(int time, int score);
void loadExpectedResults();

void resetActualResults();
bool expectedScreenAtTime(int time, const std::string& screenFile);
void flushExpectedLifeEventsUpToTime(int time);