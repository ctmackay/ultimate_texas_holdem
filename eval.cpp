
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
    return int(std::floor(hand_value / 4096));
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

void print_starting_hand_matrix()
{
    std::vector<char> possiblePips = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};
    std::reverse(possiblePips.begin(), possiblePips.end());

    for (int i = 0; i < 13; i++)
    {
        auto p1 = possiblePips[i];
        auto suit1 = 'C';
        auto suit2 = 'S';
        for (int j = 0; j < 13; j++)
        {
            auto p2 = possiblePips[j];
            if (j == i)
            {
                // POCKET PAIR
                std::cout << p1 << p2 << "  ";
            }
            else if (j > i)
            {
                // SUITED
                std::cout << p1 << p2 << "s ";
            }
            else
            {
                /// OFFSUIT
                std::cout << p1 << p2 << "o ";
            }
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;


}
void evaluate_all_possible_hole_cards()
{
    SimToOmp s;
    std::vector<char> possiblePips = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};
    std::reverse(possiblePips.begin(), possiblePips.end());

    int values[13][13];
    int hand_strength = 0;

    for (int i = 0; i < 13; i++)
    {
        auto p1 = possiblePips[i];
        auto suit1 = 'C';
        auto suit2 = 'S';
        for (int j = 0; j < 13; j++)
        {
            std::vector<std::shared_ptr<Card>> hole_cards;
            auto p2 = possiblePips[j];
            if (j == i)
            {
                // POCKET PAIR
                hole_cards.emplace_back(new Card(suit1, p1));
                hole_cards.emplace_back(new Card(suit2, p2));
                hand_strength = s.evaluate(hole_cards);
                std::cout << p1 << p2 << "  ";
            }
            else if (j > i)
            {
                // SUITED
                hole_cards.emplace_back(new Card(suit1, p1));
                hole_cards.emplace_back(new Card(suit1, p2));
                hand_strength = s.evaluate(hole_cards);
                std::cout << p1 << p2 << "s ";
            }
            else
            {
                /// OFFSUIT
                hole_cards.emplace_back(new Card(suit1, p1));
                hole_cards.emplace_back(new Card(suit2, p2));
                hand_strength = s.evaluate(hole_cards);
                std::cout << p1 << p2 << "o ";
            }
            values[i][j] = hand_strength;
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;

    for (int i = 0; i < 13; i++)
    {
        for (int j = 0; j < 13; j++)
        {
            std::cout << values[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

// int main()
// {
//     // evaluate_all_possible_hole_cards();3
//     print_starting_hand_matrix();
//     // auto deck = new Deck();
//     // deck->shuffle();
//     // std::vector<std::shared_ptr<Card>> card_sample;

//     // for (int i = 0; i < 7; i++)
//     // {
//     //     auto card = deck->giveOne();
//     //     card->displayCard();
//     //     card_sample.emplace_back(std::move(card));
//     // }

//     // SimToOmp s;
//     // s.evaluate(card_sample);
// }
