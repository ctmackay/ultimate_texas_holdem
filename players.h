#pragma once
#include <string>
#include <vector>
#include <memory>
#include "round_state.h"
#include "card.h"

enum class PreDealStrategy : short
{
    RANDOM = 0,
    FIXED = 1,
};

enum class PlayerStrategy : short
{
    RANDOM = 0,                   // does not care what cards they have
    STANDARD = 1,                 // rule based chart always 4x or check
    STANDARD_ALWAYS_3X = 2,       // rule based chart but always 3x
    STANDARD_MIXED_3X_AND_4X = 3, // rule based chart, but mixes 3x and 4x
    // reinforcement learning AI = 4 not available yet.
};
enum class TripsStrategy : short
{
    RANDOM = 0,               // always bets random amount
    FIXED = 1,                // always bets same amount
    NEVER = 2,                // never bets trips
    OCCASSIONALLY_RANDOM = 3, // sometimes bets trips at a random amount
    OCASSIONALLY_FIXED = 4,   // sometimes bets trips at a fixed amount
};

// #TODO add player strategy
class Player
{
public:
    std::string name_;
    int initial_investment = 0;
    int wallet_ = 0;
    int number_wins = 0;
    int number_losses = 0;
    int num_ties = 0;
    int num_trips_hit = 0;
    int num_trips_paid = 0;
    int trips_revenue = 0;

    // player preferences.
    PlayerStrategy strategy_ = PlayerStrategy::RANDOM;
    TripsStrategy trips_strategy_ = TripsStrategy::RANDOM;
    PreDealStrategy predeal_strategy_ = PreDealStrategy::RANDOM;

    int ante_and_blind_fixed_ = 5;
    int ante_and_blind_min_ = 5;
    int ante_and_bind_max_ = 100;
    int trips_fixed_amount_ = 25;
    int probability_player_will_bet_trips_ = 33;

    // Constructor
    Player(){};
    Player(std::string name, int wallet)
    {
        name_ = name;
        wallet_ = wallet;
        initial_investment = wallet;
    }
    std::vector<std::shared_ptr<Card>> cards;
};

class Dealer : public Player
{
public:
    Dealer();
};

class Gambler : public Player
{
public:
    // Constructor
    Gambler(std::string name, int buy_in) : Player(name, buy_in) {}
    int bet_ = 0;
    int ante_;
    int blind_;
    int trips_ = 0;
    int bad_beat_ = 0;
    bool simulation_mode_ = true;
    RoundState bet_in_state_ = RoundState::NONE;
    void prompt_predeal();
    void prompt_preflop();
    void prompt_flop();
    void prompt_turn_and_river();
};