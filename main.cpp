
#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <cmath>
#include "game.h"
#include "strategy.h"
using namespace std;

bool interactive_mode = true;
int main(int argc, char *argv[]) {

  int number_of_players = 1;
  int number_of_rounds = 100;

  if (argc > 1)
  {
    if (std::string(argv[1]) == "--non-interactive")
    {
      interactive_mode = false;
      if (argc > 2)
      {
        number_of_rounds = std::stoi(argv[2]);
      }
    }
  }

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
