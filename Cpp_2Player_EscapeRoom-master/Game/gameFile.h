#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include "utils.h"
#include "Switch.h"
#include "startGame.h"
#include "run_mode.h"
#include "menu.h"
#include <sstream>
#include "gameResult.h"


bool loadScreenFromFile(const std::string& filename);
void drawLoadedScreen();

struct Step
{
    int time;
    char key;
};

void steps_startSave();           
void steps_save(int time, char key);
void steps_load();             
char steps_getKey(int time);    
bool stepsFinished();
void startGameFromFiles();
void steps_endSave();