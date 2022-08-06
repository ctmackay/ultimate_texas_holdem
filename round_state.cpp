#include "round_state.h"
const std::unordered_map<RoundState, std::string> RoundStateMap = {
    {RoundState::NONE, "None"},
    {RoundState::PREDEAL, "Pre-Deal"},
    {RoundState::PREFLOP, "Pre-Flop"},
    {RoundState::FLOP, "Flop"},
    {RoundState::TURN_AND_RIVER, "Turn and River"},
    {RoundState::SHOWDOWN, "Showdown"},
    {RoundState::PAYOUT, "Payout"},
    {RoundState::COMPLETE, "Complete"},
};

std::string getRoundName(RoundState enumVal)
{
    return RoundStateMap.at(enumVal);
}