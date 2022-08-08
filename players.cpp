#include "players.h"
#include <iostream>

Dealer::Dealer()
{
    std::cout << "dealer created";
}

void Gambler::prompt_predeal()
{
    int ante_and_blind = 0;
    if (simulation_mode_)
    {
        ante_and_blind = generateRandomInteger(5, 100, 5);
        trips_ = generateRandomInteger(0, 100, 5);
    }
    else
    {
        std::cout << "Add ante and blind (min 5, max 100): ";
        std::cin >> ante_and_blind;

        std::cout << "Insert trips (optional, 0 for no trips): ";
        std::cin >> trips_;
    }

    blind_ = ante_and_blind;
    ante_ = ante_and_blind;
    std::cout << name_ << " blind and ante: " << ante_and_blind
              << " and trips: " << trips_ << std::endl;

    int total_spent_predeal = ante_and_blind * 2 + trips_;
    wallet_ -= total_spent_predeal;
}
void Gambler::prompt_preflop()
{
    int multiplier = 1;
    // 0x, 3x, or 4x
    int post_deal_options[3] = {0, 3, 4};
    if (simulation_mode_)
    {
        int selector = generateRandomInteger(0, 2, 1);
        multiplier = post_deal_options[selector];
    }
    else
    {
        while (multiplier != 0 || multiplier != 3 || multiplier != 4)
        {
            std::cout << "enter preflop multipler (0x, 3x, or 4x): ";
            std::cin >> multiplier;
        }
    }
    bet_ = multiplier * blind_;
    if (bet_ != 0)
    {
        bet_in_state_ = RoundState::PREFLOP;
    }
    // else
    // {
    //     std::cout << "USER DID NOT BET ANYTHIGN! HAHA" << getRoundName(bet_in_state_) << std::endl;
    //     // bet_in_state_ = RoundState::NONE;
    //     // std::cout << "reset state due to bug." << std::endl;
    // }
    std::cout << name_ << " bet a " << multiplier << "x for a total bet of " << bet_ << " in preflop phase" << std::endl;

    wallet_ -= bet_;
}

void Gambler::prompt_flop()
{
    if (bet_in_state_ != RoundState::NONE)
    {
        std::cout << name_ << " already bet in round " << getRoundName(bet_in_state_) << " skipping turn" << std::endl;
        return;
    }
    int multiplier = 999;
    // 0x, 2x
    int flop_options[3] = {0, 2};
    if (simulation_mode_)
    {
        int selector = generateRandomInteger(0, 1, 1);
        multiplier = flop_options[selector];
    }
    else
    {
        while (multiplier != 0 || multiplier != 2)
        {
            std::cout << "enter preflop multipler (0x, 2x): ";
            std::cin >> multiplier;
        }
    }
    bet_ = multiplier * blind_;
    if (bet_ != 0)
    {
        bet_in_state_ = RoundState::FLOP;
    }
    std::cout << name_ << " bet a " << multiplier << "x for a total bet of " << bet_ << " in flop phase" << std::endl;
    wallet_ -= bet_;
}

void Gambler::prompt_turn_and_river()
{
    if (bet_in_state_ != RoundState::NONE)
    {
        std::cout << name_ << " already bet in round " << getRoundName(bet_in_state_) << " skipping turn" << std::endl;
        return;
    }
    int multiplier = 999;
    // 0x, 1x
    int flop_options[3] = {0, 1};
    if (simulation_mode_)
    {
        int selector = generateRandomInteger(0, 1, 1);
        multiplier = flop_options[selector];
    }
    else
    {
        while (multiplier != 0 || multiplier != 2)
        {
            std::cout << "enter preflop multipler (0x, 1x): ";
            std::cin >> multiplier;
        }
    }
    bet_ = multiplier * blind_;
    if (bet_ != 0)
    {
        bet_in_state_ = RoundState::FLOP;
    }
    std::cout << name_ << " bet a " << multiplier << "x for a total bet of " << bet_ << " in turn and river phase" << std::endl;
    wallet_ -= bet_;
}