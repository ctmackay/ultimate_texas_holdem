#include <vector>
#include "round.h"
#include "players.h"
class Game
{
public:
    int numRounds_;
    std::vector<Round> roundsPlayed_;
    int gameId_;
    int numPlayers_;
    std::vector<Gambler> players;
    Game(){};
    void start();
};