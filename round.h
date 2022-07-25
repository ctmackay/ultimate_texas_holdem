#include <vector>
#include <memory>
#include "card.h"
#include "players.h"

class Round
{
public:
    // enum RoundState
    // {
    //     NONE = 0,
    //     PREDEAL = 1,
    //     DEAL = 2, // AKA PREFLOP
    //     FLOP = 3,
    //     TURN_AND_RIVER = 4,
    //     SHOWDOWN = 5,
    //     PAYOUT = 6,
    //     COMPLETE = 7
    // };
    // int curStateIdx = 0;
    // RoundState currentState = RoundState::PREDEAL;
    // std::vector<Card> community_cards;
    // void go();
    // Round(std::shared_ptr<Deck> deck) {}
    Round(std::unique_ptr<Deck> deck, std::vector<Gambler> players);

private:
    // std::shared_ptr<Deck> deck_;
    // std::vector<std::shared_ptr<Gambler>> players_;
};
