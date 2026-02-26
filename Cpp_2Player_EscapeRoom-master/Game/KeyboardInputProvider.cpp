#include "KeyboardInputProvider.h"
#include <conio.h>

char KeyboardInputProvider::getKey(int)
{
    if (_kbhit())
        return _getch(); // non-blocking input, returns 0 when no key (game loop must handle this)
    return 0;
}
