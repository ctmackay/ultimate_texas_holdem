#include <vector>
#include "players.h"
#include "card.h"
#include "round.h"

class Game
{
public:
    int numRounds_;
    // std::vector<Round> roundsPlayed_;
    // int gameId_;
    // int numPlayers_;

    // Keep track of all players
    std::vector<Gambler> players_;

    // Constructor
    Game(int numRounds, std::vector<Gambler> &gamblers);

    void start();
};