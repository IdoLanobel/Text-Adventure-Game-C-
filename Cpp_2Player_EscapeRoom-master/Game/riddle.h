#pragma once

#include "utils.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <conio.h>
#include <string>
#include <fstream>
#include "run_mode.h"
#include "Point.h"
#include "Player.h"
#include "gameResult.h"

class riddle {
private:
    std::string question;
    std::string options[3];
    int correct;

public:
    riddle() = default;

    riddle(const std::string& q,
        const std::string& o1,
        const std::string& o2,
        const std::string& o3,
        int correctIndex);

    bool ask();
    bool forceSolve(bool shouldSolve);
    void clear();
    const std::string& getQuestion() const;
};


// טוען חידות מהקובץ riddles.txt
void loadRiddlesFromFile(const std::string& filename);

// אתחול מערכת החידות (נקרא מה־screen)
void init_riddle_system();

// בדיקה אם שחקן דרך על חידה
bool check_riddle_trigger(int nextX, int nextY, Player& p);

void loadRiddleReplay();

int getRiddleReplayCount();