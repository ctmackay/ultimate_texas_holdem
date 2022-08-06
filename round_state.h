
#pragma once
#include <unordered_map>
#include <string>

enum class RoundState : short
{
    NONE = 0,
    PREDEAL = 1,
    PREFLOP = 2, // AKA PREFLOP
    FLOP = 3,
    TURN_AND_RIVER = 4,
    SHOWDOWN = 5,
    PAYOUT = 6,
    COMPLETE = 7
};

std::string getRoundName(RoundState enumVal);