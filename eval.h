
#include "OMPEval/omp/HandEvaluator.h"
#include "card.h"
#include <iostream>
#include <unordered_map>
#include <string>
#include <cmath>
using namespace omp;

// Create a Hand from a card. CardIdx is an integer between 0 and 51, so that CARD = 4 * RANK + SUIT, where
// rank ranges from 0 (deuce) to 12 (ace) and suit is from 0 (spade) to 3 (diamond).

class SimToOmp
{
public:
    int evaluate(std::vector<Card>);
    SimToOmp();

private:
    HandEvaluator eval;
};

const std::unordered_map<char, int> pip_to_rank = {
    {'2', 0},
    {'3', 1},
    {'4', 2},
    {'5', 3},
    {'6', 4},
    {'7', 5},
    {'8', 6},
    {'9', 7},
    {'T', 8},
    {'J', 9},
    {'Q', 10},
    {'K', 11},
    {'A', 12},
};

const std::unordered_map<char, int> suit_to_val = {
    {'S', 0},
    {'H', 1},
    {'C', 2},
    {'D', 3},
};

const std::unordered_map<int, std::string> hand_rank_to_name_map = {
    {1, "High Card"},
    {2, "Pair"},
    {3, "Two Pair"},
    {4, "Trips"},
    {5, "Straight"},
    {6, "Flush"},
    {7, "Full House"},
    {8, "Quads"},
    {9, "Straight Flush"},
};

const std::string hand_val_to_name(int hand_value)
{
    return hand_rank_to_name_map.at(std::floor(hand_value / 4096));
}

int char_to_hand_idx(char pip, char suit)
{
    int rank_val = pip_to_rank.at(pip);
    int suit_val = suit_to_val.at(suit);
    int card_idx = 4 * rank_val + suit_val;
    return card_idx;
}

int evaluate()
{

    HandEvaluator eval;

    int hand_val;

    int c1 = 0;
    int c2 = 0;
    int c3 = 0;
    int c4 = 0;
    int c5 = 0;

    // Quads
    c1 = char_to_hand_idx('Q', 'D');
    c2 = char_to_hand_idx('Q', 'C');
    c3 = char_to_hand_idx('Q', 'H');
    c4 = char_to_hand_idx('Q', 'S');
    c5 = char_to_hand_idx('T', 'H');

    Hand h16 = Hand::empty() + Hand(c1) + Hand(c2) + Hand(c3) + Hand(c4) + Hand(c5);
    hand_val = eval.evaluate(h16);
    std::cout << hand_val << " " << hand_val_to_name(hand_val) << std::endl;

    return 0;
}
