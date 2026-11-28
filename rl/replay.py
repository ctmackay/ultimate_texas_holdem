"""Record deterministic evaluation hands at successive policy updates."""
import json
from pathlib import Path

import numpy as np
from stable_baselines3.common.callbacks import BaseCallback
import torch


class ReplayRecorder(BaseCallback):
    def __init__(self, env, path, steps, evaluation=None, checkpoints=(), checkpoint_path=None):
        super().__init__()
        self.env = env
        self.path = Path(path) if path else None
        if self.path:
            self.template = Path(__file__).with_name("replay.html").read_text(encoding="utf-8")
        self.interval = max(128, steps // 32)
        self.frames = []
        self.last_recorded = None
        self.completed_hands = 0
        self.evaluation = evaluation
        self.checkpoints = checkpoints
        self.checkpoint_path = checkpoint_path

    def _on_step(self):
        self.completed_hands += int(np.count_nonzero(self.locals["dones"]))
        return True

    def _on_rollout_start(self):
        due = self.last_recorded is None or (
            self.num_timesteps in self.checkpoints if self.checkpoints
            else self.num_timesteps - self.last_recorded >= self.interval
        )
        if due:
            self.record()

    def _on_training_end(self):
        self.record()

    @torch.no_grad()
    def record(self):
        step = self.num_timesteps
        self.last_recorded = step
        if step in self.checkpoints:
            path = self.checkpoint_path
            path.parent.mkdir(parents=True, exist_ok=True)
            self.model.save(path.with_name(f"{path.stem}-{step}.zip"))
        score = self.evaluation.score(self.model) if self.evaluation else None
        print(f"{step:,} total decisions | {self.completed_hands:,} completed hands in this run", flush=True)
        if score:
            print(f"{step:,} decisions | {score['hands']:,} held-out hands | "
                  f"mean ${score['mean']:+.3f}/hand | always-4x ${score['baseline']:+.3f}/hand | "
                  f"paired difference ${score['delta']:+.3f} ± ${score['ci']:.3f}", flush=True)
            if "trips_rate" in score:
                print(f"  Trips chosen on {score['trips_rate']:.0%} of deals | "
                      f"mean Trips stake ${score['mean_trips_stake']:.2f}/hand | "
                      f"same policy with Trips off ${score['without_trips']:+.3f}/hand", flush=True)
        if not self.path:
            return
        hands = []
        for index in range(8):
            obs, _ = self.env.reset(seed=2**33 + index)
            decisions = []
            done = False
            while not done:
                tensor, _ = self.model.policy.obs_to_tensor(obs)
                legal = self.env.action_masks()
                dist = self.model.policy.get_distribution(tensor, action_masks=legal)
                probs = dist.distribution.probs[0].cpu().numpy()
                action = int(np.argmax(probs))
                decisions.append(dict(cards=obs.tolist(), legal=legal.tolist(), action=action,
                                      probs=probs.tolist()))
                obs, profit, done, _, _ = self.env.step(action)
            hands.append(dict(decisions=decisions, board=self.env.hand.final_board(), profit=profit))
        self.frames.append(dict(step=step, hands=hands, score=score, trips_amounts=self.env.trips_amounts,
                                completed_hands=self.completed_hands))
        self.path.parent.mkdir(parents=True, exist_ok=True)
        tmp = self.path.with_suffix(".tmp.html")
        tmp.write_text(self.template.replace("/* RECORDING */[]", json.dumps(self.frames)), encoding="utf-8")
        tmp.replace(self.path)
