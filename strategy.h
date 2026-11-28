#pragma once
#include <memory>
#include "card.h"
#include <vector>
#include "eval.h"
#include <string>
class BettingStrategy
{
public:
    virtual ~BettingStrategy() = default;
    virtual int makePreflopDecision() = 0;
    virtual int makeFlopDecision(CardVec &community_cards) = 0;
    virtual int makeTurnAndRiverDecision(CardVec &community_cards) = 0;
    void setHoleCards(CardVec &hole_cards);
    virtual std::string getStrategyName() const = 0;

protected:
    CardVec hole_cards_;

private:
    int asdf;
};

class StandardStrategy : public BettingStrategy
{

public:
    std::string getStrategyName() const override { return "StandardStrategy"; }
    int makePreflopDecision() override;
    int makeFlopDecision(CardVec &community_cards) override;
    int makeTurnAndRiverDecision(CardVec &community_cards) override;

private:
    SimToOmp evaluator_;
};

// TODO fill in random strategy
class RandomStrategy : public BettingStrategy
{

public:
    std::string getStrategyName() const override { return "RandomStrategy"; }
    int makePreflopDecision() override;
    int makeFlopDecision(CardVec &community_cards) override;
    int makeTurnAndRiverDecision(CardVec &community_cards) override;
};