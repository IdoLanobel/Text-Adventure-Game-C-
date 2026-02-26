#include "resultCompare.h"

extern std::vector<GameEvent> g_expectedEvents;
extern std::vector<GameEvent> g_actualEvents;

static bool eventsEqual(const GameEvent& a, const GameEvent& b)
{
    if (a.type != b.type) return false; // event type and order must be identical

    switch (a.type)
    {
    case EventType::SCREEN:
        return  a.time == b.time && a.text1 == b.text1; // screen change must match time and target

    case EventType::LIFE:
        return a.time == b.time &&
            a.player == b.player &&
            a.value == b.value; // life updates must replay exactly

    case EventType::RIDDLE:
        return a.time == b.time &&
            a.player == b.player &&
            a.flag == b.flag &&
            a.text1 == b.text1; // riddle result and text must be deterministic

    case EventType::END:
        return a.time == b.time &&
            a.value == b.value &&
            a.flag == b.flag; // end state must match exactly

    default:
        return false;  // unknown event type means mismatch
    }
}

void compareResults()
{

    if (g_expectedEvents.size() != g_actualEvents.size())
    {
        std::cout << "TEST FAILED: event count mismatch\n";
        return;
    }
    for (size_t i = 0; i < g_expectedEvents.size(); i++)
    {
        if (!eventsEqual(g_expectedEvents[i], g_actualEvents[i]))
        {
            std::cout << "TEST FAILED at event index " << i
                << " (event #" << (i + 1) << " in result file)\n";
            return;
        }
    }

    std::cout << "TEST PASSED\n";
}

