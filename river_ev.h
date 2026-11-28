#pragma once
#include "OMPEval/omp/HandEvaluator.h"
#include "settlement.h"

struct RiverReturns
{
    double playOne;
    double extraUnit;
};

// Exact expectation against every dealer holding compatible with visible cards.
inline RiverReturns riverReturns(const omp::HandEvaluator& evaluator, const omp::Hand& board,
                                 const omp::Hand& player, const std::array<bool, 52>& known)
{
    const int score = evaluator.evaluate(player);
    const int category = score == 36874 ? 10 : score / 4096;
    double play = 0;
    int holdings = 0, winsMinusLosses = 0;
    for (int first = 0; first < 52; ++first)
    {
        if (known[first]) continue;
        const auto partial = board + omp::Hand(first);
        for (int second = first + 1; second < 52; ++second)
        {
            if (known[second]) continue;
            const int dealer = evaluator.evaluate(partial + omp::Hand(second));
            play += settleHand(score, dealer, category, 10, 10, 10, 0).total() - 30;
            winsMinusLosses += (score > dealer) - (score < dealer);
            ++holdings;
        }
    }
    return {play / holdings, 10.0 * winsMinusLosses / holdings};
}
