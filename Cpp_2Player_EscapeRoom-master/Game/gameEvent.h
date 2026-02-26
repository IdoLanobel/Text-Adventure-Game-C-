#pragma once
#include <string>

enum class EventType
{
    SCREEN,   
    LIFE,    
    RIDDLE, 
    END      
};

struct GameEvent
{
    EventType type;
    int time;     
    int player = -1;         
    std::string text1;      
    std::string text2;      
    bool flag = false;    
    int value = -1;         
};
