#include "card.h"
#include <iostream>
#include <string>

const char possibleSuits[4] = {'D', 'C', 'H', 'S'};
const char possiblePips[13] = {'A', '2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K'};

Card::Card(char suit, char pip) : suit_(suit), pip_(pip) {}

std::string Card::getCardString()
{
    return "[" + std::to_string(pip_) + " " + std::to_string(suit_) + "]";
}

void Card::displayCard()
{
    std::cout << "[" << pip_ << " " << suit_ << "]";
    // std::cout << getCardString();
}

Deck::Deck()
{
    cards_.reserve(52);
    std::cout << "Preparing deck..." << std::endl;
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
    getDeckLength();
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
    std::shuffle(std::begin(cards_), std::end(cards_), getRandomEngine(true));
}

void Deck::burnOne()
{
    cards_.pop_back();
    getDeckLength();
}

std::shared_ptr<Card> Deck::giveOne()
{
    auto card = cards_.back();
    cards_.pop_back();
    getDeckLength();
    return card;
}

size_t Deck::getDeckLength()
{
    // std::cout << "There are " << cards_.size() << " cards in the deck" << std::endl;
    return cards_.size();
}

void printCardVec(CardVec &card_vec)
{
    for (const auto &cardPtr : card_vec)
    {
        cardPtr->displayCard();
    }
    std::cout << std::endl;
}