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

### Score a longer CPU run

For one learner on one table, run the following from the project root after the Windows build. Open **What the agent sees** in the replay to inspect the raw observation and legal actions. The checkpoint counter shows completed training hands. The playable examples use eight fixed evaluation deals.

```powershell
& $rlPython -u rl/train.py --device cpu --tables 1 --architecture rank-suit --seed 42 --steps 100000 --checkpoints 1000 10000 25000 50000 100000 --eval-hands 5000 --checkpoint build/single-table/policy --replay build/single-table/replay.html
Start-Process build/single-table/replay.html
```

### Watch actual training hands

Run the trainer with `--live-replay` after setting `PYTHONPATH` to the native Release directory.

```powershell
& $rlPython -u rl/train.py --device cpu --tables 1 --architecture rank-suit --steps 100000 --live-replay build/live-table --checkpoint build/live-table-policy
```

In a second project PowerShell, once the trainer creates the directory, serve the local viewer.

```powershell
.\build\rl-env\Scripts\python.exe -m http.server 8765 --bind 127.0.0.1 --directory build/live-table
```

Open <http://127.0.0.1:8765/> and choose a playback speed or use **Next step**. The viewer shows sampled actions from the first table and reveals the community cards street by street, even after the agent commits a Play bet. The trainer keeps running while you pause or slow the viewer. It keeps the latest 96 completed hands. A finished run also writes `build/live-table/snapshot.html` for offline playback.

### Compare eight CPU tables

```powershell
& $rlPython -u rl/train.py --device cpu --tables 8 --steps 1000000 --seed 42 --checkpoints 10000 25000 50000 100000 200000 400000 600000 800000 1000000 --eval-hands 10000 --checkpoint build/cpu-run/policy --replay build/cpu-run/replay.html
```

Eight tables collect experience for one model. Python advances the environments in-process and the policy predicts actions in batches. At each checkpoint the chart reports the deterministic policy's mean net dollars per hand on the same held-out deals. It also shows an always-4× baseline and an approximate paired 95% confidence interval for the difference. A higher score means less average loss or more average profit. Refresh the replay to see the latest checkpoint.

Add `--choose-trips` to let the agent choose between skipping Trips and wagering $10 before seeing any cards. This adds one training decision per hand. Use a distinct checkpoint and replay path for this setup. The replay shows the policy's Trips probability, how often its highest-probability action chooses Trips, and what the same Play policy earns when Trips is forced off.

Use `--trips-amounts 5 10 25 50` to train on a custom menu of whole-dollar Trips wagers plus the option to skip. These are example amounts. Configure the menu for the posted limits and chip denominations at the table you want to model. Each training hand starts with a fresh reference bankroll of $10,000 and reserves $60 for the main wagers. [California standard game rules, pp. 6–7](https://oag.ca.gov/sites/all/files/agweb/pdfs/gambling/BGC_ult_texas.pdf)

### Compare cash-out rules

```powershell
& $rlPython -u rl/sessions.py build/cpu-eight-tables/policy-800000.zip --bankroll 1000 --sessions 5000 --output build/session-1000-comparison.csv
```

The session carries the bankroll forward hand by hand and stops at the chosen cash-out threshold, the hand cap, or a balance below $60. The comparison uses a Trips-off model at $10 Ante and $10 Blind with full coverage and zero fees. Each rule sees the same deal sequence until it exits.

### Reproduce the model comparison

Rebuild the native extension after pulling changes so it includes the exact river evaluator. Use the Windows setup above and the original 800k checkpoint.

```powershell
& $rlPython -u rl/experiment_suite.py --jobs 6 --output build/overnight-repeat
& $rlPython -u rl/benchmark.py --suite build/overnight-repeat --hands 60000
& $rlPython -u rl/casino_experiment.py build/cpu-eight-tables/policy-800000.zip --output build/overnight-repeat/casino.json
& $rlPython rl/experiment_report.py --suite build/overnight-repeat
Start-Process build/overnight-repeat/report.html
```

The HTML report contains the learning curves, a checkpoint-by-checkpoint hand replay, paired benchmark scores, session comparisons, and the commands used to reproduce them. Run the cash-out comparison above to regenerate the earlier session table if needed.

### Generate the starting-hand strategy map

Rebuild the Python extension with the starting-hand evaluator and set `PYTHONPATH` to its Release directory.

```powershell
& $rlPython -u rl/range_map.py --model build/overnight/rank-suit-137/policy.zip --samples 32768 --workers 8
Start-Process build/strategy-map.html
```

The map separates preflop EV, the trained policy's preflop preferences, and flop EV averaged over possible boards. Select a hand to see the legal moves and how close the estimates are.
