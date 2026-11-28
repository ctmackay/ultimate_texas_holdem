// Example implementation of enhanced simulation features
// This demonstrates progress tracking, statistics, and batch mode

#include <chrono>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <cmath>
#include <algorithm>

// Progress tracker with statistics
class SimulationProgressTracker {
private:
    std::chrono::steady_clock::time_point start_time_;
    std::atomic<int> rounds_completed_{0};
    int total_rounds_;
    int update_interval_;
    
    struct Snapshot {
        int rounds;
        double elapsed_seconds;
        std::vector<double> win_rates;
        std::vector<long long> profits;
    };
    
    std::vector<Snapshot> snapshots_;
    std::mutex snapshot_mutex_;
    
public:
    SimulationProgressTracker(int total_rounds, int update_interval = 100)
        : total_rounds_(total_rounds), update_interval_(update_interval) {
        start_time_ = std::chrono::steady_clock::now();
    }
    
    void update(int completed, const std::vector<std::shared_ptr<Gambler>>& players) {
        rounds_completed_ = completed;
        
        if (completed % update_interval_ == 0 || completed == total_rounds_) {
            auto now = std::chrono::steady_clock::now();
            auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
                now - start_time_).count();
            
            Snapshot snapshot;
            snapshot.rounds = completed;
            snapshot.elapsed_seconds = elapsed;
            
            for (const auto& player : players) {
                int total_hands = player->number_wins + player->number_losses + player->num_ties;
                double win_rate = total_hands > 0 
                    ? 100.0 * player->number_wins / total_hands 
                    : 0.0;
                snapshot.win_rates.push_back(win_rate);
                
                long long profit = player->wallet_ - player->initial_investment;
                snapshot.profits.push_back(profit);
            }
            
            {
                std::lock_guard<std::mutex> lock(snapshot_mutex_);
                snapshots_.push_back(snapshot);
            }
            
            printProgress(completed, elapsed, players);
        }
    }
    
private:
    void printProgress(int completed, long elapsed_seconds, 
                      const std::vector<std::shared_ptr<Gambler>>& players) {
        double percent = 100.0 * completed / total_rounds_;
        double rounds_per_second = completed > 0 ? completed / (elapsed_seconds + 1.0) : 0;
        int remaining = total_rounds_ - completed;
        int eta_seconds = rounds_per_second > 0 ? remaining / rounds_per_second : 0;
        
        std::cout << "\r[" << std::fixed << std::setprecision(1) << percent << "%] "
                  << completed << "/" << total_rounds_ 
                  << " rounds | " << std::setprecision(0) << rounds_per_second 
                  << " rounds/sec | ETA: " << eta_seconds << "s";
        
        if (completed == total_rounds_) {
            std::cout << std::endl;
        }
        std::cout.flush();
    }
    
public:
    void printFinalReport(const std::vector<std::shared_ptr<Gambler>>& players) {
        auto end_time = std::chrono::steady_clock::now();
        auto total_elapsed = std::chrono::duration_cast<std::chrono::seconds>(
            end_time - start_time_).count();
        
        std::cout << "\n=== Simulation Complete ===" << std::endl;
        std::cout << "Total time: " << total_elapsed << " seconds" << std::endl;
        std::cout << "Average: " << std::fixed << std::setprecision(2)
                  << total_rounds_ / (total_elapsed + 1.0) << " rounds/second" << std::endl;
        
        for (size_t i = 0; i < players.size(); ++i) {
            const auto& player = players[i];
            int total_hands = player->number_wins + player->number_losses + player->num_ties;
            
            std::cout << "\n" << player->name_ << ":" << std::endl;
            std::cout << "  Win Rate: " << std::fixed << std::setprecision(2)
                      << (total_hands > 0 ? 100.0 * player->number_wins / total_hands : 0)
                      << "% (" << player->number_wins << "/" << total_hands << ")" << std::endl;
            std::cout << "  Net Profit: $" << (player->wallet_ - player->initial_investment) 
                      << std::endl;
        }
    }
    
    std::vector<Snapshot> getSnapshots() const {
        std::lock_guard<std::mutex> lock(snapshot_mutex_);
        return snapshots_;
    }
};

// Statistical analysis with confidence intervals
class StatisticalAnalyzer {
public:
    struct ConfidenceInterval {
        double mean;
        double lower_bound;
        double upper_bound;
        double confidence_level; // e.g., 0.95 for 95%
    };
    
    // Calculate 95% confidence interval for win rate
    static ConfidenceInterval calculateWinRateCI(int wins, int total_hands) {
        if (total_hands == 0) {
            return {0.0, 0.0, 0.0, 0.95};
        }
        
        double p = static_cast<double>(wins) / total_hands;
        double z = 1.96; // 95% confidence
        double n = total_hands;
        
        double margin = z * std::sqrt(p * (1 - p) / n);
        
        ConfidenceInterval ci;
        ci.mean = p * 100.0;
        ci.lower_bound = std::max(0.0, (p - margin) * 100.0);
        ci.upper_bound = std::min(100.0, (p + margin) * 100.0);
        ci.confidence_level = 0.95;
        
        return ci;
    }
    
    // Check if results have converged (variance below threshold)
    static bool hasConverged(const std::vector<double>& recent_win_rates, 
                            double threshold = 0.01) {
        if (recent_win_rates.size() < 10) return false;
        
        // Calculate variance of last N samples
        double mean = 0.0;
        for (double rate : recent_win_rates) {
            mean += rate;
        }
        mean /= recent_win_rates.size();
        
        double variance = 0.0;
        for (double rate : recent_win_rates) {
            variance += (rate - mean) * (rate - mean);
        }
        variance /= recent_win_rates.size();
        
        return variance < threshold;
    }
};

// Result exporter for data analysis
class ResultExporter {
public:
    enum class Format { CSV, JSON };
    
    static void exportToCSV(const std::string& filename,
                           const std::vector<std::shared_ptr<Gambler>>& players,
                           int total_rounds) {
        std::ofstream file(filename);
        
        // Header
        file << "Player,Initial_Investment,Final_Wallet,Net_Profit,"
             << "Wins,Losses,Ties,Win_Rate,Trips_Hit,Trips_Paid,"
             << "Trips_Revenue,Trips_Expenses\n";
        
        // Data rows
        for (const auto& player : players) {
            int total_hands = player->number_wins + player->number_losses + player->num_ties;
            double win_rate = total_hands > 0 
                ? 100.0 * player->number_wins / total_hands 
                : 0.0;
            int net_profit = player->wallet_ - player->initial_investment;
            
            file << player->name_ << ","
                 << player->initial_investment << ","
                 << player->wallet_ << ","
                 << net_profit << ","
                 << player->number_wins << ","
                 << player->number_losses << ","
                 << player->num_ties << ","
                 << std::fixed << std::setprecision(2) << win_rate << ","
                 << player->num_trips_hit << ","
                 << player->num_trips_paid << ","
                 << player->trips_revenue << ","
                 << player->total_spent_on_trips << "\n";
        }
        
        file.close();
        std::cout << "Results exported to " << filename << std::endl;
    }
    
    static void exportToJSON(const std::string& filename,
                             const std::vector<std::shared_ptr<Gambler>>& players,
                             int total_rounds) {
        std::ofstream file(filename);
        
        file << "{\n";
        file << "  \"total_rounds\": " << total_rounds << ",\n";
        file << "  \"players\": [\n";
        
        for (size_t i = 0; i < players.size(); ++i) {
            const auto& player = players[i];
            int total_hands = player->number_wins + player->number_losses + player->num_ties;
            double win_rate = total_hands > 0 
                ? 100.0 * player->number_wins / total_hands 
                : 0.0;
            
            file << "    {\n";
            file << "      \"name\": \"" << player->name_ << "\",\n";
            file << "      \"initial_investment\": " << player->initial_investment << ",\n";
            file << "      \"final_wallet\": " << player->wallet_ << ",\n";
            file << "      \"net_profit\": " << (player->wallet_ - player->initial_investment) << ",\n";
            file << "      \"wins\": " << player->number_wins << ",\n";
            file << "      \"losses\": " << player->number_losses << ",\n";
            file << "      \"ties\": " << player->num_ties << ",\n";
            file << "      \"win_rate\": " << std::fixed << std::setprecision(2) << win_rate << ",\n";
            file << "      \"trips_hit\": " << player->num_trips_hit << ",\n";
            file << "      \"trips_paid\": " << player->num_trips_paid << ",\n";
            file << "      \"trips_revenue\": " << player->trips_revenue << ",\n";
            file << "      \"trips_expenses\": " << player->total_spent_on_trips << "\n";
            file << "    }";
            
            if (i < players.size() - 1) {
                file << ",";
            }
            file << "\n";
        }
        
        file << "  ]\n";
        file << "}\n";
        
        file.close();
        std::cout << "Results exported to " << filename << std::endl;
    }
};

// Batch simulator for running multiple independent simulations
class BatchSimulator {
private:
    struct SimulationConfig {
        int rounds_per_simulation;
        std::vector<std::shared_ptr<Gambler>> players;
        std::string output_prefix;
    };
    
public:
    struct BatchResult {
        std::vector<std::vector<std::shared_ptr<Gambler>>> simulation_results;
        std::vector<double> execution_times;
    };
    
    static BatchResult runBatch(int num_simulations, 
                                const SimulationConfig& config) {
        BatchResult batch_result;
        
        std::cout << "Running batch of " << num_simulations 
                  << " simulations (" << config.rounds_per_simulation 
                  << " rounds each)" << std::endl;
        
        for (int sim = 0; sim < num_simulations; ++sim) {
            auto start = std::chrono::steady_clock::now();
            
            // Create fresh players for this simulation
            std::vector<std::shared_ptr<Gambler>> sim_players;
            for (const auto& orig : config.players) {
                auto copy = std::make_shared<Gambler>(
                    orig->name_,
                    orig->initial_investment,
                    orig->betting_strategy_
                );
                copy->simulation_mode_ = true;
                copy->predeal_strategy_ = orig->predeal_strategy_;
                copy->trips_strategy_ = orig->trips_strategy_;
                sim_players.push_back(copy);
            }
            
            // Run simulation
            Game game(config.rounds_per_simulation, sim_players);
            game.start();
            
            auto end = std::chrono::steady_clock::now();
            auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
                end - start).count() / 1000.0;
            
            batch_result.simulation_results.push_back(sim_players);
            batch_result.execution_times.push_back(elapsed);
            
            std::cout << "Simulation " << (sim + 1) << "/" << num_simulations 
                      << " completed in " << std::fixed << std::setprecision(2) 
                      << elapsed << "s" << std::endl;
        }
        
        return batch_result;
    }
    
    static void compareStrategies(const BatchResult& batch_result) {
        std::cout << "\n=== Strategy Comparison ===" << std::endl;
        
        // Aggregate results across all simulations
        // ... implementation for comparing different strategies ...
    }
};

// Usage example:
/*
int main(int argc, char *argv[]) {
    // Setup players...
    
    // Enhanced simulation with progress tracking
    SimulationProgressTracker tracker(number_of_rounds, 100);
    
    Game game(number_of_rounds, gamblers);
    // Modify Game::start() to call tracker.update() periodically
    
    tracker.printFinalReport(gamblers);
    
    // Export results
    ResultExporter::exportToCSV("results.csv", gamblers, number_of_rounds);
    ResultExporter::exportToJSON("results.json", gamblers, number_of_rounds);
    
    // Calculate confidence intervals
    for (const auto& player : gamblers) {
        int total = player->number_wins + player->number_losses + player->num_ties;
        auto ci = StatisticalAnalyzer::calculateWinRateCI(
            player->number_wins, total);
        std::cout << player->name_ << " win rate: " << ci.mean << "% "
                  << "[" << ci.lower_bound << "%, " << ci.upper_bound << "%] "
                  << "(95% CI)" << std::endl;
    }
    
    return 0;
}
*/
