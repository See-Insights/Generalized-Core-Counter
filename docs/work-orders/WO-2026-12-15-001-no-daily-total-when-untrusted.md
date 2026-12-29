# WO-2026-12-15-001: Don't report a daily total the device can't place on a day (v50.4 candidate)

**Author:** architect, 15 Dec 2026 · **Status:** APPROVED by Chip, 15 Dec 2026 (Stage 5) · **Release:** v50.4, if it lands before the GA soak · **Origin:** the count check (15 Dec): Dev-09 on 5092 reported `dailyoccupancy` 1438 on 453 reports, 28 Nov to 4 Dec.
**Base:** `main` at `4a7cce0` · **Branch:** `wo/2026-12-15-001-daily-total-untrusted`.
**Workflow:** `AI_DEVELOPMENT_WORKFLOW.md` §3 Stages 5–8; §4 (dispatch format, verdicts, at most two Codex rounds); §6 (WO contents).
**Agents (§5):**
- Step 0: **Claude Code**, read-only.
- Stage 6: **Copilot, standard model, medium reasoning.**
- Stage 7: **Codex, top model, high.** It touches occupancy reporting, the GA trust criterion.
- Claude Code resolves the model IDs at dispatch.

Citations re-opened at `4a7cce0` by the architect.

## Budget
- **`src/`: +4 net target, hard cap +8.** Above +8, stop and report. No new persisted field unless Step 0 shows there is no other way; that needs an architect ruling first.

## Plain goal
A report must never carry a `dailyoccupancy` the device can't put on the right day. Leaving it out is better than sending a wrong total that looks right. This is the same rule as #264's timestamp, applied to the daily total.

## Evidence (Claude Code, 15 Dec, read-only)
- Dev-09 lost cellular from 25 Nov 13:34Z. Trust lapsed about 24 h later (5092's 24 h carry).
- The daily boundary runs only on a trusted clock (`src/time/DailyBoundary.cpp:34`), so the total was never reset.
- Untrusted sessions are still credited by elapsed time (`src/state/State_Common.h:401`). The total climbed to 86331 s, and the next credit was rejected at the 86400 s cap (`src/state/State_Common.h:421`). 86331 s reports as **1438** min.
- 453 reports carried 1438. On 4 Dec, after reconnecting, the boundary ran and cleared it.
- 5003 behaves the same once its 7-day carry runs out (code unchanged). Trail02, with no carry, is exposed after 24 h.
- The field is written in one place: `PIRSensor::reportFields` (`src/sensors/PIRSensor.cpp:25-29`).

## Change
1. **While the clock is untrusted, leave `dailyoccupancy` out of the report.** `occupancy` (the current state) stays. The decision is made at the same point as the timestamp's (`src/cloud/ReportPublisher.cpp:66` and `:108`), or inside `reportFields`; Step 0 picks the simpler.
2. **The recovery report:** the first trusted report after a multi-day untrusted spell may be built *before* the overdue boundary clears the total (report first, then boundary). That one report must not carry the stale total either. Step 0 proposes the simplest condition from existing state, for example "a boundary is overdue by more than one close". Don't add a flag if existing state can answer it.
3. **Unchanged:** session crediting, the 86400 s cap, the boundary logic and its order, counting mode (`hourly`/`daily`, which follows the v50 parity spec), the timestamp rule, and the status ledger.

## Step 0 (Claude Code, read-only, before Stage 6; 10 lines or fewer)
1. **Webhook template:** how does `Ubidots-Sensor-Hook-v1` build its body? If it passes the JSON through, a missing field is simply absent. If it maps fields one by one, a missing `dailyoccupancy` may post an empty value. Which is it, and is a missing field safe?
2. **Recovery report:** at the 4 Dec recovery, which reports were built trusted before the boundary ran, and what did they carry? Propose the condition for change item 2 from existing state (file:line), or say a persisted flag is unavoidable.
3. **Normal close:** confirm the normal close report (boundary due today, clock trusted all day) still carries its total under the proposed condition. This is the report the dashboards rely on.
4. **Same-day blips:** a short untrusted spell that doesn't cross a close. Does the proposed rule drop the rest of that day's total, or keep it? Either is acceptable; say which.

## Tests (host)
- Untrusted: `dailyoccupancy` absent, `occupancy` present, JSON valid.
- Trusted, normal day: unchanged, including the close report.
- Recovery after a missed boundary: the report built before the boundary has no `dailyoccupancy`. The first report after the boundary has a fresh total.
- Mutation: removing the trust check fails a test.
- Full suite green; no new Device OS build warnings.

## Bench
After the Dev-14/Dev-09 count soak ends (Fri 18 Dec). A CI bench image from this branch with `kMaxCarryAgeSec` 3600, as for #264, and the exerciser running:
- Fresh sync, then antenna off for about 2 h. Reports built after the carry expires have no `timestamp` and no `dailyoccupancy`. The archive and the Particle webhook log show 201s.
- One run with the antenna off **across Dev-14's close** and back on after it. The recovery report has no stale total. After the boundary, `dailyoccupancy` restarts from 0 and, on the next stable day, lands within criterion 4's 453–464 min.

## Expected telemetry
During a long outage, Ubidots shows gaps in `dailyoccupancy` instead of a wrong total. Dashboards (which use only `dailyoccupancy`) show those days as missing, not as 24 h of occupancy.

## Non-goals
Recovering the counts from untrusted time; an elapsed-time reset (the device can't place the local-day boundary without a clock); counting mode; changing the carry.

## Rollback
Revert the PR. Reports carry `dailyoccupancy` always, as in 5003.

## Amendment 1 (architect, 16 Dec 2026, after Step 0): overrides the body where they differ
1. **Webhook empty value.** No separate Ubidots test. The hook (`Ubidots-Sensor-Hook-v1`, Particle integration 698c7f8d0fc4503f57428c3e) maps `"dailyoccupancy": "{{dailyoccupancy}}"`, so an absent field most likely posts `""`. The bench checks the empty-value behaviour in the Particle webhook log (per-variable response; the hook's response template reads only `occupancy.0.status_code` and will not show it) and in Dev-14's Ubidots `dailyoccupancy` series. A template fix, if needed, is a separate Particle integration change by Chip, not part of this WO.
2. **Condition (replaces Change item 2's "Step 0 picks").** `dailyoccupancy` is omitted when the clock is untrusted, **or** when the boundary is due and `lastDailyCleanup + 90000 < boundary` (more than one close missed; 90000 s = 25 h so a DST fall-back day does not trip it). The decision is made in `PIRSensor::reportFields` (`src/sensors/PIRSensor.cpp`), from `Clock::isTrusted()`, `DailyBoundary::check(Time.now())` and `SystemConfig::get_lastDailyCleanup()`. No new persisted field, no change to the sensor interface. A fresh or factory-reset device (`lastDailyCleanup` 0) omits the total on its first close report; accepted (the total is 0).
3. **Step 0 evidence behind it:** `WO-2026-12-15-001-step0-report.md` (the 4 Dec 06:08:15Z recovery: one report built trusted before the boundary ran, `totalMin=1438`, `boundary - lastDailyCleanup` = 691198 s; normal close margin 86400 - delay, 90000 - delay on a 25 h day; same-day blip keeps the total).
4. **Tests:** update `tests/report_payload_golden_test.sh` (and `tests/fixtures/report_payload_golden.txt` if needed), `tests/report_payload_fields_test.py`, `tests/occupancy_report_by_mode_test.cpp`.

## Amendment 2 (architect, round 1 rulings, 19 Dec 2026): overrides Amendment 1 and the body where they differ
Source: `WO-2026-12-15-001-stage7-r1-verdict.md` (NOT VERIFIED at `d842cce`).
1. **(M) Trust signal.** In `PIRSensor::reportFields`, `DailyBoundary::check()`'s result is the only trust signal. Send `dailyoccupancy` only if `boundary != 0` **and not** (`due` and `lastDailyCleanup + 90000 < boundary`). Remove the separate `Clock::isTrusted()` call. If `boundary` can be 0 on a trusted clock, stop and report. Add Codex's transition regression test (`check()` sees an untrusted clock, sync completes, the stale total must not be emitted).
2. **(L1) Cache refresh.** Resolved by removing the `Clock::isTrusted()` call from `reportFields`. No exception to accept.
3. **(L2) Docs.** No `docs/reference/alert-codes.md` change. Add a row to the deviation register in `docs/counting/v50-parity-spec.md`: "`dailyoccupancy`, clock untrusted or more than one close missed: v50 sends it regardless (Dev-09 sent 1438 for five days); GCC omits it. Deviation, Chip, 15 Dec 2026." Done in this commit set.
4. **`release_title.sh`.** The round 1 skip is accepted. Claude Code runs it before Stage 8.
5. **Process.** Fix round: Copilot (standard, medium), §3 Stage 6, `src/` hard cap +8 from base `f240439`. Then Stage 7 round 2 to Codex (top, high), the final round per §4.
