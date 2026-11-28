"""Gymnasium interface for the native poker hand."""
import gymnasium as gym
import numpy as np
import uth_native


PREDEAL, SKIP_TRIPS = 4, 5


class HoldemEnv(gym.Env):
    def __init__(self, trips_amounts=(), capture_board=False):
        self.hand = uth_native.Hand()
        self.trips_amounts = tuple(trips_amounts)
        self.deal_pending = False
        self.capture_board = capture_board
        self.trips_actions = 1 + len(self.trips_amounts) if self.trips_amounts else 0
        self.action_space = gym.spaces.Discrete(5 + self.trips_actions)
        self.observation_space = gym.spaces.MultiDiscrete([5 if self.trips_amounts else 4] + [53] * 7)

    def reset(self, *, seed=None, options=None):
        super().reset(seed=seed)
        self.deal_seed = int(self.np_random.integers(2**32))
        self.deal_pending = bool(self.trips_amounts)
        if self.deal_pending:
            return np.array([PREDEAL] + [0] * 7), {}
        self.hand.reset(self.deal_seed, False)
        return np.asarray(self.hand.observation()), {}

    def action_masks(self):
        if self.deal_pending:
            return np.array([False] * 5 + [True] * self.trips_actions)
        return np.asarray(self.hand.action_masks() + [False] * self.trips_actions, dtype=bool)

    def step(self, action):
        if self.deal_pending:
            if not SKIP_TRIPS <= action < self.action_space.n:
                raise ValueError("Choose a listed Trips amount or skip Trips before the deal")
            amount = 0 if action == SKIP_TRIPS else self.trips_amounts[action - SKIP_TRIPS - 1]
            self.hand.reset_with_trips(self.deal_seed, amount)
            self.deal_pending = False
            return np.asarray(self.hand.observation()), 0.0, False, False, {}
        dollars = self.hand.step(int(action))
        done = self.hand.done()
        info = {"final_board": self.hand.final_board()} if done and self.capture_board else {}
        return np.asarray(self.hand.observation()), dollars, done, False, info
