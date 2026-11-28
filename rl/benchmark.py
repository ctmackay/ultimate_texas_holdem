"""Compare saved policies and exact river decisions on fresh matched deals."""
import argparse
from functools import partial
import json
from pathlib import Path

import numpy as np
from sb3_contrib import MaskablePPO
import torch

from environment import HoldemEnv
from evaluation import PairedEvaluation


def compare(samples, reference):
    delta = samples - reference
    return dict(mean=float(delta.mean()), ci=float(1.96 * delta.std(ddof=1) / np.sqrt(len(delta))))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--suite", type=Path, default=Path("build/overnight"))
    parser.add_argument("--source", type=Path, default=Path("build/cpu-eight-tables/policy-800000.zip"))
    parser.add_argument("--hands", type=int, default=60000)
    args = parser.parse_args()
    if args.hands < 2:
        parser.error("Use at least two hands")
    torch.set_num_threads(1)
    seed_start = 2**43
    eval_set = PairedEvaluation(HoldemEnv, args.hands, seed_start=seed_start)
    source = MaskablePPO.load(args.source, device="cpu")
    incumbent = eval_set.play(source)
    # Reference always uses the saved 800k checkpoint on the same deals.
    rows = []
    results = {}

    def add(name, samples, regret=None, trips=None):
        results[name] = samples
        net = compare(samples, np.zeros_like(samples))
        row = dict(name=name, mean=net["mean"], mean_ci=net["ci"],
                   versus_incumbent=compare(samples, incumbent))
        if regret is not None:
            row["river_reached"] = len(regret)
            row["river_regret"] = float(np.mean(regret)) if regret else None
        if trips is not None:
            row["trips"] = trips
        rows.append(row)
        print(f"{name}: {row['mean']:+.3f} dollars/hand", flush=True)

    def river_hook(*, baseline=False, override=False, regrets=None):
        def choose(env, obs, action):
            if baseline:
                action = env.hand.standard_action()
            if obs[0] == 3:
                values = env.hand.river_action_values()
                best = int(values[1] >= values[0])
                if regrets is not None:
                    regrets.append(values[best] - values[action])
                if override:
                    return best
            return action
        return choose

    add("Always 4×", eval_set.baseline)
    for label, model in (("Existing 800k PPO", source), ("Rule-based strategy", None)):
        regrets = []
        add(label, eval_set.play(model, action_hook=river_hook(baseline=model is None, regrets=regrets)),
            regrets)
        add(f"{label} + exact river", eval_set.play(
            model, action_hook=river_hook(baseline=model is None, override=True)))

    for name in ("card-id-42", "rank-suit-42", "card-id-137", "rank-suit-137", "continue-800k"):
        model = MaskablePPO.load(args.suite / name / "policy.zip", device="cpu")
        regret = []
        add(name, eval_set.play(model, action_hook=river_hook(regrets=regret)), regret)
    for name in ("rank-suit-42", "rank-suit-137", "continue-800k"):
        model = MaskablePPO.load(args.suite / name / "policy.zip", device="cpu")
        add(f"{name} + exact river", eval_set.play(model, action_hook=river_hook(override=True)))

    trips_eval = PairedEvaluation(partial(HoldemEnv, trips_amounts=(5, 10, 20, 40)),
                                 args.hands, seed_start=seed_start)
    trips_model = MaskablePPO.load(args.suite / "trips-sizing" / "policy.zip", device="cpu")
    stakes = np.zeros(args.hands, dtype=int)
    realized = trips_eval.play(trips_model, trips_taken=stakes)
    skip = trips_eval.play(trips_model, force_skip=True) if stakes.any() else realized
    add("trips-sizing", realized, trips=dict(mean_stake=float(stakes.mean()),
        frequency=float((stakes > 0).mean()), effect=compare(realized, skip)))
    architecture = {str(seed): compare(results[f"rank-suit-{seed}"], results[f"card-id-{seed}"])
                    for seed in (42, 137)}
    for row in rows:
        if row["name"].endswith(" + exact river"):
            base = row["name"].removesuffix(" + exact river")
            row["river_upgrade"] = compare(results[row["name"]], results[base])
    (args.suite / "benchmark.json").write_text(
        json.dumps(dict(hands=args.hands, seed_start=seed_start, rows=rows,
                        architecture=architecture), indent=2), encoding="utf-8")


if __name__ == "__main__":
    main()
