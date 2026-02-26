#pragma once
#include <cstring>

enum class RunMode
{
    NORMAL,
    SAVE,
    LOAD,
    LOAD_SILENT
};

extern RunMode g_runMode;
extern int g_gameTime;

void initRunMode(int argc, char** argv);