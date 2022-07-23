#include <vector>
#include <memory>

const char possibleSuits[4] = {'D', 'C', 'H', 'S'};
const char possiblePips[13] = {'A', '2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K'};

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
