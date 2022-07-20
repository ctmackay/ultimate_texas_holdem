#include <iostream>
#include <vector>
#include <memory>
#include <algorithm>
#include <random>
#include <chrono>
#include <string>
#include <cmath>

using namespace std;
const char possibleSuits[4] = {'D', 'C', 'H', 'S'};
const char possiblePips[13] = {'A', '2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K'};

unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
std::default_random_engine engine(seed);

enum RoundState
{
  NONE = 0,
  PREDEAL = 1,
  DEAL = 2, // AKA PREFLOP
  FLOP = 3,
  TURN_AND_RIVER = 4,
  SHOWDOWN = 5,
  PAYOUT = 6,
  COMPLETE = 7
};

const RoundState rounds[7]{PREDEAL, DEAL, FLOP, TURN_AND_RIVER, SHOWDOWN, PAYOUT, COMPLETE};

class Card
{
public:
  char suit_;
  char pip_;
  Card(char suit, char pip);
  void displayCard();
};

Card::Card(char suit, char pip) : suit_(suit), pip_(pip) {}
void Card::displayCard()
{
  std::cout << "[" << pip_ << " " << suit_ << "]";
}

class Deck
{
  // static constexpr char possibleSuits_[4] = {'D', 'C', 'H', 'S'};

public:
  vector<std::shared_ptr<Card>> cards_;
  Deck();
  void shuffle();
  void printAll();
};

Deck::Deck()
{
  std::cout << "deck ctor" << endl;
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
      std::cout << endl;
    }
    count++;
  }
}
void Deck::shuffle()
{
  std::shuffle(std::begin(cards_), std::end(cards_), engine);
}

int generateRandomInteger(int min, int max, int multiple_of)
{
  std::uniform_int_distribution<int> distr(min, max);
  int value = std::round((distr(engine)) / multiple_of) * multiple_of;
  return value;
}
class Player
{
public:
  string name_;
  vector<std::shared_ptr<Card>> cards;
  int wallet = 0;
};

class Dealer : public Player
{
};

class Gambler : public Player
{
public:
  int bet_ = 0;
  int ante_;
  int blind_;
  int trips_ = 0;
  int bad_beat_ = 0;
  bool simulation_mode_ = true;
  RoundState bet_in_state_ = NONE;
  explicit Gambler(string name, int buyIn) : Player()
  {
    name_ = name;
    wallet = buyIn;
  };
  void prompt_predeal()
  {
    int ante_and_blind = 0;
    if (simulation_mode_)
    {
      ante_and_blind = generateRandomInteger(5, 100, 5);
      trips_ = generateRandomInteger(0, 100, 5);
    }
    else
    {
      std::cout << "Add ante and blind (min 5, max 100): ";
      cin >> ante_and_blind;

      std::cout << "Insert trips (optional, 0 for no trips): ";
      cin >> trips_;
    }

    blind_ = ante_and_blind;
    ante_ = ante_and_blind;
    std::cout << name_ << " blind and ante: " << ante_and_blind
              << " and trips: " << trips_ << endl;
  }
  void prompt_preflop()
  {
    int multiplier = 1;
    // 0x, 3x, or 4x
    int post_deal_options[3] = {0, 3, 4};
    if (simulation_mode_)
    {
      int selector = generateRandomInteger(0, 2, 1);
      multiplier = post_deal_options[selector];
    }
    else
    {
      while (multiplier != 0 || multiplier != 3 || multiplier != 4)
      {
        std::cout << "enter preflop multipler (0x, 3x, or 4x): ";
        std::cin >> multiplier;
      }
    }
    bet_ = multiplier * blind_;
    if (bet_ != 0)
    {
      bet_in_state_ = DEAL;
    }
    std::cout << name_ << " bet a " << multiplier << "x for a total bet of " << bet_ << " in preflop phase" << endl;
  }

  void prompt_flop()
  {
    if (bet_in_state_ != NONE)
    {
      cout << name_ << " already bet in round " << bet_in_state_ << " skipping turn" << endl;
      return;
    }
    int multiplier = 999;
    // 0x, 3x, or 4x
    int flop_options[3] = {0, 2};
    if (simulation_mode_)
    {
      int selector = generateRandomInteger(0, 1, 1);
      multiplier = flop_options[selector];
    }
    else
    {
      while (multiplier != 0 || multiplier != 2)
      {
        std::cout << "enter preflop multipler (0x, 2x): ";
        std::cin >> multiplier;
      }
    }
    bet_ = multiplier * blind_;
    if (bet_ != 0)
    {
      bet_in_state_ = FLOP;
    }
    std::cout << name_ << " bet a " << multiplier << "x for a total bet of " << bet_ << " in flop phase" << endl;
  }
};

class Round
{
public:
  int curStateIdx = 0;
  RoundState currentState;
  vector<Card> community_cards;
  void go(Deck &deck, vector<Gambler> &players);
  Round();
  // std::shared_ptr<Deck> deck_;
};

Round::Round()
{
  // always start in predeal state
  currentState = PREDEAL;
}

void Round::go(Deck &deck, vector<Gambler> &players)
{
  std::cout << "starting round with state " << currentState << endl;
  // goal is to keep track of rounds current state
  // depending on current state, we perform an action
  // 1. state PREDEAL -> no cards are dealt yet

  // 1. PREDEAL -> PROMPT users to input their ante, blind, and Trips values
  // 1. cycle through player array vector, and wait for input for all players
  // for (auto player : players)
  // {
  //   std::cout<< player.name << "enter ante amount" >> x""
  //    player.x = x;
  //    player.y = y;
  //
  // }
  // 1. once all players have input their predeal values go to next stage

  // 2. stage DEAL
  // 2. shuffle deck
  // 2. iterate through player array and pop off a card from the deck
  // 2. player->cards.pushback(*card)
  // 2. after all players have cards, prompt each player to enter bet
  // 2. bet in this round (DEAL) can be 4x or 3x or 0 (check)
  // 2. keep track of what the player bet, and which round they bet
  // 2. player.bet = 3x;
  // 2. player.bet_on_round = DEAL;
  // 2. else; player bet 0x
  // 2. player.bet = 0
  // 2. player.bet_on_round == NONE;
  // 2. once all players put in their bet. go to next round

  // 3. stage FLOP
  // 3. pop 1 card off top of deck (burn)
  // deal 3 cards from top off deck. print out to console
  // cycle through each player
  // if player.bet_on_round == NONE,
  // prompt user if they would like to bet 2x
  // 3. player.bet = 2x
  // 3. player.bet_on_round = FLOP;
  // else leave unchanged

  // 4. stage TURN AND RIVER
  // 4. pop 1 card off top of deck (burn)
  // 4. pop 1 card off the top, then display on console along with other 3.
  // std::cout << [As] [Qs] [Kd] [4c] [ ]
  // 4. cycle through each player
  // if player.bet_on_round == NONE,
  // prompt user if they would like to bet 1x
  // if player does not bet this round, they forfit the hand.
  // their blind and ante goes to the dealer, and they immediately lose
  // dealer.money += player.x + player.y
  // else mark down player bet
  // 4 player.bet = 1x
  // 4. player.bet_on_round = FLOP;

  // 5. stage SHOWDOWN
  // no more cards dealt
  // dealer flips over their two cards
  // std::cout << dealer.card[0] << dealer.card[1];
  // --- [2c] [7s]
  // create a 5 card hand using the community cards
  // dealer card + community card
  // dealer_strength = determineHandStrength(cards)
  // iterate through each player
  // check eval hands()
  // depending on does player1_strength > dealer_strenght;
  // PAY
  // COMPUTE TRIPS PAY OUT

  // auto myCard = deck.cards_[0];
  // myCard->displayCard();

  switch (currentState)
  {
  case PREDEAL:
    std::cout << "predeal, prompt players for initial bet" << endl;
    for (auto &playerPtr : players)
    {
      playerPtr.prompt_predeal();
    }
    break;
  case DEAL:
    std::cout << "dealing cards." << endl;
    // give every player 2 cards
    for (int i = 0; i < 2; i++)
    {
      for (auto &playerPtr : players)
      {
        auto card = deck.cards_.back();
        deck.cards_.pop_back();

        std::cout << "dealing ";
        card->displayCard();
        std::cout << " to player " << playerPtr.name_ << endl;

        // # TODO Move card pointer reference to players vector of card pointers
        playerPtr.cards.push_back(std::move(card));
        //  playerPtr.cards.push_back(card);
        // playerPtr.cards.push_back(std::make_shared<Card>("S","T"));
      }
    }

    for (auto &playerPtr : players)
    {
      playerPtr.prompt_preflop();
    }

    // std::shared_ptr<Card> card = deck.cards_.pop_back();

    // auto card = deck->pop_back();
    // player.cards.push_back(std::move(card))

    break;

  case FLOP:
    std::cout << "flop" << endl;

    for (auto &playerPtr : players)
    {
      playerPtr.prompt_flop();
    }

  case TURN_AND_RIVER:
    std::cout << "turn and river" << endl;
    break;
  case SHOWDOWN:
    std::cout << "showdown. show cards" << endl;
    break;
  case PAYOUT:
    std::cout << "pay out players, or collect money" << endl;
    break;
  default:
    std::cout << "nothing to do. bad case" << endl;
  }

  curStateIdx += 1;
  currentState = rounds[curStateIdx];
}

class Game
{
public:
  int numRounds_;
  vector<Round> roundsPlayed_;
  int gameId_;
  int numPlayers_;
  vector<Gambler> players;
  Game(){};

  void start()
  {
    // Setting up players
    int number_of_players = 2;
    for (int i = 0; i < number_of_players; i++)
    {
      Gambler g = Gambler("player" + std::to_string(i), 100);
      cout << "created gambler " << g.name_ << " with balance " << g.wallet << endl;
      players.push_back(g);
    }

    // Start game
    std::cout << std::endl
              << "Game starting..." << std::endl;

    // auto deck = new Deck();
    std::unique_ptr<Deck> deck(new Deck());
    deck->printAll();
    std::cout << "shuffling... \n";

    deck->shuffle();
    deck->printAll();

    // start new round
    auto r = Round();
    while (r.currentState != COMPLETE)
    {
      r.go(*deck, players);
    }
    roundsPlayed_.push_back(r);
  }
};

void testIfRandomNumberGeneratorIsWorking(int min_val, int max_val, int multiples_of, int num_iterations)
{
  int min = max_val + 1000;
  int max = min_val - 1;

  int n = num_iterations;
  int x = 0;
  for (int i = 0; i < n; i++)
  {
    int num = generateRandomInteger(min_val, max_val, multiples_of);
    x += num;
    if (num < min)
    {
      min = num;
    }
    if (num > max)
    {
      max = num;
    }
    cout << num << " ";
  }
  cout << endl
       << "avg" << x * 1.0 / n << " min " << min << " Max " << max << endl;
}

int main()
{
  // Start game
  testIfRandomNumberGeneratorIsWorking(0, 1, 1, 500);
  Game game;
  game.start();

  // Dealer deals cards

  return 0;
}
