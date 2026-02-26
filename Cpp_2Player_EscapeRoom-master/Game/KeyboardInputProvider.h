#pragma once
#include "InputProvider.h"


class KeyboardInputProvider : public InputProvider
{
public:
    char getKey(int gameTime) override;
};
