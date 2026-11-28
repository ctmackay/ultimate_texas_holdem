"""Public-card features for the rank/suit PPO experiment."""
import torch
from stable_baselines3.common.torch_layers import BaseFeaturesExtractor


class RankSuitFeatures(BaseFeaturesExtractor):
    """Treat suit names as interchangeable and expose rank counts directly."""

    def __init__(self, observation_space):
        self.street_count = int(observation_space.nvec[0])
        super().__init__(observation_space, features_dim=self.street_count + 26 + 8 + 8)

    def forward(self, obs):
        street = obs[:, :self.street_count]
        cards = obs[:, self.street_count:].reshape(-1, 7, 53)[:, :, 1:]
        cards = cards.reshape(-1, 7, 13, 4)
        hole, board = cards[:, :2], cards[:, 2:]
        hole_ranks = hole.sum(dim=(1, 3))
        board_ranks = board.sum(dim=(1, 3))
        hole_suits = hole.sum(dim=(1, 2))
        board_suits = board.sum(dim=(1, 2))
        # The suit with the most board cards comes first. Break ties by hole count.
        suit_order = (3 * board_suits + hole_suits).argsort(dim=1, descending=True)
        suits = torch.cat((board_suits.gather(1, suit_order), hole_suits.gather(1, suit_order)), dim=1)
        combined_ranks = hole_ranks + board_ranks
        rank_index = torch.arange(13, device=obs.device)
        present = hole_ranks > 0
        low = torch.where(present, rank_index, 13).amin(dim=1)
        high = torch.where(present, rank_index, 0).amax(dim=1)
        rank_matches = (hole_ranks * board_ranks).sum(dim=1)
        extras = torch.stack((
            torch.where(low < 13, low / 12, 0), high / 12,
            (high - low).clamp(min=0) / 12,
            (hole_ranks.amax(dim=1) == 2).float(), (hole_suits.amax(dim=1) == 2).float(),
            rank_matches / 6, combined_ranks.amax(dim=1) / 4,
            (hole_suits + board_suits).amax(dim=1) / 7,
        ), dim=1)
        return torch.cat((street, hole_ranks / 2, board_ranks / 4, suits / 5, extras), dim=1)
