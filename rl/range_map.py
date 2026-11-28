"""Generate an interactive UTH starting-hand chart for simulated EV and PPO."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from itertools import permutations
import json
from pathlib import Path

import numpy as np
from sb3_contrib import MaskablePPO
import torch
import uth_native


RANKS = "AKQJT98765432"
PREFLOP = (0, 3, 4)
FLOP = (0, 2)


def hand_combinations(row, column):
    high, low = (12 - min(row, column)) * 4, (12 - max(row, column)) * 4
    suits = [(suit, suit) for suit in range(4)] if row < column else list(permutations(range(4), 2))
    combinations = [(high + first, low + second) for first, second in suits]
    if row != column:
        combinations.extend([(second, first) for first, second in combinations])
    return combinations


def policy_probabilities(model, combinations):
    observations = np.array([[1, first + 1, second + 1, 0, 0, 0, 0, 0]
                             for first, second in combinations])
    masks = np.tile([True, False, False, True, True], (len(combinations), 1))
    tensor, _ = model.policy.obs_to_tensor(observations)
    distribution = model.policy.get_distribution(tensor, action_masks=masks)
    return distribution.distribution.probs[:, PREFLOP].mean(dim=0).cpu().tolist()


def summarize(values, actions, comparisons):
    order = sorted(range(len(actions)), key=lambda i: values[i][0], reverse=True)
    a, b = sorted(order[:2])
    gap, ci = comparisons[a, b]
    return dict(actions=actions, values=values, best=actions[order[0]], gap=abs(gap), ci=ci)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--model", type=Path, default=Path("build/overnight/rank-suit-137/policy.zip"))
    parser.add_argument("--samples", type=int, default=32768, help="Boards sampled per starting-hand class")
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--workers", type=int, default=8)
    parser.add_argument("--output", type=Path, default=Path("build/strategy-map.html"))
    args = parser.parse_args()
    if args.samples < 2 or args.workers < 1 or not 0 <= args.seed <= 2**32 - 169:
        parser.error("Use at least two boards, one worker, and a valid 32-bit seed range")

    torch.set_num_threads(1)
    model = MaskablePPO.load(args.model, device="cpu")
    hands = [(r, c) for r in range(13) for c in range(13)]

    def estimate(position):
        row, column = position
        combinations = hand_combinations(row, column)
        first, second = combinations[0]
        values, continuation = uth_native.starting_hand_values(
            first, second, args.samples, args.seed + row * 13 + column
        )
        label = RANKS[min(row, column)] + RANKS[max(row, column)]
        if row != column:
            label += "s" if row < column else "o"
        return dict(hand=label, continuation=continuation,
                    preflop=summarize(values[:3], PREFLOP, {(0, 1): values[5], (0, 2): values[6], (1, 2): values[7]}),
                    flop=summarize(values[3:5], FLOP, {(0, 1): values[8]}))

    print(f"Evaluating {len(hands)} hand classes with {args.samples:,} boards per class.", flush=True)
    with ThreadPoolExecutor(max_workers=args.workers) as pool:
        cells = list(pool.map(estimate, hands))
    with torch.no_grad():
        for cell, position in zip(cells, hands):
            probabilities = policy_probabilities(model, hand_combinations(*position))
            cell["policy"] = dict(actions=PREFLOP, probabilities=probabilities,
                                  best=PREFLOP[int(np.argmax(probabilities))])

    data = dict(samples=args.samples, calibration=min(8192, args.samples),
                seed=args.seed, model=args.model.as_posix(), cells=cells)
    template = Path(__file__).with_name("range_map.html").read_text(encoding="utf-8")
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(template.replace("/* RANGE DATA */{}", json.dumps(data).replace("<", "\\u003c")),
                           encoding="utf-8")
    print(f"Wrote {args.output}", flush=True)


if __name__ == "__main__":
    main()
