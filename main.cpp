#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <cmath>
#include "game.h"
using namespace std;

bool interactive_mode = false;
int main()
{
  int number_of_players = 1;
  int number_of_rounds = 100;
  std::vector<std::shared_ptr<Gambler>> gamblers;

  if (interactive_mode)
  {
    cout << "hello. welcome to the ultimate texas holdem sim" << endl;
    cout << "enter number of players: ";
    cin >> number_of_players;

    cout << endl
         << "enter number of rounds: ";
    cin >> number_of_rounds;

    for (int i = 1; i < number_of_players + 1; i++)
    {
      string playername;
      int buyin = 0;
      cout << "enter name for player #" << i << ": ";
      cin >> playername;
      cout << " enter buyin for player " << playername << ": ";
      cin >> buyin;
      gamblers.emplace_back(new Gambler(playername, buyin));
    }
  }
  else
  {
    std::cout << "starting in autonomous mode" << std::endl;
    for (int i = 1; i < number_of_players + 1; i++)
    {
      auto player_name = "Player_" + std::to_string(i);
      int buy_in = 1000000;
      gamblers.emplace_back(new Gambler(player_name, buy_in));
    }
  }

  // Start game
  Game game(number_of_rounds, gamblers);
  game.start();

  return 0;
}
