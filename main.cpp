
#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <cmath>
#include "game.h"
#include "console_input.h"
#include "strategy.h"
using namespace std;

bool interactive_mode = true;
int main(int argc, char *argv[]) try {

  int number_of_players = 1;
  int number_of_rounds = 100;

  unsigned seed = std::random_device{}();
  for (int i = 1; i < argc; ++i)
  {
    std::string arg(argv[i]);
    if (arg == "--non-interactive")
    {
      interactive_mode = false;
      if (i + 1 < argc && std::string(argv[i+1]).find("--") != 0)
      {
        if (!parseNumber(argv[++i], number_of_rounds) || number_of_rounds < 1)
          throw std::invalid_argument("Rounds must be a positive integer");
      }
    }
    else if (arg == "--seed")
    {
      if (++i == argc || !parseNumber(argv[i], seed))
        throw std::invalid_argument("Seed must be an unsigned integer");
    }
    else throw std::invalid_argument("Usage: sim [--non-interactive [rounds]] [--seed N]");
  }
  seedRandom(seed);
  std::cout << "UTH-02, full coverage, no fees. Seed " << seed << '\n';

  std::vector<std::shared_ptr<Gambler>> gamblers;

  if (interactive_mode)
  {
    cout << "hello. welcome to the ultimate texas holdem sim" << endl;
    // cout << "enter number of players: ";
    // cin >> number_of_players;

    number_of_rounds = readAmount("Number of rounds: ", [](int n) { return n > 0; });

    for (int i = 1; i < number_of_players + 1; i++)
    {
      string playername = "Charles";
      int buyin = 500;
      cout << "enter name for player #" << i << ": ";
      if (!(cin >> playername)) throw EndOfInput{};
      cout << " enter buyin for player " << playername << ": ";
      buyin = readAmount("", [](int n) { return n > 0; });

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
catch (const EndOfInput&) { std::cout << "Input closed.\n"; return 0; }
catch (const std::invalid_argument& e) { std::cerr << e.what() << '\n'; return 1; }
