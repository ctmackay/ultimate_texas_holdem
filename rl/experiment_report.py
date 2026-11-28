"""Build a standalone HTML report from the saved experiment results and replays."""
import argparse
import csv
import json
import os
from pathlib import Path
import re


RUN_NAMES = {
    "card-id-42": "Card ID · seed 42",
    "card-id-137": "Card ID · seed 137",
    "rank-suit-42": "Ranks + suits · seed 42",
    "rank-suit-137": "Ranks + suits · seed 137",
    "continue-800k": "Continue 800k → 1.2M",
    "trips-sizing": "Ranks + suits · optional Trips sizes",
}
HISTORY = (
    ("training-replay.html", "Initial 4,096-step play replay"),
    ("cpu-eight-tables/replay.html", "Original 1M · Trips off"),
    ("cpu-optional-trips/replay.html", "Original 1M · skip or $10 Trips"),
    ("trips-sizing-smoke/replay.html", "Variable Trips · 1,000-step test"),
)


def replay(path, name, parent):
    original = path.read_text(encoding="utf-8")
    frames = json.loads(re.search(r"const frames = (.*);", original).group(1))
    return dict(name=name, frames=frames, link=Path(os.path.relpath(path, parent)).as_posix())


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--suite", type=Path, default=Path("build/overnight"))
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    output = args.output or args.suite / "report.html"
    runs = [replay(args.suite / key / "replay.html", name, output.parent)
            for key, name in RUN_NAMES.items()]
    history = [replay(Path("build") / filename, name, output.parent)
               for filename, name in HISTORY if (Path("build") / filename).is_file()]
    paths = {key: args.suite / f"{key}.json" for key in ("benchmark", "casino", "statuses", "commands")}
    data = {key: json.loads(path.read_text(encoding="utf-8")) for key, path in paths.items()}
    if any(data["statuses"].values()):
        raise RuntimeError("One or more training runs failed")
    historical_sessions = Path("build/session-1000-comparison.csv")
    with historical_sessions.open(encoding="utf-8", newline="") as file:
        data["historical_sessions"] = list(csv.DictReader(file))
    structured_sessions = args.suite / "structured-session-1000.csv"
    if structured_sessions.is_file():
        with structured_sessions.open(encoding="utf-8", newline="") as file:
            data["structured_sessions"] = list(csv.DictReader(file))
    data.update(runs=runs, history=history, names=RUN_NAMES)
    template = Path(__file__).with_name("experiment_report.html").read_text(encoding="utf-8")
    payload = json.dumps(data, separators=(",", ":"), ensure_ascii=True).replace("<", "\\u003c")
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(template.replace("/* EXPERIMENT DATA */{}", payload), encoding="utf-8")
    print(f"Wrote {output}")


if __name__ == "__main__":
    main()
