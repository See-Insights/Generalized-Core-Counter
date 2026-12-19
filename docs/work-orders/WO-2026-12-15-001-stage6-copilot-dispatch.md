AGENT: Copilot · MODEL: gpt-5.6-sol (standard tier, as WO-2026-12-10-001; probed accepted 16 Dec 2026, Copilot CLI 1.0.125) · REASONING: medium
AUTHORIZATION SCOPE: in this checkout (branch `wo/2026-12-15-001-daily-total-untrusted`), edit `src/sensors/PIRSensor.cpp` (and, only if the host-test harness or a stub needs it, nothing else under `src/`: report instead), edit or add host tests under `tests/` (the three named below and `tests/fixtures/report_payload_golden.txt`, and any host stub the new calls need), run host tests and the local Device OS 6.6.0 build; write scratch files only under `build-tmp/WO-2026-12-15-001-stage6/` / NOT authorized: git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, editing any other file, adding a persisted field, changing the sensor interface (`reportFields` signature), deleting anything you didn't create (including `build-tmp/` itself), touching any file outside this checkout.

# Stage 6 dispatch: WO-2026-12-15-001, no daily total when the clock can't place it

**Binding spec:** `docs/work-orders/WO-2026-12-15-001-no-daily-total-when-untrusted.md`, **including Amendment 1 at the end, which overrides the body where they differ**. Step 0: `WO-2026-12-15-001-step0-report.md`. Base: `f240439` (`src/` equals `main` `9e7d6de`).

## Do
1. In `PIRSensor::reportFields` (`src/sensors/PIRSensor.cpp:25`), occupancy branch: emit `"occupancy":%d,` always. Emit `"dailyoccupancy":%lu,` only when it can be placed on a day: `Clock::isTrusted()` **and not** (`DailyBoundary::check(Time.now()).due` **and** `SystemConfig::get_lastDailyCleanup() + 90000 < boundary`, from the same `check` result). Use the existing 25 h constant as a literal or a named constant; do not add a persisted field or change any signature. The JSON must stay valid with the trailing comma behaviour the caller expects (the member before it ends with a comma; check `ReportPublisher.cpp` and keep the output well formed either way). Counting-mode output stays byte-identical.
2. Include the headers the new calls need (`time/Clock.h`, `time/DailyBoundary.h`, using relative-path style consistent with the file).
3. Update the three tests: `tests/report_payload_golden_test.sh` (+ `tests/fixtures/report_payload_golden.txt` if the golden changes; the trusted normal-day payload should NOT change), `tests/report_payload_fields_test.py`, `tests/occupancy_report_by_mode_test.cpp`. Cases, per the WO "Tests":
   - untrusted: `dailyoccupancy` absent, `occupancy` present, JSON valid;
   - trusted normal day, including the close report (due, `lastDailyCleanup` one day back, with 86400-delay and 90000-delay margins): unchanged;
   - recovery: due and `lastDailyCleanup + 90000 < boundary`: absent; after the boundary (cleanup done, `lastDailyCleanup = now`): fresh total present;
   - same-day blip: untrusted then trusted, total present again;
   - mutation: removing the trust check fails a test; removing the overdue check fails a test. Show each failing (on a scratch copy outside `src/`, not the tracked file).
   Use whatever host stubs exist for `Clock`, `DailyBoundary` and `SystemConfig`; adding a stub setter is allowed, say so.

## Budget
`src/`: **+4 net target, hard cap +8** (`git diff f240439 --numstat -- src/`; removed lines count). Above +8: stop and report. Do not compress code to fit.

## Verify (run, report the real output)
1. New and changed tests pass; each mutation fails the intended test.
2. The full host suite (`.sh` via zsh, `.py` via python3): report `N/N`. `thermal_coupling_structural_test.py` fails while source copies sit under `build-tmp/`; keep none there, and say if that is the only failure.
3. Local Device OS 6.6.0 Boron builds, fresh `BUILD_PATH_BASE` under your scratch directory, **both the default build and the second build type the repo requires (see AI_DEVELOPMENT_WORKFLOW.md §2 "Verifying compile-time flags" and §3 "local toolchain build")**: text/data/bss, any new `src/` warning. Baseline: build `f240439` the same way and report both.
4. Linkage: `nm` on the symbolised ELF shows the new references (`Clock::isTrusted`, `DailyBoundary::check`) are reached from `PIRSensor::reportFields`, which already has its production call site in `ReportPublisher`.

If the change cannot be made as specified, stop and report; do not redesign.

## Report
Model and reasoning level actually used; `git diff f240439 --numstat -- src/ tests/ docs/`; each command with its result; any stub added; any deviation. Leave everything uncommitted.
