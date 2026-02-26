#include "startGame.h"

int g_score = 0;
int darkMinX = 69, darkMinY = 12, darkMaxX = 77, darkMaxY = 20;
int g_darkMinX = 0, g_darkMinY = 0, g_darkMaxX = 0, g_darkMaxY = 0;

const int DARK_W = 77 - 69 + 1; // 9
const int DARK_H = 20 - 12 + 1; // 9
char darkMap[DARK_H][DARK_W];
bool g_darkActive = false;
extern std::vector<Switch> g_screenSwitches;
extern int g_legendX, g_legendY;
bool g_exitToMenu = false;

void firstScreen(Player& p1, Player& p2, InputProvider& input)
{
    p1.resetInventory();
    p2.resetInventory();
    bool running = true;
    bool p1InNextStage = false;
    bool p2InNextStage = false;
    bool BothInNextStage = false;
    
    if (g_runMode == RunMode::NORMAL || g_runMode == RunMode::SAVE)
        g_gameTime = 0; // gameTime must reset only on fresh runs, not on LOAD
    g_score = 0; 
    if (g_runMode == RunMode::LOAD || g_runMode == RunMode::LOAD_SILENT)
    {
        loadRiddleReplay(); // must be called before any riddle trigger
    }

    if (g_runMode == RunMode::SAVE)
    { 
        steps_startSave();
        result_start();
    }

    int p2StartY = 18;
  
    if (!loadScreenOrFail(getScreenFileName(1)))
        return;
    printScreen();
    initRoomItems();
    init_riddle_system();
    initPlayersForScreen(p1, p2, START_X, P1_START_Y, START_X, p2StartY);

    Switch sw1(13, 7);
    bool swState[1] = { false };

    Door switchDoor(10, 18, DoorType::SWITCH);
    Door endDoor1(78, 9, DoorType::EXIT);
    Door endDoor2(78, 18, DoorType::EXIT);

    Torch torch(2);
    Bomb bomb;

    int prevX1 = p1.getX();
    int prevY1 = p1.getY();


    while (running)
    {
        
        if (g_runMode == RunMode::NORMAL || g_runMode == RunMode::SAVE)
        {
            if (!handleKeyboardInput(p1, p2, p1InNextStage, p2InNextStage, torch, bomb, input))
            {
                running = false;
                break;  
            }
        }
        else
        {
            handleKeyboardInput(p1, p2, p1InNextStage, p2InNextStage, torch, bomb, input);
        }

        prevX1 = p1.getX();
        prevY1 = p1.getY();

        handlePlayerMovement(p1, p2, p1InNextStage);
        handlePlayerMovement(p2, p1, p2InNextStage);

        updateScreenSwitches(p1, p2);

        updateSwitches(&sw1, swState, 1, p1, p2);

        if (sw1.isOn())
            switchDoor.open();
        else
            switchDoor.draw();

        // P1 END DOOR
        if (!p1InNextStage && p1.getX() == 78 && p1.getY() == 9)
        {
            if (p1.holdingKey())
            {
                endDoor1.draw();
                gotoxy(15, 2);
                std::cout << ' ';
                p1InNextStage = true;
            }
            else
            {
                if (g_runMode == RunMode::NORMAL || g_runMode == RunMode::SAVE)
                {
                    if (!g_silent)
                    {
                        gotoxy(2, 23);
                        std::cout << "The door wiggles... but nope! It needs a key!";
                    }

                    p1.setPosition(prevX1, prevY1);
                    p1.draw();
                    endDoor1.draw();

                    if (!g_silent)
                        Sleep(1000);

                    gotoxy(2, 23);
                    std::cout << "                                                      ";
                }
            }
        }

        prevX1 = p1.getX();
        prevY1 = p1.getY();

        // P2 END DOOR
        if (p2.getX() == 78 && p2.getY() == 18)
        {
            endDoor2.draw();
            p2InNextStage = true;
        }

        bomb.tick(p1, p2, START_X, P1_START_Y, START_X, p2StartY);

        

        if (g_runMode == RunMode::LOAD_SILENT &&
            expectedScreenAtTime(g_gameTime, getScreenFileName(2)))
        {
            BothInNextStage = true;
            running = false;
        }

        if (p1InNextStage && p2InNextStage)
        {
            BothInNextStage = true;
            running = false;
        }

        if (!g_silent)
            Sleep(150);

        if (p1.getLives() <= 0 || p2.getLives() <= 0)
        {
            running = false;
            break;
        }
        if (g_runMode == RunMode::LOAD_SILENT &&
            g_expectedEndTime != -1 &&
            g_gameTime >= g_expectedEndTime)
        {
            flushExpectedLifeEventsUpToTime(g_gameTime); // ensure all life events are emitted
            return;
        }
    }
    if (g_exitToMenu)
        return;

    if (p1.getLives() <= 0 || p2.getLives() <= 0)
    {
        if (g_runMode == RunMode::LOAD_SILENT)
        {
            endscreen();  // LOAD_SILENT must not block on input
        }
        else
        {
            gameOver();
        }
        return;
    }
    if (BothInNextStage)
    {
        result_screen(g_gameTime, getScreenFileName(2));
        return;
    }

}

void secondScreen(Player& p1, Player& p2, InputProvider& input)
{
    p1.resetInventory();
    p2.resetInventory();
    bool running = true;
    bool p1InNextStage = false;
    bool p2InNextStage = false;
    bool BothInNextStage = false;
    bool p1HasBomb = false, p2HasBomb = false;
    int p2StartY = 18;
    if (!loadScreenOrFail(getScreenFileName(2)))
        return;
    printScreen();
    initRoomItems();

    Door doorRoom1(20, 9, DoorType::SWITCH);
    Door endDoor(78, 13, DoorType::EXIT);
    Door wallDoor(40, 13, DoorType::SWITCH);

    Switch sw1(23, 21); 
    Switch sw2(24, 16); 
    Switch switches[2] = { sw1, sw2 };
    bool switchState[2] = { false, false };
    Torch torch(2);
    Bomb bomb;
    
    initPlayersForScreen(p1, p2, START_X, P1_START_Y, START_X, p2StartY);

    while (running)
    {
        
        if (g_runMode == RunMode::NORMAL || g_runMode == RunMode::SAVE)
        {
            if (!handleKeyboardInput(p1, p2, p1InNextStage, p2InNextStage, torch, bomb, input))
            {
                running = false;
                break;
            }
        }
        else
        {
            handleKeyboardInput(p1, p2, p1InNextStage, p2InNextStage, torch, bomb, input);
        }

        handlePlayerMovement(p1, p2, p1InNextStage);
        handlePlayerMovement(p2, p1, p2InNextStage);

        updateScreenSwitches(p1, p2);

        bomb.tick(p1, p2, START_X, P1_START_Y , START_X, p2StartY);

        updateSwitches(switches, switchState, 2, p1, p2);

        switches[0].isOn() ? doorRoom1.open() : doorRoom1.draw();
        switches[1].isOn() ? wallDoor.open() : wallDoor.draw();


        handleEndDoor(p1, p1InNextStage, endDoor);
        handleEndDoor(p2, p2InNextStage, endDoor);

        
        if (g_runMode == RunMode::LOAD_SILENT &&
            expectedScreenAtTime(g_gameTime, getScreenFileName(3)))
        {
            BothInNextStage = true;
            running = false;
        }

        if (p1InNextStage && p2InNextStage)
        {
            BothInNextStage = true;
            running = false;
        }

        if (!g_silent)
            Sleep(150);
        if (p1.getLives() <= 0 || p2.getLives() <= 0)
        {
            running = false;
            break;
        }
        if (g_runMode == RunMode::LOAD_SILENT &&
            g_expectedEndTime != -1 &&
            g_gameTime >= g_expectedEndTime)
        {
            g_testFailed = true;
            g_testFailReason =
                "Reached END TIME (" + std::to_string(g_expectedEndTime) +
                ") while still in screen 2";

            running = false;
        }
    }
    
    if (g_exitToMenu)
        return;

    if (p1.getLives() <= 0 || p2.getLives() <= 0)
    {
        if (g_runMode == RunMode::LOAD_SILENT)
        {
            endscreen(); 
        }
        else
        {
            gameOver(); 
        }
        return;
    }
    if (BothInNextStage)
    {
        result_screen(g_gameTime, getScreenFileName(3));
        return;
    }
}

void thirdScreen(Player& p1, Player& p2, InputProvider& input)
{
    p1.resetInventory();
    p2.resetInventory();
    bool running = true;
    bool p1InNextStage = false;
    bool p2InNextStage = false;
    bool BothInNextStage = false;
    int p2StartY=20;

    if (!loadScreenOrFail(getScreenFileName(3)))
        return;
    printScreen();
    initRoomItems();

    setupThirdScreenPortals();

    if (g_runMode == RunMode::NORMAL || g_runMode == RunMode::SAVE)
    {
        gotoxy(2, 23);
        std::cout << "What was the answer to the third riddle in the first room? (use switches??)";
    }

    // SWITCHES
    Switch sw[5] = {
        Switch(6,5), Switch(9,5), Switch(12,5),
        Switch(15,5), Switch(18,5)
    };
    bool onSwitch[5] = { false };

    // DOORS
    Door puzzleDoor(23, 8, DoorType::SWITCH);
    Door endDoor1(59, 13, DoorType::EXIT);
    Door endDoor2(59, 14, DoorType::EXIT);

    Torch torch(2);
    Bomb bomb;

    initPlayersForScreen(p1, p2, START_X, P1_START_Y, START_X, p2StartY);

    Spring spring1(5, 18, 4, Direction::RIGHT);
    Spring spring2(50, 16, 5, Direction::RIGHT);
    Spring spring3(50, 20, 4, Direction::RIGHT);

    // DARK
  for (int y = 0; y < DARK_H; y++)
    {
        for (int x = 0; x < DARK_W; x++)
        {
            darkMap[y][x] = readFromScreen(darkMinX + x, darkMinY + y);
        }
    }

    g_darkMinX = darkMinX;
    g_darkMinY = darkMinY;
    g_darkMaxX = darkMaxX;
    g_darkMaxY = darkMaxY;
    g_darkActive = true;

    while (running)
    {

        if (g_runMode == RunMode::NORMAL || g_runMode == RunMode::SAVE)
        {
            if (!handleKeyboardInput(p1, p2, p1InNextStage, p2InNextStage, torch, bomb, input))
            {
                running = false;
                break;
            }
        }
        else
        {
            handleKeyboardInput(p1, p2, p1InNextStage, p2InNextStage, torch, bomb, input);
        }

        handlePlayerMovement(p1, p2, p1InNextStage);
        handlePlayerMovement(p2, p1, p2InNextStage);

        updateSwitches(sw, onSwitch, 5, p1, p2);

        bomb.tick(p1, p2, START_X, P1_START_Y, START_X, p2StartY);

        spring1.update(p1); spring1.update(p2);
        spring2.update(p1); spring2.update(p2);
        spring3.update(p1); spring3.update(p2);

        if (Switch::checkBinaryCode(sw, 5, 25))
        {
            puzzleDoor.open();
            gotoxy(2, 23);
            std::cout << "                                                                            ";
        }
        else
        {
            puzzleDoor.draw();
            if (g_runMode == RunMode::NORMAL || g_runMode == RunMode::SAVE)
    {
        gotoxy(2, 23);
        std::cout << "What was the answer to the third riddle in the first room? (use switches??)";
    }
        }

        torch.clearDarkArea(darkMinX, darkMinY, darkMaxX, darkMaxY);
        torch.applyLight(darkMinX, darkMinY, darkMaxX, darkMaxY, p1);
        torch.applyLight(darkMinX, darkMinY, darkMaxX, darkMaxY, p2);
        torch.applyLightFromTorch(darkMinX, darkMinY, darkMaxX, darkMaxY);

        if (p1.holdingTorch()) { gotoxy(15, 2);  printChar('!'); }
        if (p2.holdingTorch()) { gotoxy(55, 2); printChar('!');}

        if (!p1InNextStage) p1.draw();
        if (!p2InNextStage) p2.draw();

        // p1 crosses end door
        if ((!p1InNextStage && p1.getX() == 59 && p1.getY() == 13) ||
            (!p1InNextStage && p1.getX() == 59 && p1.getY() == 14))
        {
            p1.setPosition(81, 26);
            gotoxy(p1.getX(), p1.getY());  
            std::cout << ' ';
            endDoor1.draw();
            endDoor2.draw();
            p1.dropKey();
            removeKeyFromInventory(1);
            p1InNextStage = true;
        }

        // p2 crosses end door
        if ((!p2InNextStage && p2.getX() == 59 && p2.getY() == 13) ||
            (!p2InNextStage && p2.getX() == 59 && p2.getY() == 14))
        {
            p2.setPosition(81, 26);
            gotoxy(p2.getX(), p2.getY());
            std::cout << ' ';
            endDoor1.draw();
            endDoor2.draw();
            p2InNextStage = true;
        }

        // both crossed go to end screen
        if (p1InNextStage && p2InNextStage)
        {
            BothInNextStage = true;
            running = false;
        }

        if (!g_silent)
            Sleep(150);
        if (p1.getLives() <= 0 || p2.getLives() <= 0)
        {
            running = false;
            break;
        }
        if (g_runMode == RunMode::LOAD_SILENT &&
            g_expectedEndTime != -1 &&
            g_gameTime >= g_expectedEndTime)
        {
            flushExpectedLifeEventsUpToTime(g_gameTime);
            return;
        }
    }

    if (g_exitToMenu)
        return;

    g_darkActive = false;

    if (p1.getLives() <= 0 || p2.getLives() <= 0)
    {
        if (g_runMode == RunMode::LOAD_SILENT)
        {
            endscreen(); 
        }
        else
        {
            gameOver(); 
        }
        return;
    }

    if (BothInNextStage)
    {
        return;
    }
}

void endscreen()
{
    result_end_game(g_gameTime, g_score); // end event must be emitted exactly once per run

    if (g_runMode == RunMode::SAVE)
    {
        result_end();
        steps_endSave();
    }

    if (g_runMode == RunMode::LOAD_SILENT)
        return;

    clrscr();
    drawFrame();
    gotoxy(19, 9);
    std::cout << "Congratulations! You have completed the game!";
    gotoxy(19, 14);
    std::cout << "Your Score is : " << g_score;

    g_score = 0; // resetting here affects any logic after returning to menu

    if (g_runMode == RunMode::NORMAL || g_runMode == RunMode::SAVE)
    {
        gotoxy(19, 18);
        std::cout << "Press any key to return to the Main Menu";
        _getch(); 
        clrscr();
        drawFrame();
    }
    else if (g_runMode == RunMode::LOAD)
    {
        gotoxy(1, 25);
        std::cout << std::endl;  // keeps console output consistent for tests
    }
}

void gameOver()
{
    result_end_game(g_gameTime, g_score); // game over must be recorded same as endscreen

    if (g_runMode == RunMode::SAVE)
    {
        result_end();
        steps_endSave();
    }

    if (g_runMode == RunMode::LOAD_SILENT) // must exit immediately in silent replay
        return;

    clrscr();
    drawFrame();
    gotoxy(19, 10);
    std::cout << "GAME OVER (HOW DID YOU MANAGE TO LOSE?)";

    if (g_runMode == RunMode::NORMAL || g_runMode == RunMode::SAVE)
    {
        gotoxy(19, 15);
        std::cout << "PRESS ANY BUTTON TO RETURN TO MAIN MENU";
        _getch();
    }
    else if (g_runMode == RunMode::LOAD)
    {
        gotoxy(1, 25);
        std::cout << std::endl; // avoids hanging output in LOAD mode
    }
}

static void handlePlayerMovement(Player& p ,Player& other, bool& inNextStage)
{
    if (!inNextStage)
        p.move(other);
}

void handleKeyDrop(Player& p,int playerNum,char dropKey,char keyPressed)
{
    if ((keyPressed != dropKey && keyPressed != toupper(dropKey)) ||
        !p.holdingKey())
        return;

    int dx = 0, dy = 0;

    if (p.pressedDirection(Direction::UP))            dy = -1;
    else if (p.pressedDirection(Direction::DOWN))     dy = 1;
    else if (p.pressedDirection(Direction::LEFT))     dx = -1;
    else if (p.pressedDirection(Direction::RIGHT))    dx = 1;

    if (dx == 0 && dy == 0)
        return;

    int dropX = p.getX() - dx;
    int dropY = p.getY() - dy;

    if (readFromScreen(dropX, dropY) != ' ')
        return;

    Key::addGroundKey(dropX, dropY);

    gotoxy(dropX, dropY);
    printChar('K');

    if (g_darkActive &&
        dropX >= g_darkMinX && dropX <= g_darkMaxX &&
        dropY >= g_darkMinY && dropY <= g_darkMaxY)
    {
        darkMap[dropY - g_darkMinY][dropX - g_darkMinX] = 'K';
    }

    p.dropKey();
    removeKeyFromInventory(playerNum);
}

void handleTorchDrop(Player& p, int playerNum, char dropKey, char keyPressed, Torch& torch)
{
    if ((keyPressed != dropKey && keyPressed != toupper(dropKey)) ||
        !p.holdingTorch())
        return;

    int dx = 0, dy = 0;

    if (p.pressedDirection(Direction::UP))            dy = -1;
    else if (p.pressedDirection(Direction::DOWN))     dy = 1;
    else if (p.pressedDirection(Direction::LEFT))     dx = -1;
    else if (p.pressedDirection(Direction::RIGHT))    dx = 1;


    if (dx == 0 && dy == 0)
        return;


    int dropX = p.getX() - dx;
    int dropY = p.getY() - dy;

    if (readFromScreen(dropX, dropY) != ' ')
        return;

    Torch::addGroundTorch(dropX, dropY);

    gotoxy(dropX, dropY);
    printChar('!');

    if (g_darkActive &&
        dropX >= g_darkMinX && dropX <= g_darkMaxX &&
        dropY >= g_darkMinY && dropY <= g_darkMaxY)
    {
        darkMap[dropY - g_darkMinY][dropX - g_darkMinX] = '!';
    }
    p.dropTorch();
    removeTorchFromInventory(playerNum);
}

static bool checkGameOver(Player& p1, Player& p2)
{
    return (p1.getLives() <= 0 || p2.getLives() <= 0);
}

static void handleEndDoor(Player& p, bool& inNextStage, Door& door)
{
    if (!inNextStage && p.getX() == door.getX() && p.getY() == door.getY())
    {
        p.setPosition(81, 26);
        gotoxy(p.getX(), p.getY());
        std::cout << ' ';
        door.draw();
        inNextStage = true;
    }
}

void draw_inventory_riddle(int legendX, int legendY)
{
    const int WIDTH = 80;
    int scoreX = legendX + (80 / 2) - 4;
    int scoreY = legendY + 1;

    gotoxy(legendX, legendY);
    printChar('$');
    std::cout << " Inventory:";

    gotoxy(legendX + WIDTH / 2, legendY);
    printChar('&');
    std::cout << " Inventory:";

    gotoxy(legendX + WIDTH / 2 - 1, legendY);
    std::cout << "|";

    gotoxy(legendX, legendY + 2);
    for (int i = 0; i < WIDTH - 2; i++)
        std::cout << "-";

    gotoxy(scoreX, scoreY);
    std::cout << "SCORE: " << g_score << "   ";

}

bool pauseMenu()
{
    if (g_runMode == RunMode::LOAD_SILENT)
        return true;    
    gotoxy(27, 23);
    std::cout << "===== GAME PAUSED =====";

    gotoxy(2, 24);
    std::cout << " Press ESC to continue                            Press H  to return to menu";

    while (true)
    {
        if (_kbhit())
        {
            char key = _getch();

            if (key == 27) // ESC
            {
                for (int i = 23; i <= 24; i++)
                {
                    gotoxy(3, i);
                    std::cout << "                                                                             ";
                }
                return true;
            }
            if (key == 'h' || key == 'H') // back to menu
            {
                g_exitToMenu = true;
                clrscr();
                drawFrame();
                return false;
            }
        }
    }
}

void printScreen()
{
    if (g_runMode == RunMode::LOAD_SILENT)
        return;

    clrscr();
    hideCursor();

    drawFrame();
    drawLoadedScreen();
    draw_inventory_riddle(g_legendX, g_legendY);
}

bool isWallAtSecondScrn(int x, int y)
{
    // room wall boundries
    if (x <= 1 || x >= 80 || y <= 4 || y >= 22)
        return true;
    if (x == 40 && y >= 5 && y <= 21 && y != 13)
        return true;
    if (x == 28 && (y < 15 || y > 17))
        return true;
    if (y == 9 && x >= 40 && x <= 78)
        return true;
    if (y == 17 && x >= 40 && x <= 78)
        return true;

    return false;
}

void setupThirdScreenPortals()
{
    static Portal port1in(3, 13, '{');
    static Portal port1out(76, 8, '}');
    port1in.setLinkedPortal(&port1out);
    port1out.setLinkedPortal(&port1in);

    static Portal port2in(61, 8, '{');
    static Portal port2out(59, 8, '}');
    port2in.setLinkedPortal(&port2out);
    port2out.setLinkedPortal(&port2in);

    static Portal port3in(50, 8, '{');
    static Portal port3out(37, 8, '}');
    port3in.setLinkedPortal(&port3out);
    port3out.setLinkedPortal(&port3in);

    static Portal port4in(28, 8, '{');
    static Portal port4out(48, 8, '}');
    port4in.setLinkedPortal(&port4out);
    port4out.setLinkedPortal(&port4in);

    static Portal port5in(28, 10, '{');
    static Portal port5out(37, 17, '}');
    port5in.setLinkedPortal(&port5out);
    port5out.setLinkedPortal(&port5in);

    static Portal port6in(28, 17, '{');
    port6in.setLinkedPortal(&port1out);

    static Portal port7in(37, 19, '}');
    static Portal port7out(39, 17, '{');
    port7in.setLinkedPortal(&port7out);
    port7out.setLinkedPortal(&port7in);

    static Portal port8in(48, 17, '}');
    static Portal port8out(50, 18, '{');
    port8in.setLinkedPortal(&port8out);
    port8out.setLinkedPortal(&port8in);

    static Portal port9in(48, 19, '}');
    port9in.setLinkedPortal(&port2in);

    static Portal port10in(39, 19, '{');
    port10in.setLinkedPortal(&port2out);

    static Portal port11in(39, 8, '{');
    static Portal port11out(59, 10, '}');
    port11in.setLinkedPortal(&port11out);
    port11out.setLinkedPortal(&port11in);

    static Portal port12in(48, 10, '}');
    port12in.setLinkedPortal(&port1in);

    static Portal port14in(39, 10, '{');
    static Portal port14out(37, 10, '}');
    port14in.setLinkedPortal(&port14out);
    port14out.setLinkedPortal(&port14in);

    static Portal port15in(28, 19, '{');
    port15in.setLinkedPortal(&port14out);

    static Portal port16in(50, 10, '{');
    port16in.setLinkedPortal(&port11out);

    static Portal portF1in(67, 17, '}');
    static Portal portF1out(28, 13, '{');
    portF1in.setLinkedPortal(&portF1out);
    portF1out.setLinkedPortal(&portF1in);

    static Portal portF2in(67, 19, '}');
    static Portal portF2out(28, 14, '{');
    portF2in.setLinkedPortal(&portF2out);
    portF2out.setLinkedPortal(&portF2in);

    static Portal portSecret(76, 19, '}');
    portSecret.setLinkedPortal(&port8out);
}

void initRoomItems()
{
    Key::clearGroundKeys();
    Bomb::clearGroundBombs();
    Torch::clearGroundTorches();

    for (int y = 0; y < 25; y++)
    {
        for (int x = 0; x < 80; x++)
        {
            char c = readFromScreen(x, y);

            if (c == 'K') Key::addGroundKey(x, y);
            else if (c == '@') Bomb::addGroundBomb(x, y);
            else if (c == '!') Torch::addGroundTorch(x, y);
        }
    }
}

void updateScreenSwitches(Player& p1, Player& p2)
{
    // Tracks whether each switch was pressed in the previous frame
    static std::vector<bool> wasOn;

    // Resize tracking vector if number of switches changed
    if (wasOn.size() != g_screenSwitches.size())
        wasOn.assign(g_screenSwitches.size(), false);

    for (size_t i = 0; i < g_screenSwitches.size(); i++)
    {
        // Check if any player is currently on this switch
        bool nowOn =
            g_screenSwitches[i].isAt(p1.getX(), p1.getY()) ||
            g_screenSwitches[i].isAt(p2.getX(), p2.getY());

        // Toggle only on entry, not while standing
        if (nowOn && !wasOn[i])
            g_screenSwitches[i].toggle();

        wasOn[i] = nowOn;

        // Redraw switch when no player is on it
        if (!nowOn)
            g_screenSwitches[i].draw();
    }
}

void updateSwitches(Switch* switches, bool* wasOn, int count, Player& p1, Player& p2)
{
    for (int i = 0; i < count; i++)
    {
        bool nowOn =
            switches[i].isAt(p1.getX(), p1.getY()) ||
            switches[i].isAt(p2.getX(), p2.getY());

        if (nowOn && !wasOn[i])
            switches[i].toggle();

        wasOn[i] = nowOn;

        if (!nowOn)
            switches[i].draw();
    }
}

bool handleKeyboardInput(Player& p1, Player& p2,bool& p1InNextStage, bool& p2InNextStage,Torch& torch, Bomb& bomb,InputProvider& input)
{
    //  POLYMORPHIC INPUT 
    char key = input.getKey(g_gameTime);

    if (g_runMode == RunMode::SAVE && key != 0)
    {
        steps_save(g_gameTime, key);
    }
    g_gameTime++;


    if (key == 0)
        return true;   // no input this cycle

    /* ---------- ESC (blocked in LOAD modes) ---------- */
    if (key == 27 && (g_runMode == RunMode::NORMAL || g_runMode == RunMode::SAVE))
    {
        gotoxy(2, 23);
        std::cout << "                                                                            ";
        if (!pauseMenu())
            return false;
        return true;
    }

    /* ---------- P1 bomb place ---------- */
    if ((key == 'e' || key == 'E') && p1.holdingBomb())
    {
        bomb.place(p1.getX(), p1.getY());
        p1.dropBomb();
        removeBombFromInventory(1);
        return true;
    }

    /* ---------- P2 bomb place ---------- */
    if ((key == 'o' || key == 'O') && p2.holdingBomb())
    {
        bomb.place(p2.getX(), p2.getY());
        p2.dropBomb();
        removeBombFromInventory(2);
        return true;
    }

    /* ---------- P1 input ---------- */
    if (!p1InNextStage)
    {
        handleKeyDrop(p1, 1, 'e', key);
        handleTorchDrop(p1, 1, 'e', key, torch);
        p1.handleKey(key);
    }

    /* ---------- P2 input ---------- */
    if (!p2InNextStage)
    {
        handleKeyDrop(p2, 2, 'o', key);
        handleTorchDrop(p2, 2, 'o', key, torch);
        p2.handleKey(key);
    }

    return true;
}

void initPlayersForScreen(Player& p1, Player& p2, int p1StartX, int p1StartY, int p2StartX, int p2StartY)
{
    p1.setPosition(p1StartX, p1StartY);
    p2.setPosition(p2StartX, p2StartY);

    p1.setBounds(B_MIN_X ,B_MAX_X ,B_MIN_Y , B_MAX_Y);
    p2.setBounds(B_MIN_X, B_MAX_X, B_MIN_Y, B_MAX_Y);

    p1.draw();
    p2.draw();

    p1.printLives();
    p2.printLives();
}

bool loadScreenOrFail(const std::string& filename)
{
    if (loadScreenFromFile(filename))
        return true;

    gotoxy(ERROR_X, ERROR_Y);

    std::cout << "ERROR: " << filename << " not found";
    Sleep(2000);
    return false;
}

std::string getScreenFileName(int index)
{
    char buf[64];
    sprintf_s(buf, "adv-world_%02d.screen", index);
    return std::string(buf);
}


// ---- EX2 fix: dynamic rooms support ----

static bool screenExists(const std::string& filename)
{
    std::ifstream f(filename);
    return f.is_open();
}

void runGame(Player& p1, Player& p2, InputProvider& input)
{
    g_exitToMenu = false;
    for (int screenIndex = 1; ; screenIndex++)
    {
        if (!screenExists(getScreenFileName(screenIndex)))
            break;

        runScreenByIndex(screenIndex, p1, p2, input);

        if (g_exitToMenu)
            return;

        if (p1.getLives() <= 0 || p2.getLives() <= 0)
            return;
    }

    // No more screens, print end screen
    endscreen();
}

static void runScreenByIndex(int index, Player& p1, Player& p2, InputProvider& input)
{
    p1.resetInventory();
    p2.resetInventory();

    switch (index)
    {
    case 1:
        firstScreen(p1, p2, input);
        break;
    case 2:
        secondScreen(p1, p2, input);
        break;
    case 3:
        thirdScreen(p1, p2, input);
        break;
    default:
        genericScreen(p1, p2, input, index);
        break;
    }
}

static void genericScreen(Player& p1, Player& p2, InputProvider& input, int screenIndex)
{
    bool running = true;
    bool p1InNextStage = false;
    bool p2InNextStage = false;
    bool exitDoorCleared = false;

    const int p2StartY = 18;

    if (!loadScreenOrFail(getScreenFileName(screenIndex)))
        return;

    printScreen();
    initRoomItems();
    initPlayersForScreen(p1, p2, START_X, P1_START_Y, START_X, p2StartY);

    int exitX = -1, exitY = -1;

    for (int y = 0; y < 25; y++)
    {
        for (int x = 0; x < 80; x++)
        {
            if (readFromScreen(x, y) == '7')
            {
                exitX = x;
                exitY = y;
                break;
            }
        }
    }

    while (running)
    {
        Torch torch(2);
        Bomb bomb;

        if (g_runMode == RunMode::NORMAL || g_runMode == RunMode::SAVE)
        {
            if (!handleKeyboardInput(p1, p2, p1InNextStage, p2InNextStage, torch, bomb, input))
                return;
        }
        else
        {
            handleKeyboardInput(p1, p2, p1InNextStage, p2InNextStage, torch, bomb, input);
        }

        handlePlayerMovement(p1, p2, p1InNextStage);
        handlePlayerMovement(p2, p1, p2InNextStage);

        // --- EXIT door '7' ---
        if (exitX != -1)
        {
            if (!p1InNextStage && p1.getX() == exitX && p1.getY() == exitY)
            {
                p1InNextStage = true;
                p1.setPosition(81, 26);
                gotoxy(81, 26);
                printChar(' ');
            }
               
            if (!p2InNextStage && p2.getX() == exitX && p2.getY() == exitY)
            {
                p2InNextStage = true;
                p2.setPosition(81, 26);
                gotoxy(81, 26);
                printChar(' ');
            }
            if (!p1InNextStage) p1.draw();
            if (!p2InNextStage) p2.draw();
            if (exitX != -1)
            {
                gotoxy(exitX, exitY);
                printChar('7');
            }
        }

        if (p1InNextStage && p2InNextStage)
            return;

        updateScreenSwitches(p1, p2);

        if (!g_silent)
            Sleep(150);

        if (p1.getLives() <= 0 || p2.getLives() <= 0)
            return;

        if (g_runMode == RunMode::LOAD_SILENT &&
            g_expectedEndTime != -1 &&
            g_gameTime >= g_expectedEndTime)
        {
            return;
        }
    }

    if (g_exitToMenu)
        return;
}
