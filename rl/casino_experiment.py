"""Test $1,000 trip policies and a finite-horizon cash-out policy."""
import argparse
import json
from pathlib import Path

import numpy as np
from sb3_contrib import MaskablePPO
import torch

from environment import HoldemEnv
from evaluation import PairedEvaluation
from sessions import summarize

START, FLOOR, TARGET = 1000, 800, 1100
WAGERS = ((10, 0), (10, 1), (10, 2), (25, 0), (25, 1), (25, 2))


class TripsEveryHand(HoldemEnv):
    def reset(self, *, seed=None, options=None):
        super().reset(seed=seed, options=options)
        self.hand.reset(self.deal_seed, True)
        return np.asarray(self.hand.observation()), {}


def sample_returns(model, count, seed):
    play = PairedEvaluation(HoldemEnv, count, seed_start=seed).play(model)
    with_trips = PairedEvaluation(TripsEveryHand, count, seed_start=seed).play(model)
    return play, with_trips - play


def joint_returns(play, trips, fee):
    # Exact half-dollar increments for the $10 and $25 menu.
    return np.stack([np.rint(2 * ((play + multiple * trips) * ante / 10 - fee)).astype(int)
                     for ante, multiple in WAGERS])


def fit_stopping_policy(returns, horizon):
    """Solve the finite-horizon target/stop-loss objective on empirical returns."""
    lower, upper = 2 * FLOOR, 2 * TARGET
    states = np.arange(lower, upper + 1)
    transitions = []
    for samples in returns:
        net, counts = np.unique(samples, return_counts=True)
        dest = np.clip(states[:, None] + net, lower, upper) - lower
        transitions.append((dest, counts / counts.sum()))
    values = np.zeros(len(states))
    values[0], values[-1] = -1, 1
    policies = np.full((horizon + 1, len(states)), -1, dtype=int)
    for left in range(1, horizon + 1):
        plays = np.stack([np.sum(values[dest] * weights, axis=1) for dest, weights in transitions])
        choices = plays.argmax(axis=0)
        continuation = plays[choices, np.arange(len(states))]
        policies[left, 1:-1] = np.where(continuation[1:-1] > 0, choices[1:-1], -1)
        values[1:-1] = np.maximum(0, continuation[1:-1])
    return policies


def simulate(returns, fee, *, fixed_action=None, lower=None, upper=None, policy=None):
    sessions, horizon = returns.shape[1:]
    balance = np.full(sessions, 2 * START, dtype=int)
    played = np.zeros(sessions, dtype=int)
    active = np.ones(sessions, dtype=bool)
    actually_played = np.zeros(len(WAGERS), dtype=int)
    for index in range(horizon):
        if lower is not None:
            active &= balance > 2 * lower
        if upper is not None:
            active &= balance < 2 * upper
        people = np.flatnonzero(active)
        if not people.size:
            break
        if policy is None:
            actions = np.full(len(people), fixed_action)
        else:
            actions = policy[horizon - index, balance[people] - 2 * FLOOR]
        affordable = np.array([2 * (ante * (6 + multiple) + fee) for ante, multiple in WAGERS])
        can_play = (actions >= 0) & (balance[people] >= affordable[actions])
        active[people[~can_play]] = False
        people, actions = people[can_play], actions[can_play]
        balance[people] += returns[actions, people, index]
        played[people] += 1
        actually_played += np.bincount(actions, minlength=len(WAGERS))
    return balance / 2, played, actually_played


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("model", type=Path)
    parser.add_argument("--sessions", type=int, default=3000)
    parser.add_argument("--fit-hands", type=int, default=60000)
    parser.add_argument("--horizon", type=int, default=100)
    parser.add_argument("--output", type=Path, default=Path("build/overnight/casino.json"))
    args = parser.parse_args()
    if min(args.sessions, args.fit_hands) < 2 or args.horizon < 1:
        parser.error("Use at least two sessions and fit hands, and a positive horizon")
    torch.set_num_threads(1)
    model = MaskablePPO.load(args.model, device="cpu")
    print("Sampling fit and test deals with Trips off and on.", flush=True)
    fit = sample_returns(model, args.fit_hands, 2**44)
    test = sample_returns(model, args.sessions * args.horizon, 2**45)
    rows = []
    for fee in (0, 1):
        test_returns = joint_returns(*test, fee).reshape(len(WAGERS), args.sessions, args.horizon)
        fitted = fit_stopping_policy(joint_returns(*fit, fee), args.horizon)
        scenarios = [("$10 flat, 100-hand cap", None, None, None, 0)]
        for action, (ante, multiple) in enumerate(WAGERS):
            label = f"${ante} Ante, {multiple}× Trips"
            scenarios.append((label, FLOOR, TARGET, None, action))
        scenarios.append(("Dynamic policy", FLOOR, TARGET, fitted, None))
        for name, lower, upper, policy, action in scenarios:
            balance, played, frequencies = simulate(test_returns, fee, fixed_action=action,
                                                    lower=lower, upper=upper, policy=policy)
            row = summarize(name, balance, played, START)
            row.update(fee=fee, target_pct=float(100 * (balance >= TARGET).mean()),
                       floor_pct=float(100 * (balance <= FLOOR).mean()),
                       wager_counts=frequencies.tolist(),
                       objective=float((balance >= TARGET).mean() - (balance <= FLOOR).mean()))
            rows.append(row)
            print(f"Fee ${fee} | {name:24} | net ${row['mean_net']:+.2f} | "
                  f"target {row['target_pct']:.1f}% | floor {row['floor_pct']:.1f}%", flush=True)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(dict(sessions=args.sessions, fit_hands=args.fit_hands,
        horizon=args.horizon, bankroll=START, target=TARGET, floor=FLOOR, wagers=WAGERS,
        rows=rows), indent=2), encoding="utf-8")


if __name__ == "__main__":
    main()
