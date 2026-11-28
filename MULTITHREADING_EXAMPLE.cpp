// Example implementation of multi-threaded simulation
// This demonstrates how to parallelize round execution

#include <future>
#include <vector>
#include <atomic>
#include <thread>
#include <mutex>
#include "game.h"
#include "round.h"

// Thread-safe statistics aggregator
class ThreadSafeStats {
private:
    std::mutex stats_mutex_;
    
public:
    struct PlayerStats {
        std::atomic<int> number_wins{0};
        std::atomic<int> number_losses{0};
        std::atomic<int> num_ties{0};
        std::atomic<int> num_trips_hit{0};
        std::atomic<int> num_trips_paid{0};
        std::atomic<long long> trips_revenue{0};
        std::atomic<long long> total_spent_on_trips{0};
        std::atomic<long long> wallet_change{0};
    };
    
    std::vector<PlayerStats> player_stats_;
    
    ThreadSafeStats(size_t num_players) : player_stats_(num_players) {}
    
    void aggregate(const std::vector<std::shared_ptr<Gambler>>& players) {
        std::lock_guard<std::mutex> lock(stats_mutex_);
        for (size_t i = 0; i < players.size() && i < player_stats_.size(); ++i) {
            auto& stats = player_stats_[i];
            auto& player = players[i];
            
            stats.number_wins += player->number_wins;
            stats.number_losses += player->number_losses;
            stats.num_ties += player->num_ties;
            stats.num_trips_hit += player->num_trips_hit;
            stats.num_trips_paid += player->num_trips_paid;
            stats.trips_revenue += player->trips_revenue;
            stats.total_spent_on_trips += player->total_spent_on_trips;
            
            int profit = player->wallet_ - player->initial_investment;
            stats.wallet_change += profit;
        }
    }
};

// Thread-local random engine
thread_local std::mt19937 local_rng(std::random_device{}());

// Result from a single round
struct RoundResult {
    std::vector<std::shared_ptr<Gambler>> players;
    bool success;
};

// Execute a single round in parallel-safe manner
RoundResult executeRound(
    const std::vector<std::shared_ptr<Gambler>>& original_players,
    std::shared_ptr<Dealer> dealer,
    int round_num,
    bool verbose = false
) {
    // Create independent copies of players for this round
    std::vector<std::shared_ptr<Gambler>> round_players;
    for (const auto& orig_player : original_players) {
        // Create a copy with same strategy but independent state
        auto copy = std::make_shared<Gambler>(
            orig_player->name_,
            orig_player->wallet_,  // Current wallet state
            orig_player->betting_strategy_
        );
        copy->predeal_strategy_ = orig_player->predeal_strategy_;
        copy->trips_strategy_ = orig_player->trips_strategy_;
        copy->simulation_mode_ = orig_player->simulation_mode_;
        copy->ante_and_blind_fixed_ = orig_player->ante_and_blind_fixed_;
        copy->trips_fixed_amount_ = orig_player->trips_fixed_amount_;
        round_players.push_back(copy);
    }
    
    // Create independent deck
    auto deck = std::make_shared<Deck>();
    deck->shuffle();
    
    if (verbose) {
        std::cout << "Round " << round_num << " starting on thread " 
                  << std::this_thread::get_id() << std::endl;
    }
    
    // Execute round
    auto r = std::make_shared<Round>(deck, round_players, dealer);
    
    while (r->currentState != RoundState::COMPLETE) {
        r->go();
    }
    
    return RoundResult{round_players, true};
}

// Multi-threaded game execution
class ParallelGame {
private:
    int numRounds_;
    std::vector<std::shared_ptr<Gambler>> players_;
    int numThreads_;
    bool verbose_;
    
public:
    ParallelGame(int numRounds, 
                  std::vector<std::shared_ptr<Gambler>> players,
                  int numThreads = std::thread::hardware_concurrency(),
                  bool verbose = false)
        : numRounds_(numRounds), players_(players), 
          numThreads_(numThreads), verbose_(verbose) {}
    
    void start() {
        std::cout << "Starting parallel simulation with " << numThreads_ 
                  << " threads for " << numRounds_ << " rounds" << std::endl;
        
        ThreadSafeStats stats(players_.size());
        std::atomic<int> rounds_completed{0};
        
        // Use a thread pool approach with limited concurrency
        std::vector<std::future<RoundResult>> futures;
        std::mutex futures_mutex;
        
        // Launch rounds in batches to control memory usage
        const int batch_size = numThreads_ * 2;
        
        for (int batch_start = 0; batch_start < numRounds_; batch_start += batch_size) {
            int batch_end = std::min(batch_start + batch_size, numRounds_);
            
            // Launch batch of rounds
            for (int i = batch_start; i < batch_end; ++i) {
                futures.push_back(std::async(std::launch::async, [=, &stats, &rounds_completed]() {
                    auto dealer = std::make_shared<Dealer>();
                    auto result = executeRound(players_, dealer, i + 1, verbose_);
                    
                    // Aggregate statistics
                    stats.aggregate(result.players);
                    
                    int completed = ++rounds_completed;
                    if (verbose_ && completed % 100 == 0) {
                        std::cout << "Completed " << completed << " / " 
                                  << numRounds_ << " rounds" << std::endl;
                    }
                    
                    return result;
                }));
            }
            
            // Wait for batch to complete
            for (auto& future : futures) {
                future.wait();
            }
            futures.clear();
        }
        
        // Print final statistics
        printStatistics(stats);
    }
    
private:
    void printStatistics(const ThreadSafeStats& stats) {
        std::cout << "\n=== Final Statistics ===" << std::endl;
        
        for (size_t i = 0; i < players_.size() && i < stats.player_stats_.size(); ++i) {
            const auto& stat = stats.player_stats_[i];
            const auto& player = players_[i];
            
            std::cout << "\nPlayer: " << player->name_ << std::endl;
            std::cout << "  Wins: " << stat.number_wins.load() << std::endl;
            std::cout << "  Losses: " << stat.number_losses.load() << std::endl;
            std::cout << "  Ties: " << stat.num_ties.load() << std::endl;
            std::cout << "  Trips Hit: " << stat.num_trips_hit.load() << std::endl;
            std::cout << "  Trips Paid: " << stat.num_trips_paid.load() << std::endl;
            std::cout << "  Trips Revenue: " << stat.trips_revenue.load() << std::endl;
            std::cout << "  Total Spent on Trips: " << stat.total_spent_on_trips.load() << std::endl;
            std::cout << "  Net Profit: " << stat.wallet_change.load() << std::endl;
            
            int total_hands = stat.number_wins.load() + stat.number_losses.load() + stat.num_ties.load();
            if (total_hands > 0) {
                double win_rate = 100.0 * stat.number_wins.load() / total_hands;
                std::cout << "  Win Rate: " << win_rate << "%" << std::endl;
            }
        }
    }
};

// Usage example (to integrate into main.cpp):
/*
int main(int argc, char *argv[]) {
    // ... setup players ...
    
    int num_threads = std::thread::hardware_concurrency();
    if (argc > 3) {
        num_threads = std::stoi(argv[3]);
    }
    
    ParallelGame game(number_of_rounds, gamblers, num_threads, false);
    game.start();
    
    return 0;
}
*/
