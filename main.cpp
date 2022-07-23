#include <iostream>
#include <vector>
#include <memory>
#include "random_util.h"
#include <string>
#include <cmath>
#include "game.h"

int main()
{
  // Start game
  testIfRandomNumberGeneratorIsWorking(0, 1, 1, 500);
  Game game;
  game.start();
  return 0;
}
