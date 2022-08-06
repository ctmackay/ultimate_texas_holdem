#include "round_state.h"
// enum class RoundState : short
// {
//     NONE = 0,
//     PREDEAL = 1,
//     DEAL = 2, // AKA PREFLOP
//     FLOP = 3,
//     TURN_AND_RIVER = 4,
//     SHOWDOWN = 5,
//     PAYOUT = 6,
//     COMPLETE = 7
// };

const std::unordered_map<RoundState, std::string> RoundStateMap = {
    {RoundState::NONE, "None"},
    {RoundState::PREDEAL, "Pre-Deal"},
    {RoundState::DEAL, "Deal"},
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