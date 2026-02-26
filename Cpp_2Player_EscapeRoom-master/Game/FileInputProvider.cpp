#include "FileInputProvider.h"


char FileInputProvider::getKey(int gameTime)
{
    return steps_getKey(gameTime); // must match exactly the recorded key for this gameTime
}
