AGENT: Codex · MODEL: gpt-6-astra (top tier; accepted 19 Dec 2026, Codex CLI 0.174.0) · REASONING: high
AUTHORIZATION SCOPE: read the repository; run host tests (zsh for .sh, python3 for .py); local Device OS 6.6.0 builds; scratch `build-tmp/WO-2026-12-15-001-stage7-r2/` (create it; use only that) for mutation copies and builds / Not authorized: editing any tracked file (mutate copies), commits, pushes, branch changes, `git checkout` or `git restore` of tracked files, network access, flashing, deleting anything you did not create (including `build-tmp/`).
UNDER REVIEW: wo/2026-12-15-001-daily-total-untrusted @ 04c0f4e12d114a5ddbd5256607a5cf24b2d87022
TIME-BOX: 90 minutes from dispatch. ROUND 2 OF AT MOST 2 (FINAL); three-level verdicts (VERIFIED, VERIFIED WITH FIXES, NOT VERIFIED), AI_DEVELOPMENT_WORKFLOW.md §4.

# Stage 7 dispatch, round 2: WO-2026-12-15-001, no daily total when the clock can't place it

**First line of your verdict: the `UNDER REVIEW` line above (check `git rev-parse HEAD` first; HEAD may be later only by commits that add docs, confirm with `git diff 04c0f4e12d114a5ddbd5256607a5cf24b2d87022 HEAD --stat -- src tests`, which must be empty). Second line: the finding counts by area.** The complete verdict goes in your final message. At most 80 lines.

Spec (binding): `docs/work-orders/WO-2026-12-15-001-no-daily-total-when-untrusted.md`; **Amendment 2 wins over Amendment 1, which wins over the body.** Round 1: `WO-2026-12-15-001-stage7-r1-verdict.md` (NOT VERIFIED at `d842cce`). Base `f240439`. Review `git diff f240439 04c0f4e12d114a5ddbd5256607a5cf24b2d87022 -- src tests` and `git diff d842cce 04c0f4e12d114a5ddbd5256607a5cf24b2d87022 -- src tests`.

Reported by Copilot (`gpt-5.6-sol`, medium) and re-run by the controller (named tests): `src/` +8 −3 (net +5, cap +8); the three named tests pass; host suite 136/137 (the one failure, `thermal_coupling_structural_test.py`, is caused by other WOs' source copies under `build-tmp/`; run the suite from a clean copy under your scratch directory); local builds release 151420/1114/2264 and bench 152392/1114/2512, no new warning.

**Closed, do not raise:** the Ubidots empty-value question; the 90000 s constant; fresh-device first close omitting the total; the Medium finding's old form (a separate `Clock::isTrusted()` call, now removed by ruling); the `Clock::isTrusted()` cache refresh (removed with it); docs (the ruling put the deviation in `docs/counting/v50-parity-spec.md`, not `alert-codes.md`); `release_title.sh` (the controller runs it before Stage 8); constructed evasions of test tooling.

## Judge each (PASS / FAIL / NOT VERIFIED, `file:line`)
1. **The round 1 Medium is fixed.** `PIRSensor::reportFields` sends `dailyoccupancy` only if `closeCheck.boundary != 0` and not (`due` and `lastDailyCleanup + 90000 < boundary`), from the single `DailyBoundary::check(Time.now())` result. Re-run your round 1 reproduction (86331 stored seconds, trust arriving between the `check` and any later trust query): the report must have no `dailyoccupancy`. Is there any remaining way, inside `reportFields`, for a stale total to be emitted on an untrusted or overdue clock?
2. **`boundary != 0` is a sound trust signal.** Read `src/time/DailyBoundary.cpp`: `boundary` is 0 only when `Clock::isTrusted()` was false inside `check()`; a trusted result is never 0 (`todayAt`, the `now < boundary` subtraction of 86400). Any trusted case where it is 0 or negative (epoch near 0, DST, `close` 24)? `lastDailyCleanup > now` (cleanup in the future) and `lastDailyCleanup == 0` behaviour.
3. **Predicate and types, JSON, boundary flow** (as in round 1 items 1–3: Amendment 1 item 2 margins 86398 / 89998 / 90000, recovery 691198, hibernate wake, after-cleanup, blip; the trailing-comma shape and the 48-byte buffer). Any change from round 1's PASSes?
4. **Side effects.** `reportFields` stays `const`; it now calls only `DailyBoundary::check` (which calls `Clock::isTrusted()` once). No state writes, no new logging; `PIRSensor.o` must not reference `Clock::isTrusted`.
5. **Tests.** The transition regression (check sees untrusted, trust returns afterwards, 86331 s): it must pass on this commit and fail on `d842cce`'s predicate (show it on a scratch copy). Run your own six mutants (drop `boundary != 0`; drop the overdue check; 90000 → 86400; `<` → `>`; always emit; never emit); each must fail a test; report the table. Do the C++ tests compile the real `reportFields`?
6. **Linkage and build (§3 Stage 7 mandatory checks).** `nm` on a symbolised ELF; one local release build with a fresh `BUILD_PATH_BASE`; no new warning against `f240439`.

Report the mutation table, the model and reasoning level actually run, and the interpreter line.
