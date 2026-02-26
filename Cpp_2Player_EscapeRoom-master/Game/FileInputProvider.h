#pragma once
#include "InputProvider.h"
#include "gameFile.h"

class FileInputProvider : public InputProvider
{
public:
    char getKey(int gameTime) override;
};
