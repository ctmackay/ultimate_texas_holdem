
#include "eval.h"

// Create a Hand from a card. CardIdx is an integer between 0 and 51, so that CARD = 4 * RANK + SUIT, where
// rank ranges from 0 (deuce) to 12 (ace) and suit is from 0 (spade) to 3 (diamond).

std::unordered_map<char, int> pip_to_rank = {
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

std::unordered_map<char, int> suit_to_val = {
    {'S', 0},
    {'H', 1},
    {'C', 2},
    {'D', 3},
};

std::unordered_map<int, std::string> hand_rank_to_name_map = {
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

int get_hand_rank(int hand_value)
{
    return std::floor(hand_value / 4096);
}

std::string hand_val_to_name(int hand_value)
{
    return hand_rank_to_name_map[get_hand_rank(hand_value)];
}

int char_to_hand_idx(char pip, char suit)
{
    int rank_val = pip_to_rank[pip];
    int suit_val = suit_to_val[suit];
    int card_idx = 4 * rank_val + suit_val;
    return card_idx;
}

int SimToOmp::evaluate(std::vector<std::shared_ptr<Card>> cards)
{

    HandEvaluator eval;

    Hand h = Hand::empty();
    for (auto &cardPtr : cards)
    {
        cardPtr->displayCard();
        auto c5 = char_to_hand_idx(cardPtr->pip_, cardPtr->suit_);
        h += Hand(c5);
    }

    auto hand_val = eval.evaluate(h);
    std::cout << hand_val << " " << hand_val_to_name(hand_val) << std::endl;

    return hand_val;
}
int SimToOmp::hand_rank(int hand_value)
{
    return get_hand_rank(hand_value);
}

bool SimToOmp::isRoyalFlush(int hand_value)
{
    return hand_value == 36874;
}

// int main()
// {

//     auto deck = new Deck();
//     deck->shuffle();
//     std::vector<std::shared_ptr<Card>> card_sample;

//     for (int i = 0; i < 7; i++)
//     {
//         auto card = deck->giveOne();
//         card->displayCard();
//         card_sample.emplace_back(std::move(card));
//     }

//     SimToOmp s;
//     s.evaluate(card_sample);
// }