AGENT: Copilot · MODEL: gpt-5.6-sol (standard tier, as WO-2026-12-15-001; probed accepted 21 Dec 2026, Copilot CLI) · REASONING: medium
AUTHORIZATION SCOPE: in this checkout (branch `wo/2026-12-21-001-credit-to-debounce-expiry`), edit `src/state/State_Common.h` (and nothing else under `src/`: report instead), edit or add host tests under `tests/` (and any host stub the new code needs), run host tests and the local Device OS 6.6.0 build; write scratch files only under `build-tmp/WO-2026-12-21-001-stage6/` / NOT authorized: git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, editing any other file, adding a persisted field, changing a signature or the default `closeAt` parameter, deleting anything you didn't create (including `build-tmp/`itself), touching any file outside this checkout.

# Stage 6 dispatch: WO-2026-12-21-001, credit a session up to its debounce expiry

**Binding spec:** `docs/work-orders/WO-2026-12-21-001-credit-to-debounce-expiry.md`. Step 0: `WO-2026-12-21-001-step0-report.md` (items 1-3 are the design constraints below). Base: `276417e` (`src/` equals `main` `9e7d6de`).

## Do
1. In `closeOccupancySessionSafely()` (`src/state/State_Common.h`), add one cap on `closeAt`, next to the existing caps (after the boot-anchor block, before `previousTotal`): the debounce expiry as an epoch, `now - (millis() - last) / 1000 + occupancyDebounceMs() / 1000`, with `last = CurrentReadings::get_lastOccupancyEvent()` read **directly** (do not call `debounceRemainingMs()`: it writes). Skip the cap when `last == 0`. Unsigned 32-bit subtraction for the elapsed part; do the epoch arithmetic in `time_t`. `closeAt = std::min(closeAt, expiry)`.
2. Apply it on the **trusted-clock** path only: the untrusted-piece branch (`piece`) must stay byte-for-byte the same, and the `!timeValid && !piece` early return must stay before it. The daily-cleanup boundary cap, the boot-anchor cap, the 86400 s cap, the debounce value and counting mode are unchanged.
3. Add or extend a host test (look at `tests/occupancy_session_restart_test.sh`, `tests/untrusted_piece_c2_test.sh`, `tests/daily_cleanup_boundary_test.py` for the existing harness that runs the real `State_Common.h`; do not copy the function). Cases, per the WO "Tests":
   - a session closed 35 s after the debounce expiry credits the same as one closed on time (e.g. start T, last event T+270 s, debounce 300 s: credit 570 s both ways);
   - a close at or before the expiry is unchanged (not credited past `now`);
   - the boot-anchor cap and the daily-cleanup boundary cap still win when earlier;
   - `last == 0`: no cap, credit unchanged;
   - `millis()` near wrap (`last` just before 2^32, `millis()` just after): same credit;
   - untrusted piece: unchanged;
   - mutation: removing the new cap fails a test; also flip `min` to `max`, and drop the `last == 0` guard. Show each failing, on a scratch copy outside `src/`, not on the tracked file.

## Budget
`src/`: **+3 net target, hard cap +6** (`git diff 276417e --numstat -- src/`; removed lines count). Above +6: stop and report. Do not compress code to fit.

## Verify (run, report the real output)
1. New and changed tests pass; each mutation fails the intended test.
2. The full host suite (`.sh` via zsh, `.py` via python3): report `N/N`. `thermal_coupling_structural_test.py` fails while source copies sit under `build-tmp/`; keep none there, and say if that is the only failure. Existing structural tests that pin `closeOccupancySessionSafely` text may need an update: say which and why.
3. Local Device OS 6.6.0 Boron builds, fresh `BUILD_PATH_BASE` under your scratch directory, **both the release build and the bench build (`EXTRA_CFLAGS=-DBUILD_PROFILE_BENCH=1`)** (AI_DEVELOPMENT_WORKFLOW.md §2 "Verifying compile-time flags", §3 "local toolchain build"): text/data/bss and any new `src/` warning. Baseline: build `276417e` the same way and report both.
4. Linkage: `closeOccupancySessionSafely` has production callers in `State_Modes.cpp`, `State_Idle.cpp` and `State_Report.cpp`; show with `nm` on the symbolised ELF that the inlined function's callers (`updateOccupancyState`, `processSleepWakeEvent`, `handleIdleState`) are present.

If the change cannot be made as specified, stop and report; do not redesign.

## Report
Model and reasoning level actually used; `git diff 276417e --numstat -- src/ tests/ docs/`; each command with its result; any stub added; any deviation. Leave everything uncommitted.
