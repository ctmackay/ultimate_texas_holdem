#include <vector>
#include "card.h"

enum RoundState
{
    NONE = 0,
    PREDEAL = 1,
    DEAL = 2, // AKA PREFLOP
    FLOP = 3,
    TURN_AND_RIVER = 4,
    SHOWDOWN = 5,
    PAYOUT = 6,
    COMPLETE = 7
};

class Round
{
public:
    RoundState possible_rounds_[7];
    int curStateIdx = 0;
    RoundState currentState;
    std::vector<Card> community_cards;
    void go(Deck &deck, std::vector<Gambler> &players);
    Round();
    // std::shared_ptr<Deck> deck_;
};

Round::Round()
{
    possible_rounds_[7]{PREDEAL, DEAL, FLOP, TURN_AND_RIVER, SHOWDOWN, PAYOUT, COMPLETE};

    // always start in predeal state
    currentState = PREDEAL;
}

void Round::go(Deck &deck, std::vector<Gambler> &players)
{
    std::cout << "starting round with state " << currentState << std::endl;
    // goal is to keep track of rounds current state
    // depending on current state, we perform an action
    // 1. state PREDEAL -> no cards are dealt yet

    // 1. PREDEAL -> PROMPT users to input their ante, blind, and Trips values
    // 1. cycle through player array std::vector, and wait for input for all players
    // for (auto player : players)
    // {
    //   std::cout<< player.name << "enter ante amount" >> x""
    //    player.x = x;
    //    player.y = y;
    //
    // }
    // 1. once all players have input their predeal values go to next stage

    // 2. stage DEAL
    // 2. shuffle deck
    // 2. iterate through player array and pop off a card from the deck
    // 2. player->cards.pushback(*card)
    // 2. after all players have cards, prompt each player to enter bet
    // 2. bet in this round (DEAL) can be 4x or 3x or 0 (check)
    // 2. keep track of what the player bet, and which round they bet
    // 2. player.bet = 3x;
    // 2. player.bet_on_round = DEAL;
    // 2. else; player bet 0x
    // 2. player.bet = 0
    // 2. player.bet_on_round == NONE;
    // 2. once all players put in their bet. go to next round

    // 3. stage FLOP
    // 3. pop 1 card off top of deck (burn)
    // deal 3 cards from top off deck. print out to console
    // cycle through each player
    // if player.bet_on_round == NONE,
    // prompt user if they would like to bet 2x
    // 3. player.bet = 2x
    // 3. player.bet_on_round = FLOP;
    // else leave unchanged

    // 4. stage TURN AND RIVER
    // 4. pop 1 card off top of deck (burn)
    // 4. pop 1 card off the top, then display on console along with other 3.
    // std::cout << [As] [Qs] [Kd] [4c] [ ]
    // 4. cycle through each player
    // if player.bet_on_round == NONE,
    // prompt user if they would like to bet 1x
    // if player does not bet this round, they forfit the hand.
    // their blind and ante goes to the dealer, and they immediately lose
    // dealer.money += player.x + player.y
    // else mark down player bet
    // 4 player.bet = 1x
    // 4. player.bet_on_round = FLOP;

    // 5. stage SHOWDOWN
    // no more cards dealt
    // dealer flips over their two cards
    // std::cout << dealer.card[0] << dealer.card[1];
    // --- [2c] [7s]
    // create a 5 card hand using the community cards
    // dealer card + community card
    // dealer_strength = determineHandStrength(cards)
    // iterate through each player
    // check eval hands()
    // depending on does player1_strength > dealer_strenght;
    // PAY
    // COMPUTE TRIPS PAY OUT

    // auto myCard = deck.cards_[0];
    // myCard->displayCard();

    switch (currentState)
    {
    case PREDEAL:
        std::cout << "predeal, prompt players for initial bet" << std::endl;
        for (auto &playerPtr : players)
        {
            playerPtr.prompt_predeal();
        }
        break;
    case DEAL:
        std::cout << "dealing cards." << std::endl;
        // give every player 2 cards
        for (int i = 0; i < 2; i++)
        {
            for (auto &playerPtr : players)
            {
                auto card = deck.cards_.back();
                deck.cards_.pop_back();

                std::cout << "dealing ";
                card->displayCard();
                std::cout << " to player " << playerPtr.name_ << std::endl;

                // # TODO Move card pointer reference to players std::vector of card pointers
                playerPtr.cards.push_back(std::move(card));
                //  playerPtr.cards.push_back(card);
                // playerPtr.cards.push_back(std::make_shared<Card>("S","T"));
            }
        }

        for (auto &playerPtr : players)
        {
            playerPtr.prompt_preflop();
        }

        // std::shared_ptr<Card> card = deck.cards_.pop_back();

        // auto card = deck->pop_back();
        // player.cards.push_back(std::move(card))

        break;

    case FLOP:
        std::cout << "flop" << std::endl;

        for (auto &playerPtr : players)
        {
            playerPtr.prompt_flop();
        }

    case TURN_AND_RIVER:
        std::cout << "turn and river" << std::endl;
        break;
    case SHOWDOWN:
        std::cout << "showdown. show cards" << std::endl;
        break;
    case PAYOUT:
        std::cout << "pay out players, or collect money" << std::endl;
        break;
    default:
        std::cout << "nothing to do. bad case" << std::endl;
    }

    curStateIdx += 1;
    currentState = rounds[curStateIdx];
}