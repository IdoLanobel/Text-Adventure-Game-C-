#include "utils.h"
using namespace std;

bool g_silent = false;

//  From Tirgul 2 , START
void gotoxy(int x, int y)
{
    if (g_silent)
        return;
	HANDLE hConsoleOutput;
	COORD dwCursorPosition;
	cout.flush();
	dwCursorPosition.X = x;
	dwCursorPosition.Y = y;
	hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleCursorPosition(hConsoleOutput, dwCursorPosition);
}

void clrscr()
{
    if (g_silent)
        return;

	system("cls");
}
// END

void drawFrame()
{
    const int WIDTH = 80;
    const int HEIGHT = 25;
    gotoxy(1, 1);
    for (int i = 0; i < WIDTH; i++)
        std::cout << "_";
    for (int y = 2; y < HEIGHT; y++)
    {
        gotoxy(1, y);
        std::cout << "|";
        gotoxy(WIDTH, y);
        std::cout << "|";
    }
    gotoxy(1, HEIGHT);
    for (int i = 0; i < WIDTH; i++)
        std::cout << "-";
}

void hideCursor() // From tirgul kita
{
    HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO curInfo;
    GetConsoleCursorInfo(hStdOut, &curInfo);
    curInfo.bVisible = FALSE; // Set to TRUE to make it visible
    SetConsoleCursorInfo(hStdOut, &curInfo);
}

char readFromScreen(int x, int y)
{
    CHAR_INFO chi;
    COORD size = { 1,1 };
    COORD zero = { 0,0 };
    SMALL_RECT rect = { (SHORT)x, (SHORT)y, (SHORT)x, (SHORT)y };

    ReadConsoleOutputA(GetStdHandle(STD_OUTPUT_HANDLE), &chi, size, zero, &rect);
    return chi.Char.AsciiChar;
}


void printChar(char c)
{
    if (g_silent)
        return;

    if (g_useColors)
        ConsoleColor::setByChar(c);

    std::cout << c;

    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
}


