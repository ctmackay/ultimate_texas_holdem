#include <vector>
#include <memory>
#include "card.h"
#include "players.h"
#include "round_state.h"

class Round
{
public:
    // int curStateIdx = 0;
    RoundState currentState = RoundState::PREDEAL;
    // std::vector<Card> community_cards;
    void go();
    // Round(std::shared_ptr<Deck> deck) {}
    Round(std::shared_ptr<Deck> &deck, std::vector<std::shared_ptr<Gambler>> &players);

private:
    std::shared_ptr<Deck> deck_;
    std::vector<std::shared_ptr<Gambler>> players_;
    void predeal();
    void preflop();
    void flop();
};
