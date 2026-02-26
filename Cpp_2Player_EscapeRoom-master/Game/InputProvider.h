#pragma once

class InputProvider
{
public:
    virtual ~InputProvider() = default;
    virtual char getKey(int gameTime) = 0;
};
