#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <cmath>
#include "game.h"
// #include "card.h"
#include "random_util.h"

int main()
{
  // To test out card
  // Card c('A', 'H');
  // c.displayCard();

  // Test out random util
  testIfRandomNumberGeneratorIsWorking(0, 1, 1, 500);

  // Start game
  Game game;
  game.start();

  return 0;
}
