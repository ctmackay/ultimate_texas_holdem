"""Compare native Windows CLI and Python hands built with the same compiler."""
import re
import subprocess
import sys

import uth_native


def check(cli, seed, actions, trips):
    hand = uth_native.Hand()
    hand.reset(seed, trips)
    inputs = ["1", "Tester", "100", "10", "10" if trips else "0", *map(str, actions)]
    result = subprocess.run([cli, "--seed", str(seed)], input="\n".join(inputs),
                            capture_output=True, text=True, check=True, timeout=10)
    public = result.stdout.split("showdown, players")[0]
    assert "dealer has" not in public
    prompts = ["Preflop (", "Flop (", "River ("]
    masks = [[True, False, False, True, True], [True, False, True, False, False],
             [True, True, False, False, False]]
    for street, action in enumerate(actions):
        observation = hand.observation()
        assert observation[0] == street + 1 and hand.action_masks() == masks[street]
        visible = [value for value in observation[1:] if value]
        assert len(visible) == [2, 5, 7][street]
        seen = re.findall(r"\[([2-9TJQKA]) ([SHCD])\]", public.split(prompts[street])[0])
        encoded = {1 + 4 * "23456789TJQKA".index(rank) + "SHCD".index(suit) for rank, suit in seen}
        assert set(visible) == encoded
        reward = hand.step(action)
        if not hand.done():
            assert reward == 0
    assert hand.done() and not any(hand.action_masks())
    balance = float(re.search(r"wallet balance: ([\d.]+)", result.stdout)[1])
    assert reward == balance - 100


if __name__ == "__main__":
    for seed in (0, 42, 12345):
        for moves in ([3], [4], [0, 2], [0, 0, 1], [0, 0, 0]):
            for side_bet in (False, True):
                check(sys.argv[1], seed, moves, side_bet)
    print("30 seeded CLI/Python hand traces passed")
