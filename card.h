#pragma once
#include <vector>
#include <memory>
#include "random_util.h"

class Card
{
public:
    char suit_;
    char pip_;
    Card(char suit, char pip);
    std::string getCardString();
    void displayCard();
};

class Deck
{
public:
    std::vector<std::shared_ptr<Card>> cards_;
    Deck();
    void shuffle();
    void printAll();
    void burnOne();
    std::shared_ptr<Card> giveOne();
    int getDeckLength();
};

using CardVec = std::vector<std::shared_ptr<Card>>;

void printCardVec(std::vector<std::shared_ptr<Card>> &card_vec);
