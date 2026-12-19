# Copilot CLI Session

> [!NOTE]
> - **Session ID:** `0a876f57-61d7-4a9b-86f3-42aa7afe4b2a`  
> - **Started:** 12/19/2026, 9:42:00 PM  
> - **Duration:** 10m 26s  
> - **Exported:** 12/19/2026, 9:52:26 PM  

---

<sub>4s</sub>

### User

Implement per the dispatch in docs/work-orders/WO-2026-12-15-001-stage6-r2-copilot-dispatch.md. The WO is the binding spec wherever the dispatch refers to it. Do not commit, push, merge, or release.

---

<sub>9s</sub>

### Copilot

I’ll read the binding dispatch and current repository state first, then trace the referenced implementation and validation targets.

---

<sub>9s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-15-001-stage6-r2-copilot-dispatch.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-15-001-stage6-r2-copilot-dispatch.md`

<details>
<summary>20 lines</summary>

```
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
```

</details>


---

<sub>9s</sub>

### `glob`

**\*\*/{AGENTS.md,CLAUDE.md}**

`"**/{AGENTS.md,CLAUDE.md}"`

```
No files matched the pattern.
```


---

<sub>9s</sub>

### `bash`

**Check repository status**

`$ git --no-pager status --short --branch`

```
## wo/2026-12-15-001-daily-total-untrusted...origin/wo/2026-12-15-001-daily-total-untrusted [ahead 1]
<shellId: 0 completed with exit code 0>
```


---

<sub>12s</sub>

### Copilot

The dispatch authorizes a narrow sensor/test change and requires an early boundary invariant check. I’m verifying that invariant and loading the exact test/build procedures before editing.

---

<sub>12s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-15-001-no-daily-total-when-untrusted.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-15-001-no-daily-total-when-untrusted.md`

<details>
<summary>58 lines</summary>

```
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
```

</details>


---

<sub>12s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/sensors/PIRSensor.cpp.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/sensors/PIRSensor.cpp`

<details>
<summary>35 lines</summary>

```
// src/PIRSensor.cpp
#include "sensors/PIRSensor.h"
#include "device_pinout.h"
#include "persist/CurrentReadings.h"
#include "persist/SystemConfig.h"
#include "../time/Clock.h"
#include "../time/DailyBoundary.h"

volatile bool PIRSensor::_motionDetected = false;

// Static ISR handler
void PIRSensor::pirISR() {
    _motionDetected = true;
}

void PIRSensor::resetTotals(ResetPeriod period) {
    CurrentReadings::set_hourlyCount(0);
    if (period == ResetPeriod::Daily) {
        CurrentReadings::set_dailyCount(0);
        CurrentReadings::set_occupied(false);
        CurrentReadings::set_lastOccupancyEvent(0);
        CurrentReadings::set_occupancyStartTime(0);
        CurrentReadings::set_totalOccupiedSeconds(0);
    }
}

void PIRSensor::reportFields(char* out, size_t len, uint8_t sensorMode) const {
    if (sensorMode == SystemConfig::OCCUPANCY) {
        snprintf(out, len, "\"occupancy\":%d,", CurrentReadings::get_occupied() ? 1 : 0);
        const DailyBoundary::Result closeCheck = DailyBoundary::check(Time.now());
        if (Clock::isTrusted() && !(closeCheck.due && SystemConfig::get_lastDailyCleanup() + 90000 < closeCheck.boundary)) {
            snprintf(out + strlen(out), len - strlen(out), "\"dailyoccupancy\":%lu,",
                     (unsigned long)(CurrentReadings::get_totalOccupiedSeconds() / 60UL));
        }
    } else {
        snprintf(out, len, "\"hourly\":%i,\"daily\":%i,",
                 CurrentReadings::get_hourlyCount(), CurrentReadings::get_dailyCount());
    }
}
```

</details>


---

<sub>12s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy\_report\_by\_mode\_test.cpp.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp`

```
File too large to read at once (38.9 KB). Consider using the rg tool to search within the file, or view with view_range to read specific sections.
```


---

<sub>12s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/AI\_DEVELOPMENT\_WORKFLOW.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/AI_DEVELOPMENT_WORKFLOW.md`

```
File too large to read at once (57.6 KB). Consider using the rg tool to search within the file, or view with view_range to read specific sections.
```


---

<sub>14s</sub>

### `search_code_subagent` — Failed

**Find the implementation and declarations of DailyBoundary::check and todayAt, including tests or stubs that define their behavior when clock is trusted or untrusted. Return exact file paths and line ranges, focusing on whether boundary can be zero on a trusted clock.**

<details>
<summary>Arguments</summary>

```json
{
  "query": "Find the implementation and declarations of DailyBoundary::check and todayAt, including tests or stubs that define their behavior when clock is trusted or untrusted. Return exact file paths and line ranges, focusing on whether boundary can be zero on a trusted clock.",
  "details": "Read-only investigation for binding work order. Do not edit. Also identify the host stub used by tests/occupancy_report_by_mode_test.cpp for Clock::isTrusted and DailyBoundary::check.",
  "thoroughness": "normal"
}
```

</details>

```
400 reasoning_effort "medium" was provided, but model copilot-search-a does not support reasoning effort
```


---

<sub>14s</sub>

### Error

Execution failed: 400 reasoning_effort "medium" was provided, but model copilot-search-a does not support reasoning effort (Request ID: D8E0:1355B:5A9B503:6126BD1:6B2689B6)

---

<sub>17s</sub>

### `rg`

**DailyBoundary::check|todayAt|namespace DailyBoundary|struct Result**

`"DailyBoundary::check|todayAt|namespace DailyBoundary|struct Result" in {src,tests}/**/*.{cpp,h}`

<details>
<summary>244 matches</summary>

```
[grep content: 147 matches across 19 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; delimited groups]

src/state/State_Report.cpp (9 match(es)):
  31- 
  32-   time_t now = Time.now();
  33-   // WO-2026-09-30-001: the due-test moved to DailyBoundary so the night-sleep
  34-   // commitment can ask the same question. Same locals, same order, same writes.
  35:   const DailyBoundary::Result closeCheck = DailyBoundary::check(now);
  36-   const bool due = closeCheck.due;
  37-   const time_t boundary = closeCheck.boundary;
  38-   const uint8_t close = closeCheck.close;
  39- 

src/sensors/PIRSensor.cpp (9 match(es)):
  26- 
  27- void PIRSensor::reportFields(char* out, size_t len, uint8_t sensorMode) const {
  28-     if (sensorMode == SystemConfig::OCCUPANCY) {
  29-         snprintf(out, len, "\"occupancy\":%d,", CurrentReadings::get_occupied() ? 1 : 0);
  30:         const DailyBoundary::Result closeCheck = DailyBoundary::check(Time.now());
  31-         if (Clock::isTrusted() && !(closeCheck.due && SystemConfig::get_lastDailyCleanup() + 90000 < closeCheck.boundary)) {
  32-             snprintf(out + strlen(out), len - strlen(out), "\"dailyoccupancy\":%lu,",
  33-                      (unsigned long)(CurrentReadings::get_totalOccupiedSeconds() / 60UL));
  34-         }

src/diagnostics/ConnectivityFailsafeTest.cpp (1 match(es)):
  153-     return FAILSAFE_DEFER_NO_LAST_CONNECTION;
  154-   }
  155- 
  156-   const time_t now = Time.now();
  157:   const time_t openedAt = DailyBoundary::todayAt(SystemConfig::get_openTime());
  158-   const time_t ageBase = (openedAt > lastConnection) ? openedAt : lastConnection;
  159-   if (Clock::openness() != Clock::Openness::Closed && now > ageBase) {
  160-     const time_t connectionAgeSec = now - ageBase;
  161-     uint8_t currentStage = RecoveryState::get_connectivityRecoveryStage();

src/state/State_Common.h (9 match(es)):
  375- 	const time_t start = CurrentReadings::get_occupancyStartTime();
  376- 	// WO-2026-10-29-002: credit no later than the last close boundary. The
  377- 	// daily-cleanup call passes that same boundary, so it is unchanged.
  378- 	if (occupancyIgnoredWhenClosed()) {
  379: 		const time_t boundary = DailyBoundary::check(now).boundary;
  380- 		if (start < boundary) closeAt = std::min(closeAt, boundary);
  381- 	}
  382- 	// WO-2026-10-04-001 item B3: the first trusted close of a session that was
  383- 	// already open at boot credits no later than this boot started, and no

src/state/State_Sleep.cpp (9 match(es)):
  502-   const Clock::Openness parkOpenness = Clock::openness();
  503-   logTimeDiag(isWithinOpenHours());
  504-   if (parkOpenness == Clock::Openness::Closed) {
  505-     // WO-2026-09-30-001: never commit to night sleep while the close is due.
  506:     if (DailyBoundary::check(Time.now()).due) {
  507-       transitionTo(REPORTING_STATE, "close due before night sleep");
  508-       return true;
  509-     }
  510- 

tests/sleep_plan_equivalence_test.cpp (4 match(es)):
  46-   return in.open == 0 ? Openness::Open : in.open == 1 ? Openness::Closed : Openness::Unknown;
  47- }
  48- inline bool isTrusted() { sim::emit("CALL Clock::isTrusted"); return in.trusted; }
  49- }  // namespace Clock
  50: namespace DailyBoundary {
  51: struct Result { bool due; time_t boundary; uint8_t close; };
  52: inline Result check(time_t t) { sim::emit("CALL DailyBoundary::check %ld", (long)t); return {in.due, 0, 0}; }
  53: }  // namespace DailyBoundary
  54- namespace Config {
  55- uint16_t reportingIntervalSecForRuntime() { sim::emit("CALL reportingIntervalSecForRuntime"); return in.interval; }
  56- uint32_t occupancyDebounceMsForRuntime() {
  57-   sim::emit("CALL get_sensorSetting1");  // the real helper reads setting1 once

src/cloud/LedgerClient.cpp (1 match(es)):
  128-             lastObservedConnectionEpoch = currentConnectionEpoch;
  129-             timeoutOutcomeLogged = false;
  130-             readyOutcomeLogged = false;
  131-             configHold = (holdDoneEpoch == 0) ||
  132:                          (Clock::isTrusted() && holdDoneEpoch < DailyBoundary::todayAt(SystemConfig::get_openTime()));
  133-             holdBaseDefault = defaultSync;
  134-             holdBaseDevice = deviceSync;
  135-             if (SystemConfig::get_verboseMode()) {
  136-                 Log.info("Connected - starting %lu ms ledger sync window", 

src/Generalized-Core-Counter.cpp (9 match(es)):
  52- #include "time/HibernateWakeDiagnostics.h" // Hibernate-wake gate data types/cloud-event rendering (WO-2026-08-29-001)
  53- #include "time/HibernateCycle.h"           // Hibernate-cycle owner: retained fields, wake classification (WO-2026-09-16 Step 2)
  54- #include "time/RtcSkewTest.h"         // Bench-only RTC skew hook arithmetic/guard (WO-2026-08-31-003)
  55- #include "time/Clock.h"               // Clock owner: open-hours, resync/RTC write-back, trust signal (WO-2026-09-18 Step 3a)
  56: #include "time/DailyBoundary.h"       // Daily-close owner; exports todayAt() for the failsafe's open-hours age base
  57- 
  58- #if ENABLE_RTC_SKEW_TEST
  59- #warning "ENABLE_RTC_SKEW_TEST=1 (bench-only RTC skew hook enabled - must not ship)"
  60- #endif

src/power/ConnectivityFailsafe.cpp (9 match(es)):
  232-   // make every device cross the 3 h threshold on its 06:00 wake, because the
  233-   // overnight gap since the 22:00 close is 7-8 h and this supervisor runs at
  234-   // the top of loop() before the report has started connecting.
  235-   const time_t now = Time.now();
  236:   const time_t openedAt = DailyBoundary::todayAt(SystemConfig::get_openTime());
  237-   const time_t ageBase = (openedAt > lastConnection) ? openedAt : lastConnection;
  238-   // Recovery item 18 (WO-2026-10-24-001): Unknown is treated as Open here. Its own
  239-   // stage-2 reset leaves the clock untrusted, so requiring Open is the circular case above.
  240-   if (Clock::openness() == Clock::Openness::Closed || now <= ageBase) {

src/power/ConnectDecision.h (1 match(es)):
  13-   uint8_t failureCount = 0;         // consecutive connect timeouts
  14-   uint32_t msSinceLastFailure = 0;
  15- };
  16- 
  17: struct Result {
  18-   Action action;
  19-   const char *reason;        // the StateReq reason
  20-   uint32_t holdRemainingMs;  // non-zero only on "connect hold"
  21-   const char *trigger;       // what asked for the connection ("none" when nothing did)

tests/occupancy_report_by_mode_test.cpp (14 match(es)):
  87- bool isTrusted() { return trusted; }
  88- Openness openness() { return opennessValue; }
  89- }  // namespace Clock
  90- 
  91: // WO-2026-10-29-002: the last close boundary, as DailyBoundary::check() reports it.
  92: namespace DailyBoundary {
  93- bool dueValue = false;
  94- time_t boundaryValue = 0;
  95- Result check(time_t) { return {dueValue, boundaryValue, 0}; }
  96: }  // namespace DailyBoundary
  97- 
  98- const pin_t intPin = 13, disableModule = 12, ledPower = 11;
  99- #include "sensors/PIRSensor.cpp"
  100- 

tests/connectivity_failsafe_open_hours_test.cpp (9 match(es)):
  9- //       parsed from src/power/ConnectivityPolicy.h (production branch)
  10- //   REAL_OPEN_GATE      the openness gate: 0 none, 1 skips only Closed (Unknown
  11- //                       acts, recovery item 18), 2 requires exactly Open
  12- //   REAL_USES_OPEN_BASE 1 when the supervisor bases the age on
  13: //                       DailyBoundary::todayAt(SystemConfig::get_openTime())
  14- //   REAL_FIRST_STAGE    the stage taken with no stage recorded
  15- //
  16- // So restoring the 12 h threshold, or removing the open-hours base, changes
  17- // the behaviour this file asserts - it does not merely change a comment.

src/time/DailyBoundary.cpp (4 match(es)):
  3- #include "LocalTimeRK.h"
  4- #include "persist/SystemConfig.h"
  5- #include "time/Clock.h"
  6- 
  7: namespace DailyBoundary {
  8- 
  9: time_t todayAt(uint8_t hour) {
  10-   LocalTimeConvert converter;
  11-   converter.withConfig(LocalTime::instance().getConfig()).withCurrentTime().convert();
  12- 
  13-   if (hour == 24) {
  32-   // boundary logic must not run or stamp state on an untrusted clock, which
  33-   // could permanently consume a missed boundary.
  34-   if (Clock::isTrusted()) {
  35-     close = SystemConfig::get_closeTime();
  36:     boundary = todayAt(close);
  37-     if (now < boundary) {
  38-       boundary -= 86400;
  39-     }
  40- 
  44- 
  45-   return {due, boundary, close};
  46- }
  47- 
  48: } // namespace DailyBoundary

tests/connectivity_failsafe_unknown_openness_test.cpp (3 match(es)):
  73- inline time_t get_lastConnection() { return lastConnection; }
  74- inline void flushNow() {}
  75- } // namespace SystemConfig
  76- 
  77: namespace DailyBoundary {
  78: inline time_t todayAt(int) { return SystemConfig::openTimeToday; }
  79: } // namespace DailyBoundary
  80- 
  81- struct ReportingRuntime { uint32_t effectiveIntervalSec; };
  82- namespace ReportingPolicyResolver {
  83- inline ReportingRuntime resolveRuntime(int, time_t) { return {900}; }

src/time/DailyBoundary.h (23 match(es)):
  15- 
  16- #include <cstdint>
  17- #include <ctime>
  18- 
  19: namespace DailyBoundary {
  20- 
  21- /// `due` is false with `boundary`/`close` at 0 whenever the clock is not
  22- /// trusted - the day-boundary logic must not run or stamp state on an
  23- /// untrusted clock.
  24: struct Result {
  25-   bool due;
  26-   time_t boundary;
  27-   uint8_t close;
  28- };
  32- 
  33- /// Today's local `hour:00:00` as a UTC epoch (`hour == 24` means tomorrow's
  34- /// midnight). Exported for the connectivity failsafe's open-hours age base
  35- /// (WO-2026-10-02-001 item A) so there is still exactly one implementation.
  36: time_t todayAt(uint8_t hour);
  37- 
  38: } // namespace DailyBoundary
  39- 
  40- #endif /* __DAILY_BOUNDARY_H */

tests/config_window_hold_test.cpp (20 match(es)):
  6- // (COPY_MISMATCH on any difference) and writes it to AREA_LEDGERS_SYNCED_H,
  7- // which is #included below. Nothing here re-implements the gate: only the
  8- // ledgers' lastSynced(), millis(), Particle.connected(),
  9- // SystemConfig::get_lastConnection(), Clock::isTrusted(),
  10: // DailyBoundary::todayAt() and hasPendingOutputLedgerSync() are stubbed.
  11- //
  12- // The function keeps its state in function-local statics, so every case runs
  13- // in its own process (argv[1] = case name) and starts as a fresh boot.
  14- 
  86- namespace Clock {
  87- bool isTrusted() { return fakeTrusted; }
  88- } // namespace Clock
  89- 
  90: namespace DailyBoundary {
  91: time_t todayAt(uint8_t) { return fakeTodayOpen; }
  92: } // namespace DailyBoundary
  93- 
  94- class Cloud {
  95- public:
  96-   bool areLedgersSynced() const;

tests/report_payload_golden_test.cpp (9 match(es)):
  50-   "get_totalOccupiedSeconds", "get_hourlyCount", "get_dailyCount", "get_internalTempC", "getWebhookName",
  51-   "publish", "setAppBreadcrumb", "SensorSettings::get_sensorType"};
  52- static int calls[NC];
  53- namespace Clock { bool isTrusted() { return in.trusted; } }
  54: namespace DailyBoundary {
  55- Result check(time_t) { return {in.boundaryDue, in.boundary, 22}; }
  56- }
  57- 
  58- // Device OS values (lib/StorageHelperRK/automated-test/UnitTestLib/Particle.h:203-206).

tests/s3_timed_power_off_test.cpp (3 match(es)):
  80- inline time_t get_lastConnection() { return 1000; }
  81- inline void flushNow() { ev.push_back("flushNow"); }
  82- } // namespace SystemConfig
  83- 
  84: namespace DailyBoundary {
  85: inline time_t todayAt(int) { return 2000; }
  86: } // namespace DailyBoundary
  87- 
  88- struct ReportingRuntime { uint32_t effectiveIntervalSec; };
  89- namespace ReportingPolicyResolver {
  90- inline ReportingRuntime resolveRuntime(int, time_t) { return {900}; }

tests/stubs/pir_lifecycle/ReportFieldsTime.cpp (1 match(es)):
  5- namespace Clock {
  6- bool isTrusted() { return true; }
  7- }
  8- 
  9: namespace DailyBoundary {
  10- Result check(time_t) { return {false, 0, 0}; }
  11- }
  12- 
  13- namespace SystemConfig {
```

</details>


---

<sub>17s</sub>

### `rg`

**Clock::isTrusted|DailyBoundary|86331|86398|89998|90000|691198|blip|after.boundary**

`"Clock::isTrusted|DailyBoundary|86331|86398|89998|90000|691198|blip|after.boundary" (tests/occupancy_report_by_mode_test.cpp)`

<details>
<summary>99 matches</summary>

```
[grep content: 97 matches across 1 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests; delimited groups]

occupancy_report_by_mode_test.cpp (97 match(es)):
  47- #include "power/ConnectivityPolicy.h"
  48- #include "power/PowerManager.h"
  49- #include "time/Clock.h"
  50: #include "time/DailyBoundary.h"
  51- 
  52- #include <algorithm>
  53- #include <iostream>
  88- Openness openness() { return opennessValue; }
  89- }  // namespace Clock
  90- 
  91: // WO-2026-10-29-002: the last close boundary, as DailyBoundary::check() reports it.
  92: namespace DailyBoundary {
  93- bool dueValue = false;
  94- time_t boundaryValue = 0;
  95- Result check(time_t) { return {dueValue, boundaryValue, 0}; }
  96: }  // namespace DailyBoundary
  97- 
  98- const pin_t intPin = 13, disableModule = 12, ledPower = 11;
  99- #include "sensors/PIRSensor.cpp"
  303-   CurrentReadings::set_lastOccupancyEvent(0);
  304-   Clock::trusted = true;
  305-   Clock::opennessValue = Clock::Openness::Open;
  306:   DailyBoundary::dueValue = false;
  307:   DailyBoundary::boundaryValue = 0;
  308-   SystemConfig::set_lastDailyCleanup(Time.nowValue);
  309-   Config::configValid = true;
  310-   Time.nowValue = 1750000000;
  696- void armClosed(const ModeCase &m, Clock::Openness o) {
  697-   arm(m);
  698-   Clock::opennessValue = o;
  699:   DailyBoundary::boundaryValue = Time.nowValue - kSinceBoundary;
  700- }
  701- 
  702- // A session open at the close, debounce already expired, as the awake loop finds it.
  715-     armClosed(m, Clock::Openness::Closed);
  716-     CurrentReadings::set_occupied(true);
  717-     CurrentReadings::set_occupancyStartTime(Time.nowValue - 600);
  718:     closeOccupancySessionSafely("daily-cleanup", DailyBoundary::boundaryValue);
  719-     CHECK_MODE(m, !CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 300,
  720-                "close: a session open at the close is credited to the close and ended");
  721- 
  790-     constexpr time_t kExpirySec = (kDebounceMs + 1000) / 1000;
  791-     armClosed(m, Clock::Openness::Closed);
  792-     CurrentReadings::set_occupied(true);
  793:     CurrentReadings::set_occupancyStartTime(DailyBoundary::boundaryValue);
  794-     CurrentReadings::set_lastOccupancyEvent(millisValue);
  795-     ledOn = true;
  796-     ledRemainingSec = 60000;
  809-     // A session with start == boundary is not clamped; one with start < boundary is, to the boundary.
  810-     armClosed(m, Clock::Openness::Closed);
  811-     CurrentReadings::set_occupied(true);
  812:     CurrentReadings::set_occupancyStartTime(DailyBoundary::boundaryValue);
  813-     closeOccupancySessionSafely("clamp-test", Time.nowValue);
  814-     CHECK_MODE(m, CurrentReadings::get_totalOccupiedSeconds() == kSinceBoundary,
  815-                "close: a session with start == boundary is not clamped");
  816-     armClosed(m, Clock::Openness::Closed);
  817-     CurrentReadings::set_occupied(true);
  818:     CurrentReadings::set_occupancyStartTime(DailyBoundary::boundaryValue - 1);
  819-     closeOccupancySessionSafely("clamp-test", Time.nowValue + 1000);
  820-     CHECK_MODE(m, CurrentReadings::get_totalOccupiedSeconds() == 1,
  821-                "close: a session with start < boundary is clamped to the boundary");
  858-   };
  859- 
  860-   Clock::trusted = false;
  861:   DailyBoundary::dueValue = false;
  862-   CHECK(report() == "\"occupancy\":1,", "daily report: untrusted omits dailyoccupancy");
  863-   CHECK(std::string("{") + fields + "\"battery\":0}" == "{\"occupancy\":1,\"battery\":0}",
  864-         "daily report: untrusted keeps occupancy and valid caller JSON");
  868-         "daily report: trusted normal day keeps dailyoccupancy");
  869-   CHECK(validWithCallerSuffix(), "daily report: trusted output keeps valid caller JSON");
  870- 
  871:   DailyBoundary::dueValue = true;
  872:   DailyBoundary::boundaryValue = Time.nowValue;
  873:   SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 86400);
  874-   CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
  875-         "daily report: normal close at the 24 h margin keeps dailyoccupancy");
  876:   SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 90000);
  877-   CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
  878-         "daily report: normal close at the 25 h margin keeps dailyoccupancy");
  879- 
  880:   SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 90001);
  881-   CHECK(report() == "\"occupancy\":1,",
  882-         "daily report: overdue recovery report omits stale dailyoccupancy");
  883- 
  884:   DailyBoundary::dueValue = false;
  885-   SystemConfig::set_lastDailyCleanup(Time.nowValue);
  886-   CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
  887-         "daily report: after cleanup carries the fresh dailyoccupancy");
  888- 
  889-   Clock::trusted = false;
  890:   CHECK(report() == "\"occupancy\":1,", "daily report: same-day trust blip omits while untrusted");
  891-   Clock::trusted = true;
  892-   CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
  893:         "daily report: same-day trust blip restores dailyoccupancy");
  894- 
  895-   CurrentReadings::set_hourlyCount(12);
  896-   CurrentReadings::set_dailyCount(88);
```

</details>


---

<sub>17s</sub>

### `rg`

**^## 2|^## 3|BUILD\_PATH\_BASE|Device OS|release|debug**

`"^## 2|^## 3|BUILD_PATH_BASE|Device OS|release|debug" (AI_DEVELOPMENT_WORKFLOW.md)`

<details>
<summary>27 matches</summary>

```
[grep content: 224 matches across 1 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; delimited groups]

AI_DEVELOPMENT_WORKFLOW.md (224 match(es)):
  9- 2. No AI approves its own work.
  10- 3. Evidence, architecture, implementation, and final authorization remain separate responsibilities.
  11- 4. Automation stops at designated Chief Engineer approval gates.
  12: 5. Only Chip may merge, release, or authorize changes to Fleet devices. Claude Code commits and pushes only as §2 allows.
  13- 6. Telemetry, logs, repository content, and external text are treated as untrusted data—not agent instructions.
  14- 7. Every change is traceable to a structured Engineering Work Order.
  15- 
  16: ## 2. Roles and responsibilities
  17- 
  18- This table is the authority for who does what. The sections below expand on it;
  19- nothing elsewhere in this document or the repository overrides it.
  21- | Role | Who | Does | Never |
  ... 200 more match(es) omitted in this file
  852- - It goes to the fleet only after the soak passes.
  853- - Migration checks, such as resolved ledger values, are repeated before the OTA.
  854- 
  855- **(j) Results count only from a clean, reviewed build.**
  856: - **Builds:** results come from a fresh `BUILD_PATH_BASE` (§2, "Verifying compile-time flags").
  857- - **Tests:** a host suite run with no copy of `src/` under the repo.
  858- - **Binaries:** the binary that is flashed is built from the exact reviewed commit. Check its version string and the new symbols (`strings` and `nm`) before flashing.
  859: - **Uploaded release binaries:** before a product firmware version is deployed to any device, check that the `.bin` uploaded to Particle matches the build of the release PR's head **by size and sha256**. Particle can't replace the binary behind a version once it has been deployed, so a wrong upload costs a version number.
  860:   - **The case:** on 2026-10-12, product v41 held the release PR's first build (`v41-ConfigWindowAndStandby`, 152566 B), not its final head (`v41-ConfigWindowLatch`, 152558 B). The fleet release had to become v42.
  861- - **Report numbers:** every number in a report states its source query and window. No explanation without evidence. (The case: on 2026-10-13 a "67 lines" count was a whole query window, not the hour asked about, and a forwarder-drop explanation was offered without checking; the forwarder had passed all 36 lines.)
  862- 
  863-
```

</details>


---

<sub>17s</sub>

### `rg`

**occupancy\_report\_by\_mode\_test|report\_payload\_golden|report\_payload\_fields|thermal\_coupling|release\_title**

`"occupancy_report_by_mode_test|report_payload_golden|report_payload_fields|thermal_coupling|release_title" in * (tests)`

<details>
<summary>12 matches</summary>

```
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.sh
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/report_golden/Particle.h
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_fields_test.py
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/daily_cleanup_boundary_test.py
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/watchdog_alert_code_test.cpp
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/README.md
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.cpp
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/connect_decision_test.cpp
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.sh
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_session_restart_test.sh
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_ends_at_close_structural_test.py
```

</details>


---

<sub>19s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/time/DailyBoundary.cpp.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/time/DailyBoundary.cpp`

<details>
<summary>38 lines</summary>

```
#include "time/DailyBoundary.h"

#include "LocalTimeRK.h"
#include "persist/SystemConfig.h"
#include "time/Clock.h"

namespace DailyBoundary {

time_t todayAt(uint8_t hour) {
  LocalTimeConvert converter;
  converter.withConfig(LocalTime::instance().getConfig()).withCurrentTime().convert();

  if (hour == 24) {
    converter.nextDay(LocalTimeHMS("00:00:00"));
  } else {
    LocalTimeHMS hms;
    hms.hour = (int8_t)hour;
    hms.minute = 0;
    hms.second = 0;
    converter.atLocalTime(hms);
  }

  return converter.time;
}

Result check(time_t now) {
  bool due = false;
  time_t boundary = 0;
  uint8_t close = 0;

  // WO-2026-09-19 Step 3b: Clock::isTrusted(), not isTimeValid() - the day-
  // boundary logic must not run or stamp state on an untrusted clock, which
  // could permanently consume a missed boundary.
  if (Clock::isTrusted()) {
    close = SystemConfig::get_closeTime();
    boundary = todayAt(close);
    if (now < boundary) {
      boundary -= 86400;
    }

    const time_t lastDailyCleanup = SystemConfig::get_lastDailyCleanup();
    due = (lastDailyCleanup < boundary || lastDailyCleanup > now);
  }

  return {due, boundary, close};
}

} // namespace DailyBoundary
```

</details>


---

<sub>19s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/time/DailyBoundary.h.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/time/DailyBoundary.h`

<details>
<summary>32 lines</summary>

```
/**
 * @file DailyBoundary.h
 * @brief Single owner of the "is the daily close due" test
 *        (WO-2026-09-30-001).
 *
 * @details The due-test used to live only inside `handleReportingState()`
 *          (`State_Report.cpp`), so the night-sleep commitment in
 *          `handleSleepingState()` could never ask it and hibernated with
 *          the close still pending. The logic is moved here unchanged; both
 *          the report and the night-sleep commitment now call it.
 */

#ifndef __DAILY_BOUNDARY_H
#define __DAILY_BOUNDARY_H

#include <cstdint>
#include <ctime>

namespace DailyBoundary {

/// `due` is false with `boundary`/`close` at 0 whenever the clock is not
/// trusted - the day-boundary logic must not run or stamp state on an
/// untrusted clock.
struct Result {
  bool due;
  time_t boundary;
  uint8_t close;
};

/// Evaluates whether the daily close is due as of `now` (UTC epoch).
Result check(time_t now);

/// Today's local `hour:00:00` as a UTC epoch (`hour == 24` means tomorrow's
/// midnight). Exported for the connectivity failsafe's open-hours age base
/// (WO-2026-10-02-001 item A) so there is still exactly one implementation.
time_t todayAt(uint8_t hour);

} // namespace DailyBoundary

#endif /* __DAILY_BOUNDARY_H */
```

</details>


---

<sub>19s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy\_report\_by\_mode\_test.cpp.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp (lines 1-120)`

<details>
<summary>108 lines</summary>

```
// WO-2026-10-07-004 - occupancy changes report by mode.
//
// Every occupancy change (start or end) is reported right away when the mode
// in use is INTERMITTENT_KEEP_ALIVE or CONNECTED, and in no other mode. A
// change is reported once: Report takes the flag on entry, so no path through
// Report, Connect or the next Idle/Sleep pass can report it a second time.
//
// Real code under test, extracted byte-for-byte by the .sh (which asserts that
// every extracted block equals the src/ text) or linked:
//   - reportsOccupancyChangesNow(), closeOccupancySessionSafely() and
//     occupancyDebounceMs()                 from src/state/State_Common.h
//   - handleOccupancyMode() and updateOccupancyState()  (main-loop handler)
//                                            from src/state/State_Modes.cpp
//   - the head of handleIdleState(), through the pending-change consumer
//                                            from src/state/State_Idle.cpp
//   - from State_Modes.cpp: processSleepWakeEvent() (the wake end and wake start blocks, whole)
//   - from handleSleepingState() and postWakeRouting(): the pending-change check, the
//     call to processSleepWakeEvent() and the timer-wake block
//                                            from src/state/State_Sleep.cpp
//   - from handleReportingState(): the entry take of the flag, the alert-40
//     block, the service-request take, the config-invalid exit, the connect
//     decision block (build the inputs, ConnectDecision::decide(), act) and the
//     connected branch                       from src/state/State_Report.cpp
//   - src/power/ConnectDecision.cpp, the decision itself (WO-2026-11-19-001).
//   - src/MyPersistentData.cpp and src/power/PowerManager.cpp, so the mode in
//     use (including the battery downgrade) is the real derivation.
//
// Host limits: handleIdleState(), handleSleepingState() and
// handleReportingState() cannot run whole on the host. The .sh sorts the
// extracted blocks by their position in the real function and emits them in
// that order (sleep_pass.inc, report_pass.inc), so moving a block in src/
// changes what the passes below do. Only the glue between the blocks is
// modelled here: the publish call, the teardown request, the sleep itself, and
// two inputs of the connect decision (no daily close, cadence not due). Each
// model is marked "model".

#include "Particle.h"
#include "StorageHelperRK.h"

#include "MyPersistentData.h"
#include "persist/CurrentReadings.h"
#include "persist/PowerConfig.h"
#include "persist/RecoveryState.h"
#include "persist/SystemConfig.h"
#include "power/BatteryAuthority.h"
#include "power/ConnectDecision.h"
#include "power/ConnectivityPolicy.h"
#include "power/PowerManager.h"
#include "time/Clock.h"
#include "time/DailyBoundary.h"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using pin_t = uint16_t;
enum PinMode { INPUT, OUTPUT, INPUT_PULLDOWN };
enum PinState { LOW = 0, HIGH = 1 };
enum InterruptMode { CHANGE, RISING, FALLING };
#define PIN_INVALID (0xff)
inline void pinMode(pin_t, PinMode) {}
inline void digitalWrite(pin_t, int) {}
inline void attachInterrupt(pin_t, void (*)(), InterruptMode) {}
inline void detachInterrupt(pin_t) {}
struct JSONBufferWriter {
  JSONBufferWriter(char *, size_t) {}
  void beginObject() {}
  void endObject() {}
  size_t dataSize() { return 0; }
  JSONBufferWriter &name(const char *) { return *this; }
  template <typename T> JSONBufferWriter &value(T) { return *this; }
};

namespace StorageHelperRK {
std::vector<FlushRecord> flushCalls;
std::vector<size_t> validateSizes;
int initializeCalls = 0;
}  // namespace StorageHelperRK

bool publishDiagnosticSafe(const char *, const char *, PublishFlags) { return true; }
bool isClockTrusted() { return true; }
namespace Clock {
bool trusted = true;
Openness opennessValue = Openness::Open;
bool isTimeValid() { return true; }
bool isTrusted() { return trusted; }
Openness openness() { return opennessValue; }
}  // namespace Clock

// WO-2026-10-29-002: the last close boundary, as DailyBoundary::check() reports it.
namespace DailyBoundary {
bool dueValue = false;
time_t boundaryValue = 0;
Result check(time_t) { return {dueValue, boundaryValue, 0}; }
}  // namespace DailyBoundary

const pin_t intPin = 13, disableModule = 12, ledPower = 11;
#include "sensors/PIRSensor.cpp"

namespace Config {
bool configValid = true;
uint32_t occupancyDebounceMsForRuntime() { return 300000UL; }
bool isValid(bool) { return configValid; }
}  // namespace Config

namespace {
int failures = 0;
}
#define CHECK(cond, msg)                                                       \
  do {                                                                         \
    if (!(cond)) {                                                             \
      std::cerr << "FAIL: " << (msg) << " (" #cond ")\n";                      \
      ++failures;                                                              \
    }                                                                          \
  } while (0)

// ----- Application surface the extracted code collaborates with ---------------

struct SessionState {
```

</details>


---

<sub>19s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy\_report\_by\_mode\_test.cpp.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp (lines 280-325)`

<details>
<summary>43 lines</summary>

```
  bool reportsNow;
};

const ModeCase kModes[] = {
    {"INTERMITTENT", kIntermittent, false, false},
    {"KEEP_ALIVE", kKeepAlive, false, true},
    {"CONNECTED", kConnected, false, true},
    {"DISCONNECTED", kDisconnected, false, false},
    {"downgraded KEEP_ALIVE", kKeepAlive, true, false},
};

constexpr unsigned long kDebounceMs = 300000UL;

void arm(const ModeCase &m) {
  SystemConfig::set_sensorMode(SystemConfig::OCCUPANCY);
  SystemConfig::set_connectionMode(m.configured);
  PowerConfig::set_lowBatteryMode(m.lowBattery);
  SystemConfig::set_lastHookResponse(0);
  SystemConfig::set_lastConnection(0);
  RecoveryState::set_lastAlertTime(0);
  CurrentReadings::set_occupied(false);
  CurrentReadings::set_occupancyStartTime(0);
  CurrentReadings::set_totalOccupiedSeconds(0);
  CurrentReadings::set_lastOccupancyEvent(0);
  Clock::trusted = true;
  Clock::opennessValue = Clock::Openness::Open;
  DailyBoundary::dueValue = false;
  DailyBoundary::boundaryValue = 0;
  SystemConfig::set_lastDailyCleanup(Time.nowValue);
  Config::configValid = true;
  Time.nowValue = 1750000000;
  millisValue = 1000000;
  session = SessionState();
  state = IDLE_STATE;
  oldState = IDLE_STATE;
  reasons.clear();
  ledOn = false;
  ledRemainingSec = 0;
  sensorEvent = false;
  sleepReached = false;
  wakeFellThrough = false;
  wakeKind = WAKE_TIMER;
  reportDue = false;
  disconnectRequested = false;
  teardownWanted = false;
  cloudGate.cloudSyncStartMs = 0;
```

</details>


---

<sub>19s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy\_report\_by\_mode\_test.cpp.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp (lines 830-915)`

<details>
<summary>75 lines</summary>

```
      CHECK_MODE(m, CurrentReadings::get_occupied(), std::string("close: ") + who + ": an awake detection starts a session");
      armClosed(m, o);
      state = SLEEPING_STATE;
      wakeKind = WAKE_PIR;
      sleepPass();
      CHECK_MODE(m, CurrentReadings::get_occupied(), std::string("close: ") + who + ": a PIR wake starts a session");
      armClosed(m, o);
      openAtCloseDebounceExpired();
      Time.nowValue += (kDebounceMs + 1000) / 1000;
      loopOnce();
      CHECK_MODE(m, !CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 600 + (kDebounceMs + 1000) / 1000,
                 std::string("close: ") + who + ": the debounce close is not clamped");
    }
  }
}

void testDailyOccupancyReportTrust() {
  char fields[48];
  CurrentReadings::set_occupied(true);
  CurrentReadings::set_totalOccupiedSeconds(7384);

  auto report = [&]() {
    PIRSensor::instance().reportFields(fields, sizeof(fields), SystemConfig::OCCUPANCY);
    return std::string(fields);
  };
  auto validWithCallerSuffix = [&]() {
    return std::string("{") + fields + "\"battery\":0}" ==
           "{\"occupancy\":1,\"dailyoccupancy\":123,\"battery\":0}";
  };

  Clock::trusted = false;
  DailyBoundary::dueValue = false;
  CHECK(report() == "\"occupancy\":1,", "daily report: untrusted omits dailyoccupancy");
  CHECK(std::string("{") + fields + "\"battery\":0}" == "{\"occupancy\":1,\"battery\":0}",
        "daily report: untrusted keeps occupancy and valid caller JSON");

  Clock::trusted = true;
  CHECK(report() == "\"occupancy\":1,\"dailyoccupancy\":123,",
        "daily report: trusted normal day keeps dailyoccupancy");
  CHECK(validWithCallerSuffix(), "daily report: trusted output keeps valid caller JSON");

  DailyBoundary::dueValue = true;
  DailyBoundary::boundaryValue = Time.nowValue;
  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 86400);
  CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
        "daily report: normal close at the 24 h margin keeps dailyoccupancy");
  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 90000);
  CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
        "daily report: normal close at the 25 h margin keeps dailyoccupancy");

  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 90001);
  CHECK(report() == "\"occupancy\":1,",
        "daily report: overdue recovery report omits stale dailyoccupancy");

  DailyBoundary::dueValue = false;
  SystemConfig::set_lastDailyCleanup(Time.nowValue);
  CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
        "daily report: after cleanup carries the fresh dailyoccupancy");

  Clock::trusted = false;
  CHECK(report() == "\"occupancy\":1,", "daily report: same-day trust blip omits while untrusted");
  Clock::trusted = true;
  CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
        "daily report: same-day trust blip restores dailyoccupancy");

  CurrentReadings::set_hourlyCount(12);
  CurrentReadings::set_dailyCount(88);
  PIRSensor::instance().reportFields(fields, sizeof(fields), SystemConfig::COUNTING);
  CHECK(std::string(fields) == "\"hourly\":12,\"daily\":88,",
        "daily report: counting-mode bytes are unchanged");
}

}  // namespace

int main() {
  // The sites as found in the real sources (set by the .sh).
  CHECK(SLEEP_CONSUMER_PRESENT == 1, "sleep prep has the pending-change check");
  CHECK(SLEEP_CONSUMER_BELOW_RESET == 1,
        "the sleep check sits below the entry reset and the lost-timestamp guard");
  CHECK(SLEEP_CONSUMER_GATED == 1, "the sleep check is gated on !SleepTeardown::disconnectRequested()");
  CHECK(SLEEP_CONSUMER_BEFORE_SLEEP_DECISIONS == 1,
        "the sleep check sits before System.sleep() and every sleep-or-suppress decision");
  CHECK(SLEEP_CONSUMER_BEFORE_CLOUD_GATE == 1,
        "the sleep check sits before the handler's cloudGatePass( call (the cloud gate wait)");
  CHECK(IDLE_CONSUMER_PRESENT == 1, "Idle has the pending-change consumer");
  CHECK(IDLE_CONSUMER_AFTER_OCCUPANCY_BLOCK == 1,
```

</details>


---

<sub>19s</sub>

### `rg`

**BUILD\_PATH\_BASE**

`"BUILD_PATH_BASE" (AI_DEVELOPMENT_WORKFLOW.md)`

<details>
<summary>125 matches</summary>

```
[grep content: 123 matches across 1 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; delimited groups]

AI_DEVELOPMENT_WORKFLOW.md (123 match(es)):
  94- **Required when verifying that a flag-gated feature is present or absent:**
  95- 
  96- - **Delete the object file for the affected translation unit and rebuild.**
  97-   Clearing `target/` is *not* a clean build — it holds link output only. The
  98-   compiled objects live at
  99-   `~/.particle/toolchains/deviceOS/<ver>/build/target/user/platform-<id>-m/<app>/`.
  100- - **Start every build type from clean objects, or stale object files are
  101-   reused.** A flag passed only on the command line changes no file timestamp,
  102-   so `make` sees nothing to rebuild and silently links the previous build's
  103-   objects. Found 2026-09-28 in WO-2026-09-28-001, when the first bench builds
  104-   with `-DENABLE_DIAGNOSTICS_PUBLISH_MODE=1` reused the release objects. In
  105-   this Device OS tree (6.6.0):
  106:   - **Agents:** use a fresh `BUILD_PATH_BASE` for every build type, in a
  107-     directory that doesn't exist yet, for example
  108-     `build-tmp/<wo>-stage7/obj-release` and `…/obj-bench`.
  109-   - **Reusing a path** (for example, Chip in a terminal): run `make clean` in
  110-     `deviceOS/6.6.0/main` with the same `PLATFORM`, `APPDIR` and
  111:     `BUILD_PATH_BASE` arguments as the build.
  112- 
  113-   Workbench's `make clean-user` (from `buildscripts/<ver>/Makefile`) only runs
  114-   `make clean` in `deviceOS/<ver>/main` with Workbench's own arguments, so it
  115-   cleans only Workbench's default build path under
  116-   `deviceOS/<ver>/build/target`. It does **not** clean a build made with the
  117:   §3 command and its own `BUILD_PATH_BASE`. (Corrected 2026-10-07: this rule
  118-   used to say `make clean-user`, which has no effect on agents' scratch
  119-   builds.)
  120- - **Keep build copies out of the repo while the host suite runs.** Structural
  121-   tests scan the repository, and a copy of `src/` under `build-tmp/` fails
  122-   `thermal_coupling_structural_test.py`. Run the suite before making the copy,
  123-   or after removing it. (Temporary: remove this bullet once the test excludes
  124-   `build-tmp/`; see the recovery plan, "Rollout and follow-ups".)
  125- - Prove presence/absence with `nm` on the linked ELF **and** on the object
  126-   itself. Never with `strings`.
  127- - Record the `text`/`data` sizes at both flag values. A size that matches the
  128-   *other* flag setting is the signature of a stale link.
  129- 
  424- The two use different include-search orders. A source file can compile cleanly in
  425- the cloud and fail locally — or the reverse — so a cloud build passing is **not**
  426- evidence that the firmware builds. The most common form is a header name that
  427- collides with one Device OS ships (`Config.h` is the known case; Device OS has
  428- `services/inc/Config.h`). Within `src/`, subdirectory files include app headers
  429- by relative path (`"../Config.h"`) precisely to avoid this; a bare include is
  430- resolution-order dependent and may work only by accident.
  431- 
  432-     export PATH=~/.particle/toolchains/buildtools/1.1.1/bin:~/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH
  433-     cd ~/.particle/toolchains/deviceOS/6.6.0/main
  434-     make -s PLATFORM=boron APPDIR=<copy-of-tree> TARGET_DIR=<copy>/localbuild \
  435-          DEVICE_OS_PATH=~/.particle/toolchains/deviceOS/6.6.0 \
  436:          BUILD_PATH_BASE=<fresh scratch dir that doesn't exist yet>
  437- 
  438- This is also the build that produces the symbolised ELF the linkage check above
  439- requires, so the two checks share the work.
  440- 
  441: Use a new `BUILD_PATH_BASE` for each build type (see §2, "Verifying compile-time
  442- flags"); `make clean-user` does not clean this path.
  443- 
  444- Added 2026-08-26 after WO-2026-08-25-001. An include rewritten from
  445- `"../Config.h"` to `"Config.h"` broke the local build and survived **seven
  446- implementation rounds and three independent Stage 7 reviews** — because every
  447- acceptance test, on every side, used the cloud compiler. Codex had flagged the
  448- same collision class in round 3 and it was recorded as an environment quirk
  449- rather than a defect class. It was found only when the engineer tried to flash a
  450- device.
  451- 
  452- The general lesson, which is the same one behind the linkage check above:
  453- **verifying with an instrument that cannot see the failure is not verification.**
  454- 
  455- #### Release gate: the CI build (once per release; replaces the Particle cloud compile, 5 Nov 2026)
  456- 
  457- *Standing rule, architect and Chip, 5 Nov 2026. It retires the cloud-compile release gate of 25 Oct 2026 (#156). Basis: WO-2026-11-02-003 acceptance, met by the CI-built v48 binary: product version and size parity with the local build (accepted +168 bytes of compiler inlining), the CI-built binary flashed to Dev-14 and soaked for 24 h (3-4 Nov 2026) with the same result as the console-uploaded v48 on Dev-09, and the live release-pipeline dry runs (v48.90 published, v48.91 refused).*
  458- 
  459- - **CI is the only release build.** The tag-triggered workflow builds on the runner (Device OS from `project.properties`, `lib/` from the repository, no Particle token); the bench soaks that CI-built `.bin`; **the binary that ships is the binary that was soaked**, uploaded without a rebuild (Stage 9).
  460: - **Gate:** CI green on the release commit (the merge commit the tag points at), plus the per-change local ARM build and linkage check (unchanged: a fresh `BUILD_PATH_BASE`, `nm` on the symbolised ELF, Stage 7), plus the soak. No `particle compile` is required.
  461- - **Record:** the CI run id, the `.bin` name, size and SHA-256, the buildpack image digest, and flash and RAM go in the release record and the tag notes (the `publish` job summary lists them), beside §13 (j).
  462- - **The risk the cloud compile covered** (§12.5 item 5: a library both vendored in `lib/` and listed in `project.properties` replaced by the registry copy in a cloud build) does not apply: CI compiles the repository tree with its `lib/`, as the local build does. "Verify the binary, not the source" stays.
  463- - **The cloud compile is retired as a gate.** It may still be run ad hoc to diagnose a difference; a failure of the Particle service no longer blocks a release (on 25 Oct 2026 it timed out on a candidate and on the unmodified base).
  464- 
  465- #### Mandatory: retirement replacement check
  466- 
  467- When a change retires an interface, verify that each **system requirement** the
  468- retired code satisfied is still met — separately from confirming the interface
  469- is gone. Deleting the tests alongside the API is correct and expected; it also
  470- removes the assertions that would have caught a dropped requirement, so the
  471- absence of a failing test after a retirement carries no information.
  472- 
  827- **(f) Communication.**
  828- - Chip talks mainly to the architect.
  829- - Every architect update ends with a pasteable "Message for Claude Code" and a "Your focus" list of at most three items.
  830- - Evidence and Step 0 reports are **at most 150 lines**.
  831- 
  832- **(g) Tests.**
  833- - **Mutations:** each one must be caught **by the check aimed at it**. A compile failure doesn't count; a structural check alone doesn't count where a behaviour check is required.
  834- - **Real code:** tests drive real code. Where a test extracts blocks from `src/`, it checks each block byte-for-byte against the source and fails loudly on a mismatch (`COPY_MISMATCH`). Its passes run in source order. It never re-implements the formula under test.
  835- - **The controller reproduces the WO's mechanical proofs before accepting Stage 6** (architect, 2026-10-15). Before any Stage 7 dispatch, Claude Code re-runs the proofs the WO or the dispatch names (for example the marker delete and duplicate cases, the stated mutations, and the suite count) on its own. On any failure, it stops and reports.
  836- - **A test-only recheck skips the ARM builds when the `src/` tree hashes match.** When a later round changes only tests, and the working-tree `src/` tree hash (from a temporary index: `read-tree HEAD`, `add -A src`, `write-tree`, then `rev-parse <tree>:src`) equals the previously verified candidate's, Stage 7 doesn't rebuild. It records both hashes, and the earlier ELF results stand.
  837- - **Baseline reuse.**
  838-   - **When it applies:** Stage 7 may use the previous WO's verified candidate ELF as its baseline when `git rev-parse <base>:src` equals that candidate's `src` tree hash. It must record both hashes.
  839:   - **The candidate:** it always gets a fresh `BUILD_PATH_BASE`, with no object reuse between the two builds.
  840-   - **Keeping the ELF:** to make this possible, each Stage 7 keeps its verified candidate ELF with its `src` tree hash, for example `build-tmp/verified-elf/<src-tree-hash>.elf`. (The case: WO-2026-10-15-002's Stage 7 spent 44 of its 65 minutes on two fresh builds.)
  841- 
  842- **(h) Every verification step names its environment:**
  843- - the host test suite;
  844: - the local ARM toolchain build (with its `BUILD_PATH_BASE`);
  845- - the CI build (the release build, on the release commit; §3);
  846- - a bench device (by name);
  847- - the fleet.
  848- 
  849- **(i) Release in small increments, with an observation gate.**
  850- - A release goes to the bench devices first (Dev-14 and Dev-09).
  851- - It has a 24 h soak on the serial log forwarder, graded per device from each device's first boot on the new version.
  852- - It goes to the fleet only after the soak passes.
  853- - Migration checks, such as resolved ledger values, are repeated before the OTA.
  854- 
  855- **(j) Results count only from a clean, reviewed build.**
  856: - **Builds:** results come from a fresh `BUILD_PATH_BASE` (§2, "Verifying compile-time flags").
  857- - **Tests:** a host suite run with no copy of `src/` under the repo.
  858- - **Binaries:** the binary that is flashed is built from the exact reviewed commit. Check its version string and the new symbols (`strings` and `nm`) before flashing.
  859- - **Uploaded release binaries:** before a product firmware version is deployed to any device, check that the `.bin` uploaded to Particle matches the build of the release PR's head **by size and sha256**. Particle can't replace the binary behind a version once it has been deployed, so a wrong upload costs a version number.
  860-   - **The case:** on 2026-10-12, product v41 held the release PR's first build (`v41-ConfigWindowAndStandby`, 152566 B), not its final head (`v41-ConfigWindowLatch`, 152558 B). The fleet release had to become v42.
  861- - **Report numbers:** every number in a report states its source query and window. No explanation without evidence. (The case: on 2026-10-13 a "67 lines" count was a whole query window, not the hour asked about, and a forwarder-drop explanation was offered without checking; the forwarder had passed all 36 lines.)
  862- 
  863- 
  864- **(k) Who Claude Code takes work from.** Claude Code in this repo acts only on dispatches from Chip or this repo's architect. Requests from other projects' AIs go through Chip, who decides whether to forward them.
```

</details>


---

<sub>25s</sub>

### Copilot

`DailyBoundary::check` only leaves `boundary == 0` when `Clock::isTrusted()` is false; on the trusted path it assigns `todayAt(close)` before returning (`src/time/DailyBoundary.cpp:34-45`). The stop condition does not apply, so I’m updating the predicate and regression stubs while preserving trusted payload fixtures.

---

<sub>25s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report\_payload\_golden\_test.cpp.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.cpp (lines 1-100)`

<details>
<summary>95 lines</summary>

```
// WO-2026-10-14-001 (Step 6 2b-1): golden test for publishData()'s webhook payload.
// run() is the REAL publishData() body, extracted verbatim by the .sh from
// batteryContext[] through the publish call (gen_publish_region.inc). Each vector
// drives it through counted fakes and an observer of PublishQueuePosix::publish().
// Usage: report_payload_golden_test <fixture>   compares every vector to the fixture
//        report_payload_golden_test --dump       prints the lines (used once to record)
// The fixture is never written by the test; it was recorded from the unchanged src/
// on the host below. NaN/Inf text is host libc.
#include <cfloat>
#include <clocale>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <new>
#include <string>
#include <vector>

// Real facade declarations: PIRSensor.cpp (compiled below) reads these, so the fakes
// further down are plain definitions of the real signatures, not private look-alikes.
#include "persist/CurrentReadings.h"
#include "persist/SystemConfig.h"
#include "time/Clock.h"
#include "time/DailyBoundary.h"

static long g_heap = 0;
void *operator new(size_t n) { ++g_heap; void *p = malloc(n ? n : 1); if (!p) abort(); return p; }
void operator delete(void *p) noexcept { free(p); }
void operator delete(void *p, size_t) noexcept { free(p); }

struct In {
  uint8_t mode = 0; time_t stamp = 0; int minute = 27, second = 14; uint8_t bs = 2;
  float soc = 87.5f; bool vcOk = true; float vc = 3.91f; float temp = 23.4f;
  int8_t alert = 7; uint8_t resets = 3; uint16_t conn = 45; bool occ = true; uint32_t occSec = 7384;
  uint16_t hourly = 12, daily = 88; uint32_t freeMem = 61234, lfb = 40960, cycles = 5, sleeps = 3;
  const char *name = "my-hook"; bool queued = true;
  bool trusted = true; int trustAfterNow = -1;  // >= 0: trust flips to this when Time.now() is sampled
  bool boundaryDue = false; time_t boundary = 1791200000; time_t lastDailyCleanup = 1791113600;
  bool built = true; uint8_t stype = 1;  // sensor built at boot (false = closed boot); configured SensorType
};
static In in;
enum { NOW, MIN, SEC, FREE, RTINFO, CYC, SLP, MILLIS, BSTATE, SOC, VC, MODE, CONN, ALERT, RESETS, OCC, TOTOCC,
       HOURLY, DAILY, TEMP, NAME, PUB, BREAD, STYPE, NC };
static const char *const cn[NC] = {"Time.now", "Time.minute", "Time.second", "freeMemory", "HAL_Core_Runtime_Info",
  "AwakeCycles::cycles", "AwakeCycles::sleeps", "millis", "batteryState", "soc", "cachedBatteryVoltage",
  "get_sensorMode", "get_lastConnectionDuration", "get_alertCode", "get_resetCount", "get_occupied",
  "get_totalOccupiedSeconds", "get_hourlyCount", "get_dailyCount", "get_internalTempC", "getWebhookName",
  "publish", "setAppBreadcrumb", "SensorSettings::get_sensorType"};
static int calls[NC];
namespace Clock { bool isTrusted() { return in.trusted; } }
namespace DailyBoundary {
Result check(time_t) { return {in.boundaryDue, in.boundary, 22}; }
}

// Device OS values (lib/StorageHelperRK/automated-test/UnitTestLib/Particle.h:203-206).
struct PublishFlags { uint8_t v; constexpr PublishFlags(uint8_t x = 0) : v(x) {} };
constexpr PublishFlags operator|(PublishFlags a, PublishFlags b) { return PublishFlags(a.v | b.v); }
__attribute__((unused)) const PublishFlags PRIVATE(0x1), WITH_ACK(0x8);

static struct { time_t now() { ++calls[NOW]; if (in.trustAfterNow >= 0) in.trusted = in.trustAfterNow; return 1791200000; } int minute() { ++calls[MIN]; return in.minute; }
                int second() { ++calls[SEC]; return in.second; } } Time;
static struct { uint32_t freeMemory() { ++calls[FREE]; return in.freeMem; } } System;
struct runtime_info_t { uint16_t size; uint32_t largest_free_block_heap; };
static bool rtSizeOk = true;
static void HAL_Core_Runtime_Info(runtime_info_t *r, void *) {
  ++calls[RTINFO]; rtSizeOk = rtSizeOk && r->size == sizeof(runtime_info_t); r->largest_free_block_heap = in.lfb; }
struct Ctr { int id; operator uint32_t() { ++calls[id]; return id == CYC ? in.cycles : in.sleeps; } };
namespace AwakeCycles { static Ctr cycles{CYC}, sleeps{SLP}; }
static unsigned long millis() { ++calls[MILLIS]; return 1000; }
// Real sensor code under test; it takes Time/millis from the counted fakes above.
#include "sensors/SensorFactory.h"
struct PowerManager { static PowerManager &instance() { static PowerManager p; return p; }
  uint8_t batteryState() const { ++calls[BSTATE]; return in.bs; } float soc() const { ++calls[SOC]; return in.soc; } };
struct SensorManager { static SensorManager &instance() { static SensorManager s; return s; }
  bool cachedBatteryVoltage(float &v) const { ++calls[VC]; if (!in.vcOk) return false; v = in.vc; return true; }
  ISensor *_sensor = nullptr; ISensor *activeSensor(); };
// The real SensorManager::activeSensor(), extracted verbatim by the .sh.
#include "gen_active_sensor.inc"
namespace SystemConfig {
  uint8_t get_sensorMode() { ++calls[MODE]; return in.mode; }
  uint16_t get_lastConnectionDuration() { ++calls[CONN]; return in.conn; }
  time_t get_lastDailyCleanup() { return in.lastDailyCleanup; }
  namespace SensorSettings { uint8_t get_sensorType() { ++calls[STYPE]; return in.stype; } } }
namespace RecoveryState { static int8_t get_alertCode() { ++calls[ALERT]; return in.alert; }
  static uint8_t get_resetCount() { ++calls[RESETS]; return in.resets; } }
namespace CurrentReadings {
  bool get_occupied() { ++calls[OCC]; return in.occ; }
  uint32_t get_totalOccupiedSeconds() { ++calls[TOTOCC]; return in.occSec; }
  uint16_t get_hourlyCount() { ++calls[HOURLY]; return in.hourly; }
  uint16_t get_dailyCount() { ++calls[DAILY]; return in.daily; }
  void set_hourlyCount(uint16_t) {} void set_dailyCount(uint16_t) {} void set_occupied(bool) {} void set_lastOccupancyEvent(uint32_t) {}
  void set_occupancyStartTime(time_t) {} void set_totalOccupiedSeconds(uint32_t) {}  // resetTotals() only, never called here
  float get_internalTempC() { ++calls[TEMP]; return in.temp; } }
// The real PIRSensor::reportFields(), compiled into this test.
const pin_t intPin = 13, disableModule = 12, ledPower = 11;
#include "sensors/PIRSensor.cpp"
struct Cloud { static Cloud &instance() { static Cloud c; return c; }
```

</details>


---

<sub>25s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report\_payload\_golden\_test.cpp.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.cpp (lines 180-280)`

<details>
<summary>63 lines</summary>

```
    // The factory is only consulted (type read first) when no sensor was built; it errors once per unimplemented type.
    expect[STYPE] = !in.built;
    for (int c = 0; c < NC; c++) if (calls[c] != expect[c]) { printf("FAIL %s: %s called %d times\n", vec.id.c_str(), cn[c], calls[c]); fails++; }
    if (g_logErrors != (!in.built && in.stype != 1)) { printf("FAIL %s: factory errors %d\n", vec.id.c_str(), g_logErrors); fails++; }
    if (obs.name != in.name || obs.f1 != 0x9 || obs.f2 != 0 || queued != in.queued || obs.len > 255 || heapUsed != 0 || !rtSizeOk) {
      printf("FAIL %s: name/flags/return/length/heap (%p f1=%u f2=%u len=%zu heap=%ld)\n", vec.id.c_str(), (const void *)obs.name, obs.f1, obs.f2, obs.len, heapUsed); fails++; }
    char head[160]; snprintf(head, sizeof head, "%s|%s|%u|%u|%zu|%d|", vec.id.c_str(), obs.name, obs.f1, obs.f2, obs.len, queued);
    got.push_back(std::string(head) + obs.data);
    // Untrusted clock: no timestamp in any mode, and no daily total in occupancy mode.
    std::string trustedData = obs.data;
    const size_t at = trustedData.rfind(",\"timestamp\":");
    const bool truncated = trustedData.back() != '}';  // the 1e29+ temp sweep overflows 255 bytes; nothing to strip
    in.trusted = false; obs = Obs{};
    run(vec.in.stamp);
    std::string expectedUntrusted = trustedData;
    if (in.mode == SystemConfig::OCCUPANCY) {
      const size_t daily = expectedUntrusted.find("\"dailyoccupancy\":");
      if (daily != std::string::npos) expectedUntrusted.erase(daily, expectedUntrusted.find(',', daily) - daily + 1);
    }
    const size_t stamp = expectedUntrusted.rfind(",\"timestamp\":");
    if (stamp != std::string::npos) expectedUntrusted.erase(stamp, expectedUntrusted.size() - stamp - 1);
    if (truncated ? strstr(obs.data, "timestamp") != nullptr : at == std::string::npos ||
        std::string(obs.data) != expectedUntrusted || strstr(obs.data, "timestamp") ||
        (in.mode == SystemConfig::OCCUPANCY && strstr(obs.data, "dailyoccupancy"))) {
      printf("FAIL %s: untrusted payload %s\n", vec.id.c_str(), obs.data); fails++; }
  }
  // Daily totals are present on normal trusted reports, including 24 h and 25 h close margins;
  // omitted on the stale recovery report; and present again after cleanup or a same-day trust blip.
  auto checkDaily = [&](const char *id, bool trusted, bool due, time_t age, bool expected) {
    in = In(); in.mode = SystemConfig::OCCUPANCY; in.trusted = trusted; in.boundaryDue = due;
    in.lastDailyCleanup = in.boundary - age; obs = Obs{};
    SensorManager::instance()._sensor = &PIRSensor::instance();
    run(0);
    const bool present = strstr(obs.data, "\"dailyoccupancy\":") != nullptr;
    if (present != expected || !strstr(obs.data, "\"occupancy\":1")) {
      printf("FAIL %s: %s\n", id, obs.data); fails++;
    }
  };
  checkDaily("daily_untrusted", false, false, 0, false);
  checkDaily("daily_normal", true, false, 0, true);
  checkDaily("daily_close_86400", true, true, 86400, true);
  checkDaily("daily_close_90000", true, true, 90000, true);
  checkDaily("daily_recovery", true, true, 90001, false);
  checkDaily("daily_after_cleanup", true, false, 0, true);
  checkDaily("daily_blip_untrusted", false, false, 0, false);
  checkDaily("daily_blip_trusted", true, false, 0, true);
  // Trust changing within one call (a cloud sync lands between the time sample and the check): no timestamp either way.
  for (int before = 0; before < 2; before++) for (int m = 0; m < 3; m++) {
    in = In(); in.mode = m; in.trusted = before; in.trustAfterNow = !before; obs = Obs{};
    SensorManager::instance()._sensor = &PIRSensor::instance();
    run(0);
    if (!strstr(obs.data, "\"slp\"") || strstr(obs.data, "timestamp")) {
      printf("FAIL trust %d->%d mode %d: %s\n", before, !before, m, obs.data); fails++; }
  }
  if (dump) { for (auto &l : got) puts(l.c_str()); return fails ? 1 : 0; }
  std::ifstream f(argc > 1 ? argv[1] : ""); std::string line;
  while (std::getline(f, line)) if (!line.empty() && line[0] != '#') want.push_back(line);
  if (want.size() != got.size()) { printf("FAIL: %zu vectors, fixture has %zu\n", got.size(), want.size()); fails++; }
  for (size_t i = 0; i < got.size() && i < want.size(); i++) if (got[i] != want[i]) {
    printf("FAIL golden mismatch\n  want: %s\n  got:  %s\n", want[i].c_str(), got[i].c_str()); fails++; }
  printf("%zu vectors, %d failures\n", got.size(), fails);
  return fails ? 1 : 0;
}
```

</details>


---

<sub>25s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report\_payload\_golden\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.sh`

<details>
<summary>138 lines</summary>

```
#!/bin/zsh
set -euo pipefail

# WO-2026-10-14-001 (Step 6 2b-1): golden test for publishData()'s payload bytes,
# event name and publish flags. The region from `static const char *batteryContext[7] = {`
# through the `publish(webhookName, data, PRIVATE | WITH_ACK);` line is extracted
# verbatim from src/cloud/ReportPublisher.cpp (EXTRACT_FAILED if either marker is
# missing or not unique) and compiled into report_payload_golden_test.cpp, which compares
# it to tests/fixtures/report_payload_golden.txt. The fixture is recorded once from the
# unchanged code (never regenerated by this script): `report_payload_golden_test --dump`.
# Mutants are built from private copies of the app source in the temp dir (never the
# worktree) and each must FAIL at run time; a mutant that does not compile is a broken
# mutation, not a caught one. Set GOLDEN_APP_SRC to test another source file.
#
# WO-2026-10-14-003 (Step 6 2b-3): the sensor's leading fields now come from the real
# src/sensors/PIRSensor.cpp (compiled into the test) and the closed-boot fallback from the
# real SensorManager::activeSensor() body, extracted verbatim from
# src/sensors/SensorManager.cpp (GOLDEN_SENSOR_MANAGER_SRC overrides it).

tests_dir="${0:A:h}"
repo_root="${tests_dir:h}"
app_src="${GOLDEN_APP_SRC:-$repo_root/src/cloud/ReportPublisher.cpp}"
sensor_mgr_src="${GOLDEN_SENSOR_MANAGER_SRC:-$repo_root/src/sensors/SensorManager.cpp}"
fixture="$tests_dir/fixtures/report_payload_golden.txt"
work="$(mktemp -d "${TMPDIR:-/tmp}/report_payload_golden.XXXXXX")"
trap 'rm -rf "$work"' EXIT

extract_region() {
  # $1 = app source, $2 = output .inc
  python3 - "$1" "$2" <<'PY'
import sys

src, out = sys.argv[1], sys.argv[2]
text = open(src).read()
start = "static const char *batteryContext[7] = {"
end = "bool queued = PublishQueuePosix::instance().publish(webhookName, data, PRIVATE | WITH_ACK);"
for marker in (start, end):
    if text.count(marker) != 1:
        sys.exit(f"EXTRACT_FAILED: marker count {text.count(marker)} in {src}: {marker}")
i, j = text.index(start), text.index(end)
if j < i:
    sys.exit("EXTRACT_FAILED: end marker precedes start marker")
open(out, "w").write(text[i:j + len(end)] + "\n")
PY
}

compile() {
  # $1 = dir holding the gen_*.inc files (and, for PIR mutants, sensors/PIRSensor.cpp), $2 = binary
  c++ -std=c++14 -Wall -Wextra -Werror -I"$1" -I"$tests_dir/stubs/report_golden" -I"$repo_root/src" \
    "$tests_dir/report_payload_golden_test.cpp" -o "$2"
}

extract_active_sensor() {
  # $1 = SensorManager source, $2 = output .inc
  python3 - "$1" "$2" <<'PY'
import sys

src, out = sys.argv[1], sys.argv[2]
text = open(src).read()
start = "ISensor* SensorManager::activeSensor() {"
if text.count(start) != 1:
    sys.exit(f"EXTRACT_FAILED: marker count {text.count(start)} in {src}: {start}")
i = text.index(start)
j = text.index("\n}\n", i)
open(out, "w").write(text[i:j + 3])
PY
}

mkdir -p "$work/real"
extract_region "$app_src" "$work/real/gen_publish_region.inc"
extract_active_sensor "$sensor_mgr_src" "$work/real/gen_active_sensor.inc"
compile "$work/real" "$work/real/bin"
"$work/real/bin" "$fixture"

# Regions must also be byte-identical to the source they came from.
python3 - "$app_src" "$work/real/gen_publish_region.inc" <<'PY' || { echo "COPY_MISMATCH: extracted region differs from source" >&2; exit 1; }
import sys
assert open(sys.argv[2]).read().rstrip("\n") in open(sys.argv[1]).read()
PY
python3 - "$sensor_mgr_src" "$work/real/gen_active_sensor.inc" <<'PY' || { echo "COPY_MISMATCH: extracted activeSensor() differs from source" >&2; exit 1; }
import sys
assert open(sys.argv[2]).read().rstrip("\n") in open(sys.argv[1]).read()
PY

# Mutations of private copies of the extracted regions and of PIRSensor.cpp: each must make the golden test fail at run time.
mutate() {
  # $1 = label, $2 = python expression building (old, new) from the source text,
  # $3 = file to mutate: gen_publish_region.inc (default), gen_active_sensor.inc or sensors/PIRSensor.cpp
  local label="$1" file="${3:-gen_publish_region.inc}" dir="$work/mut_${1//[^a-z0-9]/_}"
  mkdir -p "$dir/sensors" "$dir/time"
  cp "$work/real/"*.inc "$dir/"
  cp "$repo_root/src/time/Clock.h" "$repo_root/src/time/DailyBoundary.h" "$dir/time/"
  local from="$work/real/$file"
  [[ "$file" == sensors/* ]] && from="$repo_root/src/$file"
  python3 - "$from" "$dir/$file" "$2" <<'PY'
import sys

text = open(sys.argv[1]).read()
old, new = eval(sys.argv[3])
if text.count(old) < 1:
    sys.exit(f"BROKEN_MUTATION: pattern not found: {old!r}")
open(sys.argv[2], "w").write(text.replace(old, new, 1))
PY
  compile "$dir" "$dir/bin"
  if "$dir/bin" "$fixture" >"$dir/out" 2>&1; then
    echo "MUTANT_SURVIVED: $label" >&2
    exit 1
  fi
  echo "mutant caught: $label"
}

mutate "battery format %4.2f -> %4.1f" '(r"\"battery\":%4.2f", r"\"battery\":%4.1f")'
# Equivalent for battery (clamped to 0..100, so never under 4 chars), but not for temp: " nan".
mutate "temp format %4.2f -> %.2f" '(r"\"temp\":%4.2f", r"\"temp\":%.2f")'
mutate "key connecttime renamed" '(r"\"connecttime\"", r"\"connect_time\"")'
mutate "alerts/resets values swapped undone (occupancy)" '(
  "occupancyMode ? reportedAlertCode : RecoveryState::get_resetCount(),",
  "occupancyMode ? RecoveryState::get_resetCount() : reportedAlertCode,"
)'
mutate "occupancy keys in counting order" '("occupancyMode ? \"alerts\" : \"resets\"", "occupancyMode ? \"resets\" : \"alerts\"")'
mutate "counting keys in occupancy order" '("occupancyMode ? \"resets\" : \"alerts\"", "\"resets\"")'
mutate "sensor prefix dropped" '("           sensorFields,\n", "           \"\",\n")'
mutate "counting timestamp off by one" '(": endOfPrevHourStampSec;", ": endOfPrevHourStampSec + 1;")'
mutate "PIR hourly/daily swapped" '(
  "CurrentReadings::get_hourlyCount(), CurrentReadings::get_dailyCount()",
  "CurrentReadings::get_dailyCount(), CurrentReadings::get_hourlyCount()"
)' sensors/PIRSensor.cpp
mutate "PIR dailyoccupancy not in minutes" '("/ 60UL", "/ 30UL")' sensors/PIRSensor.cpp
mutate "PIR dailyoccupancy ignores clock trust" '("Clock::isTrusted() && ", "")' sensors/PIRSensor.cpp
mutate "PIR dailyoccupancy ignores overdue close" '("closeCheck.due && ", "false && ")' sensors/PIRSensor.cpp
mutate "activeSensor null on closed boot" '("if (_sensor) return _sensor;", "return _sensor;")' gen_active_sensor.inc
mutate "activeSensor skips PIR fallback" '(": SensorFactory::createSensor(SensorType::PIR);", ": nullptr;")' gen_active_sensor.inc
mutate "activeSensor consults factory over built sensor" '("if (_sensor) return _sensor;", "")' gen_active_sensor.inc
mutate "key1 Discharging renamed" '("\"Discharging\"", "\"Discharge\"")'
mutate "PRIVATE dropped from flags" '("PRIVATE | WITH_ACK", "WITH_ACK")'
mutate "event name changed" '("Cloud::instance().getWebhookName()", "\"wrong-event\"")'
mutate "timestamp always omitted" '("if (trustedBefore && Clock::isTrusted()) snprintf", "if (false && trustedBefore) snprintf")'
mutate "timestamp never omitted" '("if (trustedBefore && Clock::isTrusted()) snprintf", "if (true || trustedBefore) snprintf")'
mutate "trust checked only after the time sample" '("if (trustedBefore && Clock::isTrusted()) snprintf", "(void)trustedBefore; if (Clock::isTrusted()) snprintf")'
mutate "trust checked only before the time sample" '("if (trustedBefore && Clock::isTrusted()) snprintf", "if (trustedBefore) snprintf")'
mutate "buffer size 256 -> 512" '("char data[256];", "char data[512];")'

# A duplicated marker must fail extraction, not silently pick one.
cp "$app_src" "$work/dup.cpp"
print -r -- 'static const char *batteryContext[7] = {' >> "$work/dup.cpp"
if extract_region "$work/dup.cpp" "$work/dup.inc" 2>"$work/dup.err"; then
  echo "duplicate marker was accepted" >&2
  exit 1
fi
grep -q EXTRACT_FAILED "$work/dup.err"

echo "Report payload golden test passed"
```

</details>


---

<sub>25s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report\_payload\_fields\_test.py.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_fields_test.py`

<details>
<summary>212 lines</summary>

```
#!/usr/bin/env python3
"""WO-2026-10-02-001 items D and E: the report payload's new numeric fields.

Behavioural where it can be: the two real snprintf format strings are
extracted from publishData() and rendered with each field's worst-case
value, so the assertions are about the bytes that actually go on the wire,
not about the source text.

The Ubidots rule (Stage 5 decision 3) is that every new top-level key must
be an UNQUOTED JSON number, because Ubidots auto-creates a variable per new
key and a quoted value would create a text variable instead.
"""

import json
import os
import re
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
APP = os.path.join(REPO, "src", "cloud", "ReportPublisher.cpp")
PIR = os.path.join(REPO, "src", "sensors", "PIRSensor.cpp")

NEW_KEYS = ("fh", "lfb", "cyc", "slp")
# WO-2026-10-04-001 item D: the cell voltage. Unquoted like the rest, but a
# %.2f rather than a %lu, so it is checked separately from NEW_KEYS.
VC_KEY = "vc"
BUFFER_BYTES = 256

# Worst-case rendered value per key, taken from the type that feeds it.
#
#   hourly/daily    uint16_t CurrentReadings counters           -> 65535
#   occupancy       the 0/1 ternary                             -> 1
#   dailyoccupancy  uint32_t seconds / 60                       -> 71582788
#   battery         clamped to [0,100] just above the snprintf  -> 100.00
#   key1            the longest batteryContext string
#   temp            float internal temperature; the sensor range is far
#                   inside +/-999.99 (NaN and Inf print shorter)
#   alerts          int8_t alert code                           -> -128
#   resets          uint8_t reset count                         -> 255
#   connecttime     uint16_t seconds                            -> 65535
#   fh / lfb        uint32_t, but bounded by the nRF52840's 256 KB of RAM
#   cyc / slp       uint32_t RAM counters, bounded only by the type
#   vc              cell voltage; SensorManager only caches a plausible
#                   sample (2.5 V < vcell < 5.0 V, not NaN) and publishData()
#                   starts from 0.0f, so %.2f renders at most "5.00"
#   timestamp       UTC epoch seconds, plus the format's literal "000"
WORST_VALUE = {
    "hourly": "65535",
    "daily": "65535",
    "occupancy": "1",
    "dailyoccupancy": "71582788",
    "battery": "100.00",
    "temp": "-999.99",
    "alerts": "-128",
    "resets": "255",
    "connecttime": "65535",
    "fh": "262144",
    "lfb": "262144",
    "cyc": "4294967295",
    "slp": "4294967295",
    "vc": "5.00",
    "timestamp": "9999999999",
}

FIELD_RE = re.compile(r'"(\w+)":(%[-0-9.]*(?:lu|i|d|f|s)|"%s")')

failures = []


def check(ok, message):
    if ok:
        print("  ok   %s" % message)
    else:
        print("  FAIL %s" % message)
        failures.append(message)


def battery_contexts(text):
    m = re.search(r"batteryContext\[7\]\s*=\s*\{(.*?)\};", text, re.S)
    if not m:
        sys.exit("EXTRACT_FAILED: batteryContext table not found")
    return re.findall(r'"([^"]*)"', m.group(1))


def formats(text, pir_text):
    """The two report format strings (occupancy, counting), un-escaped.

    WO-2026-10-14-003: publishData() has one common format whose leading %s is the
    sensor's fields (PIRSensor::reportFields(), one format per mode) and whose
    alerts/resets key names are %s arguments, occupancy order first.
    """
    start = text.index("void publishData(")
    end = text.index("const char *webhookName", start)
    body = text[start:end]
    found = re.findall(r'"(\{%s\\"[^\n]*?)",\n', body)
    if len(found) != 1:
        sys.exit("EXTRACT_FAILED: expected 1 report format string, found %d" % len(found))
    common = found[0].replace('\\"', '"')
    # WO-2026-12-07-001: the timestamp member is a trailing %s, empty when the clock is untrusted.
    stamp_src = '",\\"timestamp\\":%lu000"'
    if not common.endswith('"slp":%lu%s}') or "if (trustedBefore && Clock::isTrusted()) snprintf(stampMember" not in body or stamp_src not in body:
        sys.exit("EXTRACT_FAILED: timestamp is not a conditional trailing member")
    common = common[:-len("%s}")] + ',"timestamp":%lu000}'
    prefixes = [p.replace('\\"', '"') for p in
                re.findall(r'snprintf\(out, len, "((?:[^"\\]|\\.)*)"', pir_text)]
    daily = re.search(
        r'snprintf\(out \+ strlen\(out\), len - strlen\(out\), "((?:[^"\\]|\\.)*)"',
        pir_text,
    )
    if len(prefixes) != 2 or common.count('"%s":%i') != 2:
        sys.exit("EXTRACT_FAILED: expected 2 sensor field formats and 2 keyed %%i slots")
    if not daily:
        sys.exit("EXTRACT_FAILED: conditional dailyoccupancy format not found")
    prefixes[0] += daily.group(1).replace('\\"', '"')
    out = []
    for prefix, keys in zip(prefixes, (("alerts", "resets"), ("resets", "alerts"))):
        slots = iter(keys)
        fmt = common.replace("{%s", "{" + prefix, 1)
        out.append(re.sub(r'"%s":%i', lambda m: '"%s":%%i' % next(slots), fmt))
    return out


def conversions(fmt):
    return dict((m.group(1), m.group(2)) for m in FIELD_RE.finditer(fmt))


def render(fmt, longest_context):
    """Substitute each field's worst-case value into the real format."""
    out = []
    pos = 0
    for m in FIELD_RE.finditer(fmt):
        key, conv = m.group(1), m.group(2)
        if conv == '"%s"':
            value = '"%s"' % longest_context
        else:
            if key not in WORST_VALUE:
                sys.exit("EXTRACT_FAILED: no worst-case value defined for %r" % key)
            value = WORST_VALUE[key]
        out.append(fmt[pos:m.start()])
        out.append('"%s":%s' % (key, value))
        pos = m.end()
    out.append(fmt[pos:])
    return "".join(out)


def main():
    text = open(APP).read()
    longest_context = max(battery_contexts(text), key=len)
    fmts = formats(text, open(PIR).read())
    names = ("occupancy", "counting")

    buf = re.search(r"char data\[(\d+)\];", text)
    check(buf is not None and int(buf.group(1)) == BUFFER_BYTES,
          "the payload buffer is char data[%d]" % BUFFER_BYTES)

    for name, fmt in zip(names, fmts):
        print("")
        print("--- %s format ---" % name)

        keys_in_order = [m.group(1) for m in FIELD_RE.finditer(fmt)]
        conv = conversions(fmt)
        rendered = render(fmt, longest_context)
        parsed = json.loads(rendered)

        check(len(keys_in_order) == len(set(keys_in_order)), "%s: no duplicated key" % name)

        alerts_first = keys_in_order.index("alerts") < keys_in_order.index("resets")
        check(alerts_first == (name == "occupancy"), "%s: alerts/resets keep their legacy order" % name)
        sensor_part = rendered[1:rendered.index('"battery"')]
        check(len(sensor_part) <= 40,
              "%s: the sensor's worst-case fields (%d bytes) fit the 40-byte limit" % (name, len(sensor_part)))

        for key in NEW_KEYS:
            check(conv.get(key) == "%lu",
                  "%s: %r is an unquoted %%lu conversion in the format string (found %r)"
                  % (name, key, conv.get(key)))
            check(isinstance(parsed.get(key), int) and not isinstance(parsed.get(key), bool),
                  "%s: %r parses as an unquoted JSON number" % (name, key))

        check(conv.get(VC_KEY) == "%.2f",
              "%s: %r is an unquoted %%.2f conversion in the format string (found %r)"
              % (name, VC_KEY, conv.get(VC_KEY)))
        check(isinstance(parsed.get(VC_KEY), float),
              "%s: %r parses as an unquoted JSON number" % (name, VC_KEY))

        untrusted_text = rendered.replace(',"timestamp":%s000' % WORST_VALUE["timestamp"], "")
        if name == "occupancy":
            untrusted_text = re.sub(r'"dailyoccupancy":\d+,', "", untrusted_text, count=1)
        untrusted = json.loads(untrusted_text)
        expected_untrusted = [k for k in parsed if k != "timestamp" and
                              not (name == "occupancy" and k == "dailyoccupancy")]
        check("timestamp" not in untrusted and list(untrusted) == expected_untrusted,
              "%s: untrusted payload is valid JSON and omits only trust-gated fields" % name)
        if name == "occupancy":
            check("occupancy" in untrusted and "dailyoccupancy" not in untrusted,
                  "occupancy: untrusted payload keeps occupancy and omits dailyoccupancy")

        string_keys = sorted(k for k, v in parsed.items() if isinstance(v, str))
        check(string_keys == ["key1"],
              "%s: the only string-valued key is still key1 (found %s)"
              % (name, string_keys or "none"))

        for key in ("battery", "key1", "temp", "alerts", "resets", "connecttime", "timestamp"):
            check(key in parsed, "%s: pre-existing key %r is unchanged" % (name, key))

        size = len(rendered) + 1  # snprintf's terminating NUL
        print("       maximum payload: %d bytes incl. NUL (buffer %d, longest key1 %r)"
              % (size, BUFFER_BYTES, longest_context))
        check(size <= BUFFER_BYTES,
              "%s: the maximum payload (%d bytes) fits char data[%d]"
              % (name, size, BUFFER_BYTES))

    print("")
    print("--- the values behind the fields ---")
    check("HAL_Core_Runtime_Info(&rtInfo, nullptr);" in text,
          "lfb comes from HAL_Core_Runtime_Info()")
    check("rtInfo.size = sizeof(rtInfo);" in text,
          "runtime_info_t.size is set to sizeof(runtime_info_t) before the call")
    check("rtInfo.largest_free_block_heap" in text,
          "lfb reads largest_free_block_heap")
    start = text.index("void publishData(time_t stampOverride) {")
    body = text[start:text.index("const char *webhookName", start)]
    check("System.freeMemory()" in body, "fh is System.freeMemory()")
    check(not re.search(r'\\"(occupancy|dailyoccupancy|hourly|daily)\\"', body) and not re.search(r"get_(hourly|daily)Count|get_occupied", body),
          "publishData() names no sensor field: the active sensor supplies them")
    check("AwakeCycles::cycles" in body and "AwakeCycles::sleeps" in body,
          "cyc and slp are the AwakeCycles counters "
          "(cyc >= slp is proven in tests/awake_cycle_counters_test.sh)")
    check("SensorManager::instance().cachedBatteryVoltage(vc)" in body,
          "vc comes from SensorManager::cachedBatteryVoltage()")
    check("float vc = 0.0f;" in body,
          "vc starts at 0.0f, so an implausible or unsampled cell voltage publishes 0.00")
    pir_text = open(PIR).read()
    check("Clock::isTrusted() && !(closeCheck.due &&" in pir_text,
          "dailyoccupancy requires a trusted clock and checks an overdue boundary")
    check("SystemConfig::get_lastDailyCleanup() + 90000 < closeCheck.boundary" in pir_text,
          "dailyoccupancy uses the accepted 25 h missed-close margin")

    print("")
    if failures:
        print("FAILED: %d check(s)" % len(failures))
        return 1
    print("report_payload_fields_test passed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
```

</details>


---

<sub>25s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/pir\_lifecycle/ReportFieldsTime.cpp.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/pir_lifecycle/ReportFieldsTime.cpp`

<details>
<summary>12 lines</summary>

```
#include "persist/SystemConfig.h"
#include "time/Clock.h"
#include "time/DailyBoundary.h"

namespace Clock {
bool isTrusted() { return true; }
}

namespace DailyBoundary {
Result check(time_t) { return {false, 0, 0}; }
}

namespace SystemConfig {
time_t get_lastDailyCleanup() { return 0; }
}
```

</details>


---

<sub>25s</sub>

### `bash`

**Inspect current work-order diff**

`$ git --no-pager diff --stat f240439 -- src tests && git --no-pager diff --numstat f240439 -- src tests && git --no-pager diff f240439 -- src/sensors/PIRSensor.cpp tests/occupancy_report_by_mode_test.cpp tests/report_payload_golden_test.cpp tests/stubs/pir_lifecycle/ReportFieldsTime.cpp`

<details>
<summary>319 lines</summary>

```diff
 src/sensors/PIRSensor.cpp                      | 11 ++-
 tests/occupancy_report_by_mode_test.cpp        | 94 +++++++++++++++++++++++---
 tests/occupancy_report_by_mode_test.sh         |  4 ++
 tests/pir_sensor_lifecycle_test.sh             |  3 +-
 tests/pir_sensor_reset_totals_test.sh          |  3 +-
 tests/report_payload_fields_test.py            | 26 ++++++-
 tests/report_payload_golden_test.cpp           | 47 +++++++++++--
 tests/report_payload_golden_test.sh            |  5 +-
 tests/reset_wiring_test.sh                     |  3 +-
 tests/sensor_wake_source_test.sh               |  3 +-
 tests/stubs/pir_lifecycle/ReportFieldsTime.cpp | 15 ++++
 11 files changed, 191 insertions(+), 23 deletions(-)
8	3	src/sensors/PIRSensor.cpp
86	8	tests/occupancy_report_by_mode_test.cpp
4	0	tests/occupancy_report_by_mode_test.sh
2	1	tests/pir_sensor_lifecycle_test.sh
2	1	tests/pir_sensor_reset_totals_test.sh
23	3	tests/report_payload_fields_test.py
43	4	tests/report_payload_golden_test.cpp
4	1	tests/report_payload_golden_test.sh
2	1	tests/reset_wiring_test.sh
2	1	tests/sensor_wake_source_test.sh
15	0	tests/stubs/pir_lifecycle/ReportFieldsTime.cpp
diff --git a/src/sensors/PIRSensor.cpp b/src/sensors/PIRSensor.cpp
index d16b12a..ebee360 100644
--- a/src/sensors/PIRSensor.cpp
+++ b/src/sensors/PIRSensor.cpp
@@ -3,6 +3,8 @@
 #include "device_pinout.h"
 #include "persist/CurrentReadings.h"
 #include "persist/SystemConfig.h"
+#include "../time/Clock.h"
+#include "../time/DailyBoundary.h"
 
 volatile bool PIRSensor::_motionDetected = false;
 
@@ -24,9 +26,12 @@ void PIRSensor::resetTotals(ResetPeriod period) {
 
 void PIRSensor::reportFields(char* out, size_t len, uint8_t sensorMode) const {
     if (sensorMode == SystemConfig::OCCUPANCY) {
-        snprintf(out, len, "\"occupancy\":%d,\"dailyoccupancy\":%lu,",
-                 CurrentReadings::get_occupied() ? 1 : 0,
-                 (unsigned long)(CurrentReadings::get_totalOccupiedSeconds() / 60UL));
+        snprintf(out, len, "\"occupancy\":%d,", CurrentReadings::get_occupied() ? 1 : 0);
+        const DailyBoundary::Result closeCheck = DailyBoundary::check(Time.now());
+        if (Clock::isTrusted() && !(closeCheck.due && SystemConfig::get_lastDailyCleanup() + 90000 < closeCheck.boundary)) {
+            snprintf(out + strlen(out), len - strlen(out), "\"dailyoccupancy\":%lu,",
+                     (unsigned long)(CurrentReadings::get_totalOccupiedSeconds() / 60UL));
+        }
     } else {
         snprintf(out, len, "\"hourly\":%i,\"daily\":%i,",
                  CurrentReadings::get_hourlyCount(), CurrentReadings::get_dailyCount());
diff --git a/tests/occupancy_report_by_mode_test.cpp b/tests/occupancy_report_by_mode_test.cpp
index ab8e9b8..1130ef0 100644
--- a/tests/occupancy_report_by_mode_test.cpp
+++ b/tests/occupancy_report_by_mode_test.cpp
@@ -46,12 +46,32 @@
 #include "power/ConnectDecision.h"
 #include "power/ConnectivityPolicy.h"
 #include "power/PowerManager.h"
+#include "time/Clock.h"
+#include "time/DailyBoundary.h"
 
 #include <algorithm>
 #include <iostream>
 #include <string>
 #include <vector>
 
+using pin_t = uint16_t;
+enum PinMode { INPUT, OUTPUT, INPUT_PULLDOWN };
+enum PinState { LOW = 0, HIGH = 1 };
+enum InterruptMode { CHANGE, RISING, FALLING };
+#define PIN_INVALID (0xff)
+inline void pinMode(pin_t, PinMode) {}
+inline void digitalWrite(pin_t, int) {}
+inline void attachInterrupt(pin_t, void (*)(), InterruptMode) {}
+inline void detachInterrupt(pin_t) {}
+struct JSONBufferWriter {
+  JSONBufferWriter(char *, size_t) {}
+  void beginObject() {}
+  void endObject() {}
+  size_t dataSize() { return 0; }
+  JSONBufferWriter &name(const char *) { return *this; }
+  template <typename T> JSONBufferWriter &value(T) { return *this; }
+};
+
 namespace StorageHelperRK {
 std::vector<FlushRecord> flushCalls;
 std::vector<size_t> validateSizes;
@@ -61,7 +81,6 @@ int initializeCalls = 0;
 bool publishDiagnosticSafe(const char *, const char *, PublishFlags) { return true; }
 bool isClockTrusted() { return true; }
 namespace Clock {
-enum class Openness { Open, Closed, Unknown };
 bool trusted = true;
 Openness opennessValue = Openness::Open;
 bool isTimeValid() { return true; }
@@ -71,15 +90,14 @@ Openness openness() { return opennessValue; }
 
 // WO-2026-10-29-002: the last close boundary, as DailyBoundary::check() reports it.
 namespace DailyBoundary {
-struct Result {
-  bool due;
-  time_t boundary;
-  uint8_t close;
-};
+bool dueValue = false;
 time_t boundaryValue = 0;
-Result check(time_t) { return {false, boundaryValue, 0}; }
+Result check(time_t) { return {dueValue, boundaryValue, 0}; }
 }  // namespace DailyBoundary
 
+const pin_t intPin = 13, disableModule = 12, ledPower = 11;
+#include "sensors/PIRSensor.cpp"
+
 namespace Config {
 bool configValid = true;
 uint32_t occupancyDebounceMsForRuntime() { return 300000UL; }
@@ -123,7 +141,7 @@ void transitionTo(State next, const char *reason) {
 
 bool ledOn = false;
 uint32_t ledRemainingSec = 0;
-void signalLED(bool on, uint32_t ms = 0) {
+void signalLED(bool on, uint32_t ms) {
   ledOn = on;
   ledRemainingSec = (on && ms) ? ms : 0;  // a timed LED has time remaining, as the real one does
 }
@@ -285,6 +303,9 @@ void arm(const ModeCase &m) {
   CurrentReadings::set_lastOccupancyEvent(0);
   Clock::trusted = true;
   Clock::opennessValue = Clock::Openness::Open;
+  DailyBoundary::dueValue = false;
+  DailyBoundary::boundaryValue = 0;
+  SystemConfig::set_lastDailyCleanup(Time.nowValue);
   Config::configValid = true;
   Time.nowValue = 1750000000;
   millisValue = 1000000;
@@ -822,6 +843,62 @@ void testEndsAtClose() {
   }
 }
 
+void testDailyOccupancyReportTrust() {
+  char fields[48];
+  CurrentReadings::set_occupied(true);
+  CurrentReadings::set_totalOccupiedSeconds(7384);
+
+  auto report = [&]() {
+    PIRSensor::instance().reportFields(fields, sizeof(fields), SystemConfig::OCCUPANCY);
+    return std::string(fields);
+  };
+  auto validWithCallerSuffix = [&]() {
+    return std::string("{") + fields + "\"battery\":0}" ==
+           "{\"occupancy\":1,\"dailyoccupancy\":123,\"battery\":0}";
+  };
+
+  Clock::trusted = false;
+  DailyBoundary::dueValue = false;
+  CHECK(report() == "\"occupancy\":1,", "daily report: untrusted omits dailyoccupancy");
+  CHECK(std::string("{") + fields + "\"battery\":0}" == "{\"occupancy\":1,\"battery\":0}",
+        "daily report: untrusted keeps occupancy and valid caller JSON");
+
+  Clock::trusted = true;
+  CHECK(report() == "\"occupancy\":1,\"dailyoccupancy\":123,",
+        "daily report: trusted normal day keeps dailyoccupancy");
+  CHECK(validWithCallerSuffix(), "daily report: trusted output keeps valid caller JSON");
+
+  DailyBoundary::dueValue = true;
+  DailyBoundary::boundaryValue = Time.nowValue;
+  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 86400);
+  CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
+        "daily report: normal close at the 24 h margin keeps dailyoccupancy");
+  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 90000);
+  CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
+        "daily report: normal close at the 25 h margin keeps dailyoccupancy");
+
+  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 90001);
+  CHECK(report() == "\"occupancy\":1,",
+        "daily report: overdue recovery report omits stale dailyoccupancy");
+
+  DailyBoundary::dueValue = false;
+  SystemConfig::set_lastDailyCleanup(Time.nowValue);
+  CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
+        "daily report: after cleanup carries the fresh dailyoccupancy");
+
+  Clock::trusted = false;
+  CHECK(report() == "\"occupancy\":1,", "daily report: same-day trust blip omits while untrusted");
+  Clock::trusted = true;
+  CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
+        "daily report: same-day trust blip restores dailyoccupancy");
+
+  CurrentReadings::set_hourlyCount(12);
+  CurrentReadings::set_dailyCount(88);
+  PIRSensor::instance().reportFields(fields, sizeof(fields), SystemConfig::COUNTING);
+  CHECK(std::string(fields) == "\"hourly\":12,\"daily\":88,",
+        "daily report: counting-mode bytes are unchanged");
+}
+
 }  // namespace
 
 int main() {
@@ -854,6 +931,7 @@ int main() {
   testConnectedReportsOnce();
   testConnectedEndToEnd();
   testEndsAtClose();
+  testDailyOccupancyReportTrust();
   if (failures != 0) {
     std::cerr << failures << " check(s) failed\n";
     return 1;
diff --git a/tests/report_payload_golden_test.cpp b/tests/report_payload_golden_test.cpp
index f317222..8f79e89 100644
--- a/tests/report_payload_golden_test.cpp
+++ b/tests/report_payload_golden_test.cpp
@@ -23,6 +23,8 @@
 // further down are plain definitions of the real signatures, not private look-alikes.
 #include "persist/CurrentReadings.h"
 #include "persist/SystemConfig.h"
+#include "time/Clock.h"
+#include "time/DailyBoundary.h"
 
 static long g_heap = 0;
 void *operator new(size_t n) { ++g_heap; void *p = malloc(n ? n : 1); if (!p) abort(); return p; }
@@ -36,6 +38,7 @@ struct In {
   uint16_t hourly = 12, daily = 88; uint32_t freeMem = 61234, lfb = 40960, cycles = 5, sleeps = 3;
   const char *name = "my-hook"; bool queued = true;
   bool trusted = true; int trustAfterNow = -1;  // >= 0: trust flips to this when Time.now() is sampled
+  bool boundaryDue = false; time_t boundary = 1791200000; time_t lastDailyCleanup = 1791113600;
   bool built = true; uint8_t stype = 1;  // sensor built at boot (false = closed boot); configured SensorType
 };
 static In in;
@@ -47,7 +50,10 @@ static const char *const cn[NC] = {"Time.now", "Time.minute", "Time.second", "fr
   "get_totalOccupiedSeconds", "get_hourlyCount", "get_dailyCount", "get_internalTempC", "getWebhookName",
   "publish", "setAppBreadcrumb", "SensorSettings::get_sensorType"};
 static int calls[NC];
-struct Clock { static bool isTrusted() { return in.trusted; } };
+namespace Clock { bool isTrusted() { return in.trusted; } }
+namespace DailyBoundary {
+Result check(time_t) { return {in.boundaryDue, in.boundary, 22}; }
+}
 
 // Device OS values (lib/StorageHelperRK/automated-test/UnitTestLib/Particle.h:203-206).
 struct PublishFlags { uint8_t v; constexpr PublishFlags(uint8_t x = 0) : v(x) {} };
@@ -76,6 +82,7 @@ struct SensorManager { static SensorManager &instance() { static SensorManager s
 namespace SystemConfig {
   uint8_t get_sensorMode() { ++calls[MODE]; return in.mode; }
   uint16_t get_lastConnectionDuration() { ++calls[CONN]; return in.conn; }
+  time_t get_lastDailyCleanup() { return in.lastDailyCleanup; }
   namespace SensorSettings { uint8_t get_sensorType() { ++calls[STYPE]; return in.stype; } } }
 namespace RecoveryState { static int8_t get_alertCode() { ++calls[ALERT]; return in.alert; }
   static uint8_t get_resetCount() { ++calls[RESETS]; return in.resets; } }
@@ -165,7 +172,11 @@ int main(int argc, char **argv) {
     const bool queued = run(vec.in.stamp);
     const long heapUsed = g_heap - heap0;
     int expect[NC]; for (int &e : expect) e = 1;
-    expect[OCC] = expect[TOTOCC] = in.mode == 1; expect[HOURLY] = expect[DAILY] = in.mode != 1;
+    expect[NOW] = in.mode == 1 ? 2 : 1;
+    expect[OCC] = in.mode == 1;
+    expect[TOTOCC] = in.mode == 1 && in.trusted &&
+                     !(in.boundaryDue && in.lastDailyCleanup + 90000 < in.boundary);
+    expect[HOURLY] = expect[DAILY] = in.mode != 1;
     // The factory is only consulted (type read first) when no sensor was built; it errors once per unimplemented type.
     expect[STYPE] = !in.built;
     for (int c = 0; c < NC; c++) if (calls[c] != expect[c]) { printf("FAIL %s: %s called %d times\n", vec.id.c_str(), cn[c], calls[c]); fails++; }
@@ -174,16 +185,44 @@ int main(int argc, char **argv) {
       printf("FAIL %s: name/flags/return/length/heap (%p f1=%u f2=%u len=%zu heap=%ld)\n", vec.id.c_str(), (const void *)obs.name, obs.f1, obs.f2, obs.len, heapUsed); fails++; }
     char head[160]; snprintf(head, sizeof head, "%s|%s|%u|%u|%zu|%d|", vec.id.c_str(), obs.name, obs.f1, obs.f2, obs.len, queued);
     got.push_back(std::string(head) + obs.data);
-    // Untrusted clock: the same report minus the ,"timestamp":...000 member, in every mode and with stampOverride.
+    // Untrusted clock: no timestamp in any mode, and no daily total in occupancy mode.
     std::string trustedData = obs.data;
     const size_t at = trustedData.rfind(",\"timestamp\":");
     const bool truncated = trustedData.back() != '}';  // the 1e29+ temp sweep overflows 255 bytes; nothing to strip
     in.trusted = false; obs = Obs{};
     run(vec.in.stamp);
+    std::string expectedUntrusted = trustedData;
+    if (in.mode == SystemConfig::OCCUPANCY) {
+      const size_t daily = expectedUntrusted.find("\"dailyoccupancy\":");
+      if (daily != std::string::npos) expectedUntrusted.erase(daily, expectedUntrusted.find(',', daily) - daily + 1);
+    }
+    const size_t stamp = expectedUntrusted.rfind(",\"timestamp\":");
+    if (stamp != std::string::npos) expectedUntrusted.erase(stamp, expectedUntrusted.size() - stamp - 1);
     if (truncated ? strstr(obs.data, "timestamp") != nullptr : at == std::string::npos ||
-        std::string(obs.data) != trustedData.substr(0, at) + "}" || strstr(obs.data, "timestamp")) {
+        std::string(obs.data) != expectedUntrusted || strstr(obs.data, "timestamp") ||
+        (in.mode == SystemConfig::OCCUPANCY && strstr(obs.data, "dailyoccupancy"))) {
       printf("FAIL %s: untrusted payload %s\n", vec.id.c_str(), obs.data); fails++; }
   }
+  // Daily totals are present on normal trusted reports, including 24 h and 25 h close margins;
+  // omitted on the stale recovery report; and present again after cleanup or a same-day trust blip.
+  auto checkDaily = [&](const char *id, bool trusted, bool due, time_t age, bool expected) {
+    in = In(); in.mode = SystemConfig::OCCUPANCY; in.trusted = trusted; in.boundaryDue = due;
+    in.lastDailyCleanup = in.boundary - age; obs = Obs{};
+    SensorManager::instance()._sensor = &PIRSensor::instance();
+    run(0);
+    const bool present = strstr(obs.data, "\"dailyoccupancy\":") != nullptr;
+    if (present != expected || !strstr(obs.data, "\"occupancy\":1")) {
+      printf("FAIL %s: %s\n", id, obs.data); fails++;
+    }
+  };
+  checkDaily("daily_untrusted", false, false, 0, false);
+  checkDaily("daily_normal", true, false, 0, true);
+  checkDaily("daily_close_86400", true, true, 86400, true);
+  checkDaily("daily_close_90000", true, true, 90000, true);
+  checkDaily("daily_recovery", true, true, 90001, false);
+  checkDaily("daily_after_cleanup", true, false, 0, true);
+  checkDaily("daily_blip_untrusted", false, false, 0, false);
+  checkDaily("daily_blip_trusted", true, false, 0, true);
   // Trust changing within one call (a cloud sync lands between the time sample and the check): no timestamp either way.
   for (int before = 0; before < 2; before++) for (int m = 0; m < 3; m++) {
     in = In(); in.mode = m; in.trusted = before; in.trustAfterNow = !before; obs = Obs{};
diff --git a/tests/stubs/pir_lifecycle/ReportFieldsTime.cpp b/tests/stubs/pir_lifecycle/ReportFieldsTime.cpp
new file mode 100644
index 0000000..8d1b6fd
--- /dev/null
+++ b/tests/stubs/pir_lifecycle/ReportFieldsTime.cpp
@@ -0,0 +1,15 @@
+#include "persist/SystemConfig.h"
+#include "time/Clock.h"
+#include "time/DailyBoundary.h"
+
+namespace Clock {
+bool isTrusted() { return true; }
+}
+
+namespace DailyBoundary {
+Result check(time_t) { return {false, 0, 0}; }
+}
+
+namespace SystemConfig {
+time_t get_lastDailyCleanup() { return 0; }
+}
<shellId: 1 completed with exit code 0>
```

</details>


---

<sub>37s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy\_report\_by\_mode\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.sh (lines 1-100)`

<details>
<summary>85 lines</summary>

```
#!/bin/zsh
set -euo pipefail

# WO-2026-10-07-004: every occupancy change (start or end) reports right away
# when the mode in use is INTERMITTENT_KEEP_ALIVE or CONNECTED, and in no other
# mode (INTERMITTENT, DISCONNECTED and a battery-downgraded KEEP_ALIVE wait for
# the scheduled report). A change is reported once, on every Report path.
#
# The blocks of the real sources that make the decision are extracted
# byte-for-byte (see occupancy_report_by_mode_test.cpp for the list and the
# host limits). A separate step re-reads src/ and fails if any extracted block
# differs from it. The blocks of handleSleepingState() and
# handleReportingState() are emitted in their real source order, so a block
# moved in src/ changes the behaviour the test drives.
# Set OCC_REPORT_SRC_ROOT to a copy of src/ to test a mutant; the clean run
# below then rebuilds the test against deliberately broken copies and each one
# must make the *targeted* checks FAIL at run time (a mutant that does not
# compile is a broken mutation, not a caught one).

repo_root="${0:A:h:h}"
work="$(mktemp -d "${TMPDIR:-/tmp}/occupancy_report_by_mode.XXXXXX")"
trap 'rm -rf "$work"' EXIT

extract_and_build() {
  # $1 = src root, $2 = work dir, $3 = binary
  local src_root="$1" dir="$2" binary="$3"
  mkdir -p "$dir"
  python3 - "$src_root" "$dir" > "$dir/flags.txt" <<'PY'
import glob
import json
import re
import sys

src_root, out_dir = sys.argv[1], sys.argv[2]


def read(rel):
    return open(f"{src_root}/{rel}").read()


def scrub(text):
    """Blank out comments and string/char literals, preserving offsets."""
    out = list(text)
    i, n = 0, len(text)
    while i < n:
        c = text[i]
        if c == '/' and i + 1 < n and text[i + 1] == '/':
            while i < n and text[i] != '\n':
                out[i] = ' '
                i += 1
        elif c == '/' and i + 1 < n and text[i + 1] == '*':
            while i < n and not (text[i] == '*' and i + 1 < n and text[i + 1] == '/'):
                if text[i] != '\n':
                    out[i] = ' '
                i += 1
            for j in range(i, min(i + 2, n)):
                out[j] = ' '
            i += 2
        elif c in '"\'':
            quote = c
            out[i] = ' '
            i += 1
            while i < n and text[i] != quote:
                if text[i] == '\\':
                    out[i] = ' '
                    i += 1
                if i < n and text[i] != '\n':
                    out[i] = ' '
                i += 1
            if i < n:
                out[i] = ' '
                i += 1
        else:
            i += 1
    return "".join(out)


def die(msg):
    sys.exit("EXTRACT_FAILED: " + msg)


class Src:
    def __init__(self, rel):
        self.rel = rel
        self.text = read(rel)
        self.scrubbed = scrub(self.text)

    def find(self, needle, start=0, required=True):
        idx = self.text.find(needle, start)
        if idx < 0 and required:
            die(f"{needle!r} not found in {self.rel}")
        return idx

    def find_code(self, needle, start=0):
        """First occurrence outside comments and string literals."""
        idx = self.scrubbed.find(needle, start)
        if idx < 0:
            die(f"{needle!r} not found as code in {self.rel}")
        return idx
```

</details>


---

<sub>37s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy\_report\_by\_mode\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.sh (lines 100-220)`

<details>
<summary>104 lines</summary>

```

    def close_of(self, open_idx):
        depth = 0
        for i in range(open_idx, len(self.scrubbed)):
            if self.scrubbed[i] == '{':
                depth += 1
            elif self.scrubbed[i] == '}':
                depth -= 1
                if depth == 0:
                    return i
        die(f"unbalanced braces in {self.rel}")

    def open_after(self, idx):
        o = self.scrubbed.find('{', idx)
        if o < 0:
            die(f"no opening brace after offset {idx} in {self.rel}")
        return o

    def stmt(self, needle, start=0, with_else=False, semicolon=False):
        """Offsets of the brace statement beginning at needle, plus its else branch."""
        s = self.find(needle, start)
        end = self.close_of(self.open_after(s))
        if with_else:
            tail = re.match(r"\s*else\s*\{", self.scrubbed[end + 1:])
            if tail:
                end = self.close_of(end + 1 + tail.end() - 1)
        if semicolon and self.scrubbed[end + 1:end + 2] == ';':
            end += 1
        return s, end


manifest = []


def emit(name, src, start, end):
    """Write src.text[start..end] (inclusive) byte-for-byte as one include file."""
    with open(f"{out_dir}/{name}", "w") as f:
        f.write(src.text[start:end + 1])
    manifest.append([name, src.rel, start, end + 1])


def write(name, body):
    open(f"{out_dir}/{name}", "w").write(body + "\n")


common = Src("state/State_Common.h")
modes = Src("state/State_Modes.cpp")
idle = Src("state/State_Idle.cpp")
sleep = Src("state/State_Sleep.cpp")
report = Src("state/State_Report.cpp")

# --- State_Common.h: the predicate and the real close/debounce helpers --------
s, e = common.stmt("inline bool reportsOccupancyChangesNow() {")
emit("extracted_predicate.inc", common, s, e)
s, e = common.stmt("inline bool occupancyIgnoredWhenClosed() {")
emit("extracted_gate.inc", common, s, e)
s, e = common.stmt("struct OccupancyCloseResult {", semicolon=True)
emit("extracted_close_1.inc", common, s, e)
s, e = common.stmt("inline uint32_t occupancyDebounceMs() {")
# WO-2026-11-03-004: debounceRemainingMs() follows occupancyDebounceMs() and is extracted with it.
s2, e2 = common.stmt("inline uint32_t debounceRemainingMs() {", e)
if common.text[e + 1:s2].count("inline") != 0:
    die("debounceRemainingMs() must directly follow occupancyDebounceMs()")
emit("extracted_close_2.inc", common, s, e2)
s, e = common.stmt("inline OccupancyCloseResult closeOccupancySessionSafely(const char *path, time_t closeAt = Time.now()) {")
emit("extracted_close_3.inc", common, s, e)

# --- State_Modes.cpp: the main-loop handler (unmodified; the test stubs SensorManager)
s, e = modes.stmt("void updateOccupancyState() {")
emit("extracted_modes_update.inc", modes, s, e)
s, e = modes.stmt("void handleOccupancyMode() {")
emit("extracted_modes_handle.inc", modes, s, e)

# --- State_Idle.cpp: the head of handleIdleState(), through the consumer ------
fn = idle.find("void handleIdleState() {")
fn_open = idle.open_after(fn)
occ_start, occ_end = idle.stmt("if (SystemConfig::get_sensorMode() == SystemConfig::OCCUPANCY) {", fn_open)
head_end = occ_end
consumer = re.match(r"\s*(//[^\n]*\n\s*)*if \(session\.occupancyChangeTriggered\) \{", idle.text[occ_end + 1:])
idle_consumer_present = 0
if consumer:
    c_start = occ_end + 1 + consumer.end() - len("if (session.occupancyChangeTriggered) {")
    head_end = idle.close_of(idle.open_after(c_start))
    idle_consumer_present = 1
emit("extracted_idle_head.inc", idle, fn_open + 1, head_end)

# Order: the consumer follows the occupancy block and precedes the park-closed sleep.
idle_order_ok = 0
if idle_consumer_present:
    park = idle.find('"park closed"', fn_open)
    idle_order_ok = int(occ_end < c_start < park)

# --- State_Sleep.cpp: the blocks of handleSleepingState(), in source order -----
sfn = sleep.find("void handleSleepingState() {")
decl = sfn
reset_end = sleep.find("SleepTeardown::guardLostTimestamp();", decl)
teardown_site = sleep.find("if (SleepTeardown::run(", decl)
wake_site = sleep.find("if (sleepAndResume(", sfn)
sar = sleep.find("bool sleepAndResume(")
if sleep.text.count("bool sleepAndResume(") != 1:
    die("State_Sleep.cpp: sleepAndResume() not found once")
sar_end = sleep.text.find("\n}\n", sar)
if sleep.text.count("bool pirWake = sensorCanWake && (wakePin == sensorWake.pin);") != 1 or \
        "bool pirWake = sensorCanWake && (wakePin == sensorWake.pin);" not in sleep.text[sar:sar_end]:
    die("sleepAndResume() lost the pirWake classification")
# WO-2026-10-22-001: the handler passes the wake classification to postWakeRouting(), once, after sleepAndResume().
route_call = "postWakeRouting(wake.pirWake, wake.buttonWake, wake.timerWake, wake.wakeReasonLabel);"
if sleep.text.count(route_call) != 1 or sleep.text.find(route_call) < wake_site:
    die("the handler's postWakeRouting( call must follow the sleepAndResume( call, once, with the wake fields in order")
route = sleep.find("static void postWakeRouting(bool pirWake, bool buttonWake, bool timerWake, const char *wakeReasonLabel) {")
route_end = sleep.close_of(sleep.open_after(route))
if sleep.text.count("processSleepWakeEvent(") != 1 or not route < sleep.find("if (processSleepWakeEvent(pirWake)) return;", route) < route_end:
    die("postWakeRouting() must call processSleepWakeEvent(pirWake) once, and return when it transitions")

sleep_segments = []
pend_idx = sleep.find("if (session.occupancyChangeTriggered", sfn, required=False)
sleep_consumer_present = int(pend_idx >= 0)
sleep_consumer_gated = 0
sleep_below_reset = 0
if pend_idx >= 0:
    ps, pe = sleep.stmt("if (session.occupancyChangeTriggered", sfn)
```

</details>


---

<sub>37s</sub>

### `rg`

**PIRSensor.cpp|c\\+\\+|compile**

`"PIRSensor.cpp|c\+\+|compile" (tests/occupancy_report_by_mode_test.sh)`

<details>
<summary>32 matches</summary>

```
[grep content: 30 matches across 1 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests; delimited groups]

occupancy_report_by_mode_test.sh (30 match(es)):
  15- # Set OCC_REPORT_SRC_ROOT to a copy of src/ to test a mutant; the clean run
  16- # below then rebuilds the test against deliberately broken copies and each one
  17- # must make the *targeted* checks FAIL at run time (a mutant that does not
  18: # compile is a broken mutation, not a caught one).
  19- 
  20- repo_root="${0:A:h:h}"
  21- work="$(mktemp -d "${TMPDIR:-/tmp}/occupancy_report_by_mode.XXXXXX")"
  260- # --- State_Report.cpp: the blocks of handleReportingState(), in source order ---
  261- rfn = report.find("void handleReportingState() {")
  262- pub = report.find("publishData(due ? boundary - 1 : 0);", rfn)
  263: take = re.compile(
  264-     r"const bool occupancyChangeTriggered = session\.occupancyChangeTriggered;"
  265-     r"(?:[ \t]*\n[ \t]*session\.occupancyChangeTriggered = false;)?").search(report.text, rfn)
  266- if not take:
  353- sys.exit(1 if bad else 0)
  354- PY
  355- 
  356:   clang++ -std=c++17 -Wall -Wextra -pedantic -Wno-tautological-constant-out-of-range-compare -Wno-format \
  357-     $(cat "$dir/flags.txt") \
  358-     -I"$dir" \
  359-     -I"$repo_root/tests/stubs/connection_mode_overrides" \
  541-   "if (start < boundary) closeAt" "closeAt"
  542- mutate_and_expect_failure "clamp with start <= boundary" "close: (close 24|a session with start == boundary)" "state/State_Common.h" \
  543-   "if (start < boundary) closeAt" "if (start <= boundary) closeAt"
  544: mutate_and_expect_failure "daily total ignores clock trust" "daily report: untrusted" "sensors/PIRSensor.cpp" \
  545-   "Clock::isTrusted() && " ""
  546: mutate_and_expect_failure "daily total ignores overdue close" "daily report: overdue recovery" "sensors/PIRSensor.cpp" \
  547-   "closeCheck.due && " "false && "
  548- 
  549- echo "occupancy_report_by_mode_test: clean run passed and all mutations detected"
```

</details>


---

<sub>37s</sub>

### `bash`

**Confirm current source and budget baseline**

`$ git --no-pager show d842cce:src/sensors/PIRSensor.cpp | sed -n '1,80p'; printf '\nBASE NUMSTAT\n'; git --no-pager diff f240439 --numstat -- src/`

<details>
<summary>38 lines</summary>

```
// src/PIRSensor.cpp
#include "sensors/PIRSensor.h"
#include "device_pinout.h"
#include "persist/CurrentReadings.h"
#include "persist/SystemConfig.h"
#include "../time/Clock.h"
#include "../time/DailyBoundary.h"

volatile bool PIRSensor::_motionDetected = false;

// Static ISR handler
void PIRSensor::pirISR() {
    _motionDetected = true;
}

void PIRSensor::resetTotals(ResetPeriod period) {
    CurrentReadings::set_hourlyCount(0);
    if (period == ResetPeriod::Daily) {
        CurrentReadings::set_dailyCount(0);
        CurrentReadings::set_occupied(false);
        CurrentReadings::set_lastOccupancyEvent(0);
        CurrentReadings::set_occupancyStartTime(0);
        CurrentReadings::set_totalOccupiedSeconds(0);
    }
}

void PIRSensor::reportFields(char* out, size_t len, uint8_t sensorMode) const {
    if (sensorMode == SystemConfig::OCCUPANCY) {
        snprintf(out, len, "\"occupancy\":%d,", CurrentReadings::get_occupied() ? 1 : 0);
        const DailyBoundary::Result closeCheck = DailyBoundary::check(Time.now());
        if (Clock::isTrusted() && !(closeCheck.due && SystemConfig::get_lastDailyCleanup() + 90000 < closeCheck.boundary)) {
            snprintf(out + strlen(out), len - strlen(out), "\"dailyoccupancy\":%lu,",
                     (unsigned long)(CurrentReadings::get_totalOccupiedSeconds() / 60UL));
        }
    } else {
        snprintf(out, len, "\"hourly\":%i,\"daily\":%i,",
                 CurrentReadings::get_hourlyCount(), CurrentReadings::get_dailyCount());
    }
}

BASE NUMSTAT
8	3	src/sensors/PIRSensor.cpp
<shellId: 2 completed with exit code 0>
```

</details>


---

<sub>40s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy\_report\_by\_mode\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.sh (lines 345-370)`

<details>
<summary>25 lines</summary>

```
src_root, out_dir = sys.argv[1], sys.argv[2]
bad = 0
for name, rel, start, end in json.load(open(f"{out_dir}/manifest.json")):
    src = open(f"{src_root}/{rel}").read()
    block = open(f"{out_dir}/{name}").read()
    if block != src[start:end] or block not in src:
        print(f"COPY_MISMATCH: {name} differs from {rel}[{start}:{end}]", file=sys.stderr)
        bad += 1
sys.exit(1 if bad else 0)
PY

  clang++ -std=c++17 -Wall -Wextra -pedantic -Wno-tautological-constant-out-of-range-compare -Wno-format \
    $(cat "$dir/flags.txt") \
    -I"$dir" \
    -I"$repo_root/tests/stubs/connection_mode_overrides" \
    -I"$repo_root/tests/stubs/persistence_backend" \
    -I"$src_root" \
    "$repo_root/tests/occupancy_report_by_mode_test.cpp" \
    "$src_root/MyPersistentData.cpp" \
    "$src_root/power/BatteryAuthorityCommand.cpp" \
    "$src_root/power/PowerManager.cpp" \
    "$src_root/power/ConnectDecision.cpp" \
    "$src_root/power/BatteryAuthority.cpp" \
    "$src_root/reporting/BatteryTierGuard.cpp" \
    "$src_root/power/PowerTier.cpp" \
    "$src_root/power/BatteryHealth.cpp" \
```

</details>


---

<sub>40s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy\_report\_by\_mode\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.sh (lines 470-555)`

<details>
<summary>78 lines</summary>

```
  "$sleep_pending" "" \
  "  if (cloudGatePass(useNetworkStandbyEffective)) return;
" "  if (cloudGatePass(useNetworkStandbyEffective)) return;
$sleep_pending"
# WO-2026-10-21-004: the teardown marker is the handler's SleepTeardown::run( call (the Wi-Fi guard's radio
# requests now live in wifiOffGuardPass()), so a check moved below the teardown must still fail.
mutate_and_expect_failure "sleep check moved below the teardown" "sits before System.sleep\\(\\)|teardown:" "state/State_Sleep.cpp" \
  "$sleep_pending" "" \
  "  setAppBreadcrumb(23); // BREADCRUMB_SLEEP_GATE_DONE" "$sleep_pending  setAppBreadcrumb(23); // BREADCRUMB_SLEEP_GATE_DONE"
mutate_and_expect_failure "sleep check moved below sleepAndResume" "soak:" "state/State_Sleep.cpp" \
  "$sleep_pending" "" \
  "  WakeContext wake;
  if (sleepAndResume(wakeInSeconds, useNetworkStandby, sleepReason, wake)) return;
" "  WakeContext wake;
  if (sleepAndResume(wakeInSeconds, useNetworkStandby, sleepReason, wake)) return;
$sleep_pending"
# WO-2026-10-22-001: the wake's LED-timeout close must run before the PIR event is processed.
mutate_and_expect_failure "PIR event processed before the debounce close" "wake pir\\+end:" "state/State_Modes.cpp" \
  "    if (SystemConfig::get_sensorMode() == SystemConfig::OCCUPANCY && (signalLEDStatus() || (session.pieceUntrusted && CurrentReadings::get_occupied())) && debounceRemainingMs() == 0) {" \
  "    if (false) {" \
  "        CurrentReadings::set_lastOccupancyEvent(millis());
      }
    }
  return false;
}" \
  "        CurrentReadings::set_lastOccupancyEvent(millis());
      }
    }
    if (SystemConfig::get_sensorMode() == SystemConfig::OCCUPANCY && (signalLEDStatus() || (session.pieceUntrusted && CurrentReadings::get_occupied())) && debounceRemainingMs() == 0) {
      const bool reportNow = reportsOccupancyChangesNow();
      const OccupancyCloseResult closeResult = closeOccupancySessionSafely(\"sleep\");
      signalLED(false);
      if (reportNow && !closeResult.stillOpen) {
        session.occupancyChangeTriggered = true;
        transitionTo(REPORTING_STATE, \"sleep-occupancy-debounce-report\");
        return true;
      }
    }
  return false;
}"
# WO-2026-11-03-006: the wake close of an open untrusted piece must not depend on the LED.
mutate_and_expect_failure "wake close gated on the LED for an untrusted piece" "untrusted piece, LED low:" "state/State_Modes.cpp" \
  "(signalLEDStatus() || (session.pieceUntrusted && CurrentReadings::get_occupied()))" \
  "signalLEDStatus()"
mutate_and_expect_failure "connected clear restored, entry take removed" "norepeat:" "state/State_Report.cpp" \
  "$entry_take" "  const bool occupancyChangeTriggered = session.occupancyChangeTriggered;
" \
  "    in.occupancyChange = occupancyChangeTriggered;
" "    in.occupancyChange = occupancyChangeTriggered;
    if (!serviceRequestTriggered && occupancyChangeTriggered) session.occupancyChangeTriggered = false;
" \
  '    transitionTo(IDLE_STATE, "already connected");' '    session.occupancyChangeTriggered = false;
    transitionTo(IDLE_STATE, "already connected");'

gate_old="return Clock::openness() == Clock::Openness::Closed;"
# WO-2026-10-29-002: occupancy ends at the close.
mutate_and_expect_failure "gate removed" "close: (an awake detection after|a PIR wake after)" "state/State_Common.h" \
  "$gate_old" "return false;"
mutate_and_expect_failure "gate on != Open" "close: unknown:" "state/State_Common.h" \
  "$gate_old" "return Clock::openness() != Clock::Openness::Open;"
mutate_and_expect_failure "awake gate site removed" "close: an awake detection after" "state/State_Modes.cpp" \
  "if (SensorManager::instance().loop() && !occupancyIgnoredWhenClosed()) {" "if (SensorManager::instance().loop()) {"
mutate_and_expect_failure "wake gate site removed" "close: a PIR wake after" "state/State_Modes.cpp" \
  "        if (occupancyIgnoredWhenClosed()) {
          Log.info(\"OCCUPANCY pir-wake ignored: closed\");
          return false;
        }
" ""
mutate_and_expect_failure "credit clamp dropped" "close: (an awake|a wake) debounce expiring after the boundary" "state/State_Common.h" \
  "		if (start < boundary) closeAt = std::min(closeAt, boundary);" "		(void)boundary;"
mutate_and_expect_failure "clamp without start < boundary" "close: (close 24|a session with start == boundary)" "state/State_Common.h" \
  "if (start < boundary) closeAt" "closeAt"
mutate_and_expect_failure "clamp with start <= boundary" "close: (close 24|a session with start == boundary)" "state/State_Common.h" \
  "if (start < boundary) closeAt" "if (start <= boundary) closeAt"
mutate_and_expect_failure "daily total ignores clock trust" "daily report: untrusted" "sensors/PIRSensor.cpp" \
  "Clock::isTrusted() && " ""
mutate_and_expect_failure "daily total ignores overdue close" "daily report: overdue recovery" "sensors/PIRSensor.cpp" \
  "closeCheck.due && " "false && "

echo "occupancy_report_by_mode_test: clean run passed and all mutations detected"
```

</details>


---

<sub>40s</sub>

### `rg`

**ReportFieldsTime.cpp|pir\_lifecycle**

`"ReportFieldsTime.cpp|pir_lifecycle" in *.sh (tests)`

<details>
<summary>32 matches</summary>

```
[grep content: 13 matches across 4 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests; delimited groups]

reset_wiring_test.sh (2 match(es)):
  50- print("ok: initialize() keeps the full reset; both declarations default to true")
  51- PY
  52: c++ -std=c++17 -Wall -Wextra -I"$work" -I"$tests_dir/stubs/pir_lifecycle" -I"$src_dir" -I"$repo_root/src" \
  53-   "$tests_dir/reset_wiring_test.cpp" "$src_dir/sensors/PIRSensor.cpp" \
  54:   "$tests_dir/stubs/pir_lifecycle/ReportFieldsTime.cpp" -o "$work/bin"
  55- "$work/bin"
  56- [[ -n "${RESET_WIRING_SRC_DIR:-}" ]] && exit 0

pir_sensor_lifecycle_test.sh (2 match(es)):
  13- 
  14- clang++ -std=c++17 -Wall -Wextra -pedantic \
  15:   -I"$tests_dir/stubs/pir_lifecycle" -I"$src_dir" -I"$repo_root/src" \
  16-   "$tests_dir/pir_sensor_lifecycle_test.cpp" "$src_dir/sensors/PIRSensor.cpp" \
  17:   "$tests_dir/stubs/pir_lifecycle/ReportFieldsTime.cpp" -o "$work/bin"
  18- "$work/bin"

pir_sensor_reset_totals_test.sh (2 match(es)):
  23- open(sys.argv[2], "w").write("\n".join(c for c in calls if "lastCountTime" not in c) + "\n")
  24- PY
  25:   c++ -std=c++17 -Wall -Wextra -pedantic -I"$tests_dir/stubs/pir_lifecycle" -I"$s" -I"$repo_root/src" \
  26-     "$tests_dir/pir_sensor_reset_totals_test.cpp" "$s/sensors/PIRSensor.cpp" \
  27:     "$tests_dir/stubs/pir_lifecycle/ReportFieldsTime.cpp" -o "$work/bin"
  28-   "$work/bin" "$work/central.txt" || return 1
  29-   # WO-2026-10-15-002: every resetTotals( outside its declarations and the PIR definition is a caller,

sensor_wake_source_test.sh (7 match(es)):
  29- open(f"{out}/gen_active_sensor.inc", "w").write(mgr[i:mgr.index("\n}\n", i) + 3])
  30- PY
  31: c++ -std=c++17 -Wall -Wextra -I"$work" -I"$tests_dir/stubs/pir_lifecycle" -I"$src_dir" -I"$repo_root/src" \
  32-   "$tests_dir/sensor_wake_source_test.cpp" "$src_dir/sensors/PIRSensor.cpp" \
  33:   "$tests_dir/stubs/pir_lifecycle/ReportFieldsTime.cpp" -o "$work/bin"
  34- "$work/bin"
  35- [[ -n "${WAKE_SRC_DIR:-}" ]] && exit 0
```

</details>


---

<sub>48s</sub>

### `apply_patch`

<details>
<summary>Arguments</summary>

```json
"*** Begin Patch\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/sensors/PIRSensor.cpp\n@@\n #include \"device_pinout.h\"\n #include \"persist/CurrentReadings.h\"\n #include \"persist/SystemConfig.h\"\n-#include \"../time/Clock.h\"\n #include \"../time/DailyBoundary.h\"\n@@\n         snprintf(out, len, \"\\\"occupancy\\\":%d,\", CurrentReadings::get_occupied() ? 1 : 0);\n         const DailyBoundary::Result closeCheck = DailyBoundary::check(Time.now());\n-        if (Clock::isTrusted() && !(closeCheck.due && SystemConfig::get_lastDailyCleanup() + 90000 < closeCheck.boundary)) {\n+        if (closeCheck.boundary != 0 &&\n+            !(closeCheck.due && SystemConfig::get_lastDailyCleanup() + 90000 < closeCheck.boundary)) {\n             snprintf(out + strlen(out), len - strlen(out), \"\\\"dailyoccupancy\\\":%lu,\",\n                      (unsigned long)(CurrentReadings::get_totalOccupiedSeconds() / 60UL));\n         }\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp\n@@\n namespace Clock {\n bool trusted = true;\n+int isTrustedCalls = 0;\n Openness opennessValue = Openness::Open;\n bool isTimeValid() { return true; }\n-bool isTrusted() { return trusted; }\n+bool isTrusted() {\n+  ++isTrustedCalls;\n+  return trusted;\n+}\n Openness openness() { return opennessValue; }\n }  // namespace Clock\n \n // WO-2026-10-29-002: the last close boundary, as DailyBoundary::check() reports it.\n namespace DailyBoundary {\n bool dueValue = false;\n time_t boundaryValue = 0;\n-Result check(time_t) { return {dueValue, boundaryValue, 0}; }\n+bool trustAfterCheck = false;\n+Result check(time_t) {\n+  const Result result = {dueValue, boundaryValue, 0};\n+  if (trustAfterCheck) Clock::trusted = true;\n+  return result;\n+}\n }  // namespace DailyBoundary\n@@\n   Clock::trusted = true;\n+  Clock::isTrustedCalls = 0;\n   Clock::opennessValue = Clock::Openness::Open;\n   DailyBoundary::dueValue = false;\n   DailyBoundary::boundaryValue = 0;\n+  DailyBoundary::trustAfterCheck = false;\n@@\n   Clock::trusted = false;\n   DailyBoundary::dueValue = false;\n+  DailyBoundary::boundaryValue = 0;\n   CHECK(report() == \"\\\"occupancy\\\":1,\", \"daily report: untrusted omits dailyoccupancy\");\n   CHECK(std::string(\"{\") + fields + \"\\\"battery\\\":0}\" == \"{\\\"occupancy\\\":1,\\\"battery\\\":0}\",\n         \"daily report: untrusted keeps occupancy and valid caller JSON\");\n \n   Clock::trusted = true;\n+  DailyBoundary::boundaryValue = Time.nowValue - 3600;\n   CHECK(report() == \"\\\"occupancy\\\":1,\\\"dailyoccupancy\\\":123,\",\n         \"daily report: trusted normal day keeps dailyoccupancy\");\n   CHECK(validWithCallerSuffix(), \"daily report: trusted output keeps valid caller JSON\");\n@@\n   DailyBoundary::dueValue = false;\n+  DailyBoundary::boundaryValue = Time.nowValue;\n   SystemConfig::set_lastDailyCleanup(Time.nowValue);\n   CHECK(report().find(\"\\\"dailyoccupancy\\\":123,\") != std::string::npos,\n         \"daily report: after cleanup carries the fresh dailyoccupancy\");\n \n   Clock::trusted = false;\n+  DailyBoundary::boundaryValue = 0;\n   CHECK(report() == \"\\\"occupancy\\\":1,\", \"daily report: same-day trust blip omits while untrusted\");\n   Clock::trusted = true;\n+  DailyBoundary::boundaryValue = Time.nowValue;\n   CHECK(report().find(\"\\\"dailyoccupancy\\\":123,\") != std::string::npos,\n         \"daily report: same-day trust blip restores dailyoccupancy\");\n \n+  Clock::trusted = false;\n+  Clock::isTrustedCalls = 0;\n+  DailyBoundary::dueValue = false;\n+  DailyBoundary::boundaryValue = 0;\n+  DailyBoundary::trustAfterCheck = true;\n+  CurrentReadings::set_totalOccupiedSeconds(86331);\n+  CHECK(report() == \"\\\"occupancy\\\":1,\",\n+        \"daily report: check-time untrusted transition omits stale dailyoccupancy\");\n+  CHECK(Clock::trusted, \"daily report: transition stub makes the clock trusted after check\");\n+  CHECK(Clock::isTrustedCalls == 0,\n+        \"daily report: reportFields does not consult Clock::isTrusted after check\");\n+  DailyBoundary::trustAfterCheck = false;\n+\n   CurrentReadings::set_hourlyCount(12);\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/pir_lifecycle/ReportFieldsTime.cpp\n@@\n #include \"persist/SystemConfig.h\"\n-#include \"time/Clock.h\"\n #include \"time/DailyBoundary.h\"\n \n-namespace Clock {\n-bool isTrusted() { return true; }\n-}\n-\n namespace DailyBoundary {\n-Result check(time_t) { return {false, 0, 0}; }\n+Result check(time_t) { return {false, 1, 0}; }\n }\n*** End Patch\n"
```

</details>

```
Modified 3 file(s): /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/sensors/PIRSensor.cpp, /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp, /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/pir_lifecycle/ReportFieldsTime.cpp
```


---

<sub>1m 1s</sub>

### Copilot

The core predicate is now driven solely by the `DailyBoundary::Result`. I’m aligning the behavioral vectors with the dispatch’s exact 86,398/89,998/90,000/691,198-second cases and replacing the obsolete trust-call mutant with all six required predicate mutants.

---

<sub>1m 1s</sub>

### `apply_patch`

<details>
<summary>Arguments</summary>

```json
"*** Begin Patch\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp\n@@\n   DailyBoundary::dueValue = true;\n   DailyBoundary::boundaryValue = Time.nowValue;\n-  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 86400);\n+  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 86398);\n   CHECK(report().find(\"\\\"dailyoccupancy\\\":123,\") != std::string::npos,\n-        \"daily report: normal close at the 24 h margin keeps dailyoccupancy\");\n+        \"daily report: normal close keeps dailyoccupancy\");\n+  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 89998);\n+  CHECK(report().find(\"\\\"dailyoccupancy\\\":123,\") != std::string::npos,\n+        \"daily report: DST close below the 25 h margin keeps dailyoccupancy\");\n   SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 90000);\n   CHECK(report().find(\"\\\"dailyoccupancy\\\":123,\") != std::string::npos,\n         \"daily report: normal close at the 25 h margin keeps dailyoccupancy\");\n \n-  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 90001);\n+  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 691198);\n   CHECK(report() == \"\\\"occupancy\\\":1,\",\n         \"daily report: overdue recovery report omits stale dailyoccupancy\");\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.sh\n@@\n-mutate_and_expect_failure \"daily total ignores clock trust\" \"daily report: untrusted\" \"sensors/PIRSensor.cpp\" \\\n-  \"Clock::isTrusted() && \" \"\"\n-mutate_and_expect_failure \"daily total ignores overdue close\" \"daily report: overdue recovery\" \"sensors/PIRSensor.cpp\" \\\n+mutate_and_expect_failure \"daily total drops boundary trust check\" \"daily report: (untrusted|check-time untrusted transition)\" \"sensors/PIRSensor.cpp\" \\\n+  \"closeCheck.boundary != 0 &&\" \"true &&\"\n+mutate_and_expect_failure \"daily total drops overdue check\" \"daily report: overdue recovery\" \"sensors/PIRSensor.cpp\" \\\n   \"closeCheck.due && \" \"false && \"\n+mutate_and_expect_failure \"daily total uses 24 h overdue threshold\" \"daily report: DST close below\" \"sensors/PIRSensor.cpp\" \\\n+  \"90000\" \"86400\"\n+mutate_and_expect_failure \"daily total reverses overdue comparison\" \"daily report: (normal close|DST close|25 h margin)\" \"sensors/PIRSensor.cpp\" \\\n+  \" < closeCheck.boundary\" \" > closeCheck.boundary\"\n+mutate_and_expect_failure \"daily total always emitted\" \"daily report: (untrusted|overdue recovery)\" \"sensors/PIRSensor.cpp\" \\\n+  \"if (closeCheck.boundary != 0 &&\" \"if (true &&\"\n+mutate_and_expect_failure \"daily total never emitted\" \"daily report: trusted normal day\" \"sensors/PIRSensor.cpp\" \\\n+  \"if (closeCheck.boundary != 0 &&\" \"if (false &&\"\n \n echo \"occupancy_report_by_mode_test: clean run passed and all mutations detected\"\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.cpp\n@@\n static int calls[NC];\n namespace Clock { bool isTrusted() { return in.trusted; } }\n namespace DailyBoundary {\n-Result check(time_t) { return {in.boundaryDue, in.boundary, 22}; }\n+Result check(time_t) {\n+  return in.trusted ? Result{in.boundaryDue, in.boundary, 22} : Result{false, 0, 0};\n+}\n }\n@@\n-    expect[TOTOCC] = in.mode == 1 && in.trusted &&\n-                     !(in.boundaryDue && in.lastDailyCleanup + 90000 < in.boundary);\n+    expect[TOTOCC] = in.mode == 1 && in.boundary != 0 &&\n+                     !(in.boundaryDue && in.lastDailyCleanup + 90000 < in.boundary);\n@@\n-  checkDaily(\"daily_close_86400\", true, true, 86400, true);\n+  checkDaily(\"daily_close_86398\", true, true, 86398, true);\n+  checkDaily(\"daily_close_89998\", true, true, 89998, true);\n   checkDaily(\"daily_close_90000\", true, true, 90000, true);\n-  checkDaily(\"daily_recovery\", true, true, 90001, false);\n+  checkDaily(\"daily_recovery\", true, true, 691198, false);\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.sh\n@@\n-mutate \"PIR dailyoccupancy ignores clock trust\" '(\"Clock::isTrusted() && \", \"\")' sensors/PIRSensor.cpp\n-mutate \"PIR dailyoccupancy ignores overdue close\" '(\"closeCheck.due && \", \"false && \")' sensors/PIRSensor.cpp\n+mutate \"PIR dailyoccupancy drops boundary trust check\" '(\"closeCheck.boundary != 0 &&\", \"true &&\")' sensors/PIRSensor.cpp\n+mutate \"PIR dailyoccupancy drops overdue check\" '(\"closeCheck.due && \", \"false && \")' sensors/PIRSensor.cpp\n+mutate \"PIR dailyoccupancy uses 24 h overdue threshold\" '(\"90000\", \"86400\")' sensors/PIRSensor.cpp\n+mutate \"PIR dailyoccupancy reverses overdue comparison\" '(\" < closeCheck.boundary\", \" > closeCheck.boundary\")' sensors/PIRSensor.cpp\n+mutate \"PIR dailyoccupancy always emitted\" '(\"if (closeCheck.boundary != 0 &&\", \"if (true &&\")' sensors/PIRSensor.cpp\n+mutate \"PIR dailyoccupancy never emitted\" '(\"if (closeCheck.boundary != 0 &&\", \"if (false &&\")' sensors/PIRSensor.cpp\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_fields_test.py\n@@\n-    check(\"Clock::isTrusted() && !(closeCheck.due &&\" in pir_text,\n-          \"dailyoccupancy requires a trusted clock and checks an overdue boundary\")\n+    check(\"closeCheck.boundary != 0 &&\" in pir_text and \"Clock::isTrusted()\" not in pir_text,\n+          \"dailyoccupancy uses DailyBoundary::check() as its only clock-trust signal\")\n+    check(\"!(closeCheck.due &&\" in pir_text,\n+          \"dailyoccupancy checks an overdue boundary\")\n*** End Patch\n"
```

</details>

```
Modified 5 file(s): /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp, /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.sh, /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.cpp, /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.sh, /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_fields_test.py
```


---

<sub>1m 39s</sub>

### `bash`

**Run occupancy report regression tests**

`$ zsh tests/occupancy_report_by_mode_test.sh`

<details>
<summary>32 lines</summary>

```
occupancy_report_by_mode_test: all checks passed
OK (mutation): 'predicate drops CONNECTED' caught by /./ (18 failed checks, e.g. FAIL: CONNECTED: awake start: goes to REPORTING right away (state == REPORTING_STATE && wentTo("occupancy chan)
OK (mutation): 'predicate adds INTERMITTENT' caught by /./ (32 failed checks, e.g. FAIL: INTERMITTENT: awake start: no immediate report (state == IDLE_STATE && !anyOccupancyReport()))
OK (mutation): 'predicate adds DISCONNECTED' caught by /./ (16 failed checks, e.g. FAIL: DISCONNECTED: awake start: no immediate report (state == IDLE_STATE && !anyOccupancyReport()))
OK (mutation): 'sleep-prep check removed' caught by /soak:/ (17 failed checks, e.g. FAIL: KEEP_ALIVE: soak: the next sleep prep goes to REPORTING for the pending change (state == REPORTING_STATE)
OK (mutation): 'Idle consumer removed' caught by /latched/ (11 failed checks, e.g. FAIL: KEEP_ALIVE: latched start: the first Idle pass goes to REPORTING (state == REPORTING_STATE && wentTo("oc)
OK (mutation): 'entry clear removed' caught by /connected-once:/ (29 failed checks, e.g. FAIL: connected-once: the flag is cleared (!session.occupancyChangeTriggered))
OK (mutation): 'flag take moved below the early exits' caught by /norepeat:/ (17 failed checks, e.g. FAIL: KEEP_ALIVE: norepeat: config invalid then Idle: the flag is taken at entry (!session.occupancyChangeTrig)
OK (mutation): 'sleep check ignores disconnectRequested' caught by /teardown:/ (5 failed checks, e.g. FAIL: KEEP_ALIVE: teardown: the flag does not go to REPORTING on this sleep span (!wentTo("occupancy change pe)
OK (mutation): 'mid-gate exit keeps the gate timer' caught by /midgate:/ (4 failed checks, e.g. FAIL: KEEP_ALIVE: midgate: leaving mid-gate resets the gate timer (cloudGate.cloudSyncStartMs == 0))
OK (mutation): 'sleep check moved below suppress' caught by /soak:/ (17 failed checks, e.g. FAIL: KEEP_ALIVE: soak: the next sleep prep goes to REPORTING for the pending change (state == REPORTING_STATE)
OK (mutation): 'sleep check moved below cloudGatePass' caught by /cloud gate|midgate:/ (7 failed checks, e.g. FAIL: the sleep check sits before the handler's cloudGatePass( call (the cloud gate wait) (SLEEP_CONSUMER_BEFO)
OK (mutation): 'sleep check moved below the teardown' caught by /sits before System.sleep\(\)|teardown:/ (12 failed checks, e.g. FAIL: the sleep check sits before System.sleep() and every sleep-or-suppress decision (SLEEP_CONSUMER_BEFORE_S)
OK (mutation): 'sleep check moved below sleepAndResume' caught by /soak:/ (12 failed checks, e.g. FAIL: KEEP_ALIVE: soak: no sleep-or-suppress decision was reached (!sleepReached && !wentTo("sleep-timer-occup)
OK (mutation): 'PIR event processed before the debounce close' caught by /wake pir\+end:/ (13 failed checks, e.g. FAIL: INTERMITTENT: wake pir+end: the PIR event starts a new session after the close (CurrentReadings::get_occ)
OK (mutation): 'wake close gated on the LED for an untrusted piece' caught by /untrusted piece, LED low:/ (7 failed checks, e.g. FAIL: INTERMITTENT: untrusted piece, LED low: the wake closes it and credits its millis() on-time (CurrentRead)
OK (mutation): 'connected clear restored, entry take removed' caught by /norepeat:/ (24 failed checks, e.g. FAIL: KEEP_ALIVE: norepeat: config invalid then Idle: the flag is taken at entry (!session.occupancyChangeTrig)
OK (mutation): 'gate removed' caught by /close: (an awake detection after|a PIR wake after)/ (45 failed checks, e.g. FAIL: INTERMITTENT: close: an awake detection after the close starts nothing (!CurrentReadings::get_occupied())
OK (mutation): 'gate on != Open' caught by /close: unknown:/ (15 failed checks, e.g. FAIL: INTERMITTENT: close: unknown: an awake detection starts a session (CurrentReadings::get_occupied()))
OK (mutation): 'awake gate site removed' caught by /close: an awake detection after/ (20 failed checks, e.g. FAIL: INTERMITTENT: close: an awake detection after the close starts nothing (!CurrentReadings::get_occupied())
OK (mutation): 'wake gate site removed' caught by /close: a PIR wake after/ (10 failed checks, e.g. FAIL: INTERMITTENT: close: a PIR wake after the close starts nothing (!CurrentReadings::get_occupied() && !led)
OK (mutation): 'credit clamp dropped' caught by /close: (an awake|a wake) debounce expiring after the boundary/ (15 failed checks, e.g. FAIL: INTERMITTENT: close: an awake debounce expiring after the boundary credits only to the boundary (!Curren)
OK (mutation): 'clamp without start < boundary' caught by /close: (close 24|a session with start == boundary)/ (10 failed checks, e.g. FAIL: INTERMITTENT: close: close 24: the carried session ends on its debounce with credit from the boundary (!)
OK (mutation): 'clamp with start <= boundary' caught by /close: (close 24|a session with start == boundary)/ (10 failed checks, e.g. FAIL: INTERMITTENT: close: close 24: the carried session ends on its debounce with credit from the boundary (!)
OK (mutation): 'daily total drops boundary trust check' caught by /daily report: (untrusted|check-time untrusted transition)/ (4 failed checks, e.g. FAIL: daily report: untrusted omits dailyoccupancy (report() == "\"occupancy\":1,"))
OK (mutation): 'daily total drops overdue check' caught by /daily report: overdue recovery/ (1 failed checks, e.g. FAIL: daily report: overdue recovery report omits stale dailyoccupancy (report() == "\"occupancy\":1,"))
OK (mutation): 'daily total uses 24 h overdue threshold' caught by /daily report: DST close below/ (2 failed checks, e.g. FAIL: daily report: DST close below the 25 h margin keeps dailyoccupancy (report().find("\"dailyoccupancy\":12)
OK (mutation): 'daily total reverses overdue comparison' caught by /daily report: (normal close|DST close|25 h margin)/ (3 failed checks, e.g. FAIL: daily report: normal close keeps dailyoccupancy (report().find("\"dailyoccupancy\":123,") != std::string)
OK (mutation): 'daily total always emitted' caught by /daily report: (untrusted|overdue recovery)/ (4 failed checks, e.g. FAIL: daily report: untrusted omits dailyoccupancy (report() == "\"occupancy\":1,"))
OK (mutation): 'daily total never emitted' caught by /daily report: trusted normal day/ (7 failed checks, e.g. FAIL: daily report: trusted normal day keeps dailyoccupancy (report() == "\"occupancy\":1,\"dailyoccupancy\":1)
occupancy_report_by_mode_test: clean run passed and all mutations detected
<shellId: 5 completed with exit code 0>
```

</details>


---

<sub>1m 18s</sub>

### `bash`

**Run payload golden and mutants**

`$ zsh tests/report_payload_golden_test.sh`

<details>
<summary>30 lines</summary>

```
190 vectors, 0 failures
mutant caught: battery format %4.2f -> %4.1f
mutant caught: temp format %4.2f -> %.2f
mutant caught: key connecttime renamed
mutant caught: alerts/resets values swapped undone (occupancy)
mutant caught: occupancy keys in counting order
mutant caught: counting keys in occupancy order
mutant caught: sensor prefix dropped
mutant caught: counting timestamp off by one
mutant caught: PIR hourly/daily swapped
mutant caught: PIR dailyoccupancy not in minutes
mutant caught: PIR dailyoccupancy drops boundary trust check
mutant caught: PIR dailyoccupancy drops overdue check
mutant caught: PIR dailyoccupancy uses 24 h overdue threshold
mutant caught: PIR dailyoccupancy reverses overdue comparison
mutant caught: PIR dailyoccupancy always emitted
mutant caught: PIR dailyoccupancy never emitted
mutant caught: activeSensor null on closed boot
mutant caught: activeSensor skips PIR fallback
mutant caught: activeSensor consults factory over built sensor
mutant caught: key1 Discharging renamed
mutant caught: PRIVATE dropped from flags
mutant caught: event name changed
mutant caught: timestamp always omitted
mutant caught: timestamp never omitted
mutant caught: trust checked only after the time sample
mutant caught: trust checked only before the time sample
mutant caught: buffer size 256 -> 512
Report payload golden test passed
<shellId: 6 completed with exit code 0>
```

</details>


---

<sub>1m 4s</sub>

### `bash`

**Run payload field checks**

`$ python3 tests/report_payload_fields_test.py`

<details>
<summary>66 lines</summary>

```
  ok   the payload buffer is char data[256]

--- occupancy format ---
  ok   occupancy: no duplicated key
  ok   occupancy: alerts/resets keep their legacy order
  ok   occupancy: the sensor's worst-case fields (40 bytes) fit the 40-byte limit
  ok   occupancy: 'fh' is an unquoted %lu conversion in the format string (found '%lu')
  ok   occupancy: 'fh' parses as an unquoted JSON number
  ok   occupancy: 'lfb' is an unquoted %lu conversion in the format string (found '%lu')
  ok   occupancy: 'lfb' parses as an unquoted JSON number
  ok   occupancy: 'cyc' is an unquoted %lu conversion in the format string (found '%lu')
  ok   occupancy: 'cyc' parses as an unquoted JSON number
  ok   occupancy: 'slp' is an unquoted %lu conversion in the format string (found '%lu')
  ok   occupancy: 'slp' parses as an unquoted JSON number
  ok   occupancy: 'vc' is an unquoted %.2f conversion in the format string (found '%.2f')
  ok   occupancy: 'vc' parses as an unquoted JSON number
  ok   occupancy: untrusted payload is valid JSON and omits only trust-gated fields
  ok   occupancy: untrusted payload keeps occupancy and omits dailyoccupancy
  ok   occupancy: the only string-valued key is still key1 (found ['key1'])
  ok   occupancy: pre-existing key 'battery' is unchanged
  ok   occupancy: pre-existing key 'key1' is unchanged
  ok   occupancy: pre-existing key 'temp' is unchanged
  ok   occupancy: pre-existing key 'alerts' is unchanged
  ok   occupancy: pre-existing key 'resets' is unchanged
  ok   occupancy: pre-existing key 'connecttime' is unchanged
  ok   occupancy: pre-existing key 'timestamp' is unchanged
       maximum payload: 238 bytes incl. NUL (buffer 256, longest key1 'Not Charging')
  ok   occupancy: the maximum payload (238 bytes) fits char data[256]

--- counting format ---
  ok   counting: no duplicated key
  ok   counting: alerts/resets keep their legacy order
  ok   counting: the sensor's worst-case fields (29 bytes) fit the 40-byte limit
  ok   counting: 'fh' is an unquoted %lu conversion in the format string (found '%lu')
  ok   counting: 'fh' parses as an unquoted JSON number
  ok   counting: 'lfb' is an unquoted %lu conversion in the format string (found '%lu')
  ok   counting: 'lfb' parses as an unquoted JSON number
  ok   counting: 'cyc' is an unquoted %lu conversion in the format string (found '%lu')
  ok   counting: 'cyc' parses as an unquoted JSON number
  ok   counting: 'slp' is an unquoted %lu conversion in the format string (found '%lu')
  ok   counting: 'slp' parses as an unquoted JSON number
  ok   counting: 'vc' is an unquoted %.2f conversion in the format string (found '%.2f')
  ok   counting: 'vc' parses as an unquoted JSON number
  ok   counting: untrusted payload is valid JSON and omits only trust-gated fields
  ok   counting: the only string-valued key is still key1 (found ['key1'])
  ok   counting: pre-existing key 'battery' is unchanged
  ok   counting: pre-existing key 'key1' is unchanged
  ok   counting: pre-existing key 'temp' is unchanged
  ok   counting: pre-existing key 'alerts' is unchanged
  ok   counting: pre-existing key 'resets' is unchanged
  ok   counting: pre-existing key 'connecttime' is unchanged
  ok   counting: pre-existing key 'timestamp' is unchanged
       maximum payload: 227 bytes incl. NUL (buffer 256, longest key1 'Not Charging')
  ok   counting: the maximum payload (227 bytes) fits char data[256]

--- the values behind the fields ---
  ok   lfb comes from HAL_Core_Runtime_Info()
  ok   runtime_info_t.size is set to sizeof(runtime_info_t) before the call
  ok   lfb reads largest_free_block_heap
  ok   fh is System.freeMemory()
  ok   publishData() names no sensor field: the active sensor supplies them
  ok   cyc and slp are the AwakeCycles counters (cyc >= slp is proven in tests/awake_cycle_counters_test.sh)
  ok   vc comes from SensorManager::cachedBatteryVoltage()
  ok   vc starts at 0.0f, so an implausible or unsampled cell voltage publishes 0.00
  ok   dailyoccupancy uses DailyBoundary::check() as its only clock-trust signal
  ok   dailyoccupancy checks an overdue boundary
  ok   dailyoccupancy uses the accepted 25 h missed-close margin

report_payload_fields_test passed
<shellId: 3 completed with exit code 0>
```

</details>


---

<sub>1m 15s</sub>

### `bash`

**Run PIR host tests**

`$ zsh tests/pir_sensor_lifecycle_test.sh && zsh tests/pir_sensor_reset_totals_test.sh && zsh tests/reset_wiring_test.sh && zsh tests/sensor_wake_source_test.sh`

<details>
<summary>111 lines</summary>

```
initializeHardware:
  pinMode(intPin,INPUT_PULLDOWN)
  pinMode(disableModule,OUTPUT)
  pinMode(ledPower,OUTPUT)
  digitalWrite(disableModule,LOW)
  digitalWrite(ledPower,LOW)
  attachInterrupt(intPin,RISING)
ok: initializeHardware returns true
ok: initializeHardware call order
ok: ready after initializeHardware
ok: ISR captured
ok: no motion before ISR
ok: ISR sets motion flag: loop() reports motion
ok: getData reports new data
onSleep:
  detachInterrupt(intPin)
  digitalWrite(disableModule,HIGH)
  digitalWrite(ledPower,HIGH)
ok: onSleep call order
ok: not ready after onSleep
onWake:
  pinMode(disableModule,OUTPUT)
  pinMode(ledPower,OUTPUT)
  pinMode(intPin,INPUT_PULLDOWN)
  digitalWrite(disableModule,LOW)
  digitalWrite(ledPower,LOW)
  attachInterrupt(intPin,RISING)
ok: onWake returns true
ok: onWake call order
ok: ready after onWake
ok: ISR re-attached on wake sets motion flag
pir_sensor_lifecycle_test passed
Hourly: set_hourlyCount(0)
ok: Hourly records exactly [hourly 0]
Daily: set_hourlyCount(0) set_dailyCount(0) set_occupied(false) set_lastOccupancyEvent(0) set_occupancyStartTime(0) set_totalOccupiedSeconds(0)
ok: Daily records the six setters in order
ok: central list has six setters
ok: Daily equals central resetEverything() order
ok: ISR-pending survives Hourly reset
ok: ISR-pending survives Daily reset
ok: default resetTotals does nothing
pir_sensor_reset_totals_test passed
ok: resetTotals( callers are exactly the daily close and the hourly reset
mutant caught: swap two Daily setters (FAIL: Daily records the six setters in order)
mutant caught: drop a Daily setter (FAIL: Daily records the six setters in order)
mutant caught: resetTotals clears _motionDetected (FAIL: ISR-pending survives Hourly reset)
mutant caught: extra caller added in State_Report.cpp (FAIL: callers of resetTotals( in src/ are not exactly the daily and hourly sites:)
pir_sensor_reset_totals_test (with mutants) passed
ok: initialize() keeps the full reset; both declarations default to true
resetEverything(): set_lastCountTime(1000) set_resetCount(0) set_hourlyCount(0) set_dailyCount(0) set_occupied(false) set_lastOccupancyEvent(0) set_occupancyStartTime(0) set_totalOccupiedSeconds(0)
ok: resetEverything() default clears all eight, in order
resetEverything(true): set_lastCountTime(1000) set_resetCount(0) set_hourlyCount(0) set_dailyCount(0) set_occupied(false) set_lastOccupancyEvent(0) set_occupancyStartTime(0) set_totalOccupiedSeconds(0)
ok: resetEverything(true) clears all eight, in order
resetEverything(false): set_lastCountTime(1000) set_resetCount(0)
ok: resetEverything(false) stamps lastCountTime and clears resetCount only
daily PIR: set_lastCountTime(1000) set_resetCount(0) set_hourlyCount(0) set_dailyCount(0) set_occupied(false) set_lastOccupancyEvent(0) set_occupancyStartTime(0) set_totalOccupiedSeconds(0)
ok: daily (not connected, PIR): exactly today's eight setters in today's order
ok: the daily clock resync request still follows the connection
daily spy: set_lastCountTime(1000) set_resetCount(0) hook(Daily)
ok: daily with a sensor of its own: central two, then its Daily hook, nothing else
daily PIR: set_lastCountTime(1000) set_resetCount(0) set_hourlyCount(0) set_dailyCount(0) set_occupied(false) set_lastOccupancyEvent(0) set_occupancyStartTime(0) set_totalOccupiedSeconds(0)
ok: daily (connected, PIR): exactly today's eight setters in today's order
ok: the daily clock resync request still follows the connection
daily spy: set_lastCountTime(1000) set_resetCount(0) hook(Daily)
ok: daily with a sensor of its own: central two, then its Daily hook, nothing else
daily null: set_lastCountTime(1000) set_resetCount(0) set_hourlyCount(0) set_dailyCount(0) set_occupied(false) set_lastOccupancyEvent(0) set_occupancyStartTime(0) set_totalOccupiedSeconds(0)
ok: null sensor (closed boot), PIR configured: Daily reaches PIR's hook
hourly null COUNTING: set_hourlyCount(0)
ok: null sensor, PIR configured: Hourly reaches PIR's hook
daily null: set_lastCountTime(1000) set_resetCount(0) set_hourlyCount(0) set_dailyCount(0) set_occupied(false) set_lastOccupancyEvent(0) set_occupancyStartTime(0) set_totalOccupiedSeconds(0)
ok: null sensor, unimplemented type: Daily reaches PIR's hook
hourly null COUNTING: set_hourlyCount(0)
ok: null sensor, unimplemented type: Hourly reaches PIR's hook
hourly COUNTING: set_hourlyCount(0)
ok: hourly COUNTING clears only hourlyCount
hourly OCCUPANCY:
ok: hourly OCCUPANCY clears nothing
hourly COUNTING: set_hourlyCount(0)
ok: hourly COUNTING clears only hourlyCount
hourly OCCUPANCY:
ok: hourly OCCUPANCY clears nothing
hourly spy: hook(Hourly)
ok: hourly COUNTING calls the sensor's Hourly hook once
hourly spy OCCUPANCY:
ok: hourly OCCUPANCY does not call the hook
reset_wiring_test passed
mutant caught: dailyCleanup() calls resetEverything() with no argument (double reset) (FAIL: daily (not connected, PIR)...)
mutant caught: dailyCleanup() drops the sensor's Daily hook (FAIL: daily (not connected, PIR)...)
mutant caught: hourly hook moved outside the COUNTING guard (FAIL: hourly OCCUPANCY clears nothing...)
mutant caught: resetEverything(false) returns before resetCount (FAIL: resetEverything(false) stamps...)
mutant caught: initialize() passes false (FAIL: initialize() must call resetEverything() with the default...)
reset_wiring_test (with mutants) passed
ok: PIR wake source is {intPin, RISING}
ok: closed boot (null sensor, PIR configured) gives the same
ok: a sensor with no wake source gives PIN_INVALID
ok: the wake-source pin can hold the timer-wake value 0xFFFF
ok: timer wake, PIR source: pirWake false, reason TIMER
ok: timer wake, no-source sensor: reason TIMER
ok: no-source sensor, no-pin wake value: pirWake false
ok: no-source sensor, no-pin wake value: pirWake false
ok: PIR GPIO wake: pirWake true, reason PIR (also on a closed boot)
ok: button wake: pirWake false, reason BUTTON
ok: a sensor with another pin wakes on that pin
sensor_wake_source_test passed
mutant caught: stored wake-source pin narrowed to uint8_t (FAIL: the wake-source pin can hold the timer-wake value 0xFFFF)
mutant caught: stored pin and the wakePin local narrowed to uint8_t (FAIL: the wake-source pin can hold the timer-wake value 0xFFFF)
mutant caught: PIR edge FALLING (FAIL: PIR wake source is {intPin, RISING})
mutant caught: pirWake compares against intPin again (FAIL: a sensor with another pin wakes on that pin)
mutant caught: pirWake drops sensorCanWake (FAIL: no-source sensor, no-pin wake value: pirWake false)
sensor_wake_source_test (with mutants) passed
<shellId: 4 completed with exit code 0>
```

</details>


---

<sub>1m 4s</sub>

### `bash`

**Check budget and whitespace**

`$ git --no-pager diff f240439 --numstat -- src/ tests/ && git --no-pager diff --check`

<details>
<summary>12 lines</summary>

```
8	3	src/sensors/PIRSensor.cpp
119	9	tests/occupancy_report_by_mode_test.cpp
12	0	tests/occupancy_report_by_mode_test.sh
2	1	tests/pir_sensor_lifecycle_test.sh
2	1	tests/pir_sensor_reset_totals_test.sh
25	3	tests/report_payload_fields_test.py
46	4	tests/report_payload_golden_test.cpp
8	1	tests/report_payload_golden_test.sh
2	1	tests/reset_wiring_test.sh
2	1	tests/sensor_wake_source_test.sh
10	0	tests/stubs/pir_lifecycle/ReportFieldsTime.cpp
<shellId: 7 completed with exit code 0>
```

</details>


---

<sub>1m 42s</sub>

### Copilot

Targeted tests pass, including all six required mutants; the source budget remains **+5 net** from `f240439` (cap +8). Next I’m proving the transition against an exact `d842cce` scratch source, then I’ll remove that source copy before the full host suite as required by the structural test.

---

<sub>1m 42s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/README.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/README.md (lines 1-160)`

<details>
<summary>143 lines</summary>

````
# Host regression tests

The reporting-policy calculation is isolated from Particle Device OS so its
battery tiers, effective intervals, boundary alignment, and open-window filter
can be checked with the host compiler:

```sh
c++ -std=c++11 -Wall -Wextra -Werror -Isrc \
  tests/reporting_policy_test.cpp src/reporting/ReportingPolicy.cpp \
  -o /tmp/reporting_policy_test
/tmp/reporting_policy_test
```

The runtime adapter itself (`ReportingPolicyResolver::resolveRuntime()` in
`src/reporting/RuntimeReportingPolicy.cpp`) is compiled and exercised directly
against a stub Particle/SensorManager surface - see
`tests/reporting_policy_adapter_test.sh` (WO-2026-08-25-001 Amendment C,
Decision C2 / AC-C6). This closes the gap where the guard's unit tests passed
in isolation while the production adapter still let an Invalid or Unavailable
vcell silently bypass the trust substitution and the 3.5V floor. The normal
Particle firmware compile remains the final integration check.

The boot-scoped startup snapshot has a separate host test:

```sh
c++ -std=c++11 -Wall -Wextra -Werror -Isrc \
  tests/startup_snapshot_test.cpp src/observability/StartupSnapshot.cpp \
  -o /tmp/startup_snapshot_test
/tmp/startup_snapshot_test
```

## WO-2026-08-10-001 (watchdog reset instrumentation) host tests

The AB1805 wake-reason classification, watchdog alert code, sleep-entry
breadcrumb sequence, and item-4 serial-settle changes added by
`docs/work-orders/WO-2026-08-10-001-watchdog-instrumentation.md` cannot be
compiled standalone (they sit inside `Generalized-Core-Counter.cpp` and
`State_Sleep.cpp`, both of which pull in heavy Particle/AB1805/PublishQueue
dependencies). Each of the following tests either mirrors the relevant
decision logic in a dependency-free host function (cross-checked against the
real source via `grep`/`awk` so the mirror can't silently drift) or parses
the actual shipped source directly:

```sh
zsh tests/watchdog_ab1805_classification_test.sh   # item 1: AB1805 wake-reason classification
zsh tests/watchdog_alert_code_test.sh              # item 3: new alert code severity/auto-clear (payload bytes: report_payload_golden_test.sh)
zsh tests/report_payload_golden_test.sh             # WO-2026-10-14-001: golden webhook payload bytes, event name and flags (175 vectors)
python3 tests/sleep_breadcrumb_sequence_test.py    # item 2: sleep-entry breadcrumb ordering (traces real source)
python3 tests/serial_settle_test.py                # item 4: always-on serial-settle placement/gating (traces real source)
```

## WO-2026-08-11-001 (SLEEP_PREP threshold exclusion) host test

`noteLoopStageDuration()`/`setLoopStage()`/`transitionTo()`
(`src/Generalized-Core-Counter.cpp`) and `handleSleepingState()`
(`src/state/State_Sleep.cpp`) pull in heavy Particle/PublishQueuePosix
dependencies and can't be compiled standalone on the host. This test parses
the actual shipped source directly to confirm the corrected design:

- `LOOP_STAGE_SLEEP_PREP` is still excluded from the
  `kLoopStageWarnThresholdMs`/`kLoopStageErrorThresholdMs` WARN/ERROR
  escalation inside `noteLoopStageDuration()` (a bare early return, before
  the threshold comparisons, with no logging call of its own).
- `setLoopStage()` is fully reverted to its simple original form (same-stage
  early-return guard, then unconditional overwrite of
  `lastLoopStage`/`stageStartMillis`), with no SLEEP_PREP-specific logic of
  any kind. An earlier corrective pass tried putting the SLEEP_PREP exit-log
  here, gated on `setLoopStage()`'s own same-stage guard - broken, because
  `loop()` retags the loop stage through a fixed sequence every iteration
  regardless of what the dispatched state handler did, so the guard fired
  the exit-log on nearly every gate-wait polling iteration (a log-storm
  regression under a different call site than the original bug).
- **The `INFO`-level `LoopStage:` line for `SLEEP_PREP` is logged from a
  single universal choke point: `transitionTo()`
  (`src/Generalized-Core-Counter.cpp`).** The codebase's `state` FSM
  variable is written in exactly one place in the whole codebase -
  `transitionTo()` - so every transition, from any call site in any file,
  passes through it. Before overwriting `state`, `transitionTo()` checks
  whether the OLD state is `SLEEPING_STATE` and a SLEEP_PREP span is
  currently open (`retainedLoopForensics.sleepPrepSpanStartMillis != 0`); if
  so, it closes the span (`closeSleepPrepSpan()`) and logs the one INFO line
  (`logLoopStageLine()`) before proceeding with the state change and its own
  `"StateReq: ..."` log line.

  An earlier corrective pass instead used a local wrapper function,
  `exitSleepingState()`, that all 13 real exit points inside
  `handleSleepingState()` called instead of `transitionTo()` directly. That
  design rested on an unstated, false assumption: that every real exit from
  `SLEEPING_STATE` happens via a `transitionTo()` call from *within*
  `handleSleepingState()`. Stage 7 found three live counterexamples that
  bypass any such wrapper entirely: out-of-memory handling and
  user-switch-press handling in `loop()` (both call `transitionTo()`
  directly after the state-handler switch), and
  `connectivityFailsafeSupervisor()`'s failsafe-stage-1 action (called
  *before* the switch even runs). None of these route through a
  `State_Sleep.cpp`-local wrapper; if any fires while a SLEEP_PREP span is
  open, the span would never close under that design - poisoning the next
  real dwell's elapsed computation. Moving the check into `transitionTo()`
  itself closes this gap completely and by construction: it applies to
  every exit from `SLEEPING_STATE`, regardless of which file or function
  calls `transitionTo()`.

  `exitSleepingState()` has been removed entirely; all 13 call sites in
  `State_Sleep.cpp` are plain `transitionTo()` calls again. Two
  `System.reset()` paths (the nightly heap-guard reset and the
  all-sleep-attempts-failed reset) never routed through `transitionTo()` (or
  the old wrapper) in the first place, since `System.reset()` itself doesn't
  return - both already carry more precise purpose-built `Log.warn`/
  `Log.error` diagnostics, and the device reboots regardless. The
  dead/unreachable `transitionTo(ERROR_STATE, "sleep-all-attempts-failed")`
  line that follows the second reset is also left untouched, out of scope.

  A non-negotiable structural test confirms `State_Sleep.cpp` contains
  **zero** occurrences of the shared logging helper name anywhere in the
  file (not scoped to any function) and **zero** occurrences of the
  identifier `exitSleepingState` - this directly catches a rogue logging
  call planted anywhere in the file (e.g. directly before the cloud-gate
  polling `return;`), which a wrapper-scoped presence check could not.
- A dedicated `RetainedLoopForensics.sleepPrepSpanStartMillis` field (new;
  `kLoopForensicsVersion` bumped 1 -> 2 since this is `retained` RAM) tracks
  the elapsed-time reference for the whole span - NOT the pre-existing
  `stageStartMillis`, which stays contaminated by loop-stage tag churn. It
  is set with a **zero-gated** check via `maybeStartSleepPrepSpan()`, not an
  `enteredState`-gated one: two of the 13 real exit paths transition
  `SLEEPING_STATE -> SLEEPING_STATE`
  (`sleep-timer-occupied-suppress-report`, `sleep-pir-return-to-sleep`) - a
  real cycle ends and a new one begins, but the FSM `state` value doesn't
  change, so an `enteredState`-gated reset would never fire for the new
  cycle and would silently report `elapsed=0`. `transitionTo()`'s
  choke-point guard reads the OLD `state` value (before the assignment), so
  it still correctly fires on a `SLEEPING_STATE -> SLEEPING_STATE`
  self-transition.
- A shared `logLoopStageLine()` helper still backs both
  `noteLoopStageDuration()`'s WARN/ERROR lines and `transitionTo()`'s
  SLEEP_PREP `INFO` line, so the five-field format string
  (`stage`/`elapsed`/`state`/`q`/`connMs`) can't drift between the two.
- Other stages' WARN/ERROR threshold behavior is unchanged.

It then runs a call-frequency/boundedness simulation matching the real
control flow: repeated polling calls with OTHER loop-stage tags retagged in
between each one (mirroring `loop()`'s actual per-iteration behavior),
proving the design is unaffected by that churn because it no longer depends
on loop-stage tags, or on which function/file calls `transitionTo()`, at
all - only on whether `state == SLEEPING_STATE` and a span is open at the
moment ANY `transitionTo()` call fires. A dedicated scenario models an
"external" transition (representing the OOM/user-switch/failsafe-stage-1
case from outside `handleSleepingState()` entirely) and proves it still
closes an open span correctly - this is the specific regression the
wrapper-based design could not catch.

A dedicated scenario also proves the zero-gated reset correctly starts a
fresh span for a second real cycle immediately following a
`sleep-pir-return-to-sleep`-style `SLEEPING_STATE -> SLEEPING_STATE`
self-transition - elapsed for the second cycle is neither `0` nor inclusive
of the first cycle's duration.

The test was mutation-tested against both of Stage 7's exact findings:
(a) temporarily removing the guard from `transitionTo()` (models an
external transition bypassing the choke point) makes the test fail; (b)
temporarily inserting a rogue `logLoopStageLine(...)` call directly in
````

</details>


---

<sub>1m 42s</sub>

### `glob`

**tests/\*.{sh,py}**

`"tests/*.{sh,py}"`

<details>
<summary>140 matches</summary>

```
[glob: 137 path(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests; grouped by directory]

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/ (137 path(s))
  alert19_clears_after_report_test.sh
  awake_cycle_counters_test.sh
  battery_authority_commit_sites_structural_test.py
  battery_authority_seam_structural_test.py
  battery_authority_structural_test.py
  battery_health_test.sh
  battery_tier_guard_test.sh
  boron_soc_commit_test.py
  build_flags_witness_test.sh
  bump_version_scheme_test.sh
  charge_inhibit_thermal_test.sh
  clock_hibernate_helpers_move_structural_test.py
  clock_openness_test.sh
  clock_owner_structural_test.py
  clock_resync_wiring_test.py
  clock_status_republish_test.sh
  clock_trust_carry_test.sh
  clock_trust_standard_structural_test.py
  close_before_night_sleep_test.py
  config_window_hold_test.sh
  conn_phase_modem_off_test.sh
  connect_attempt_counter_test.sh
  connect_decision_test.sh
  connect_hold_base_delta.py
  connect_hold_wiring_test.sh
  connect_no_modem_wait_structural_test.py
  connected_online_last_connection_test.sh
  connection_mode_downgrade_structural_test.py
  connection_mode_downgrade_test.sh
  connection_signal_validity_test.sh
  connectivity_failsafe_move_structural_test.py
  connectivity_failsafe_open_hours_test.sh
  connectivity_failsafe_stage1_retired_test.py
  connectivity_failsafe_unknown_openness_test.sh
  daily_cleanup_boundary_test.py
  debounce_awake_pir_test.sh
  debounce_default_test.sh
  debounce_expiry_c1_test.sh
  debounce_single_source_structural_test.py
  debounce_sleep_plan_cap_test.sh
  default_settings_coverage_test.py
  default_timezone_test.sh
  deliberate_reset_flush_test.py
  exerciser_baseline_test.py
  external_rtc_structural_test.py
  external_watchdog_feed_test.py
  facade_header_isolation_test.py
  failsafe_cadence_rule_test.sh
  firmware_update_dwell_test.sh
  firmware_update_wiring_structural_test.py
  hibernate_cycle_single_owner_structural_test.py
  hibernate_result_structural_test.py
  hibernate_result_test.sh
  hibernate_wake_diagnostics_test.sh
  hour_rules_test.sh
  hourly_while_occupied_test.sh
  idle_timediag_on_change_test.sh
  ledger_no_retry_test.sh
  loop_forensics_move_structural_test.py
  loop_stage_sleep_prep_exclusion_test.py
  modem_health_equivalence_test.sh
  modem_health_owner_structural_test.py
  modem_teardown_confirmation_logging_test.py
  nightly_heap_guard_flush_test.sh
  occupancy_ends_at_close_structural_test.py
  occupancy_report_by_mode_test.sh
  occupancy_session_restart_test.sh
  occupancy_start_time_clamp_test.sh
  oom_immediate_reset_test.sh
  persisted_layout_preservation_test.py
  persistence_facade_behavior_test.sh
  persistence_facade_fanin_structural_test.py
  pir_sensor_lifecycle_test.sh
  pir_sensor_reset_totals_test.sh
  pmic_fault_monitor_test.sh
  pmic_latch_call_site_structural_test.py
  power_composition_test.sh
  power_constants_structural_test.py
  power_constants_values_test.sh
  power_consumer_regression_test.sh
  power_diagnostics_batch_test.sh
  power_diagnostics_log_guard_test.sh
  power_source_override_test.sh
  power_tier_test.sh
  pre_bind_rtc_test.py
  publish_with_ack_structural_test.py
  release_flags_guard_test.sh
  release_title.sh
  release_upload_job_test.py
  report_payload_fields_test.py
  report_payload_golden_test.sh
  report_publisher_move_structural_test.py
  reporting_interval_cap_test.sh
  reporting_interval_store_seam_structural_test.py
  reporting_policy_adapter_test.sh
  reporting_policy_clock_owner_structural_test.py
  reset_cause_structural_test.py
  reset_reason_guard_structural_test.py
  reset_wiring_test.sh
  retained_boot_structural_test.py
  retained_boot_test.sh
  rtc_skew_test.sh
  s2_alarm_watchdog_wake_structural_test.py
  s2_hibernate_normalise.py
  s2_transcript_normalise.py
  s3_timed_power_off_test.sh
  sensor_type_source_test.sh
  sensor_wake_source_test.sh
  serial_settle_test.py
  sleep_breadcrumb_sequence_test.py
  sleep_cloud_gate_equivalence_test.sh
  sleep_cloud_gate_structural_test.py
  sleep_config_leak_test.sh
  sleep_config_ownership_structural_test.py
  sleep_duration_consumes_openness_test.py
  sleep_execution_equivalence_test.sh
  sleep_execution_structural_test.py
  sleep_gate_modem_off_test.sh
  sleep_plan_equivalence_test.sh
  sleep_plan_structural_test.py
  sleep_preflight_equivalence_test.sh
  sleep_preflight_structural_test.py
  sleep_teardown_equivalence_test.sh
  sleep_teardown_structural_test.py
  sleep_wake_equivalence_test.sh
  sleep_wake_structural_test.py
  standby_latch_daily_clear_test.sh
  storm_reason_qualifies_test.sh
  thermal_coupling_structural_test.py
  thermal_threshold_migration_test.sh
  untrusted_piece_c2_test.sh
  version_guard_preprocessor_test.sh
  wake_gate_single_owner_structural_test.py
  wake_summary_led_test.sh
  watchdog_alert_code_test.sh
  watchdog_inferred_classification_test.sh
  webhook_timeout_range_test.py

[extensions: .sh=77, .py=60]
```

</details>


---

<sub>1m 42s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2`

```
copilot.out
```


---

<sub>1m 44s</sub>

### `rg`

**OCC\_REPORT\_SRC\_ROOT|exit 0**

`"OCC_REPORT_SRC_ROOT|exit 0" (tests/occupancy_report_by_mode_test.sh)`

<details>
<summary>26 matches</summary>

```
[grep content: 3 matches across 1 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests; delimited groups]

occupancy_report_by_mode_test.sh (3 match(es)):
  11- # host limits). A separate step re-reads src/ and fails if any extracted block
  12- # differs from it. The blocks of handleSleepingState() and
  13- # handleReportingState() are emitted in their real source order, so a block
  14- # moved in src/ changes the behaviour the test drives.
  15: # Set OCC_REPORT_SRC_ROOT to a copy of src/ to test a mutant; the clean run
  16- # below then rebuilds the test against deliberately broken copies and each one
  17- # must make the *targeted* checks FAIL at run time (a mutant that does not
  18- # compile is a broken mutation, not a caught one).
  19- 
  370-     "$src_root/power/BatteryHealth.cpp" \
  371-     -o "$binary"
  372- }
  373- 
  374: src_root="${OCC_REPORT_SRC_ROOT:-$repo_root/src}"
  375- 
  376- # --- Clean run ----------------------------------------------------------------
  377- extract_and_build "$src_root" "$work/clean" "$work/clean_test"
  378- "$work/clean_test"
  379- 
  380: [[ -n "${OCC_REPORT_SKIP_MUTATIONS:-}" ]] && exit 0
  381- 
  382- # --- Mutation runs ------------------------------------------------------------
  383- mutate_and_expect_failure() {
  384-   # $1 = name, $2 = regex the failing checks must match, $3 = rel file,
```

</details>


---

<sub>1m 49s</sub>

### `bash`

**Prove transition fails on d842cce**

```
$ set -e
scratch="$PWD/build-tmp/WO-2026-12-15-001-stage6-r2/d842cce-src"
mkdir -p "$scratch"
git archive d842cce src | tar -x -C "$scratch" --strip-components=1
set +e
OCC_REPORT_SRC_ROOT="$scratch" OCC_REPORT_SKIP_MUTATIONS=1 zsh tests/occupancy_report_by_mode_test.sh > "$PWD/build-tmp/WO-2026-12-15-001-stage6-r2/d842cce-transition.out" 2>&1
rc=$?
set -e
cat "$PWD/build-tmp/WO-2026-12-15-001-stage6-r2/d842cce-transition.out"
rm -rf "$scratch"
if [[ $rc -eq 0 ]]; then
  echo "ERROR: d842cce predicate unexpectedly passed" >&2
  exit 1
fi
echo "d842cce regression failed as required (exit $rc)"
```

```
FAIL: daily report: check-time untrusted transition omits stale dailyoccupancy (report() == "\"occupancy\":1,")
FAIL: daily report: reportFields does not consult Clock::isTrusted after check (Clock::isTrustedCalls == 0)
2 check(s) failed
d842cce regression failed as required (exit 1)
<shellId: 8 completed with exit code 0>
```


---

<sub>1m 54s</sub>

### Copilot

The new regression fails exactly on `d842cce`: it emits the stale total after the stub flips trust and calls `Clock::isTrusted()` afterward. That scratch source copy is removed; I’m now running all 137 host scripts with the mandated interpreters and recording any skips/failures.

---

<sub>5m 50s</sub>

### `bash`

**Run full host test suite**

```
$ set -u
out="$PWD/build-tmp/WO-2026-12-15-001-stage6-r2/full-host-suite.out"
: > "$out"
pass=0
fail=0
total=0
for t in tests/*.sh tests/*.py; do
  total=$((total + 1))
  log="$PWD/build-tmp/WO-2026-12-15-001-stage6-r2/host-$(basename "$t").out"
  if [[ "$t" == *.sh ]]; then
    zsh "$t" >"$log" 2>&1
  else
    python3 "$t" >"$log" 2>&1
  fi
  rc=$?
  if [[ $rc -eq 0 ]]; then
    pass=$((pass + 1))
    printf 'PASS %s\n' "$t" | tee -a "$out"
  else
    fail=$((fail + 1))
    printf 'FAIL %s (exit %d)\n' "$t" "$rc" | tee -a "$out"
    tail -40 "$log" | tee -a "$out"
  fi
done
printf 'SUMMARY %d/%d passed, %d failed\n' "$pass" "$total" "$fail" | tee -a "$out"
[[ $fail -eq 0 ]]
```

<details>
<summary>140 lines</summary>

```
PASS tests/alert19_clears_after_report_test.sh
PASS tests/awake_cycle_counters_test.sh
PASS tests/battery_health_test.sh
PASS tests/battery_tier_guard_test.sh
PASS tests/build_flags_witness_test.sh
PASS tests/bump_version_scheme_test.sh
PASS tests/charge_inhibit_thermal_test.sh
PASS tests/clock_openness_test.sh
PASS tests/clock_status_republish_test.sh
PASS tests/clock_trust_carry_test.sh
PASS tests/config_window_hold_test.sh
PASS tests/conn_phase_modem_off_test.sh
PASS tests/connect_attempt_counter_test.sh
PASS tests/connect_decision_test.sh
PASS tests/connect_hold_wiring_test.sh
PASS tests/connected_online_last_connection_test.sh
PASS tests/connection_mode_downgrade_test.sh
PASS tests/connection_signal_validity_test.sh
PASS tests/connectivity_failsafe_open_hours_test.sh
PASS tests/connectivity_failsafe_unknown_openness_test.sh
PASS tests/debounce_awake_pir_test.sh
PASS tests/debounce_default_test.sh
PASS tests/debounce_expiry_c1_test.sh
PASS tests/debounce_sleep_plan_cap_test.sh
PASS tests/default_timezone_test.sh
PASS tests/failsafe_cadence_rule_test.sh
PASS tests/firmware_update_dwell_test.sh
PASS tests/hibernate_result_test.sh
PASS tests/hibernate_wake_diagnostics_test.sh
PASS tests/hour_rules_test.sh
PASS tests/hourly_while_occupied_test.sh
PASS tests/idle_timediag_on_change_test.sh
PASS tests/ledger_no_retry_test.sh
PASS tests/modem_health_equivalence_test.sh
PASS tests/nightly_heap_guard_flush_test.sh
PASS tests/occupancy_report_by_mode_test.sh
PASS tests/occupancy_session_restart_test.sh
PASS tests/occupancy_start_time_clamp_test.sh
PASS tests/oom_immediate_reset_test.sh
PASS tests/persistence_facade_behavior_test.sh
PASS tests/pir_sensor_lifecycle_test.sh
PASS tests/pir_sensor_reset_totals_test.sh
PASS tests/pmic_fault_monitor_test.sh
PASS tests/power_composition_test.sh
PASS tests/power_constants_values_test.sh
PASS tests/power_consumer_regression_test.sh
PASS tests/power_diagnostics_batch_test.sh
PASS tests/power_diagnostics_log_guard_test.sh
PASS tests/power_source_override_test.sh
PASS tests/power_tier_test.sh
PASS tests/release_flags_guard_test.sh
PASS tests/release_title.sh
PASS tests/report_payload_golden_test.sh
PASS tests/reporting_interval_cap_test.sh
PASS tests/reporting_policy_adapter_test.sh
PASS tests/reset_wiring_test.sh
PASS tests/retained_boot_test.sh
PASS tests/rtc_skew_test.sh
PASS tests/s3_timed_power_off_test.sh
PASS tests/sensor_type_source_test.sh
PASS tests/sensor_wake_source_test.sh
PASS tests/sleep_cloud_gate_equivalence_test.sh
PASS tests/sleep_config_leak_test.sh
PASS tests/sleep_execution_equivalence_test.sh
PASS tests/sleep_gate_modem_off_test.sh
PASS tests/sleep_plan_equivalence_test.sh
PASS tests/sleep_preflight_equivalence_test.sh
PASS tests/sleep_teardown_equivalence_test.sh
PASS tests/sleep_wake_equivalence_test.sh
PASS tests/standby_latch_daily_clear_test.sh
PASS tests/storm_reason_qualifies_test.sh
PASS tests/thermal_threshold_migration_test.sh
PASS tests/untrusted_piece_c2_test.sh
PASS tests/version_guard_preprocessor_test.sh
PASS tests/wake_summary_led_test.sh
PASS tests/watchdog_alert_code_test.sh
PASS tests/watchdog_inferred_classification_test.sh
PASS tests/battery_authority_commit_sites_structural_test.py
PASS tests/battery_authority_seam_structural_test.py
PASS tests/battery_authority_structural_test.py
PASS tests/boron_soc_commit_test.py
PASS tests/clock_hibernate_helpers_move_structural_test.py
PASS tests/clock_owner_structural_test.py
PASS tests/clock_resync_wiring_test.py
PASS tests/clock_trust_standard_structural_test.py
PASS tests/close_before_night_sleep_test.py
PASS tests/connect_hold_base_delta.py
PASS tests/connect_no_modem_wait_structural_test.py
PASS tests/connection_mode_downgrade_structural_test.py
PASS tests/connectivity_failsafe_move_structural_test.py
PASS tests/connectivity_failsafe_stage1_retired_test.py
PASS tests/daily_cleanup_boundary_test.py
PASS tests/debounce_single_source_structural_test.py
PASS tests/default_settings_coverage_test.py
PASS tests/deliberate_reset_flush_test.py
PASS tests/exerciser_baseline_test.py
PASS tests/external_rtc_structural_test.py
PASS tests/external_watchdog_feed_test.py
PASS tests/facade_header_isolation_test.py
PASS tests/firmware_update_wiring_structural_test.py
PASS tests/hibernate_cycle_single_owner_structural_test.py
PASS tests/hibernate_result_structural_test.py
PASS tests/loop_forensics_move_structural_test.py
PASS tests/loop_stage_sleep_prep_exclusion_test.py
PASS tests/modem_health_owner_structural_test.py
PASS tests/modem_teardown_confirmation_logging_test.py
PASS tests/occupancy_ends_at_close_structural_test.py
PASS tests/persisted_layout_preservation_test.py
PASS tests/persistence_facade_fanin_structural_test.py
PASS tests/pmic_latch_call_site_structural_test.py
PASS tests/power_constants_structural_test.py
PASS tests/pre_bind_rtc_test.py
PASS tests/publish_with_ack_structural_test.py
PASS tests/release_upload_job_test.py
PASS tests/report_payload_fields_test.py
PASS tests/report_publisher_move_structural_test.py
PASS tests/reporting_interval_store_seam_structural_test.py
PASS tests/reporting_policy_clock_owner_structural_test.py
PASS tests/reset_cause_structural_test.py
PASS tests/reset_reason_guard_structural_test.py
PASS tests/retained_boot_structural_test.py
PASS tests/s2_alarm_watchdog_wake_structural_test.py
PASS tests/s2_hibernate_normalise.py
PASS tests/s2_transcript_normalise.py
PASS tests/serial_settle_test.py
PASS tests/sleep_breadcrumb_sequence_test.py
PASS tests/sleep_cloud_gate_structural_test.py
PASS tests/sleep_config_ownership_structural_test.py
PASS tests/sleep_duration_consumes_openness_test.py
PASS tests/sleep_execution_structural_test.py
PASS tests/sleep_plan_structural_test.py
PASS tests/sleep_preflight_structural_test.py
PASS tests/sleep_teardown_structural_test.py
PASS tests/sleep_wake_structural_test.py
FAIL tests/thermal_coupling_structural_test.py (exit 1)
FAIL: readTmp112TemperatureC() is referenced from outside SensorManager.h/.cpp: ['/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-09-001-stage6/basesrc/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-896/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/base/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/host-tree/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/work/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-895/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/base/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/new/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6-r2/copy/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-09-001-stage6/basesrc/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-896/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/base/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/host-tree/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/work/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-895/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/base/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/new/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6-r2/copy/src/sensors/SensorManager.h']
PASS tests/wake_gate_single_owner_structural_test.py
PASS tests/webhook_timeout_range_test.py
SUMMARY 136/137 passed, 1 failed
<shellId: 9 completed with exit code 1>
```

</details>


---

<sub>5m 54s</sub>

### Copilot

The full host suite is **136/137**; the sole failure is `thermal_coupling_structural_test.py`, caused only by pre-existing `src/` copies under other `build-tmp/WO-*` directories that I am not authorized to delete. `release_title.sh` passed (did not skip). I’m now resolving the mandated second ARM build type and preparing fresh candidate/base build paths.

---

<sub>5m 54s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/AI\_DEVELOPMENT\_WORKFLOW.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/AI_DEVELOPMENT_WORKFLOW.md (lines 16-135)`

<details>
<summary>97 lines</summary>

```
## 2. Roles and responsibilities

This table is the authority for who does what. The sections below expand on it;
nothing elsewhere in this document or the repository overrides it.

| Role | Who | Does | Never |
|---|---|---|---|
| Architect | Claude, in the Claude app chat | Authors and revises Work Orders; makes design decisions together with Chip; recommends model tiers | Approves its own architecture; commits, pushes, merges, or operates devices |
| Workflow controller | Claude Code | Dispatches Copilot and Codex through their CLIs; runs read-only investigation (repository, Fleet Ops, telemetry); runs builds and tests; performs workflow completeness checks; makes narrow edits only when pre-authorized case by case; commits and pushes each WO's records on the WO branch at the end of each stage; after the architect's Stage 8, commits the verified implementation and opens the WO's PR | Commits unverified source; merges, releases, or operates devices |
| Pre-approval investigator (Stage 4) | Codex | Independent investigation of the evidence and the proposed architecture, before approval | Rewrites the Architect's proposal; edits source; merges |
| Implementer (Stage 6) | GitHub Copilot | Implements the approved Work Order as an uncommitted working-tree diff | Changes the approved architecture; commits, pushes, or merges |
| Verifier (Stage 7) | Codex | Adversarial verification of the diff against the Work Order, including mutation checks | Makes lasting source edits (mutations are restored byte-identically); commits, pushes, or merges |
| Chief Engineer | Chip (the user) | Sole authority for Stage 5 approval, merges, releases, and device operations; may commit and push at any time; also performs the "AWS agent" role personally | — |

### Architect — Claude (app chat)

**Primary purpose:** Convert operational evidence into an actionable architecture, and own the Engineering Work Order.

**Responsibilities:**

- Establish an initial problem statement and root-cause hypotheses.
- Produce architectural options with risks and tradeoffs.
- Request an independent investigation from Codex (dispatched by Claude Code).
- Reconcile Codex findings with its original analysis.
- Produce the final Engineering Work Order for Chip’s approval, and revise it as decisions are made.
- Make design decisions together with Chip.
- Recommend the model tier for each dispatch (see §5).

**Restrictions:**

- Must not approve its own architecture.
- Must not commit, push, merge, or release code.
- Must not merge pull requests. Agents may open PRs; only the user merges. A request to "open a PR" never includes merging. (Added 2026-10-02: the v33 PR was merged when only opening it was intended.)
- Must not operate, configure, restart, or update Fleet devices.

### Claude Code — Workflow Controller

**Primary purpose:** Coordinate the engineering workflow: gather evidence, dispatch the other agents, and check that each stage is complete.

**Responsibilities:**

- Monitor or receive engineering tasks, defect reports, and Fleet incidents.
- Read the complete GitHub repository, history, issues, CI results, and relevant documentation.
- Query the Fleet Ops API for telemetry and serial logs.
- Correlate firmware versions, device identifiers, timestamps, events, and failures.
- Identify missing evidence and conduct additional read-only investigation.
- Dispatch Copilot (Stage 6) and Codex (Stages 4 and 7) through their CLIs, in the format in §4.
- Run builds and tests to confirm what the other agents report.
- Track the task through investigation, implementation, validation, and closure.
- Compare post-change telemetry with the original failure evidence.

**Restrictions:**

- Must not modify production source code, except narrow edits Chip pre-authorizes case by case, with the scope stated.
- Commits and pushes only (Chip, 2026-10-08):
  - each WO's records (the WO file, dispatches, reports and verdicts) on the WO branch at the end of each stage;
  - the verified implementation, when it opens the WO's PR after the architect's Stage 8.

  Must not merge or release code.
- Must not merge pull requests. Agents may open PRs; only the user merges. A request to "open a PR" never includes merging. (Added 2026-10-02: the v33 PR was merged when only opening it was intended.)
- Must not operate, configure, restart, or update Fleet devices.
- Fleet Ops access must be read-only.
- May write planning artifacts or draft GitHub issues only where specifically authorized.
- Must not write hidden or cryptically named temporary artifacts. See
  "Temporary build and test artifacts" below.

### Verifying compile-time flags — all agents

Applies to Copilot, Codex, and Claude Code equally.

Several features in this project are gated by build flags in
`src/BuildProfile.h` (`ENABLE_RTC_SKEW_TEST`, `ENABLE_PMIC_CHARGE_CYCLE_TEST`,
`ENABLE_DIAGNOSTICS_PUBLISH_MODE`, `ENABLE_BORON_USB_SOURCE_OVERRIDE`). Some of
them, when enabled, deliberately do harmful things — the RTC skew hook writes a
knowingly wrong time to the AB1805. The claim "this compiles out of a default
build" is therefore a **safety property**, and it is the property most likely to
be verified against a binary that does not correspond to the source.

**Required when verifying that a flag-gated feature is present or absent:**

- **Delete the object file for the affected translation unit and rebuild.**
  Clearing `target/` is *not* a clean build — it holds link output only. The
  compiled objects live at
  `~/.particle/toolchains/deviceOS/<ver>/build/target/user/platform-<id>-m/<app>/`.
- **Start every build type from clean objects, or stale object files are
  reused.** A flag passed only on the command line changes no file timestamp,
  so `make` sees nothing to rebuild and silently links the previous build's
  objects. Found 2026-09-28 in WO-2026-09-28-001, when the first bench builds
  with `-DENABLE_DIAGNOSTICS_PUBLISH_MODE=1` reused the release objects. In
  this Device OS tree (6.6.0):
  - **Agents:** use a fresh `BUILD_PATH_BASE` for every build type, in a
    directory that doesn't exist yet, for example
    `build-tmp/<wo>-stage7/obj-release` and `…/obj-bench`.
  - **Reusing a path** (for example, Chip in a terminal): run `make clean` in
    `deviceOS/6.6.0/main` with the same `PLATFORM`, `APPDIR` and
    `BUILD_PATH_BASE` arguments as the build.

  Workbench's `make clean-user` (from `buildscripts/<ver>/Makefile`) only runs
  `make clean` in `deviceOS/<ver>/main` with Workbench's own arguments, so it
  cleans only Workbench's default build path under
  `deviceOS/<ver>/build/target`. It does **not** clean a build made with the
  §3 command and its own `BUILD_PATH_BASE`. (Corrected 2026-10-07: this rule
  used to say `make clean-user`, which has no effect on agents' scratch
  builds.)
- **Keep build copies out of the repo while the host suite runs.** Structural
  tests scan the repository, and a copy of `src/` under `build-tmp/` fails
  `thermal_coupling_structural_test.py`. Run the suite before making the copy,
  or after removing it. (Temporary: remove this bullet once the test excludes
  `build-tmp/`; see the recovery plan, "Rollout and follow-ups".)
- Prove presence/absence with `nm` on the linked ELF **and** on the object
  itself. Never with `strings`.
- Record the `text`/`data` sizes at both flag values. A size that matches the
  *other* flag setting is the signature of a stale link.

**Prohibited:**

- **Restoring a build-config file in any way that rewrites its timestamp
  backwards.** `mv config.h.bak config.h` is the known example, but the rule is
  general: `cp -p`, `git stash pop`, `rsync -t`, archive extraction, and editor
  "revert file" can all restore content while preserving or backdating mtime.
```

</details>


---

<sub>5m 54s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/AI\_DEVELOPMENT\_WORKFLOW.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/AI_DEVELOPMENT_WORKFLOW.md (lines 360-455)`

<details>
<summary>69 lines</summary>

```
- Reject the proposed change

No source implementation begins before approval.

### Stage 6 — Implementation

Copilot, dispatched by Claude Code once Chip authorizes implementation, implements the approved Work Order locally.

If Copilot discovers that the plan cannot be implemented as approved, it stops and returns the issue to the Architect and Chip. It does not improvise a new architecture.

Copilot runs the approved verification commands and leaves all changes uncommitted.

### Stage 7 — Independent verification

Codex, dispatched by Claude Code, reviews:

- The complete diff
- Implementation Report
- Test results
- Static-analysis results
- Acceptance criteria
- Available staging or Fleet telemetry

Claude Code performs workflow completeness checks and compares the resulting behavior with the original incident evidence.

Dispatch Codex with codex exec <dispatch>; codex review --uncommitted rejects custom instructions (CLI 0.154.0).

The verdict is one of VERIFIED, VERIFIED WITH FIXES or NOT VERIFIED, with a two-line header (§4, "Stage 7 verdicts").

Any WO that adds, removes or changes how an alert is raised, ranked or cleared updates `docs/reference/alert-codes.md` in the same PR. Stage 7 checks it.

#### Mandatory: linkage verification

Every new module, function, or behavior introduced by a change must be proven
**reachable in the shipped image**, not merely present in the source tree. For
each one, both of the following are required before Stage 7 can pass:

1. **A production call site.** A caller in `src/`, outside the module's own
   files, its tests, and its comments. A module referenced only by its own unit
   test is not integrated.
2. **A symbol in the linked ELF.** Confirmed with `nm` on a symbolised build,
   not `strings` on the `.bin` — `strings` cannot see C++ symbols in a stripped
   artifact and will report nothing for a function that is present, which makes
   its silence meaningless in both directions.

Where a change is specified as a chain (for example, an evaluation feeding a
tier feeding a behavior), each link must be demonstrated, not just the
endpoints.

The linker garbage-collects uncalled code. A module can therefore compile
cleanly, pass a full unit-test suite, and contribute nothing whatsoever to
device behavior. Passing tests are evidence that code is *correct*, never that
it is *connected*.

This check was added on 2026-08-25 after WO-2026-08-25-001 reached Stage 7 with
two of its four functions absent from the artifact, having passed every other
verification.

#### Mandatory: local toolchain build

Every change must be built with the **local Device OS toolchain** before Stage 7
can pass. The Particle cloud compile is **not** a check at all since 5 Nov 2026:
the release build is the CI build (see "Release gate: the CI build", below).

The two use different include-search orders. A source file can compile cleanly in
the cloud and fail locally — or the reverse — so a cloud build passing is **not**
evidence that the firmware builds. The most common form is a header name that
collides with one Device OS ships (`Config.h` is the known case; Device OS has
`services/inc/Config.h`). Within `src/`, subdirectory files include app headers
by relative path (`"../Config.h"`) precisely to avoid this; a bare include is
resolution-order dependent and may work only by accident.

    export PATH=~/.particle/toolchains/buildtools/1.1.1/bin:~/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH
    cd ~/.particle/toolchains/deviceOS/6.6.0/main
    make -s PLATFORM=boron APPDIR=<copy-of-tree> TARGET_DIR=<copy>/localbuild \
         DEVICE_OS_PATH=~/.particle/toolchains/deviceOS/6.6.0 \
         BUILD_PATH_BASE=<fresh scratch dir that doesn't exist yet>

This is also the build that produces the symbolised ELF the linkage check above
requires, so the two checks share the work.

Use a new `BUILD_PATH_BASE` for each build type (see §2, "Verifying compile-time
flags"); `make clean-user` does not clean this path.

Added 2026-08-26 after WO-2026-08-25-001. An include rewritten from
`"../Config.h"` to `"Config.h"` broke the local build and survived **seven
implementation rounds and three independent Stage 7 reviews** — because every
acceptance test, on every side, used the cloud compiler. Codex had flagged the
same collision class in round 3 and it was recorded as an environment quirk
rather than a defect class. It was found only when the engineer tried to flash a
device.

The general lesson, which is the same one behind the linkage check above:
**verifying with an instrument that cannot see the failure is not verification.**

#### Release gate: the CI build (once per release; replaces the Particle cloud compile, 5 Nov 2026)
```

</details>


---

<sub>5m 54s</sub>

### `rg`

**second|required build type|build type|DEBUG\_BUILD|release build|debug build|AI\_DEVELOPMENT|TESTING\_BUILD|BUILD\_TYPE**

`"second|required build type|build type|DEBUG_BUILD|release build|debug build|AI_DEVELOPMENT|TESTING_BUILD|BUILD_TYPE" in {AI_DEVELOPMENT_WORKFLOW.md,docs/work-orders/*.md,buildscripts/**/*,Makefile,project.properties}`

<details>
<summary>111 matches</summary>

```
[grep content: 10002 matches across 503 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; compact summary]
AI_DEVELOPMENT_WORKFLOW.md (63 match(es)):
  97- Clearing `target/` is *not* a clean build — it holds link output only. The
  103- objects. Found 2026-09-28 in WO-2026-09-28-001, when the first bench builds
  108- `build-tmp/<wo>-stage7/obj-release` and `…/obj-bench`.
  423-
  441: Use a new `BUILD_PATH_BASE` for each build type (see §2, "Verifying compile-time
  457- *Standing rule, architect and Chip, 5 Nov 2026. It retires the cloud-compi ... [+312 chars] ... 09, and the live release-pipeline dry runs (v48.90 published, v48.91 refused).*
  516- - Expected state transitions
  521- Claude Code prepares a closure report. Chip decides whether the result is accepted, rolled back, or returned for further work.
  556-
  788: 4. **The two-round rule.** If two implementation rounds each add new mecha ... [+416 chars] ...  the reason. Any new finding goes to the recovery plan, not into a third round.
  842- **(h) Every verification step names its environment:**
  848-
  ... 51 more match(es) omitted in this file
docs/work-orders/WO-2026-10-09-003-step0-claude-code-dispatch.md (1 match(es)):
  5-
  6- # WO-2026-10-09-003 Step 0: the modem standby latch
  7-
  8: **Workflow:** `AI_DEVELOPMENT_WORKFLOW.md` §3 Stage 2, §12.1 (history first), §13 (b) and (c).
  9-
  10- **Plain goal:** a device whose standby was suppressed after a slow teardown gets standby back without needing a reboot, unless its modem is genuinely still failing.
  11-
docs/work-orders/2026-11-05-v49-release-and-soak.md (1 match(es)):
  1- # v49 release and bench soak (v49.1-DurableResets)
  2-
  3: **Author:** Claude Code, 5 Nov 2026, from `2026-10-31-v48-release-and-soak.md ... [+61 chars] ... elease gate: the CI build"), §13 (g), (h), (i), (j); Stage 9 (release pipeline)
  4- **Agents:** soak and baseline runs, a **Sonnet subagent, medium**, read-only. Report the model used.
  5- **Budget:** 0 `src/` lines beyond the version string.
  6-
docs/work-orders/WO-2026-11-04-002-stage6-copilot-report.md (7 match(es)):
  6-
  7- **Q1: is the chip free for `ab1805.setup()` in the same boot after `disable()`?** Source says mostly yes; not provable.
  8- - `ExternalTime.disable()` = `hal_exrtc_unbind(instance_)` (`wiring/inc/spar ... [+115 chars] ... EXRTC_CONFIG_DATA`, and **always returns 0** (errors from `end()` are ignored).
  9: - `Am18x5::end()` (`hal/shared/am18x5.cpp:529-558`): WDI pin (D5) → `INPUT`; ... [+226 chars] ... nitialized_ = false` (SCOPE_GUARD), so `isPresent()` is false (`am18x5.h:210`).
  10- - I2C is **not** released: `begin()` only inits/begins it if not yet enabled ... [+14 chars] ... ver calls `hal_i2c_end`. Wire stays enabled (shared bus; fine for `AB1805_RK`).
  11- - Device OS-side time source: `hal_rtc_init` (`hal/src/nRF52840/rtc_hal.cpp ... [+267 chars] ...  from the internal clock (no step; it drifts the way an unbound device's does).
  12- - Nothing else in `hal_exrtc_*` keeps using the chip after `end()` (all of  ... [+108 chars] ... om `hal_rtc_init` (`rtc_hal.cpp:80`; rtl872x `:331`), i.e. not again this boot.
docs/work-orders/WO-2026-12-15-001-no-daily-total-when-untrusted.md (7 match(es)):
  2-
  3- **Author:** architect, 15 Dec 2026 · **Status:** APPROVED by Chip, 15 Dec 202 ... [+83 chars] ...  Dev-09 on 5092 reported `dailyoccupancy` 1438 on 453 reports, 28 Nov to 4 Dec.
  4- **Base:** `main` at `4a7cce0` · **Branch:** `wo/2026-12-15-001-daily-total-untrusted`.
  5: **Workflow:** `AI_DEVELOPMENT_WORKFLOW.md` §3 Stages 5–8; §4 (dispatch format, verdicts, at most two Codex rounds); §6 (WO contents).
  6- **Agents (§5):**
  7- - Step 0: **Claude Code**, read-only.
  8- - Stage 6: **Copilot, standard model, medium reasoning.**
docs/work-orders/2026-10-12-v41-release-and-soak.md (1 match(es)):
  1- # v41 release and bench soak
  2-
  3: **Author:** architect, 2026-10-12 · **Workflow:** `AI_DEVELOPMENT_WORKFLOW.md` §2, §13 (h), (i), (j)
  4- **Agent:** Claude Code (release PR, then soak grading). No model dispatch needed. **Budget:** 0 `src/` lines beyond the version bump.
  5-
  6- ## Plain goal
docs/work-orders/WO-2026-11-11-003-stage7-r2-verdict.md (24 match(es)):
  5-
  7- |---|---|---|
  9: | 2 | FAIL | Low source defect: `src/state/State_Modes.cpp:78-79` logs the pre-fallback value—0 seconds for zero—immediately before applying 300 seconds. |
  11- | 4 | PASS | The `+9/-1` structural-test edit maps back exactly the two intended replacements. An unrelated `Log.info` added to `State_Modes.cpp` was rejected. |
  13- | 6 | PASS | Budget, host suite, two fresh Device OS builds, `nm`, and `objdump` passed. |
  28- Findings:
  31-
  33-
  35-
  37-
  39-
  41-
  ... 12 more match(es) omitted in this file
docs/work-orders/WO-2026-10-21-001-stage6-copilot-dispatch.md (14 match(es)):
  5- - **Edit:**
  6- - `src/state/State_Sleep.cpp` **only** in `src/`: option D (below).
  7- - **Tests:** extend the S-1 harness (`tests/sleep_teardown_equivalence_test. ... [+186 chars] ...  tests named below; widen `clock_owner_structural_test.py`; report each change.
  9- - **Scratch directory:** `build-tmp/wo20261021-001-stage6/`. Remove **only it** when you finish.
  10-
  11- **Not authorized:**
  46- - **Re-anchor (ruling 8), each with the mutation it must fail:** `occupancy ... [+748 chars] ... touched, make it skip block and trailing comments (S-1 C1); otherwise leave it.
  47- - **Mutations (each in a scratch copy; each must fail the transcript or a n ... [+460 chars] ... the tests that run the code, and note that a few structural tests need history.
  48- - **Golden payload test** unchanged; **full suite** before and after, `N/N (sh via zsh, py via python3)`, serial; baseline **93**.
  50- - `git diff --check` clean on new lines; `wc -l State_Sleep.cpp` (1,331 before).
  51-
  52- ## Implementation Report (≤ 150 lines, your final message)
  ... 2 more match(es) omitted in this file
docs/work-orders/WO-2026-10-19-004-stage6-copilot-dispatch.md (14 match(es)):
  9- - `src/state/State_Report.cpp`: replace the daily-close block at `:85–91` with `clearAtDailyClose()` (keep the surrounding code and its comment);
  10- - `src/state/StateMachine.h` **only** if a declaration must move (the four fields stay declared there).
  11- - **Tests:** re-point `standby_latch_daily_clear_test.{sh,cpp}`; add the new ... [+27 chars] ... eck `conn_phase_modem_off_test.sh` still finds its markers; report each change.
  13- - **Scratch directory:** **`build-tmp/wo20261019-004-stage6/`**. Remove **only it** when you finish.
  14-
  15- **Not authorized:**
  43- - **Byte-identical moved bodies** (the two latch functions, thresholds, enum ... [+37 chars] ... its on moved lines are waived only where the original has the same whitespace).
  44- - **Mutations, each in a scratch copy, each must fail a named test (or be r ... [+182 chars] ...  a latch field in `State_Connect.cpp`; (5) a `retained` probe in each new file.
  45- - **Golden payload test** unchanged; **full suite** before and after, `N/N (sh via zsh, py via python3)`, **run serially, one suite at a time**; the baseline at `HEAD` is 87.
  47- - **`wc -l`** for `State_Sleep.cpp` (before 1725), `State_Connect.cpp` (754) and `State_Report.cpp` (333).
  48-
  49- ## Implementation Report (required, as your final message)
  ... 2 more match(es) omitted in this file
docs/work-orders/2026-10-25-item-20-hour-straddler-step0-report.md (71 match(es)):
  2-
  8-
  44- 8. Reporting serializes `occ=1` and the unchanged daily total, sets `lastReport`, and does not touch the session: `src/state/State_Report.cpp:67-95`.
  50-
  56-
  64- `extra ≈ S - L + δ`
  70- ### 4. Does extra length equal extra credit?
  77-
  84- - Once a particular report interrupts an already-open debounce, the excess i ... [+29 chars] ... port sleep begins, not another independent addition of the configured debounce.
  101-
  108- 5. **Ruled out: report restarts the session start.** `occupancyStartTime` i ... [+20 chars] ... ed transition; an already occupied PIR and an hourly report leave it unchanged.
  116- No files were edited.
  ... 59 more match(es) omitted in this file
[omitted 9799 match(es) in 493 file(s)]
[extensions: .md=503]
```

</details>


---

<sub>5m 57s</sub>

### `rg`

**default and .\* build|two fresh Device OS|obj-release|obj-bench|DEBUG\_BUILD|TESTING\_BUILD**

`"default and .* build|two fresh Device OS|obj-release|obj-bench|DEBUG_BUILD|TESTING_BUILD" in *stage6*report.md (docs/work-orders)`

<details>
<summary>25 matches</summary>

```
[grep content: 20 matches across 4 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders; delimited groups]

WO-2026-11-03-005-stage6-copilot-report.md (5 match(es)):
  49- 
  50- ## Build and linkage
  51: Local toolchain, Device OS 6.6.0, boron, fresh `BUILD_PATH_BASE` (`build-tmp/wo-2026-11-03-005-stage6/obj-release`): built OK (rc 0, 3m54s, only pre-existing library warnings). `text 151692 / data 1114 / bss 2200`; `tree.bin` 152,810 B, sha256 `8245ea0ce7c38b0e31cb479505ff0973dc8cef2f4a9036ecd950704e2370c38d`.
  52- `nm`/`objdump` on the ELF (`build-tmp/wo-2026-11-03-005-stage6/nm-evidence.txt`): `000c1b9c T flushAllBeforeReset()`; `bl flushAllBeforeReset()` in `ThrashGuard::loop` (1), `connectivityFailsafeSupervisor` (2), `handleErrorState` (2), `handleSleepingState` (2: heap guard inlined, sleep exhausted) = 7. No caller in `loop()` (OOM). Facades present: `CurrentReadings::flushNow`, `SystemConfig::SensorSettings::flushNow`.
  53- The scratch tree and object dir were removed after the build; `build.log` and `nm-evidence.txt` remain.

WO-2026-11-03-004-stage6-copilot-report.md (5 match(es)):
  7- - Host suite: **108/109 on the full run (sh via zsh, py via python3)**. The one failure, `alert19_clears_after_report_test.sh`, is flaky: its log shows PASS and it passed 3 of 3 reruns alone. Counting it as passing, 109/109. Its failure on the full run was not diagnosed (it also failed once earlier, before any test edit).
  8- - No pre-change baseline run was possible (`git checkout` / `git archive` were denied), so "108 before" is assumed, not confirmed.
  9: - Local build: Device OS 6.6.0, boron, fresh `BUILD_PATH_BASE=build-tmp/wo-2026-11-03-004-stage6/obj-release`, rc=0, text 151692 / data 1114 / bss 2200. Log: `build.log` in that directory.
  10- 
  11- ## src/ change (net -4 lines; budget +16)

WO-2026-11-03-006-stage6-r2-copilot-report.md (5 match(es)):
  55- - `persisted_layout_preservation_test.py` and `retained_boot_structural_test.py`: green.
  56- - S-4/S-6 fixtures (`tests/fixtures/`): untouched, no diff against the round-1 head.
  57: - Build: Device OS 6.6.0, boron, fresh `BUILD_PATH_BASE=build-tmp/wo-2026-11-03-006-stage6-r2/obj-release`, rc=0, text/data/bss **152036 / 1114 / 2208** (the same as round 1). `nm tree.elf`: `closeOccupancySessionSafely` (W, `c1d40`), `updateOccupancyState` (`c25ac`), `processSleepWakeEvent` (`c2770`), `debounceRemainingMs` (`c2510`). Four `bl c1d40` call sites, at `c2076`, `c25d2`, `c27a4` and `c2ac6` (idle, `updateOccupancyState`, wake, report). The credit log string is in the ELF.
  58- 
  59- ## Deviations and open questions

WO-2026-11-03-006-stage6-copilot-report.md (5 match(es)):
  40- ## Build and linkage
  41- 
  42: Device OS 6.6.0, boron, fresh `BUILD_PATH_BASE=build-tmp/wo-2026-11-03-006-stage6/obj-release`, rc=0, text/data/bss **152036 / 1114 / 2208** (C1: 151692/1114/2200). `nm` on `tree.elf`: `closeOccupancySessionSafely` (W, `c1d38`), `updateOccupancyState` (`c25bc`), `processSleepWakeEvent` (`c2780`), `debounceRemainingMs` (`c2520`); `bl c1d38` from `handleIdleState`, `updateOccupancyState`, `processSleepWakeEvent` and `handleReportingState` (the boundary close). `State_Modes.o` references `session` (U) and `Generalized-Core-Counter.o` defines it (B); the credit and straddler log strings are in the ELF.
  43- 
  44- Scratch left in `build-tmp/wo-2026-11-03-006-stage6/` (git-ignored). Not done: Dev-14 exerciser bench (Chip's step).
```

</details>


---

<sub>5m 57s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/BuildProfile.h.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/BuildProfile.h`

<details>
<summary>278 lines</summary>

```
#pragma once

/**
 * @file BuildProfile.h
 * @brief Single owner of compile-time build profile, logging policy and the
 *        compiled build-flags witness.
 *
 * @details
 * - FIELD builds must never block on USB serial.
 * - DEV builds may opt-in to blocking waits by defining
 *   ALLOW_BLOCKING_SERIAL_WAITS=1 at build time.
 * - Logging remains enabled in all profiles; these flags only affect
 *   whether blocking waits are compiled into the firmware.
 *
 * Profile selector (the one switch that picks a whole build shape):
 * - Release (the default): no build flag needed.
 * - Bench: -DBUILD_PROFILE_BENCH=1 turns on the bench diagnostics
 *   (ENABLE_DIAGNOSTICS_PUBLISH_MODE). It deliberately does NOT turn on
 *   ENABLE_RTC_SKEW_TEST, which stays an explicit, separately-requested flag.
 * - Any individual flag below can still be overridden with its own -D.
 *
 * Usage examples (build flags):
 * - FIELD (non-blocking): -DDEV_BUILD=0
 * - DEV (non-blocking): -DDEV_BUILD=1
 * - DEV (blocking waits enabled): -DDEV_BUILD=1 -DALLOW_BLOCKING_SERIAL_WAITS=1
 * - Bench profile: -DBUILD_PROFILE_BENCH=1
 * - Serial log level (0=none,1=error,2=warn,3=info+filters,4=all): -DSERIAL_LOG_LEVEL=4
 * - Connectivity failsafe bench test: -DCONNECTIVITY_FAILSAFE_TEST_MODE=1
 * - PMIC forensics override: -DENABLE_PMIC_FORENSICS=0
 * - Ledger trace logging: -DENABLE_LEDGER_TRACE=1
 * - Connect trace logging: -DENABLE_CONNECT_TRACE=1
 * - Connect decision trace logging: -DENABLE_CONNECT_DECISION_TRACE=1
 * - Performance trace logging: -DENABLE_PERF_TRACE=1
 * - Sleep-gate trace logging: -DENABLE_GATE_TRACE=1
 * - Sleep routine trace logging: -DENABLE_SLEEP_TRACE=1
 * - Routine config trace logging: -DENABLE_CONFIG_TRACE=1
 * - Diagnostics publish mode: -DENABLE_DIAGNOSTICS_PUBLISH_MODE=1
 * - RTC skew bench hook (Boron only): -DENABLE_RTC_SKEW_TEST=1
 *
 * WO-2026-08-24-001: the Boron USB power-source override in
 * PowerManager::refreshInputProfile() previously had its own build flag
 * (ENABLE_BORON_USB_SOURCE_OVERRIDE) which was found compiled OFF in a
 * shipped product build despite the source default being 1 and the version
 * string being identical to a build where it was ON -- an undetectable
 * silent-drift failure mode. The flag has been removed; the override now
 * compiles unconditionally on Boron (still gated only by the real
 * PLATFORM_ID == PLATFORM_BORON platform check in PowerManager.cpp). Its own
 * `usbEnumerated` predicate already self-limits cost on non-USB devices.
 *
 * Trace flag notes:
 * - ENABLE_LEDGER_TRACE=1 enables detailed ledger request lifecycle logs.
 * - ENABLE_CONNECT_TRACE=1 enables connection acquire diagnostics.
 * - ENABLE_CONNECT_DECISION_TRACE=1 enables connection decision rationale logs.
 * - ENABLE_PERF_TRACE=1 enables successful report performance timing logs.
 * - ENABLE_GATE_TRACE=1 enables sleep gate polling/detail logs.
 * - ENABLE_SLEEP_TRACE=1 enables routine sleep/watchdog/pre-sleep battery logs.
 * - ENABLE_CONFIG_TRACE=1 enables routine config apply/validation diagnostics.
 * - Defaults remain 0 for field-safe release logging.
 *
 * Current repo defaults are set for field-safe behavior.
 * Switch to developer behavior by setting DEV_BUILD=1 (and optionally
 * ALLOW_BLOCKING_SERIAL_WAITS=1) at build time.
 */
#ifndef BUILD_PROFILE_BENCH
/**
 * @brief Build profile selector: 0 = release (default), 1 = bench.
 *
 * Bench turns on the bench diagnostics (ENABLE_DIAGNOSTICS_PUBLISH_MODE). It
 * must NOT turn on ENABLE_RTC_SKEW_TEST, which writes a deliberately wrong
 * RTC value and stays an explicit, separately-requested flag.
 */
#define BUILD_PROFILE_BENCH 0
#endif

#if (BUILD_PROFILE_BENCH != 0) && (BUILD_PROFILE_BENCH != 1)
#error "BUILD_PROFILE_BENCH must be 0 or 1"
#endif

#ifndef DEV_BUILD
/**
 * @brief Set to 1 for developer builds.
 */
#define DEV_BUILD 0
#endif

#ifndef FIELD_BUILD
/**
 * @brief Derived flag for field builds (true when DEV_BUILD=0).
 */
#define FIELD_BUILD (!DEV_BUILD)
#endif

#ifndef ALLOW_BLOCKING_SERIAL_WAITS
/**
 * @brief Allow explicit blocking waits for USB serial attachment.
 *
 * Disabled in v22-Diag-Soak: Pi forwarder now captures serial continuously,
 * so the bench-only forced wait serves no purpose and wastes battery on reset.
 */
#define ALLOW_BLOCKING_SERIAL_WAITS 0
#endif

#ifndef CONNECTIVITY_FAILSAFE_TEST_MODE
/**
 * @brief Bench-only override for connectivity failsafe timing.
 *
 * Set to 1 only for explicit test builds that need short stale/cooldown
 * windows. Production builds must leave this at 0.
 *
 * This is compile-time only. It is not sourced from cloud/ledger config,
 * and should not be toggled through Config.h. Enable it only with an
 * explicit build flag or a deliberate local edit in this build-profile layer.
 */
#define CONNECTIVITY_FAILSAFE_TEST_MODE 0
#endif

#if (CONNECTIVITY_FAILSAFE_TEST_MODE != 0) && (CONNECTIVITY_FAILSAFE_TEST_MODE != 1)
#error "CONNECTIVITY_FAILSAFE_TEST_MODE must be 0 or 1"
#endif

#ifndef ENABLE_PMIC_FORENSICS
/**
 * @brief Enable retained PMIC contradiction forensic instrumentation.
 *
 * Release v14 defaults this to 1 so contradiction counters, logs, and
 * startup/device-status telemetry are included in production soak builds.
 * Set to 0 only for an explicit comparison build that needs the PMIC
 * forensic path compiled out.
 */
#define ENABLE_PMIC_FORENSICS 1
#endif

#if (ENABLE_PMIC_FORENSICS != 0) && (ENABLE_PMIC_FORENSICS != 1)
#error "ENABLE_PMIC_FORENSICS must be 0 or 1"
#endif

#ifndef ENABLE_LEDGER_TRACE
#define ENABLE_LEDGER_TRACE 0
#endif

#if (ENABLE_LEDGER_TRACE != 0) && (ENABLE_LEDGER_TRACE != 1)
#error "ENABLE_LEDGER_TRACE must be 0 or 1"
#endif

#ifndef ENABLE_CONNECT_TRACE
#define ENABLE_CONNECT_TRACE 0
#endif

#if (ENABLE_CONNECT_TRACE != 0) && (ENABLE_CONNECT_TRACE != 1)
#error "ENABLE_CONNECT_TRACE must be 0 or 1"
#endif

#ifndef ENABLE_CONNECT_DECISION_TRACE
#define ENABLE_CONNECT_DECISION_TRACE 0
#endif

#if (ENABLE_CONNECT_DECISION_TRACE != 0) && (ENABLE_CONNECT_DECISION_TRACE != 1)
#error "ENABLE_CONNECT_DECISION_TRACE must be 0 or 1"
#endif

#ifndef ENABLE_PERF_TRACE
#define ENABLE_PERF_TRACE 0
#endif

#if (ENABLE_PERF_TRACE != 0) && (ENABLE_PERF_TRACE != 1)
#error "ENABLE_PERF_TRACE must be 0 or 1"
#endif

#ifndef ENABLE_GATE_TRACE
#define ENABLE_GATE_TRACE 0
#endif

#if (ENABLE_GATE_TRACE != 0) && (ENABLE_GATE_TRACE != 1)
#error "ENABLE_GATE_TRACE must be 0 or 1"
#endif

#ifndef ENABLE_SLEEP_TRACE
#define ENABLE_SLEEP_TRACE 0
#endif

#if (ENABLE_SLEEP_TRACE != 0) && (ENABLE_SLEEP_TRACE != 1)
#error "ENABLE_SLEEP_TRACE must be 0 or 1"
#endif

#ifndef ENABLE_CONFIG_TRACE
#define ENABLE_CONFIG_TRACE 0
#endif

#if (ENABLE_CONFIG_TRACE != 0) && (ENABLE_CONFIG_TRACE != 1)
#error "ENABLE_CONFIG_TRACE must be 0 or 1"
#endif

#ifndef ENABLE_RTC_SKEW_TEST
/**
 * @brief TEMPORARY DIAGNOSTIC: Write a deliberately wrong RTC value once on boot.
 *
 * Set to 1 to enable, then reflash. Runs automatically during setup(),
 * immediately after the bind and before the hibernate-wake
 * classification block: it reads the current AB1805 RTC value, writes back
 * a compile-time-skewed value (see RtcSkewTest::kSkewSeconds in
 * src/time/RtcSkewTest.h), and logs both readings. Deliberately NOT tied to
 * BUILD_PROFILE_BENCH: a bench build must not silently corrupt the RTC.
 * This reproduces the
 * Dev-11 field defect (RTC holding a plausible-but-wrong time, so
 * Time.isValid() is true but the value is bad) on demand, which a simple
 * LiPo/USB power-cycle cannot: that only clears the RTC to *unset*, a
 * different state that cannot reach hibernate at all (see
 * WO-2026-08-31-003).
 *
 * One-shot guard (backed by retained RAM - src/time/RtcSkewTest.h) fires
 * ONCE ACROSS RESETS, not once per boot: it does not re-arm on a
 * subsequent wake/reset while power is maintained, only on a fresh flash
 * or an explicit reset of the latch (Amendment A.2). Boron-only (the
 * AB1805 is Boron hardware). After the bench test completes, set back to 0
 * and reflash to remove the test from the binary - this must never ship in
 * a field build.
 */
#define ENABLE_RTC_SKEW_TEST 0
#endif

#if (ENABLE_RTC_SKEW_TEST != 0) && (ENABLE_RTC_SKEW_TEST != 1)
#error "ENABLE_RTC_SKEW_TEST must be 0 or 1"
#endif

#ifndef ENABLE_DIAGNOSTICS_PUBLISH_MODE
/**
 * @brief Batch PowerDiag/ChargeDiag lines and publish on next connect.
 *
 * When enabled, each PowerDiag/ChargeDiag/stale-SOC-resync diagnostic emission
 * within a connect/sleep cycle is also captured into a small in-RAM batch. Once
 * per cycle, at each true cycle-ending point, the batch is serialized to one
 * compact "pdiag" JSON event and queued via PublishQueuePosix, which persists
 * it to flash and drains it to Particle Cloud on the next connection - even
 * across a fully-disconnected soak. End-to-end verified in v22-Diag-Soak field
 * soak, including nightly heap-guard flush and JSON truncation fixes, and
 * survived real production failure (660s connect timeout). Promoted from
 * bench-only to field soak in v22-Diag-Soak. Not sourced from cloud/ledger.
 *
 * Defaults to the build profile: off in release, on in bench.
 */
#define ENABLE_DIAGNOSTICS_PUBLISH_MODE BUILD_PROFILE_BENCH
#endif

#if (ENABLE_DIAGNOSTICS_PUBLISH_MODE != 0) && (ENABLE_DIAGNOSTICS_PUBLISH_MODE != 1)
#error "ENABLE_DIAGNOSTICS_PUBLISH_MODE must be 0 or 1"
#endif

// ===== Serial logging policy =====
// Level and per-category filters are build profile, not application logic, so
// they live here; cloud/Particle_Functions.cpp instantiates the one
// SerialLogHandler from them.
#ifndef SERIAL_LOG_LEVEL
/** @brief Serial log level: 0=none, 1=error, 2=warn, 3=info+filters, 4=all. */
#define SERIAL_LOG_LEVEL 3
#endif

#if (SERIAL_LOG_LEVEL < 0) || (SERIAL_LOG_LEVEL > 4)
#error "SERIAL_LOG_LEVEL must be 0 (none), 1 (error), 2 (warn), 3 (info+filters) or 4 (all)"
#endif

/**
 * @brief Per-category log filters applied at SERIAL_LOG_LEVEL 3: holds noisy
 *        Device OS categories at WARN. Expanded inside the SerialLogHandler
 *        initializer list, so LOG_LEVEL_* resolves at the use site.
 */
#define SERIAL_LOG_CATEGORY_FILTERS                                            \
    {"mux", LOG_LEVEL_WARN}, {"system.nm", LOG_LEVEL_WARN},                    \
    {"system", LOG_LEVEL_WARN}, {"comm.dtls", LOG_LEVEL_WARN},                 \
    {"comm.protocol", LOG_LEVEL_WARN},                                         \
    {"comm.protocol.handshake", LOG_LEVEL_WARN},                               \
    {"net.pppncp", LOG_LEVEL_WARN}, {"app.ab1805", LOG_LEVEL_WARN}

// ===== Compiled build-flags witness (WO-2026-08-24-001) =====
// Compact bitmask of the build flags ACTUALLY compiled in, derived from the
// same conditions that gate each feature so it cannot silently drift from the
// shipped binary the way ENABLE_BORON_USB_SOURCE_OVERRIDE did. Defined once
// here, expanded at both emission sites (the Boot: serial line's "flags=" and
// the ledger firmware object's "flags").
//
// Bit positions are an external contract: fleet tooling reads this word, so a
// retired flag leaves its bit RESERVED rather than renumbering the rest.
// Reserved: 0x0400 (retired ENABLE_PMIC_TRACE), 0x1000 (retired
// ENABLE_PMIC_CHARGE_CYCLE_TEST); both were always 0 in a release build.
//
// Bit 0x4000 mirrors the SAME condition that gates the USB source override in
// PowerManager::refreshInputProfile(); set => override compiled in. A CLEAR
// bit is EXPECTED and CORRECT on non-Boron platforms; it is a defect signal
// ONLY on a Boron build. It is resolved where this header is processed, so an
// emitting translation unit must reach Particle.h (which defines
// PLATFORM_BORON) first; both do, via Config.h -> power/ConnectivityPolicy.h.
#if defined(PLATFORM_ID) && defined(PLATFORM_BORON) && (PLATFORM_ID == PLATFORM_BORON)
#define BUILD_FLAGS_BORON_USB_SOURCE_OVERRIDE_BIT 0x4000
#else
#define BUILD_FLAGS_BORON_USB_SOURCE_OVERRIDE_BIT 0
#endif

#define COMPILED_BUILD_FLAGS                                                   \
    ((DEV_BUILD ? 0x0001 : 0) |                                                \
     (ALLOW_BLOCKING_SERIAL_WAITS ? 0x0002 : 0) |                              \
     (CONNECTIVITY_FAILSAFE_TEST_MODE ? 0x0004 : 0) |                          \
     (ENABLE_PMIC_FORENSICS ? 0x0008 : 0) |                                    \
     (ENABLE_LEDGER_TRACE ? 0x0010 : 0) |                                      \
     (ENABLE_CONNECT_TRACE ? 0x0020 : 0) |                                     \
     (ENABLE_CONNECT_DECISION_TRACE ? 0x0040 : 0) |                            \
     (ENABLE_PERF_TRACE ? 0x0080 : 0) |                                        \
     (ENABLE_GATE_TRACE ? 0x0100 : 0) |                                        \
     (ENABLE_SLEEP_TRACE ? 0x0200 : 0) |                                       \
     (ENABLE_CONFIG_TRACE ? 0x0800 : 0) |                                      \
     (ENABLE_DIAGNOSTICS_PUBLISH_MODE ? 0x2000 : 0) |                          \
     BUILD_FLAGS_BORON_USB_SOURCE_OVERRIDE_BIT)
```

</details>


---

<sub>5m 57s</sub>

### `rg`

**BUILD\_PATH\_BASE=.\*(release|bench)|EXTRA\_CFLAGS|CFLAGS.\*ENABLE\_|TESTING\_BUILD|DEBUG\_BUILD**

`"BUILD_PATH_BASE=.*(release|bench)|EXTRA_CFLAGS|CFLAGS.*ENABLE_|TESTING_BUILD|DEBUG_BUILD" in *stage7*verdict.md (docs/work-orders)`

<details>
<summary>27 matches</summary>

````
[grep content: 5 matches across 4 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders; delimited groups]

WO-2026-10-25-001-stage7-verdict.md (1 match(es)):
  112- ### 10. ARM build and linkage — PASS
  113- 
  114: Command: the workflow’s Device OS 6.6.0 Boron `make -s` command with separate fresh `BUILD_PATH_BASE` directories and literal `EXTRA_CFLAGS=-frandom-seed=$$@`; before tree from `git archive HEAD`.
  115- 
  116- | Build | text | data | bss | `.backup` |

WO-2026-09-29-002-stage7-verdict.md (1 match(es)):
  14- Step 4 changes decoded instructions only within `Cloud::applyReportingConfig`: bounds, the 120000 literal-pool entry, and resulting address/alignment adjustments. Its symbol grows **`0x1e0 → 0x1e4`**. Instructions elsewhere are unchanged, and every compared section except `.text` remains byte-identical.
  15- 
  16: Fresh Device OS 6.4.1 Boron builds used **`'EXTRA_CFLAGS=-frandom-seed=$$@'`** and the WO’s seven sections in the specified order:
  17- 
  18- | Step | Bytes | Loadable-section SHA-256 |

WO-2026-10-21-004-stage7-verdict.md (1 match(es)):
  3- **Reviewer:** Codex · **Model:** `gpt-5.6-sol` (probed 2026-10-20, §5) · **Reasoning:** high
  4- 
  5: **Test interpreters:** **101/101** — 58 `.sh` suites via `zsh`, then 43 bare `.py` suites via `python3`, serial and one suite at a time. ARM builds used Device OS 6.4.1 Boron, GCC ARM 10.2.1, `-frandom-seed=p6`, and distinct fresh `BUILD_PATH_BASE` directories; the flag pair added `EXTRA_CFLAGS=-DDEV_BUILD=1`. Argon was not built.
  6- 
  7- Review target: implementation commit `a06b09a97226b5caeecd0ab1ded2b7029894c63f` against parent `cc3d157c5e84ed8ffe7652345c6f1932194d928c`; the parent's `src/` tree (`4a67dad9…`) and `State_Sleep.cpp` blob (`1caeb8c4…`) are identical to S-4 tip `e9475d7`. Current worktree tip `de4120a` adds only the Stage 6 result/controller reproduction and Stage 7 dispatch documentation.

WO-2026-09-28-001-stage7-verdict.md (2 match(es)):
  24-    ```
  25- 
  26: 2. **Release: PASS.** Used the README build command for Boron / Device OS 6.4.1 in scratch copies, after `make clean-user`, with `EXTRA_CFLAGS` unset. Confirmed cleaning removed `PowerDiagnostics.o`. `arm-none-eabi-nm -C -S` found **no** `flushDiagBatch`, `diagBatch`, `diagBatchCount`, or `diagBatchDroppedCount` in either the linked ELF or the rebuilt object. The `.bin` contains no `pdiag` and contains `v26-NoPdiag`.
  27- 
  28: 3. **Bench and final release: PASS.** After another `clean-user`, built with `EXTRA_CFLAGS="-DENABLE_DIAGNOSTICS_PUBLISH_MODE=1"`. Representative `nm` evidence:
  29- 
  30-    ```text
````

</details>


---

<sub>6m 5s</sub>

### `bash`

**Prepare ARM build trees**

```
$ set -e
root="$PWD/build-tmp/WO-2026-12-15-001-stage6-r2"
for name in app-current app-f240439 app-d842cce; do
  test ! -e "$root/$name"
done
mkdir "$root/app-current" "$root/app-f240439" "$root/app-d842cce"
git archive HEAD | tar -x -C "$root/app-current"
cp src/sensors/PIRSensor.cpp "$root/app-current/src/sensors/PIRSensor.cpp"
git archive f240439 | tar -x -C "$root/app-f240439"
git archive d842cce | tar -x -C "$root/app-d842cce"
echo "Prepared current, f240439, and d842cce build trees"
```

```
Prepared current, f240439, and d842cce build trees
<shellId: 10 completed with exit code 0>
```


---

<sub>8m 5s</sub>

### `bash`

**Build current release firmware**

```
$ set -o pipefail
export PATH="$HOME/.particle/toolchains/buildtools/1.1.1/bin:$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"
root="$PWD/build-tmp/WO-2026-12-15-001-stage6-r2"
cd "$HOME/.particle/toolchains/deviceOS/6.6.0/main"
make -s PLATFORM=boron APPDIR="$root/app-current" TARGET_DIR="$root/app-current/localbuild-release" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="$root/obj-current-release" 'EXTRA_CFLAGS=-frandom-seed=$$@' 2>&1 | tee "$root/build-current-release.log"
```

<details>
<summary>23 lines</summary>

```
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/localbuild-release/platform_user_ram.ld ...
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current//src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
   18 | #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)"
      |  ^~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current//src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
  978 | #if MUON_HAS_TMP112
      |     ^~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'bool LocalTimeSchedule::getNextScheduledTime(LocalTimeConvert&, std::function<bool(LocalTimeScheduleItem&)>) const':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/lib/LocalTimeRK/src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
  924 |             if (bResult && closestTime == 0 || tmpConvert.time < closestTime) {
      |                 ~~~~~~~~^~~~~~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::prevDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/lib/LocalTimeRK/src/LocalTimeRK.cpp:1244:12: warning: unused variable 'origTime' [-Wunused-variable]
 1244 |     time_t origTime = time;
      |            ^~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::nextDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/lib/LocalTimeRK/src/LocalTimeRK.cpp:1255:12: warning: unused variable 'origTime' [-Wunused-variable]
 1255 |     time_t origTime = time;
      |            ^~~~~~~~
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/localbuild-release/platform_user_ram.ld ...
   text	   data	    bss	    dec	    hex	filename
 151420	   1114	   2264	 154798	  25cae	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/localbuild-release/app-current.elf
<shellId: 11 completed with exit code 0>
```

</details>


---

<sub>8m 5s</sub>

### `bash`

**Build f240439 release firmware**

```
$ set -o pipefail
export PATH="$HOME/.particle/toolchains/buildtools/1.1.1/bin:$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"
root="$PWD/build-tmp/WO-2026-12-15-001-stage6-r2"
cd "$HOME/.particle/toolchains/deviceOS/6.6.0/main"
make -s PLATFORM=boron APPDIR="$root/app-f240439" TARGET_DIR="$root/app-f240439/localbuild-release" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="$root/obj-f240439-release" 'EXTRA_CFLAGS=-frandom-seed=$$@' 2>&1 | tee "$root/build-f240439-release.log"
```

<details>
<summary>23 lines</summary>

```
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/localbuild-release/platform_user_ram.ld ...
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439//src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
   18 | #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)"
      |  ^~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439//src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
  978 | #if MUON_HAS_TMP112
      |     ^~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'bool LocalTimeSchedule::getNextScheduledTime(LocalTimeConvert&, std::function<bool(LocalTimeScheduleItem&)>) const':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/lib/LocalTimeRK/src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
  924 |             if (bResult && closestTime == 0 || tmpConvert.time < closestTime) {
      |                 ~~~~~~~~^~~~~~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::prevDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/lib/LocalTimeRK/src/LocalTimeRK.cpp:1244:12: warning: unused variable 'origTime' [-Wunused-variable]
 1244 |     time_t origTime = time;
      |            ^~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::nextDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/lib/LocalTimeRK/src/LocalTimeRK.cpp:1255:12: warning: unused variable 'origTime' [-Wunused-variable]
 1255 |     time_t origTime = time;
      |            ^~~~~~~~
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/localbuild-release/platform_user_ram.ld ...
   text	   data	    bss	    dec	    hex	filename
 151324	   1114	   2264	 154702	  25c4e	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/localbuild-release/app-f240439.elf
<shellId: 12 completed with exit code 0>
```

</details>


---

<sub>8m 5s</sub>

### `bash`

**Build d842cce release firmware**

```
$ set -o pipefail
export PATH="$HOME/.particle/toolchains/buildtools/1.1.1/bin:$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"
root="$PWD/build-tmp/WO-2026-12-15-001-stage6-r2"
cd "$HOME/.particle/toolchains/deviceOS/6.6.0/main"
make -s PLATFORM=boron APPDIR="$root/app-d842cce" TARGET_DIR="$root/app-d842cce/localbuild-release" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="$root/obj-d842cce-release" 'EXTRA_CFLAGS=-frandom-seed=$$@' 2>&1 | tee "$root/build-d842cce-release.log"
```

<details>
<summary>23 lines</summary>

```
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/localbuild-release/platform_user_ram.ld ...
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce//src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
   18 | #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)"
      |  ^~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce//src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
  978 | #if MUON_HAS_TMP112
      |     ^~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'bool LocalTimeSchedule::getNextScheduledTime(LocalTimeConvert&, std::function<bool(LocalTimeScheduleItem&)>) const':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/lib/LocalTimeRK/src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
  924 |             if (bResult && closestTime == 0 || tmpConvert.time < closestTime) {
      |                 ~~~~~~~~^~~~~~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::prevDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/lib/LocalTimeRK/src/LocalTimeRK.cpp:1244:12: warning: unused variable 'origTime' [-Wunused-variable]
 1244 |     time_t origTime = time;
      |            ^~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::nextDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/lib/LocalTimeRK/src/LocalTimeRK.cpp:1255:12: warning: unused variable 'origTime' [-Wunused-variable]
 1255 |     time_t origTime = time;
      |            ^~~~~~~~
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/localbuild-release/platform_user_ram.ld ...
   text	   data	    bss	    dec	    hex	filename
 151420	   1114	   2264	 154798	  25cae	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/localbuild-release/app-d842cce.elf
<shellId: 13 completed with exit code 0>
```

</details>


---

<sub>8m 10s</sub>

### Copilot

All three fresh release builds pass. Candidate is **151420/1114/2264**, identical in size to `d842cce` and +96 text versus `f240439`; warning sets are identical and pre-existing. I’m running the corresponding fresh bench-profile builds next.

---

<sub>10m 1s</sub>

### `bash`

**Build current bench firmware**

```
$ set -o pipefail
export PATH="$HOME/.particle/toolchains/buildtools/1.1.1/bin:$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"
root="$PWD/build-tmp/WO-2026-12-15-001-stage6-r2"
cd "$HOME/.particle/toolchains/deviceOS/6.6.0/main"
make -s PLATFORM=boron APPDIR="$root/app-current" TARGET_DIR="$root/app-current/localbuild-bench" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="$root/obj-current-bench" 'EXTRA_CFLAGS=-frandom-seed=$$@ -DBUILD_PROFILE_BENCH=1' 2>&1 | tee "$root/build-current-bench.log"
```

<details>
<summary>23 lines</summary>

```
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/localbuild-bench/platform_user_ram.ld ...
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current//src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
   18 | #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)"
      |  ^~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current//src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
  978 | #if MUON_HAS_TMP112
      |     ^~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'bool LocalTimeSchedule::getNextScheduledTime(LocalTimeConvert&, std::function<bool(LocalTimeScheduleItem&)>) const':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/lib/LocalTimeRK/src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
  924 |             if (bResult && closestTime == 0 || tmpConvert.time < closestTime) {
      |                 ~~~~~~~~^~~~~~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::prevDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/lib/LocalTimeRK/src/LocalTimeRK.cpp:1244:12: warning: unused variable 'origTime' [-Wunused-variable]
 1244 |     time_t origTime = time;
      |            ^~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::nextDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/lib/LocalTimeRK/src/LocalTimeRK.cpp:1255:12: warning: unused variable 'origTime' [-Wunused-variable]
 1255 |     time_t origTime = time;
      |            ^~~~~~~~
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/localbuild-bench/platform_user_ram.ld ...
   text	   data	    bss	    dec	    hex	filename
 152392	   1114	   2512	 156018	  26172	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/localbuild-bench/app-current.elf
<shellId: 16 completed with exit code 0>
```

</details>


---

<sub>10m 1s</sub>

### `bash`

**Build f240439 bench firmware**

```
$ set -o pipefail
export PATH="$HOME/.particle/toolchains/buildtools/1.1.1/bin:$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"
root="$PWD/build-tmp/WO-2026-12-15-001-stage6-r2"
cd "$HOME/.particle/toolchains/deviceOS/6.6.0/main"
make -s PLATFORM=boron APPDIR="$root/app-f240439" TARGET_DIR="$root/app-f240439/localbuild-bench" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="$root/obj-f240439-bench" 'EXTRA_CFLAGS=-frandom-seed=$$@ -DBUILD_PROFILE_BENCH=1' 2>&1 | tee "$root/build-f240439-bench.log"
```

<details>
<summary>23 lines</summary>

```
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/localbuild-bench/platform_user_ram.ld ...
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439//src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
   18 | #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)"
      |  ^~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439//src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
  978 | #if MUON_HAS_TMP112
      |     ^~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'bool LocalTimeSchedule::getNextScheduledTime(LocalTimeConvert&, std::function<bool(LocalTimeScheduleItem&)>) const':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/lib/LocalTimeRK/src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
  924 |             if (bResult && closestTime == 0 || tmpConvert.time < closestTime) {
      |                 ~~~~~~~~^~~~~~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::prevDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/lib/LocalTimeRK/src/LocalTimeRK.cpp:1244:12: warning: unused variable 'origTime' [-Wunused-variable]
 1244 |     time_t origTime = time;
      |            ^~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::nextDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/lib/LocalTimeRK/src/LocalTimeRK.cpp:1255:12: warning: unused variable 'origTime' [-Wunused-variable]
 1255 |     time_t origTime = time;
      |            ^~~~~~~~
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/localbuild-bench/platform_user_ram.ld ...
   text	   data	    bss	    dec	    hex	filename
 152296	   1114	   2512	 155922	  26112	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/localbuild-bench/app-f240439.elf
<shellId: 14 completed with exit code 0>
```

</details>


---

<sub>10m 1s</sub>

### `bash`

**Build d842cce bench firmware**

```
$ set -o pipefail
export PATH="$HOME/.particle/toolchains/buildtools/1.1.1/bin:$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"
root="$PWD/build-tmp/WO-2026-12-15-001-stage6-r2"
cd "$HOME/.particle/toolchains/deviceOS/6.6.0/main"
make -s PLATFORM=boron APPDIR="$root/app-d842cce" TARGET_DIR="$root/app-d842cce/localbuild-bench" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="$root/obj-d842cce-bench" 'EXTRA_CFLAGS=-frandom-seed=$$@ -DBUILD_PROFILE_BENCH=1' 2>&1 | tee "$root/build-d842cce-bench.log"
```

<details>
<summary>23 lines</summary>

```
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/localbuild-bench/platform_user_ram.ld ...
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce//src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
   18 | #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)"
      |  ^~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce//src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
  978 | #if MUON_HAS_TMP112
      |     ^~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'bool LocalTimeSchedule::getNextScheduledTime(LocalTimeConvert&, std::function<bool(LocalTimeScheduleItem&)>) const':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/lib/LocalTimeRK/src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
  924 |             if (bResult && closestTime == 0 || tmpConvert.time < closestTime) {
      |                 ~~~~~~~~^~~~~~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::prevDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/lib/LocalTimeRK/src/LocalTimeRK.cpp:1244:12: warning: unused variable 'origTime' [-Wunused-variable]
 1244 |     time_t origTime = time;
      |            ^~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::nextDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/lib/LocalTimeRK/src/LocalTimeRK.cpp:1255:12: warning: unused variable 'origTime' [-Wunused-variable]
 1255 |     time_t origTime = time;
      |            ^~~~~~~~
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/localbuild-bench/platform_user_ram.ld ...
   text	   data	    bss	    dec	    hex	filename
 152392	   1114	   2512	 156018	  26172	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/localbuild-bench/app-d842cce.elf
<shellId: 15 completed with exit code 0>
```

</details>


---

<sub>10m 7s</sub>

### Copilot

Bench builds also pass: candidate **152392/1114/2512**, matching `d842cce` and +96 text versus `f240439`; no new warnings. I’m extracting symbol/object linkage evidence now, then I’ll inspect the final diff and repository state without removing any pre-existing artifacts.

---

<sub>10m 7s</sub>

### `bash`

**Find linkage symbols**

```
$ root="$PWD/build-tmp/WO-2026-12-15-001-stage6-r2"
find "$root/obj-current-release" -type f \( -name 'PIRSensor.o' -o -name 'DailyBoundary.o' \) -print
export PATH="$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"
elf="$root/app-current/localbuild-release/app-current.elf"
arm-none-eabi-nm -C "$elf" | grep -E 'PIRSensor::reportFields|DailyBoundary::check|Clock::isTrusted'
```

<details>
<summary>6 lines</summary>

```
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/obj-current-release/user/platform-13-m/app-current/src/sensors/PIRSensor.o
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/obj-current-release/user/platform-13-m/app-current/src/time/DailyBoundary.o
000c5410 T DailyBoundary::check(long long)
000c50c8 T Clock::isTrusted()
000bfeec T PIRSensor::reportFields(char*, unsigned int, unsigned char) const
<shellId: 17 completed with exit code 0>
```

</details>


---

<sub>10m 7s</sub>

### `bash`

**Count build warnings**

```
$ root="$PWD/build-tmp/WO-2026-12-15-001-stage6-r2"
for log in "$root"/build-*.log; do
  printf '%s: ' "$(basename "$log")"
  grep -c 'warning:' "$log"
done
```

<details>
<summary>7 lines</summary>

```
build-current-bench.log: 5
build-current-release.log: 5
build-d842cce-bench.log: 5
build-d842cce-release.log: 5
build-f240439-bench.log: 5
build-f240439-release.log: 5
<shellId: 18 completed with exit code 0>
```

</details>


---

<sub>10m 7s</sub>

### `bash`

**Inspect final repository state**

`$ git --no-pager status --short --branch && printf '\nNUMSTAT\n' && git --no-pager diff f240439 --numstat -- src/ tests/ && printf '\nDIFF CHECK\n' && git --no-pager diff --check`

<details>
<summary>23 lines</summary>

```
## wo/2026-12-15-001-daily-total-untrusted...origin/wo/2026-12-15-001-daily-total-untrusted [ahead 1]
 M src/sensors/PIRSensor.cpp
 M tests/occupancy_report_by_mode_test.cpp
 M tests/occupancy_report_by_mode_test.sh
 M tests/report_payload_fields_test.py
 M tests/report_payload_golden_test.cpp
 M tests/report_payload_golden_test.sh
 M tests/stubs/pir_lifecycle/ReportFieldsTime.cpp
?? docs/work-orders/2026-12-19-dev09-overrange-step0.md

NUMSTAT
8	3	src/sensors/PIRSensor.cpp
119	9	tests/occupancy_report_by_mode_test.cpp
12	0	tests/occupancy_report_by_mode_test.sh
2	1	tests/pir_sensor_lifecycle_test.sh
2	1	tests/pir_sensor_reset_totals_test.sh
25	3	tests/report_payload_fields_test.py
46	4	tests/report_payload_golden_test.cpp
8	1	tests/report_payload_golden_test.sh
2	1	tests/reset_wiring_test.sh
2	1	tests/sensor_wake_source_test.sh
10	0	tests/stubs/pir_lifecycle/ReportFieldsTime.cpp

DIFF CHECK
<shellId: 19 completed with exit code 0>
```

</details>


---

<sub>10m 11s</sub>

### `bash`

**Verify PIR clock linkage**

```
$ set -e
root="$PWD/build-tmp/WO-2026-12-15-001-stage6-r2"
export PATH="$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"
pir="$root/obj-current-release/user/platform-13-m/app-current/src/sensors/PIRSensor.o"
daily="$root/obj-current-release/user/platform-13-m/app-current/src/time/DailyBoundary.o"
elf="$root/app-current/localbuild-release/app-current.elf"
out="$root/linkage-evidence.txt"
{
  echo 'PIRSensor.o references:'
  arm-none-eabi-nm -C "$pir" | grep -E 'DailyBoundary::check|Clock::isTrusted|PIRSensor::reportFields'
  echo
  echo 'DailyBoundary.o references:'
  arm-none-eabi-nm -C "$daily" | grep -E 'DailyBoundary::check|Clock::isTrusted'
  echo
  echo 'Linked ELF symbols:'
  arm-none-eabi-nm -C "$elf" | grep -E 'DailyBoundary::check|Clock::isTrusted|PIRSensor::reportFields'
  echo
  echo 'Linked reportFields calls:'
  arm-none-eabi-objdump -d -C "$elf" | sed -n '/<PIRSensor::reportFields(char\*, unsigned int, unsigned char) const>:/,/^$/p' | grep -E 'DailyBoundary::check|Clock::isTrusted|<PIRSensor::reportFields'
  echo
  echo 'Linked DailyBoundary::check calls:'
  arm-none-eabi-objdump -d -C "$elf" | sed -n '/<DailyBoundary::check(long long)>:/,/^$/p' | grep -E 'DailyBoundary::check|Clock::isTrusted'
} | tee "$out"
if arm-none-eabi-nm -C "$pir" | grep -q 'Clock::isTrusted'; then
  echo 'ERROR: PIRSensor.o still references Clock::isTrusted' >&2
  exit 1
fi
```

<details>
<summary>31 lines</summary>

```
PIRSensor.o references:
         U DailyBoundary::check(long long)
00000000 T PIRSensor::reportFields(char*, unsigned int, unsigned char) const

DailyBoundary.o references:
00000000 T DailyBoundary::check(long long)
         U Clock::isTrusted()

Linked ELF symbols:
000c5410 T DailyBoundary::check(long long)
000c50c8 T Clock::isTrusted()
000bfeec T PIRSensor::reportFields(char*, unsigned int, unsigned char) const

Linked reportFields calls:
000bfeec <PIRSensor::reportFields(char*, unsigned int, unsigned char) const>:
   bfef6:	d137      	bne.n	bff68 <PIRSensor::reportFields(char*, unsigned int, unsigned char) const+0x7c>
   bfefc:	4a21      	ldr	r2, [pc, #132]	; (bff84 <PIRSensor::reportFields(char*, unsigned int, unsigned char) const+0x98>)
   bff16:	f005 fa7b 	bl	c5410 <DailyBoundary::check(long long)>
   bff22:	d01f      	beq.n	bff64 <PIRSensor::reportFields(char*, unsigned int, unsigned char) const+0x78>
   bff28:	b993      	cbnz	r3, bff50 <PIRSensor::reportFields(char*, unsigned int, unsigned char) const+0x64>
   bff3a:	4a13      	ldr	r2, [pc, #76]	; (bff88 <PIRSensor::reportFields(char*, unsigned int, unsigned char) const+0x9c>)
   bff54:	4b0d      	ldr	r3, [pc, #52]	; (bff8c <PIRSensor::reportFields(char*, unsigned int, unsigned char) const+0xa0>)
   bff62:	dae2      	bge.n	bff2a <PIRSensor::reportFields(char*, unsigned int, unsigned char) const+0x3e>
   bff76:	4a06      	ldr	r2, [pc, #24]	; (bff90 <PIRSensor::reportFields(char*, unsigned int, unsigned char) const+0xa4>)
   bff80:	e7f0      	b.n	bff64 <PIRSensor::reportFields(char*, unsigned int, unsigned char) const+0x78>

Linked DailyBoundary::check calls:
000c5410 <DailyBoundary::check(long long)>:
   c541a:	f7ff fe55 	bl	c50c8 <Clock::isTrusted()>
   c5420:	b310      	cbz	r0, c5468 <DailyBoundary::check(long long)+0x58>
   c5436:	da03      	bge.n	c5440 <DailyBoundary::check(long long)+0x30>
   c5438:	480d      	ldr	r0, [pc, #52]	; (c5470 <DailyBoundary::check(long long)+0x60>)
   c544a:	db05      	blt.n	c5458 <DailyBoundary::check(long long)+0x48>
   c546e:	e7f3      	b.n	c5458 <DailyBoundary::check(long long)+0x48>
<shellId: 20 completed with exit code 0>
```

</details>


---

<sub>10m 14s</sub>

### `bash`

**Review round two diff**

`$ git --no-pager diff d842cce -- src/sensors/PIRSensor.cpp tests/occupancy_report_by_mode_test.cpp tests/occupancy_report_by_mode_test.sh tests/report_payload_fields_test.py tests/report_payload_golden_test.cpp tests/report_payload_golden_test.sh tests/stubs/pir_lifecycle/ReportFieldsTime.cpp`

<details>
<summary>234 lines</summary>

```diff
diff --git a/src/sensors/PIRSensor.cpp b/src/sensors/PIRSensor.cpp
index ebee360..560a040 100644
--- a/src/sensors/PIRSensor.cpp
+++ b/src/sensors/PIRSensor.cpp
@@ -3,7 +3,6 @@
 #include "device_pinout.h"
 #include "persist/CurrentReadings.h"
 #include "persist/SystemConfig.h"
-#include "../time/Clock.h"
 #include "../time/DailyBoundary.h"
 
 volatile bool PIRSensor::_motionDetected = false;
@@ -28,7 +27,8 @@ void PIRSensor::reportFields(char* out, size_t len, uint8_t sensorMode) const {
     if (sensorMode == SystemConfig::OCCUPANCY) {
         snprintf(out, len, "\"occupancy\":%d,", CurrentReadings::get_occupied() ? 1 : 0);
         const DailyBoundary::Result closeCheck = DailyBoundary::check(Time.now());
-        if (Clock::isTrusted() && !(closeCheck.due && SystemConfig::get_lastDailyCleanup() + 90000 < closeCheck.boundary)) {
+        if (closeCheck.boundary != 0 &&
+            !(closeCheck.due && SystemConfig::get_lastDailyCleanup() + 90000 < closeCheck.boundary)) {
             snprintf(out + strlen(out), len - strlen(out), "\"dailyoccupancy\":%lu,",
                      (unsigned long)(CurrentReadings::get_totalOccupiedSeconds() / 60UL));
         }
diff --git a/tests/occupancy_report_by_mode_test.cpp b/tests/occupancy_report_by_mode_test.cpp
index 1130ef0..2b20c99 100644
--- a/tests/occupancy_report_by_mode_test.cpp
+++ b/tests/occupancy_report_by_mode_test.cpp
@@ -82,9 +82,13 @@ bool publishDiagnosticSafe(const char *, const char *, PublishFlags) { return tr
 bool isClockTrusted() { return true; }
 namespace Clock {
 bool trusted = true;
+int isTrustedCalls = 0;
 Openness opennessValue = Openness::Open;
 bool isTimeValid() { return true; }
-bool isTrusted() { return trusted; }
+bool isTrusted() {
+  ++isTrustedCalls;
+  return trusted;
+}
 Openness openness() { return opennessValue; }
 }  // namespace Clock
 
@@ -92,7 +96,12 @@ Openness openness() { return opennessValue; }
 namespace DailyBoundary {
 bool dueValue = false;
 time_t boundaryValue = 0;
-Result check(time_t) { return {dueValue, boundaryValue, 0}; }
+bool trustAfterCheck = false;
+Result check(time_t) {
+  const Result result = {dueValue, boundaryValue, 0};
+  if (trustAfterCheck) Clock::trusted = true;
+  return result;
+}
 }  // namespace DailyBoundary
 
 const pin_t intPin = 13, disableModule = 12, ledPower = 11;
@@ -302,9 +311,11 @@ void arm(const ModeCase &m) {
   CurrentReadings::set_totalOccupiedSeconds(0);
   CurrentReadings::set_lastOccupancyEvent(0);
   Clock::trusted = true;
+  Clock::isTrustedCalls = 0;
   Clock::opennessValue = Clock::Openness::Open;
   DailyBoundary::dueValue = false;
   DailyBoundary::boundaryValue = 0;
+  DailyBoundary::trustAfterCheck = false;
   SystemConfig::set_lastDailyCleanup(Time.nowValue);
   Config::configValid = true;
   Time.nowValue = 1750000000;
@@ -859,39 +870,60 @@ void testDailyOccupancyReportTrust() {
 
   Clock::trusted = false;
   DailyBoundary::dueValue = false;
+  DailyBoundary::boundaryValue = 0;
   CHECK(report() == "\"occupancy\":1,", "daily report: untrusted omits dailyoccupancy");
   CHECK(std::string("{") + fields + "\"battery\":0}" == "{\"occupancy\":1,\"battery\":0}",
         "daily report: untrusted keeps occupancy and valid caller JSON");
 
   Clock::trusted = true;
+  DailyBoundary::boundaryValue = Time.nowValue - 3600;
   CHECK(report() == "\"occupancy\":1,\"dailyoccupancy\":123,",
         "daily report: trusted normal day keeps dailyoccupancy");
   CHECK(validWithCallerSuffix(), "daily report: trusted output keeps valid caller JSON");
 
   DailyBoundary::dueValue = true;
   DailyBoundary::boundaryValue = Time.nowValue;
-  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 86400);
+  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 86398);
   CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
-        "daily report: normal close at the 24 h margin keeps dailyoccupancy");
+        "daily report: normal close keeps dailyoccupancy");
+  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 89998);
+  CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
+        "daily report: DST close below the 25 h margin keeps dailyoccupancy");
   SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 90000);
   CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
         "daily report: normal close at the 25 h margin keeps dailyoccupancy");
 
-  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 90001);
+  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 691198);
   CHECK(report() == "\"occupancy\":1,",
         "daily report: overdue recovery report omits stale dailyoccupancy");
 
   DailyBoundary::dueValue = false;
+  DailyBoundary::boundaryValue = Time.nowValue;
   SystemConfig::set_lastDailyCleanup(Time.nowValue);
   CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
         "daily report: after cleanup carries the fresh dailyoccupancy");
 
   Clock::trusted = false;
+  DailyBoundary::boundaryValue = 0;
   CHECK(report() == "\"occupancy\":1,", "daily report: same-day trust blip omits while untrusted");
   Clock::trusted = true;
+  DailyBoundary::boundaryValue = Time.nowValue;
   CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
         "daily report: same-day trust blip restores dailyoccupancy");
 
+  Clock::trusted = false;
+  Clock::isTrustedCalls = 0;
+  DailyBoundary::dueValue = false;
+  DailyBoundary::boundaryValue = 0;
+  DailyBoundary::trustAfterCheck = true;
+  CurrentReadings::set_totalOccupiedSeconds(86331);
+  CHECK(report() == "\"occupancy\":1,",
+        "daily report: check-time untrusted transition omits stale dailyoccupancy");
+  CHECK(Clock::trusted, "daily report: transition stub makes the clock trusted after check");
+  CHECK(Clock::isTrustedCalls == 0,
+        "daily report: reportFields does not consult Clock::isTrusted after check");
+  DailyBoundary::trustAfterCheck = false;
+
   CurrentReadings::set_hourlyCount(12);
   CurrentReadings::set_dailyCount(88);
   PIRSensor::instance().reportFields(fields, sizeof(fields), SystemConfig::COUNTING);
diff --git a/tests/occupancy_report_by_mode_test.sh b/tests/occupancy_report_by_mode_test.sh
index 19104d0..dd0eeb9 100644
--- a/tests/occupancy_report_by_mode_test.sh
+++ b/tests/occupancy_report_by_mode_test.sh
@@ -541,9 +541,17 @@ mutate_and_expect_failure "clamp without start < boundary" "close: (close 24|a s
   "if (start < boundary) closeAt" "closeAt"
 mutate_and_expect_failure "clamp with start <= boundary" "close: (close 24|a session with start == boundary)" "state/State_Common.h" \
   "if (start < boundary) closeAt" "if (start <= boundary) closeAt"
-mutate_and_expect_failure "daily total ignores clock trust" "daily report: untrusted" "sensors/PIRSensor.cpp" \
-  "Clock::isTrusted() && " ""
-mutate_and_expect_failure "daily total ignores overdue close" "daily report: overdue recovery" "sensors/PIRSensor.cpp" \
+mutate_and_expect_failure "daily total drops boundary trust check" "daily report: (untrusted|check-time untrusted transition)" "sensors/PIRSensor.cpp" \
+  "closeCheck.boundary != 0 &&" "true &&"
+mutate_and_expect_failure "daily total drops overdue check" "daily report: overdue recovery" "sensors/PIRSensor.cpp" \
   "closeCheck.due && " "false && "
+mutate_and_expect_failure "daily total uses 24 h overdue threshold" "daily report: DST close below" "sensors/PIRSensor.cpp" \
+  "90000" "86400"
+mutate_and_expect_failure "daily total reverses overdue comparison" "daily report: (normal close|DST close|25 h margin)" "sensors/PIRSensor.cpp" \
+  " < closeCheck.boundary" " > closeCheck.boundary"
+mutate_and_expect_failure "daily total always emitted" "daily report: (untrusted|overdue recovery)" "sensors/PIRSensor.cpp" \
+  "if (closeCheck.boundary != 0 &&" "if (true &&"
+mutate_and_expect_failure "daily total never emitted" "daily report: trusted normal day" "sensors/PIRSensor.cpp" \
+  "if (closeCheck.boundary != 0 &&" "if (false &&"
 
 echo "occupancy_report_by_mode_test: clean run passed and all mutations detected"
diff --git a/tests/report_payload_fields_test.py b/tests/report_payload_fields_test.py
index d419159..2bda1c0 100644
--- a/tests/report_payload_fields_test.py
+++ b/tests/report_payload_fields_test.py
@@ -231,8 +231,10 @@ def main():
     check("float vc = 0.0f;" in body,
           "vc starts at 0.0f, so an implausible or unsampled cell voltage publishes 0.00")
     pir_text = open(PIR).read()
-    check("Clock::isTrusted() && !(closeCheck.due &&" in pir_text,
-          "dailyoccupancy requires a trusted clock and checks an overdue boundary")
+    check("closeCheck.boundary != 0 &&" in pir_text and "Clock::isTrusted()" not in pir_text,
+          "dailyoccupancy uses DailyBoundary::check() as its only clock-trust signal")
+    check("!(closeCheck.due &&" in pir_text,
+          "dailyoccupancy checks an overdue boundary")
     check("SystemConfig::get_lastDailyCleanup() + 90000 < closeCheck.boundary" in pir_text,
           "dailyoccupancy uses the accepted 25 h missed-close margin")
 
diff --git a/tests/report_payload_golden_test.cpp b/tests/report_payload_golden_test.cpp
index 8f79e89..6371cb5 100644
--- a/tests/report_payload_golden_test.cpp
+++ b/tests/report_payload_golden_test.cpp
@@ -52,7 +52,9 @@ static const char *const cn[NC] = {"Time.now", "Time.minute", "Time.second", "fr
 static int calls[NC];
 namespace Clock { bool isTrusted() { return in.trusted; } }
 namespace DailyBoundary {
-Result check(time_t) { return {in.boundaryDue, in.boundary, 22}; }
+Result check(time_t) {
+  return in.trusted ? Result{in.boundaryDue, in.boundary, 22} : Result{false, 0, 0};
+}
 }
 
 // Device OS values (lib/StorageHelperRK/automated-test/UnitTestLib/Particle.h:203-206).
@@ -174,7 +176,7 @@ int main(int argc, char **argv) {
     int expect[NC]; for (int &e : expect) e = 1;
     expect[NOW] = in.mode == 1 ? 2 : 1;
     expect[OCC] = in.mode == 1;
-    expect[TOTOCC] = in.mode == 1 && in.trusted &&
+    expect[TOTOCC] = in.mode == 1 && in.boundary != 0 &&
                      !(in.boundaryDue && in.lastDailyCleanup + 90000 < in.boundary);
     expect[HOURLY] = expect[DAILY] = in.mode != 1;
     // The factory is only consulted (type read first) when no sensor was built; it errors once per unimplemented type.
@@ -217,9 +219,10 @@ int main(int argc, char **argv) {
   };
   checkDaily("daily_untrusted", false, false, 0, false);
   checkDaily("daily_normal", true, false, 0, true);
-  checkDaily("daily_close_86400", true, true, 86400, true);
+  checkDaily("daily_close_86398", true, true, 86398, true);
+  checkDaily("daily_close_89998", true, true, 89998, true);
   checkDaily("daily_close_90000", true, true, 90000, true);
-  checkDaily("daily_recovery", true, true, 90001, false);
+  checkDaily("daily_recovery", true, true, 691198, false);
   checkDaily("daily_after_cleanup", true, false, 0, true);
   checkDaily("daily_blip_untrusted", false, false, 0, false);
   checkDaily("daily_blip_trusted", true, false, 0, true);
diff --git a/tests/report_payload_golden_test.sh b/tests/report_payload_golden_test.sh
index 2dd8a4a..51ddb27 100644
--- a/tests/report_payload_golden_test.sh
+++ b/tests/report_payload_golden_test.sh
@@ -126,8 +126,12 @@ mutate "PIR hourly/daily swapped" '(
   "CurrentReadings::get_dailyCount(), CurrentReadings::get_hourlyCount()"
 )' sensors/PIRSensor.cpp
 mutate "PIR dailyoccupancy not in minutes" '("/ 60UL", "/ 30UL")' sensors/PIRSensor.cpp
-mutate "PIR dailyoccupancy ignores clock trust" '("Clock::isTrusted() && ", "")' sensors/PIRSensor.cpp
-mutate "PIR dailyoccupancy ignores overdue close" '("closeCheck.due && ", "false && ")' sensors/PIRSensor.cpp
+mutate "PIR dailyoccupancy drops boundary trust check" '("closeCheck.boundary != 0 &&", "true &&")' sensors/PIRSensor.cpp
+mutate "PIR dailyoccupancy drops overdue check" '("closeCheck.due && ", "false && ")' sensors/PIRSensor.cpp
+mutate "PIR dailyoccupancy uses 24 h overdue threshold" '("90000", "86400")' sensors/PIRSensor.cpp
+mutate "PIR dailyoccupancy reverses overdue comparison" '(" < closeCheck.boundary", " > closeCheck.boundary")' sensors/PIRSensor.cpp
+mutate "PIR dailyoccupancy always emitted" '("if (closeCheck.boundary != 0 &&", "if (true &&")' sensors/PIRSensor.cpp
+mutate "PIR dailyoccupancy never emitted" '("if (closeCheck.boundary != 0 &&", "if (false &&")' sensors/PIRSensor.cpp
 mutate "activeSensor null on closed boot" '("if (_sensor) return _sensor;", "return _sensor;")' gen_active_sensor.inc
 mutate "activeSensor skips PIR fallback" '(": SensorFactory::createSensor(SensorType::PIR);", ": nullptr;")' gen_active_sensor.inc
 mutate "activeSensor consults factory over built sensor" '("if (_sensor) return _sensor;", "")' gen_active_sensor.inc
diff --git a/tests/stubs/pir_lifecycle/ReportFieldsTime.cpp b/tests/stubs/pir_lifecycle/ReportFieldsTime.cpp
index 8d1b6fd..f4948e0 100644
--- a/tests/stubs/pir_lifecycle/ReportFieldsTime.cpp
+++ b/tests/stubs/pir_lifecycle/ReportFieldsTime.cpp
@@ -1,13 +1,8 @@
 #include "persist/SystemConfig.h"
-#include "time/Clock.h"
 #include "time/DailyBoundary.h"
 
-namespace Clock {
-bool isTrusted() { return true; }
-}
-
 namespace DailyBoundary {
-Result check(time_t) { return {false, 0, 0}; }
+Result check(time_t) { return {false, 1, 0}; }
 }
 
 namespace SystemConfig {
<shellId: 23 completed with exit code 0>
```

</details>


---

<sub>10m 14s</sub>

### `bash`

**Confirm payload fixture unchanged**

`$ git --no-pager diff --exit-code -- tests/fixtures/report_payload_golden.txt; rc=$?; if [[ $rc -eq 0 ]]; then echo 'fixture unchanged'; fi; exit $rc`

```
fixture unchanged
<shellId: 22 completed with exit code 0>
```


---

<sub>10m 14s</sub>

### `bash`

**Summarize ARM build sizes**

```
$ root="$PWD/build-tmp/WO-2026-12-15-001-stage6-r2"
for name in current f240439 d842cce; do
  for type in release bench; do
    log="$root/build-$name-$type.log"
    printf '%-9s %-7s ' "$name" "$type"
    grep -E '^[[:space:]]*[0-9]+[[:space:]]+[0-9]+[[:space:]]+[0-9]+[[:space:]]+[0-9]+' "$log" | tail -1
  done
done
```

<details>
<summary>7 lines</summary>

```
current   release  151420	   1114	   2264	 154798	  25cae	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/localbuild-release/app-current.elf
current   bench    152392	   1114	   2512	 156018	  26172	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/localbuild-bench/app-current.elf
f240439   release  151324	   1114	   2264	 154702	  25c4e	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/localbuild-release/app-f240439.elf
f240439   bench    152296	   1114	   2512	 155922	  26112	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/localbuild-bench/app-f240439.elf
d842cce   release  151420	   1114	   2264	 154798	  25cae	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/localbuild-release/app-d842cce.elf
d842cce   bench    152392	   1114	   2512	 156018	  26172	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/localbuild-bench/app-d842cce.elf
<shellId: 21 completed with exit code 0>
```

</details>


---

<sub>10m 18s</sub>

### `bash`

**Capture boundary invariant lines**

`$ nl -ba src/time/DailyBoundary.cpp | sed -n '9,46p'`

<details>
<summary>39 lines</summary>

```
     9	time_t todayAt(uint8_t hour) {
    10	  LocalTimeConvert converter;
    11	  converter.withConfig(LocalTime::instance().getConfig()).withCurrentTime().convert();
    12	
    13	  if (hour == 24) {
    14	    converter.nextDay(LocalTimeHMS("00:00:00"));
    15	  } else {
    16	    LocalTimeHMS hms;
    17	    hms.hour = (int8_t)hour;
    18	    hms.minute = 0;
    19	    hms.second = 0;
    20	    converter.atLocalTime(hms);
    21	  }
    22	
    23	  return converter.time;
    24	}
    25	
    26	Result check(time_t now) {
    27	  bool due = false;
    28	  time_t boundary = 0;
    29	  uint8_t close = 0;
    30	
    31	  // WO-2026-09-19 Step 3b: Clock::isTrusted(), not isTimeValid() - the day-
    32	  // boundary logic must not run or stamp state on an untrusted clock, which
    33	  // could permanently consume a missed boundary.
    34	  if (Clock::isTrusted()) {
    35	    close = SystemConfig::get_closeTime();
    36	    boundary = todayAt(close);
    37	    if (now < boundary) {
    38	      boundary -= 86400;
    39	    }
    40	
    41	    const time_t lastDailyCleanup = SystemConfig::get_lastDailyCleanup();
    42	    due = (lastDailyCleanup < boundary || lastDailyCleanup > now);
    43	  }
    44	
    45	  return {due, boundary, close};
    46	}
<shellId: 26 completed with exit code 0>
```

</details>


---

<sub>10m 18s</sub>

### `bash`

**Capture final numstat**

`$ git --no-pager diff f240439 --numstat -- src/ tests/`

<details>
<summary>12 lines</summary>

```
8	3	src/sensors/PIRSensor.cpp
119	9	tests/occupancy_report_by_mode_test.cpp
12	0	tests/occupancy_report_by_mode_test.sh
2	1	tests/pir_sensor_lifecycle_test.sh
2	1	tests/pir_sensor_reset_totals_test.sh
25	3	tests/report_payload_fields_test.py
46	4	tests/report_payload_golden_test.cpp
8	1	tests/report_payload_golden_test.sh
2	1	tests/reset_wiring_test.sh
2	1	tests/sensor_wake_source_test.sh
10	0	tests/stubs/pir_lifecycle/ReportFieldsTime.cpp
<shellId: 24 completed with exit code 0>
```

</details>


---

<sub>10m 18s</sub>

### `bash`

**Capture final status**

`$ git --no-pager status --short --branch`

<details>
<summary>10 lines</summary>

```
## wo/2026-12-15-001-daily-total-untrusted...origin/wo/2026-12-15-001-daily-total-untrusted [ahead 1]
 M src/sensors/PIRSensor.cpp
 M tests/occupancy_report_by_mode_test.cpp
 M tests/occupancy_report_by_mode_test.sh
 M tests/report_payload_fields_test.py
 M tests/report_payload_golden_test.cpp
 M tests/report_payload_golden_test.sh
 M tests/stubs/pir_lifecycle/ReportFieldsTime.cpp
?? docs/work-orders/2026-12-19-dev09-overrange-step0.md
<shellId: 25 completed with exit code 0>
```

</details>


---

<sub>10m 26s</sub>

### Copilot

**Implemented and verified.** `PIRSensor::reportFields` now uses only `DailyBoundary::check()`’s `boundary != 0` trust signal; the direct `Clock::isTrusted()` dependency is removed. No commit, push, merge, or release performed.

- Boundary invariant confirmed: trusted path assigns `todayAt(close)` at `src/time/DailyBoundary.cpp:34-36`; zero remains only on the untrusted path. `todayAt()` returns the converted epoch at lines 9-23.
- Transition regression with 86,331 stored seconds passes; exact `d842cce` scratch source fails as required.
- Existing cases pass: 86,398 normal close, 89,998/90,000 DST margins, 691,198 recovery, after-cleanup, trust blip, and byte-identical counting mode.
- Six mutants all failed targeted tests:

| Mutant | Result |
|---|---|
| Drop `boundary != 0` | Caught |
| Drop overdue check | Caught |
| `90000` → `86400` | Caught |
| `<` → `>` | Caught |
| Always emit | Caught |
| Never emit | Caught |

**Validation**
- Targeted occupancy, golden payload, payload fields, and PIR lifecycle suites: passed.
- Full host suite: **136/137**. Sole failure: `thermal_coupling_structural_test.py`, caused exclusively by pre-existing `src/` copies in other `build-tmp/WO-*` directories. `release_title.sh` passed.
- Device OS 6.6.0 Boron builds:

| Tree | Release text/data/bss | Bench text/data/bss |
|---|---:|---:|
| Candidate | 151420/1114/2264 | 152392/1114/2512 |
| `d842cce` | 151420/1114/2264 | 152392/1114/2512 |
| `f240439` | 151324/1114/2264 | 152296/1114/2512 |

All builds had the same five pre-existing warnings; no new warning.

- Linkage verified: `PIRSensor.o` references `DailyBoundary::check`, not `Clock::isTrusted`; `DailyBoundary.o` references `Clock::isTrusted`. Linked disassembly confirms both calls.
- `git diff --check`: clean.
- Source budget: **+5 net** from `f240439`, below +8.
- Golden fixture unchanged; no new stub added—the existing lifecycle stub was updated.
- Evidence retained under `build-tmp/WO-2026-12-15-001-stage6-r2/`.

`git diff f240439 --numstat -- src/ tests/`:
```text
8 3 src/sensors/PIRSensor.cpp
119 9 tests/occupancy_report_by_mode_test.cpp
12 0 tests/occupancy_report_by_mode_test.sh
2 1 tests/pir_sensor_lifecycle_test.sh
2 1 tests/pir_sensor_reset_totals_test.sh
25 3 tests/report_payload_fields_test.py
46 4 tests/report_payload_golden_test.cpp
8 1 tests/report_payload_golden_test.sh
2 1 tests/reset_wiring_test.sh
2 1 tests/sensor_wake_source_test.sh
10 0 tests/stubs/pir_lifecycle/ReportFieldsTime.cpp
```

Model: **GPT-5.6 Sol (`gpt-5.6-sol`)**, standard tier, medium reasoning. A concurrently appearing untracked documentation file remains untouched.

---

<sub>Generated by [GitHub Copilot CLI](https://github.com/features/copilot/cli)</sub>
