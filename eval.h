#pragma once
#include "OMPEval/omp/HandEvaluator.h"
#include "card.h"
#include <iostream>
#include <unordered_map>
#include <string>
#include <cmath>
#include <memory>
using namespace omp;

// Create a Hand from a card. CardIdx is an integer between 0 and 51, so that CARD = 4 * RANK + SUIT, where
// rank ranges from 0 (deuce) to 12 (ace) and suit is from 0 (spade) to 3 (diamond).

int char_to_hand_idx(char pip, char suit);

class SimToOmp
{
public:
    int evaluate(std::vector<std::shared_ptr<Card>> cards);
    int hand_rank(int hand_value);
    bool isRoyalFlush(int hand_value);

private:
    HandEvaluator eval;
};
