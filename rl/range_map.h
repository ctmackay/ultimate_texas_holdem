#pragma once
#include "river_ev.h"
#include <algorithm>
#include <cmath>
#include <random>
#include <stdexcept>

struct SampleMean
{
    double sum = 0, squares = 0;
    void add(double value)
    {
        sum += value;
        squares += value * value;
    }

    std::array<double, 2> meanAndCi(int samples) const
    {
        const double mean = sum / samples;
        const double variance = (squares - sum * mean) / (samples - 1);
        return {mean, 1.96 * std::sqrt(std::max(0.0, variance) / samples)};
    }
};

// $10 Ante + Blind, no fees or Trips. Sample boards, integrate over dealer cards.
inline std::pair<std::array<std::array<double, 2>, 9>, int> evaluateStartingHand(
    int first, int second, int samples, unsigned seed)
{
    if (first < 0 || first >= 52 || second < 0 || second >= 52 || first == second || samples < 2)
        throw std::invalid_argument("Use two distinct cards from 0 to 51 and at least two boards");

    std::mt19937 rng(seed);
    const omp::HandEvaluator evaluator;
    const auto hole = omp::Hand(first) + omp::Hand(second);
    std::array<int, 50> deck{};
    int size = 0;
    for (int card = 0; card < 52; ++card)
        if (card != first && card != second) deck[size++] = card;

    std::array<bool, 52> known{};
    known[first] = known[second] = true;
    std::array<SampleMean, 9> totals{};
    const int calibration = std::min(samples, 8192);
    std::array<double, 3> calibrationTotals{};
    int continuation = 0;
    for (int sample = -calibration; sample < samples; ++sample)
    {
        std::array<int, 5> swaps{};
        auto board = omp::Hand::empty();
        for (int i = 0; i < 3; ++i)
        {
            swaps[i] = std::uniform_int_distribution<int>(i, 49)(rng);
            std::swap(deck[i], deck[swaps[i]]);
            known[deck[i]] = true;
            board += omp::Hand(deck[i]);
        }
        // Same rule as StandardStrategy::makeFlopDecision.
        const bool betFlop = evaluator.evaluate(board + hole) / 4096 > evaluator.evaluate(board) / 4096;
        for (int i = 3; i < 5; ++i)
        {
            swaps[i] = std::uniform_int_distribution<int>(i, 49)(rng);
            std::swap(deck[i], deck[swaps[i]]);
            known[deck[i]] = true;
            board += omp::Hand(deck[i]);
        }
        const auto values = riverReturns(evaluator, board, board + hole, known);
        const double wait = std::max(-20.0, values.playOne);
        const double playTwo = values.playOne + values.extraUnit;
        const double playThree = playTwo + values.extraUnit;
        const double playFour = playThree + values.extraUnit;
        const std::array<double, 3> checkPaths = {betFlop ? playTwo : wait, wait, playTwo};
        if (sample < 0)
        {
            for (size_t i = 0; i < checkPaths.size(); ++i) calibrationTotals[i] += checkPaths[i];
            if (sample == -1)
                continuation = static_cast<int>(std::max_element(calibrationTotals.begin(),
                    calibrationTotals.end()) - calibrationTotals.begin());
        }
        else
        {
            const double check = checkPaths[continuation];
            const std::array<double, 9> net = {check, playThree, playFour, wait, playTwo,
                                             check - playThree, check - playFour, playThree - playFour,
                                             wait - playTwo};
            for (size_t i = 0; i < net.size(); ++i) totals[i].add(net[i]);
        }
        for (int i = 4; i >= 0; --i)
        {
            known[deck[i]] = false;
            std::swap(deck[i], deck[swaps[i]]);
        }
    }
    std::array<std::array<double, 2>, 9> result{};
    for (size_t i = 0; i < result.size(); ++i) result[i] = totals[i].meanAndCi(samples);
    return {result, continuation};
}
