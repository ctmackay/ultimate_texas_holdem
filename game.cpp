#include "game.h"
#include <iostream>

void Game::start()
{
    // Setting up players
    int number_of_players = 2;
    for (int i = 0; i < number_of_players; i++)
    {
        Gambler g = Gambler("player" + std::to_string(i), 100);
        std::cout << "Created gambler named [" << g.name_ << "] with balance " << g.wallet_ << std::endl;
        players_.push_back(g);
    }

    // Start game
    std::cout << std::endl << "Game starting..." << std::endl;

    // start new round
    int num_rounds = 5;
    for (int i = 0; i < num_rounds; i++)
    {
        std::cout << "\nRound: " << i+1 << std::endl;
    
        auto deck = std::make_unique<Deck>();
        deck->printAll();
        deck->shuffle();
        std::cout << "Shuffled:" << std::endl;
        deck->printAll();

        auto r = std::make_unique<Round>(std::move(deck), players_);
    }
    // while (r->currentState != Round::RoundState::COMPLETE)
    // {
    //     r->go();
    // }
    // roundsPlayed_.push_back(*r);
}