#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <cmath>
#include "game.h"
// #include "card.h"
#include "random_util.h"
using namespace std;

bool interactive_mode = false;
int main()
{
  // To test out card
  // Card c('A', 'H');
  // c.displayCard();

  // Test out random util
  testIfRandomNumberGeneratorIsWorking(0, 1, 1, 500);

  /*
   #TODO
   inside main function, prompt input for game setup
   1. initialize players
   2. number of rounds.
   3. start game.
  */

  int number_of_players = 0;
  int number_of_rounds = 1;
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
    gamblers.emplace_back(new Gambler("Player_A", 200));
    gamblers.emplace_back(new Gambler("Player_B", 500));
  }

  // Start game
  Game game(number_of_rounds, gamblers);
  game.start();

  return 0;
}
