#include "round.h"
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <array>

namespace py = pybind11;

// A single required hand. Action numbers are the legal Play multipliers.
class TrainingHand
{
public:
    void reset(unsigned seed, bool trips)
    {
        auto deck = std::make_shared<Deck>();
        std::mt19937 rng(seed);
        std::shuffle(deck->cards_.begin(), deck->cards_.end(), rng);
        player_ = std::make_shared<Gambler>("agent", buyin, nullptr);
        player_->trips_strategy_ = trips ? TripsStrategy::FIXED : TripsStrategy::NEVER;
        std::vector<std::shared_ptr<Gambler>> players{player_};
        auto dealer = std::make_shared<Dealer>();
        round_ = std::make_unique<Round>(deck, players, dealer, true);
        round_->go(); // Post wagers.
        round_->go(); // Deal the private cards.
        street_ = RoundState::PREFLOP;
    }

    bool done() const { return street_ == RoundState::COMPLETE; }

    std::array<int, 5> finalBoard() const
    {
        if (!round_ || !done()) throw std::logic_error("Finish the hand before requesting the final board");
        std::array<int, 5> board{};
        for (size_t i = 0; i < board.size(); ++i)
        {
            const auto& card = round_->community_cards_[i];
            board[i] = 1 + char_to_hand_idx(card->pip_, card->suit_);
        }
        return board;
    }

    std::array<bool, 5> mask() const
    {
        return {!done(), street_ == RoundState::TURN_AND_RIVER, street_ == RoundState::FLOP,
                street_ == RoundState::PREFLOP, street_ == RoundState::PREFLOP};
    }

    std::array<int, 8> observation() const
    {
        std::array<int, 8> result{};
        if (done()) return result;
        result[0] = static_cast<int>(street_) - static_cast<int>(RoundState::PREFLOP) + 1;
        size_t i = 1;
        for (const auto* group : {&player_->cards, &round_->community_cards_})
            for (const auto& card : *group)
                result[i++] = 1 + char_to_hand_idx(card->pip_, card->suit_);
        return result;
    }

    double step(int action)
    {
        if (done()) throw std::logic_error("Reset before stepping a completed hand");
        player_->commitPlay(street_, action);
        if (action == 0 && street_ != RoundState::TURN_AND_RIVER)
        {
            street_ = round_->currentState;
            round_->go();
            return 0;
        }
        while (round_->currentState != RoundState::COMPLETE) round_->go();
        street_ = RoundState::COMPLETE;
        return player_->wallet_ - buyin;
    }

private:
    static constexpr int buyin = 100;
    std::shared_ptr<Gambler> player_;
    std::unique_ptr<Round> round_;
    RoundState street_ = RoundState::COMPLETE;
};

PYBIND11_MODULE(uth_native, module)
{
    py::class_<TrainingHand>(module, "Hand")
        .def(py::init<>())
        .def("reset", &TrainingHand::reset)
        .def("done", &TrainingHand::done)
        .def("observation", &TrainingHand::observation)
        .def("final_board", &TrainingHand::finalBoard)
        .def("action_masks", &TrainingHand::mask)
        .def("step", &TrainingHand::step);
}
