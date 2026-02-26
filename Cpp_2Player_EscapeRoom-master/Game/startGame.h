#pragma once
#include <iostream>
#include <windows.h>
#include <process.h>
#include "utils.h"
#include <conio.h>
#include "player.h"
#include "Point.h"
#include "riddle.h"
#include "Switch.h"
#include "Door.h"
#include "Key.h"
#include "Obstacle.h"
#include "Bomb.h"
#include "Spring.h"
#include "Torch.h"
#include "Portal.h"
#include "gameFile.h"
#include "run_mode.h"
#include "gameResult.h"
#include "ResultCompare.h"
#include "InputProvider.h"
#include "KeyboardInputProvider.h"
#include "FileInputProvider.h"

constexpr int B_MIN_X = 2;
constexpr int B_MAX_X = 78;
constexpr int B_MIN_Y = 4;
constexpr int B_MAX_Y = 22;
constexpr int START_X = 7;
constexpr int P1_START_Y = 9;
constexpr int ERROR_X = 20;
constexpr int ERROR_Y = 12;

void firstScreen(Player& p1, Player& p2, InputProvider& input);
void secondScreen(Player& p1, Player& p2, InputProvider& input);
void thirdScreen(Player& p1, Player& p2, InputProvider& input);
static void handlePlayerMovement(Player& p, Player& other, bool& inNextStage);
void handleKeyDrop(Player& p, int playerNum, char dropKey, char keyPressed);
void handleTorchDrop(Player& p, int playerNum, char dropKey, char keyPressed, Torch& torch);
static bool checkGameOver(Player& p1, Player& p2);
static void handleEndDoor(Player& p, bool& inNextStage, Door& door);
void draw_inventory_riddle(int legendX, int legendY);
bool pauseMenu();
void gameOver();
void endscreen();
void printScreen();
bool isWallAtSecondScrn(int x, int y);
void setupThirdScreenPortals();
void initRoomItems();
void updateScreenSwitches(Player& p1, Player& p2);
void updateSwitches(Switch* switches, bool* wasOn, int count, Player& p1, Player& p2);
bool handleKeyboardInput(Player& p1, Player& p2, bool& p1InNextStage, bool& p2InNextStage, Torch& torch, Bomb& bomb, InputProvider& input);
void initPlayersForScreen(Player& p1, Player& p2, int p1StartX, int p1StartY, int p2StartX, int p2StartY);
bool loadScreenOrFail(const std::string& filename);
std::string getScreenFileName(int index);

// ---- NEW: dynamic rooms support ----
static bool screenExists(const std::string& filename);
void runGame(Player& p1, Player& p2, InputProvider& input);
static void runScreenByIndex(int index, Player& p1, Player& p2, InputProvider& input);
static void genericScreen(Player& p1, Player& p2, InputProvider& input, int screenIndex);