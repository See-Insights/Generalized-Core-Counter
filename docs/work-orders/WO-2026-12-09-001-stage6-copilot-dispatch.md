AGENT: Copilot · MODEL: claude-sonnet-5.5 (standard tier; probed accepted 9 Dec 2026) · REASONING: low
AUTHORIZATION SCOPE: edit `src/time/ClockDiagnostics.cpp` and `tests/clock_resync_wiring_test.py` in this checkout (branch `wo/2026-12-09-001-timediag-order`), run host tests and the local Device OS 6.6.0 build, write scratch files only under `build-tmp/WO-2026-12-09-001-stage6/` / NOT authorized: git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, editing any other file, deleting anything you didn't create (including `build-tmp/`), touching any file outside this checkout.

# Stage 6 dispatch: WO-2026-12-09-001, TimeDiag field order

**Binding spec:** `docs/work-orders/WO-2026-12-09-001-timediag-field-order.md`. Step 0 (clean): `WO-2026-12-09-001-step0-report.md`. Base: `8840c36`.

## Do
1. In `logTimeDiag()` (`src/time/ClockDiagnostics.cpp`, the `Log.info("TimeDiag: ...")` call), reorder the format string and its arguments, together, to exactly this field order: `trusted=%d openness=%d isOpen=%d syncAgeMs=%lu lastSyncEpoch=%ld open=%d close=%d valid=%d epoch=%lu utc=%04d-%02d-%02d %02d:%02d:%02d local=%04d-%02d-%02d %02d:%02d:%02d tz=%s`. Same specifiers, same casts, same values, same log level, same call sites; every specifier stays paired with its own argument. Do not touch comments, other functions or any other file in `src/`.
2. In `tests/clock_resync_wiring_test.py`, next to the existing `trusted=%d` / `syncAgeMs=%lu` check (around line 560), add a check that `trusted=%d` and `openness=%d` both appear before `tz=%s` in the format string of `logTimeDiag()`. Keep the existing checks. Leave the change uncommitted.

## Budget
`src/`: 0 net target, hard cap +2 (`git diff 8840c36 --numstat -- src/`). It is a reorder; if the count is above 0 net, say why. Above +2: stop and report. Do not compress code.

## Verify (run, report the real output)
1. `python3 tests/clock_resync_wiring_test.py` passes. Then mutate a scratch copy (not the tracked file) so `tz=%s` comes before `trusted=%d`, and show the new check fails.
2. The full host suite (`.sh` via zsh, `.py` via python3): report `N/N`. `thermal_coupling_structural_test.py` fails while source copies sit under `build-tmp/`; keep none there, and say if that is the only failure.
3. A local Device OS 6.6.0 Boron build with a fresh `BUILD_PATH_BASE` under your scratch directory: text/data/bss, and any new `src/` warning, `-Wformat` included. Baseline for comparison: build main (`8840c36`) the same way and report both.

If the change cannot be made as specified, stop and report; do not redesign.

## Report
Model and reasoning level actually used; `git diff 8840c36 --numstat -- src/ tests/`; each command with its result; any deviation. Do not commit.
