# WO-2026-12-09-001: Put the trust and openness fields first in the TimeDiag log line (RC2)

**Author:** architect, 9 Dec 2026 · **Status:** APPROVED by Chip, 9 Dec 2026 (Stage 5; reorder only, Step 0 first) · **Release:** v50.3 (RC2) · **Origin:** WO-2026-12-07-001 Step 0 item 5 (the line is cut at 160 characters).
**Base:** `main` at `64499d7` · **Branch:** `wo/2026-12-09-001-timediag-order`.
**Workflow:** `AI_DEVELOPMENT_WORKFLOW.md` §3 Stages 5–8; §4 (dispatch format, verdicts, one Codex round); §6 (WO contents).
**Agents (§5):**
- Step 0: **Claude Code**, read-only.
- Stage 6: **Copilot, standard model, low reasoning.** A reorder of one format string and its arguments.
- Stage 7: **Codex, standard model, medium.** One round: check that the format specifiers match their arguments and that no consumer breaks.
- Claude Code resolves the model IDs at dispatch.

## Budget
- **`src/`: 0 net target, hard cap +2.** It's a reorder, not an addition.

## Plain goal
The `TimeDiag` line is the only serial evidence of the night-sleep decision, and its two most useful fields never print. Device OS cuts every log line at 160 characters (`LOG_MAX_STRING_LENGTH`, Device OS 6.6.0 `services/inc/logging.h:236`). With the default time zone, `trusted=` starts at character 152 and `openness=` at 162 (Step 0 report, 8 Dec). Move the decision fields to the front, so a cut only ever loses the static configuration at the end.

## Change
1. **`src/time/ClockDiagnostics.cpp:56–78`:** reorder the `Log.info("TimeDiag: …")` format string and its arguments to:
   `TimeDiag: trusted=%d openness=%d isOpen=%d syncAgeMs=%lu lastSyncEpoch=%ld open=%d close=%d valid=%d epoch=%lu utc=… local=… tz=%s`
   The same fields, the same specifiers and values; only the order changes. The time-zone string (about 35 characters with the default rule) goes last, since it's the field that matters least if cut.
2. **Unchanged:** every value, when and where `logTimeDiag()` is called, and the log level.

## Step 0 (Claude Code, read-only, before Stage 6; 8 lines or fewer)
1. **Consumers:** list every reader of `TimeDiag:` lines: host tests (`tests/idle_timediag_on_change_test.sh`, `tests/sleep_plan_equivalence_test.sh`, `tests/clock_resync_wiring_test.py` and any others), `tools/`, and the fleet-ops serial or archive parsers (read-only, from the fleet-ops repo). Does any of them depend on the **position** of a field, rather than its `key=` name? If one does, name it, and say whether it changes in this WO or as a fleet-ops follow-up.
2. **Length check:** with the default time zone and a worst-case epoch and `syncAgeMs`, at which character does `trusted=`, `openness=` and `lastSyncEpoch=` each start in the new order? All three must be under 160.

## Tests (host)
- Update any test that checks the `TimeDiag` string literally. Add a check that `trusted=` and `openness=` appear before `tz=` in the format string.
- The full suite stays green. A Device OS build with no new warnings (`-Wformat` included).

## Bench
None: there's no behaviour change. The next bench image that includes `main` shows it. Grading: any `TimeDiag` line in serial shows `trusted=` and `openness=`.

## Non-goals
Raising the log length; splitting the line into two; changing any value or log level.

## Rollback
Revert the PR.
