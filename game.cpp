#include "game.h"
#include <iostream>
#include <memory>

#ifdef __unix__ /* __unix__ is usually defined by compilers targeting Unix systems */

#define OS_Windows 0

#elif defined(_WIN32) || defined(WIN32) /* _Win32 is usually defined by compilers targeting 32 or   64 bit Windows systems */

#define OS_Windows 1

#endif

constexpr bool wait_for_user_for_next_round = false;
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

        if (wait_for_user_for_next_round)
        {
            if (OS_Windows)
            {
                system("pause");
            }
            else
            {
                system("read");
            }
        }
    }

    std::cout << "game finished. overall statistics: \n";
    for (auto &playerPtr : players_)
    {
        std::cout << playerPtr->name_ << std::endl;
        std::cout << "num wins: " << playerPtr->number_wins << std::endl;
        std::cout << "num ties: " << playerPtr->num_ties << std::endl;
        std::cout << "num losses: " << playerPtr->number_losses << std::endl;
        std::cout << "num trips hit: " << playerPtr->num_trips_paid << std::endl;
        std::cout << "total profit: " << playerPtr->wallet_ - playerPtr->initial_investment << std::endl;
    }
}