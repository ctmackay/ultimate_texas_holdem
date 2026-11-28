# Ultimate Texas Hold’em development plan

Build a playable single-player game and a reproducible simulator, then train a **reinforcement learning (RL)** agent to study how betting decisions, side wagers, and stopping rules affect session profit. Verify the game rules before benchmarking or training. Use one C++ engine for the console, simulations, and the Python environment.

Track implementation and open questions in [Checklist and notes](DEVELOPMENT_CHECKLIST.md).

- [Reinforcement learning setup and baselines](#4-reinforcement-learning-setup-and-baselines)
- [Reinforcement learning training and session evaluation](#5-reinforcement-learning-training-and-session-evaluation)

**First RL milestone.** Once the seeded, single-threaded UTH-02 engine passes its full-coverage, zero-fee payout tests, connect the Python environment and run a small CPU training job. Thread scaling and California short-bank settlement can proceed independently.

## 1. Verify the rules and make the game playable

Use the attached California Bureau of Gambling Control *Standard Game – Ultimate Texas Hold’em*, revised March 2015, as the reference for this project. Its UTH-02 paytable matches the code’s existing Blind and Trips multipliers. Start with UTH-02 as the reproducible default, then make the four published paytables selectable. Distinguish a fully covered, zero-fee reference run from a California cardroom scenario with a specified player-dealer bank, seat order, and fee schedule. This document describes the supplied rules revision. A specific cardroom scenario requires its own approved options and collection schedule. [California standard game rules, pp. 1 and 6–7](https://oag.ca.gov/sites/all/files/agweb/pdfs/gambling/BGC_ult_texas.pdf)

| Area | California requirement and implementation work |
| --- | --- |
| Wagers and visibility | Equal Ante and Blind and optional Trips go in before any cards are visible. An uncommitted player can check or bet 3×/4× preflop, check or bet 2× on the flop, then fold or bet 1× on the river. A committed Play bet is final. Much of this flow exists. Remove the shuffled-deck and player-dealer card output before decisions. Validate amounts, bad input, and EOF. Let the human player cash out between hands. |
| Dealing and ranking | Deal two hole cards per participant, reveal the board in groups of three and two, and compare best-five hands. Page 4, step 15 describes two hole cards plus three community cards, while pages 1 and 5 specify best five from seven. Follow the explicit ranking procedure on page 5, consistent with OMPEval, and test best hands using zero, one, and two hole cards. Include a board-only tie, wheel, and kicker. Use one 52-card deck per hand and implement a named dealing order for seeded replay. The physical table alternates two decks and describes both shoe and shuffler procedures. An independently shuffled deck per hand serves the digital reference model. |
| Ante and Play | A player-dealer with less than a pair pushes every active player’s Ante, including when the player loses. The current loss branch misses this refund. Resolve Play against the player-dealer at even money for a win. With a qualifying player-dealer, resolve the Ante at even money as well. On a tie, return Ante, Blind, and Play. A fold forfeits Ante and Blind, subject to coverage. |
| Blind | On an active win, the Blind pushes below a straight and pays by hand category otherwise. Keep exact monetary units so the 3:2 flush payout works for odd wagers. An active loss loses the covered Blind. |
| Trips | Pay three of a kind or better regardless of win, loss, tie, or fold, subject to coverage. Credit the original stake plus the listed profit on a covered winner. The current calculation credits only the listed multiplier. |
| Bank and collections | The player-dealer is the counterparty and may bank at most two consecutive hands before the position is offered clockwise. Model the cap on the player-dealer’s wins and losses based on the original bank wager, and return uncovered wagers. Settle clockwise from the seat to the player-dealer’s left. Page 4, step 16 gives Ante → Play → Blind → Trips, while page 5’s qualifying-loss procedure lists Play → Ante → Blind. Use the general order as the proposed default and resolve the discrepancy and partial coverage treatment before claiming fidelity for short-bank cases. Record flat collections separately from wager transfers using the selected cardroom’s fee rule, payer, and timing. The generic PDF leaves these amounts open. |

Keep dealing, legal actions, settlement, and bankroll logic independent of terminal I/O. Reserve enough bankroll to cover the maximum legal Play wager when a hand starts in the initial digital model. Record each stake, return, win, loss, and fee explicitly so tests can reconcile both bankrolls and cardroom collections.

**Completion gate.** Build and run both entry points. Fixed-deal tests cover all decision and payout branches, each paytable, and fractional payouts. A human completes multiple hands and cashes out. The same actions and deal settle identically in the console and simulator. The cardroom milestone additionally requires tests for seat precedence, bank exhaustion, returns of uncovered wagers, fee timing, and rotation. Keep coverage assumptions visible in results until those cases are verified. [California standard game rules, pp. 1–7](https://oag.ca.gov/sites/all/files/agweb/pdfs/gambling/BGC_ult_texas.pdf)

## 2. Run reproducible strategy comparisons

- Sample random wagers uniformly from the legal chip amounts. For a $5–$100 table in $5 increments, all 20 amounts should have equal probability. Exercise the Trips participation setting at 0%, 100%, and an intermediate rate. The existing inclusive 0–100 draw lets a 100% policy skip a wager.
- Define a hand run as exactly `N` independent hands per strategy at fixed stakes. Define a session run as `N` independent sessions per strategy, with a bankroll, hand limit, and stopping policy.
- Compare random play, the current standard heuristic, and the same heuristic with Trips off or on. Use equal heads-up deal sequences across policies, with separate random streams for deals and policy choices. For limited-bank table scenarios, record all seats’ strategies and the banking policy because they affect coverage.
- Record configuration, seeds, rules profile, paytable, coverage, and fees. Report mean net profit, return per unit wagered, median, loss percentiles, chance of finishing ahead, chance of running out of playable bankroll, and hands played. Use paired confidence intervals for policy differences and report the contribution from rare payouts.

Under full coverage and zero fees, the Trips-only expected returns per unit wagered are approximately **−0.90% for UTH-01**, **−1.90% for UTH-02**, **−3.50% for UTH-03**, and **−6.18% for UTH-04**. These are analytical checks computed from seven-card frequencies and the listed net odds, with stake returned on a win. Cardroom fees and limited coverage are separate scenario inputs. [California paytables, p. 6](https://oag.ca.gov/sites/all/files/agweb/pdfs/gambling/BGC_ult_texas.pdf) · [Seven-card hand counts](https://suffe.cool/poker/table3.html)

**Completion gate.** A published seed reproduces the same run. A strategy comparison identifies the dollar effect and uncertainty, and the Trips estimator agrees with the analytical checks within its sampling uncertainty.

## 3. Profile and parallelize

Benchmark a release build and remove console output from the simulation and evaluator hot paths. Profile again before changing card storage or evaluation. Candidate changes include compact card IDs, fixed-size buffers, avoiding card-vector copies, and reusing the evaluated board representation. OMPEval already initializes its lookup tables once with thread-safe initialization. Replace the current shared betting RNG and clock-seeded shuffling with explicit per-job RNG ownership before adding workers. [Evaluator adapter](eval.cpp) · [RNG](random_util.cpp) · [OMPEval initialization](OMPEval/omp/HandEvaluator.cpp#L29)

Use a bounded worker pool for independent hand batches or whole sessions. Keep each session ordered because bankroll, seating, and stopping decisions carry across hands. Aggregate locally on each worker and merge at the end. Derive deals from stable run and deal indices so scheduling leaves them unchanged.

**Completion gate.** One worker and multiple workers produce identical seeded money totals and outcome counts on the verified build. Publish throughput and configuration for one, two, four, and the available worker count. Use measurements to select further optimizations.

## 4. Reinforcement learning setup and baselines

Target native Windows on the development machine’s RTX 3090 (24 GiB VRAM). Use a Windows x64 CPython environment and build the pybind11 extension with the matching MSVC toolchain. Verify CUDA with a PyTorch tensor operation on the GPU, then benchmark identical MaskablePPO workloads on CPU and CUDA using end-to-end training steps per second. Keep dealing and OMPEval on the CPU. [PyTorch Windows installation](https://pytorch.org/get-started/locally/) · [CPython Windows extensions](https://docs.python.org/3/extending/windows.html)

Use a fixed royal-flush board as a regression case. With a $10 Ante, $10 Blind, and Trips off, playing 1× ties for a net $0 and folding loses $20. The existing standard heuristic folds this board. On a shared set of held-out river decisions, report the mean dollar difference between the expected value of the best legal action and that of the policy’s action.
Build an exact heads-up river baseline for the fully covered profile. Two player cards and five board cards leave 990 possible dealer holdings. Compare betting 1× and folding over those holdings using the same settlement function. Extend this to a sampled flop rollout with legal continuation decisions. Cardroom scenarios with other seats, fees, and coverage get their own baselines or explicit limitation labels.

Use a thin pybind11 extension for session reset, player-visible state, legal actions, and step results. Keep the native CLI build independent of Python. Validate a 64-bit Windows CPython 3.11 build and import first. Run Gymnasium with `sb3-contrib` MaskablePPO on CPU and apply action masks in both training and evaluation. Try subprocess environments or batched native stepping only if profiling identifies rollout collection as the bottleneck. Consider Ray RLlib if distributed rollouts become necessary. [pybind11 CMake helpers](https://pybind11.readthedocs.io/en/stable/cmake/) · [Gymnasium custom environments](https://gymnasium.farama.org/main/introduction/create_custom_env/) · [MaskablePPO](https://sb3-contrib.readthedocs.io/en/master/modules/ppo_mask.html) · [RLlib environments](https://docs.ray.io/en/latest/rllib/rllib-env.html)

**Completion gate.** A seeded action trace gives identical observations, payouts, and bankrolls in C++ and Python. Tests keep hidden cards, future board cards, and internal RNG state out of agent observations. A CPU smoke run trains, saves, reloads, and evaluates a model on held-out seeds.

## 5. Reinforcement learning training and session evaluation

First train on one required hand at a fixed Ante. Score actual net dollars in Ante units. Compare with random play, the current heuristic, and the enumeration and rollout baselines. Then let the agent cash out between hands or start another hand with or without Trips. Provide bankroll, remaining hand budget, available stakes, paytable, and any public bank or fee information relevant to the configured table. Evaluate fixed hand counts, profit targets, and loss limits with the same hand policy before training a session policy. [Gymnasium finite-horizon guidance](https://gymnasium.farama.org/main/tutorials/handling_time_limits/)

Evaluate hand play over fixed-length sessions at fixed stakes, with enough starting bankroll to complete every hand. For the session policy, optimize **expected terminal net dollars** with undiscounted rewards. Verify on each test trace that the sum of rewards, expressed in dollars, equals ending bankroll minus starting bankroll after fees.

If every fresh hand has negative conditional expected value, immediate cash-out is optimal for the unrestricted dollar objective. Requiring one hand moves the optimal exit to the end of that hand. Include both baselines where applicable. For each stopping policy report mean net dollars, probability of leaving ahead, and average loss in the worst 5% of sessions. A separate experiment can optimize the probability of finishing ahead by scoring a session as one for a positive final profit and zero otherwise. Label that objective and report all three metrics. Treat bank rotation, collections, and player-dealer exposure as separate scenario factors. Add other side wagers after obtaining the specific approved rules and paytables.

**Completion gate.** Evaluate on held-out deals across several training seeds, bankrolls, horizons, and applicable table configurations. Report performance against the strongest baseline with uncertainty. Identify exact results, such as fully covered heads-up river enumeration, and label simulation estimates accordingly.
