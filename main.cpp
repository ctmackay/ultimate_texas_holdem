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
  int number_of_rounds = 5;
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
  }

  // Start game
  Game game(number_of_rounds, gamblers);
  game.start();

  return 0;
}



/*


    {
      auto player_name = "Player_Fixed_trips";
      int buy_in = 1000000;
      auto g = new Gambler(player_name, buy_in);
      g->trips_strategy_ = TripsStrategy::FIXED;
      gamblers.emplace_back(std::move(g));
    }
    {
      auto player_name = "Player_NEVER";
      int buy_in = 1000000;
      auto g = new Gambler(player_name, buy_in);
      g->trips_strategy_ = TripsStrategy::NEVER;
      gamblers.emplace_back(std::move(g));
    }

    {
      auto player_name = "Player_random_trips";
      int buy_in = 1000000;
      auto g = new Gambler(player_name, buy_in);
      g->trips_strategy_ = TripsStrategy::RANDOM;
      gamblers.emplace_back(std::move(g));
    }
    {
      auto player_name = "Player_OCASSIONALLY_FIXED";
      int buy_in = 1000000;
      auto g = new Gambler(player_name, buy_in);
      g->trips_strategy_ = TripsStrategy::OCASSIONALLY_FIXED;
      gamblers.emplace_back(std::move(g));
    }
    {
      auto player_name = "Player_OCCASSIONALLY_RANDOM";
      int buy_in = 1000000;
      auto g = new Gambler(player_name, buy_in);
      g->trips_strategy_ = TripsStrategy::OCCASSIONALLY_RANDOM;
      gamblers.emplace_back(std::move(g));
    }
    */