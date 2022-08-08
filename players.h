#pragma once
#include <string>
#include <vector>
#include <memory>
#include "round_state.h"
#include "card.h"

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
    int num_trips_paid = 0;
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