"""Compare cash-out rules on matched sessions using the same saved Play policy."""
import argparse
import csv
from pathlib import Path

import numpy as np
from sb3_contrib import MaskablePPO
import torch

from environment import HoldemEnv
from evaluation import PairedEvaluation


def session_results(returns, bankroll, max_hands, *, target=np.inf, floor=-np.inf):
    balance = np.full(len(returns), bankroll, dtype=float)
    played = np.zeros(len(returns), dtype=int)
    active = balance >= 60  # Reserve $10 Ante, $10 Blind, and up to $40 Play.
    for hand in returns[:, :max_hands].T:
        balance[active] += hand[active]
        played[active] += 1
        active &= (balance >= 60) & (balance < target) & (balance > floor)
    return balance, played


def summarize(name, balance, played, bankroll):
    net = balance - bankroll
    tail_size = (len(net) + 19) // 20
    return {
        "policy": name,
        "mean_net": float(net.mean()),
        "mean_net_95_half_width": float(1.96 * net.std(ddof=1) / np.sqrt(len(net))),
        "ahead_pct": float(100 * (net > 0).mean()),
        "worst_5pct_mean_net": float(np.sort(net)[:tail_size].mean()),
        "under_60_pct": float(100 * (balance < 60).mean()),
        "mean_hands": float(played.mean()),
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("model", type=Path)
    parser.add_argument("--sessions", type=int, default=5000)
    parser.add_argument("--bankroll", type=int, default=1000)
    parser.add_argument("--seed-start", type=int, default=2**42)
    parser.add_argument("--output", type=Path, default=Path("build/session-comparison.csv"))
    args = parser.parse_args()
    if args.sessions < 2 or args.bankroll < 60 or args.seed_start < 0:
        parser.error("Use at least two sessions, $60 starting bankroll, and a nonnegative seed")

    torch.set_num_threads(1)
    model = MaskablePPO.load(args.model, device="cpu")
    max_hands = 100
    print(f"Dealing {args.sessions:,} matched sessions of up to {max_hands} hands.", flush=True)
    evaluation = PairedEvaluation(HoldemEnv, args.sessions * max_hands, seed_start=args.seed_start)
    returns = evaluation.play(model).reshape(args.sessions, max_hands)
    bankroll = args.bankroll
    scenarios = [
        ("Walk away immediately", 0, {}),
        ("One hand then leave", 1, {}),
        ("Play up to 25 hands", 25, {}),
        ("Play up to 100 hands", 100, {}),
        ("Leave at +$100", 100, {"target": bankroll + 100}),
        ("Leave at +$100 or -$200", 100, {"target": bankroll + 100, "floor": bankroll - 200}),
        ("Leave at +$200 or -$200", 100, {"target": bankroll + 200, "floor": bankroll - 200}),
    ]
    results = []
    for name, cap, limits in scenarios:
        ending, played = session_results(returns, bankroll, cap, **limits)
        results.append(summarize(name, ending, played, bankroll))

    args.output.parent.mkdir(parents=True, exist_ok=True)
    with args.output.open("w", newline="", encoding="utf-8") as output:
        writer = csv.DictWriter(output, fieldnames=list(results[0]))
        writer.writeheader()
        writer.writerows(results)
    for result in results:
        print(f"{result['policy']:25}  net ${result['mean_net']:+7.2f}  "
              f"ahead {result['ahead_pct']:5.1f}%  worst 5% ${result['worst_5pct_mean_net']:+7.2f}  "
              f"hands {result['mean_hands']:5.1f}")


if __name__ == "__main__":
    main()
