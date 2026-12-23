# WO-2026-12-21-001: Credit a session up to its debounce expiry, not to when the device notices (v50.4 candidate)

**Author:** architect, 21 Dec 2026 · **Status:** APPROVED by Chip, 21 Dec 2026 (Stage 5) · **Release:** v50.4, with WO-2026-12-15-001 · **Origin:** the Dev-09 count check (19–21 Dec): closes of 465 and 469 min against 453–464.
**Base:** `main` at `9e7d6de` · **Branch:** `wo/2026-12-21-001-credit-to-debounce-expiry`.
**Workflow:** `AI_DEVELOPMENT_WORKFLOW.md` §3 Stages 5–8; §4 (dispatch format, verdicts, at most two Codex rounds); §6 (WO contents).
**Agents (§5):**
- Step 0: **Claude Code**, read-only.
- Stage 6: **Copilot, standard model, medium reasoning.**
- Stage 7: **Codex, top model, high.** It changes how occupancy is credited (GA criterion 4).
- Claude Code resolves the model IDs at dispatch.

Citations re-opened by the architect at `4a7cce0` (`src/` is unchanged at `9e7d6de`).

## Budget
- **`src/`: +3 net target, hard cap +6.** Above +6, stop and report.

## Plain goal
A session is over when the debounce runs out after the last motion. Credit it up to that moment, not up to whenever the device happens to wake and notice. Then the daily total depends only on the motion, not on how quickly the unit wakes.

## Evidence (Claude Code, 21 Dec, read-only)
- Dev-09 on 5003 ran the 300 s debounce throughout (boot logs). Dev-14, same firmware, stayed in range.
- From 16–17 Dec Dev-09's timer wakes, which end a session, ran late: 305–340 s against 305 s before. Sessions grew by 10–30 s each, and 48 sessions a day gave the +8 to +13 min.
- The late wakes line up with Dev-09's watchdog resets rising (89 → 114). Their cause is not known and is out of scope here.
- Mechanism: `closeOccupancySessionSafely()` defaults `closeAt` to `Time.now()` (`src/state/State_Common.h:355`). The `modes`, `sleep` and `idle` callers (`State_Modes.cpp:127`, `:151`; `State_Idle.cpp:52`) use that default, so a late wake is credited as occupied time.
- The untrusted-piece path already credits only up to the debounce expiry (`State_Common.h:399`). The daily cleanup passes the close boundary (`State_Report.cpp:55`).

## Change
1. In `closeOccupancySessionSafely()`, cap `closeAt` at the debounce expiry: the last occupancy event plus the debounce, converted to an epoch from `millis()`. One `std::min`, next to the existing caps (`State_Common.h:377-390`).
2. **Unchanged:** the daily-cleanup boundary cap, the boot-anchor cap, the untrusted-piece path, the 86400 s cap, the debounce value, counting mode.

## Step 0 (Claude Code, read-only, before Stage 6; 8 lines or fewer)
1. Is `CurrentReadings::get_lastOccupancyEvent()` the `millis()` of the last PIR edge in every path that reaches the three default callers? Any case where it is 0 or stale (just after boot, after a reset)? File:line.
2. Does capping at the debounce expiry ever credit less than the real session (for example a PIR edge arriving while the device is asleep and only seen at wake)? If so, which value should anchor the cap?
3. `millis()` wrap: confirm the existing wrap-safe pattern (`State_Common.h:340-342`) covers the conversion.

## Tests (host)
- A session whose close runs 35 s late credits the same as one closed on time.
- A close before the debounce expiry is unchanged (it can't be credited past `now`).
- The boot-anchor and daily-cleanup caps still win when they are earlier.
- Mutation: removing the new cap fails a test.
- Full suite green; no new Device OS build warnings.

## Bench
With WO-2026-12-15-001's bench on Dev-14 and Dev-09 after 24 Dec: on undisturbed days (late delivery doesn't count as disturbance) both units' closes land in 453–464 min. Dev-09's long tail (sessions over 600 s) disappears from the `Occ:` credits.

## Non-goals
Why Dev-09's wakes run late (a sleep-path question; it may belong with the breadcrumb-28 investigation). The deferred-save lost credit (backlog, persistence).

## Rollback
Revert the PR. Sessions are credited to the wake time again.

## Amendment 1 (Chip, 22 Dec 2026, after Stage 7 round 1 on `263a4db`: NOT VERIFIED; recorded by Claude Code; it overrides the body where they differ)
Round 1 finding (Medium, src): a PIR edge pending when the idle or sleep path closes (the close runs before the edge is consumed and opens the next session) makes the cap credit less than baseline (564 s against 599 s in Codex's replay).
1. **Cap only when no PIR edge is pending at close.** With an edge pending, keep today's `closeAt`. The no-under-credit claim is stated **on a stable clock** (a trusted step of the wall clock between open and close is an existing limitation). If the pending signal cannot be read cleanly at both close sites, stop and report.
2. **Add Codex's 2^31 wrap check** (`last` and `millis()` straddling 2^31 so a signed subtraction fails; run under UBSan) to the host test.
3. **Add the `Occ: session/total` line to `docs/FIELD_MEANINGS_REFERENCE.md`:** the credit runs to the debounce expiry, not to the log time, and the earlier caps (boundary, boot anchor) still win.
4. Keep Codex's added guard scope checks (`timeValid`, `!piece`). Fix round by Copilot (standard, medium); `src/` hard cap +6; then Stage 7 round 2 (final) by Codex (top, high).

**Read-site finding (Claude Code, 22 Dec, before dispatch): item 1 is not a clean read at both sites; stopped for the architect.** `PIRSensor::_motionDetected` is a private static (`PIRSensor.h:190`) with no accessor, no `ISensor` or `SensorManager` query exists, and the awake path clears it in `loop()` before the close. At the sleep site the pending edge is the `pirWake` argument of `processSleepWakeEvent` (`State_Modes.cpp:145`); the code there says the ISR flag may not survive ULTRA_LOW_POWER sleep (`:164-166`), so the flag is not a reliable signal at that site. The idle site (`State_Idle.cpp:52`) has only the flag. Two different signals, and `closeOccupancySessionSafely()` (default `closeAt` parameter) has no way to receive either today.

## Amendment 2 (architect, 22 Dec 2026; recorded by Claude Code; replaces Amendment 1 item 1, items 2-4 stand)
**Option (c): accept the limitation.** The Stage 6 cap (`263a4db`) is kept unchanged: no `edgePending` parameter, no accessor, **no `src/` change in this round** (`src/` stays at +6 net against `276417e`, the hard cap).
- **Documented limitation (stable clock):** the cap credits a session to its debounce expiry. When a PIR edge arrives during a stall and is consumed only after the idle or sleep path has closed the expiring session, that edge opens the next session instead of extending the old one, and the stretch up to the stall length can go uncredited (Codex's replay: 564 s against 599 s). Bounded by the stall, rare, and the same split exists in baseline (baseline credited the stall as occupied time). The no-under-credit claim holds on a stable clock and with no edge pending at close.
- **Fix round (Copilot, standard, medium):** Amendment 1 items 2 (2^31 wrap check under UBSan), 3 (the `Occ: session/total` line) and 4 (guard scope checks), plus the limitation as a line beside the `Occ: session/total` line in `docs/FIELD_MEANINGS_REFERENCE.md`.
- **Stage 7 round 2 (final, Codex, top, high):** also confirm that the documented limitation matches the code.
