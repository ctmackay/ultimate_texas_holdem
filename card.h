#pragma once
#include <vector>
#include <memory>

class Card
{
public:
    char suit_;
    char pip_;
    Card(char suit, char pip);
    void displayCard();
};

class Deck
{
public:
    std::vector<std::shared_ptr<Card>> cards_;
    Deck();
    void shuffle();
    void printAll();
};
