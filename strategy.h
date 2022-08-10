#include <memory>
#include "card.h"
#include <vector>
#include "eval.h"
class Strategy
{
public:
    virtual int makePreflopDecision() = 0;
    virtual int makeFlopDecision(CardVec &community_cards) = 0;
    virtual int makeTurnAndRiverDecision(CardVec &community_cards) = 0;
    void setHoleCards(CardVec& hole_cards);

protected:
    CardVec hole_cards_;

};

class StandardStrategy : public Strategy
{

public:
    int makePreflopDecision() override;
    int makeFlopDecision(CardVec &community_cards) override;
    int makeTurnAndRiverDecision(CardVec &community_cards) override;

private:
    SimToOmp evaluator_;
};


// todo fill in random strategy
// class RandomStrategy : public Strategy
// {

// public:
//     int makePreflopDecision() override;
//     int makeFlopDecision(CardVec &community_cards) override;
//     int makeTurnAndRiverDecision(CardVec &community_cards) override;

// };