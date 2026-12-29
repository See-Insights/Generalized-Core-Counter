AGENT: Codex · MODEL: gpt-6-astra (top tier, per the architect: occupancy credit, GA criterion 4; probed accepted 21 Dec 2026, Codex CLI 0.174.0) · REASONING: high
AUTHORIZATION SCOPE: read the repository; run host tests (zsh for .sh, python3 for .py); local Device OS 6.6.0 builds; scratch `build-tmp/WO-2026-12-21-001-stage7-r1/` (create it; use only that) for mutation copies and builds / Not authorized: editing any tracked file (mutate copies), commits, pushes, branch changes, `git checkout` or `git restore` of tracked files, network access, flashing, deleting anything you did not create (including `build-tmp/`).
UNDER REVIEW: wo/2026-12-21-001-credit-to-debounce-expiry @ 263a4dbb0d6e529d132ffbd96c58084ab25441e4
TIME-BOX: 90 minutes from dispatch. ROUND 1 OF AT MOST 2; three-level verdicts (VERIFIED, VERIFIED WITH FIXES, NOT VERIFIED), AI_DEVELOPMENT_WORKFLOW.md §4.

# Stage 7 dispatch, round 1: WO-2026-12-21-001, credit a session up to its debounce expiry

**First line of your verdict: the `UNDER REVIEW` line above, with the full SHA** (check `git rev-parse HEAD` first). **Second line: the finding counts by area.** The complete verdict goes in your final message. At most 80 lines.

Spec (binding): `WO-2026-12-21-001-credit-to-debounce-expiry.md`. Step 0: `WO-2026-12-21-001-step0-report.md`. Base `276417e` (its `src/` equals `main` `9e7d6de`). Review `git diff 276417e 263a4dbb0d6e529d132ffbd96c58084ab25441e4 -- src tests`. HEAD may be later only by commits that add this dispatch file: confirm with `git diff 263a4dbb0d6e529d132ffbd96c58084ab25441e4 HEAD --stat`.

Reported by Copilot (`gpt-5.6-sol`, medium) and re-run by the controller: `src/` +6 net (cap +6, at the cap); host suite 132 pass, 1 fail (`thermal_coupling_structural_test.py`, caused by other WOs' source copies under `build-tmp/`; run from a clean copy under your scratch directory, or say so); local builds release 151404/1114/2264 and bench 152376/1114/2512 (baseline 151324 and 152296), no new warning; `nm` shows `handleIdleState`, `updateOccupancyState`, `processSleepWakeEvent` linked.

**Closed, do not raise:** why Dev-09's wakes run late and the breadcrumb-28 link (Step 0 addendum; a sleep-path question, out of scope); the deferred-save lost credit (backlog); constructed evasions of test tooling.

## Judge each (PASS / FAIL / NOT VERIFIED, `file:line`)
1. **The cap.** `closeAt = min(closeAt, now - (millis() - last)/1000 + debounce/1000)` on the trusted path only. Check: types and signedness (`uint32_t` elapsed, `time_t` width); wrap at 2^32; `last == 0`; `piece` and the `!timeValid` early return untouched; position relative to the boundary and boot-anchor caps; `start > closeAt` handling downstream (`effectiveStart`) when the cap lands before `start`.
2. **Never credits less than the real session.** Walk each caller: awake (`State_Modes.cpp` handleOccupancyMode then updateOccupancyState), sleep wake (`processSleepWakeEvent`: the expiry check runs before the new PIR wake stamps `lastOccupancyEvent`), idle, daily-cleanup (explicit boundary), the first close after a boot mid-session (`lastOccupancyEvent` re-armed to boot time by `debounceRemainingMs()`), a PIR edge consumed late after a stall, clock step between open and close. Any path where `last` is older than the real last motion, or where the debounce used differs from the predicate's (`occupancyDebounceMs()`)?
3. **Truncation.** Integer seconds: the exerciser's 270 s of pulses plus 300 s must credit 570 s; state the worst-case ± seconds and whether it can accumulate to leave GA criterion 4's 453-464 min (48 sessions).
4. **The changed existing expectations** in `tests/occupancy_report_by_mode_test.cpp` (credit now debounce, was debounce + 1 s): correct consequence of the cap, or a masked regression?
5. **Tests.** The new cases in `tests/untrusted_piece_c2_test.sh`: do they run the real `closeOccupancySessionSafely` extracted from the source, not a copy? Run your own mutants on scratch copies: remove the cap; `min`→`max`; drop `last != 0`; drop `timeValid`; drop `!piece`; `elapsed/1000` → `elapsed/100`; use signed elapsed; omit the debounce term. Each must fail a test; report the table.
6. **Linkage and build (§3 Stage 7 mandatory checks).** Production callers; symbols in a symbolised ELF (`nm`); one local release build with a fresh `BUILD_PATH_BASE`: no new warning.
7. **Docs.** Does any doc describing occupancy credit (`docs/counting/v50-parity-spec.md`, `docs/FIELD_MEANINGS_REFERENCE.md`) need a line? Report as a finding if so (the WO did not scope it).

Report the mutation table, the model and reasoning level actually run, and the interpreter line.
