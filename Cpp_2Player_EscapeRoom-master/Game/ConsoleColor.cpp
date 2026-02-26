#include "ConsoleColor.h"

void ConsoleColor::setByChar(char c)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);

    switch (c)
    {
    case '*': SetConsoleTextAttribute(h, 13); break;
    case '@': SetConsoleTextAttribute(h, 12); break;
    case '$': SetConsoleTextAttribute(h, 10); break;
    case '&': SetConsoleTextAttribute(h, 3);  break;
    case '+': SetConsoleTextAttribute(h, 11); break;
    case '/': SetConsoleTextAttribute(h, 12); break;
    case '\\':SetConsoleTextAttribute(h, 10); break;
    case '!': SetConsoleTextAttribute(h, 14); break;
    case 'K': SetConsoleTextAttribute(h, 14); break;
    case '{':
    case '}': SetConsoleTextAttribute(h, 5);  break;
    case '<':
    case '3': SetConsoleTextAttribute(h, 4);  break;
    case '?': SetConsoleTextAttribute(h, 1);  break;
    case '#':
    case '-': SetConsoleTextAttribute(h, 7);  break;
    case '2':
    case '7': SetConsoleTextAttribute(h, 6);  break;
    default:  SetConsoleTextAttribute(h, 8);  break;
    }
}
