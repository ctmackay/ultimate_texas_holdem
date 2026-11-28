# Ultimate Texas Hold’em checklist and scratchpad

The roadmap and acceptance criteria are in [Development plan](DEVELOPMENT_PLAN.md). Check off an item when its result can be reproduced. Record commands, seeds, and unresolved behavior under Notes.

## Rules and playable game

- [x] Build the pre-change executable and smoke-test one scripted interactive hand and 100 automated rounds.
- [x] Review the March 2015 California standard game PDF and map the existing payout multipliers to UTH-02.
- [x] Add fixed-deal tests for preflop, flop, and river action menus, one Play bet per hand, and hidden-card visibility.
- [ ] Test best five using zero, one, and two hole cards, a board-only tie, the wheel, kickers, and royal versus other straight flushes.
- [x] Fix the Ante refund when an active player loses to a nonqualifying player-dealer.
- [x] Fix the winning Trips stake return. Test wins, losses, ties, and folds with Trips.
- [x] Test Blind pushes and all paid categories, including an exact 3:2 payout on an odd wager.
- [x] Validate input, table limits, wager funding, EOF behavior, and cash-out in a multi-hand human session.
- [x] Fix the strategy labels and verify the documented build and run commands.
- [ ] Implement and verify configurable UTH-01 through UTH-04 profiles.

## California cardroom scenarios

- [ ] Capture the selected cardroom’s paytable, allowable wagers, collection schedule, and any applicable options from its approved rules.
- [ ] Add finite player-dealer coverage and return uncovered stakes. Test limits on banker wins and losses, clockwise seat precedence, and confirmed handling of wagers that can only be partly covered.
- [ ] Resolve the settlement-order wording before verifying short-bank cases. Test which wagers settle and which are returned when the bank is exhausted midway through a seat.
- [ ] Model the clockwise offer of the player-dealer position after no more than two consecutive banking hands. Test changes of banker and coverage across hands.
- [ ] Record collection fees by payer and timing. Verify that player wager transfers and cardroom fees reconcile separately.
- [ ] Identify the coverage and collection assumptions in every result.

## Simulation and performance

- [ ] Support exactly `N` hands per policy or `N` sessions per policy, with reproducible scenario parameters.
- [ ] Use paired deal seeds, independent policy RNG, and worker-local state.
- [ ] Verify uniform sampling over legal chip amounts and Trips participation at 0%, 100%, and an intermediate rate.
- [ ] Add net dollars, stake-normalized returns, session outcomes, and paired confidence intervals to the comparison report.
- [ ] Validate the Trips-only results against the expected returns in the plan.
- [ ] Measure a release build and profile again with quiet simulation enabled.
- [ ] Implement bounded worker batches and verify identical seeded results across thread counts.
- [ ] Record one-, two-, four-, and maximum-worker throughput with the test configuration.

## Reinforcement learning

- [x] Start the Python integration and first CPU smoke run once the seeded single-threaded UTH-02 full-coverage engine passes its zero-fee payout tests. Thread scaling and short-bank work can proceed independently.
- [ ] Test a royal-flush board with $10 Ante and Blind and Trips off. Assert a $20 loss for folding and a $0 net result for playing. Report mean expected dollars lost per decision against exact play on shared held-out river states.
- [ ] Implement the full-coverage heads-up river enumeration baseline and a sampled flop rollout baseline.
- [x] Build and import the optional pybind11 module on Windows with CPython 3.11.
- [ ] Run a PyTorch CUDA tensor operation on the RTX 3090 and compare CPU and CUDA training throughput with the same policy, environment count, and rollout budget on native Windows.
- [x] Test C++/Python trace parity, action masks, bankroll settlement, and hidden-card isolation.
- [x] Run CPU training, checkpoint reload, and held-out evaluation for a required single hand.
- [ ] Evaluate fixed-count, take-profit, and stop-loss policies before adding learned cash-out and Trips decisions.
- [ ] Evaluate hand play at fixed stakes and fixed session length. Verify undiscounted dollar rewards sum to the after-fee bankroll change.
- [ ] Compare learned stopping policies with immediate exit and exit after one required hand where applicable. Report mean net dollars, probability of finishing ahead, and average loss in the worst 5% on held-out sessions with uncertainty. Label any separate finish-ahead training objective.

## Notes

### Findings recorded

- The California reference is the Bureau of Gambling Control’s March 2015 standard game. The attachment gives four paytables and general collection rules. It refers to an options sheet and supplies no populated cardroom-specific collection schedule. [California standard game rules](https://oag.ca.gov/sites/all/files/agweb/pdfs/gambling/BGC_ult_texas.pdf)
- Page 4’s dealing shorthand mentions using two hole cards and three community cards. The ranking sections on pages 1 and 5 support best five from seven. The plan follows the explicit ranking definition and calls for a board-only test.
- Page 4, step 16 gives Ante → Play → Blind → Trips. Page 5, step 3(a) lists Play → Ante → Blind when the qualifying player-dealer wins. Record the confirmed ordering and short-bank examples here when available.
- The smoke tests confirm execution. They leave accounting, seeded replay, and California bank coverage for the tests above.

### Open questions

- Which cardroom and approved fee schedule should be the first real-table scenario?
- How does that cardroom handle a bankroll that falls between full and zero coverage for the next wager, and which wager order does it apply in a qualifying loss?
- Which optional wagers or backline rules are relevant to that cardroom?
- What initial bankrolls, hand limits, and table stakes should define the first session comparison?

### Run log

| Date | Build or scenario | Command and seed | Result or evidence |
| --- | --- | --- | --- |
| 2026-11-27 | Pre-change smoke test | C++17 build with `g++`, then `--non-interactive 100` and one scripted interactive hand | Both completed. The current code uses clock-based seeds. |
| 2026-11-27 | UTH-02 reference engine, MinGW and MSVC x64 Release | `mingw32-make test`, Release CTest, CLI seed 42 | Payout tests passed. Two 100-round simulations reproduced identical output. A scripted human session exercised invalid input, multiple hands, and cash-out. |
| 2026-11-27 | Windows CPython 3.11, pybind11 3.1.0, Gymnasium 1.4.0, sb3-contrib 2.9.2, torch 2.15.0 CPU | `tests/rl_parity.py` and `rl/train.py --steps 512 --seed 42` | 30 CLI/Python traces matched. MaskablePPO trained, saved and reloaded. The 100-hand evaluation verifies execution only. |

### Scratch space

Record new observations, reproduction steps, and decisions here as work progresses.
