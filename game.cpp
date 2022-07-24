#include "game.h"
#include <iostream>

void Game::start()
{
    // Setting up players
    int number_of_players = 2;
    for (int i = 0; i < number_of_players; i++)
    {
        Gambler g = Gambler("player" + std::to_string(i), 100);
        std::cout << "created gambler " << g.name_ << " with balance " << g.wallet << std::endl;
        players.push_back(g);
    }

    // Start game
    std::cout << std::endl
              << "Game starting..." << std::endl;

    // auto deck = new Deck();
    // std::unique_ptr<Deck> deck(new Deck());
    auto deck = std::make_unique<Deck>();
    deck->printAll();
    std::cout << "shuffling... \n";

    deck->shuffle();
    deck->printAll();

    // start new round
    // auto r = Round(deck, players);
    auto r = std::make_unique<Round>(deck, players);
    while (r->currentState != Round::RoundState::COMPLETE)
    {
        r->go();
    }
    roundsPlayed_.push_back(*r);
}