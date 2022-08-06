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
    std::vector<std::shared_ptr<Gambler>> players_;

    // Constructor
    Game(int numRounds, std::vector<std::shared_ptr<Gambler>> &gamblers);

    void start();
};