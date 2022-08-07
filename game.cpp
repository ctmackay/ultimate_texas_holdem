#include "game.h"
#include <iostream>
#include <memory>

Game::Game(int numRounds, std::vector<std::shared_ptr<Gambler>> &gamblers)
{
    numRounds_ = numRounds;
    players_ = gamblers;
}
void Game::start()
{

    // Start game
    std::cout << std::endl
              << "Game starting..." << std::endl;

    auto dealer = std::make_shared<Dealer>();
    // start new round
    for (int i = 0; i < numRounds_; i++)
    {
        std::cout << "\nRound: " << i + 1 << std::endl;

        auto deck = std::make_shared<Deck>();
        deck->printAll();
        deck->shuffle();
        std::cout << "Shuffled:" << std::endl;
        deck->printAll();

        auto r = std::make_shared<Round>(deck, players_, dealer);

        while (r->currentState != RoundState::COMPLETE)
        {
            r->go();
        }
        // roundsPlayed_.push_back(*r);
    }
}