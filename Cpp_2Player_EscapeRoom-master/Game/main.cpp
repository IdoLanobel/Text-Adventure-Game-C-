#include "menu.h"
#include "run_mode.h"
#include "gameFile.h"

int main(int argc, char** argv)
{
    // sets g_runMode based on command line
    initRunMode(argc, argv);

    // LOAD / LOAD_SILENT: run immediately, no menu
    if (g_runMode == RunMode::LOAD || g_runMode == RunMode::LOAD_SILENT)
    {
        startGameFromFiles();
        return 0;
    }

    // NORMAL / SAVE: regular menu loop
    bool running = true;
    while (running)
    {
        running = open_menu();
    }
    return 0;
}
