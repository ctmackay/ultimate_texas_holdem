#include "game.h"
#include "console_input.h"
#include <iostream>
#include <memory>

#ifdef __unix__
#define OS_Windows 0

// Code for Unix-like operating systems
#elif defined(_WIN32) || defined(WIN32)
#define OS_Windows 1

// Code for Windows
#elif defined(__APPLE__)
// Code for macOS
#define OS_Windows 0

#ifdef __arm64__
// Code for ARM64 architecture (Apple Silicon)
#define OS_Windows 0

#endif
#endif

// # TODO move this to right place. too lazy
std::string getTripsStrategyStr(TripsStrategy strategy)
{
    std::string TripsStrategyStr[] = {
        "RANDOM",
        "FIXED",
        "NEVER",
        "OCCASSIONALLY_RANDOM",
        "OCCASSIONALLY_FIXED"};
    int val = static_cast<int>(strategy);
    return TripsStrategyStr[val];
}

std::string getAnteStrategy(BlindAnteStrategy strategy)
{
    std::string StrategyStr[] = {
        "RANDOM",
        "FIXED"};
    int val = static_cast<int>(strategy);
    return StrategyStr[val];
}

constexpr bool wait_for_user_for_next_round = false;
Game::Game(int numRounds, std::vector<std::shared_ptr<Gambler>> &gamblers)
{
    numRounds_ = numRounds;
    players_ = gamblers;
}
void Game::start()
{

    // Start game
    std::cout << std::endl
              << "Game starting..." << std::endl;

    auto dealer = std::make_shared<Dealer>();
    // start new round
    for (int i = 0; i < numRounds_; i++)
    {
        if (players_.size() == 1 && !players_.front()->simulation_mode_)
        {
            if (players_.front()->wallet_ < 30)
            {
                std::cout << "Insufficient balance to fund a new hand.\n";
                break;
            }
            if (i > 0 && readAmount("Next hand (1) or cash out (0)? ",
                                    [](int n) { return n == 0 || n == 1; }) == 0)
                break;
        }
        if (!players_.empty() && !players_.front()->simulation_mode_) std::cout << "\nRound: " << i + 1 << std::endl;

        auto deck = std::make_shared<Deck>();

        deck->shuffle();



        auto r = std::make_shared<Round>(deck, players_, dealer);

        while (r->currentState != RoundState::COMPLETE)
        {
            r->go();
        }

        if (wait_for_user_for_next_round)
        {
            if (OS_Windows)
            {
                system("pause");
            }
            else
            {
                system("read");
            }
        }
    }

    std::cout << "game finished. overall statistics: \n";
    double casino_profit = 0;
    for (auto &playerPtr : players_)
    {
        double player_profit = playerPtr->wallet_ - playerPtr->initial_investment;
        casino_profit -= player_profit;

        std::cout << "======================" << playerPtr->name_ << "======================" << std::endl;
        std::cout << "player strategies" << std::endl;
        std::cout << "ante strategy: " << getAnteStrategy(playerPtr->predeal_strategy_) << std::endl;
        auto strat_name = (playerPtr->betting_strategy_ == nullptr) ? "human" : playerPtr->betting_strategy_->getStrategyName();
        std::cout << "betting strategy " << strat_name << std::endl;
        std::cout << "trips strategy " << getTripsStrategyStr(playerPtr->trips_strategy_) << std::endl;

        std::cout << "player betting patterns" << std::endl;
        std::cout << "bet_on_preflop_ " << playerPtr->bet_on_preflop_ << std::endl;
        std::cout << "bet_on_flop_ " << playerPtr->bet_on_flop_ << std::endl;
        std::cout << "bet_on_river_ " << playerPtr->bet_on_river_ << std::endl;
        std::cout << "num_times_folded_ " << playerPtr->num_times_folded_ << std::endl;

        // std::cout << "ante_and_blind_fixed_ " << playerPtr->ante_and_blind_fixed_ << std::endl;
        // std::cout << "ante_and_blind_min_ " << playerPtr->ante_and_blind_min_ << std::endl;
        // std::cout << "ante_and_bind_max_ " << playerPtr->ante_and_bind_max_ << std::endl;
        // std::cout << "trips_fixed_amount_ " << playerPtr->trips_fixed_amount_ << std::endl;
        // std::cout << "probability_player_will_bet_trips_ " << playerPtr->probability_player_will_bet_trips_ << std::endl;

        std::cout << "win rate:" << std::endl;
        std::cout << "num wins: " << playerPtr->number_wins << std::endl;
        std::cout << "num ties: " << playerPtr->num_ties << std::endl;
        std::cout << "num losses: " << playerPtr->number_losses << std::endl;
        std::cout << "num trips hit: " << playerPtr->num_trips_hit << std::endl;
        std::cout << "num trips paid: " << playerPtr->num_trips_paid << std::endl;
        std::cout << "trips revenue: " << playerPtr->trips_revenue << std::endl;
        std::cout << "trips expenses: " << playerPtr->total_spent_on_trips << std::endl;
        // std::cout << "amount made from normal winning" << player_profit - playerPtr->trips_revenue << std::endl;
        std::cout << "total profit: " << player_profit << std::endl;
        std::cout << "======================end=======================" << std::endl;
    }
    std::cout << "casino made $" << casino_profit;
}