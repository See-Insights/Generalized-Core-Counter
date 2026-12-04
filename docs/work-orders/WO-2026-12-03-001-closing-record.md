# WO-2026-12-03-001: closing record (clock trust carries for days without the cloud, RC2)

**Outcome (3 Dec 2026):** Stage 8 PASS (architect): the diff matches the WO. Merge is **HOLD until the Dev-14 bench** (Bench section of the WO; grading Mon 7 Dec). Branch `wo/2026-12-03-001-clock-carry-days`; base `6f83258`; reviewed code `47ba390`; fix commit `5e0a251`.

## Budget versus actual
| Item | Budget (`src/`) | Raised to | Actual net `src/` | Tests |
|---|---|---|---|---|
| Carry age 7 days (`kMaxCarryAgeSec` in `ClockTrust.h`, its use in `isCarryEligible()`, one comment in `Clock.cpp`) | +3 target | cap +6, not raised | **+1** (+3 −2) | `clock_trust_carry_test.cpp` +2 −1; `clock_trust_carry_test.sh` +7 −4 (rows, one new mutation, the printed count) |

## Stages
- **Step 0 (Claude Code, read-only):** drift, consumers and persistence answered; architect rulings 1–3 appended to the WO (7e33877).
- **Stage 6:** Copilot, `claude-sonnet-5.5`, medium requested. **Reasoning actually used: Copilot reported it cannot see the level in the first run, and in the fix run it reported that it ran at low, not the medium the dispatch named.** Recorded as self-reported; the result was checked by the controller diff read, the carry test (29 mutation checks) and the full suite.
- **Stage 7 round 1:** Codex `gpt-6-astra`, xhigh (confirmed in the run log header; CLI 0.154.0), on `47ba390`: **VERIFIED WITH FIXES**, 1 Low (tests), 1 Low (build acceptance), 0 High, 0 Medium. Items 1–6 and 8 PASS; item 7 fails only on its warning clause. All six independent mutations caught. Linkage: the 604800 constant is in `isClockTrusted()` (`0xc4e34`, literal at `0xc4efc`); text/data/bss 151236 / 1114 / 2256, identical to the `6f83258` base build. No second round (VERIFIED WITH FIXES).
- **Finding 1 (Low, tests):** the carry test printed 28 mutation checks, and 29 run. Copilot fixed the count (`5e0a251`, 1 line); the suite re-ran 135/135 (sh via zsh, py via python3).
- **Finding 2 (Low, build acceptance): accepted by the architect.** The criterion is "no new warnings". The baseline warnings (`ConnectivityFailsafeTest.cpp:18`, `SensorManager.cpp:978`, three vendored-library warnings) are identical to the base and are already on the backlog.
- **Controller edits:** none to tracked files. Scratch build copies were moved out of the worktree after one run of `thermal_coupling_structural_test.py` scanned them (a controller housekeeping step, not a defect).

## Accepted limits and rulings carried
Worst-case drift about 2.5 min at 7 days; `lastConnectionAgeSec` offset is telemetry only; no `flushNow()` on a granted stamp (a lost grant fails safe; the bench covers persistence); HIBERNATE default stays off; nothing flashed or bench-tested yet.

## Open
Bench (Chip): Dev-14, antenna off for three nights (Fri, Sat, Sun 14:00Z closes), graded Mon 7 Dec per the WO's Bench section. The PR is held until it passes.
