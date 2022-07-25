#pragma once
#include <string>
#include <vector>
#include <memory>

// #include "round.h"
#include "card.h"

class Player
{
public:
    std::string name_;
    int wallet_ = 0;

    // Constructor
    Player(std::string name, int wallet)
    {
        name_ = name;
        wallet_ = wallet;
    }
    std::vector<std::shared_ptr<Card>> cards;
};

class Dealer : public Player
{
};

class Gambler : public Player
{
public:
    // Constructor
    Gambler(std::string name, int buy_in) : Player(name, buy_in) {}

    // int bet_ = 0;
    // int ante_;
    // int blind_;
    // int trips_ = 0;
    // int bad_beat_ = 0;
    // bool simulation_mode_ = true;
    // Round::RoundState bet_in_state_ = Round::RoundState::NONE;
    // void prompt_predeal();
    // void prompt_preflop();
    // void prompt_flop();
    // void prompt_turn_and_river();
};