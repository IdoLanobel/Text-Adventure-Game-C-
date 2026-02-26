#pragma once
#include <iostream>
#include <windows.h>
#include <process.h>
#include <conio.h>
#include "ConsoleColor.h"
#define COUT_CHAR(c) printChar(c)

extern bool g_silent;

void gotoxy(int x, int y);
void clrscr();
void drawFrame();
void hideCursor();
char readFromScreen(int x, int y);
void printChar(char c);

extern bool g_useColors;

