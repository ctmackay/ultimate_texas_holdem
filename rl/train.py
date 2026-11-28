"""Train and evaluate a masked policy on fully covered, fixed-stake UTH-02 hands."""
import argparse
from pathlib import Path

import gymnasium as gym
import numpy as np
from sb3_contrib import MaskablePPO
import torch
import uth_native


class HoldemEnv(gym.Env):
    def __init__(self):
        self.hand = uth_native.Hand()
        self.action_space = gym.spaces.Discrete(5)
        self.observation_space = gym.spaces.MultiDiscrete([4] + [53] * 7)

    def reset(self, *, seed=None, options=None):
        super().reset(seed=seed)
        self.hand.reset(int(self.np_random.integers(2**32)), False)
        return np.asarray(self.hand.observation()), {}

    def action_masks(self):
        return np.asarray(self.hand.action_masks(), dtype=bool)

    def step(self, action):
        dollars = self.hand.step(int(action))
        return np.asarray(self.hand.observation()), dollars, self.hand.done(), False, {}


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--steps", type=int, default=512)
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--replay", type=Path, help="Write an interactive HTML training replay")
    parser.add_argument("--device", choices=["cpu", "cuda"], default="cpu")
    parser.add_argument("--checkpoint", type=Path, default=Path("build/uth_policy"))
    args = parser.parse_args()
    if args.steps < 1:
        parser.error("--steps must be positive")
    torch.set_num_threads(1)
    if args.device == "cuda" and not torch.cuda.is_available():
        parser.error("This PyTorch environment has no CUDA device")
    env = HoldemEnv()
    model = MaskablePPO("MlpPolicy", env, gamma=1.0, n_steps=128, batch_size=64,
                        device=args.device, seed=args.seed)
    callback = None
    if args.replay:
        from replay import ReplayRecorder
        callback = ReplayRecorder(HoldemEnv(), args.replay, args.steps)
    model.learn(args.steps, callback=callback)
    args.checkpoint.parent.mkdir(parents=True, exist_ok=True)
    model.save(args.checkpoint)
    model = MaskablePPO.load(args.checkpoint, device=args.device)
    profits = []
    for seed in range(100):
        obs, _ = env.reset(seed=2**32 + seed)
        done = False
        while not done:
            action, _ = model.predict(obs, deterministic=True, action_masks=env.action_masks())
            obs, dollars, done, _, _ = env.step(action)
        profits.append(dollars)
    print(f"Training steps {model.num_timesteps}, 100 evaluation hands, mean net dollars {np.mean(profits):.2f}")


if __name__ == "__main__":
    main()
