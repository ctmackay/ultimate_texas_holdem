# Ultimate Texas Hold'em

A C++17 console game and simulator with an optional native Windows reinforcement learning environment.

## Build and run on Windows

With MinGW-w64 on PATH, run these commands from the repository root.

```powershell
mingw32-make -j4
mingw32-make test
.\sim.exe --seed 42
.\sim.exe --non-interactive 100 --seed 42
```

The interactive game accepts whole-dollar wagers and reserves enough bankroll for a 4x Play bet. At the prompt between hands, enter 0 to cash out. The simulation plays the three existing strategies together. The seed reproduces the shuffle and strategy draws on the same build. Both modes use UTH-02 with full coverage and zero fees.

## First RL run on Windows

Use PowerShell with Visual Studio 2022 C++ Build Tools, CMake on PATH, and x64 CPython 3.11. From the repository root:

```powershell
py -3.11 -m venv build/rl-env
$rlPython = "$PWD/build/rl-env/Scripts/python.exe"
& $rlPython -m pip install pybind11 gymnasium sb3-contrib
$pybindDir = & $rlPython -m pybind11 --cmakedir
cmake -S . -B build/native -G "Visual Studio 17 2022" -A x64 -DUTH_BUILD_PYTHON=ON -DPYBIND11_FINDPYTHON=ON "-DPython_EXECUTABLE=$rlPython" "-Dpybind11_DIR=$pybindDir"
cmake --build build/native --config Release --parallel 4
ctest --test-dir build/native -C Release --output-on-failure
$env:PYTHONPATH = "$PWD/build/native/Release"
& $rlPython tests/rl_parity.py build/native/Release/main.exe
& $rlPython rl/train.py --steps 512 --seed 42
```

A training episode is one required hand with $10 Ante, $10 Blind, and Trips off. The observation contains the betting street, the player's two cards, and up to five revealed board cards. Actions are the legal Play multipliers, including zero for check or fold. Intermediate rewards are zero. The terminal reward is the wallet change in dollars. The training script saves a checkpoint under `build/`, reloads it, and reports mean profit on 100 evaluation hands. The small default budget exercises the training pipeline.
## Watch the agent learn

After the Windows RL setup, record a run in the same PowerShell session:

```powershell
& $rlPython rl/train.py --steps 4096 --seed 42 --checkpoint build/replay-policy --replay build/training-replay.html
Start-Process build/training-replay.html
```

Select a hand and press **Play training** to follow its decisions across checkpoints, starting before the first policy update. Use **Next street** to reveal the board after a check or a committed bet. The percentage for each legal action is how often the policy would choose it during training. The replay follows the highest-probability action and shows the final net dollars at the end of the hand. Each checkpoint uses the same eight deals so changes in decisions are visible. For a longer run, open the file during training and refresh it to load newly recorded checkpoints.
