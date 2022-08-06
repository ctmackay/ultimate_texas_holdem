# ultimate_texas_holdem
poker simulator


### Round Class:
    goal is to keep track of rounds current state
    depending on curr    // // auto deck = new Deck();
    // std::unique_ptr<Deck> deRoundck(new Deck());ent state, we perform an action
    1. state PREDEAL -> no cards are dealt yet
    1. PREDEAL -> PROMPT users to input their ante, blind, and Trips values
    1. cycle through player array std::vector, and wait for input for all players
    for (auto player : players)
    {
      std::cout<< player.name << "enter ante amount" >> x""
       player.x = x;
       player.y = y;
    
    }
    1. once all players have input their predeal values go to next stage

    2. stage DEAL
    2. shuffle deck
    2. iterate through player array and pop off a card from the deck
    2. player->cards.pushback(*card)
    2. after all players have cards, prompt each player to enter bet
    2. bet in this round (DEAL) can be 4x or 3x or 0 (check)
    2. keep track of what the player bet, and which round they bet
    2. player.bet = 3x;
    2. player.bet_on_round = DEAL;
    2. else; player bet 0x
    2. player.bet = 0
    2. player.bet_on_round == NONE;
    2. once all players put in their bet. go to next round

    3. stage FLOP
    3. pop 1 card off top of deck (burn)
    deal 3 cards from top off deck. print out to console
    cycle through each player
    if player.bet_on_round == NONE,
    prompt user if they would like to bet 2x
    3. player.bet = 2x
    3. player.bet_on_round = FLOP;
    else leave unchanged

    4. stage TURN AND RIVER
    4. pop 1 card off top of deck (burn)
    4. pop 1 card off the top, then display on console along with other 3.
    std::cout << [As] [Qs] [Kd] [4c] [ ]
    4. cycle through each player
    if player.bet_on_round == NONE,
    prompt user if they would like to bet 1x
    if player does not bet this round, they forfit the hand.
    their blind and ante goes to the dealer, and they immediately lose
    dealer.money += player.x + player.y
    else mark down player bet
    4 player.bet = 1x
    4. player.bet_on_round = FLOP;

    5. stage SHOWDOWN
    no more cards dealt
    dealer flips over their two cards
    std::cout << dealer.card[0] << dealer.card[1];
    --- [2c] [7s]
    create a 5 card hand using the community cards
    dealer card + community card
    dealer_strength = determineHandStrength(cards)
    iterate through each player
    check eval hands()
    depending on does player1_strength > dealer_strenght;
    PAY
    COMPUTE TRIPS PAY OUT

    auto myCard = deck.cards_[0];
    myCard->displayCard();

## building

### evalulator
g++ .\card.cpp .\random_util.cpp .\eval.cpp  .\OMPEval\omp\HandEvaluator.cpp --std=c++17

### main simulation
g++ .\game.cpp .\players.cpp .\card.cpp .\round.cpp .\random_util.cpp .\round_state.cpp .\eval.cpp .\OMPEval\omp\HandEvaluator.cpp  main.cpp -o sim.exe --std=c++17; .\sim.exe