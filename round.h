#pragma once
#include <vector>
#include <memory>
#include "card.h"
#include "players.h"
#include "round_state.h"
#include "eval.h"

class Round
{
public:
    RoundState currentState = RoundState::PREDEAL;
    void go();
    Round(std::shared_ptr<Deck> &deck, std::vector<std::shared_ptr<Gambler>> &players, std::shared_ptr<Dealer> &dealer);
    std::vector<std::shared_ptr<Card>> community_cards_;

private:
    std::shared_ptr<Deck> deck_;
    std::vector<std::shared_ptr<Gambler>> players_;
    std::shared_ptr<Dealer> dealer_;
    void predeal();
    void preflop();
    void flop();
    void turnAndRiver();
    void showdown();
    void payout(std::shared_ptr<Player> &player, int ante, int blind, int bet);
};
