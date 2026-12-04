AGENT: Copilot · MODEL: claude-sonnet-5.5 (probed accepted 3 Dec 2026; `claude-sonnet-5-5` is rejected by Copilot) · REASONING: medium
AUTHORIZATION SCOPE: edit files in this worktree (branch `wo/2026-12-03-001-clock-carry-days`, base `6f83258`), run host tests and the local Device OS build, write scratch files only under `build-tmp/WO-2026-12-03-001-stage6/` / NOT authorized: git commit, push, merge, rebase, reset, checkout, stash, any `gh pr`, `particle flash`, deleting anything you didn't create (including `build-tmp/` itself), touching any file outside this worktree.

# Stage 6 dispatch: WO-2026-12-03-001 (clock trust carries for days)

**Binding spec:** `docs/work-orders/WO-2026-12-03-001-clock-trust-carry-days.md`, sections "Change", "Tests (host)", "Budget", "Non-goals", and "Step 0 results and rulings" (the architect's rulings: no `flushNow()` on a granted stamp; no extra data collection). Where this file and the WO differ, the WO wins.

**Branch / base:** `wo/2026-12-03-001-clock-carry-days`, base `6f83258`. Leave all changes uncommitted.

## Do
1. `src/time/ClockTrust.h`: add `constexpr int64_t kMaxCarryAgeSec = 7LL * 24 * 60 * 60;` next to `kMaxCarryCorrectionSec`, with the one-line comment given in the WO; in `isCarryEligible()` replace `(int64_t)(kMaxSyncAgeMs / 1000UL)` with `kMaxCarryAgeSec`.
2. `src/time/Clock.cpp`: in the `carryEligible()` comment (about line 158) change the "24 h age" wording to "the carry age (`kMaxCarryAgeSec`)". Nothing else in `src/`.
3. `tests/clock_trust_carry_test.sh`:
   - the predicate rows near line 143: age `24 h + 1 s` eligible, `7 d − 1 s` eligible, `7 d` not eligible, `7 d + 1 s` not eligible; keep every latch, correction, plausibility and future-stamp row;
   - update the "carry ignores age" mutation (line ~264) to the new expression, and add a mutation that replaces `kMaxCarryAgeSec` in `isCarryEligible()` with the old `(int64_t)(kMaxSyncAgeMs / 1000UL)`; the suite must fail under it ("caught: ...").
4. Do not touch `kMaxSyncAgeMs`, `kMaxCarryCorrectionSec`, the fault latch, the hibernate-wake verdict, the plausibility checks, or any call site of `Clock::isTrusted()` / `openness()`. Do not edit `tests/clock_trust_test.cpp` or `tests/clock_rtc_writeback_test.cpp` unless they fail (they should stay green unchanged).

## Budget
`src/`: +3 net target, **hard cap +6**. Count with `git diff --numstat -- src/` (added minus removed). Above +6: stop and report; do not widen scope. If the plan can't be implemented as written, stop and say so.

## Verify (run all, report the real output)
1. The carry test: `zsh tests/clock_trust_carry_test.sh`.
2. The full host suite as CI discovers it (`tests/*.sh` via zsh, `tests/*.py` via python3, per AI_DEVELOPMENT_WORKFLOW.md §10); state the count, e.g. `N/N (sh via zsh, py via python3)`. `tests/clock_trust_test.cpp` and `tests/clock_rtc_writeback_test.cpp` must stay green.
3. The local Device OS build from AI_DEVELOPMENT_WORKFLOW.md §3 "Mandatory: local toolchain build" (Device OS 6.6.0, Boron): build a **copy** of the tree under `build-tmp/WO-2026-12-03-001-stage6/` with a fresh `BUILD_PATH_BASE`; report that it succeeds and the `arm-none-eabi-size` text/data/bss of the resulting ELF. (Claude Code builds the `6f83258` base for the size comparison; you only report your number.)

## Report
Model and reasoning level actually used; `git diff --numstat` for `src/` and `tests/`; each command with its result; any deviation from the WO. Do not commit.
