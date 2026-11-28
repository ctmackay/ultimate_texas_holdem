"""Paired evaluation for a fixed set of deals separate from training."""
import numpy as np
from environment import PREDEAL, SKIP_TRIPS


class PairedEvaluation:
    def __init__(self, env_factory, count, *, seed_start=2**40):
        self.env_factory = env_factory
        self.seeds = range(seed_start, seed_start + count)
        self._baseline = None

    @property
    def baseline(self):
        if self._baseline is None:
            self._baseline = self.play()
        return self._baseline

    def play(self, model=None, *, force_skip=False, trips_taken=None, action_hook=None):
        returns = np.empty(len(self.seeds))
        envs = [self.env_factory() for _ in range(min(256, len(self.seeds)))]
        for offset in range(0, len(self.seeds), len(envs)):
            seeds = self.seeds[offset:offset + len(envs)]
            active = [(i, env, env.reset(seed=seed)[0])
                      for i, (env, seed) in enumerate(zip(envs, seeds), offset)]
            while active:
                if model is None:
                    actions = [SKIP_TRIPS if obs[0] == PREDEAL else 4 for _, _, obs in active]
                else:
                    obs = np.stack([obs for _, _, obs in active])
                    masks = np.stack([env.action_masks() for _, env, _ in active])
                    actions, _ = model.predict(obs, deterministic=True, action_masks=masks)
                pending = []
                for (i, env, state), action in zip(active, actions):
                    if action_hook is not None:
                        action = action_hook(env, state, int(action))
                    if state[0] == PREDEAL:
                        if force_skip:
                            action = SKIP_TRIPS
                        if trips_taken is not None:
                            trips_taken[i] = 0 if action == SKIP_TRIPS else env.trips_amounts[action-SKIP_TRIPS-1]
                    obs, reward, done, _, _ = env.step(action)
                    if done:
                        returns[i] = reward
                    else:
                        pending.append((i, env, obs))
                active = pending
        return returns

    def score(self, model):
        trips_taken = np.zeros(len(self.seeds), dtype=int)
        profits = self.play(model, trips_taken=trips_taken)
        delta = profits - self.baseline
        result = {
            "hands": len(profits),
            "mean": float(profits.mean()),
            "baseline": float(self.baseline.mean()),
            "delta": float(delta.mean()),
            "ci": float(1.96 * delta.std(ddof=1) / np.sqrt(len(delta))),
        }
        if self.env_factory().trips_amounts:
            result["trips_rate"] = float((trips_taken > 0).mean())
            result["mean_trips_stake"] = float(trips_taken.mean())
            no_trips = self.play(model, force_skip=True) if trips_taken.any() else profits
            result["without_trips"] = float(no_trips.mean())
        return result
