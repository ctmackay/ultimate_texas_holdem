#include "card.h"
#include <iostream>
#include "random_util.h"

Card::Card(char suit, char pip) : suit_(suit), pip_(pip) {}
void Card::displayCard()
{
    std::cout << "[" << pip_ << " " << suit_ << "]";
}

Deck::Deck()
{
    std::cout << "deck ctor" << std::endl;
    for (int i = 0; i < 4; i++)
    {
        char suit = possibleSuits[i];
        for (int j = 0; j < 13; j++)
        {
            char pip = possiblePips[j];
            // #TODO std::make_shared<Card)(suit,pip) vs new Card(suit,pip)?
            cards_.emplace_back(new Card(suit, pip));
        }
    }
}

void Deck::printAll()
{
    int count = 1;
    for (const auto &cardPtr : cards_)
    {
        cardPtr->displayCard();
        if (count % 13 == 0)
        {
            std::cout << std::endl;
        }
        count++;
    }
}
void Deck::shuffle()
{
    std::shuffle(std::begin(cards_), std::end(cards_), engine);
}
