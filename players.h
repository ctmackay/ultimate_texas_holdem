#pragma once
#include <string>
#include <vector>
#include "card.h"
#include <memory>
#include "round.h"
class Player
{
public:
    std::string name_;
    std::vector<std::shared_ptr<Card>> cards;
    int wallet = 0;
};

class Dealer : public Player
{
};

class Gambler : public Player
{
public:
    int bet_ = 0;
    int ante_;
    int blind_;
    int trips_ = 0;
    int bad_beat_ = 0;
    bool simulation_mode_ = true;
    Round::RoundState bet_in_state_ = Round::RoundState::NONE;
    explicit Gambler(std::string name, int buyIn) : Player()
    {
        name_ = name;
        wallet = buyIn;
    };
    void prompt_predeal();
    void prompt_preflop();
    void prompt_flop();
    void prompt_turn_and_river();
};