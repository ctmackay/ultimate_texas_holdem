#include "../eval.h"
#include "../settlement.h"
#include "../river_ev.h"
#include "../strategy.h"
#include <stdexcept>

CardVec cards(std::initializer_list<const char*> values)
{
    CardVec result;
    for (auto value : values)
        result.push_back(std::make_shared<Card>(value[1], value[0]));
    return result;
}

void expect(double actual, double expected, const char* description)
{
    if (actual != expected) throw std::runtime_error(description);
}

RiverReturns riverFixture(const CardVec& boardCards, const CardVec& hole)
{
    omp::Hand board = omp::Hand::empty();
    std::array<bool, 52> known{};
    for (const auto& card : boardCards)
    {
        const auto id = char_to_hand_idx(card->pip_, card->suit_);
        board += omp::Hand(id);
        known[id] = true;
    }
    auto player = board;
    for (const auto& card : hole)
    {
        const auto id = char_to_hand_idx(card->pip_, card->suit_);
        player += omp::Hand(id);
        known[id] = true;
    }
    return riverReturns(omp::HandEvaluator(), board, player, known);
}

int main()
{
    SimToOmp eval;
    auto royal = cards({"TS", "JS", "QS", "KS", "AS"});
    auto hole = cards({"3D", "5D"});
    StandardStrategy strategy;
    strategy.setHoleCards(hole);
    expect(strategy.makeTurnAndRiverDecision(royal), 1, "Play a guaranteed royal tie");
    int royalScore = eval.evaluate(royal);
    expect(eval.isRoyalFlush(royalScore), true, "Royal score");
    expect(settleHand(royalScore, royalScore, 10, 10, 10, 10, 0).total(), 30, "Return all main stakes");
    expect(settleHand(royalScore, royalScore, 10, 10, 10, 0, 0).total(), 0, "Fold forfeits both stakes");
    const auto shared = riverFixture(royal, hole);
    expect(shared.playOne, 0, "Exact river always pushes with a shared royal");
    expect(shared.extraUnit, 0, "Larger Play wager has no effect on a shared royal");
    const auto exclusive = riverFixture(cards({"QS", "KS", "AS", "2H", "4D"}), cards({"TS", "JS"}));
    expect(exclusive.extraUnit, 10, "Dealer enumeration excludes both hero cards");

    auto player = eval.evaluate(cards({"2C","3D","4H","7S","9C","JD","KH"}));
    auto dealer = eval.evaluate(cards({"5C","AD","4H","7S","9C","JD","KH"}));
    expect(settleHand(player, dealer, 1, 5, 5, 20, 0).total(), 5, "Losing high card ante refund");
    expect(settleHand(dealer, player, 1, 5, 5, 20, 0).total(), 50, "Winning high card ante refund");

    const int tripsGross[] = {4,6,7,9,31,41,51};
    const double blindGross[] = {5,10,12.5,20,55,255,2505};
    for (int category = 4; category <= 10; ++category)
    {
        int score = category * 4096;
        const auto win = settleHand(score, 8192, category, 5, 5, 20, 1);
        expect(win.blind, blindGross[category-4], "Blind return");
        expect(win.ante + win.play, 50, "Qualified ante and play win");
        for (auto opponent : {8192, score, score+1})
            expect(settleHand(score, opponent, category, 5, 5, 20, 1).trips,
                   tripsGross[category-4], "Trips independent of showdown");
        expect(settleHand(score, score, category, 5, 5, 0, 1).total(),
               tripsGross[category-4], "Trips survives fold");
    }
}
