"""Run the matched PPO experiments with independent learners on Windows."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import subprocess
import sys
from time import perf_counter


def experiment_commands(output, source, quick=False):
    shared = ["rl/train.py", "--device", "cpu", "--tables", "8", "--eval-hands",
              "256" if quick else "10000"]
    runs = {}
    steps = 1000 if quick else 400000
    new_checkpoints = ["1000"] if quick else ["10000", "100000", "200000", "400000"]
    for seed in (42, 137):
        for architecture in ("card-id", "rank-suit"):
            runs[f"{architecture}-{seed}"] = (
                shared + ["--architecture", architecture, "--seed", str(seed), "--steps", str(steps),
                          "--checkpoints", *new_checkpoints]
            )
    resume_at = ["801000"] if quick else ["900000", "1000000", "1200000"]
    runs["continue-800k"] = shared + ["--resume", str(source), "--seed", "142", "--steps",
                                      str(steps), "--checkpoints", *resume_at]
    runs["trips-sizing"] = shared + ["--architecture", "rank-suit", "--trips-amounts",
                                     "5", "10", "20", "40", "--seed", "42", "--steps",
                                     str(steps), "--checkpoints", *new_checkpoints]
    return {name: args + ["--checkpoint", str(output / name / "policy"),
                          "--replay", str(output / name / "replay.html")]
            for name, args in runs.items()}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--source", type=Path, default=Path("build/cpu-eight-tables/policy-800000.zip"))
    parser.add_argument("--jobs", type=int, default=4)
    parser.add_argument("--quick", action="store_true")
    args = parser.parse_args()
    if args.jobs < 1 or not args.source.is_file():
        parser.error("Choose a positive worker count and an existing 800k checkpoint")
    args.output.mkdir(parents=True, exist_ok=False)
    commands = experiment_commands(args.output, args.source, args.quick)
    (args.output / "commands.json").write_text(json.dumps(commands, indent=2), encoding="utf-8")

    def run(item):
        name, command = item
        folder = args.output / name
        folder.mkdir()
        started = perf_counter()
        print(f"Started {name}", flush=True)
        with (folder / "training.log").open("w", encoding="utf-8") as log:
            result = subprocess.run([sys.executable, "-X", "utf8", "-u", *command],
                                    stdout=log, stderr=subprocess.STDOUT)
        print(f"{name} exited {result.returncode} after {perf_counter()-started:.1f}s", flush=True)
        return name, result.returncode

    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        statuses = dict(pool.map(run, commands.items()))
    (args.output / "statuses.json").write_text(json.dumps(statuses, indent=2), encoding="utf-8")
    return int(any(statuses.values()))


if __name__ == "__main__":
    raise SystemExit(main())
