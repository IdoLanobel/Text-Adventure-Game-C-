#include "run_mode.h"


RunMode g_runMode = RunMode::NORMAL;
int g_gameTime = 0;

extern bool g_silent;

void initRunMode(int argc, char** argv)
{
    g_runMode = RunMode::NORMAL;
    g_silent = false;

    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-save") == 0)
            g_runMode = RunMode::SAVE;

        else if (strcmp(argv[i], "-load") == 0)
            g_runMode = RunMode::LOAD;

        else if (strcmp(argv[i], "-silent") == 0 && g_runMode == RunMode::LOAD)
        {
            g_runMode = RunMode::LOAD_SILENT;
            g_silent = true;
        }
    }
}