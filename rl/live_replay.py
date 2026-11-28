"""Record the actual sampled actions and cards at the first training table."""
from collections import deque
import json
from pathlib import Path
from time import monotonic, sleep

from stable_baselines3.common.callbacks import BaseCallback


class LiveReplay(BaseCallback):
    def __init__(self, directory, trips_amounts):
        super().__init__()
        self.directory = Path(directory)
        self.trips_amounts = trips_amounts
        self.template = Path(__file__).with_name("live_replay.html").read_text(encoding="utf-8")
        self.hands = deque(maxlen=96)
        self.actions = []
        self.hand_number = 0
        self.last_write = 0.0

    def _on_training_start(self):
        self.directory.mkdir(parents=True, exist_ok=True)
        (self.directory / "index.html").write_text(self.template, encoding="utf-8")
        self.publish()

    def _on_step(self):
        local = self.locals
        self.actions.append({
            "observation": self.model._last_obs[0].tolist(),
            "action": int(local["actions"][0]),
            "legal": local["action_masks"][0].tolist(),
        })
        if local["dones"][0]:
            self.hand_number += 1
            self.hands.append({
                "number": self.hand_number,
                "end_step": self.num_timesteps,
                "actions": self.actions,
                "board": local["infos"][0]["final_board"],
                "net": float(local["rewards"][0]),
            })
            self.actions = []
            if monotonic() - self.last_write >= 0.75:
                self.publish()
        return True

    def _on_training_end(self):
        self.publish(finished=True)

    def publish(self, finished=False):
        payload = json.dumps(dict(step=self.num_timesteps, finished=finished,
                                  trips_amounts=self.trips_amounts, hands=list(self.hands)))
        target = self.directory / "hands.json"
        temporary = target.with_suffix(".tmp")
        temporary.write_text(payload, encoding="utf-8")
        for attempt in range(5 if finished else 1):
            try:
                temporary.replace(target)
                break
            except PermissionError:
                # The HTTP server may momentarily have the previous file open on Windows.
                if not finished:
                    return
                if attempt == 4:
                    raise
                sleep(0.025)
        self.last_write = monotonic()
        if finished:
            snapshot = self.template.replace("/* SNAPSHOT */null", payload)
            (self.directory / "snapshot.html").write_text(snapshot, encoding="utf-8")
