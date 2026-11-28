"""Train and evaluate a masked policy on fully covered, fixed-stake UTH-02 hands."""
import argparse
from pathlib import Path

from functools import partial

import numpy as np
from sb3_contrib import MaskablePPO
from stable_baselines3.common.callbacks import CallbackList
from stable_baselines3.common.vec_env import DummyVecEnv
import torch

from environment import HoldemEnv

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--steps", type=int, default=512)
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--tables", type=int, default=1)
    parser.add_argument("--architecture", choices=["card-id", "rank-suit"], default="card-id")
    parser.add_argument("--resume", type=Path, help="Continue a checkpoint for --steps more decisions")
    parser.add_argument("--choose-trips", action="store_true", help="Let the agent choose a $10 Trips wager before each deal")
    parser.add_argument("--trips-amounts", type=int, nargs="+",
                        help="Enable Trips and list the allowed positive whole-dollar amounts")
    parser.add_argument("--checkpoints", type=int, nargs="+", default=[])
    parser.add_argument("--eval-hands", type=int, default=10000)
    parser.add_argument("--replay", type=Path, help="Write an interactive HTML training replay")
    parser.add_argument("--live-replay", type=Path, help="Record actual training hands for live playback")
    parser.add_argument("--device", choices=["cpu", "cuda"], default="cpu")
    parser.add_argument("--checkpoint", type=Path, default=Path("build/uth_policy"))
    args = parser.parse_args()
    if args.steps < 1 or args.tables < 1 or args.eval_hands < 2:
        parser.error("Use positive steps and tables, and at least two evaluation hands")
    trips_amounts = tuple(sorted(set(args.trips_amounts or ([10] if args.choose_trips else []))))
    if any(not 1 <= amount <= 9940 for amount in trips_amounts):
        parser.error("Trips amounts must be $1–$9,940 to reserve $60 from the reference bankroll")
    rollout = 1000 if args.checkpoints else 128 * args.tables
    if args.checkpoints and (rollout % args.tables or args.steps % rollout or any(
        step <= 0 or step % rollout for step in args.checkpoints
    )):
        parser.error("With checkpoints, use a table count dividing 1000 and steps/checkpoints in multiples of 1000")
    torch.set_num_threads(1)
    if args.device == "cuda" and not torch.cuda.is_available():
        parser.error("This PyTorch environment has no CUDA device")
    env_factory = partial(HoldemEnv, trips_amounts=trips_amounts)
    training_envs = [partial(env_factory, capture_board=True) if args.live_replay else env_factory]
    training_envs.extend([env_factory] * (args.tables - 1))
    env = DummyVecEnv(training_envs)
    settings = dict(n_steps=rollout // args.tables, batch_size=250 if args.checkpoints else 64,
                    device=args.device, seed=args.seed)
    if args.resume:
        if args.architecture != "card-id":
            parser.error("A resumed model uses the architecture stored in its checkpoint")
        model = MaskablePPO.load(args.resume, env=env, **settings)
    else:
        policy_kwargs = {}
        if args.architecture == "rank-suit":
            from features import RankSuitFeatures
            policy_kwargs["features_extractor_class"] = RankSuitFeatures
        model = MaskablePPO("MlpPolicy", env, gamma=1.0, policy_kwargs=policy_kwargs, **settings)
    if any(not model.num_timesteps < step <= model.num_timesteps + args.steps
           for step in args.checkpoints):
        parser.error("Checkpoints must fall within this training run")
    callbacks = []
    if args.live_replay:
        from live_replay import LiveReplay
        callbacks.append(LiveReplay(args.live_replay, trips_amounts))
    if args.replay or args.checkpoints:
        from replay import ReplayRecorder
        evaluation = None
        if args.checkpoints:
            from evaluation import PairedEvaluation
            evaluation = PairedEvaluation(env_factory, args.eval_hands)
        callbacks.append(ReplayRecorder(env_factory(), args.replay, args.steps,
                                        evaluation, set(args.checkpoints), args.checkpoint))
    print(f"Training on {args.device} with {args.tables} tables from step {model.num_timesteps:,}",
          flush=True)
    model.learn(args.steps, callback=CallbackList(callbacks) if callbacks else None,
                reset_num_timesteps=not args.resume)
    args.checkpoint.parent.mkdir(parents=True, exist_ok=True)
    model.save(args.checkpoint)
    model = MaskablePPO.load(args.checkpoint, device=args.device)
    env.close()
    if args.checkpoints:
        return
    env = env_factory()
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
