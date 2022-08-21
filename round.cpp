#include "round.h"
#include <iostream>

int blind_payout(int blind_bet, int hand_strength)
{

    // blind payout
    // royal 500:1
    // straight flush 50:1
    // quads 10:1
    // full house 3:1
    // flush 3:2
    // straight 1:1
    // other: push

    const std::unordered_map<int, float> blind_payout = {
        {5, 1},
        {6, 1.5},
        {7, 3},
        {8, 10},
        {9, 50},
        {10, 500},
    };
    return int(blind_bet * blind_payout.at(hand_strength));
}
int trips_payout(int trips_bet, int hand_strength)
{

    const std::unordered_map<int, float> trips_payout = {
        {4, 3},
        {5, 5},
        {6, 6},
        {7, 8},
        {8, 30},
        {9, 40},
        {10, 50},
    };

    return trips_bet * trips_payout.at(hand_strength);
    /*
    ROYAL FLUSH.....................50 to 1
    STRAIGHT FLUSH...............40 to 1
    QUADS....................................30 to 1
    FULL HOUSE...........................8 to 1
    FLUSH.......................................6 to 1
    STRAIGHT................................5 to 1
    TRIPS......................................... 3 to 1
    */
}

Round::Round(std::shared_ptr<Deck> &deck, std::vector<std::shared_ptr<Gambler>> &players, std::shared_ptr<Dealer> &dealer) : deck_(deck), players_(players), dealer_(dealer) {}

void Round::predeal()
{
    std::cout << "predeal, prompt players for initial bet" << std::endl;
    for (auto &playerPtr : players_)
    {
        playerPtr->prompt_predeal();
    }
}

void Round::preflop()
{
    std::cout << "dealing cards." << std::endl;
    // give every player 2 cards
    for (int i = 0; i < 2; i++)
    {
        for (auto &playerPtr : players_)
        {
            auto card = deck_->giveOne();
            playerPtr->cards.push_back(std::move(card));
        }
        // giver dealer 2 cards
        auto card = deck_->giveOne();
        dealer_->cards.push_back(std::move(card));
    }

    std::cout << "dealer has " << std::endl;
    dealer_->showHoleCards();

    // ask players how much they want to bet.
    for (auto &playerPtr : players_)
    {
        std::cout << playerPtr->name_ << " has :" << std::endl;
        playerPtr->showHoleCards();
        playerPtr->prompt_preflop();
    }
}

void Round::flop()
{
    // burn one
    deck_->burnOne();

    // then draw 3 cards
    for (int i = 0; i < 3; i++)
    {
        auto card = deck_->giveOne();
        card->displayCard();
        community_cards_.push_back(std::move(card));
    }
    std::cout << std::endl;

    // ask players what they want to do
    for (auto &playerPtr : players_)
    {
        playerPtr->prompt_flop(community_cards_);
    }
}
void Round::turnAndRiver()
{
    // burn one
    deck_->burnOne();

    // draw 2 for community card.
    for (int i = 0; i < 2; i++)
    {
        auto card = deck_->giveOne();
        card->displayCard();
        community_cards_.push_back(std::move(card));
    }
    std::cout << std::endl;
    std::cout << "final community cards:" << std::endl;
    printCardVec(community_cards_);
    std::cout << std::endl;

    for (auto &playerPtr : players_)
    {
        playerPtr->prompt_turn_and_river(community_cards_);
    }
}

void Round::showdown()
{
    SimToOmp s;

    std::cout << "showdown, players show their cards" << std::endl;
    // evaluate all the hands.

    // check dealers hand
    // dealer_->cards
    std::vector<std::shared_ptr<Card>> all_cards;
    all_cards.insert(all_cards.end(), dealer_->cards.begin(), dealer_->cards.end());
    all_cards.insert(all_cards.end(), community_cards_.begin(), community_cards_.end());
    std::cout << "dealer has:  " << std::endl;
    auto dealer_hand_value = s.evaluate(all_cards);
    std::cout << std::endl;

    // check if dealer has pair or better.
    bool ante_pushes = true;
    if (s.hand_rank(dealer_hand_value) > 1)
    {
        ante_pushes = false;
    }
    // check players cards
    for (auto &playerPtr : players_)
    {

        all_cards.clear();
        all_cards.insert(all_cards.end(), playerPtr->cards.begin(), playerPtr->cards.end());
        all_cards.insert(all_cards.end(), community_cards_.begin(), community_cards_.end());

        std::cout << playerPtr->name_ << " has:" << std::endl;

        auto player_hand_value = s.evaluate(all_cards);
        int player_hand_rank = s.hand_rank(player_hand_value);
        if (s.isRoyalFlush(player_hand_value))
        {
            player_hand_rank = 10;
        }

        int total_payout_to_player = 0;

        if (playerPtr->bet_ != 0) // if player surrendered, they forfeit everything except trips.
        {

            if (player_hand_value > dealer_hand_value)
            {
                std::cout << playerPtr->name_ << " has beat the dealer." << std::endl;

                // the ante and play bet wins (only if ante is not a push when dealer has nothing)
                if (ante_pushes)
                {
                    // meaning they keep their ante, put it back in their wallet
                    total_payout_to_player += playerPtr->ante_;
                    std::cout << "ante push (no qualify)" << std::endl;
                }
                else
                {
                    // add ante payout to players overall pot
                    // they keep their original ante + a payout
                    total_payout_to_player += playerPtr->ante_ * 2;
                    std::cout << "ante addtional pay out " << playerPtr->ante_ << std::endl;
                }

                // if player has higher than straight or better, the blind bet wins
                // #TODO convert magic number 5 to enum
                if (player_hand_rank >= 5)
                {

                    // they keep their original blind, plus a bonus.
                    total_payout_to_player += playerPtr->blind_;
                    total_payout_to_player += blind_payout(playerPtr->blind_, player_hand_rank);
                    std::cout << "blind additional pay out " << blind_payout(playerPtr->blind_, player_hand_rank) << std::endl;
                }
                else
                {
                    // less than a straight, blind bet pushes
                    total_payout_to_player += playerPtr->blind_;
                    std::cout << "blind push" << std::endl;
                }

                // now add their normal bet
                // eg if they bet 100, match them 100
                total_payout_to_player += playerPtr->bet_ * 2;
                std::cout << " bet paid out " << playerPtr->bet_ << std::endl;

                // e.g. player has high card better than dealer.
                // only the play bet is paid. nothing else (except trips calculated later)

                playerPtr->number_wins += 1;
            }
            else if (player_hand_value == dealer_hand_value)
            {
                std::cout << playerPtr->name_ << " has tied dealer." << std::endl;
                // everything pushes
                // blind bet pushes
                // pay out pushes
                std::cout << "all push (tie)" << std::endl;

                total_payout_to_player += playerPtr->blind_;
                total_payout_to_player += playerPtr->ante_;
                total_payout_to_player += playerPtr->bet_;
                playerPtr->num_ties += 1;
            }
            else
            {
                std::cout << playerPtr->name_ << " has lost against the dealer." << std::endl;
                // lose everything except checking trips.
                playerPtr->number_losses += 1;
            }
        }

        // check trips
        if (player_hand_rank > 3)
        {
            // #TODO check if we need to add the original trips bet, or its just the total mulitplier
            int trips_payout_val = trips_payout(playerPtr->trips_, player_hand_rank);
            std::cout << "trips payout" << trips_payout_val << std::endl;
            total_payout_to_player += trips_payout_val;
            if (trips_payout_val > 0)
            {
                playerPtr->num_trips_paid += 1;
            }
            playerPtr->num_trips_hit += 1;
            playerPtr->trips_revenue += trips_payout_val;
        }

        // pay the player
        int total_profit_this_round = total_payout_to_player - (playerPtr->ante_ + playerPtr->blind_ + playerPtr->bet_ + playerPtr->trips_);
        std::cout << playerPtr->name_ << " is to be paid $" << total_payout_to_player << std::endl;
        std::cout << playerPtr->name_ << " total profit this round: " << total_profit_this_round << std::endl;
        playerPtr->wallet_ += total_payout_to_player;

        std::cout << playerPtr->name_ << " wallet balance: " << playerPtr->wallet_ << std::endl;

        // resetPlayer(playerPtr);
        playerPtr->resetAfterRoundEnd();
    }
    dealer_->resetAfterRoundEnd();
}

void Round::payout(std::shared_ptr<Player> &player, int ante, int blind, int bet)
{
    std::cout << "collect chips, or pay out" << std::endl;
}

void Round::go()
{
    auto currentStateIdx = static_cast<int>(currentState);
    std::cout << "starting round with state " << getRoundName(currentState) << " " << currentStateIdx << std::endl;

    switch (currentState)
    {
    case RoundState::PREDEAL:
        predeal();
        break;
    case RoundState::PREFLOP:
        preflop();
        break;

    case RoundState::FLOP:
        flop();
        break;
    case RoundState::TURN_AND_RIVER:
        turnAndRiver();
        break;
    case RoundState::SHOWDOWN:
        showdown();
        break;
    case RoundState::PAYOUT:
        break;
    default:
        std::cout << "nothing to do. bad case" << std::endl;
    }

    // move to next state;
    currentStateIdx++;
    currentState = static_cast<RoundState>(currentStateIdx);
}