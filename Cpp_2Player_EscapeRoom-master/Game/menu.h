#pragma once
#include <iostream>
#include <windows.h>
#include <process.h>
#include "utils.h"
#include "startGame.h"

bool open_menu();
void inst_and_keys();
void print_keys();
void print_instruction();

extern Player p1;
extern Player p2;