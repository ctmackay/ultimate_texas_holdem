// UltimateTexasHoldem.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

//#include <iostream>
//
//int main()
//{
//    std::cout << "Hello World!\n";
//}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file


#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <cmath>
#include "game.h"
#include "strategy.h"
using namespace std;

bool interactive_mode = false;
int main()
{
    int number_of_players = 1;
    int number_of_rounds = 500;
    std::vector<std::shared_ptr<Gambler>> gamblers;

    if (interactive_mode)
    {
        cout << "hello. welcome to the ultimate texas holdem sim" << endl;
        // cout << "enter number of players: ";
        // cin >> number_of_players;

        cout << endl
            << "enter number of rounds: ";
        cin >> number_of_rounds;

        for (int i = 1; i < number_of_players + 1; i++)
        {
            string playername = "Charles";
            int buyin = 500;
            cout << "enter name for player #" << i << ": ";
            cin >> playername;
            cout << " enter buyin for player " << playername << ": ";
            cin >> buyin;

            auto g = new Gambler(playername, buyin, nullptr);
            g->simulation_mode_ = false;
            gamblers.emplace_back(std::move(g));
        }
    }
    else
    {
        std::cout << "starting in autonomous mode" << std::endl;

        auto random_strat = std::make_shared<RandomStrategy>();
        auto g = new Gambler("random_better", 1000000, std::move(random_strat));
        g->simulation_mode_ = true;
        gamblers.emplace_back(std::move(g));

        auto standard_strat = std::make_shared<StandardStrategy>();
        auto g2 = new Gambler("standard_better", 1000000, std::move(standard_strat));

        g2->simulation_mode_ = true;
        gamblers.emplace_back(std::move(g2));

        auto g3 = new Gambler("no_trips", 1000000, std::make_shared<StandardStrategy>());

        g3->simulation_mode_ = true;
        g3->trips_strategy_ = TripsStrategy::NEVER;
        gamblers.emplace_back(std::move(g3));
    }

    // Start game
    Game game(number_of_rounds, gamblers);
    game.start();

    return 0;
}
