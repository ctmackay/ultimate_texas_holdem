#pragma once
#include <array>

// Gross returns include the player's original stake. Whole-dollar stakes
// and half-dollar Blind returns are exactly representable in double.
struct Returns
{
    double ante = 0, play = 0, blind = 0, trips = 0;
    double total() const { return ante + play + blind + trips; }
};

inline Returns settleHand(int playerScore, int dealerScore, int category,
                          int ante, int blind, int play, int trips)
{
    constexpr std::array<int, 11> tripsOdds = {0,0,0,0,3,5,6,8,30,40,50};
    constexpr std::array<double, 11> blindOdds = {0,0,0,0,0,1,1.5,3,10,50,500};
    Returns paid;
    if (category >= 4) paid.trips = trips * (1.0 + tripsOdds.at(category));
    if (play == 0) return paid;

    const bool qualified = dealerScore / 4096 >= 2;
    if (!qualified || playerScore == dealerScore) paid.ante = ante;
    if (playerScore > dealerScore)
    {
        if (qualified) paid.ante = 2.0 * ante;
        paid.play = 2.0 * play;
        paid.blind = blind * (1.0 + blindOdds.at(category));
    }
    else if (playerScore == dealerScore)
    {
        paid.play = play;
        paid.blind = blind;
    }
    return paid;
}
