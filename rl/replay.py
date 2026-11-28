"""Record deterministic evaluation hands at successive policy updates."""
import json
from pathlib import Path

import numpy as np
from stable_baselines3.common.callbacks import BaseCallback
import torch


class ReplayRecorder(BaseCallback):
    def __init__(self, env, path, steps):
        super().__init__()
        self.env = env
        self.path = Path(path)
        self.template = Path(__file__).with_name("replay.html").read_text(encoding="utf-8")
        self.interval = max(128, steps // 32)
        self.frames = []

    def _on_step(self):
        return True

    def _on_rollout_start(self):
        if not self.frames or self.num_timesteps - self.frames[-1]["step"] >= self.interval:
            self.record()

    def _on_training_end(self):
        self.record()

    @torch.no_grad()
    def record(self):
        hands = []
        for index in range(8):
            obs, _ = self.env.reset(seed=2**33 + index)
            decisions = []
            done = False
            while not done:
                tensor, _ = self.model.policy.obs_to_tensor(obs)
                dist = self.model.policy.get_distribution(tensor, action_masks=self.env.action_masks())
                probs = dist.distribution.probs[0].cpu().numpy()
                action = int(np.argmax(probs))
                decisions.append(dict(cards=obs.tolist(), action=action, probs=probs.tolist()))
                obs, profit, done, _, _ = self.env.step(action)
            hands.append(dict(decisions=decisions, board=self.env.hand.final_board(), profit=profit))
        self.frames.append(dict(step=self.num_timesteps, hands=hands))
        self.path.parent.mkdir(parents=True, exist_ok=True)
        tmp = self.path.with_suffix(".tmp.html")
        tmp.write_text(self.template.replace("/* RECORDING */[]", json.dumps(self.frames)), encoding="utf-8")
        tmp.replace(self.path)
