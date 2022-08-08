#include "players.h"
#include <iostream>

void Player::showHoleCards()
{
    std::cout << "You are holding: " << std::endl;
    for (auto &card : cards)
    {
        card->displayCard();
    }
    std::cout << std::endl;
}

Dealer::Dealer()
{
    std::cout << "dealer created";
}

void Dealer::resetAfterRoundEnd()
{
    cards.clear();
}

void Gambler::resetAfterRoundEnd()
{
    cards.clear();
    ante_ = 0;
    bet_ = 0;
    blind_ = 0;
    bet_in_state_ = RoundState::NONE;
}

void Gambler::prompt_predeal()
{
    int ante_and_blind = 0;
    if (simulation_mode_)
    {
        if (predeal_strategy_ == BlindAnteStrategy::RANDOM)
        {
            ante_and_blind = generateRandomInteger(ante_and_blind_min_, ante_and_bind_max_, 5);
        }
        else
        {
            ante_and_blind = ante_and_blind_fixed_;
        }

        switch (trips_strategy_)
        {
        case TripsStrategy::RANDOM:
            trips_ = generateRandomInteger(0, 100, 5);
            break;
        case TripsStrategy::FIXED:
            trips_ = trips_fixed_amount_;
            break;
        case TripsStrategy::NEVER:
            trips_ = 0;
            break;
        case TripsStrategy::OCASSIONALLY_FIXED:
        { // create tiny scope here
            // generate number from 0 - 100,
            // if number falls within their probabilty of betting,
            // that means they will bet
            // eg. bet chance of 90%, and number is 0-90, then they will bet.
            // uniform random shuld make this work.
            auto random_choice = generateRandomInteger(0, 100, 1);
            if (random_choice < probability_player_will_bet_trips_)
            {
                trips_ = trips_fixed_amount_;
            }
            else
            {
                trips_ = 0;
            }
            break;
        }
        case TripsStrategy::OCCASSIONALLY_RANDOM:
        {
            auto random_choice = generateRandomInteger(0, 100, 1);
            if (random_choice < probability_player_will_bet_trips_)
            {
                trips_ = generateRandomInteger(0, 100, 5);
            }
            else
            {
                trips_ = 0;
            }
            break;
        }
        }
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
    total_spent_on_trips += trips_;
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
        showHoleCards();

        while (multiplier != 0 && multiplier != 3 && multiplier != 4)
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
        showHoleCards();
        while (multiplier != 0 && multiplier != 2)
        {
            std::cout << "enter bet multipler (0x, 2x): ";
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
        showHoleCards();
        while (multiplier != 0 && multiplier != 1)
        {
            std::cout << "fold or bet 1x? (0, 1): ";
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

    // #TODO if they surrender, they can no longer beat the dealer no matter what.
    // skip the checking with dealer phase.
}