#include "round.h"
#include <iostream>
#include "eval.h"

Round::Round(std::shared_ptr<Deck> &deck, std::vector<std::shared_ptr<Gambler>> &players) : deck_(deck), players_(players) {}

void Round::predeal()
{
    std::cout << "predeal, prompt players for initial bet" << std::endl;
    for (auto &playerPtr : players_)
    {
        playerPtr->prompt_predeal();
    }
}

void Round::preflop()
{
    std::cout << "dealing cards." << std::endl;
    // give every player 2 cards
    for (int i = 0; i < 2; i++)
    {
        for (auto &playerPtr : players_)
        {
            auto card = deck_->cards_.back();
            deck_->cards_.pop_back();

            std::cout << "dealing ";
            card->displayCard();
            std::cout << " to player " << playerPtr->name_ << std::endl;

            playerPtr->cards.push_back(std::move(card));
        }
    }
    // ask players how much they want to bet.
    for (auto &playerPtr : players_)
    {
        playerPtr->prompt_preflop();
    }
}

void Round::flop()
{
    std::cout << "flop" << std::endl;
    // burn one
    deck_->burnOne();

    // then draw 3 cards
    for (int i = 0; i < 3; i++)
    {
        auto card = deck_->cards_.back();
        deck_->cards_.pop_back();
        card->displayCard();
        community_cards_.push_back(std::move(card));
    }
    std::cout << std::endl;

    // ask players what they want to do
    for (auto &playerPtr : players_)
    {
        playerPtr->prompt_flop();
    }
}
void Round::turnAndRiver()
{
    std::cout << "turn and river" << std::endl;

    // burn one
    deck_->burnOne();

    // draw 2 for community card.
    for (int i = 0; i < 2; i++)
    {
        auto card = deck_->cards_.back();
        deck_->cards_.pop_back();
        card->displayCard();
        community_cards_.push_back(std::move(card));
    }
    std::cout << std::endl;

    for (auto &playerPtr : players_)
    {
        playerPtr->prompt_turn_and_river();
    }
}

void Round::showdown()
{
    std::cout << "showdown, players show their cards" << std::endl;
    // evaluate all the hands.

    for (auto &playerPtr : players_)
    {
        std::vector<int> first;
        std::vector<int> second;
        std::vector<std::shared_ptr<Card>> all_cards;

        first.insert(first.end(), second.begin(), second.end());
        std::cout << playerPtr->name_ << " has:" << std::endl;
        for (auto c : playerPtr->cards)
        {
            c->displayCard();
            all_cards.push_back(c);
        }
        for (auto c : community_cards_)
        {
            all_cards.push_back(c);
        }

        SimToOmp s;
        s.evaluate(all_cards);
    }
}
void Round::payout()
{
    std::cout << "collect chips, or pay out" << std::endl;
}

void Round::go()
{
    auto currentStateIdx = static_cast<int>(currentState);
    std::cout << "starting round with state " << getRoundName(currentState) << " " << currentStateIdx << std::endl;

    switch (currentState)
    {
    case RoundState::PREDEAL:
        predeal();
        break;
    case RoundState::PREFLOP:
        preflop();
        break;

    case RoundState::FLOP:
        flop();
        break;
    case RoundState::TURN_AND_RIVER:
        turnAndRiver();
        break;
    case RoundState::SHOWDOWN:
        std::cout << "showdown. show cards" << std::endl;
        showdown();
        break;
    case RoundState::PAYOUT:
        std::cout << "pay out players, or collect money" << std::endl;
        break;
    default:
        std::cout << "nothing to do. bad case" << std::endl;
    }

    // move to next state;
    currentStateIdx++;
    currentState = static_cast<RoundState>(currentStateIdx);
}