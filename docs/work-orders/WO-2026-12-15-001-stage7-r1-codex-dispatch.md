AGENT: Codex · MODEL: gpt-6-astra (top tier, per the architect: time and boundaries; probed accepted 16 Dec 2026, Codex CLI 0.174.0) · REASONING: high
AUTHORIZATION SCOPE: read the repository; run host tests (zsh for .sh, python3 for .py); local Device OS 6.6.0 builds; scratch `build-tmp/WO-2026-12-15-001-stage7-r1/` (create it; use only that) for mutation copies and builds / Not authorized: editing any tracked file (mutate copies), commits, pushes, branch changes, `git checkout` or `git restore` of tracked files, network access, flashing, deleting anything you did not create (including `build-tmp/`).
UNDER REVIEW: wo/2026-12-15-001-daily-total-untrusted @ d842cceb73a82848a8d63ef482804da17b775672
TIME-BOX: 90 minutes from dispatch. ROUND 1 OF AT MOST 2; three-level verdicts (VERIFIED, VERIFIED WITH FIXES, NOT VERIFIED), AI_DEVELOPMENT_WORKFLOW.md §4.

# Stage 7 dispatch, round 1: WO-2026-12-15-001, no daily total when the clock can't place it

**First line of your verdict: the `UNDER REVIEW` line above, with the full SHA** (check `git rev-parse HEAD` first). **Second line: the finding counts by area.** The complete verdict goes in your final message. At most 80 lines.

Spec (binding): `docs/work-orders/WO-2026-12-15-001-no-daily-total-when-untrusted.md`, **with Amendment 1; it wins where it differs from the body**. Step 0: `WO-2026-12-15-001-step0-report.md`. Base `f240439` (its `src/` equals `main` `9e7d6de`). Review `git diff f240439 d842cceb73a82848a8d63ef482804da17b775672 -- src tests`. HEAD may be later only by commits that add this dispatch file: confirm with `git diff d842cceb73a82848a8d63ef482804da17b775672 HEAD --stat`.

Reported by Copilot (`gpt-5.6-sol`, medium) and re-run by the controller: `src/` +8 −3 (net +5, cap +8); host suite 136/137 (the one failure, `thermal_coupling_structural_test.py`, is caused by other WOs' source copies under `build-tmp/`; run the suite from a clean copy under your scratch directory, or say so); local builds, fresh `BUILD_PATH_BASE` each, release 151420/1114/2264 and bench (`EXTRA_CFLAGS=-DBUILD_PROFILE_BENCH=1`) 152392/1114/2512, no new warning; `nm` shows `PIRSensor::reportFields`, `DailyBoundary::check`, `Clock::isTrusted` linked.

**Closed, do not raise:** the Ubidots empty-value question (Amendment 1 item 1; the bench checks it); the 90000 s constant choice; fresh-device first close omitting the total; constructed evasions of test tooling.

## Judge each (PASS / FAIL / NOT VERIFIED, `file:line`)
1. **Condition exactly as Amendment 1 item 2.** Omitted when untrusted, or when due and `lastDailyCleanup + 90000 < boundary`; `occupancy` always present; counting mode byte-identical. Check types and overflow: `time_t` width on the device versus `+ 90000`, signedness of `boundary`, `lastDailyCleanup` 0.
2. **JSON validity.** The member ends with a comma in both shapes; the caller's format string and the 48-byte `sensorFields` buffer in `ReportPublisher.cpp` still produce valid JSON, including the `strlen`-based append. Worst-case length of the longer shape versus 48.
3. **Boundary semantics against the real flow.** In `handleReportingState` (`State_Report.cpp`) the report is built before `dailyCleanup()` and `set_lastDailyCleanup(now)`. Walk: the normal close (margins 86400-delay and 90000-delay on a 25 h day), the hibernate wake-up report, the 4 Dec Dev-09 recovery (boundary - lastDailyCleanup = 691198 s), a same-day blip, a report built after the cleanup. Does `check()` give the same `due`/`boundary` inside `reportFields` as in the state handler (it is called again with a later `Time.now()`)? Any report path other than `handleReportingState` that now omits or keeps the field wrongly (session reports, startup, retries)?
4. **Side effects of calling `DailyBoundary::check` and `Clock::isTrusted` from `reportFields`:** const-ness, logging, state writes, cost, ISR context. None should write state.
5. **Tests.** The three named tests and the stub `tests/stubs/pir_lifecycle/ReportFieldsTime.cpp` plus the five `.sh` link edits: do they exercise the real `reportFields`, not a copy? Cases: untrusted, normal close, recovery, after-boundary, blip. Run your own mutants on scratch copies: drop the trust check; drop the overdue check; change 90000 to 86400; swap `<` for `>`; always emit; never emit. Each must fail a test; report the table.
6. **Linkage and build (§3 Stage 7 mandatory checks).** Production call site (`ReportPublisher.cpp`); symbols in a symbolised ELF (`nm`); one local release build with a fresh `BUILD_PATH_BASE`: no new warning.
7. **Docs.** Does any doc that describes the report fields (`docs/FIELD_MEANINGS_REFERENCE.md`, `docs/API.md`) need a line that `dailyoccupancy` can be absent? Report as a finding if so (the WO did not scope it).

Report the mutation table, the model and reasoning level actually run, and the interpreter line.
