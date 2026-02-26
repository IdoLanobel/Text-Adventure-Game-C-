#include "menu.h"
using namespace std;

bool g_useColors = false;

Player p1(7, 9, '$', "wdxas", 3);
Player p2(7, 18, '&', "ilmjk", 3);

bool open_menu() // main menu
{
	clrscr();
	drawFrame();
	char c = '0';
	const int x = 28;
	while (c != 9 || c != 8 || c != 1)
	{
		gotoxy(x, 5);
		std::cout << "***** MAIN MENU *****";
		gotoxy(x, 11);
		std::cout << "(1) START A NEW GAME";
		gotoxy(x, 13);
		std::cout << "(3) TOGGLE COLORS: ";
		if (g_useColors)
		{
			SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 10);
			std::cout << "ON ";
			SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),7);
		}
		else
		{
			std::cout << "OFF";
		}
		gotoxy(x, 15);
		std::cout << "(8) INSTRUCTIONS AND KEYS";
		gotoxy(x, 17);
		std::cout << "(9) EXIT";
		gotoxy(0, 26);
		c = _getch();
		if (c == '9')
			return false;
		else if (c == '8')
			inst_and_keys();
		else if (c == '1')
		{
			p1.reset(7, 9, 3);
			p2.reset(7, 18, 3);
			std::unique_ptr<InputProvider> input;
			if (g_runMode == RunMode::LOAD || g_runMode == RunMode::LOAD_SILENT)
				input = std::make_unique<FileInputProvider>();
			else
				input = std::make_unique<KeyboardInputProvider>();

			runGame(p1, p2, *input);
			return true;
		}
		else if (c == '3')
		{
			g_useColors = !g_useColors;
		}
		gotoxy(0, 26);
	}
	return false;
}

void inst_and_keys() // instructions and keys menu
{
	char c = '0';
	const int x = 28;
	while (c != 9 || c != 1 || c != 2)
	{
	clrscr();
	drawFrame();
	gotoxy(x, 5);
	std::cout << "*** INSTRUCTIONS AND KEYS  ***";
	gotoxy(x, 11);
	std::cout << "(1) KEYS";
	gotoxy(x, 13);
	std::cout << "(2) INSTRUCTIONS";
	gotoxy(x, 15);
	std::cout << "(9) RETURN TO MAIN MENU";
		gotoxy(0, 26);
		c = _getch();
		if (c == '9')
		{
			clrscr();
			drawFrame();
			return;
		}
		else if (c == '1')
		{
			print_keys();
		}
		else if (c == '2')
			print_instruction();
	}
	gotoxy(0, 26);
}

void print_keys() // keys menu
{
	clrscr();
	drawFrame();
	// table from chatgpt
	int x = 23; 
	int y = 8;
	char c = '0';

	gotoxy(x, 7);
	std::cout << " ------------- KEYS -------------";
	y += 2;
	gotoxy(x, y);
	std::cout << "           | Player 1 | Player 2 |"; y++;
	gotoxy(x, y);
	std::cout << " RIGHT     |    D     |    L     |"; y++;
	gotoxy(x, y);
	std::cout << " DOWN      |    X     |    M     |"; y++;
	gotoxy(x, y);
	std::cout << " LEFT      |    A     |    J     |"; y++;
	gotoxy(x, y);
	std::cout << " UP        |    W     |    I     |"; y++;
	gotoxy(x, y);
	std::cout << " STAY      |    S     |    K     |"; y++;
	gotoxy(x, y);
	std::cout << " DISPOSE   |    E     |    O     |"; y++;
	// end chatgpt

	gotoxy(x, 20);
	std::cout << "(9) RETURN";
	gotoxy(0, 26);
	while(c!='9')
	c = _getch();
	return;
}

void print_instruction() // instruction menu
{
	clrscr();
	drawFrame();
	gotoxy(3, 3);
	std::cout << "GAME INSTURCTIONS :";
	gotoxy(3, 4);
	std::cout << "Both players must work together to solve the challenges and escape each room.";
	gotoxy(3, 5);
	std::cout << "Teamwork is essential !!!";
	gotoxy(3, 6);
	std::cout << "Only players who work together will make it through all the rooms.";
	int x = 6;
	int y = 7;
	char c = '0';
	// table from chatgpt
	gotoxy(x, y++);
	std::cout << "+-----------------------+------------+-------------------------------+";
	gotoxy(x, y++);
	std::cout << "|     Game Element      |   Chars    |           Description         |";
	gotoxy(x, y++);
	std::cout << "+-----------------------+------------+-------------------------------+";
	gotoxy(x, y++);
	std::cout << "| Players               |   $ and &  | Two players exploring rooms   |";
	gotoxy(x, y++);
	std::cout << "| Torch                 |   !        | Lights dark areas             |";
	gotoxy(x, y++);
	std::cout << "| Bomb                  |   @        | Explodes obstacles            |";
	gotoxy(x, y++);
	std::cout << "| Wall                  |   W        | Blocks movement               |";
	gotoxy(x, y++);
	std::cout << "| Obstacle              |   *        | Must be avoided or removed    |";
	gotoxy(x, y++);
	std::cout << "| Spring                |   #        | Launches player or item       |";
	gotoxy(x, y++);
	std::cout << "| Switch On/Off         |   /  \\     | Activates room mechanisms     |";
	gotoxy(x, y++);
	std::cout << "| Door                  |   1-9      | Locked until puzzle solved    |";
	gotoxy(x, y++);
	std::cout << "| Key                   |   K        | Opens specific doors          |";
	gotoxy(x, y++);
	std::cout << "| Riddle                |   ?        | Puzzle that must be solved    |";
	gotoxy(x, y++);
	std::cout << "| Portal                |   { }      | Teleports player              |";
	gotoxy(x, y++);
	std::cout << "| Lives                 |   <3       | Need <3 to survive            |";
	gotoxy(x, y++);
	std::cout << "| Points                |   +        | Improve Score                 |";
	gotoxy(x, y++);
	std::cout << "+-----------------------+------------+-------------------------------+";

	gotoxy(x, 24);
	std::cout << "(9) RETURN";
	gotoxy(0, 26);
	while (c != '9')
		c = _getch();
	return;
}

