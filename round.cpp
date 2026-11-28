#include "round.h"
#include "settlement.h"
#include <iostream>

Round::Round(std::shared_ptr<Deck> &deck, std::vector<std::shared_ptr<Gambler>> &players, std::shared_ptr<Dealer> &dealer, bool externalActions)
    : deck_(deck), players_(players), dealer_(dealer), externalActions_(externalActions),
      verbose_(!externalActions && std::any_of(players.begin(), players.end(),
              [](const auto& p) { return !p->simulation_mode_; })) {}

void Round::predeal()
{
    if (verbose_) std::cout << "predeal, prompt players for initial bet" << std::endl;
    for (auto &playerPtr : players_)
    {
        playerPtr->prompt_predeal();
    }
}

void Round::preflop()
{
    if (verbose_) std::cout << "dealing cards." << std::endl;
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


    if (externalActions_) return;
    // ask players how much they want to bet.
    for (auto &playerPtr : players_)
    {
        if (verbose_) std::cout << playerPtr->name_ << " has :" << std::endl;
        if (verbose_) playerPtr->showHoleCards();
        playerPtr->prompt_preflop();
    }
}

void Round::flop()
{
    dealBoard(3);
    if (externalActions_) return;
    for (auto &playerPtr : players_)
    {
        playerPtr->prompt_flop(community_cards_);
    }
}
void Round::turnAndRiver()
{
    dealBoard(2);
    if (externalActions_) return;
    for (auto &playerPtr : players_)
    {
        playerPtr->prompt_turn_and_river(community_cards_);
    }
}

void Round::dealBoard(int count)
{
    for (int i = 0; i < count; ++i)
        community_cards_.push_back(deck_->giveOne());
    if (verbose_) printCardVec(community_cards_);
}

void Round::showdown()
{
    SimToOmp s;

    if (verbose_) std::cout << "showdown, players show their cards" << std::endl;
    // evaluate all the hands.

    // check dealers hand
    // dealer_->cards
    std::vector<std::shared_ptr<Card>> all_cards;
    all_cards.insert(all_cards.end(), dealer_->cards.begin(), dealer_->cards.end());
    all_cards.insert(all_cards.end(), community_cards_.begin(), community_cards_.end());
    if (verbose_) std::cout << "dealer has:  " << std::endl;
    if (verbose_) dealer_->showHoleCards();
    auto dealer_hand_value = s.evaluate(all_cards);

    // check players cards
    for (auto &playerPtr : players_)
    {

        all_cards.clear();
        all_cards.insert(all_cards.end(), playerPtr->cards.begin(), playerPtr->cards.end());
        all_cards.insert(all_cards.end(), community_cards_.begin(), community_cards_.end());

        if (verbose_) playerPtr->showHoleCards();

        auto player_hand_value = s.evaluate(all_cards);
        int player_hand_rank = s.hand_rank(player_hand_value);
        if (s.isRoyalFlush(player_hand_value))
        {
            player_hand_rank = 10;
        }

        const auto paid = settleHand(player_hand_value, dealer_hand_value, player_hand_rank,
                                     playerPtr->ante_, playerPtr->blind_, playerPtr->bet_, playerPtr->trips_);
        const double total_payout_to_player = paid.total();
        if (playerPtr->bet_ > 0)
        {
            if (player_hand_value > dealer_hand_value) ++playerPtr->number_wins;
            else if (player_hand_value == dealer_hand_value) ++playerPtr->num_ties;
            else ++playerPtr->number_losses;
        }
        if (player_hand_rank >= 4) ++playerPtr->num_trips_hit;
        if (paid.trips > 0) ++playerPtr->num_trips_paid;
        playerPtr->trips_revenue += paid.trips;
        playerPtr->wallet_ += total_payout_to_player;
        if (verbose_)
        {
            std::cout << "Returned on ante, play, blind, trips: " << paid.ante << ", "
                  << paid.play << ", " << paid.blind << ", " << paid.trips << '\n';

            const auto stake = playerPtr->ante_ + playerPtr->blind_ + playerPtr->bet_ + playerPtr->trips_;
            std::cout << playerPtr->name_ << " total profit this round: " << total_payout_to_player - stake << '\n';
            std::cout << playerPtr->name_ << " wallet balance: " << playerPtr->wallet_ << '\n';
        }
        playerPtr->resetAfterRoundEnd();
    }
    dealer_->resetAfterRoundEnd();
}

void Round::go()
{
    auto currentStateIdx = static_cast<int>(currentState);
    if (verbose_) std::cout << "starting round with state " << getRoundName(currentState) << " " << currentStateIdx << std::endl;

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
        if (verbose_) std::cout << "nothing to do. bad case" << std::endl;
    }

    // move to next state;
    currentStateIdx++;
    currentState = static_cast<RoundState>(currentStateIdx);
}