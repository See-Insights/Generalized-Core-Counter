AGENT: Copilot · MODEL: gpt-5.6-sol (standard tier, as the Stage 6 round) · REASONING: medium
AUTHORIZATION SCOPE: in this checkout (branch `wo/2026-12-15-001-daily-total-untrusted`), edit `src/sensors/PIRSensor.cpp` (nothing else under `src/`: report instead), edit or add host tests under `tests/` (the three named below, `tests/fixtures/report_payload_golden.txt`, and any host stub the change needs), run host tests and the local Device OS 6.6.0 builds; write scratch files only under `build-tmp/WO-2026-12-15-001-stage6-r2/` / NOT authorized: git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, editing any other file (including docs), adding a persisted field, changing the `reportFields` signature, deleting anything you didn't create (including `build-tmp/` itself), touching files outside this checkout.

# Stage 6 fix round: WO-2026-12-15-001, round 1 rulings (Amendment 2)

**Binding spec:** `docs/work-orders/WO-2026-12-15-001-no-daily-total-when-untrusted.md`, **Amendment 2 wins over Amendment 1 and the body.** Findings: `WO-2026-12-15-001-stage7-r1-verdict.md`, finding 3 (Medium). Base `f240439`; current source `d842cce`.

## Do
1. In `PIRSensor::reportFields` (`src/sensors/PIRSensor.cpp:30`): use only the `DailyBoundary::check(Time.now())` result as the trust signal. Emit `"dailyoccupancy":%lu,` iff `closeCheck.boundary != 0 && !(closeCheck.due && SystemConfig::get_lastDailyCleanup() + 90000 < closeCheck.boundary)`. **Remove the `Clock::isTrusted()` call**, and the `time/Clock.h` include if nothing else in the file uses it. `occupancy` stays always present; counting mode byte-identical; no new persisted field, no signature change.
2. **Stop and report if** `boundary` can be 0 on a trusted clock (read `DailyBoundary::check` and `todayAt`; say what you found, `file:line`). Do not work around it.
3. **Regression test** (`tests/occupancy_report_by_mode_test.cpp`, and the stub if needed): the transition Codex reproduced. `check()` runs while the clock is untrusted (`due=false, boundary=0`), the clock then becomes trusted before any later `isTrusted()` would run; with 86331 stored seconds, the report has **no** `dailyoccupancy`. It must pass on the new code and fail on `d842cce`'s predicate (show it failing on a scratch copy of `d842cce`'s `PIRSensor.cpp`). Keep the existing cases (untrusted, normal close 86398, DST 89998/90000, recovery 691198, after-boundary, blip) passing; adjust stubs so `isTrusted` is no longer consulted by `reportFields`.
4. Update `tests/report_payload_golden_test.sh`, `tests/fixtures/report_payload_golden.txt` and `tests/report_payload_fields_test.py` only if the change requires; the trusted normal-day payload must not change.
5. Re-run the six mutants on scratch copies (drop the `boundary != 0` check; drop the overdue check; 90000 to 86400; `<` to `>`; always emit; never emit). Each must fail a test; report the table.

## Budget
`src/`: **hard cap +8 net from `f240439`** (`git diff f240439 --numstat -- src/`; removed lines count). Current +5. Above +8: stop and report.

## Verify (real output)
1. Changed and new tests pass; mutants fail as above.
2. Full host suite (`.sh` via zsh, `.py` via python3), `N/N`; `thermal_coupling_structural_test.py` fails while source copies sit under `build-tmp/`: keep none, and say if it is the only failure. `release_title.sh` may skip; say so.
3. Local Device OS 6.6.0 Boron builds, fresh `BUILD_PATH_BASE` under your scratch directory, default and the second required build type (`AI_DEVELOPMENT_WORKFLOW.md` §2, §3): text/data/bss and any new warning, against `f240439` and against `d842cce` (151420/1114/2264 release).
4. `nm` on the symbolised ELF: `DailyBoundary::check` reached from `PIRSensor::reportFields`; `Clock::isTrusted` no longer referenced from `PIRSensor` (it remains reached through `DailyBoundary::check`).

If the change cannot be made as specified, stop and report; do not redesign.

## Report
Model and reasoning level actually used; `git diff f240439 --numstat -- src/ tests/`; each command with its result; any stub added; any deviation. Leave everything uncommitted.
