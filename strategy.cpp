#include "strategy.h"
#include <unordered_map>

constexpr int preflop_bet_options[3] = {0, 3, 4};
constexpr int flop_bet_options[3] = {0, 2};
constexpr int river_bet_options[3] = {0, 1};

const std::unordered_map<char, int> pip_position_for_matrix = {
    {'A', 0},
    {'K', 1},
    {'Q', 2},
    {'J', 3},
    {'T', 4},
    {'9', 5},
    {'8', 6},
    {'7', 7},
    {'6', 8},
    {'5', 9},
    {'4', 10},
    {'3', 11},
    {'2', 12}};

constexpr int std_bet_strategy_matrix[13][13] = {
    // suited is top diagonal, unsuited bottom diagonal
    // 0 1  2  3  4  5  6  7  8  9  10 11 12
    // A K  Q  J  T  9  8  7  6  5  4  3  2
    {4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4}, // A 0
    {4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4}, // K 1
    {4, 4, 4, 4, 4, 4, 4, 4, 4, 0, 0, 0, 0}, // Q 2
    {4, 4, 4, 4, 4, 4, 4, 0, 0, 0, 0, 0, 0}, // J 3
    {4, 4, 4, 4, 4, 4, 0, 0, 0, 0, 0, 0, 0}, // T 4
    {4, 4, 4, 4, 0, 4, 0, 0, 0, 0, 0, 0, 0}, // 9 5
    {4, 4, 4, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0}, // 8 6
    {4, 4, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0}, // 7 7
    {4, 4, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0}, // 6 8
    {4, 4, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0}, // 5 8
    {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0}, // 4 10
    {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0}, // 3 11
    {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4}, // 2 12
};


// Todo make this base class more interesting.
void BettingStrategy::setHoleCards(CardVec &hole_cards)
{
    hole_cards_ = hole_cards;
}
int BettingStrategy::makePreflopDecision(){
    std::cout<<"using shit strategy. this is a bug."<<std::endl;
    return 0;
}
int BettingStrategy::makeFlopDecision(CardVec &community_cards)
{
    return 0;
}
int BettingStrategy::makeTurnAndRiverDecision(CardVec &community_cards)
{
    return 1;
}

int StandardStrategy::makePreflopDecision()
{

    auto c1 = hole_cards_.back();
    auto c2 = hole_cards_.front();

    auto p1 = c1->pip_;
    auto p2 = c2->pip_;

    bool is_suited = c1->suit_ == c2->suit_;
    bool is_pocket_pair = p1 == p2;
    std::cout << p1 << p2 << is_suited << " ";

    int tmp_pip_idx_1 = pip_position_for_matrix.at(p1);
    int tmp_pip_idx_2 = pip_position_for_matrix.at(p2);
    int pip_idx_1 = tmp_pip_idx_1;
    int pip_idx_2 = tmp_pip_idx_2;

    // if suited, we must take the top half of the diagonal.
    // therefore, we must using the i values. AKA use the vertical columns
    // e.g. JT suited.
    // would be position i = 3, j = 4

    // another example Q, 6 offsuit.
    // i = 8, j = 2
    // but Q6 suited would be
    // i = 2, j = 8
    // better language, row = j, col = i

    if (is_suited)
    {
        // if pip idx is greater than the 2nd card
        // that means it has lower value than second card
        // therefore we need to treat it as the secondary card.
        // this matters when looking up the suited vs non suited matrix.

        if (tmp_pip_idx_1 > tmp_pip_idx_2)
        {
            // swap the order, to get highest value card first.
            pip_idx_1 = tmp_pip_idx_2;
            pip_idx_2 = tmp_pip_idx_1;
        }
    }
    else
    {
        // not suited.
        // and NOT out of order
        if (tmp_pip_idx_1 < tmp_pip_idx_2)
        {
            // swap the order, to get lowest value card first.
            pip_idx_1 = tmp_pip_idx_2;
            pip_idx_2 = tmp_pip_idx_1;
        }
    }

    // now look up its action in the betting matrix.
    return std_bet_strategy_matrix[pip_idx_1][pip_idx_2];
}
int StandardStrategy::makeFlopDecision(CardVec &community_cards)
{
    auto board_value = evaluator_.evaluate(community_cards);
    CardVec merged;
    merged.insert(merged.end(), hole_cards_.begin(), hole_cards_.end());
    merged.insert(merged.end(), community_cards.begin(), community_cards.end());

    auto combined_hand_value = evaluator_.evaluate(merged);
    // if our hand improved after seeing the flop, bet
    if (evaluator_.hand_rank(combined_hand_value) > evaluator_.hand_rank(board_value))
    {
        return 2;
    }
    return 0;
}
int StandardStrategy::makeTurnAndRiverDecision(CardVec &community_cards)
{
    auto board_value = evaluator_.evaluate(community_cards);
    CardVec merged;
    merged.insert(merged.end(), hole_cards_.begin(), hole_cards_.end());
    merged.insert(merged.end(), community_cards.begin(), community_cards.end());

    auto combined_hand_value = evaluator_.evaluate(merged);
    // if our hand improved at all after turn and river.
    if (combined_hand_value > board_value)
    {
        return 1;
    }
    // fold.
    return 0;
}



int RandomStrategy::makePreflopDecision()
{
    int selector = generateRandomInteger(0, 2, 1);
    return preflop_bet_options[selector];
}

int RandomStrategy::makeFlopDecision(CardVec &community_cards)
{
    int selector = generateRandomInteger(0, 1, 1);
    return flop_bet_options[selector];
}

int RandomStrategy::makeTurnAndRiverDecision(CardVec &community_cards)
{
    int selector = generateRandomInteger(0, 1, 1);
    return river_bet_options[selector];
}



void test_hole_cards()
{
    Deck deck;
    deck.shuffle();

    StandardStrategy strategy;

    CardVec hole_cards_1;
    CardVec hole_cards_2;

    // Q6 suited (clubs)
    hole_cards_1.emplace_back(new Card('C', 'Q'));
    hole_cards_1.emplace_back(new Card('C', '6'));
    strategy.setHoleCards(hole_cards_1);
    std::cout << strategy.makePreflopDecision() << std::endl;

    // // Q6 offsuit (Hearts and Diamonds)
    hole_cards_2.emplace_back(new Card('H', 'Q'));
    hole_cards_2.emplace_back(new Card('D', '6'));

    strategy.setHoleCards(hole_cards_2);
    std::cout << strategy.makePreflopDecision() << std::endl;

    CardVec hole_cards;
    for (int i = 0; i < 52 / 2; i++)
    {
        hole_cards.emplace_back(std::move(deck.giveOne()));
        hole_cards.emplace_back(std::move(deck.giveOne()));

        strategy.setHoleCards(hole_cards);
        std::cout << strategy.makePreflopDecision() << std::endl;
        hole_cards.clear();
    }
}
// int main()
// {
//     test_hole_cards();
//     return 0;
// }