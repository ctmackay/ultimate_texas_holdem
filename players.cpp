#include "players.h"
#include "console_input.h"
#include <iostream>

void Player::showHoleCards()
{
    printCardVec(cards);
}

Dealer::Dealer()
{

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
            auto random_choice = generateRandomInteger(0, 99, 1);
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
            auto random_choice = generateRandomInteger(0, 99, 1);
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
        ante_and_blind = readAmount("Ante and blind each (5-100): ", [this](int n) {
            return n >= 5 && n <= 100 && 6 * n <= wallet_;
        });
        trips_ = readAmount("Trips (0-100, leave enough for a 4x play): ", [&](int n) {
            return n >= 0 && n <= 100 && 6 * ante_and_blind + n <= wallet_;
        });
    }

    blind_ = ante_and_blind;
    ante_ = ante_and_blind;
    if (!simulation_mode_) std::cout << name_ << " blind and ante: " << ante_and_blind
              << " and trips: " << trips_ << std::endl;

    int total_spent_predeal = ante_and_blind * 2 + trips_;
    total_spent_on_trips += trips_;
    wallet_ -= total_spent_predeal;
}
void Gambler::prompt_preflop()
{

    int multiplier = -1;
    // 0x, 3x, or 4x
    if (simulation_mode_)
    {
        betting_strategy_->setHoleCards(cards); // don't forget to do this or else segfault.
        multiplier = betting_strategy_->makePreflopDecision();
    }
    else
    {
        showHoleCards();
        multiplier = readAmount("Preflop (0, 3, 4): ", [](int n) { return n == 0 || n == 3 || n == 4; });
    }
    commitPlay(RoundState::PREFLOP, multiplier);
}

void Gambler::prompt_flop(CardVec &community_cards)
{
    if (bet_in_state_ != RoundState::NONE)
    {
        if (!simulation_mode_) std::cout << name_ << " already bet in round " << getRoundName(bet_in_state_) << " skipping turn" << std::endl;
        return;
    }
    int multiplier = -1;
    if (simulation_mode_)
    {
        multiplier = betting_strategy_->makeFlopDecision(community_cards);
    }
    else
    {
        printCardVec(community_cards);
        showHoleCards();
        multiplier = readAmount("Flop (0, 2): ", [](int n) { return n == 0 || n == 2; });
    }
    commitPlay(RoundState::FLOP, multiplier);
}

void Gambler::prompt_turn_and_river(CardVec &community_cards)
{
    if (bet_in_state_ != RoundState::NONE)
    {
        if (!simulation_mode_) std::cout << name_ << " already bet in round " << getRoundName(bet_in_state_) << " skipping turn" << std::endl;
        return;
    }

    int multiplier = -1;
    // 0x, 1x
    if (simulation_mode_)
    {

        multiplier = betting_strategy_->makeTurnAndRiverDecision(community_cards);
    }
    else
    {
        showHoleCards();
        multiplier = readAmount("River (0 fold, 1 play): ", [](int n) { return n == 0 || n == 1; });
    }
    commitPlay(RoundState::TURN_AND_RIVER, multiplier);
}
void Gambler::commitPlay(RoundState street, int multiplier)
{
    if (bet_in_state_ != RoundState::NONE)
        throw std::invalid_argument("Play wager already committed");
    bool legal = false;
    switch (street)
    {
    case RoundState::PREFLOP:
        legal = multiplier == 0 || multiplier == 3 || multiplier == 4;
        break;
    case RoundState::FLOP:
        legal = multiplier == 0 || multiplier == 2;
        break;
    case RoundState::TURN_AND_RIVER:
        legal = multiplier == 0 || multiplier == 1;
        break;
    default: break;
    }
    if (!legal) throw std::invalid_argument("Invalid play multiplier for this street");
    bet_ = multiplier * ante_;
    wallet_ -= bet_;
    if (bet_ != 0)
    {
        bet_in_state_ = street;
        if (street == RoundState::PREFLOP) ++bet_on_preflop_;
        if (street == RoundState::FLOP) ++bet_on_flop_;
        if (street == RoundState::TURN_AND_RIVER) ++bet_on_river_;
    }
    else if (street == RoundState::TURN_AND_RIVER) ++num_times_folded_;
}
