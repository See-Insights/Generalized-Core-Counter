# Copilot CLI Session

> [!NOTE]
> - **Session ID:** `97ca9237-a4c6-4885-bb2b-44fcc2f51746`  
> - **Started:** 12/21/2026, 7:55:18 PM  
> - **Duration:** 16m 45s  
> - **Exported:** 12/21/2026, 8:12:04 PM  

---

<sub>5s</sub>

### User

Implement per the dispatch in docs/work-orders/WO-2026-12-21-001-stage6-copilot-dispatch.md. The WO is the binding spec wherever the dispatch refers to it. Do not commit, push, merge, or release.

---

<sub>9s</sub>

### Copilot

I’ll read the binding work order and repository guidance first, then implement and validate only the dispatched scope.

---

<sub>9s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-21-001-stage6-copilot-dispatch.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-21-001-stage6-copilot-dispatch.md`

<details>
<summary>25 lines</summary>

```
AGENT: Copilot · MODEL: gpt-5.6-sol (standard tier, as WO-2026-12-15-001; probed accepted 21 Dec 2026, Copilot CLI) · REASONING: medium
AUTHORIZATION SCOPE: in this checkout (branch `wo/2026-12-21-001-credit-to-debounce-expiry`), edit `src/state/State_Common.h` (and nothing else under `src/`: report instead), edit or add host tests under `tests/` (and any host stub the new code needs), run host tests and the local Device OS 6.6.0 build; write scratch files only under `build-tmp/WO-2026-12-21-001-stage6/` / NOT authorized: git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, editing any other file, adding a persisted field, changing a signature or the default `closeAt` parameter, deleting anything you didn't create (including `build-tmp/`itself), touching any file outside this checkout.

# Stage 6 dispatch: WO-2026-12-21-001, credit a session up to its debounce expiry

**Binding spec:** `docs/work-orders/WO-2026-12-21-001-credit-to-debounce-expiry.md`. Step 0: `WO-2026-12-21-001-step0-report.md` (items 1-3 are the design constraints below). Base: `276417e` (`src/` equals `main` `9e7d6de`).

## Do
1. In `closeOccupancySessionSafely()` (`src/state/State_Common.h`), add one cap on `closeAt`, next to the existing caps (after the boot-anchor block, before `previousTotal`): the debounce expiry as an epoch, `now - (millis() - last) / 1000 + occupancyDebounceMs() / 1000`, with `last = CurrentReadings::get_lastOccupancyEvent()` read **directly** (do not call `debounceRemainingMs()`: it writes). Skip the cap when `last == 0`. Unsigned 32-bit subtraction for the elapsed part; do the epoch arithmetic in `time_t`. `closeAt = std::min(closeAt, expiry)`.
2. Apply it on the **trusted-clock** path only: the untrusted-piece branch (`piece`) must stay byte-for-byte the same, and the `!timeValid && !piece` early return must stay before it. The daily-cleanup boundary cap, the boot-anchor cap, the 86400 s cap, the debounce value and counting mode are unchanged.
3. Add or extend a host test (look at `tests/occupancy_session_restart_test.sh`, `tests/untrusted_piece_c2_test.sh`, `tests/daily_cleanup_boundary_test.py` for the existing harness that runs the real `State_Common.h`; do not copy the function). Cases, per the WO "Tests":
   - a session closed 35 s after the debounce expiry credits the same as one closed on time (e.g. start T, last event T+270 s, debounce 300 s: credit 570 s both ways);
   - a close at or before the expiry is unchanged (not credited past `now`);
   - the boot-anchor cap and the daily-cleanup boundary cap still win when earlier;
   - `last == 0`: no cap, credit unchanged;
   - `millis()` near wrap (`last` just before 2^32, `millis()` just after): same credit;
   - untrusted piece: unchanged;
   - mutation: removing the new cap fails a test; also flip `min` to `max`, and drop the `last == 0` guard. Show each failing, on a scratch copy outside `src/`, not on the tracked file.

## Budget
`src/`: **+3 net target, hard cap +6** (`git diff 276417e --numstat -- src/`; removed lines count). Above +6: stop and report. Do not compress code to fit.

## Verify (run, report the real output)
1. New and changed tests pass; each mutation fails the intended test.
2. The full host suite (`.sh` via zsh, `.py` via python3): report `N/N`. `thermal_coupling_structural_test.py` fails while source copies sit under `build-tmp/`; keep none there, and say if that is the only failure. Existing structural tests that pin `closeOccupancySessionSafely` text may need an update: say which and why.
3. Local Device OS 6.6.0 Boron builds, fresh `BUILD_PATH_BASE` under your scratch directory, **both the release build and the bench build (`EXTRA_CFLAGS=-DBUILD_PROFILE_BENCH=1`)** (AI_DEVELOPMENT_WORKFLOW.md §2 "Verifying compile-time flags", §3 "local toolchain build"): text/data/bss and any new `src/` warning. Baseline: build `276417e` the same way and report both.
4. Linkage: `closeOccupancySessionSafely` has production callers in `State_Modes.cpp`, `State_Idle.cpp` and `State_Report.cpp`; show with `nm` on the symbolised ELF that the inlined function's callers (`updateOccupancyState`, `processSleepWakeEvent`, `handleIdleState`) are present.

If the change cannot be made as specified, stop and report; do not redesign.

## Report
Model and reasoning level actually used; `git diff 276417e --numstat -- src/ tests/ docs/`; each command with its result; any stub added; any deviation. Leave everything uncommitted.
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

**Inspect repository status and layout**

`$ git --no-pager status --short --branch && printf '\nTop-level files:\n' && find . -maxdepth 2 -type f | sed 's#^./##' | sort | head -120`

<details>
<summary>123 lines</summary>

```
## wo/2026-12-21-001-credit-to-debounce-expiry

Top-level files:
.DS_Store
.git/COMMIT_EDITMSG
.git/FETCH_HEAD
.git/HEAD
.git/ORIG_HEAD
.git/config
.git/description
.git/index
.git/packed-refs
.github/CODEOWNERS
.gitignore
.vscode/settings.json
AI_DEVELOPMENT_WORKFLOW.md
ARCHITECTURE_OVERVIEW.md
CHANGELOG.md
Doxyfile
LICENSE
PROJECT_STATUS.md
README.md
STYLE.md
bump_version.sh
docs/.nojekyll
docs/2026-06-main-file-audit.md
docs/API.md
docs/FIELD_MEANINGS_REFERENCE.md
docs/RECOVERY_PLAN_2026-09-26.md
docs/architecture-overview.md
docs/architecture-review-2026-09-03.md
docs/bench-validation.md
docs/github-issue-drafts.md
docs/hibernate-sleep-design.md
docs/index.html
docs/led-management-system.md
docs/recovery-architecture.md
docs/stability-maintainability-review.md
docs/v11-soak-plan.md
docs/v14-field-rollout-checklist.md
project.properties
release
release.sh
src/BuildProfile.h
src/Config.cpp
src/Config.h
src/FirmwareVersion.h
src/Generalized-Core-Counter.cpp
src/MyPersistentData.cpp
src/MyPersistentData.h
src/ResetCause.h
src/ThrashGuard.cpp
src/ThrashGuard.h
src/device_pinout.cpp
src/device_pinout.h
tests/README.md
tests/SensorManagerBatteryAuthorityTests.cpp
tests/alert19_clears_after_report_test.sh
tests/awake_cycle_counters_test.sh
tests/battery_authority_commit_sites_structural_test.py
tests/battery_authority_seam_structural_test.py
tests/battery_authority_structural_test.py
tests/battery_health_test.cpp
tests/battery_health_test.sh
tests/battery_tier_guard_test.cpp
tests/battery_tier_guard_test.sh
tests/boron_soc_commit_test.py
tests/build_flags_witness_test.sh
tests/bump_version_scheme_test.sh
tests/charge_inhibit_thermal_test.cpp
tests/charge_inhibit_thermal_test.sh
tests/clock_hibernate_helpers_move_structural_test.py
tests/clock_openness_test.cpp
tests/clock_openness_test.sh
tests/clock_owner_structural_test.py
tests/clock_resync_wiring_test.py
tests/clock_rtc_writeback_test.cpp
tests/clock_status_republish_test.cpp
tests/clock_status_republish_test.sh
tests/clock_trust_carry_test.cpp
tests/clock_trust_carry_test.sh
tests/clock_trust_standard_structural_test.py
tests/clock_trust_test.cpp
tests/close_before_night_sleep_test.py
tests/config_window_hold_test.cpp
tests/config_window_hold_test.sh
tests/conn_phase_modem_off_test.sh
tests/connect_attempt_counter_test.sh
tests/connect_decision_test.cpp
tests/connect_decision_test.sh
tests/connect_hold_base_delta.py
tests/connect_hold_wiring_test.cpp
tests/connect_hold_wiring_test.sh
tests/connect_no_modem_wait_structural_test.py
tests/connected_online_last_connection_test.cpp
tests/connected_online_last_connection_test.sh
tests/connection_mode_downgrade_structural_test.py
tests/connection_mode_downgrade_test.cpp
tests/connection_mode_downgrade_test.sh
tests/connection_signal_validity_test.sh
tests/connectivity_failsafe_move_structural_test.py
tests/connectivity_failsafe_open_hours_test.cpp
tests/connectivity_failsafe_open_hours_test.sh
tests/connectivity_failsafe_stage1_retired_test.py
tests/connectivity_failsafe_unknown_openness_test.cpp
tests/connectivity_failsafe_unknown_openness_test.sh
tests/daily_cleanup_boundary_test.py
tests/debounce_awake_pir_test.sh
tests/debounce_default_test.sh
tests/debounce_expiry_c1_test.sh
tests/debounce_single_source_structural_test.py
tests/debounce_sleep_plan_cap_test.sh
tests/default_settings_coverage_test.py
tests/default_timezone_test.cpp
tests/default_timezone_test.sh
tests/deliberate_reset_flush_test.py
tests/exerciser_baseline_test.py
tests/external_rtc_structural_test.py
tests/external_rtc_test.cpp
tests/external_watchdog_feed_test.py
tests/facade_header_isolation_test.py
tests/failsafe_cadence_rule_test.cpp
tests/failsafe_cadence_rule_test.sh
<shellId: 0 completed with exit code 0>
```

</details>


---

<sub>12s</sub>

### `sql`

**Track implementation work**

<details>
<summary>Arguments</summary>

```json
{
  "description": "Track implementation work",
  "query": "INSERT INTO todos (id, title, description, status) VALUES ('inspect-spec', 'Inspecting binding specification', 'Read WO, step-zero constraints, implementation, tests, and build workflow', 'in_progress'), ('implement-cap', 'Implementing debounce expiry cap', 'Make the authorized State_Common.h change within the source line budget and add focused host coverage', 'pending'), ('run-host-tests', 'Running host validations', 'Run focused tests, mutation checks, and the full host suite', 'pending'), ('run-device-builds', 'Running Device OS builds', 'Build baseline and changed release and bench firmware and inspect linkage', 'pending'), ('report-results', 'Reporting verified results', 'Collect diffs, command outputs, warnings, sizes, deviations, and leave changes uncommitted', 'pending'); INSERT INTO todo_deps (todo_id, depends_on) VALUES ('implement-cap','inspect-spec'), ('run-host-tests','implement-cap'), ('run-device-builds','implement-cap'), ('report-results','run-host-tests'), ('report-results','run-device-builds')"
}
```

</details>

<details>
<summary>5 lines</summary>

```
Executed 2 statement(s):

1. INSERT
   5 row(s) inserted. Last inserted row ID: 5.

2. INSERT
   5 row(s) inserted. Last inserted row ID: 5.
```

</details>


---

<sub>14s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-21-001-credit-to-debounce-expiry.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-21-001-credit-to-debounce-expiry.md`

<details>
<summary>39 lines</summary>

```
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
```

</details>


---

<sub>14s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-21-001-step0-report.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-21-001-step0-report.md`

<details>
<summary>10 lines</summary>

```
# WO-2026-12-21-001 Step 0 report (Claude Code, Auto, 21 Dec 2026; read-only, `src/` equals `main` `9e7d6de`)

1. **Anchor.** `lastOccupancyEvent` is `millis()` at the loop that consumed the PIR flag: `State_Modes.cpp:100` (awake), `:229` (first PIR wake) and `:251` (every PIR wake). In sleep and idle it is stamped at wake or loop time, so it is never earlier than the real edge: a late stamp over-credits, never under-credits. Zero or stale: cleared at boot (`Generalized-Core-Counter.cpp:504`) and at the daily reset (`PIRSensor.cpp:19`), and re-armed by the first `debounceRemainingMs()` (`State_Common.h:336-339`). All three default callers (`State_Modes.cpp:127`, `:151`, `State_Idle.cpp:52`) call it first, so the value is non-zero and from this boot at the close. `closeOccupancySessionSafely()` itself must read the raw getter and skip the cap when it is 0 (do not call `debounceRemainingMs()`: it writes). After a reset mid-session the re-arm is later than the real edge, so the cap is later than the boot-anchor cap, which still wins (`:377-390`).
2. **Under-credit.** None by construction: the three callers close only when `debounceRemainingMs()` is 0, the same predicate and the same stamp the cap uses, so the cap is the moment that predicate expired. An edge the device never consumed (asleep without a wake) is invisible to both. Anchor the cap on `lastOccupancyEvent` and `occupancyDebounceMs()`. Expected credit for the exerciser: 270 s of pulses plus 300 s = 570 s, within 1 s of truncation.
3. **Wrap.** `millis() - last` is unsigned 32-bit and correct for 49.7 days (the pattern at `State_Common.h:340-342`); a session can't outlast it (86400 s cap, daily reset zeroes the stamp). Apply the cap on the trusted-clock branch only (`closeAt` is not read on the untrusted-piece branch, which already uses the stamp, `:399`). Daily cleanup passes its boundary as `closeAt`; the new `min` leaves it unchanged unless the debounce expiry is earlier, which is correct.
4. **Mechanism check (Dev-09 data, 12-19 Dec, scratch `d09/`).** `WakeReturn` elapsed is `millis()` taken right after `System.sleep()` returns (`State_Sleep.cpp:813`, counted from `:787`): 305 s on all timer wakes 12-15 Dec (300 s sleep plus 5 s), 305-340 s from 17 Dec 01:11Z, 5 s steps. Debounce 300 s throughout.

## Addendum: do the late wakes and the watchdog rise share a cause with breadcrumb 28?
- **Same place, not shown to be the same fault.** The late time is inside or just before `System.sleep()` (standby=0 ULP, so the modem and cloud are shut down inside the call); breadcrumb 28 is set immediately before that call (`State_Sleep.cpp:810`). That is the "modem shutdown during sleep entry" form in the 9 Dec backlog.
- **But bc 28 is a minority of the rise.** Watchdog count 89 (flat 12-15 Dec) to 114 (19 Dec); the 25 new resets have `lastWatchdogBreadcrumb` 4 (wake) 15, 28 (sleep call) 5, 24 (sleep config) 4, 18 (publish exit) 1. So bc 28 is 5 of 25.
- **Common onset instead: power input.** `PowerApply source=BATTERY` (vbus=0, pg=0 after wake while on USB) appears 0-1 times a day to 14 Dec and 56, 55, 61, 62 times a day on 16-19 Dec, first on 16 Dec 01:50Z; the first new watchdog reset arrives in the 16 Dec 04:00Z status batch. Both changes start the same morning, with no firmware (5003 since 15 Dec 06:41Z) or setting (debounce 300 s) change. Dev-09 is a USB bench unit, so a flaky USB feed is the lead; unproven.
- **Not established:** that slow sleep entry causes any of the resets, or the reverse; `LedgerSleepState` (pending=1 inflight=1) is the same on late and on-time wakes (8 and 3), so the ledger does not separate them. To separate: Chip checks Dev-09's USB cable and supply, and a serial run with `ENABLE_SLEEP_TRACE` on. Belongs with the breadcrumb-28 investigation (WO non-goal).
```

</details>


---

<sub>14s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State\_Common.h.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Common.h`

<details>
<summary>416 lines</summary>

```
#pragma once

#include <algorithm>

#include "../Config.h"
#include "Particle.h"
#include "persist/CurrentReadings.h"
#include "persist/RecoveryState.h"
#include "persist/SystemConfig.h"
#include "power/PowerManager.h"
#include "state/StateHandlers.h"
#include "state/StateMachine.h"
#include "time/Clock.h"
#include "time/DailyBoundary.h"

/**
 * @file State_Common.h
 * @brief Shared helper declarations used by multiple state handlers.
 */

/**
 * @brief WO-2026-10-02-002 (v33): is a scheduled report due in the current
 *        reporting interval?
 *
 * @details The clock-hour rule decided at Stage 5: a report is due when none
 *          has been made yet in the interval the current time falls in, i.e.
 *          `lastReport == 0` or `now / interval != lastReport / interval`.
 *          This is the single due test used by all three sites that formerly
 *          suppressed the scheduled report while occupied (State_Sleep.cpp's
 *          timer wake and PIR wake, State_Idle.cpp's scheduled reporting), so
 *          an occupied site reports once per hour boundary and no more.
 *          Occupancy-change reports set lastReport too, so they count.
 *
 *          Config::reportingIntervalSecForRuntime() never returns 0 (it falls
 *          back to DEFAULT_REPORT_INTERVAL_SEC), so the division is safe.
 *
 * @return true when no report has been made in the current reporting interval.
 */
inline bool reportDueThisInterval() {
	const time_t interval = Config::reportingIntervalSecForRuntime();
	const time_t lastReport = SystemConfig::get_lastReport();
	return lastReport == 0 || Time.now() / interval != lastReport / interval;
}

/**
 * @brief WO-2026-10-07-004: does an occupancy change (start or end) report
 *        right away in the connection mode in use?
 *
 * @details A positive list: only INTERMITTENT_KEEP_ALIVE and CONNECTED report
 *          at once. INTERMITTENT and DISCONNECTED wait for the scheduled
 *          report. Reads the mode in use, so a battery-downgraded KEEP_ALIVE
 *          counts as INTERMITTENT.
 *
 * @return true when an occupancy change should start a report immediately.
 */
inline bool reportsOccupancyChangesNow() {
	const uint8_t mode = PowerManager::instance().effectiveConnectionMode();
	return mode == SystemConfig::INTERMITTENT_KEEP_ALIVE || mode == SystemConfig::CONNECTED;
}

/// WO-2026-10-29-002: occupancy ends at the daily close. `== Closed` only:
/// Unknown (untrusted clock) and 0-24 sites (never Closed) behave as before.
inline bool occupancyIgnoredWhenClosed() { return Clock::openness() == Clock::Openness::Closed; }

/**
 * @brief Reasons the long-duration connectivity failsafe intentionally deferred action.
 */
enum FailsafeDeferReason : uint8_t {
	FAILSAFE_DEFER_NONE = 0,
	FAILSAFE_DEFER_INVALID_TIME = 1,
	FAILSAFE_DEFER_NO_LAST_CONNECTION = 2,
	FAILSAFE_DEFER_DISCONNECTED_MODE = 3,
	FAILSAFE_DEFER_UPDATE_PENDING = 4,
	FAILSAFE_DEFER_LOW_BATTERY_HARD_STAGE_SUPPRESSED = 5,
	FAILSAFE_DEFER_CLOSED_HOURS_LONG_SLEEP = 6,
};

enum LoopStage : uint8_t {
	LOOP_STAGE_NONE = 0,
	LOOP_STAGE_STATE_HANDLER = 1,
	LOOP_STAGE_CLOUD_LOOP = 2,
	LOOP_STAGE_PUBLISH_QUEUE = 3,
	LOOP_STAGE_DIAGNOSTICS = 4,
	LOOP_STAGE_IDLE_PROCESSING = 5,
	LOOP_STAGE_SLEEP_PREP = 6,
	LOOP_STAGE_CONNECTIVITY = 7,
};

/**
 * @brief Retained (RAM-persisted across sleep/reset) loop-stage forensics.
 *
 * sleepPrepSpanStartMillis is a dedicated elapsed-time reference for the
 * SLEEP_PREP exit-log design (see WO-2026-08-11-001 Fourth Corrective
 * Pass). It is NOT the same as stageStartMillis - that field is
 * contaminated by loop()'s per-iteration stage-tag churn. It is set exactly
 * once per genuine SLEEPING_STATE dwell (zero-gated, in
 * handleSleepingState()) and reset to 0 by transitionTo()'s choke-point
 * guard (Generalized-Core-Counter.cpp) on genuine exit, from any call site
 * in any file.
 */
struct RetainedLoopForensics {
	uint32_t magic;
	uint8_t version;
	uint8_t lastBreadcrumb;
	uint8_t lastLoopStage;
	uint8_t currentState;
	uint16_t publishQueueDepth;
	uint32_t stageStartMillis;
	uint32_t lastLoopStageElapsed;
	uint32_t millisSinceLastCloudConnect;
	uint32_t sleepPrepSpanStartMillis;
};

extern retained RetainedLoopForensics retainedLoopForensics;

/**
 * @brief Logs the shared five-field "LoopStage:" diagnostic line.
 *
 * Used both by noteLoopStageDuration()'s WARN/ERROR threshold escalation
 * and by transitionTo()'s once-per-real-span SLEEP_PREP exit log (see
 * WO-2026-08-11-001 Fourth Corrective Pass).
 *
 * @param level LOG_LEVEL_INFO/WARN/ERROR
 * @param stage Loop stage the line describes
 * @param elapsedMs Elapsed time for the stage/span
 * @param queueDepth Publish queue depth at log time
 * @param millisSinceLastCloudConnect Time since the last successful cloud connect
 */
void logLoopStageLine(LogLevel level, LoopStage stage, unsigned long elapsedMs,
                       uint16_t queueDepth, uint32_t millisSinceLastCloudConnect);

// NOTE:
// This file was split from StateHandlers.cpp as a mechanical refactor.
// No behavioral changes were made.

/**
 * @brief Enables or re-enables the active sensor when a state requires it.
 *
 * @param context Short logging label for the caller
 */
void ensureSensorEnabled(const char* context);

/**
 * @brief Publishes a diagnostic event only when the current state allows it safely.
 *
 * @param eventName Particle event name
 * @param data Event payload
 * @param flags Particle publish flags
 * @return true when the publish was accepted
 */
extern bool publishDiagnosticSafe(const char* eventName, const char* data, PublishFlags flags);

/**
 * @brief Runs once-per-day cleanup work.
 */
void dailyCleanup();

/**
 * @brief Publishes the current report payload.
 *
 * @param stampOverride Optional occupancy payload timestamp override; 0 uses current behavior
 */
void publishData(time_t stampOverride = 0);

// WO-2026-09-21 Step 4: applyBatteryAwareConnectionModePolicy() is retired -
// see power/BatteryAuthority.h's evaluate(), the single owner its entire
// body (persisted tier/low-battery-mode writes, connection-mode side
// effect) folded into.

/**
 * @brief Tests whether an epoch falls within configured local open hours.
 *
 * @param epoch UTC epoch to evaluate
 * @return true when reporting is allowed at that local time
 */
bool isWithinOpenHoursAt(time_t epoch);

/**
 * @brief Stores an application breadcrumb for the next boot.
 *
 * @param code Retained breadcrumb code
 */
void setAppBreadcrumb(uint8_t code);

/**
 * @brief Stores the active loop stage for watchdog forensics.
 *
 * @param stage Current high-level loop stage
 */
void setLoopStage(LoopStage stage);

/**
 * @brief Clears persisted connectivity failsafe state after successful recovery.
 *
 * @param reason Short log label describing why recovery state was cleared
 */
void clearConnectivityFailsafeRecovery(const char *reason);

/**
 * @brief Logs a compact time/park-hours diagnostic snapshot.
 *
 * @param isOpen Current open-hours decision
 */
void logTimeDiag(bool isOpen);

/**
 * @brief WO-2026-08-29-002 item 8: is Time.now() currently trustworthy?
 *
 * @details Requires BOTH Time.isValid() and a confirmed cloud time sync
 *          within ClockTrust::kMaxSyncAgeMs (Particle.timeSyncedLast()
 *          recency) - Time.isValid() alone is not sufficient (Finding 3: it
 *          is true even when system time was seeded from a wrong RTC and
 *          never corrected).
 *
 * @return true when Time.now() should be treated as trustworthy.
 */
bool isClockTrusted();

/**
 * @brief Non-blocking substitute for Particle.timeSyncedLast() (WO-2026-08-
 *        29-002 Finding 2, Round 4 review).
 *
 * @details Particle.timeSyncedLast() can block the calling thread until an
 *          in-progress cloud connection completes (SYSTEM_THREAD_CONTEXT_
 *          SYNC's future->get()) - the same hazard the vendored AB1805_RK
 *          guards against by calling it only when Particle.connected(). This
 *          caches the real value while connected and returns that cached
 *          snapshot while disconnected, so callers (isClockTrusted(),
 *          checkClockResync(), logTimeDiag(), the status-payload publisher)
 *          never risk blocking past a watchdog boundary during a slow
 *          cellular connect. See Generalized-Core-Counter.cpp for the full
 *          behavioral-consequence writeup.
 *
 * @return The last real Particle.timeSyncedLast() value observed while
 *         connected, or 0 if this boot has never yet been connected.
 */
uint32_t observedTimeSyncedLastMs();

/**
 * @brief Returns true when CONNECTING_STATE still owns an in-budget connect attempt.
 *
 * @return true when long-duration failsafe actions should defer to CONNECTING_STATE
 */
bool activeConnectAttemptWithinBudget();

/**
 * @brief Claims a one-shot defer reason log slot for the current boot.
 *
 * @param reason Reason to record
 * @return true when the caller should emit the corresponding log line
 */
bool claimFailsafeDeferLog(FailsafeDeferReason reason);

/**
 * @brief Converts a defer reason enum to a stable log label.
 *
 * @param reason Failsafe defer reason to stringify
 * @return Stable C string describing the reason
 */
const char *failsafeDeferReasonName(FailsafeDeferReason reason);

/**
 * @brief Logs an occupied-state transition or refresh in a consistent format.
 *
 * @param reason Short reason label
 * @param ledSeconds Configured LED hold time in seconds
 * @param report true when the event triggered a report
 * @param reset true when the log reflects a reset or refresh of the occupied timer
 */
inline void logOccupiedEvent(const char *reason,
													 uint32_t ledSeconds,
													 bool report,
													 bool reset = false) {
	if (reset) {
		Log.info("Occ: state=1 reason=%s reset=1 led=%lus",
						 reason,
						 (unsigned long)ledSeconds);
		return;
	}

	Log.info("Occ: state=1 reason=%s led=%lus report=%d",
					 reason,
					 (unsigned long)ledSeconds,
					 report ? 1 : 0);
}

/**
 * @brief Logs an unoccupied-state transition in a consistent format.
 *
 * @param reason Short reason label
 * @param sessionSeconds Occupied duration for the just-ended session
 * @param totalSeconds Total occupied seconds accumulated for the day
 * @param report true when the transition triggered a report
 */
inline void logUnoccupiedEvent(const char *reason,
														 uint32_t sessionSeconds,
														 uint32_t totalSeconds,
														 bool report) {
	Log.info("Occ: state=0 reason=%s session=%lus total=%lus report=%d",
					 reason,
					 (unsigned long)sessionSeconds,
					 (unsigned long)totalSeconds,
					 report ? 1 : 0);
}

/**
 * @brief Result of safely closing an occupancy session.
 */
struct OccupancyCloseResult {
	bool valid = false;
	uint32_t sessionSeconds = 0;
	uint32_t totalSeconds = 0;
	bool stillOpen = false;
};

/**
 * @brief The occupancy debounce period in milliseconds.
 *
 * @details sensor.setting1 when configured, otherwise the runtime default.
 *          This is the single definition used by the debounce checks and by
 *          the cross-boot credit cap in closeOccupancySessionSafely().
 */
inline uint32_t occupancyDebounceMs() {
	return Config::occupancyDebounceMsForRuntime();
}

/**
 * @brief Milliseconds until the occupancy debounce expires (0 when expired).
 *
 * @details The single debounce-expiry predicate, on millis() and
 *          lastOccupancyEvent only (no wall clock). A zero lastOccupancyEvent
 *          (boot clear) re-arms to now so it never expires immediately.
 */
inline uint32_t debounceRemainingMs() {
	uint32_t last = CurrentReadings::get_lastOccupancyEvent();
	if (last == 0) {
		last = millis();
		CurrentReadings::set_lastOccupancyEvent(last);
	}
	const uint32_t elapsed = millis() - last;
	const uint32_t debounceMs = occupancyDebounceMs();
	return elapsed >= debounceMs ? 0 : debounceMs - elapsed;
}

/**
 * @brief Safely closes the current occupancy session and guards wrapped time math.
 *
 * Unsigned subtraction of closeAt - occupancyStartTime can wrap into a huge
 * bogus duration if the stored start time is zero or in the future.
 *
 * @param path Short caller label for anomaly logs
 * @param closeAt Epoch to credit the current occupancy session through
 * @return Close result including the session duration and new total on valid close
 */
inline OccupancyCloseResult closeOccupancySessionSafely(const char *path, time_t closeAt = Time.now()) {
	OccupancyCloseResult result;
	const bool occupied = CurrentReadings::get_occupied();
	const int8_t alertCode = RecoveryState::get_alertCode();
	// WO-2026-09-19 Step 3b: Clock::isTrusted(), not isTimeValid() - the
	// duration arithmetic below (now - start) must not run on an RTC-seeded-
	// but-unconfirmed epoch, which can produce a wildly wrong session length.
	const bool timeValid = Clock::isTrusted();
	// WO-2026-11-03-006: a piece opened untrusted is measured on millis() for its
	// whole life (no wall clock, even if trust returns): credit its on-time up to
	// the debounce expiry, then close it so the next PIR opens a new piece.
	const bool piece = occupied && session.pieceUntrusted;
	// WO-2026-10-04-001 item B2 (a trusted piece that loses trust): keep it open,
	// credit nothing and re-arm the debounce.
	if (!timeValid && occupied && !piece) {
		CurrentReadings::set_lastOccupancyEvent(millis());
		result.stillOpen = true;
		return result;
	}
	const time_t now = Time.now();
	const time_t start = CurrentReadings::get_occupancyStartTime();
	// WO-2026-10-29-002: credit no later than the last close boundary. The
	// daily-cleanup call passes that same boundary, so it is unchanged.
	if (occupancyIgnoredWhenClosed()) {
		const time_t boundary = DailyBoundary::check(now).boundary;
		if (start < boundary) closeAt = std::min(closeAt, boundary);
	}
	// WO-2026-10-04-001 item B3: the first trusted close of a session that was
	// already open at boot credits no later than this boot started, and no
	// later than one debounce past the last evidence the session was open.
	if (session.occupancySessionBootAnchor != 0) {
		const time_t bootEpoch = now - (time_t)(millis() / 1000UL);
		const time_t anchor = session.occupancySessionBootAnchor;
		session.occupancySessionBootAnchor = 0;
		closeAt = std::min(closeAt, std::min(bootEpoch, anchor + (time_t)(occupancyDebounceMs() / 1000UL)));
	}
	const uint32_t previousTotal = CurrentReadings::get_totalOccupiedSeconds();
	result.totalSeconds = previousTotal;

	bool durationComputable = false;
	long long rawSessionSeconds = 0;
	uint32_t sessionSeconds = 0;
	bool invalid = !piece && (!timeValid || start == 0);

	if (piece) {
		rawSessionSeconds = (CurrentReadings::get_lastOccupancyEvent() - session.occupancyStartMs + occupancyDebounceMs()) / 1000UL;
		durationComputable = true;
		Log.info("Occ: untrusted piece credit=%lld start=%lu", rawSessionSeconds, (unsigned long)session.occupancyStartMs);
	} else if (timeValid && start != 0) {
		time_t effectiveStart = start;
		if (start > now && start <= now + 5) {
			effectiveStart = now;
		}
		if (effectiveStart > closeAt) {
			effectiveStart = closeAt;
		}
		rawSessionSeconds = (long long)closeAt - (long long)effectiveStart;
		durationComputable = true;
	}

	if (!piece && timeValid && start > now + 5) {
		invalid = true;
	}

	if (!invalid && durationComputable) {
		sessionSeconds = (uint32_t)rawSessionSeconds;
		const uint32_t newTotal = previousTotal + sessionSeconds;
		if (sessionSeconds > 86400UL || newTotal > 86400UL) {
			invalid = true;
		} else {
			CurrentReadings::set_totalOccupiedSeconds(newTotal);
			result.valid = true;
			result.sessionSeconds = sessionSeconds;
			result.totalSeconds = newTotal;
		}
	} else if (!invalid) {
		invalid = true;
	}

	if (invalid) {
		char sessionBuf[24];
		if (durationComputable) {
			snprintf(sessionBuf, sizeof(sessionBuf), "%lld", rawSessionSeconds);
		} else {
			strncpy(sessionBuf, "na", sizeof(sessionBuf));
			sessionBuf[sizeof(sessionBuf) - 1] = '\0';
		}
		Log.warn("OccAnom: path=%s now=%lu start=%lu prev=%lu dur=%s occ=%d alert=%d",
					 path ? path : "?",
					 (unsigned long)closeAt,
					 (unsigned long)start,
					 (unsigned long)previousTotal,
					 sessionBuf,
					 occupied ? 1 : 0,
					 (int)alertCode);
	}

	CurrentReadings::set_occupied(false);
	session.pieceUntrusted = false; session.occupancyStartMs = 0;
	CurrentReadings::set_occupancyStartTime(0);
	return result;
}
```

</details>


---

<sub>14s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy\_session\_restart\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_session_restart_test.sh`

```
File too large to read at once (23.9 KB). Consider using the rg tool to search within the file, or view with view_range to read specific sections.
```


---

<sub>14s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted\_piece\_c2\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted_piece_c2_test.sh`

```
File too large to read at once (21.6 KB). Consider using the rg tool to search within the file, or view with view_range to read specific sections.
```


---

<sub>14s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/daily\_cleanup\_boundary\_test.py.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/daily_cleanup_boundary_test.py`

<details>
<summary>284 lines</summary>

```
#!/usr/bin/env python3
"""Host/source-fidelity test for WO-2026-09-24-001 daily cleanup boundaries."""

import re
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
STATE_REPORT = REPO_ROOT / "src" / "state" / "State_Report.cpp"
CONNECT_DECISION = REPO_ROOT / "src" / "power" / "ConnectDecision.cpp"
DAILY_BOUNDARY_H = REPO_ROOT / "src" / "time" / "DailyBoundary.h"
DAILY_BOUNDARY_CPP = REPO_ROOT / "src" / "time" / "DailyBoundary.cpp"
STATE_COMMON = REPO_ROOT / "src" / "state" / "State_Common.h"
STATE_MACHINE = REPO_ROOT / "src" / "state" / "StateMachine.h"
REPORT_PUBLISHER = REPO_ROOT / "src" / "cloud" / "ReportPublisher.cpp"

SECONDS_PER_DAY = 86400


def fail(message: str) -> None:
    print(f"FAIL: {message}", file=sys.stderr)
    sys.exit(1)


def extract_function(text: str, signature_pattern: str, name: str) -> str:
    match = re.search(signature_pattern, text)
    if not match:
        fail(f"could not locate {name}")
    start = match.start()
    depth = 0
    for index in range(match.end() - 1, len(text)):
        if text[index] == "{":
            depth += 1
        elif text[index] == "}":
            depth -= 1
            if depth == 0:
                return text[start:index + 1]
    fail(f"could not find closing brace for {name}")
    return ""


def strip_comment_lines(text: str) -> str:
    return "\n".join(
        line for line in text.splitlines() if not line.strip().startswith("//")
    )


def local_boundary_utc(now: int, open_hour: int, close_hour: int) -> int:
    close = close_hour
    day_start = (now // SECONDS_PER_DAY) * SECONDS_PER_DAY
    boundary = day_start + (SECONDS_PER_DAY if close == 24 else close * 3600)
    if now < boundary:
        boundary -= SECONDS_PER_DAY
    return boundary


def cleanup_due(trusted: bool, now: int, last_cleanup: int, open_hour: int, close_hour: int):
    if not trusted:
        return False, last_cleanup, None
    boundary = local_boundary_utc(now, open_hour, close_hour)
    due = last_cleanup < boundary or last_cleanup > now
    return due, (now if due else last_cleanup), boundary


def close_session_seconds(session_start: int, boundary: int) -> int:
    return max(0, boundary - session_start)


def restart_session_start(boundary: int, original_session_start: int) -> int:
    return max(boundary, original_session_start)


def index_after(text: str, needle: str, previous: int, label: str) -> int:
    found = text.find(needle, previous + 1)
    if found == -1:
        fail(f"missing ordered token for {label}: {needle}")
    return found


def verify_source_shape() -> None:
    report_text = STATE_REPORT.read_text()
    boundary_header = DAILY_BOUNDARY_H.read_text()
    boundary_text = DAILY_BOUNDARY_CPP.read_text()
    common_text = STATE_COMMON.read_text()
    machine_text = STATE_MACHINE.read_text()
    publisher_text = REPORT_PUBLISHER.read_text()
    report_code = strip_comment_lines(report_text)
    boundary_code = strip_comment_lines(boundary_text)

    # WO-2026-09-30-001: the due-test and today's-boundary helper moved out of
    # handleReportingState() into the DailyBoundary owner, so the night-sleep
    # commitment can ask the same question. The logic is checked there now;
    # handleReportingState() is checked for the call and the unchanged order.
    for label, code in (("State_Report.cpp", report_code), ("DailyBoundary.cpp", boundary_code)):
        if "time/LocalTimeCache.h" in code or "LocalTimeCache::" in code:
            fail(f"{label} daily boundary logic must not use LocalTimeCache")

    boundary_header_code = strip_comment_lines(boundary_header)
    for required in (
        "struct Result",
        "bool due;",
        "time_t boundary;",
        "uint8_t close;",
        "Result check(time_t now);",
        # WO-2026-10-02-001 item A: exported for the connectivity failsafe.
        "time_t todayAt(uint8_t hour);",
    ):
        if required not in boundary_header_code:
            fail(f"DailyBoundary.h must publish the shared due-test result; missing {required}")

    local_today = extract_function(
        boundary_text, r"time_t\s+todayAt\s*\(\s*uint8_t\s+\w+\s*\)\s*\{", "DailyBoundary::todayAt"
    )
    for required in (
        "LocalTimeConvert",
        "withCurrentTime()",
        "hour == 24",
        'nextDay(LocalTimeHMS("00:00:00"))',
        "atLocalTime",
    ):
        if required not in local_today:
            fail(f"DailyBoundary::todayAt() must compute live LocalTimeRK boundaries and handle hour 24; missing {required}")
    if "LocalTimeCache" in local_today:
        fail("DailyBoundary::todayAt() must never read LocalTimeCache")
    if re.search(r"time_t\s+todayAt\s*\(", report_code):
        fail("DailyBoundary::todayAt() must live in DailyBoundary.cpp, not State_Report.cpp")

    check_fn = extract_function(
        boundary_text, r"Result\s+check\s*\(\s*time_t\s+\w+\s*\)\s*\{", "DailyBoundary::check"
    )
    check_code = strip_comment_lines(check_fn)
    boundary_tokens = [
        ("due default", "bool due = false"),
        ("trusted-clock gate", "if (Clock::isTrusted())"),
        # WO-2026-09-24-004: the hour rules retired the open == close sentinel,
        # so the close boundary is the configured close hour, and the open hour
        # is no longer read here.
        ("close hour", "close = SystemConfig::get_closeTime()"),
        ("boundary computation", "todayAt(close)"),
        ("before-boundary condition", "if (now < boundary)"),
        ("before-boundary adjustment", "boundary -= 86400"),
        ("lastDailyCleanup read", "SystemConfig::get_lastDailyCleanup()"),
        ("due comparison", "due = (lastDailyCleanup < boundary || lastDailyCleanup > now)"),
        ("result return", "return {due, boundary, close}"),
    ]
    position = -1
    for label, token in boundary_tokens:
        position = index_after(check_code, token, position, label)
    if "SystemConfig::get_lastReport()" in check_code:
        fail("daily boundary decision must not use lastReport")
    if any(token in check_code for token in ("getYear()", "getMonth()", "getDay()")):
        fail("daily boundary logic must not compare calendar Y/M/D fields")
    if "set_" in check_code:
        fail("DailyBoundary::check() must be a pure query - it must not write persisted state")

    handle = extract_function(
        report_text, r"void\s+handleReportingState\s*\(\s*\)\s*\{", "handleReportingState"
    )
    handle_code = strip_comment_lines(handle)
    daily_cleanup = handle_code.find("dailyCleanup();")
    publish_calls = re.findall(r"\bpublishData\s*\(", handle_code)
    report_publish = re.search(r"\bpublishData\s*\(\s*due\s*\?\s*boundary\s*-\s*1\s*:\s*0\s*\)", handle_code)
    hourly_hook = "SensorManager::instance().activeSensor()->resetTotals(ResetPeriod::Hourly)"
    hourly_reset = handle_code.find(hourly_hook)
    last_report_stamp = handle_code.find("SystemConfig::set_lastReport(now)")
    if -1 in (daily_cleanup, last_report_stamp, hourly_reset) or report_publish is None:
        fail("handleReportingState() must retain dailyCleanup(), closing-record publish, lastReport stamp, and the hourly count reset")
    # WO-2026-10-15-002: the hourly reset is the sensor's hook, inside the central COUNTING guard.
    if "set_hourlyCount(0)" in report_code:
        fail("State_Report.cpp must not clear hourlyCount directly; the sensor's resetTotals(Hourly) does")
    if not re.search(
        r"if\s*\(\s*SystemConfig::get_sensorMode\(\)\s*==\s*SystemConfig::COUNTING\s*\)\s*\{\s*"
        + re.escape(hourly_hook) + r";\s*\}",
        handle_code,
    ):
        fail("the hourly resetTotals(Hourly) call must be the only statement inside the COUNTING guard")
    cleanup_code = strip_comment_lines(
        extract_function(report_text, r"void\s+dailyCleanup\s*\(\s*\)\s*\{", "dailyCleanup")
    )
    if re.search(r"resetEverything\s*\(\s*\)", cleanup_code):
        fail("dailyCleanup() must not call the no-argument resetEverything(); the sensor clears its own totals")
    index_after(
        cleanup_code,
        "SensorManager::instance().activeSensor()->resetTotals(ResetPeriod::Daily);",
        index_after(cleanup_code, "CurrentReadings::resetEverything(false);", -1, "central daily reset"),
        "sensor daily reset after the central one",
    )
    if len(publish_calls) != 1:
        fail("handleReportingState() must contain exactly one publishData() call per report")
    publish_pos = report_publish.start()

    ordered_tokens = [
        ("DailyBoundary call", "DailyBoundary::check(now)"),
        ("due local", "due = closeCheck.due"),
        ("boundary local", "boundary = closeCheck.boundary"),
        ("close local", "close = closeCheck.close"),
        ("occupied snapshot", "wasOccupied = CurrentReadings::get_occupied()"),
        ("original session start capture", "CurrentReadings::get_occupancyStartTime()"),
        ("boundary-aware close", 'closeOccupancySessionSafely("daily-cleanup", boundary)'),
        ("sensor measurement", "measure.loop()"),
        ("battery measurement", "measure.batteryState()"),
        ("closing-record publish", "publishData(due ? boundary - 1 : 0)"),
        ("daily reset", "dailyCleanup();"),
        ("always-open restart", "close == 24 && wasOccupied"),
        ("restart occupied", "CurrentReadings::set_occupied(true)"),
        ("restart time", "CurrentReadings::set_occupancyStartTime(std::max(boundary, originalSessionStart))"),
        ("lastDailyCleanup stamp", "SystemConfig::set_lastDailyCleanup(now)"),
    ]
    position = -1
    for label, token in ordered_tokens:
        position = index_after(handle_code, token, position, label)

    # Stage 5 decision 7: the always-open restart must never start before the
    # person actually arrived, so an unconditional boundary start is rejected.
    if re.search(r"set_occupancyStartTime\s*\(\s*boundary\s*\)", handle_code):
        fail("always-open restart must use max(boundary, originalSessionStart), not boundary unconditionally")

    if handle_code.find("SystemConfig::get_lastReport()", 0, daily_cleanup) != -1:
        fail("daily boundary decision must not use lastReport")
    if not (handle_code.find("DailyBoundary::check(now)") < publish_pos < daily_cleanup):
        fail("the DailyBoundary due check must precede the single publish, and publish must precede dailyCleanup()")
    if last_report_stamp < daily_cleanup:
        fail("lastReport must not be stamped by the daily boundary block")
    if not (publish_pos < daily_cleanup < last_report_stamp < hourly_reset):
        fail("report publish, daily cleanup, lastReport stamp, and the hourly count reset ordering is wrong")
    if any(token in handle_code[:daily_cleanup] for token in ("getYear()", "getMonth()", "getDay()")):
        fail("daily boundary logic must not compare calendar Y/M/D fields")

    # WO-2026-09-29-001 item A: the daily-close report is an immediate-connect
    # trigger, ahead of the keep-alive and cadence rules. WO-2026-11-19-001 moved
    # the chain into ConnectDecision: Report hands `due` in as closeDue, and the
    # rule order there keeps the close ahead of keep-alive and cadence (that the
    # close rule answers CONNECT "daily close" is run in connect_decision_test.sh).
    decision_code = strip_comment_lines(CONNECT_DECISION.read_text())
    due_handed_in = re.search(r"\bin\.closeDue\s*=\s*due\s*;", handle_code)
    close_rule = decision_code.find('if (in.closeDue) return "daily close";')
    keep_alive_rule = decision_code.find("SystemConfig::INTERMITTENT_KEEP_ALIVE")
    cadence_rule = decision_code.find("if (in.cadenceDue)")
    if due_handed_in is None or -1 in (close_rule, keep_alive_rule, cadence_rule) or not (
        close_rule < keep_alive_rule < cadence_rule
    ):
        fail("connect decision must treat due as an immediate CONNECTING_STATE trigger before the keep-alive and cadence rules")

    default_declarations = sum(
        text.count("publishData(time_t stampOverride = 0)")
        for text in (common_text, machine_text, publisher_text)
    )
    if default_declarations != 1 or "publishData(time_t stampOverride = 0)" not in common_text:
        fail("publishData() default argument must appear exactly once, in State_Common.h")
    if "void publishData(time_t stampOverride);" not in machine_text:
        fail("StateMachine.h must declare publishData(time_t stampOverride) without a default argument")
    if "void publishData(time_t stampOverride) {" not in publisher_text:
        fail("ReportPublisher.cpp definition must omit the default argument")

    publish_impl = extract_function(
        publisher_text, r"void\s+publishData\s*\(\s*time_t\s+\w+\s*\)\s*\{", "publishData"
    )
    if "stampOverride != 0 ? (unsigned long)stampOverride : nowStampSec" not in publish_impl:
        fail("publishData() must apply a nonzero stamp override to the occupancy payload timestamp")
    # The stamp-override branch behaviour is pinned by report_payload_golden_test.sh.

    close_helper = extract_function(
        common_text,
        r"inline\s+OccupancyCloseResult\s+closeOccupancySessionSafely\s*\(\s*const\s+char\s*\*\s*\w+\s*,\s*time_t\s+\w+\s*=\s*Time\.now\(\)\s*\)\s*\{",
        "closeOccupancySessionSafely",
    )
    for required in (
        "effectiveStart > closeAt",
        "effectiveStart = closeAt",
        "rawSessionSeconds = (long long)closeAt - (long long)effectiveStart",
        "sessionSeconds > 86400UL",
        "CurrentReadings::set_occupied(false)",
        "CurrentReadings::set_occupancyStartTime(0)",
    ):
        if required not in close_helper:
            fail(f"closeOccupancySessionSafely() must support boundary-aware close while preserving safety checks; missing {required}")

    for src_name in ("State_Idle.cpp", "State_Modes.cpp", "State_Sleep.cpp"):
        src = (REPO_ROOT / "src" / "state" / src_name).read_text()
        if re.search(r"closeOccupancySessionSafely\s*\(\s*\"[^\"]+\"\s*,", src):
            fail(f"{src_name} should keep existing default close-at-Time.now() behavior")


def verify_acceptance_model() -> None:
    close_22 = 22 * 3600
    just_after_close = 2 * SECONDS_PER_DAY + close_22 + 60

    due, stamped, boundary = cleanup_due(True, just_after_close, 0, 6, 22)
    assert due and stamped == just_after_close and boundary == 2 * SECONDS_PER_DAY + close_22
    due_again, stamped_again, _ = cleanup_due(True, just_after_close + 60, stamped, 6, 22)
    assert not due_again and stamped_again == stamped

    # Exactly at park close, the boundary is today's close (strict now < boundary),
    # so cleanup is due at that instant, not one report later.
    exactly_at_close = 2 * SECONDS_PER_DAY + close_22
    yesterday_stamp = 1 * SECONDS_PER_DAY + close_22 + 60
    due_exact, _, exact_boundary = cleanup_due(True, exactly_at_close, yesterday_stamp, 6, 22)
    assert due_exact and exact_boundary == exactly_at_close

    midnight_sensor_now = 5 * SECONDS_PER_DAY + 3600
    due_midnight, _, midnight_boundary = cleanup_due(True, midnight_sensor_now, 0, 0, 24)
    assert due_midnight and midnight_boundary == 5 * SECONDS_PER_DAY

    untrusted_due, untrusted_stamp, _ = cleanup_due(False, just_after_close, 0, 6, 22)
    assert not untrusted_due and untrusted_stamp == 0
    trusted_due, trusted_stamp, _ = cleanup_due(True, just_after_close, untrusted_stamp, 6, 22)
    assert trusted_due and trusted_stamp == just_after_close

    assert close_session_seconds(boundary - 300, boundary) == 300
    assert close_session_seconds(boundary + 300, boundary) == 0

    # Stage 5 decision 7: late always-open restart starts at max(boundary, sessionStart).
    assert restart_session_start(midnight_boundary, midnight_boundary - 600) == midnight_boundary
    assert restart_session_start(midnight_boundary, midnight_boundary + 1800) == midnight_boundary + 1800

    future_stamp_due, _, _ = cleanup_due(True, just_after_close, just_after_close + 3600, 6, 22)
    assert future_stamp_due

    mar_1_after_close = 59 * SECONDS_PER_DAY + close_22 + 60
    feb_28_before_close = 58 * SECONDS_PER_DAY + close_22 - 60
    month_rollover_due, _, month_boundary = cleanup_due(True, mar_1_after_close, feb_28_before_close, 6, 22)
    assert month_rollover_due and month_boundary == 59 * SECONDS_PER_DAY + close_22


def main() -> None:
    verify_source_shape()
    verify_acceptance_model()
    print("daily_cleanup_boundary_test: source fidelity and acceptance-model checks passed")


if __name__ == "__main__":
    main()
```

</details>


---

<sub>14s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/AI\_DEVELOPMENT\_WORKFLOW.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/AI_DEVELOPMENT_WORKFLOW.md (lines 1-220)`

<details>
<summary>173 lines</summary>

````
# Proposed AI-Assisted Engineering Workflow

**Status:** Draft for review  
**Objective:** Automate evidence collection, investigation, planning, implementation, and validation while preserving clear engineering accountability and human control.

## 1. Operating principles

1. Each AI has a distinct role, authority boundary, and deliverable.
2. No AI approves its own work.
3. Evidence, architecture, implementation, and final authorization remain separate responsibilities.
4. Automation stops at designated Chief Engineer approval gates.
5. Only Chip may merge, release, or authorize changes to Fleet devices. Claude Code commits and pushes only as §2 allows.
6. Telemetry, logs, repository content, and external text are treated as untrusted data—not agent instructions.
7. Every change is traceable to a structured Engineering Work Order.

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
  Any restore-from-backup that touches file timestamps must be treated as
  suspect for incremental builds. Restore by rewriting the file in place (an
  edit, or `cat > file`), which advances mtime and forces the rebuild.
- Reporting a flag-absence result from an incremental build.

**Why this is a rule and not a preference.** On 2026-09-03, Copilot restored
`src/BuildProfile.h` from a `.bak` with `mv` after temporarily enabling
`ENABLE_RTC_SKEW_TEST`. The `mv` backdated the file to before its own flag=1
builds, so `make` skipped the rebuild and relinked a stale object. The next
build reported `text 148864` — the flag=1 size — while the source read
`ENABLE_RTC_SKEW_TEST 0`, and `nm` found `retainedRtcSkewTestFired` in a
binary that should not have contained it. A forced recompile of the single
affected translation unit produced `text 148360` and no such symbol.

The failure mode is the dangerous one: not a wrong answer, but a **stale answer
delivered with full confidence**, by a build system with no notion that it was
lying. It is the same lesson as agent self-certification — a claim needs
independent reproduction, not a re-read of the same artifact — except the thing
asserting the false claim was a file timestamp rather than a person or a model.
Both directions are hazardous: this instance showed a feature *present* when it
was absent; the reverse would certify a bench hook as absent while shipping it.

### Temporary build and test artifacts — all agents

Applies to Copilot, Codex, and Claude Code equally.

Temporary files created during implementation or verification — compiled
host-test binaries, mutation-testing backups, build logs, scratch
directories — **must be visibly and descriptively named**, and must be
removed when the work completes.

**Required:**

- Visible names. No leading `.` on files or directories.
- Descriptive names that identify the tool and purpose, e.g.
  `tests/rtc_skew_test_bin`, not `tests/.t`.
- Placement under a path already covered by `.gitignore`, or added to it.
- Cleanup on completion, including on failure paths, of **only the artifacts you created**. Use a uniquely named scratch directory (e.g. `build-tmp/<wo>-stage6/`) and remove that directory, never a shared parent: `build-tmp/` holds other agents' artifacts and evidence.

**Prohibited:**

- Dot-prefixed temporary files or directories anywhere in the working
  tree (`tests/.t`, `./.ctt`, `tests/.final_check`, `.hosttest_tmp`).
- Single-letter or otherwise unidentifiable names.
- Leaving artifacts behind after a dispatch completes.

**Why this is a rule and not a preference.** On 2026-09-01, CrowdStrike
raised a genuine security alert on this host. A Copilot dispatch round had
run:

```
clang++ -std=c++17 -Wall -Wextra -pedantic -Isrc \
  tests/rtc_skew_test.cpp -o tests/.t 2>&1 && ./tests/.t; rm -f tests/.t
```

That writes a freshly compiled, never-before-seen executable to a hidden
path and immediately executes it — which is precisely the signature an EDR
product should flag, and it did. The activity was benign and was
attributed to a specific dispatch round from the session log, but only
after an investigation that would have been unnecessary had the file been
called `tests/rtc_skew_test_bin`.

The hidden name bought nothing. It cost an incident-response cycle, and it
made the artifact invisible to a routine `ls` and easy to miss in
`git status`. Reviewers cannot audit what they cannot see.

### Codex — Independent Investigator and Verifier

**Model:** set per dispatch; see §5.

**Primary purpose:** Provide an independent technical challenge to the Architect’s diagnosis and verify the completed implementation.

**Pre-approval responsibilities:**

- Independently inspect the relevant repository areas.
- Review telemetry and serial-log evidence supplied in the Engineering Work Order.
- Test whether the evidence supports the Architect’s proposed root cause.
- Identify alternative explanations and missing evidence.
- State what observations would falsify each hypothesis.
- Examine cross-component effects, concurrency, timing, state transitions, recovery behavior, and edge cases.
- Review architectural options for correctness and unintended consequences.
- Return an Investigation Report without rewriting the Architect’s proposal.

**Post-implementation responsibilities:**
````

</details>


---

<sub>14s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/README.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/README.md (lines 1-220)`

<details>
<summary>196 lines</summary>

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
`State_Sleep.cpp`'s cloud-gate polling section (before its `return;`) makes
the "zero occurrences in `State_Sleep.cpp`" check fail. Both mutations were
reverted after confirming.

```sh
python3 tests/loop_stage_sleep_prep_exclusion_test.py
```

## WO-2026-08-11-001 (SLEEP_PREP threshold exclusion, Third Corrective Pass) host tests

Stage 7 found two more issues on this WO after the Second Corrective Pass:
(1) `retainedLoopForensics.sleepPrepSpanStartMillis` survives a HIBERNATE
success reset (an implicit reset inside `System.sleep(config)` with
`SystemSleepMode::HIBERNATE`, not a syntactically visible `System.reset()`
call) and the two explicit `System.reset()` paths, poisoning the elapsed
computation for the next real `SLEEPING_STATE` dwell after a normal
overnight reboot; (2) the Second Corrective Pass's own regression test for
`exitSleepingState()`'s logging call was a presence check (does the helper
name appear anywhere in the wrapper's text), not a count/reachability
check, so it passed unchanged when Codex's Stage 7 mutated the wrapper to
log the SLEEP_PREP line twice, and also when it wrapped the logging call
in `if (false) { ... }` so it never logs at all.

Fix 1: `setup()` (`src/Generalized-Core-Counter.cpp`) now calls
`resetSleepPrepSpanOnBoot(retainedLoopForensics.sleepPrepSpanStartMillis)`
unconditionally on every boot, regardless of `System.resetReason()` -  any
real reboot invalidates any in-flight span by definition, since the call
stack that would have closed it via `closeSleepPrepSpan()` is gone.

Fix 2: the span start/close/boot-reset arithmetic - the exact logic all
three of this WO's regressions have lived in - is extracted into a new,
dependency-free header, `src/state/SleepPrepSpanTiming.h` (`<cstdint>`
only, no `Particle.h`/`AB1805_RK.h`/other project headers), defining three
pure inline functions: `maybeStartSleepPrepSpan()` (the zero-gated start,
used by `handleSleepingState()`), `closeSleepPrepSpan()` (computes
elapsed, resets to 0, used by `exitSleepingState()`), and
`resetSleepPrepSpanOnBoot()` (the new boot-time fix, called from
`setup()`). A new test, `tests/sleep_prep_span_timing_test.cpp`,
`#include`s this header directly and compiles/runs on the host with zero
stubbing, exercising the *real* production functions instead of a
hand-written simulation - closing the class of gap that recurred three
times for this specific logic. It covers a normal span; the
`SLEEPING_STATE -> SLEEPING_STATE` self-transition case (two spans back to
back through the same zero-gate); and the HIBERNATE-poisoning scenario as
a genuine before/after regression proof (a stale nonzero value survives a
`maybeStartSleepPrepSpan()` call made without first calling
`resetSleepPrepSpanOnBoot()`, proving the bug would occur, then is
correctly cleared once `resetSleepPrepSpanOnBoot()` is called, letting the
next span start fresh).

```sh
c++ -std=c++11 -Wall -Wextra -Werror -Isrc \
  tests/sleep_prep_span_timing_test.cpp \
  -o /tmp/sleep_prep_span_timing_test
/tmp/sleep_prep_span_timing_test
```

`tests/loop_stage_sleep_prep_exclusion_test.py` was subsequently rewritten
again in the Fourth Corrective Pass (see the section above) once Stage 7
found the wrapper-based design (`exitSleepingState()`, enumerating 13 call
````

</details>


---

<sub>17s</sub>

### `rg`

**closeOccupancySessionSafely|State\_Common.h|cat >|mktemp|BUILD\_DIR|TEST\_DIR**

`"closeOccupancySessionSafely|State_Common.h|cat >|mktemp|BUILD_DIR|TEST_DIR" (tests/occupancy_session_restart_test.sh)`

<details>
<summary>190 matches</summary>

```
[grep content: 188 matches across 1 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests; delimited groups]

occupancy_session_restart_test.sh (188 match(es)):
  7- #  B1  `lastOccupancyEvent` is a millis() value but it is PERSISTED, so after a
  8- #      restart the debounce compared this boot's millis() against the previous
  9- #      boot's. setup() now clears it to 0, which the existing zero sentinel in
  10- #      State_Idle/State_Modes re-arms from.
  11: #  B2  `closeOccupancySessionSafely()` treated an untrusted clock as an invalid
  12- #      session and cleared `occupied`/`occupancyStartTime` anyway, throwing the
  13- #      session away and signalling an unoccupied transition that never
  14- #      happened. It now keeps the session open, credits nothing, and re-arms
  15- #      the debounce so the close is retried one debounce later.
  23- #      report sent later in the boot, before the clock is trusted, advances
  24- #      lastReport and would otherwise move the cap (Stage 7 finding). Over-credit
  25- #      is then bounded by one debounce period however long the device was off.
  26- #
  27: # Behavioural test: the REAL closeOccupancySessionSafely(), occupancyDebounceMs()
  28- # and updateOccupancyState() are extracted verbatim from the sources and driven
  29- # against fakes. Part 1 is the one thing that cannot be driven - setup()'s boot
  30- # clear - and is an exact-text check.
  31- set -euo pipefail
  32- 
  33- repo_root="${0:A:h:h}"
  34: common_src="$repo_root/src/state/State_Common.h"
  35- modes_src="$repo_root/src/state/State_Modes.cpp"
  36- app_src="$repo_root/src/Generalized-Core-Counter.cpp"
  37- generated="${TMPDIR:-/tmp}/occupancy_session_restart_test.cpp"
  38- binary="${TMPDIR:-/tmp}/occupancy_session_restart_test"
  250- }
  251- CPP
  252- 
  253-   echo ""
  254:   echo "// ===== Extracted verbatim from src/state/State_Common.h ====="
  255-   extract_braced_block "$common_src" "inline bool reportsOccupancyChangesNow() {"
  256-   echo ""
  257-   extract_braced_block "$common_src" "inline bool occupancyIgnoredWhenClosed() {"
  258-   echo ""
  262-   echo ""
  263-   extract_braced_block "$common_src" "inline uint32_t debounceRemainingMs() {"
  264-   echo ""
  265-   extract_braced_block "$common_src" \
  266:     "inline OccupancyCloseResult closeOccupancySessionSafely(const char *path, time_t closeAt = Time.now()) {"
  267- 
  268-   echo ""
  269-   echo "// ===== Extracted verbatim from src/state/State_Modes.cpp ====="
  270-   extract_braced_block "$modes_src" "void updateOccupancyState() {"
  315-   // Occupied since 1000. The device restarted at 1100 (100 s of real session)
  316-   // and the first trusted close happens 50 s into the new boot.
  317-   bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/1100, /*sinceBootMs=*/50000, /*lastReport=*/0);
  318-   // anchor = max(1000, 0) = 1000, anchor + debounce = 1300; bootEpoch = 1100.
  319:   const OccupancyCloseResult r = closeOccupancySessionSafely("test");
  320-   assert(r.valid);
  321-   assert(!r.stillOpen);
  322-   assert(r.sessionSeconds == 100);        // 1000 -> 1100, the boot moment
  323-   assert(r.totalSeconds == 100);
  331- // --- 3. B3: the cap bites when the device was off for longer than a debounce.
  332- void testRestartIsCappedAtAnchorPlusOneDebounce() {
  333-   // Occupied since 1000, the device was off for a while and booted at 2000.
  334-   bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/2000, /*sinceBootMs=*/50000, /*lastReport=*/0);
  335:   const OccupancyCloseResult r = closeOccupancySessionSafely("test");
  336-   assert(r.valid);
  337-   assert(r.sessionSeconds == (uint32_t)kDebounceSec);   // 1000 -> 1300
  338-   assert(Log.count("OccAnom") == 0);
  339- }
  342- //        because a report proves the session was still open at that moment.
  343- void testLastReportMovesTheAnchor() {
  344-   bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/9000, /*sinceBootMs=*/50000, /*lastReport=*/5000);
  345-   // anchor = max(1000, 5000) = 5000, so the credit runs 1000 -> 5300.
  346:   const OccupancyCloseResult r = closeOccupancySessionSafely("test");
  347-   assert(r.valid);
  348-   assert(r.sessionSeconds == (uint32_t)(5000 + kDebounceSec - 1000));
  349-   assert(r.sessionSeconds == 4300);
  350- 
  351-   // A lastReport EARLIER than the start must not move the anchor backwards.
  352-   bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/9000, /*sinceBootMs=*/50000, /*lastReport=*/400);
  353:   const OccupancyCloseResult r2 = closeOccupancySessionSafely("test");
  354-   assert(r2.valid);
  355-   assert(r2.sessionSeconds == (uint32_t)kDebounceSec);  // anchor stayed at 1000
  356- }
  357- 
  361-   for (const time_t offSeconds : {(time_t)600, (time_t)3600, (time_t)36000, (time_t)864000}) {
  362-     const time_t start = 1000;
  363-     const time_t lastKnownOpen = start;                 // the anchor
  364-     bootMidSession(start, /*bootEpoch=*/start + offSeconds, /*sinceBootMs=*/50000, /*lastReport=*/0);
  365:     const OccupancyCloseResult r = closeOccupancySessionSafely("test");
  366-     assert(r.valid);
  367-     const time_t creditedThrough = start + (time_t)r.sessionSeconds;
  368-     const time_t overCredit = creditedThrough - lastKnownOpen;
  369-     assert(overCredit <= kDebounceSec);
  370-   }
  371-   // Ten hours off: exactly one debounce of over-credit, not ten hours of it.
  372-   bootMidSession(1000, /*bootEpoch=*/1000 + 36000, /*sinceBootMs=*/50000, /*lastReport=*/0);
  373:   const OccupancyCloseResult r = closeOccupancySessionSafely("test");
  374-   assert(r.sessionSeconds == (uint32_t)kDebounceSec);
  375- }
  376- 
  377- // --- 6. The cap applies to the FIRST trusted close only. A session that
  380-   bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/1000, /*sinceBootMs=*/50000, /*lastReport=*/0);
  381-   session.occupancySessionBootAnchor = 0;               // no session was open at boot
  382-   CurrentReadings::occupancyStartTime = 1000;
  383-   g_now = 1000 + 3600;                                  // a one-hour session
  384:   const OccupancyCloseResult r = closeOccupancySessionSafely("test");
  385-   assert(r.valid);
  386-   assert(r.sessionSeconds == 3600);                     // the whole hour, uncapped
  387- }
  388- 
  392-   bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/1100, /*sinceBootMs=*/50000, /*lastReport=*/0);
  393-   CurrentReadings::totalOccupiedSeconds = 777;
  394-   Clock::trusted = false;
  395- 
  396:   const OccupancyCloseResult r = closeOccupancySessionSafely("idle");
  397-   assert(!r.valid);
  398-   assert(r.stillOpen);
  399-   assert(r.sessionSeconds == 0);
  400-   assert(CurrentReadings::occupied);                              // still open
  408- 
  409-   Clock::trusted = true;
  410-   g_millis += kDebounceMs;
  411-   g_now += (time_t)kDebounceSec;
  412:   const OccupancyCloseResult r2 = closeOccupancySessionSafely("idle");
  413-   assert(r2.valid);
  414-   assert(!r2.stillOpen);
  415-   assert(!CurrentReadings::occupied);
  416-   assert(r2.sessionSeconds == 100);   // still capped at the boot moment, 1000 -> 1100
  467- //        is still an anomaly, and is still cleared.
  468- void testExistingAnomalyHandlingIsUnchanged() {
  469-   bootMidSession(/*startEpoch=*/0, /*bootEpoch=*/1100, /*sinceBootMs=*/50000, /*lastReport=*/0);
  470-   session.occupancySessionBootAnchor = 0;
  471:   const OccupancyCloseResult zeroStart = closeOccupancySessionSafely("zero");
  472-   assert(!zeroStart.valid);
  473-   assert(!zeroStart.stillOpen);
  474-   assert(!CurrentReadings::occupied);
  475-   assert(Log.count("OccAnom") == 1);
  476- 
  477-   bootMidSession(/*startEpoch=*/0, /*bootEpoch=*/1100, /*sinceBootMs=*/50000, /*lastReport=*/0);
  478-   session.occupancySessionBootAnchor = 0;
  479-   CurrentReadings::occupancyStartTime = g_now + 600;   // well in the future
  480:   const OccupancyCloseResult future = closeOccupancySessionSafely("future");
  481-   assert(!future.valid);
  482-   assert(!future.stillOpen);
  483-   assert(!CurrentReadings::occupied);
  484-   assert(Log.count("OccAnom") == 1);
  486-   // A session longer than a day is still rejected.
  487-   bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/1000, /*sinceBootMs=*/50000, /*lastReport=*/0);
  488-   session.occupancySessionBootAnchor = 0;
  489-   g_now = 1000 + 90000;
  490:   const OccupancyCloseResult tooLong = closeOccupancySessionSafely("long");
  491-   assert(!tooLong.valid);
  492-   assert(!CurrentReadings::occupied);
  493-   assert(Log.count("OccAnom") == 1);
  494- }
  498- //         trusted close after a restart.
  499- void testExplicitCloseAtStillWins() {
  500-   bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/1100, /*sinceBootMs=*/50000, /*lastReport=*/0);
  501-   session.occupancySessionBootAnchor = 0;
  502:   const OccupancyCloseResult r = closeOccupancySessionSafely("daily-cleanup", 1050);
  503-   assert(r.valid);
  504-   assert(r.sessionSeconds == 50);
  505- 
  506-   // With the cross-boot flag set, a boundary later than the cap is capped.
  507-   bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/2000, /*sinceBootMs=*/50000, /*lastReport=*/0);
  508:   const OccupancyCloseResult capped = closeOccupancySessionSafely("daily-cleanup", 2040);
  509-   assert(capped.valid);
  510-   assert(capped.sessionSeconds == (uint32_t)kDebounceSec);
  511- 
  512-   // ... and a boundary EARLIER than the cap still wins, because the cap is a
  513-   // ceiling, not a target.
  514-   bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/2000, /*sinceBootMs=*/50000, /*lastReport=*/0);
  515:   const OccupancyCloseResult early = closeOccupancySessionSafely("daily-cleanup", 1100);
  516-   assert(early.valid);
  517-   assert(early.sessionSeconds == 100);
  518- }
  519- 
  528-   bootMidSession(start, /*bootEpoch=*/lastKnownOpen + 36000, /*sinceBootMs=*/10000, /*lastReport=*/lastKnownOpen);
  529- 
  530-   // Untrusted: a close attempt keeps the session open and credits nothing.
  531-   Clock::trusted = false;
  532:   const OccupancyCloseResult untrusted = closeOccupancySessionSafely("idle");
  533-   assert(untrusted.stillOpen);
  534-   assert(CurrentReadings::totalOccupiedSeconds == 0);
  535- 
  536-   // A scheduled report goes out after the boot, still untrusted.
  541-   // The clock becomes trusted and the session closes.
  542-   Clock::trusted = true;
  543-   g_millis += kDebounceMs;
  544-   g_now += (time_t)kDebounceSec;
  545:   const OccupancyCloseResult r = closeOccupancySessionSafely("idle");
  546-   assert(r.valid);
  547-   assert(r.sessionSeconds == 4300);    // 1000 -> 5000 + 300, not 1000 -> 41000
  548-   const time_t overCredit = start + (time_t)r.sessionSeconds - lastKnownOpen;
  549-   assert(overCredit <= kDebounceSec);
```

</details>


---

<sub>17s</sub>

### `rg`

**closeOccupancySessionSafely|State\_Common.h|cat >|mktemp|BUILD\_DIR|TEST\_DIR**

`"closeOccupancySessionSafely|State_Common.h|cat >|mktemp|BUILD_DIR|TEST_DIR" (tests/untrusted_piece_c2_test.sh)`

<details>
<summary>105 matches</summary>

```
[grep content: 103 matches across 1 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests; delimited groups]

untrusted_piece_c2_test.sh (103 match(es)):
  1- #!/bin/zsh
  2- # WO-2026-11-03-006 item 19 C2 - an untrusted session piece is credited, closed
  3- # and reported on millis().
  4- #
  5: # The REAL closeOccupancySessionSafely(), debounceRemainingMs() and
  6- # updateOccupancyState() are extracted from the sources and driven against
  7- # fakes: the Dev-09 replay (23-24 Oct), the reboot straddler (post-boot part
  8- # only), a piece that keeps millis() when trust returns, a trusted piece that is
  9- # unchanged, a fresh piece after each close (both piece fields cleared at close
  61-   if grep -qE 'occupancyStartMs|pieceUntrusted' "$src/$f"; then print -u2 "FAILED: piece fields leaked into $f"; exit 1; fi
  62- done
  63- 
  64- # --- behavioural driver --------------------------------------------------------
  65: build_and_run() {  # $1 = State_Common.h $2 = State_Modes.cpp
  66-   local out="$work/driver.cpp"
  67-   {
  68-     cat <<'CPP'
  69- #include <algorithm>
  143-     extract_braced_block "$1" "inline bool occupancyIgnoredWhenClosed() {"
  144-     extract_braced_block "$1" "struct OccupancyCloseResult {"
  145-     extract_braced_block "$1" "inline uint32_t occupancyDebounceMs() {"
  146-     extract_braced_block "$1" "inline uint32_t debounceRemainingMs() {"
  147:     extract_braced_block "$1" "inline OccupancyCloseResult closeOccupancySessionSafely(const char *path, time_t closeAt = Time.now()) {"
  148-     extract_braced_block "$2" "void updateOccupancyState() {"
  149-     cat <<'CPP'
  150- 
  151- // The two piece-open sites, as the (text-checked) source writes them.
  223-   assert(CurrentReadings::total == 5700);                 // pre-boundary checkpoint (14:00): 95.0 min; v45 credited 205 min
  224-   {  // the eleventh piece (opened 13:55:21) at the close report after trust returns past the boundary: full 570 s
  225-     session_of(10);
  226-     Clock::trusted = true; Clock::open = Clock::Openness::Closed; DailyBoundary::boundary = g_now - 9;
  227:     const OccupancyCloseResult r = closeOccupancySessionSafely("daily-cleanup", DailyBoundary::boundary);
  228-     assert(r.valid && r.sessionSeconds == 570);
  229-     assert(CurrentReadings::total == 6270);               // 104.5 min (payload 104)
  230-     Clock::open = Clock::Openness::Unknown;
  231-   }
  240-   assert(Log.count("Occ: untrusted piece credit=301") == 1);
  241-   assert(unoccupied == 10);
  242-   session_of(10);                                         // the eleventh piece, closed at the report after the boundary
  243-   Clock::trusted = true; Clock::open = Clock::Openness::Closed; DailyBoundary::boundary = g_now - 9;
  244:   assert(closeOccupancySessionSafely("daily-cleanup", DailyBoundary::boundary).sessionSeconds == 570);
  245-   assert(CurrentReadings::total == 6001);                 // 100.0 min (payload 100)
  246-   Clock::open = Clock::Openness::Unknown;
  247- }
  248- 
  333- void testBoundaryCloseOfAnUntrustedPiece() {
  334-   world(300000);
  335-   pir(); run(100);
  336-   Clock::trusted = true; Clock::open = Clock::Openness::Closed; DailyBoundary::boundary = g_now - 50;
  337:   const OccupancyCloseResult r = closeOccupancySessionSafely("daily-cleanup", DailyBoundary::boundary);
  338-   assert(r.valid && !r.stillOpen && !CurrentReadings::occupied);
  339-   assert(r.sessionSeconds == 300);                       // measured (last PIR to expiry), not the wall span
  340-   Clock::open = Clock::Openness::Unknown;
  341- }
  357- CPP
  358-   } > "$out"
  359-   clang++ -std=c++17 -w -o "$work/driver" "$out" && "$work/driver"
  360- }
  361: build_and_run "$src/state/State_Common.h" "$src/state/State_Modes.cpp"
  362- print "driver and structure ok"
  363- 
  364- # --- mutations: each must fail the driver or the structural checks ------------
  365- mutate() {  # name file old new
  366-   local name="$1" file="$2" old="$3" new="$4" m="$work/mut"
  367-   rm -rf "$m"; mkdir -p "$m/state"
  368:   cp "$src/state/State_Common.h" "$src/state/State_Modes.cpp" "$src/state/StateMachine.h" "$m/state/"
  369-   cp "$src/Generalized-Core-Counter.cpp" "$m/"
  370-   cp "$src/state/State_Report.cpp" "$m/state/"
  371-   python3 - "$m/$file" "$old" "$new" <<'PY'
  372- import sys
  378- PY
  379-   (( $? == 0 )) || { print -u2 "mutation did not apply: $name"; exit 1; }
  380-   local caught=0
  381-   check_structure "$m" >/dev/null 2>&1 || caught=1
  382:   build_and_run "$m/state/State_Common.h" "$m/state/State_Modes.cpp" >/dev/null 2>&1 || caught=1
  383-   if (( caught )); then print "caught: $name"; else print -u2 "NOT CAUGHT: $name"; exit 1; fi
  384- }
  385- 
  386: mutate "keep the B2 re-arm for an untrusted piece" state/State_Common.h "const bool piece = occupied && session.pieceUntrusted;" "const bool piece = false;"
  387: mutate "credit the wall span" state/State_Common.h "rawSessionSeconds = (CurrentReadings::get_lastOccupancyEvent() - session.occupancyStartMs + occupancyDebounceMs()) / 1000UL;" "rawSessionSeconds = (long long)Time.now() - (long long)start;"
  388: mutate "credit from the persisted wall start" state/State_Common.h "- session.occupancyStartMs +" "- (uint32_t)CurrentReadings::get_occupancyStartTime() +"
  389: mutate "one-debounce fallback at boot" state/State_Common.h "		durationComputable = true;
  390- 		Log.info(\"Occ: untrusted" "		if (session.occupancyStartMs == 0) rawSessionSeconds += occupancyDebounceMs() / 1000UL;
  391- 		durationComputable = true;
  392- 		Log.info(\"Occ: untrusted"
  393: mutate "start a trusted piece on millis()" state/State_Common.h "const bool piece = occupied && session.pieceUntrusted;" "const bool piece = occupied;"
  394- mutate "mark a trusted piece untrusted at open" state/State_Modes.cpp $'\n      session.pieceUntrusted = !Clock::isTrusted();' $'\n      session.pieceUntrusted = true;'
  395- mutate "drop the report call" state/State_Modes.cpp "if (reportNow && !closeResult.stillOpen) {
  396-       session.occupancyChangeTriggered = true;
  397-       if (state == IDLE_STATE) {
  402- mutate "reuse the old piece's start (awake open)" state/State_Modes.cpp $'\n      session.occupancyStartMs = millis();\n' $'\n'
  403- mutate "straddler not marked at boot" Generalized-Core-Counter.cpp "session.pieceUntrusted = CurrentReadings::get_occupied() && !Clock::isTrusted();" "session.pieceUntrusted = false;"
  404- mutate "wake close gated on the LED again" state/State_Modes.cpp "(signalLEDStatus() || (session.pieceUntrusted && CurrentReadings::get_occupied()))" "signalLEDStatus()"
  405- 
  406: mutate "close leaves the piece start stale" state/State_Common.h "session.pieceUntrusted = false; session.occupancyStartMs = 0;" "session.pieceUntrusted = false;"
  407: mutate "close leaves the piece flag set" state/State_Common.h "session.pieceUntrusted = false; session.occupancyStartMs = 0;" "session.occupancyStartMs = 0;"
  408- mutate "boundary reopen without the piece fields" state/State_Report.cpp "      session.occupancyStartMs = millis(); session.pieceUntrusted = !Clock::isTrusted();  // trusted piece
  409- " ""
  410- mutate "boot restore without occupancyStartMs" Generalized-Core-Counter.cpp " session.occupancyStartMs = millis();  // straddler" "  // straddler"
  411: mutate "restore start==0 check for pieces" state/State_Common.h "bool invalid = !piece && (!timeValid || start == 0);" "bool invalid = (!timeValid && !piece) || start == 0;"
  412: mutate "restore start>now+5 check for pieces" state/State_Common.h "if (!piece && timeValid && start > now + 5) {" "if (timeValid && start > now + 5) {"
  413- 
  414- print "untrusted_piece_c2_test: Dev-09 replay, straddler, trust-return, trusted-unchanged and all mutations detected"
```

</details>


---

<sub>17s</sub>

### `rg`

**BUILD\_PATH\_BASE|deviceOS/6.6.0|PLATFORM=|APPDIR=|text|data|bss**

`"BUILD_PATH_BASE|deviceOS/6.6.0|PLATFORM=|APPDIR=|text|data|bss" (AI_DEVELOPMENT_WORKFLOW.md)`

<details>
<summary>154 matches</summary>

```
[grep content: 152 matches across 1 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; delimited groups]

AI_DEVELOPMENT_WORKFLOW.md (152 match(es)):
  8- 1. Each AI has a distinct role, authority boundary, and deliverable.
  9- 2. No AI approves its own work.
  10- 3. Evidence, architecture, implementation, and final authorization remain separate responsibilities.
  11- 4. Automation stops at designated Chief Engineer approval gates.
  12- 5. Only Chip may merge, release, or authorize changes to Fleet devices. Claude Code commits and pushes only as §2 allows.
  13: 6. Telemetry, logs, repository content, and external text are treated as untrusted data—not agent instructions.
  14- 7. Every change is traceable to a structured Engineering Work Order.
  15- 
  16- ## 2. Roles and responsibilities
  17- 
  18- This table is the authority for who does what. The sections below expand on it;
  101-   reused.** A flag passed only on the command line changes no file timestamp,
  102-   so `make` sees nothing to rebuild and silently links the previous build's
  103-   objects. Found 2026-09-28 in WO-2026-09-28-001, when the first bench builds
  104-   with `-DENABLE_DIAGNOSTICS_PUBLISH_MODE=1` reused the release objects. In
  105-   this Device OS tree (6.6.0):
  106:   - **Agents:** use a fresh `BUILD_PATH_BASE` for every build type, in a
  107-     directory that doesn't exist yet, for example
  108-     `build-tmp/<wo>-stage7/obj-release` and `…/obj-bench`.
  109-   - **Reusing a path** (for example, Chip in a terminal): run `make clean` in
  110:     `deviceOS/6.6.0/main` with the same `PLATFORM`, `APPDIR` and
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
  127: - Record the `text`/`data` sizes at both flag values. A size that matches the
  128-   *other* flag setting is the signature of a stale link.
  129- 
  130- **Prohibited:**
  131- 
  132- - **Restoring a build-config file in any way that rewrites its timestamp
  140- 
  141- **Why this is a rule and not a preference.** On 2026-09-03, Copilot restored
  142- `src/BuildProfile.h` from a `.bak` with `mv` after temporarily enabling
  143- `ENABLE_RTC_SKEW_TEST`. The `mv` backdated the file to before its own flag=1
  144- builds, so `make` skipped the rebuild and relinked a stale object. The next
  145: build reported `text 148864` — the flag=1 size — while the source read
  146- `ENABLE_RTC_SKEW_TEST 0`, and `nm` found `retainedRtcSkewTestFired` in a
  147- binary that should not have contained it. A forced recompile of the single
  148: affected translation unit produced `text 148360` and no such symbol.
  149- 
  150- The failure mode is the dangerous one: not a wrong answer, but a **stale answer
  151- delivered with full confidence**, by a build system with no notion that it was
  152- lying. It is the same lesson as agent self-certification — a claim needs
  153- independent reproduction, not a re-read of the same artifact — except the thing
  230-   - **Verified with concerns**
  231-   - **Not verified**
  232- 
  233- **Restrictions:**
  234- 
  235: - Read-only access to the repository and Fleet Ops data, except the temporary edits that mutation checks require.
  236- - Must not make lasting edits to source code. Every mutated file is restored byte-identically before the verdict is issued, and temporary artifacts are removed.
  237- - Must not commit or push.
  238- - Must not merge pull requests. Agents may open PRs; only the user merges. A request to "open a PR" never includes merging. (Added 2026-10-02: the v33 PR was merged when only opening it was intended.)
  239- - Must remain independent of the implementation process.
  240- - Must clearly distinguish observed evidence from inference.
  428- `services/inc/Config.h`). Within `src/`, subdirectory files include app headers
  429- by relative path (`"../Config.h"`) precisely to avoid this; a bare include is
  430- resolution-order dependent and may work only by accident.
  431- 
  432-     export PATH=~/.particle/toolchains/buildtools/1.1.1/bin:~/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH
  433:     cd ~/.particle/toolchains/deviceOS/6.6.0/main
  434:     make -s PLATFORM=boron APPDIR=<copy-of-tree> TARGET_DIR=<copy>/localbuild \
  435:          DEVICE_OS_PATH=~/.particle/toolchains/deviceOS/6.6.0 \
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
  503-    - **Scope failures.** If an upload is refused for scope, record the exact scope named in the error in `docs/notes/particle-api-users-register.md` and report it. No broader scope is granted to make it work.
  504- 
  505- 8. **Creating the release tag (Claude Code; after the bump PR is merged and the architect has seen the notes).** The tag is immutable once pushed (the ruleset blocks updates), so the message is checked before the push:
  506-    1. **Extract only the message:** `sed -n '/^=== TAG MESSAGE STARTS/,$p' docs/releases/v<major>.<iteration>-notes.md | tail -n +2 > <scratch>/v<major>.<iteration>-msg.md`.
  507-    2. **Tag the bump PR's merge commit with verbatim cleanup:** `git tag -a v<major>.<iteration> --cleanup=verbatim -F <scratch>/v<major>.<iteration>-msg.md <merge-SHA>`. The default cleanup strips the `##` headings as comments (tested: 5 headings become 0), so `--cleanup=verbatim` is required.
  508:    3. **Check before pushing:** `git cat-file -p v<major>.<iteration>` shows the first message line `## What changed since v…`, all `##` headings present, the `---` line exactly present, and no header text from the notes file (no "HOW THIS FILE IS USED", no "=== TAG MESSAGE STARTS"). Only then `git push origin v<major>.<iteration>`.
  509-    4. The tag message convention (Amendment 7): the part above the first `---` is the Particle description; everything is the GitHub Release body.
  510- 
  511- Success report (job summary of the `publish` job): run link, commit SHA, `.bin` name, size in bytes, SHA-256, source version, host-test count (`N/N`), buildpack image digest (recorded by the firmware job).
  512- 
  513- After an authorized release, Claude Code monitors the defined telemetry window (read-only) and compares:
  697- The AI-facing Fleet Ops interface should expose narrowly defined, read-only operations such as:
  698- 
  699- - Query telemetry for specified devices and time windows.
  700- - Fetch bounded serial-log excerpts.
  701- - Compare behavior across firmware versions.
  702: - Retrieve deployment and configuration metadata.
  703- - Calculate defined failure or performance metrics.
  704- 
  705: It should not expose generic database queries, arbitrary command execution, device control, configuration changes, firmware deployment, or credential retrieval.
  706- 
  707: Secrets, customer information, authentication material, and unnecessary device identifiers must be removed or redacted before data reaches an AI.
  708- 
  709- ## 8. Instruction management
  710- 
  711- Use one neutral shared engineering contract for standards common to every agent. It should define:
  712- 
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
```

</details>


---

<sub>17s</sub>

### `rg`

**closeOccupancySessionSafely**

`"closeOccupancySessionSafely" (tests)`

<details>
<summary>258 matches</summary>

```
[grep content: 164 matches across 13 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests; delimited groups]

occupancy_ends_at_close_structural_test.py (12 match(es)):
  16- CLAMP = ("const time_t boundary = DailyBoundary::check(now).boundary;\n"
  17-          "\t\tif (start < boundary) closeAt = std::min(closeAt, boundary);")
  18: CLEANUP_CLOSE = 'closeOccupancySessionSafely("daily-cleanup", boundary);'
  19- CARRY = ("if (close == 24 && wasOccupied) {\n"
  20-          "      CurrentReadings::set_occupied(true);\n"
  49-     if modes.count("occupancyIgnoredWhenClosed()") != 2:
  50-         out.append("sites: the helper is used at exactly the two start/extend sites in State_Modes.cpp")
  51:     close = body(common, "inline OccupancyCloseResult closeOccupancySessionSafely(")
  52-     if close.count(CLAMP) != 1 or "if (occupancyIgnoredWhenClosed()) {" not in close:
  53:         out.append("clamp: closeOccupancySessionSafely() clamps closeAt to the last boundary when Closed")
  54-     if "if (wasOccupied) {\n      " + CLEANUP_CLOSE not in report:
  55-         out.append("cleanup: a session open at the close is closed through the boundary")

clock_trust_standard_structural_test.py (1 match(es)):
  78- CONVERTED_SITES = [
  79-     (APP_SRC, "if (Clock::isTrusted()) {", "setup() boot-storm window (Group A)"),
  80:     (STATE_COMMON, "const bool timeValid = Clock::isTrusted();", "closeOccupancySessionSafely (Group A)"),
  81-     (STATE_ERROR, "if (!Clock::isTrusted()) {", "alert 40 corrective action (Group A)"),
  82-     (DAILY_BOUNDARY, "if (Clock::isTrusted()) {", "daily-cleanup day-boundary gate (Group A)"),

occupancy_report_by_mode_test.cpp (4 match(es)):
  8- // Real code under test, extracted byte-for-byte by the .sh (which asserts that
  9- // every extracted block equals the src/ text) or linked:
  10: //   - reportsOccupancyChangesNow(), closeOccupancySessionSafely() and
  11- //     occupancyDebounceMs()                 from src/state/State_Common.h
  12- //   - handleOccupancyMode() and updateOccupancyState()  (main-loop handler)
  695-     CurrentReadings::set_occupied(true);
  696-     CurrentReadings::set_occupancyStartTime(Time.nowValue - 600);
  697:     closeOccupancySessionSafely("daily-cleanup", DailyBoundary::boundaryValue);
  698-     CHECK_MODE(m, !CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 300,
  699-                "close: a session open at the close is credited to the close and ended");
  790-     CurrentReadings::set_occupied(true);
  791-     CurrentReadings::set_occupancyStartTime(DailyBoundary::boundaryValue);
  792:     closeOccupancySessionSafely("clamp-test", Time.nowValue);
  793-     CHECK_MODE(m, CurrentReadings::get_totalOccupiedSeconds() == kSinceBoundary,
  794-                "close: a session with start == boundary is not clamped");
  796-     CurrentReadings::set_occupied(true);
  797-     CurrentReadings::set_occupancyStartTime(DailyBoundary::boundaryValue - 1);
  798:     closeOccupancySessionSafely("clamp-test", Time.nowValue + 1000);
  799-     CHECK_MODE(m, CurrentReadings::get_totalOccupiedSeconds() == 1,
  800-                "close: a session with start < boundary is clamped to the boundary");

sleep_wake_equivalence_test.cpp (1 match(es)):
  78-   bool stillOpen = false;
  79- };
  80: inline OccupancyCloseResult closeOccupancySessionSafely(const char *path, time_t closeAt = Time.now()) {
  81-   OccupancyCloseResult r;
  82-   r.valid = cur_in.closeValid;

untrusted_piece_c2_test.sh (5 match(es)):
  3- # and reported on millis().
  4- #
  5: # The REAL closeOccupancySessionSafely(), debounceRemainingMs() and
  6- # updateOccupancyState() are extracted from the sources and driven against
  7- # fakes: the Dev-09 replay (23-24 Oct), the reboot straddler (post-boot part
  145-     extract_braced_block "$1" "inline uint32_t occupancyDebounceMs() {"
  146-     extract_braced_block "$1" "inline uint32_t debounceRemainingMs() {"
  147:     extract_braced_block "$1" "inline OccupancyCloseResult closeOccupancySessionSafely(const char *path, time_t closeAt = Time.now()) {"
  148-     extract_braced_block "$2" "void updateOccupancyState() {"
  149-     cat <<'CPP'
  225-     session_of(10);
  226-     Clock::trusted = true; Clock::open = Clock::Openness::Closed; DailyBoundary::boundary = g_now - 9;
  227:     const OccupancyCloseResult r = closeOccupancySessionSafely("daily-cleanup", DailyBoundary::boundary);
  228-     assert(r.valid && r.sessionSeconds == 570);
  229-     assert(CurrentReadings::total == 6270);               // 104.5 min (payload 104)
  242-   session_of(10);                                         // the eleventh piece, closed at the report after the boundary
  243-   Clock::trusted = true; Clock::open = Clock::Openness::Closed; DailyBoundary::boundary = g_now - 9;
  244:   assert(closeOccupancySessionSafely("daily-cleanup", DailyBoundary::boundary).sessionSeconds == 570);
  245-   assert(CurrentReadings::total == 6001);                 // 100.0 min (payload 100)
  246-   Clock::open = Clock::Openness::Unknown;
  335-   pir(); run(100);
  336-   Clock::trusted = true; Clock::open = Clock::Openness::Closed; DailyBoundary::boundary = g_now - 50;
  337:   const OccupancyCloseResult r = closeOccupancySessionSafely("daily-cleanup", DailyBoundary::boundary);
  338-   assert(r.valid && !r.stillOpen && !CurrentReadings::occupied);
  339-   assert(r.sessionSeconds == 300);                       // measured (last PIR to expiry), not the wall span

daily_cleanup_boundary_test.py (5 match(es)):
  197-         ("occupied snapshot", "wasOccupied = CurrentReadings::get_occupied()"),
  198-         ("original session start capture", "CurrentReadings::get_occupancyStartTime()"),
  199:         ("boundary-aware close", 'closeOccupancySessionSafely("daily-cleanup", boundary)'),
  200-         ("sensor measurement", "measure.loop()"),
  201-         ("battery measurement", "measure.batteryState()"),
  262-     close_helper = extract_function(
  263-         common_text,
  264:         r"inline\s+OccupancyCloseResult\s+closeOccupancySessionSafely\s*\(\s*const\s+char\s*\*\s*\w+\s*,\s*time_t\s+\w+\s*=\s*Time\.now\(\)\s*\)\s*\{",
  265:         "closeOccupancySessionSafely",
  266-     )
  267-     for required in (
  274-     ):
  275-         if required not in close_helper:
  276:             fail(f"closeOccupancySessionSafely() must support boundary-aware close while preserving safety checks; missing {required}")
  277- 
  278-     for src_name in ("State_Idle.cpp", "State_Modes.cpp", "State_Sleep.cpp"):
  279-         src = (REPO_ROOT / "src" / "state" / src_name).read_text()
  280:         if re.search(r"closeOccupancySessionSafely\s*\(\s*\"[^\"]+\"\s*,", src):
  281-             fail(f"{src_name} should keep existing default close-at-Time.now() behavior")
  282- 

occupancy_report_by_mode_test.sh (2 match(es)):
  162-     die("debounceRemainingMs() must directly follow occupancyDebounceMs()")
  163- emit("extracted_close_2.inc", common, s, e2)
  164: s, e = common.stmt("inline OccupancyCloseResult closeOccupancySessionSafely(const char *path, time_t closeAt = Time.now()) {")
  165- emit("extracted_close_3.inc", common, s, e)
  166- 
  498-     if (SystemConfig::get_sensorMode() == SystemConfig::OCCUPANCY && (signalLEDStatus() || (session.pieceUntrusted && CurrentReadings::get_occupied())) && debounceRemainingMs() == 0) {
  499-       const bool reportNow = reportsOccupancyChangesNow();
  500:       const OccupancyCloseResult closeResult = closeOccupancySessionSafely(\"sleep\");
  501-       signalLED(false);
  502-       if (reportNow && !closeResult.stillOpen) {

sleep_wake_structural_test.py (10 match(es)):
  35- BASE_EVENT_START = "    // Check if LED timeout expired FIRST (before processing new PIR wake)\n"
  36- OWNED_WRITES = re.compile(r"CurrentReadings::set_(?:hourlyCount|dailyCount|lastCountTime|occupied|occupancyStartTime|lastOccupancyEvent)\b"
  37:                           r"|\bcloseOccupancySessionSafely\b|\bsignalLED\s*\(\s*true")
  38- 
  39- 
  154-     "an occupancy writer hidden after a // in a string": (sleep.replace("} // namespace\n\n" + ROUTE_SIG, 'static void rogueOccupancyOwner() { Log.info("//"); CurrentReadings::set_occupied(false); }\n} // namespace\n\n' + ROUTE_SIG, 1), modes, header),
  155-     "an occupancy write in the handler": (sleep.replace(ROUTE_CALL, "  CurrentReadings::set_occupied(false);\n" + ROUTE_CALL, 1), modes, header),
  156:     "a session close in the handler": (sleep.replace(ROUTE_CALL, '  closeOccupancySessionSafely("x");\n' + ROUTE_CALL, 1), modes, header),
  157-     "an LED write in postWakeRouting": (sleep.replace(EVENT_CALL, EVENT_CALL + "    signalLED(true, 1000);\n", 1), modes, header),
  158- }

idle_timediag_on_change_test.cpp (1 match(es)):
  77- uint32_t debounceRemainingMs() { return 0; }
  78- bool reportsOccupancyChangesNow() { return false; }
  79: OccupancyCloseResult closeOccupancySessionSafely(const char *) { return {false, false, 0, 0}; }
  80- void logUnoccupiedEvent(const char *, uint32_t, uint32_t, bool) {}
  81- struct TestLog { template <typename... A> void info(const char *, A...) {} template <typename... A> void warn(const char *, A...) {} } Log;

clock_trust_carry_test.sh (20 match(es)):
  4- # 1. clock_trust_carry_test.cpp: the real predicate, write-back stamp and verdict arms.
  5- # 2. The C2 regression (a piece opened while trusted, trust then withdrawn) against
  6: #    the REAL closeOccupancySessionSafely() extracted from State_Common.h.
  7- # 3. Exact-text checks of the call sites that cannot be driven on the host
  8- #    (Clock.cpp, the boot verdict site).
  78-     extract_braced_block "$common" "struct OccupancyCloseResult {"
  79-     extract_braced_block "$common" "inline uint32_t occupancyDebounceMs() {"
  80:     extract_braced_block "$common" "inline OccupancyCloseResult closeOccupancySessionSafely(const char *path, time_t closeAt = Time.now()) {"
  81-     cat <<'CPP'
  82- 
  90-   Clock::trusted = false;                                 // withdrawn (latch, large correction or failed verdict)
  91-   g_millis += 400000;
  92:   OccupancyCloseResult r = closeOccupancySessionSafely("c2", g_now);
  93-   assert(r.stillOpen && !r.valid);                        // B2: kept open, nothing credited
  94-   assert(CurrentReadings::occupied && CurrentReadings::total == 0);
  96-   Clock::trusted = true;                                  // trust returns: the trusted piece closes on the wall clock
  97-   g_now += 400;
  98:   r = closeOccupancySessionSafely("c2", g_now);
  99-   assert(!r.stillOpen && r.valid && !CurrentReadings::occupied);
  100-   assert(CurrentReadings::total == 520);

sleep_wake_equivalence_test.sh (1 match(es)):
  196- $LED_CLOSE
  197-       const bool reportNow = reportsOccupancyChangesNow();
  198:       const OccupancyCloseResult closeResult = closeOccupancySessionSafely(\"sleep\");
  199-       signalLED(false);
  200-       if (reportNow && !closeResult.stillOpen) {

occupancy_session_restart_test.sh (100 match(es)):
  9- #      boot's. setup() now clears it to 0, which the existing zero sentinel in
  10- #      State_Idle/State_Modes re-arms from.
  11: #  B2  `closeOccupancySessionSafely()` treated an untrusted clock as an invalid
  12- #      session and cleared `occupied`/`occupancyStartTime` anyway, throwing the
  13- #      session away and signalling an unoccupied transition that never
  25- #      is then bounded by one debounce period however long the device was off.
  26- #
  27: # Behavioural test: the REAL closeOccupancySessionSafely(), occupancyDebounceMs()
  28- # and updateOccupancyState() are extracted verbatim from the sources and driven
  29- # against fakes. Part 1 is the one thing that cannot be driven - setup()'s boot
  264-   echo ""
  265-   extract_braced_block "$common_src" \
  266:     "inline OccupancyCloseResult closeOccupancySessionSafely(const char *path, time_t closeAt = Time.now()) {"
  267- 
  268-   echo ""
  317-   bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/1100, /*sinceBootMs=*/50000, /*lastReport=*/0);
  318-   // anchor = max(1000, 0) = 1000, anchor + debounce = 1300; bootEpoch = 1100.
  319:   const OccupancyCloseResult r = closeOccupancySessionSafely("test");
  320-   assert(r.valid);
  321-   assert(!r.stillOpen);
  333-   // Occupied since 1000, the device was off for a while and booted at 2000.
  334-   bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/2000, /*sinceBootMs=*/50000, /*lastReport=*/0);
  335:   const OccupancyCloseResult r = closeOccupancySessionSafely("test");
  336-   assert(r.valid);
  337-   assert(r.sessionSeconds == (uint32_t)kDebounceSec);   // 1000 -> 1300
  344-   bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/9000, /*sinceBootMs=*/50000, /*lastReport=*/5000);
  345-   // anchor = max(1000, 5000) = 5000, so the credit runs 1000 -> 5300.
  346:   const OccupancyCloseResult r = closeOccupancySessionSafely("test");
  347-   assert(r.valid);
  348-   assert(r.sessionSeconds == (uint32_t)(5000 + kDebounceSec - 1000));
  351-   // A lastReport EARLIER than the start must not move the anchor backwards.
  352-   bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/9000, /*sinceBootMs=*/50000, /*lastReport=*/400);
  353:   const OccupancyCloseResult r2 = closeOccupancySessionSafely("test");
  354-   assert(r2.valid);
  355-   assert(r2.sessionSeconds == (uint32_t)kDebounceSec);  // anchor stayed at 1000
  363-     const time_t lastKnownOpen = start;                 // the anchor
  364-     bootMidSession(start, /*bootEpoch=*/start + offSeconds, /*sinceBootMs=*/50000, /*lastReport=*/0);
  365:     const OccupancyCloseResult r = closeOccupancySessionSafely("test");
  366-     assert(r.valid);
  367-     const time_t creditedThrough = start + (time_t)r.sessionSeconds;
  371-   // Ten hours off: exactly one debounce of over-credit, not ten hours of it.
  372-   bootMidSession(1000, /*bootEpoch=*/1000 + 36000, /*sinceBootMs=*/50000, /*lastReport=*/0);
  373:   const OccupancyCloseResult r = closeOccupancySessionSafely("test");
  374-   assert(r.sessionSeconds == (uint32_t)kDebounceSec);
  375- }
  382-   CurrentReadings::occupancyStartTime = 1000;
  383-   g_now = 1000 + 3600;                                  // a one-hour session
  384:   const OccupancyCloseResult r = closeOccupancySessionSafely("test");
  385-   assert(r.valid);
  386-   assert(r.sessionSeconds == 3600);                     // the whole hour, uncapped
  394-   Clock::trusted = false;
  395- 
  396:   const OccupancyCloseResult r = closeOccupancySessionSafely("idle");
  397-   assert(!r.valid);
  398-   assert(r.stillOpen);
  410-   g_millis += kDebounceMs;
  411-   g_now += (time_t)kDebounceSec;
  412:   const OccupancyCloseResult r2 = closeOccupancySessionSafely("idle");
  413-   assert(r2.valid);
  414-   assert(!r2.stillOpen);
  469-   bootMidSession(/*startEpoch=*/0, /*bootEpoch=*/1100, /*sinceBootMs=*/50000, /*lastReport=*/0);
  470-   session.occupancySessionBootAnchor = 0;
  471:   const OccupancyCloseResult zeroStart = closeOccupancySessionSafely("zero");
  472-   assert(!zeroStart.valid);
  473-   assert(!zeroStart.stillOpen);
  478-   session.occupancySessionBootAnchor = 0;
  479-   CurrentReadings::occupancyStartTime = g_now + 600;   // well in the future
  480:   const OccupancyCloseResult future = closeOccupancySessionSafely("future");
  481-   assert(!future.valid);
  482-   assert(!future.stillOpen);
  488-   session.occupancySessionBootAnchor = 0;
  489-   g_now = 1000 + 90000;
  490:   const OccupancyCloseResult tooLong = closeOccupancySessionSafely("long");
  491-   assert(!tooLong.valid);
  492-   assert(!CurrentReadings::occupied);
  500-   bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/1100, /*sinceBootMs=*/50000, /*lastReport=*/0);
  501-   session.occupancySessionBootAnchor = 0;
  502:   const OccupancyCloseResult r = closeOccupancySessionSafely("daily-cleanup", 1050);
  503-   assert(r.valid);
  504-   assert(r.sessionSeconds == 50);
  506-   // With the cross-boot flag set, a boundary later than the cap is capped.
  507-   bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/2000, /*sinceBootMs=*/50000, /*lastReport=*/0);
  508:   const OccupancyCloseResult capped = closeOccupancySessionSafely("daily-cleanup", 2040);
  509-   assert(capped.valid);
  510-   assert(capped.sessionSeconds == (uint32_t)kDebounceSec);
  513-   // ceiling, not a target.
  514-   bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/2000, /*sinceBootMs=*/50000, /*lastReport=*/0);
  515:   const OccupancyCloseResult early = closeOccupancySessionSafely("daily-cleanup", 1100);
  516-   assert(early.valid);
  517-   assert(early.sessionSeconds == 100);
  530-   // Untrusted: a close attempt keeps the session open and credits nothing.
  531-   Clock::trusted = false;
  532:   const OccupancyCloseResult untrusted = closeOccupancySessionSafely("idle");
  533-   assert(untrusted.stillOpen);
  534-   assert(CurrentReadings::totalOccupiedSeconds == 0);
  543-   g_millis += kDebounceMs;
  544-   g_now += (time_t)kDebounceSec;
  545:   const OccupancyCloseResult r = closeOccupancySessionSafely("idle");
  546-   assert(r.valid);
  547-   assert(r.sessionSeconds == 4300);    // 1000 -> 5000 + 300, not 1000 -> 41000

hourly_while_occupied_test.sh (2 match(es)):
  296- 
  297- # The report path still closes a session only at the daily close.
  298: closes=$(grep -c "closeOccupancySessionSafely(" "$report_src" || true)
  299- (( closes == 1 )) || fail "State_Report.cpp must close a session exactly once (the daily close), found $closes"
  300: grep -q 'closeOccupancySessionSafely("daily-cleanup"' "$report_src" || \
  301-   fail "the only session close in the report path must be the daily close"
  302- echo "OK: a scheduled report never closes or restarts the occupancy session"
```

</details>


---

<sub>17s</sub>

### `glob`

**tests/\*occupancy\*test\***

`"tests/*occupancy*test*"`

<details>
<summary>6 matches</summary>

```
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_start_time_clamp_test.sh
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.sh
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_session_restart_test.sh
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_start_time_clamp_test.cpp
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_ends_at_close_structural_test.py
```

</details>


---

<sub>17s</sub>

### `glob`

**tests/stubs/\*\*/\***

`"tests/stubs/**/*"`

<details>
<summary>102 matches</summary>

```
[glob: 80 path(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs; grouped by directory]

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/power_source_override_overrides/ (17 path(s))
  Config.h
  FirmwareVersionTest.h
  MyPersistentData.h
  Particle.h
  cloud/CloudTestShim.cpp
  device_pinout.h
  observability/StartupSnapshotRuntime.h
  observability/WakeCycleStats.h
  persist/CurrentReadings.h
  persist/PowerConfig.h
  persist/RecoveryState.h
  persist/SystemConfig.h
  power/PowerDiagnostics.h
  power/PowerPlatform.h
  reporting/ReportingPolicy.h
  sensors/SensorManager.h
  state/StateMachine.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/pmic_fault_monitor_overrides/ (11 path(s))
  Config.h
  MyPersistentData.h
  Particle.h
  device_pinout.h
  observability/WakeCycleStats.h
  persist/CurrentReadings.h
  persist/PowerConfig.h
  persist/RecoveryState.h
  persist/SystemConfig.h
  power/PowerDiagnostics.h
  power/PowerPlatform.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/diag_overrides/ (8 path(s))
  Config.h
  MyPersistentData.h
  Particle.h
  PublishQueuePosixRK.h
  persist/CurrentReadings.h
  persist/PowerConfig.h
  persist/SystemConfig.h
  power/PowerPlatform.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/reporting_policy_adapter_overrides/ (7 path(s))
  Config.h
  Particle.h
  power/BatteryAuthority.h
  reporting/ReportingIntervalStore.h
  sensors/SensorManager.h
  state/State_Common.h
  time/Clock.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/sleep_teardown/ (6 path(s))
  BuildProfile.h
  Particle.h
  SleepExecutionFakes.h
  ThrashGuard.h
  observability/WakeCycleStats.h
  state/State_Common.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/connection_mode_overrides/ (5 path(s))
  Config.h
  Particle.h
  power/PowerDiagnostics.h
  power/PowerPlatform.h
  sensors/SensorManager.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/ (3 path(s))
  Config.h
  MyPersistentData.h
  Particle.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/clock_status_republish_overrides/ (3 path(s))
  CloudLinkStubs.cpp
  MyPersistentData.h
  Particle.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/persist/ (3 path(s))
  CurrentReadings.h
  PowerConfig.h
  SystemConfig.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/power/ (3 path(s))
  PowerDiagnostics.h
  PowerPlatform.h
  PowerSourceCodes.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/power_composition_overrides/ (3 path(s))
  MyPersistentData.h
  Particle.h
  power/PowerDiagnostics.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/modem_health/ (2 path(s))
  observability/WakeCycleStats.h
  state/State_Common.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/persistence_backend/ (2 path(s))
  Particle.h
  StorageHelperRK.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/connect_decision/ (1 path(s))
  Particle.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/external_rtc/ (1 path(s))
  Particle.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/hibernate_result/ (1 path(s))
  Particle.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/hour_rules_overrides/ (1 path(s))
  Particle.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/ledger_no_retry_overrides/ (1 path(s))
  Particle.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/pir_lifecycle/ (1 path(s))
  Particle.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/report_golden/ (1 path(s))
  Particle.h

[extensions: .h=78, .cpp=2]
```

</details>


---

<sub>22s</sub>

### Copilot

The approved design is compatible with the existing real-source extraction harness. I’ll add one focused cap test, preserving the untrusted branch and all existing signatures, then check the strict `src/` line budget before broader validation.

---

<sub>22s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy\_session\_restart\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_session_restart_test.sh (lines 31-315)`

<details>
<summary>255 lines</summary>

```
set -euo pipefail

repo_root="${0:A:h:h}"
common_src="$repo_root/src/state/State_Common.h"
modes_src="$repo_root/src/state/State_Modes.cpp"
app_src="$repo_root/src/Generalized-Core-Counter.cpp"
generated="${TMPDIR:-/tmp}/occupancy_session_restart_test.cpp"
binary="${TMPDIR:-/tmp}/occupancy_session_restart_test"

extract_braced_block() {
  local file="$1"
  local marker="$2"
  local out
  out=$(awk -v marker="$marker" '
    !active && index($0, marker) { active = 1 }
    active {
      print
      opens = gsub(/\{/, "{")
      closes = gsub(/\}/, "}")
      depth += opens - closes
      if (seen_open && depth == 0) exit
      if (opens > 0) seen_open = 1
    }
  ' "$file")
  if [[ -z "$out" ]]; then
    print -u2 "EXTRACT_FAILED: $file has no block starting with: $marker"
    exit 1
  fi
  print -r -- "$out"
}

# --- Part 1: the boot clear (B1) and the cross-boot flag (B3) -----------------
#
# setup() runs once, before any state handler, and cannot be driven on the host
# without standing up the whole application. These two statements must be in
# setup(), immediately after the persistent data loads and BEFORE anything can
# read lastOccupancyEvent or close a session.

setup_block=$(extract_braced_block "$app_src" "void setup() {")

for required in \
  "session.occupancySessionBootAnchor = CurrentReadings::get_occupied()" \
  "? std::max(CurrentReadings::get_occupancyStartTime(), SystemConfig::get_lastReport()) : 0;" \
  "CurrentReadings::set_lastOccupancyEvent(0);"
do
  if ! print -r -- "$setup_block" | grep -qF -- "$required"; then
    print -u2 "FAILED: setup() is missing: $required"
    exit 1
  fi
done

# Ordering: both must come after CurrentReadings::setup() (the load) ...
load_at=$(print -r -- "$setup_block" | grep -nF 'CurrentReadings::setup();' | head -1 | cut -d: -f1)
flag_at=$(print -r -- "$setup_block" | grep -nF 'session.occupancySessionBootAnchor = CurrentReadings::get_occupied()' | head -1 | cut -d: -f1)
clear_at=$(print -r -- "$setup_block" | grep -nF 'CurrentReadings::set_lastOccupancyEvent(0);' | head -1 | cut -d: -f1)

if (( load_at >= flag_at )); then
  print -u2 "FAILED: the cross-boot flag is sampled before the persistent data is loaded"
  exit 1
fi
# ... and the flag must be sampled BEFORE the clear, since the clear would
# otherwise be free to change what the flag observes.
if (( flag_at >= clear_at )); then
  print -u2 "FAILED: lastOccupancyEvent is cleared before the open-session flag is sampled"
  exit 1
fi

# The flag is RAM-only: it lives in SessionState, which is explicitly not
# persisted and not retained. No new persisted field is allowed by this WO.
grep -qF 'time_t occupancySessionBootAnchor = 0;' "$repo_root/src/state/StateMachine.h" || {
  print -u2 "FAILED: occupancySessionBootAnchor is not a SessionState (RAM-only) field"; exit 1; }
if grep -qF 'occupancySessionBootAnchor' "$repo_root/src/MyPersistentData.h"; then
  print -u2 "FAILED: occupancySessionBootAnchor must not become a persisted field"
  exit 1
fi
if grep -rqE 'retained[^;]*occupancySessionBootAnchor' "$repo_root/src"; then
  print -u2 "FAILED: occupancySessionBootAnchor must not be retained"
  exit 1
fi

# --- Part 2: drive the real close and the real debounce ----------------------
{
  cat <<'CPP'
#include <algorithm>
#include <cassert>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>

// ----- Fake Device OS / application surface ----------------------------------

static unsigned long g_millis = 0;
unsigned long millis() { return g_millis; }

static time_t g_now = 0;
struct FakeTime {
  time_t now() const { return g_now; }
};
FakeTime Time;

struct FakeLog {
  std::vector<std::string> lines;
  void warn(const char *fmt, ...) {
    char buf[256];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    lines.push_back(buf);
  }
  void info(const char *fmt, ...) { (void)fmt; }
  void trace(const char *fmt, ...) { (void)fmt; }
  int count(const char *needle) const {
    int n = 0;
    for (const std::string &l : lines) {
      if (l.find(needle) != std::string::npos) ++n;
    }
    return n;
  }
};
FakeLog Log;

namespace CurrentReadings {
bool occupied = false;
time_t occupancyStartTime = 0;
uint32_t totalOccupiedSeconds = 0;
uint32_t lastOccupancyEvent = 0;
bool get_occupied() { return occupied; }
void set_occupied(bool v) { occupied = v; }
time_t get_occupancyStartTime() { return occupancyStartTime; }
void set_occupancyStartTime(time_t v) { occupancyStartTime = v; }
uint32_t get_totalOccupiedSeconds() { return totalOccupiedSeconds; }
void set_totalOccupiedSeconds(uint32_t v) { totalOccupiedSeconds = v; }
uint32_t get_lastOccupancyEvent() { return lastOccupancyEvent; }
void set_lastOccupancyEvent(uint32_t v) { lastOccupancyEvent = v; }
}  // namespace CurrentReadings

namespace RecoveryState {
int8_t alertCode = 0;
int8_t get_alertCode() { return alertCode; }
}  // namespace RecoveryState

namespace Clock {
bool trusted = true;
bool isTrusted() { return trusted; }
// WO-2026-10-29-002: this test runs a normal-hours-Open site; the close-hour gate has its own test
// (occupancy_report_by_mode_test).
enum class Openness { Open, Closed, Unknown };
Openness openness() { return Openness::Open; }
}  // namespace Clock

namespace DailyBoundary {
struct Result {
  bool due;
  time_t boundary;
  uint8_t close;
};
Result check(time_t) { return {false, 0, 0}; }
}  // namespace DailyBoundary

namespace SystemConfig {
enum ConnectionMode { CONNECTED = 0, DISCONNECTED_KEEP_ALIVE = 2, INTERMITTENT_KEEP_ALIVE = 3 };
uint8_t connectionMode = INTERMITTENT_KEEP_ALIVE;
uint8_t get_configuredConnectionMode() { return connectionMode; }
time_t lastReport = 0;
time_t get_lastReport() { return lastReport; }
namespace SensorSettings {
uint32_t sensorSetting1 = 0;
uint32_t get_sensorSetting1() { return sensorSetting1; }
}  // namespace SensorSettings
}  // namespace SystemConfig

// This test never sets lowBatteryMode, so the mode in use equals the configured one.
struct PowerManager {
  static PowerManager &instance() {
    static PowerManager pm;
    return pm;
  }
  uint8_t effectiveConnectionMode() const { return SystemConfig::get_configuredConnectionMode(); }
};

namespace Config {
uint32_t occupancyDebounceMsForRuntime() {  // as Config.cpp: setting1, or the shipped 5 minutes when zero
  return SystemConfig::SensorSettings::sensorSetting1 != 0 ? SystemConfig::SensorSettings::sensorSetting1 : 300000UL;
}
}  // namespace Config

struct SessionState {
  time_t occupancySessionBootAnchor = 0;
  bool occupancyChangeTriggered = false;
  uint32_t occupancyStartMs = 0;
  bool pieceUntrusted = false;
};
SessionState session;

// updateOccupancyState()'s collaborators.
enum State { IDLE_STATE, REPORTING_STATE, SLEEPING_STATE };
State state = IDLE_STATE;
int transitionCount = 0;
void transitionTo(State next, const char *reason) {
  (void)reason;
  state = next;
  ++transitionCount;
}
bool ledOn = false;
void signalLED(bool on) { ledOn = on; }
int unoccupiedEvents = 0;
uint32_t lastLoggedSessionSeconds = 0;
void logUnoccupiedEvent(const char *why, uint32_t sessionSeconds, uint32_t totalSeconds, bool reportNow) {
  (void)why;
  (void)totalSeconds;
  (void)reportNow;
  ++unoccupiedEvents;
  lastLoggedSessionSeconds = sessionSeconds;
}
CPP

  echo ""
  echo "// ===== Extracted verbatim from src/state/State_Common.h ====="
  extract_braced_block "$common_src" "inline bool reportsOccupancyChangesNow() {"
  echo ""
  extract_braced_block "$common_src" "inline bool occupancyIgnoredWhenClosed() {"
  echo ""
  extract_braced_block "$common_src" "struct OccupancyCloseResult {"
  echo ""
  extract_braced_block "$common_src" "inline uint32_t occupancyDebounceMs() {"
  echo ""
  extract_braced_block "$common_src" "inline uint32_t debounceRemainingMs() {"
  echo ""
  extract_braced_block "$common_src" \
    "inline OccupancyCloseResult closeOccupancySessionSafely(const char *path, time_t closeAt = Time.now()) {"

  echo ""
  echo "// ===== Extracted verbatim from src/state/State_Modes.cpp ====="
  extract_braced_block "$modes_src" "void updateOccupancyState() {"

  cat <<'CPP'

// ----- Test driver ------------------------------------------------------------

const uint32_t kDebounceMs = 300000UL;   // Config::occupancyDebounceMsForRuntime()
const time_t kDebounceSec = 300;

// A device that has been occupied since `startEpoch` and has just rebooted:
// setup() cleared lastOccupancyEvent and captured the cross-boot anchor.
void bootMidSession(time_t startEpoch, time_t bootEpoch, unsigned long sinceBootMs, time_t lastReport) {
  Log.lines.clear();
  CurrentReadings::occupied = true;
  CurrentReadings::occupancyStartTime = startEpoch;
  CurrentReadings::totalOccupiedSeconds = 0;
  CurrentReadings::lastOccupancyEvent = 0;        // setup()'s clear (B1)
  SystemConfig::lastReport = lastReport;
  SystemConfig::SensorSettings::sensorSetting1 = 0;
  RecoveryState::alertCode = 0;
  Clock::trusted = true;
  session.occupancySessionBootAnchor = std::max(startEpoch, lastReport);  // setup()'s anchor (B3)
  session.pieceUntrusted = false;  // WO-2026-11-03-006: B2/B3 below model a piece that opened trusted; the untrusted piece is untrusted_piece_c2_test.sh
  session.occupancyStartMs = 0;
  session.occupancyChangeTriggered = false;
  state = IDLE_STATE;
  transitionCount = 0;
  unoccupiedEvents = 0;
  g_millis = sinceBootMs;
  g_now = bootEpoch + (time_t)(sinceBootMs / 1000UL);
}

// --- 1. The debounce period is the one the debounce checks use.
void testDebounceSourceIsShared() {
  SystemConfig::SensorSettings::sensorSetting1 = 0;
  assert(occupancyDebounceMs() == kDebounceMs);
  SystemConfig::SensorSettings::sensorSetting1 = 90000UL;
  assert(occupancyDebounceMs() == 90000UL);
  SystemConfig::SensorSettings::sensorSetting1 = 0;
}

// --- 2. B3: a mid-session restart credits up to the moment this boot started,
//        when that is earlier than anchor + debounce. The old code credited
//        through to the close time, counting the power-off as occupancy.
void testRestartCreditsToBootTimeWhenEarlierThanTheCap() {
  // Occupied since 1000. The device restarted at 1100 (100 s of real session)
```

</details>


---

<sub>22s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy\_session\_restart\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_session_restart_test.sh (lines 315-620)`

<details>
<summary>235 lines</summary>

```
  // Occupied since 1000. The device restarted at 1100 (100 s of real session)
  // and the first trusted close happens 50 s into the new boot.
  bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/1100, /*sinceBootMs=*/50000, /*lastReport=*/0);
  // anchor = max(1000, 0) = 1000, anchor + debounce = 1300; bootEpoch = 1100.
  const OccupancyCloseResult r = closeOccupancySessionSafely("test");
  assert(r.valid);
  assert(!r.stillOpen);
  assert(r.sessionSeconds == 100);        // 1000 -> 1100, the boot moment
  assert(r.totalSeconds == 100);
  assert(!CurrentReadings::occupied);     // a trusted close really closes
  assert(CurrentReadings::occupancyStartTime == 0);
  assert(Log.count("OccAnom") == 0);
  // The flag is one-shot: a later session in the same boot is not capped.
  assert(session.occupancySessionBootAnchor == 0);
}

// --- 3. B3: the cap bites when the device was off for longer than a debounce.
void testRestartIsCappedAtAnchorPlusOneDebounce() {
  // Occupied since 1000, the device was off for a while and booted at 2000.
  bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/2000, /*sinceBootMs=*/50000, /*lastReport=*/0);
  const OccupancyCloseResult r = closeOccupancySessionSafely("test");
  assert(r.valid);
  assert(r.sessionSeconds == (uint32_t)kDebounceSec);   // 1000 -> 1300
  assert(Log.count("OccAnom") == 0);
}

// --- 4. B-anchor: lastReport later than the session start moves the anchor,
//        because a report proves the session was still open at that moment.
void testLastReportMovesTheAnchor() {
  bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/9000, /*sinceBootMs=*/50000, /*lastReport=*/5000);
  // anchor = max(1000, 5000) = 5000, so the credit runs 1000 -> 5300.
  const OccupancyCloseResult r = closeOccupancySessionSafely("test");
  assert(r.valid);
  assert(r.sessionSeconds == (uint32_t)(5000 + kDebounceSec - 1000));
  assert(r.sessionSeconds == 4300);

  // A lastReport EARLIER than the start must not move the anchor backwards.
  bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/9000, /*sinceBootMs=*/50000, /*lastReport=*/400);
  const OccupancyCloseResult r2 = closeOccupancySessionSafely("test");
  assert(r2.valid);
  assert(r2.sessionSeconds == (uint32_t)kDebounceSec);  // anchor stayed at 1000
}

// --- 5. B3 acceptance: a long power-off over-credits by at most one debounce,
//        however long the device was off.
void testLongPowerOffOverCreditsAtMostOneDebounce() {
  for (const time_t offSeconds : {(time_t)600, (time_t)3600, (time_t)36000, (time_t)864000}) {
    const time_t start = 1000;
    const time_t lastKnownOpen = start;                 // the anchor
    bootMidSession(start, /*bootEpoch=*/start + offSeconds, /*sinceBootMs=*/50000, /*lastReport=*/0);
    const OccupancyCloseResult r = closeOccupancySessionSafely("test");
    assert(r.valid);
    const time_t creditedThrough = start + (time_t)r.sessionSeconds;
    const time_t overCredit = creditedThrough - lastKnownOpen;
    assert(overCredit <= kDebounceSec);
  }
  // Ten hours off: exactly one debounce of over-credit, not ten hours of it.
  bootMidSession(1000, /*bootEpoch=*/1000 + 36000, /*sinceBootMs=*/50000, /*lastReport=*/0);
  const OccupancyCloseResult r = closeOccupancySessionSafely("test");
  assert(r.sessionSeconds == (uint32_t)kDebounceSec);
}

// --- 6. The cap applies to the FIRST trusted close only. A session that
//        started cleanly in this boot is credited in full.
void testNormalCloseIsNotCapped() {
  bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/1000, /*sinceBootMs=*/50000, /*lastReport=*/0);
  session.occupancySessionBootAnchor = 0;               // no session was open at boot
  CurrentReadings::occupancyStartTime = 1000;
  g_now = 1000 + 3600;                                  // a one-hour session
  const OccupancyCloseResult r = closeOccupancySessionSafely("test");
  assert(r.valid);
  assert(r.sessionSeconds == 3600);                     // the whole hour, uncapped
}

// --- 7. B2 (a piece that opened trusted and then loses trust): an untrusted clock keeps the session open, credits nothing, and
//        re-arms the debounce. The old code cleared the session instead.
void testUntrustedClockKeepsTheSessionOpen() {
  bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/1100, /*sinceBootMs=*/50000, /*lastReport=*/0);
  CurrentReadings::totalOccupiedSeconds = 777;
  Clock::trusted = false;

  const OccupancyCloseResult r = closeOccupancySessionSafely("idle");
  assert(!r.valid);
  assert(r.stillOpen);
  assert(r.sessionSeconds == 0);
  assert(CurrentReadings::occupied);                              // still open
  assert(CurrentReadings::occupancyStartTime == 1000);            // start preserved
  assert(CurrentReadings::totalOccupiedSeconds == 777);           // nothing credited
  assert(CurrentReadings::lastOccupancyEvent == (uint32_t)g_millis);  // debounce re-armed
  assert(Log.count("OccAnom") == 0);                              // not an anomaly
  // The cross-boot flag survives, so the credit still happens at the first
  // close that IS trusted.
  assert(session.occupancySessionBootAnchor != 0);

  Clock::trusted = true;
  g_millis += kDebounceMs;
  g_now += (time_t)kDebounceSec;
  const OccupancyCloseResult r2 = closeOccupancySessionSafely("idle");
  assert(r2.valid);
  assert(!r2.stillOpen);
  assert(!CurrentReadings::occupied);
  assert(r2.sessionSeconds == 100);   // still capped at the boot moment, 1000 -> 1100
}

// --- 8. B2: no report storm and no repeated unoccupied transition while the
//        clock is untrusted. This drives the REAL updateOccupancyState().
void testUntrustedClockCausesNoReportStorm() {
  bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/1100, /*sinceBootMs=*/1000, /*lastReport=*/0);
  Clock::trusted = false;
  SystemConfig::connectionMode = SystemConfig::INTERMITTENT_KEEP_ALIVE;

  // B1: lastOccupancyEvent is 0 after the boot clear, so the first pass
  // re-arms it from THIS boot's millis() rather than expiring immediately on
  // the previous boot's value.
  updateOccupancyState();
  assert(CurrentReadings::lastOccupancyEvent == 1000);
  assert(transitionCount == 0);
  assert(CurrentReadings::occupied);

  // Run for an hour of simulated time, a loop pass every 10 s.
  for (int i = 0; i < 360; ++i) {
    g_millis += 10000;
    g_now += 10;
    updateOccupancyState();
  }
  assert(CurrentReadings::occupied);          // never thrown away
  assert(transitionCount == 0);               // no REPORTING_STATE storm
  assert(unoccupiedEvents == 0);              // no unoccupied transition signalled
  assert(Log.count("OccAnom") == 0);          // no OccAnom storm
  assert(CurrentReadings::totalOccupiedSeconds == 0);

  // Each attempt re-armed the debounce, so attempts are one debounce apart,
  // not once per loop pass.
  assert(CurrentReadings::lastOccupancyEvent > kDebounceMs);

  // Once the clock is trusted, the very next expiry closes and reports.
  Clock::trusted = true;
  g_millis += kDebounceMs + 1;
  g_now += (time_t)kDebounceSec + 1;
  updateOccupancyState();
  assert(!CurrentReadings::occupied);
  assert(unoccupiedEvents == 1);
  assert(transitionCount == 1);
  assert(state == REPORTING_STATE);
  assert(session.occupancyChangeTriggered);
  // 1000 -> the boot moment (1100), the capped credit. bootEpoch is recomputed
  // at close time as Time.now() - millis()/1000, so the integer-second floor
  // can land one second either side.
  assert(lastLoggedSessionSeconds >= 100 && lastLoggedSessionSeconds <= 101);
}

// --- 9. The pre-existing safety checks are untouched: a zero or future start
//        is still an anomaly, and is still cleared.
void testExistingAnomalyHandlingIsUnchanged() {
  bootMidSession(/*startEpoch=*/0, /*bootEpoch=*/1100, /*sinceBootMs=*/50000, /*lastReport=*/0);
  session.occupancySessionBootAnchor = 0;
  const OccupancyCloseResult zeroStart = closeOccupancySessionSafely("zero");
  assert(!zeroStart.valid);
  assert(!zeroStart.stillOpen);
  assert(!CurrentReadings::occupied);
  assert(Log.count("OccAnom") == 1);

  bootMidSession(/*startEpoch=*/0, /*bootEpoch=*/1100, /*sinceBootMs=*/50000, /*lastReport=*/0);
  session.occupancySessionBootAnchor = 0;
  CurrentReadings::occupancyStartTime = g_now + 600;   // well in the future
  const OccupancyCloseResult future = closeOccupancySessionSafely("future");
  assert(!future.valid);
  assert(!future.stillOpen);
  assert(!CurrentReadings::occupied);
  assert(Log.count("OccAnom") == 1);

  // A session longer than a day is still rejected.
  bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/1000, /*sinceBootMs=*/50000, /*lastReport=*/0);
  session.occupancySessionBootAnchor = 0;
  g_now = 1000 + 90000;
  const OccupancyCloseResult tooLong = closeOccupancySessionSafely("long");
  assert(!tooLong.valid);
  assert(!CurrentReadings::occupied);
  assert(Log.count("OccAnom") == 1);
}

// --- 10. A boundary-aware close (the daily cleanup) still honours its
//         explicit closeAt, and is capped the same way when it is the first
//         trusted close after a restart.
void testExplicitCloseAtStillWins() {
  bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/1100, /*sinceBootMs=*/50000, /*lastReport=*/0);
  session.occupancySessionBootAnchor = 0;
  const OccupancyCloseResult r = closeOccupancySessionSafely("daily-cleanup", 1050);
  assert(r.valid);
  assert(r.sessionSeconds == 50);

  // With the cross-boot flag set, a boundary later than the cap is capped.
  bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/2000, /*sinceBootMs=*/50000, /*lastReport=*/0);
  const OccupancyCloseResult capped = closeOccupancySessionSafely("daily-cleanup", 2040);
  assert(capped.valid);
  assert(capped.sessionSeconds == (uint32_t)kDebounceSec);

  // ... and a boundary EARLIER than the cap still wins, because the cap is a
  // ceiling, not a target.
  bootMidSession(/*startEpoch=*/1000, /*bootEpoch=*/2000, /*sinceBootMs=*/50000, /*lastReport=*/0);
  const OccupancyCloseResult early = closeOccupancySessionSafely("daily-cleanup", 1100);
  assert(early.valid);
  assert(early.sessionSeconds == 100);
}

// --- 11. Stage 7 regression: a report is sent after the restart but before
//         the clock is trusted. That report advances lastReport; the credit
//         must still be capped at the BOOT-TIME anchor plus one debounce.
//         Codex's reproduction: 300 s debounce, session from 1000, last report
//         and power-off at 5000, ten hours off, boot at 41000.
void testReportAfterRestartBeforeTrustDoesNotMoveTheCap() {
  const time_t start = 1000;
  const time_t lastKnownOpen = 5000;   // the last report before the power-off
  bootMidSession(start, /*bootEpoch=*/lastKnownOpen + 36000, /*sinceBootMs=*/10000, /*lastReport=*/lastKnownOpen);

  // Untrusted: a close attempt keeps the session open and credits nothing.
  Clock::trusted = false;
  const OccupancyCloseResult untrusted = closeOccupancySessionSafely("idle");
  assert(untrusted.stillOpen);
  assert(CurrentReadings::totalOccupiedSeconds == 0);

  // A scheduled report goes out after the boot, still untrusted.
  g_millis += 40000;
  g_now += 40;
  SystemConfig::lastReport = g_now;    // 41050, the State_Report.cpp lastReport write

  // The clock becomes trusted and the session closes.
  Clock::trusted = true;
  g_millis += kDebounceMs;
  g_now += (time_t)kDebounceSec;
  const OccupancyCloseResult r = closeOccupancySessionSafely("idle");
  assert(r.valid);
  assert(r.sessionSeconds == 4300);    // 1000 -> 5000 + 300, not 1000 -> 41000
  const time_t overCredit = start + (time_t)r.sessionSeconds - lastKnownOpen;
  assert(overCredit <= kDebounceSec);
}

int main() {
  testDebounceSourceIsShared();
  testRestartCreditsToBootTimeWhenEarlierThanTheCap();
  testRestartIsCappedAtAnchorPlusOneDebounce();
  testLastReportMovesTheAnchor();
  testLongPowerOffOverCreditsAtMostOneDebounce();
  testNormalCloseIsNotCapped();
  testUntrustedClockKeepsTheSessionOpen();
  testUntrustedClockCausesNoReportStorm();
  testExistingAnomalyHandlingIsUnchanged();
  testExplicitCloseAtStillWins();
  testReportAfterRestartBeforeTrustDoesNotMoveTheCap();

  std::cout << "Occupancy session restart test passed "
               "(mid-session restart credited and capped, untrusted clock keeps the session open)\n";
  return 0;
}
CPP
} > "$generated"

clang++ -std=c++17 -Wall -Wextra -pedantic \
  "$generated" \
  -o "$binary"

"$binary"
```

</details>


---

<sub>22s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted\_piece\_c2\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted_piece_c2_test.sh (lines 64-170)`

<details>
<summary>106 lines</summary>

```
# --- behavioural driver --------------------------------------------------------
build_and_run() {  # $1 = State_Common.h $2 = State_Modes.cpp
  local out="$work/driver.cpp"
  {
    cat <<'CPP'
#include <algorithm>
#include <cassert>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>
static unsigned long g_millis = 0;
unsigned long millis() { return g_millis; }
static time_t g_now = 0;
struct FakeTime { time_t now() const { return g_now; } };
FakeTime Time;
struct FakeLog {
  std::vector<std::string> lines;
  void add(const char *fmt, va_list ap) { char b[256]; vsnprintf(b, sizeof(b), fmt, ap); lines.push_back(b); }
  void warn(const char *fmt, ...) { va_list ap; va_start(ap, fmt); add(fmt, ap); va_end(ap); }
  void info(const char *fmt, ...) { va_list ap; va_start(ap, fmt); add(fmt, ap); va_end(ap); }
  int count(const char *n) const { int c = 0; for (auto &l : lines) if (l.find(n) != std::string::npos) ++c; return c; }
};
FakeLog Log;
namespace CurrentReadings {
bool occupied = false; time_t occupancyStartTime = 0; uint32_t total = 0; uint32_t lastEvt = 0;
bool get_occupied() { return occupied; }
void set_occupied(bool v) { occupied = v; }
time_t get_occupancyStartTime() { return occupancyStartTime; }
void set_occupancyStartTime(time_t v) { occupancyStartTime = v; }
uint32_t get_totalOccupiedSeconds() { return total; }
void set_totalOccupiedSeconds(uint32_t v) { total = v; }
uint32_t get_lastOccupancyEvent() { return lastEvt; }
void set_lastOccupancyEvent(uint32_t v) { lastEvt = v; }
}
namespace RecoveryState { int8_t get_alertCode() { return 0; } }
namespace Clock {
bool trusted = false;
bool isTrusted() { return trusted; }
enum class Openness { Open, Closed, Unknown };
Openness open = Openness::Unknown;
Openness openness() { return open; }
}
namespace DailyBoundary {
struct Result { bool due; time_t boundary; uint8_t close; };
time_t boundary = 0;
Result check(time_t) { return {false, boundary, 0}; }
}
namespace SystemConfig {
enum ConnectionMode { CONNECTED = 0, DISCONNECTED_KEEP_ALIVE = 2, INTERMITTENT_KEEP_ALIVE = 3 };
uint8_t connectionMode = INTERMITTENT_KEEP_ALIVE;
uint8_t get_configuredConnectionMode() { return connectionMode; }
namespace SensorSettings { uint32_t set1 = 300000; uint32_t get_sensorSetting1() { return set1; } }
}
struct PowerManager {
  static PowerManager &instance() { static PowerManager pm; return pm; }
  uint8_t effectiveConnectionMode() const { return SystemConfig::get_configuredConnectionMode(); }
};
namespace Config { uint32_t occupancyDebounceMsForRuntime() { return SystemConfig::SensorSettings::set1 != 0 ? SystemConfig::SensorSettings::set1 : 300000UL; } }
struct SessionState {
  time_t occupancySessionBootAnchor = 0;
  bool occupancyChangeTriggered = false;
  uint32_t occupancyStartMs = 0;
  bool pieceUntrusted = false;
};
SessionState session;
enum State { IDLE_STATE, REPORTING_STATE };
State state = IDLE_STATE;
int reports = 0;
void transitionTo(State next, const char *) { state = next; ++reports; }
void signalLED(bool) {}
int unoccupied = 0;
void logUnoccupiedEvent(const char *, uint32_t, uint32_t, bool) { ++unoccupied; }
CPP
    extract_braced_block "$1" "inline bool reportsOccupancyChangesNow() {"
    extract_braced_block "$1" "inline bool occupancyIgnoredWhenClosed() {"
    extract_braced_block "$1" "struct OccupancyCloseResult {"
    extract_braced_block "$1" "inline uint32_t occupancyDebounceMs() {"
    extract_braced_block "$1" "inline uint32_t debounceRemainingMs() {"
    extract_braced_block "$1" "inline OccupancyCloseResult closeOccupancySessionSafely(const char *path, time_t closeAt = Time.now()) {"
    extract_braced_block "$2" "void updateOccupancyState() {"
    cat <<'CPP'

// The two piece-open sites, as the (text-checked) source writes them.
void pir() {
  if (!CurrentReadings::occupied) {
    CurrentReadings::occupied = true;
    CurrentReadings::occupancyStartTime = g_now;
    session.occupancyStartMs = millis();
    session.pieceUntrusted = !Clock::isTrusted();
  }
  CurrentReadings::lastEvt = millis();
}
// The close==24 boundary reopen in State_Report.cpp (text-checked): a trusted piece.
void boundaryReopen() {
  CurrentReadings::set_occupied(true);
  CurrentReadings::set_occupancyStartTime(g_now);
  session.occupancyStartMs = millis(); session.pieceUntrusted = !Clock::isTrusted();
}
// One loop pass per second of real time; epoch and millis() advance together.
void run(long seconds) { for (long i = 0; i < seconds; ++i) { g_now += 1; g_millis += 1000; updateOccupancyState(); state = IDLE_STATE; } }
void reset() {  // a reboot with a persisted open session: setup() clears lastEvt, millis() restarts
  g_millis = 0; CurrentReadings::lastEvt = 0;
```

</details>


---

<sub>22s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted\_piece\_c2\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted_piece_c2_test.sh (lines 170-365)`

<details>
<summary>182 lines</summary>

```
  g_millis = 0; CurrentReadings::lastEvt = 0;
  session = SessionState();
  session.pieceUntrusted = CurrentReadings::occupied && !Clock::isTrusted();
}
void world(uint32_t set1) {
  Log.lines.clear(); CurrentReadings::occupied = false; CurrentReadings::occupancyStartTime = 0; CurrentReadings::total = 0;
  CurrentReadings::lastEvt = 0; session = SessionState(); Clock::trusted = false; Clock::open = Clock::Openness::Unknown;
  DailyBoundary::boundary = 0; SystemConfig::SensorSettings::set1 = set1; g_millis = 7000000; g_now = 1792000000;
  state = IDLE_STATE; reports = 0; unoccupied = 0;
}
// A pulsed session: PIR every 30 s for `pulses` pulses, then the debounce runs out.
void session_of(int pulses) { for (int i = 0; i < pulses; ++i) { pir(); run(30); } }

// Dev-09 timeline: a session every 20 min; ten PIR pulses 30 s apart (270 s) then a 300 s debounce = 570 s.
void gap(long total, long used) { run(total - used); }

void testControlCreditsEachPieceItsOwnOnTime() {
  world(300000);
  for (int k = 0; k < 10; ++k) {
    session_of(10);
    gap(1200, 300);
    assert(!CurrentReadings::occupied);
    assert(CurrentReadings::total == (uint32_t)(570 * (k + 1)));
  }
  assert(unoccupied == 10 && reports == 10);            // every close raises the occupancy-change report
  assert(Log.count("Occ: untrusted piece credit=570") == 10);
}

// The reset at 10:40:55 (334 s into the first session): the straddler credits its post-boot part only.
void testRebootStraddlerCreditsPostBootOnly() {
  world(300000);
  session_of(10);                                        // pulses to 270 s, then 30 s more
  // reboot 300 s into the piece (persisted open, untrusted clock): millis() restarts
  reset();
  run(1000);
  assert(!CurrentReadings::occupied);
  // no PIR after the reboot: the debounce re-arms at the first loop pass (1 s) and runs 300 s => 301 s, not 570 s
  assert(CurrentReadings::total == 301);
  assert(Log.count("Occ: untrusted piece credit=301") == 1);

  // The 236 s case (only with a 60 s debounce, not the 300 s Dev-14 setting): 60 s debounce, PIR pulses continue 176 s after the reboot.
  world(60000);
  for (int i = 0; i < 11; ++i) { pir(); run(30); }       // 0..330 s, session open
  reset();
  for (int i = 0; i < 6; ++i) { run(i == 0 ? 26 : 30); pir(); }   // post-boot PIRs at 26..176 s
  run(1000);
  assert(CurrentReadings::total == 236);                 // 176 + 60; 536 would be a one-debounce fallback
}

void testDev09Replay() {
  // Control: ten pieces close by 14:00 (the eleventh opens at 13:55:21), each its own 570 s.
  world(300000);
  for (int k = 0; k < 10; ++k) { session_of(10); gap(1200, 300); }
  assert(CurrentReadings::total == 5700);                 // pre-boundary checkpoint (14:00): 95.0 min; v45 credited 205 min
  {  // the eleventh piece (opened 13:55:21) at the close report after trust returns past the boundary: full 570 s
    session_of(10);
    Clock::trusted = true; Clock::open = Clock::Openness::Closed; DailyBoundary::boundary = g_now - 9;
    const OccupancyCloseResult r = closeOccupancySessionSafely("daily-cleanup", DailyBoundary::boundary);
    assert(r.valid && r.sessionSeconds == 570);
    assert(CurrentReadings::total == 6270);               // 104.5 min (payload 104)
    Clock::open = Clock::Openness::Unknown;
  }
  // Fault pass: reset 334 s into the first piece (after its last pulse at 270 s); the other nine are whole.
  world(300000);
  session_of(10);                                         // 300 s: pulses to 270 s, piece open
  run(34);                                                // 334 s: the reset
  reset();
  gap(1200 - 334, 0);                                     // no PIR after the reboot: the straddler closes post-boot
  for (int k = 1; k < 10; ++k) { session_of(10); gap(1200, 300); }
  assert(CurrentReadings::total == 301 + 9 * 570);        // pre-boundary: 5,431 s = 90.5 min, never the 205 of the merged span
  assert(Log.count("Occ: untrusted piece credit=301") == 1);
  assert(unoccupied == 10);
  session_of(10);                                         // the eleventh piece, closed at the report after the boundary
  Clock::trusted = true; Clock::open = Clock::Openness::Closed; DailyBoundary::boundary = g_now - 9;
  assert(closeOccupancySessionSafely("daily-cleanup", DailyBoundary::boundary).sessionSeconds == 570);
  assert(CurrentReadings::total == 6001);                 // 100.0 min (payload 100)
  Clock::open = Clock::Openness::Unknown;
}

// Trust returns while the piece is open: the wall clock jumps, the credit stays on millis().
void testPieceOpenedUntrustedKeepsMillisWhenTrustReturns() {
  world(300000);
  pir(); run(60); pir();
  Clock::trusted = true; g_now += 36000;                 // the sync step
  run(1000);
  assert(!CurrentReadings::occupied);
  assert(CurrentReadings::total == 360);                 // 60 + 300, not 36360
  assert(session.pieceUntrusted == false);
  // ... and the next piece, opened trusted, is a wall piece: the same code credits its wall span.
  pir(); run(60); pir(); g_now += 100; run(1000);
  assert(CurrentReadings::total == 360 + 460);
}

// A piece opened trusted is unchanged: it credits the wall span (a wall step shows through).
void testTrustedPieceUnchanged() {
  world(300000);
  Clock::trusted = true;
  pir(); run(60); pir(); g_now += 100; run(1000);
  assert(!CurrentReadings::occupied);
  assert(CurrentReadings::total == 460);                 // wall: 60 + 100 + 300; millis would say 360
  assert(Log.count("untrusted piece") == 0);
}

// Close clears both piece fields; the boundary reopen (a trusted piece) and a fresh open set them.
void testClosedPieceClearsFieldsAndReopenSetsThem() {
  world(300000);
  pir(); run(400);
  assert(!CurrentReadings::occupied && !session.pieceUntrusted && session.occupancyStartMs == 0);
  Clock::trusted = true; g_millis += 12345;
  boundaryReopen();
  assert(CurrentReadings::occupied && !session.pieceUntrusted && session.occupancyStartMs == g_millis);
  CurrentReadings::lastEvt = g_millis;
  run(400);                                              // trusted: credits the wall span 0..300 + 100 elapsed
  assert(!CurrentReadings::occupied && CurrentReadings::total == 300 + 300);
  assert(Log.count("untrusted piece credit") == 1);      // only the first, untrusted piece used millis
}

// Wall-start checks belong to the trusted wall path only (a piece is wholly on millis()).
void testPieceIgnoresWallStartChecks() {
  world(300000);
  pir(); run(60); pir();
  Clock::trusted = true; g_now -= 36000;                 // ten-hour backward correction
  run(1000);
  assert(!CurrentReadings::occupied && CurrentReadings::total == 360);
  world(300000);
  pir(); run(60); pir();
  CurrentReadings::occupancyStartTime = 0;               // zero wall start
  Clock::trusted = true;
  run(1000);
  assert(!CurrentReadings::occupied && CurrentReadings::total == 360);
  // A trusted piece with a backward step is still discarded; so is a trusted zero start.
  world(300000);
  Clock::trusted = true;
  pir(); run(60); pir(); g_now -= 36000; run(1000);
  assert(!CurrentReadings::occupied && CurrentReadings::total == 0 && Log.count("OccAnom") == 1);
  world(300000);
  Clock::trusted = true;
  pir(); CurrentReadings::occupancyStartTime = 0; run(1000);
  assert(!CurrentReadings::occupied && CurrentReadings::total == 0 && Log.count("OccAnom") == 1);
}

// A fresh piece after each close: its start is its own (millis and flag are not carried over).
void testNextPieceStartsClean() {
  world(300000);
  pir(); const uint32_t before = session.occupancyStartMs; run(400);
  assert(!CurrentReadings::occupied && CurrentReadings::total == 300);
  run(5000);
  pir();
  assert(session.occupancyStartMs > before + 5000000UL);
  run(400);
  assert(CurrentReadings::total == 600);                 // not 300 + 5300
}

// A mode that does not report on occupancy changes still credits, without a REPORTING transition.
void testNoReportInQuietModes() {
  world(300000);
  SystemConfig::connectionMode = SystemConfig::DISCONNECTED_KEEP_ALIVE;
  pir(); run(400);
  assert(CurrentReadings::total == 300 && reports == 0 && unoccupied == 1);
  SystemConfig::connectionMode = SystemConfig::INTERMITTENT_KEEP_ALIVE;
}

// Trust returned mid-piece and the day's boundary is due: the explicit-closeAt close still credits on-time.
void testBoundaryCloseOfAnUntrustedPiece() {
  world(300000);
  pir(); run(100);
  Clock::trusted = true; Clock::open = Clock::Openness::Closed; DailyBoundary::boundary = g_now - 50;
  const OccupancyCloseResult r = closeOccupancySessionSafely("daily-cleanup", DailyBoundary::boundary);
  assert(r.valid && !r.stillOpen && !CurrentReadings::occupied);
  assert(r.sessionSeconds == 300);                       // measured (last PIR to expiry), not the wall span
  Clock::open = Clock::Openness::Unknown;
}

int main() {
  testDev09Replay();
  testControlCreditsEachPieceItsOwnOnTime();
  testRebootStraddlerCreditsPostBootOnly();
  testPieceOpenedUntrustedKeepsMillisWhenTrustReturns();
  testTrustedPieceUnchanged();
  testClosedPieceClearsFieldsAndReopenSetsThem();
  testPieceIgnoresWallStartChecks();
  testNextPieceStartsClean();
  testNoReportInQuietModes();
  testBoundaryCloseOfAnUntrustedPiece();
  std::cout << "driver ok\n";
  return 0;
}
CPP
  } > "$out"
  clang++ -std=c++17 -w -o "$work/driver" "$out" && "$work/driver"
}
build_and_run "$src/state/State_Common.h" "$src/state/State_Modes.cpp"
print "driver and structure ok"

# --- mutations: each must fail the driver or the structural checks ------------
mutate() {  # name file old new
```

</details>


---

<sub>22s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy\_report\_by\_mode\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.sh (lines 120-190)`

<details>
<summary>59 lines</summary>

```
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
```

</details>


---

<sub>22s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy\_report\_by\_mode\_test.cpp.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp (lines 1-180)`

<details>
<summary>161 lines</summary>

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

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

namespace StorageHelperRK {
std::vector<FlushRecord> flushCalls;
std::vector<size_t> validateSizes;
int initializeCalls = 0;
}  // namespace StorageHelperRK

bool publishDiagnosticSafe(const char *, const char *, PublishFlags) { return true; }
bool isClockTrusted() { return true; }
namespace Clock {
enum class Openness { Open, Closed, Unknown };
bool trusted = true;
Openness opennessValue = Openness::Open;
bool isTimeValid() { return true; }
bool isTrusted() { return trusted; }
Openness openness() { return opennessValue; }
}  // namespace Clock

// WO-2026-10-29-002: the last close boundary, as DailyBoundary::check() reports it.
namespace DailyBoundary {
struct Result {
  bool due;
  time_t boundary;
  uint8_t close;
};
time_t boundaryValue = 0;
Result check(time_t) { return {false, boundaryValue, 0}; }
}  // namespace DailyBoundary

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
  time_t occupancySessionBootAnchor = 0;
  bool occupancyChangeTriggered = false;
  bool serviceRequestTriggered = false;
  bool suppressAlert40ThisSession = false;
  bool awaitingWebhookResponse = false;
  uint32_t occupancyStartMs = 0;
  bool pieceUntrusted = false;
  uint8_t modemConnectTimeoutCount = 0;  // no failed connect in these scenarios: the decision never holds
  uint32_t lastConnectFailMs = 0;
};
SessionState session;

enum State { IDLE_STATE, REPORTING_STATE, SLEEPING_STATE, CONNECTING_STATE, ERROR_STATE };
State state = IDLE_STATE;
State oldState = IDLE_STATE;
std::vector<std::string> reasons;
void transitionTo(State next, const char *reason) {
  state = next;
  reasons.push_back(reason);
}

bool ledOn = false;
uint32_t ledRemainingSec = 0;
void signalLED(bool on, uint32_t ms = 0) {
  ledOn = on;
  ledRemainingSec = (on && ms) ? ms : 0;  // a timed LED has time remaining, as the real one does
}
void signalLEDUpdate() {}
bool signalLEDStatus() { return ledOn; }
uint32_t signalLEDTimeRemaining() { return ledRemainingSec; }
void setLoopStage(int) {}
void publishStateTransition() {}
void setAppBreadcrumb(int) {}
const int LOOP_STAGE_IDLE_PROCESSING = 5;

bool &sensorEvent = SensorManager::sensorLoopEvent;

void logOccupiedEvent(const char *, uint32_t, bool, bool = false) {}
void logUnoccupiedEvent(const char *, uint32_t, uint32_t, bool) {}

// What processSleepWakeEvent() collaborates with beyond the above.
struct {
  explicit operator bool() const { return false; }
  bool isConnected() const { return false; }
  void printf(const char *, ...) const {}
} Serial;
struct {
  void markProgress(const char *) const {}
} thrashGuard;

#include "extracted_predicate.inc"
#include "extracted_gate.inc"
#include "extracted_close_1.inc"
#include "extracted_close_2.inc"
#include "extracted_close_3.inc"
#include "extracted_modes_update.inc"
#include "extracted_modes_handle.inc"
#include "extracted_modes_wake_event.inc"

void idleHead() {
#include "extracted_idle_head.inc"
}

// ----- Sleep: the real order of handleSleepingState() --------------------------
enum WakeKind { WAKE_TIMER, WAKE_PIR, WAKE_OTHER };
WakeKind wakeKind = WAKE_TIMER;
bool reportDue = false;
bool reportDueThisInterval() { return reportDue; }
bool disconnectRequested = false;
namespace SleepTeardown { bool disconnectRequested() { return ::disconnectRequested; } }
bool teardownWanted = false;
bool sleepReached = false;
bool wakeFellThrough = false;

// model: the teardown request/wait. The real code requests the disconnect and
// returns; on a later pass it completes the teardown and resets the flag
// before it sleeps.
bool modelTeardown() {
```

</details>


---

<sub>22s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/.gitignore.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/.gitignore`

<details>
<summary>40 lines</summary>

```
# macOS
.DS_Store

# VS Code
.vscode/

# Particle / build outputs
*.bin
release/artifacts/*.bin
firmware*.bin
boron_firmware_*.bin
p2_firmware_*.bin

# Local build artifacts
/target/

# Visible scratch dir for temporary host-test build artifacts (must stay
# visible - no leading dot - per AI_DEVELOPMENT_WORKFLOW.md's "Temporary
# build and test artifacts" rule)
/build-tmp/

# Doxygen / docs output
/docs/xml/

# Temporary / backup files
*~
*.swp
*.swo

# LOC reports
loc-*.tsv
loc-by-file.preview.txt

# Local validation artifacts
/build_output.txt
/compile*.log
/compile*.txt
/proof_*.log
/failsafe_test_build.log
/doxygen_v11.log

# Local bench-only helpers
/test_mode_macro.h
/user-connectivity-test.h

# Vendor datasheets stay local (public repo); our own datasheet notes go in docs/notes/
/docs/datasheets/*.pdf
/docs/datasheets/*.md

__pycache__/
*.pyc
```

</details>


---

<sub>35s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted\_piece\_c2\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted_piece_c2_test.sh (lines 1-70)`

<details>
<summary>66 lines</summary>

```
#!/bin/zsh
# WO-2026-11-03-006 item 19 C2 - an untrusted session piece is credited, closed
# and reported on millis().
#
# The REAL closeOccupancySessionSafely(), debounceRemainingMs() and
# updateOccupancyState() are extracted from the sources and driven against
# fakes: the Dev-09 replay (23-24 Oct), the reboot straddler (post-boot part
# only), a piece that keeps millis() when trust returns, a trusted piece that is
# unchanged, a fresh piece after each close (both piece fields cleared at close
# and set by every open path), and no wall-start check on a piece. The piece-open and boot sites
# (not drivable without the whole application) are exact-text checks. Every
# mutation in the WO must fail this test.
set -euo pipefail

repo_root="${0:A:h:h}"
work="$repo_root/build-tmp/wo-2026-11-03-006-stage6-r2/c2_test"
mkdir -p "$work"
src="$repo_root/src"

extract_braced_block() {
  awk -v marker="$2" '
    !active && index($0, marker) { active = 1 }
    active {
      print
      opens = gsub(/\{/, "{"); closes = gsub(/\}/, "}")
      depth += opens - closes
      if (seen_open && depth == 0) exit
      if (opens > 0) seen_open = 1
    }' "$1"
}

# --- structural checks (the sites that cannot be driven on the host) ----------
check_structure() {  # $1 = src root
  local r="$1" modes="$1/state/State_Modes.cpp" app="$1/Generalized-Core-Counter.cpp"
  local open_pair
  open_pair=$'session.occupancyStartMs = millis();\n'
  python3 - "$modes" "$app" "$r/state/StateMachine.h" "$r/state/State_Report.cpp" <<'PY'
import re, sys
modes, app, sm, report = (open(p).read() for p in sys.argv[1:5])
def need(cond, msg):
    if not cond:
        print("FAILED:", msg); sys.exit(1)
# Both sites that open a session record the millis() start and the trust, right after the epoch start.
pat = re.compile(r"set_occupied\(true\);\n(?:\s*//.*\n)*\s*CurrentReadings::set_occupancyStartTime\(Time\.now\(\)\);\n(?:\s*//.*\n)*\s*session\.occupancyStartMs = millis\(\);\n\s*session\.pieceUntrusted = !Clock::isTrusted\(\);\n")
need(len(pat.findall(modes)) == 2, "both piece-open sites must set occupancyStartMs = millis() and pieceUntrusted = !Clock::isTrusted()")
# The wake-close must not hang on the LED when an untrusted piece is open (the C1 verdict's LED-gate gap).
need("OCCUPANCY && (signalLEDStatus() || (session.pieceUntrusted && CurrentReadings::get_occupied())) && debounceRemainingMs() == 0" in modes, "the wake close must also fire for an open untrusted piece")
# The reboot straddler: untrusted piece starting at boot (millis() 0), no B3 anchor for it.
need("session.pieceUntrusted = CurrentReadings::get_occupied() && !Clock::isTrusted();" in app, "setup() must mark an open session at an untrusted boot as an untrusted piece")
need("session.occupancyStartMs = millis();  // straddler" in app, "the boot restore must set occupancyStartMs = millis()")
# The close==24 boundary reopen is a trusted piece: it sets both fields.
need(re.search(r"set_occupancyStartTime\(std::max\(boundary, originalSessionStart\)\);\n\s*session\.occupancyStartMs = millis\(\); session\.pieceUntrusted = !Clock::isTrusted\(\);", report) is not None, "the boundary reopen must set occupancyStartMs = millis() and pieceUntrusted = !Clock::isTrusted()")
need("session.occupancySessionBootAnchor = CurrentReadings::get_occupied() && !session.pieceUntrusted" in app, "the B3 boot anchor must stay for a trusted boot only")
need("pre-boot part dropped" in app, "setup() must log the dropped straddler part")
# RAM only.
need("uint32_t occupancyStartMs" in sm and "bool pieceUntrusted" in sm, "piece fields must be SessionState (RAM) members")
PY
}
check_structure "$src" || exit 1
for f in MyPersistentData.h device_pinout.cpp; do
  if grep -qE 'occupancyStartMs|pieceUntrusted' "$src/$f"; then print -u2 "FAILED: piece fields leaked into $f"; exit 1; fi
done

# --- behavioural driver --------------------------------------------------------
build_and_run() {  # $1 = State_Common.h $2 = State_Modes.cpp
  local out="$work/driver.cpp"
  {
    cat <<'CPP'
#include <algorithm>
#include <cassert>
```

</details>


---

<sub>44s</sub>

### `apply_patch`

<details>
<summary>Arguments</summary>

```json
"*** Begin Patch\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Common.h\n@@\n \tif (session.occupancySessionBootAnchor != 0) {\n \t\tconst time_t bootEpoch = now - (time_t)(millis() / 1000UL);\n \t\tconst time_t anchor = session.occupancySessionBootAnchor;\n \t\tsession.occupancySessionBootAnchor = 0;\n \t\tcloseAt = std::min(closeAt, std::min(bootEpoch, anchor + (time_t)(occupancyDebounceMs() / 1000UL)));\n \t}\n+\tconst uint32_t last = CurrentReadings::get_lastOccupancyEvent();\n+\tif (last != 0) {\n+\t\tconst time_t expiry = now - (time_t)((millis() - last) / 1000UL) + (time_t)(occupancyDebounceMs() / 1000UL);\n+\t\tcloseAt = std::min(closeAt, expiry);\n+\t}\n \tconst uint32_t previousTotal = CurrentReadings::get_totalOccupiedSeconds();\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted_piece_c2_test.sh\n@@\n-# fakes: the Dev-09 replay (23-24 Oct), the reboot straddler (post-boot part\n-# only), a piece that keeps millis() when trust returns, a trusted piece that is\n-# unchanged, a fresh piece after each close (both piece fields cleared at close\n-# and set by every open path), and no wall-start check on a piece. The piece-open and boot sites\n+# fakes: the Dev-09 replay (23-24 Oct), the reboot straddler (post-boot part\n+# only), a piece that keeps millis() when trust returns, trusted-piece debounce\n+# expiry caps (including millis() wrap and the existing earlier caps), a fresh\n+# piece after each close (both piece fields cleared at close and set by every\n+# open path), and no wall-start check on a piece. The piece-open and boot sites\n@@\n-work=\"$repo_root/build-tmp/wo-2026-11-03-006-stage6-r2/c2_test\"\n+work=\"$repo_root/build-tmp/WO-2026-12-21-001-stage6/untrusted_piece_c2_test\"\n@@\n void world(uint32_t set1) {\n@@\n }\n+void trusted_session(time_t start, time_t now, uint32_t last, uint32_t current) {\n+  world(300000);\n+  Clock::trusted = true;\n+  CurrentReadings::occupied = true;\n+  CurrentReadings::occupancyStartTime = start;\n+  CurrentReadings::lastEvt = last;\n+  g_now = now;\n+  g_millis = current;\n+}\n // A pulsed session: PIR every 30 s for `pulses` pulses, then the debounce runs out.\n void session_of(int pulses) { for (int i = 0; i < pulses; ++i) { pir(); run(30); } }\n@@\n void testTrustedPieceUnchanged() {\n@@\n   assert(Log.count(\"untrusted piece\") == 0);\n }\n \n+void testTrustedCloseCapsAtDebounceExpiry() {\n+  trusted_session(1000, 1570, 370000, 670000);\n+  const OccupancyCloseResult onTime = closeOccupancySessionSafely(\"on-time\");\n+  assert(onTime.valid && onTime.sessionSeconds == 570);\n+\n+  trusted_session(1000, 1605, 370000, 705000);\n+  const OccupancyCloseResult late = closeOccupancySessionSafely(\"late\");\n+  assert(late.valid && late.sessionSeconds == 570);\n+\n+  trusted_session(1000, 1500, 370000, 600000);\n+  const OccupancyCloseResult early = closeOccupancySessionSafely(\"early\");\n+  assert(early.valid && early.sessionSeconds == 500);\n+}\n+\n+void testEarlierTrustedCapsStillWin() {\n+  trusted_session(1000, 1605, 170000, 505000);\n+  session.occupancySessionBootAnchor = 1200;\n+  const OccupancyCloseResult boot = closeOccupancySessionSafely(\"boot\");\n+  assert(boot.valid && boot.sessionSeconds == 100);\n+\n+  trusted_session(1000, 1605, 370000, 705000);\n+  Clock::open = Clock::Openness::Closed;\n+  DailyBoundary::boundary = 1500;\n+  const OccupancyCloseResult boundary = closeOccupancySessionSafely(\"daily-cleanup\");\n+  assert(boundary.valid && boundary.sessionSeconds == 500);\n+}\n+\n+void testZeroLastEventSkipsCap() {\n+  trusted_session(1000, 1605, 0, 705000);\n+  const OccupancyCloseResult r = closeOccupancySessionSafely(\"zero-last\");\n+  assert(r.valid && r.sessionSeconds == 605);\n+}\n+\n+void testTrustedCapAcrossMillisWrap() {\n+  trusted_session(1000, 1605, 4294634296UL, 2000);\n+  const OccupancyCloseResult r = closeOccupancySessionSafely(\"wrap\");\n+  assert(r.valid && r.sessionSeconds == 570);\n+}\n+\n // Close clears both piece fields; the boundary reopen (a trusted piece) and a fresh open set them.\n void testClosedPieceClearsFieldsAndReopenSetsThem() {\n@@\n   testPieceOpenedUntrustedKeepsMillisWhenTrustReturns();\n   testTrustedPieceUnchanged();\n+  testTrustedCloseCapsAtDebounceExpiry();\n+  testEarlierTrustedCapsStillWin();\n+  testZeroLastEventSkipsCap();\n+  testTrustedCapAcrossMillisWrap();\n   testClosedPieceClearsFieldsAndReopenSetsThem();\n@@\n mutate \"restore start>now+5 check for pieces\" state/State_Common.h \"if (!piece && timeValid && start > now + 5) {\" \"if (timeValid && start > now + 5) {\"\n+mutate \"remove the trusted debounce-expiry cap\" state/State_Common.h $'\\tconst uint32_t last = CurrentReadings::get_lastOccupancyEvent();\\n\\tif (last != 0) {\\n\\t\\tconst time_t expiry = now - (time_t)((millis() - last) / 1000UL) + (time_t)(occupancyDebounceMs() / 1000UL);\\n\\t\\tcloseAt = std::min(closeAt, expiry);\\n\\t}\\n' \"\"\n+mutate \"turn the trusted debounce cap into a floor\" state/State_Common.h \"closeAt = std::min(closeAt, expiry);\" \"closeAt = std::max(closeAt, expiry);\"\n+mutate \"drop the zero-last guard\" state/State_Common.h \"if (last != 0) {\" \"if (true) {\"\n \n-print \"untrusted_piece_c2_test: Dev-09 replay, straddler, trust-return, trusted-unchanged and all mutations detected\"\n+print \"untrusted_piece_c2_test: piece paths, trusted debounce-expiry caps and all mutations detected\"\n*** End Patch\n"
```

</details>

```
Modified 2 file(s): /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Common.h, /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted_piece_c2_test.sh
```


---

<sub>46s</sub>

### `sql`

**Advance implementation phase**

<details>
<summary>Arguments</summary>

```json
{
  "description": "Advance implementation phase",
  "query": "UPDATE todos SET status='done' WHERE id='inspect-spec'; UPDATE todos SET status='in_progress' WHERE id='implement-cap'"
}
```

</details>

<details>
<summary>5 lines</summary>

```
Executed 2 statement(s):

1. UPDATE
   1 row(s) updated.

2. UPDATE
   1 row(s) updated.
```

</details>


---

<sub>48s</sub>

### `bash`

**Check line budget and source diff**

`$ git --no-pager diff 276417e --numstat -- src/ tests/ docs/ && printf '\nSource diff:\n' && git --no-pager diff --check && git --no-pager diff -- src/state/State_Common.h`

<details>
<summary>20 lines</summary>

```diff
32	0	docs/work-orders/WO-2026-12-21-001-stage6-copilot-dispatch.md
5	0	src/state/State_Common.h
61	5	tests/untrusted_piece_c2_test.sh

Source diff:
diff --git a/src/state/State_Common.h b/src/state/State_Common.h
index 4a7840e..b23db21 100644
--- a/src/state/State_Common.h
+++ b/src/state/State_Common.h
@@ -388,6 +388,11 @@ inline OccupancyCloseResult closeOccupancySessionSafely(const char *path, time_t
 		session.occupancySessionBootAnchor = 0;
 		closeAt = std::min(closeAt, std::min(bootEpoch, anchor + (time_t)(occupancyDebounceMs() / 1000UL)));
 	}
+	const uint32_t last = CurrentReadings::get_lastOccupancyEvent();
+	if (last != 0) {
+		const time_t expiry = now - (time_t)((millis() - last) / 1000UL) + (time_t)(occupancyDebounceMs() / 1000UL);
+		closeAt = std::min(closeAt, expiry);
+	}
 	const uint32_t previousTotal = CurrentReadings::get_totalOccupiedSeconds();
 	result.totalSeconds = previousTotal;
<shellId: 2 completed with exit code 0>
```

</details>


---

<sub>49s</sub>

### `bash`

**Run focused debounce cap test**

`$ mkdir -p build-tmp/WO-2026-12-21-001-stage6/test-tmp && TMPDIR="$PWD/build-tmp/WO-2026-12-21-001-stage6/test-tmp" zsh tests/untrusted_piece_c2_test.sh`

```
Assertion failed: (r.valid && r.sessionSeconds == 570), function testTrustedCapAcrossMillisWrap, file driver.cpp, line 397.
<shellId: 1 completed with exit code 134>
```


---

<sub>49s</sub>

### `bash`

**Run related occupancy tests**

`$ mkdir -p build-tmp/WO-2026-12-21-001-stage6/test-tmp && TMPDIR="$PWD/build-tmp/WO-2026-12-21-001-stage6/test-tmp" zsh tests/occupancy_session_restart_test.sh && TMPDIR="$PWD/build-tmp/WO-2026-12-21-001-stage6/test-tmp" python3 tests/daily_cleanup_boundary_test.py`

```
Occupancy session restart test passed (mid-session restart credited and capped, untrusted clock keeps the session open)
daily_cleanup_boundary_test: source fidelity and acceptance-model checks passed
<shellId: 3 completed with exit code 0>
```


---

<sub>52s</sub>

### `bash`

**Calculate wrap-safe timestamp**

```
$ python3 - <<'PY'
current=2000
last=(current-335000)%(2**32)
print(last, (current-last)%(2**32))
PY
```

```
4294634296 335000
<shellId: 4 completed with exit code 0>
```


---

<sub>56s</sub>

### Copilot

The wrap case exposed a real host-width issue: `unsigned long` is 64-bit on macOS, so the elapsed subtraction must be explicitly stored as `uint32_t` to enforce the WO’s required 32-bit wrap semantics. I’ll make that one-line correction and rerun the focused proof.

---

<sub>56s</sub>

### `apply_patch`

<details>
<summary>Arguments</summary>

```json
"*** Begin Patch\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Common.h\n@@\n \tconst uint32_t last = CurrentReadings::get_lastOccupancyEvent();\n \tif (last != 0) {\n-\t\tconst time_t expiry = now - (time_t)((millis() - last) / 1000UL) + (time_t)(occupancyDebounceMs() / 1000UL);\n+\t\tconst uint32_t elapsed = (uint32_t)millis() - last;\n+\t\tconst time_t expiry = now - (time_t)(elapsed / 1000UL) + (time_t)(occupancyDebounceMs() / 1000UL);\n \t\tcloseAt = std::min(closeAt, expiry);\n \t}\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted_piece_c2_test.sh\n@@\n-mutate \"remove the trusted debounce-expiry cap\" state/State_Common.h $'\\tconst uint32_t last = CurrentReadings::get_lastOccupancyEvent();\\n\\tif (last != 0) {\\n\\t\\tconst time_t expiry = now - (time_t)((millis() - last) / 1000UL) + (time_t)(occupancyDebounceMs() / 1000UL);\\n\\t\\tcloseAt = std::min(closeAt, expiry);\\n\\t}\\n' \"\"\n+mutate \"remove the trusted debounce-expiry cap\" state/State_Common.h $'\\tconst uint32_t last = CurrentReadings::get_lastOccupancyEvent();\\n\\tif (last != 0) {\\n\\t\\tconst uint32_t elapsed = (uint32_t)millis() - last;\\n\\t\\tconst time_t expiry = now - (time_t)(elapsed / 1000UL) + (time_t)(occupancyDebounceMs() / 1000UL);\\n\\t\\tcloseAt = std::min(closeAt, expiry);\\n\\t}\\n' \"\"\n*** End Patch\n"
```

</details>

```
Modified 2 file(s): /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Common.h, /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted_piece_c2_test.sh
```


---

<sub>59s</sub>

### `bash`

**Recheck source budget and whitespace**

`$ git --no-pager diff 276417e --numstat -- src/ && git --no-pager diff --check`

```
6	0	src/state/State_Common.h
<shellId: 5 completed with exit code 0>
```


---

<sub>1m 9s</sub>

### `bash`

**Rerun focused cap and mutations**

`$ mkdir -p build-tmp/WO-2026-12-21-001-stage6/test-tmp && TMPDIR="$PWD/build-tmp/WO-2026-12-21-001-stage6/test-tmp" zsh tests/untrusted_piece_c2_test.sh`

<details>
<summary>23 lines</summary>

```
driver ok
driver and structure ok
caught: keep the B2 re-arm for an untrusted piece
caught: credit the wall span
caught: credit from the persisted wall start
caught: one-debounce fallback at boot
caught: start a trusted piece on millis()
caught: mark a trusted piece untrusted at open
caught: drop the report call
caught: reuse the old piece's start (awake open)
caught: straddler not marked at boot
caught: wake close gated on the LED again
caught: close leaves the piece start stale
caught: close leaves the piece flag set
caught: boundary reopen without the piece fields
caught: boot restore without occupancyStartMs
caught: restore start==0 check for pieces
caught: restore start>now+5 check for pieces
caught: remove the trusted debounce-expiry cap
caught: turn the trusted debounce cap into a floor
caught: drop the zero-last guard
untrusted_piece_c2_test: piece paths, trusted debounce-expiry caps and all mutations detected
<shellId: 7 completed with exit code 0>
```

</details>


---

<sub>1m 16s</sub>

### `bash`

**Run dependent real-helper tests**

`$ mkdir -p build-tmp/WO-2026-12-21-001-stage6/test-tmp && TMPDIR="$PWD/build-tmp/WO-2026-12-21-001-stage6/test-tmp" zsh tests/clock_trust_carry_test.sh && TMPDIR="$PWD/build-tmp/WO-2026-12-21-001-stage6/test-tmp" zsh tests/occupancy_report_by_mode_test.sh`

<details>
<summary>51 lines</summary>

```
clock_trust_carry_test passed
c2 regression passed
carry cache test passed
producer test passed
caught: carry ignores the latch
caught: carry ignores age
caught: carry age back to 24 h
caught: age on millis()
caught: abs() dropped
caught: -1 sentinel compared against T
caught: no flush after the revoke
caught: revoke leaves the current boot untrusted
caught: carry without plausibility checks
caught: carry without plausibility checks (call site)
caught: verdict input ignored
caught: reset between the zeroing and the flush
caught: flush removed from the failed-arm branch
caught: flush moved after the evaluation
caught: braces dropped, only the zeroing conditional
caught: verdict arm dropped
caught: isSet() back in isClockTrusted()
caught: evaluation call removed
caught: evaluation before the latch seed 
caught: evaluation before the verdict zeroing
caught: age not rechecked per call
caught: cache not cleared at a revoke
caught: cache not cleared in the latch withdrawal
caught: live latch AND removed
caught: evaluation run per call
caught: readable correction forced to zero
caught: correction sign flipped
caught: pre-write readability ignored
caught: -1 sentinel passed as the correction

clock_trust_carry_test passed (unit, C2 regression, call-site text, 29 mutation checks)
FAIL: INTERMITTENT: close: close 24: the carried session ends on its debounce with credit from the boundary (!CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == kSinceBoundary + kExpirySec)
FAIL: INTERMITTENT: close: open: the debounce close is not clamped (!CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 600 + (kDebounceMs + 1000) / 1000)
FAIL: INTERMITTENT: close: unknown: the debounce close is not clamped (!CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 600 + (kDebounceMs + 1000) / 1000)
FAIL: KEEP_ALIVE: close: close 24: the carried session ends on its debounce with credit from the boundary (!CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == kSinceBoundary + kExpirySec)
FAIL: KEEP_ALIVE: close: open: the debounce close is not clamped (!CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 600 + (kDebounceMs + 1000) / 1000)
FAIL: KEEP_ALIVE: close: unknown: the debounce close is not clamped (!CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 600 + (kDebounceMs + 1000) / 1000)
FAIL: CONNECTED: close: close 24: the carried session ends on its debounce with credit from the boundary (!CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == kSinceBoundary + kExpirySec)
FAIL: CONNECTED: close: open: the debounce close is not clamped (!CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 600 + (kDebounceMs + 1000) / 1000)
FAIL: CONNECTED: close: unknown: the debounce close is not clamped (!CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 600 + (kDebounceMs + 1000) / 1000)
FAIL: DISCONNECTED: close: close 24: the carried session ends on its debounce with credit from the boundary (!CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == kSinceBoundary + kExpirySec)
FAIL: DISCONNECTED: close: open: the debounce close is not clamped (!CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 600 + (kDebounceMs + 1000) / 1000)
FAIL: DISCONNECTED: close: unknown: the debounce close is not clamped (!CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 600 + (kDebounceMs + 1000) / 1000)
FAIL: downgraded KEEP_ALIVE: close: close 24: the carried session ends on its debounce with credit from the boundary (!CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == kSinceBoundary + kExpirySec)
FAIL: downgraded KEEP_ALIVE: close: open: the debounce close is not clamped (!CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 600 + (kDebounceMs + 1000) / 1000)
FAIL: downgraded KEEP_ALIVE: close: unknown: the debounce close is not clamped (!CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 600 + (kDebounceMs + 1000) / 1000)
15 check(s) failed
<shellId: 6 completed with exit code 1>
```

</details>


---

<sub>1m 19s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy\_report\_by\_mode\_test.cpp.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp (lines 620-830)`

<details>
<summary>191 lines</summary>

```
        state = REPORTING_STATE;
        e.setup();
        loopOnce();
        CHECK_MODE(*m, wentTo(e.reason), tag + ": Report takes its exit");
        CHECK_MODE(*m, publishCount == 1 && flagAtPublish, tag + ": the one payload carries the change");
        CHECK_MODE(*m, !session.occupancyChangeTriggered, tag + ": the flag is taken at entry");

        Config::configValid = true;
        reasons.clear();
        publishCount = 0;
        state = followUp == 0 ? IDLE_STATE : SLEEPING_STATE;
        wakeKind = WAKE_OTHER;
        for (int i = 0; i < 5; ++i) loopOnce();
        CHECK_MODE(*m, !anyOccupancyReport() && publishCount == 0,
                   tag + ": the next passes do not report the same change again");
      }
    }
  }
}

// --- Ruling 1: a connected device reports once, then returns to Idle ------------
void testConnectedReportsOnce() {
  const ModeCase &connected = kModes[2];
  arm(connected);
  Particle.connectedValue = true;
  session.occupancyChangeTriggered = true;

  loopOnce();
  CHECK(state == REPORTING_STATE && wentTo("occupancy change pending"), "connected-once: pending flag goes to REPORTING");
  loopOnce();
  CHECK(publishCount == 1, "connected-once: exactly one report");
  CHECK(state == IDLE_STATE && wentTo("already connected"), "connected-once: returns to Idle (already connected)");
  CHECK(!session.occupancyChangeTriggered, "connected-once: the flag is cleared");

  reasons.clear();
  for (int i = 0; i < 5; ++i) loopOnce();
  CHECK(!anyOccupancyReport() && state == IDLE_STATE, "connected-once: no second REPORTING on the next 5 passes");
  CHECK(publishCount == 1, "connected-once: still exactly one report after more passes");
}

// A change in CONNECTED while connected, end to end through the Idle head.
void testConnectedEndToEnd() {
  const ModeCase &connected = kModes[2];
  arm(connected);
  Particle.connectedValue = true;
  occupiedPastDebounce(IDLE_STATE);
  for (int i = 0; i < 6; ++i) loopOnce();
  CHECK(publishCount == 1, "connected end to end: one report for one change");
  CHECK(state == IDLE_STATE && !session.occupancyChangeTriggered, "connected end to end: settled in Idle");
}

// --- WO-2026-10-29-002: occupancy ends at the close ------------------------------
// "close:" checks. The boundary is 300 s before "now"; a session that started 600 s ago was open at it.
constexpr time_t kSinceBoundary = 300;

void armClosed(const ModeCase &m, Clock::Openness o) {
  arm(m);
  Clock::opennessValue = o;
  DailyBoundary::boundaryValue = Time.nowValue - kSinceBoundary;
}

// A session open at the close, debounce already expired, as the awake loop finds it.
void openAtCloseDebounceExpired() {
  CurrentReadings::set_occupied(true);
  CurrentReadings::set_occupancyStartTime(Time.nowValue - 600);
  CurrentReadings::set_lastOccupancyEvent(millisValue);
  millisValue += kDebounceMs + 1000;
  ledOn = true;
  ledRemainingSec = 0;
}

void testEndsAtClose() {
  for (const ModeCase &m : kModes) {
    // The cleanup's explicit-boundary close credits to the boundary and ends the session.
    armClosed(m, Clock::Openness::Closed);
    CurrentReadings::set_occupied(true);
    CurrentReadings::set_occupancyStartTime(Time.nowValue - 600);
    closeOccupancySessionSafely("daily-cleanup", DailyBoundary::boundaryValue);
    CHECK_MODE(m, !CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 300,
               "close: a session open at the close is credited to the close and ended");

    // Awake detection after the close: nothing starts, nothing is credited.
    armClosed(m, Clock::Openness::Closed);
    sensorEvent = true;
    loopOnce();
    CHECK_MODE(m, !CurrentReadings::get_occupied() && !ledOn && !session.occupancyChangeTriggered &&
                      state == IDLE_STATE && !anyOccupancyReport(),
               "close: an awake detection after the close starts nothing");
    CHECK_MODE(m, CurrentReadings::get_totalOccupiedSeconds() == 0, "close: an awake detection adds nothing");

    // ... and does not extend a session still open (no debounce restart).
    armClosed(m, Clock::Openness::Closed);
    CurrentReadings::set_occupied(true);
    CurrentReadings::set_occupancyStartTime(Time.nowValue - 100);
    CurrentReadings::set_lastOccupancyEvent(millisValue - 5000);
    sensorEvent = true;
    loopOnce();
    CHECK_MODE(m, CurrentReadings::get_lastOccupancyEvent() == millisValue - 5000,
               "close: an awake detection does not extend an open session");

    // A PIR wake after the close: nothing starts.
    armClosed(m, Clock::Openness::Closed);
    state = SLEEPING_STATE;
    wakeKind = WAKE_PIR;
    sleepPass();
    CHECK_MODE(m, !CurrentReadings::get_occupied() && !ledOn && !session.occupancyChangeTriggered && !anyOccupancyReport(),
               "close: a PIR wake after the close starts nothing");
    CHECK_MODE(m, CurrentReadings::get_totalOccupiedSeconds() == 0, "close: a PIR wake adds nothing");

    // ... and does not extend a session still open.
    armClosed(m, Clock::Openness::Closed);
    CurrentReadings::set_occupied(true);
    CurrentReadings::set_occupancyStartTime(Time.nowValue - 100);
    CurrentReadings::set_lastOccupancyEvent(millisValue - 5000);
    ledOn = true;
    ledRemainingSec = 60000;
    state = SLEEPING_STATE;
    wakeKind = WAKE_PIR;
    sleepPass();
    CHECK_MODE(m, CurrentReadings::get_lastOccupancyEvent() == millisValue - 5000 && ledRemainingSec == 60000,
               "close: a PIR wake does not extend an open session");

    // A debounce that expires after the boundary credits only to the boundary.
    armClosed(m, Clock::Openness::Closed);
    openAtCloseDebounceExpired();
    loopOnce();
    CHECK_MODE(m, !CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 300,
               "close: an awake debounce expiring after the boundary credits only to the boundary");
    armClosed(m, Clock::Openness::Closed);
    openAtCloseDebounceExpired();
    state = SLEEPING_STATE;
    wakeKind = WAKE_OTHER;
    sleepPass();
    CHECK_MODE(m, !CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 300,
               "close: a wake debounce expiring after the boundary credits only to the boundary");

    // The next day starts at 0: after the cleanup's zeroing, a whole night of detections adds nothing.
    armClosed(m, Clock::Openness::Closed);
    for (int i = 0; i < 5; ++i) {
      sensorEvent = true;
      loopOnce();
      Time.nowValue += 60;
      millisValue += 60000;
    }
    CHECK_MODE(m, CurrentReadings::get_totalOccupiedSeconds() == 0 && !CurrentReadings::get_occupied(),
               "close: the next day's first report shows dailyoccupancy 0");

    // closeHour == 24: the session carried across midnight starts at the boundary (start == boundary). Detections
    // 00:00-06:00 are ignored and it ends on its debounce with normal credit: debounce expiry minus the boundary.
    constexpr time_t kExpirySec = (kDebounceMs + 1000) / 1000;
    armClosed(m, Clock::Openness::Closed);
    CurrentReadings::set_occupied(true);
    CurrentReadings::set_occupancyStartTime(DailyBoundary::boundaryValue);
    CurrentReadings::set_lastOccupancyEvent(millisValue);
    ledOn = true;
    ledRemainingSec = 60000;
    sensorEvent = true;
    loopOnce();
    CHECK_MODE(m, CurrentReadings::get_lastOccupancyEvent() == millisValue && CurrentReadings::get_occupied(),
               "close: close 24: a detection does not extend the carried session");
    millisValue += kDebounceMs + 1000;
    Time.nowValue += kExpirySec;
    ledOn = true;
    ledRemainingSec = 0;
    loopOnce();
    CHECK_MODE(m, !CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == kSinceBoundary + kExpirySec,
               "close: close 24: the carried session ends on its debounce with credit from the boundary");

    // A session with start == boundary is not clamped; one with start < boundary is, to the boundary.
    armClosed(m, Clock::Openness::Closed);
    CurrentReadings::set_occupied(true);
    CurrentReadings::set_occupancyStartTime(DailyBoundary::boundaryValue);
    closeOccupancySessionSafely("clamp-test", Time.nowValue);
    CHECK_MODE(m, CurrentReadings::get_totalOccupiedSeconds() == kSinceBoundary,
               "close: a session with start == boundary is not clamped");
    armClosed(m, Clock::Openness::Closed);
    CurrentReadings::set_occupied(true);
    CurrentReadings::set_occupancyStartTime(DailyBoundary::boundaryValue - 1);
    closeOccupancySessionSafely("clamp-test", Time.nowValue + 1000);
    CHECK_MODE(m, CurrentReadings::get_totalOccupiedSeconds() == 1,
               "close: a session with start < boundary is clamped to the boundary");

    // Open (0-24 sites are never Closed) and Unknown (untrusted clock): behaviour unchanged.
    const Clock::Openness unchanged[] = {Clock::Openness::Open, Clock::Openness::Unknown};
    for (const Clock::Openness o : unchanged) {
      const char *who = (o == Clock::Openness::Open) ? "open" : "unknown";
      armClosed(m, o);
      sensorEvent = true;
      loopOnce();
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

}  // namespace

int main() {
  // The sites as found in the real sources (set by the .sh).
  CHECK(SLEEP_CONSUMER_PRESENT == 1, "sleep prep has the pending-change check");
  CHECK(SLEEP_CONSUMER_BELOW_RESET == 1,
```

</details>


---

<sub>1m 22s</sub>

### `apply_patch`

<details>
<summary>Arguments</summary>

```json
"*** Begin Patch\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp\n@@\n-    constexpr time_t kExpirySec = (kDebounceMs + 1000) / 1000;\n+    constexpr time_t kExpirySec = kDebounceMs / 1000;\n@@\n-      CHECK_MODE(m, !CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 600 + (kDebounceMs + 1000) / 1000,\n-                 std::string(\"close: \") + who + \": the debounce close is not clamped\");\n+      CHECK_MODE(m, !CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 600 + kDebounceMs / 1000,\n+                 std::string(\"close: \") + who + \": the debounce close is capped at its expiry\");\n*** End Patch\n"
```

</details>

```
Modified 1 file(s): /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp
```


---

<sub>1m 26s</sub>

### `bash`

**Rerun updated mode coverage**

`$ mkdir -p build-tmp/WO-2026-12-21-001-stage6/test-tmp && TMPDIR="$PWD/build-tmp/WO-2026-12-21-001-stage6/test-tmp" zsh tests/occupancy_report_by_mode_test.sh`

<details>
<summary>7 lines</summary>

```
FAIL: INTERMITTENT: close: close 24: the carried session ends on its debounce with credit from the boundary (!CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == kSinceBoundary + kExpirySec)
FAIL: KEEP_ALIVE: close: close 24: the carried session ends on its debounce with credit from the boundary (!CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == kSinceBoundary + kExpirySec)
FAIL: CONNECTED: close: close 24: the carried session ends on its debounce with credit from the boundary (!CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == kSinceBoundary + kExpirySec)
FAIL: DISCONNECTED: close: close 24: the carried session ends on its debounce with credit from the boundary (!CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == kSinceBoundary + kExpirySec)
FAIL: downgraded KEEP_ALIVE: close: close 24: the carried session ends on its debounce with credit from the boundary (!CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == kSinceBoundary + kExpirySec)
5 check(s) failed
<shellId: 8 completed with exit code 1>
```

</details>


---

<sub>1m 25s</sub>

### `bash`

**Check complete diff statistics**

`$ git --no-pager diff --check && git --no-pager diff 276417e --numstat -- src/ tests/ docs/`

```
32	0	docs/work-orders/WO-2026-12-21-001-stage6-copilot-dispatch.md
6	0	src/state/State_Common.h
3	3	tests/occupancy_report_by_mode_test.cpp
61	5	tests/untrusted_piece_c2_test.sh
<shellId: 10 completed with exit code 0>
```


---

<sub>1m 25s</sub>

### `bash`

**Verify untrusted piece branch unchanged**

`$ git show 276417e:src/state/State_Common.h | sed -n '/if (piece) {/,/} else if (timeValid/p' > build-tmp/WO-2026-12-21-001-stage6/base-piece-branch.txt && sed -n '/if (piece) {/,/} else if (timeValid/p' src/state/State_Common.h > build-tmp/WO-2026-12-21-001-stage6/candidate-piece-branch.txt && cmp build-tmp/WO-2026-12-21-001-stage6/base-piece-branch.txt build-tmp/WO-2026-12-21-001-stage6/candidate-piece-branch.txt`

```

<shellId: 9 completed with exit code 0>
```


---

<sub>1m 30s</sub>

### `apply_patch`

<details>
<summary>Arguments</summary>

```json
"*** Begin Patch\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp\n@@\n     CHECK_MODE(m, CurrentReadings::get_lastOccupancyEvent() == millisValue && CurrentReadings::get_occupied(),\n                \"close: close 24: a detection does not extend the carried session\");\n     millisValue += kDebounceMs + 1000;\n-    Time.nowValue += kExpirySec;\n+    Time.nowValue += (kDebounceMs + 1000) / 1000;\n*** End Patch\n"
```

</details>

```
Modified 1 file(s): /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp
```


---

<sub>2m 2s</sub>

### `bash`

**Verify corrected mode expectations**

`$ mkdir -p build-tmp/WO-2026-12-21-001-stage6/test-tmp && TMPDIR="$PWD/build-tmp/WO-2026-12-21-001-stage6/test-tmp" zsh tests/occupancy_report_by_mode_test.sh`

<details>
<summary>26 lines</summary>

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
occupancy_report_by_mode_test: clean run passed and all mutations detected
<shellId: 11 completed with exit code 0>
```

</details>


---

<sub>2m 6s</sub>

### Copilot

Focused behavioral coverage now passes, including all three required mutations and the dependent mode harness. The source change is exactly at the hard limit of **+6** lines, so I’ll freeze implementation and run the complete host suite from a clean structural-test state.

---

<sub>2m 6s</sub>

### `sql`

**Begin host validation**

<details>
<summary>Arguments</summary>

```json
{
  "description": "Begin host validation",
  "query": "UPDATE todos SET status='done' WHERE id='implement-cap'; UPDATE todos SET status='in_progress' WHERE id='run-host-tests'"
}
```

</details>

<details>
<summary>5 lines</summary>

```
Executed 2 statement(s):

1. UPDATE
   1 row(s) updated.

2. UPDATE
   1 row(s) updated.
```

</details>


---

<sub>6m 4s</sub>

### `bash`

**Run complete host test suite**

`$ rm -rf build-tmp/WO-2026-12-21-001-stage6/untrusted_piece_c2_test && mkdir -p build-tmp/WO-2026-12-21-001-stage6/full-suite-tmp && : > build-tmp/WO-2026-12-21-001-stage6/full-host-suite.log && total=0; passed=0; failed=0; while IFS= read -r test; do total=$((total+1)); printf '[%03d] %s\n' "$total" "$test" | tee -a build-tmp/WO-2026-12-21-001-stage6/full-host-suite.log; if [[ "$test" == *.sh ]]; then runner=(zsh "$test"); else runner=(python3 "$test"); fi; if TMPDIR="$PWD/build-tmp/WO-2026-12-21-001-stage6/full-suite-tmp" "${runner[@]}" >> build-tmp/WO-2026-12-21-001-stage6/full-host-suite.log 2>&1; then passed=$((passed+1)); else failed=$((failed+1)); printf 'FAILED: %s\n' "$test" | tee -a build-tmp/WO-2026-12-21-001-stage6/full-host-suite.log; fi; done < <(find tests -maxdepth 1 -type f \( -name '*.sh' -o -name '*.py' \) | sort); printf 'RESULT: %d/%d passed; %d failed\n' "$passed" "$total" "$failed" | tee -a build-tmp/WO-2026-12-21-001-stage6/full-host-suite.log; if (( failed > 0 )); then grep '^FAILED:' build-tmp/WO-2026-12-21-001-stage6/full-host-suite.log; exit 1; fi`

<details>
<summary>141 lines</summary>

```
[001] tests/alert19_clears_after_report_test.sh
[002] tests/awake_cycle_counters_test.sh
[003] tests/battery_authority_commit_sites_structural_test.py
[004] tests/battery_authority_seam_structural_test.py
[005] tests/battery_authority_structural_test.py
[006] tests/battery_health_test.sh
[007] tests/battery_tier_guard_test.sh
[008] tests/boron_soc_commit_test.py
[009] tests/build_flags_witness_test.sh
[010] tests/bump_version_scheme_test.sh
[011] tests/charge_inhibit_thermal_test.sh
[012] tests/clock_hibernate_helpers_move_structural_test.py
[013] tests/clock_openness_test.sh
[014] tests/clock_owner_structural_test.py
[015] tests/clock_resync_wiring_test.py
[016] tests/clock_status_republish_test.sh
[017] tests/clock_trust_carry_test.sh
[018] tests/clock_trust_standard_structural_test.py
[019] tests/close_before_night_sleep_test.py
[020] tests/config_window_hold_test.sh
[021] tests/conn_phase_modem_off_test.sh
[022] tests/connect_attempt_counter_test.sh
[023] tests/connect_decision_test.sh
[024] tests/connect_hold_base_delta.py
[025] tests/connect_hold_wiring_test.sh
[026] tests/connect_no_modem_wait_structural_test.py
[027] tests/connected_online_last_connection_test.sh
[028] tests/connection_mode_downgrade_structural_test.py
[029] tests/connection_mode_downgrade_test.sh
[030] tests/connection_signal_validity_test.sh
[031] tests/connectivity_failsafe_move_structural_test.py
[032] tests/connectivity_failsafe_open_hours_test.sh
[033] tests/connectivity_failsafe_stage1_retired_test.py
[034] tests/connectivity_failsafe_unknown_openness_test.sh
[035] tests/daily_cleanup_boundary_test.py
[036] tests/debounce_awake_pir_test.sh
[037] tests/debounce_default_test.sh
[038] tests/debounce_expiry_c1_test.sh
[039] tests/debounce_single_source_structural_test.py
[040] tests/debounce_sleep_plan_cap_test.sh
[041] tests/default_settings_coverage_test.py
[042] tests/default_timezone_test.sh
[043] tests/deliberate_reset_flush_test.py
[044] tests/exerciser_baseline_test.py
[045] tests/external_rtc_structural_test.py
[046] tests/external_watchdog_feed_test.py
[047] tests/facade_header_isolation_test.py
[048] tests/failsafe_cadence_rule_test.sh
[049] tests/firmware_update_dwell_test.sh
[050] tests/firmware_update_wiring_structural_test.py
[051] tests/hibernate_cycle_single_owner_structural_test.py
[052] tests/hibernate_result_structural_test.py
[053] tests/hibernate_result_test.sh
[054] tests/hibernate_wake_diagnostics_test.sh
[055] tests/hour_rules_test.sh
[056] tests/hourly_while_occupied_test.sh
[057] tests/idle_timediag_on_change_test.sh
[058] tests/ledger_no_retry_test.sh
[059] tests/loop_forensics_move_structural_test.py
[060] tests/loop_stage_sleep_prep_exclusion_test.py
[061] tests/modem_health_equivalence_test.sh
[062] tests/modem_health_owner_structural_test.py
[063] tests/modem_teardown_confirmation_logging_test.py
[064] tests/nightly_heap_guard_flush_test.sh
[065] tests/occupancy_ends_at_close_structural_test.py
[066] tests/occupancy_report_by_mode_test.sh
[067] tests/occupancy_session_restart_test.sh
[068] tests/occupancy_start_time_clamp_test.sh
[069] tests/oom_immediate_reset_test.sh
[070] tests/persisted_layout_preservation_test.py
[071] tests/persistence_facade_behavior_test.sh
[072] tests/persistence_facade_fanin_structural_test.py
[073] tests/pir_sensor_lifecycle_test.sh
[074] tests/pir_sensor_reset_totals_test.sh
[075] tests/pmic_fault_monitor_test.sh
[076] tests/pmic_latch_call_site_structural_test.py
[077] tests/power_composition_test.sh
[078] tests/power_constants_structural_test.py
[079] tests/power_constants_values_test.sh
[080] tests/power_consumer_regression_test.sh
[081] tests/power_diagnostics_batch_test.sh
[082] tests/power_diagnostics_log_guard_test.sh
[083] tests/power_source_override_test.sh
[084] tests/power_tier_test.sh
[085] tests/pre_bind_rtc_test.py
[086] tests/publish_with_ack_structural_test.py
[087] tests/release_flags_guard_test.sh
[088] tests/release_title.sh
[089] tests/release_upload_job_test.py
[090] tests/report_payload_fields_test.py
[091] tests/report_payload_golden_test.sh
[092] tests/report_publisher_move_structural_test.py
[093] tests/reporting_interval_cap_test.sh
[094] tests/reporting_interval_store_seam_structural_test.py
[095] tests/reporting_policy_adapter_test.sh
[096] tests/reporting_policy_clock_owner_structural_test.py
[097] tests/reset_cause_structural_test.py
[098] tests/reset_reason_guard_structural_test.py
[099] tests/reset_wiring_test.sh
[100] tests/retained_boot_structural_test.py
[101] tests/retained_boot_test.sh
[102] tests/rtc_skew_test.sh
[103] tests/s2_alarm_watchdog_wake_structural_test.py
[104] tests/s2_hibernate_normalise.py
[105] tests/s2_transcript_normalise.py
[106] tests/s3_timed_power_off_test.sh
[107] tests/sensor_type_source_test.sh
[108] tests/sensor_wake_source_test.sh
[109] tests/serial_settle_test.py
[110] tests/sleep_breadcrumb_sequence_test.py
[111] tests/sleep_cloud_gate_equivalence_test.sh
[112] tests/sleep_cloud_gate_structural_test.py
[113] tests/sleep_config_leak_test.sh
[114] tests/sleep_config_ownership_structural_test.py
[115] tests/sleep_duration_consumes_openness_test.py
[116] tests/sleep_execution_equivalence_test.sh
[117] tests/sleep_execution_structural_test.py
[118] tests/sleep_gate_modem_off_test.sh
[119] tests/sleep_plan_equivalence_test.sh
[120] tests/sleep_plan_structural_test.py
[121] tests/sleep_preflight_equivalence_test.sh
[122] tests/sleep_preflight_structural_test.py
[123] tests/sleep_teardown_equivalence_test.sh
[124] tests/sleep_teardown_structural_test.py
[125] tests/sleep_wake_equivalence_test.sh
[126] tests/sleep_wake_structural_test.py
[127] tests/standby_latch_daily_clear_test.sh
[128] tests/storm_reason_qualifies_test.sh
[129] tests/thermal_coupling_structural_test.py
FAILED: tests/thermal_coupling_structural_test.py
[130] tests/thermal_threshold_migration_test.sh
[131] tests/untrusted_piece_c2_test.sh
[132] tests/version_guard_preprocessor_test.sh
[133] tests/wake_gate_single_owner_structural_test.py
[134] tests/wake_summary_led_test.sh
[135] tests/watchdog_alert_code_test.sh
[136] tests/watchdog_inferred_classification_test.sh
[137] tests/webhook_timeout_range_test.py
RESULT: 136/137 passed; 1 failed
FAILED: tests/thermal_coupling_structural_test.py
<shellId: 12 completed with exit code 1>
```

</details>


---

<sub>6m 6s</sub>

### `rg`

**thermal\_coupling\_structural\_test|FAIL|unexpected|State\_Common**

`"thermal_coupling_structural_test|FAIL|unexpected|State_Common" (build-tmp/WO-2026-12-21-001-stage6/full-host-suite.log)`

<details>
<summary>147 matches</summary>

```
[grep content: 145 matches across 1 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6; delimited groups]

full-host-suite.log (145 match(es)):
  219- OK: Cellular.isOn() is sampled next to Cellular.ready(), under #if Wiring_Cellular
  220- 
  221- --- Part 3: mutation - a MODEM_OFF boundary must be caught ---
  222- OK: restoring round 1's boundary behaviour fails the timing checks
  223:        FAIL reproduction: recovery stage 1 fires at 70 s             -> -1, want 70000
  224:        FAIL off then searching: stage1 fires when v31 does           -> 140000, want 70000
  225:        FAIL searching/off alternating: stage1 fires when v31 does    -> 130000, want 70000
  226- 
  227- conn_phase_modem_off_test (real-source behaviour + structural + mutation) passed
  228- [022] tests/connect_attempt_counter_test.sh
  229- Connect attempt counter test passed (failed attempts reach the deep budget)
  230- [023] tests/connect_decision_test.sh
  231- connect_decision_test: all checks passed
  232- pure: ConnectDecision builds against the empty Particle stub and names no Device OS object, global or log
  233: caught: hold rule dropped (80 'hold: occupancy change waits' check(s) of 245 failed, e.g. FAIL hold: occupancy change waits, failures=1 age=0: is(r, Action::WAIT, "connect hold"))
  234: caught: doubling removed (1 'seq: failure 2 holds 2 h' check(s) of 402 failed, e.g. FAIL seq: failure 2 holds 2 h: ConnectDecision::holdMs(2) == 2 * kHour)
  235: caught: cap removed (1 'seq: failure 4 holds 6 h' check(s) of 352 failed, e.g. FAIL seq: failure 4 holds 6 h: ConnectDecision::holdMs(4) == 6 * kHour)
  236: caught: occupancy change exempt from the hold (80 'hold: occupancy change waits' check(s) of 80 failed, e.g. FAIL hold: occupancy change waits, failures=1 age=0: is(r, Action::WAIT, "connect hold"))
  237: caught: service request held (1280 'service: connects during a hold' check(s) of 1280 failed, e.g. FAIL service: connects during a hold, failures=1 mode=CONNECTED triggers=0x01 age=0: is(r, Actio)
  238: caught: daily close after keep alive (1 'char: R4 daily close, KEEP_ALIVE' check(s) of 62 failed, e.g. FAIL char: R4 daily close, KEEP_ALIVE: is(r, row.action, row.outcome))
  239- connect_decision_test: clean run passed and all mutations detected
  240- [024] tests/connect_hold_base_delta.py
  241- connect_hold_base_delta: ok
  242- [025] tests/connect_hold_wiring_test.sh
  359-   ok   a stage 1 persisted by older firmware progresses to stage 2
  360-   ok   stage 2 still escalates to stage 3
  361-   ok   failsafeStage never newly takes 1
  362-   ok   stage 2 (System.reset) is still the system-reset action
  363:   ok   stage 2 still resets with RESET_CAUSE_CONNECTIVITY_FAILSAFE (code 2)
  364-   ok   stage 3 is still the deep power-down (now the timed POWER_OFF helper)
  365- 
  366- --- What became unused is gone ---
  367:   ok   BREADCRUMB_CONNECTIVITY_FAILSAFE (9) is gone from src/ (found: )
  368:   ok   breadcrumb 10 (CONN_FAILSAFE_HARD) is unchanged
  369-   ok   the surrounding breadcrumb numbering is unchanged
  370- 
  371- --- The failsafe test-mode build fix (2 lines) ---
  372-   ok   ConnectivityFailsafeTest.cpp includes "../Config.h" (not the bare form, which collides with Device OS's own Config.h)
  590- OK (mutation): 'rule 3 removed - openHour upper bound dropped' correctly detected
  591- 
  592- hour_rules_test: clean run passed, structure verified, and all three rule mutations detected
  593- [056] tests/hourly_while_occupied_test.sh
  594: Real due test extracted from /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Common.h:
  595-   inline bool reportDueThisInterval() {
  596-   	const time_t interval = Config::reportingIntervalSecForRuntime();
  597-   	const time_t lastReport = SystemConfig::get_lastReport();
  598-   	return lastReport == 0 || Time.now() / interval != lastReport / interval;
  604-   v32 failsafe stale threshold: 10800s
  605- 
  606- --- Part 1: behavior, with the real due test from src/ ---
  607- sites as found in src/: site1-gated-on-due=1 site2-reports-when-due=1 site3-reports-when-due=1 failsafe-stale=10800s
  608: OK: the due test is the clock-interval rule from src/state/State_Common.h
  609- OK: a timer wake at the hour while occupied reports, session untouched
  610- OK: after a report, further wakes in the same interval do not report
  611- OK: 4 h continuous occupancy -> 4 scheduled reports, one per hour boundary
  612- OK: the v32 failsafe never acts (each report refreshes lastConnection)
  702- caught: carry-over changed -> carry-over: the close == 24 carry-over is unchanged
  703- occupancy_ends_at_close_structural_test: ok
  704- [066] tests/occupancy_report_by_mode_test.sh
  705- occupancy_report_by_mode_test: all checks passed
  706: OK (mutation): 'predicate drops CONNECTED' caught by /./ (18 failed checks, e.g. FAIL: CONNECTED: awake start: goes to REPORTING right away (state == REPORTING_STATE && wentTo("occupancy chan)
  707: OK (mutation): 'predicate adds INTERMITTENT' caught by /./ (32 failed checks, e.g. FAIL: INTERMITTENT: awake start: no immediate report (state == IDLE_STATE && !anyOccupancyReport()))
  708: OK (mutation): 'predicate adds DISCONNECTED' caught by /./ (16 failed checks, e.g. FAIL: DISCONNECTED: awake start: no immediate report (state == IDLE_STATE && !anyOccupancyReport()))
  709: OK (mutation): 'sleep-prep check removed' caught by /soak:/ (17 failed checks, e.g. FAIL: KEEP_ALIVE: soak: the next sleep prep goes to REPORTING for the pending change (state == REPORTING_STATE)
  710: OK (mutation): 'Idle consumer removed' caught by /latched/ (11 failed checks, e.g. FAIL: KEEP_ALIVE: latched start: the first Idle pass goes to REPORTING (state == REPORTING_STATE && wentTo("oc)
  711: OK (mutation): 'entry clear removed' caught by /connected-once:/ (29 failed checks, e.g. FAIL: connected-once: the flag is cleared (!session.occupancyChangeTriggered))
  712: OK (mutation): 'flag take moved below the early exits' caught by /norepeat:/ (17 failed checks, e.g. FAIL: KEEP_ALIVE: norepeat: config invalid then Idle: the flag is taken at entry (!session.occupancyChangeTrig)
  713: OK (mutation): 'sleep check ignores disconnectRequested' caught by /teardown:/ (5 failed checks, e.g. FAIL: KEEP_ALIVE: teardown: the flag does not go to REPORTING on this sleep span (!wentTo("occupancy change pe)
  714: OK (mutation): 'mid-gate exit keeps the gate timer' caught by /midgate:/ (4 failed checks, e.g. FAIL: KEEP_ALIVE: midgate: leaving mid-gate resets the gate timer (cloudGate.cloudSyncStartMs == 0))
  715: OK (mutation): 'sleep check moved below suppress' caught by /soak:/ (17 failed checks, e.g. FAIL: KEEP_ALIVE: soak: the next sleep prep goes to REPORTING for the pending change (state == REPORTING_STATE)
  716: OK (mutation): 'sleep check moved below cloudGatePass' caught by /cloud gate|midgate:/ (7 failed checks, e.g. FAIL: the sleep check sits before the handler's cloudGatePass( call (the cloud gate wait) (SLEEP_CONSUMER_BEFO)
  717: OK (mutation): 'sleep check moved below the teardown' caught by /sits before System.sleep\(\)|teardown:/ (12 failed checks, e.g. FAIL: the sleep check sits before System.sleep() and every sleep-or-suppress decision (SLEEP_CONSUMER_BEFORE_S)
  718: OK (mutation): 'sleep check moved below sleepAndResume' caught by /soak:/ (12 failed checks, e.g. FAIL: KEEP_ALIVE: soak: no sleep-or-suppress decision was reached (!sleepReached && !wentTo("sleep-timer-occup)
  719: OK (mutation): 'PIR event processed before the debounce close' caught by /wake pir\+end:/ (13 failed checks, e.g. FAIL: INTERMITTENT: wake pir+end: the PIR event starts a new session after the close (CurrentReadings::get_occ)
  720: OK (mutation): 'wake close gated on the LED for an untrusted piece' caught by /untrusted piece, LED low:/ (7 failed checks, e.g. FAIL: INTERMITTENT: untrusted piece, LED low: the wake closes it and credits its millis() on-time (CurrentRead)
  721: OK (mutation): 'connected clear restored, entry take removed' caught by /norepeat:/ (24 failed checks, e.g. FAIL: KEEP_ALIVE: norepeat: config invalid then Idle: the flag is taken at entry (!session.occupancyChangeTrig)
  722: OK (mutation): 'gate removed' caught by /close: (an awake detection after|a PIR wake after)/ (45 failed checks, e.g. FAIL: INTERMITTENT: close: an awake detection after the close starts nothing (!CurrentReadings::get_occupied())
  723: OK (mutation): 'gate on != Open' caught by /close: unknown:/ (15 failed checks, e.g. FAIL: INTERMITTENT: close: unknown: an awake detection starts a session (CurrentReadings::get_occupied()))
  724: OK (mutation): 'awake gate site removed' caught by /close: an awake detection after/ (20 failed checks, e.g. FAIL: INTERMITTENT: close: an awake detection after the close starts nothing (!CurrentReadings::get_occupied())
  725: OK (mutation): 'wake gate site removed' caught by /close: a PIR wake after/ (10 failed checks, e.g. FAIL: INTERMITTENT: close: a PIR wake after the close starts nothing (!CurrentReadings::get_occupied() && !led)
  726: OK (mutation): 'credit clamp dropped' caught by /close: (an awake|a wake) debounce expiring after the boundary/ (15 failed checks, e.g. FAIL: INTERMITTENT: close: an awake debounce expiring after the boundary credits only to the boundary (!Curren)
  727: OK (mutation): 'clamp without start < boundary' caught by /close: (close 24|a session with start == boundary)/ (10 failed checks, e.g. FAIL: INTERMITTENT: close: close 24: the carried session ends on its debounce with credit from the boundary (!)
  728: OK (mutation): 'clamp with start <= boundary' caught by /close: (close 24|a session with start == boundary)/ (10 failed checks, e.g. FAIL: INTERMITTENT: close: close 24: the carried session ends on its debounce with credit from the boundary (!)
  729- occupancy_report_by_mode_test: clean run passed and all mutations detected
  730- [067] tests/occupancy_session_restart_test.sh
  731- Occupancy session restart test passed (mid-session restart credited and capped, untrusted clock keeps the session open)
  732- [068] tests/occupancy_start_time_clamp_test.sh
  811- ok: ISR-pending survives Daily reset
  812- ok: default resetTotals does nothing
  813- pir_sensor_reset_totals_test passed
  814- ok: resetTotals( callers are exactly the daily close and the hourly reset
  815: mutant caught: swap two Daily setters (FAIL: Daily records the six setters in order)
  816: mutant caught: drop a Daily setter (FAIL: Daily records the six setters in order)
  817: mutant caught: resetTotals clears _motionDetected (FAIL: ISR-pending survives Hourly reset)
  818: mutant caught: extra caller added in State_Report.cpp (FAIL: callers of resetTotals( in src/ are not exactly the daily and hourly sites:)
  819- pir_sensor_reset_totals_test (with mutants) passed
  820- [075] tests/pmic_fault_monitor_test.sh
  821- pmic_fault_monitor_test: scenario 1 passed
  822- pmic_fault_monitor_test: scenario 2 passed
  1083- ok: hourly COUNTING calls the sensor's Hourly hook once
  1084- hourly spy OCCUPANCY:
  1085- ok: hourly OCCUPANCY does not call the hook
  1086- reset_wiring_test passed
  1087: mutant caught: dailyCleanup() calls resetEverything() with no argument (double reset) (FAIL: daily (not connected, PIR)...)
  1088: mutant caught: dailyCleanup() drops the sensor's Daily hook (FAIL: daily (not connected, PIR)...)
  1089: mutant caught: hourly hook moved outside the COUNTING guard (FAIL: hourly OCCUPANCY clears nothing...)
  1090: mutant caught: resetEverything(false) returns before resetCount (FAIL: resetEverything(false) stamps...)
  1091: mutant caught: initialize() passes false (FAIL: initialize() must call resetEverything() with the default...)
  1092- reset_wiring_test (with mutants) passed
  1093- [100] tests/retained_boot_structural_test.py
  1094- PASS retained_boot_structural_test
  1095- [101] tests/retained_boot_test.sh
  1098- --- Step 1: static structural checks (not the compiled-artifact proof - see header comment) ---
  1099- OK: bench hook block is gated behind PLATFORM_ID==PLATFORM_BORON && ENABLE_RTC_SKEW_TEST
  1100- OK: ENABLE_RTC_SKEW_TEST defaults to 0 in BuildProfile.h
  1101- OK: ENABLE_RTC_SKEW_TEST carries the same 0/1 #error guard as the other flags
  1102: OK: an enabled build emits a #warning, matching CONNECTIVITY_FAILSAFE_TEST_MODE's pattern
  1103- OK (A.6 gap 1): ExternalRtc::set( is nested inside the guarded 'if (rtcSkewTestGuard.shouldRun())' block
  1104- OK (A.3): Time.setTime( is absent from the bench-hook block
  1105- OK (A.4): ExternalRtc::set()'s return value is checked before the write is treated as done
  1106- OK (round 4 MEDIUM): RtcSkewTest::rearmIfBuildTokenChanged( (line 716) appears before RtcSkewTest::OneShotGuard rtcSkewTestGuard( is constructed (line 718)
  1192- ok: PIR GPIO wake: pirWake true, reason PIR (also on a closed boot)
  1193- ok: button wake: pirWake false, reason BUTTON
  1194- ok: a sensor with another pin wakes on that pin
  1195- sensor_wake_source_test passed
  1196: mutant caught: stored wake-source pin narrowed to uint8_t (FAIL: the wake-source pin can hold the timer-wake value 0xFFFF)
  1197: mutant caught: stored pin and the wakePin local narrowed to uint8_t (FAIL: the wake-source pin can hold the timer-wake value 0xFFFF)
  1198: mutant caught: PIR edge FALLING (FAIL: PIR wake source is {intPin, RISING})
  1199: mutant caught: pirWake compares against intPin again (FAIL: a sensor with another pin wakes on that pin)
  1200: mutant caught: pirWake drops sensorCanWake (FAIL: no-source sensor, no-pin wake value: pirWake false)
  1201- sensor_wake_source_test (with mutants) passed
  1202- [109] tests/serial_settle_test.py
  1203- PASS: waitForDebugSerialIfConnected(); (line 291) precedes ensureRetainedLoopForensicsInitialized() (line 303) in setup()
  1204- PASS: no application log line or other statement precedes the serial-settle helper call
  1397- caught: clear unconditional (3 check(s), incl. unlatched:)
  1398- standby_latch_daily_clear_test: clean run passed and all mutations detected
  1399- [128] tests/storm_reason_qualifies_test.sh
  1400- PASS storm_reason_qualifies_test (16 enumerators)
  1401: [129] tests/thermal_coupling_structural_test.py
  1402: FAIL: readTmp112TemperatureC() is referenced from outside SensorManager.h/.cpp: ['/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-09-001-stage6/basesrc/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-896/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/base/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/host-tree/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/work/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-895/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/base/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/new/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6-r2/copy/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-09-001-stage6/basesrc/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-896/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/base/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/host-tree/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/work/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-895/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/base/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/new/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6-r2/copy/src/sensors/SensorManager.h']
  1403: FAILED: tests/thermal_coupling_structural_test.py
  1404- [130] tests/thermal_threshold_migration_test.sh
  1405- F2a stored/migrated thermal threshold resolution tests passed
  1406- Fidelity checks passed: MyPersistentData resolves stored thermal thresholds via the shared set-wise validator
  1407- [131] tests/untrusted_piece_c2_test.sh
```

</details>


---

<sub>6m 12s</sub>

### Copilot

The full suite is **136/137**; the sole failure is the documented structural-test issue caused by pre-existing `src/` copies under other work-order scratch directories, which I am not authorized to delete. I’ll now build baseline and candidate firmware in isolated fresh object trees, release and bench, then inspect sizes, warnings, and linkage.

---

<sub>6m 12s</sub>

### `sql`

**Advance to firmware builds**

<details>
<summary>Arguments</summary>

```json
{
  "description": "Advance to firmware builds",
  "query": "UPDATE todos SET status='done', description=description || '; full suite 136/137 with only thermal_coupling_structural_test.py blocked by pre-existing build-tmp source copies' WHERE id='run-host-tests'; UPDATE todos SET status='in_progress' WHERE id='run-device-builds'"
}
```

</details>

<details>
<summary>5 lines</summary>

```
Executed 2 statement(s):

1. UPDATE
   1 row(s) updated.

2. UPDATE
   1 row(s) updated.
```

</details>


---

<sub>6m 15s</sub>

### `bash`

**Prepare baseline and candidate build trees**

`$ mkdir -p build-tmp/WO-2026-12-21-001-stage6/app-baseline build-tmp/WO-2026-12-21-001-stage6/app-candidate && git archive 276417e | tar -x -C build-tmp/WO-2026-12-21-001-stage6/app-baseline && git archive HEAD | tar -x -C build-tmp/WO-2026-12-21-001-stage6/app-candidate && cp src/state/State_Common.h build-tmp/WO-2026-12-21-001-stage6/app-candidate/src/state/State_Common.h && printf 'baseline src: ' && git rev-parse 276417e:src && printf 'candidate tracked src: ' && git rev-parse HEAD:src && printf 'candidate State_Common: ' && shasum -a 256 src/state/State_Common.h build-tmp/WO-2026-12-21-001-stage6/app-candidate/src/state/State_Common.h`

```
baseline src: d6416235e2bccb4f0fd201bd927d2f461b9a90c3
candidate tracked src: d6416235e2bccb4f0fd201bd927d2f461b9a90c3
candidate State_Common: f1a266ec18e124914323ea981c9ba2a086a6dc39167969465946107b59525a0c  src/state/State_Common.h
f1a266ec18e124914323ea981c9ba2a086a6dc39167969465946107b59525a0c  build-tmp/WO-2026-12-21-001-stage6/app-candidate/src/state/State_Common.h
<shellId: 13 completed with exit code 0>
```


---

<sub>8m 1s</sub>

### `bash`

**Build baseline release firmware**

`$ set -o pipefail; export PATH="$HOME/.particle/toolchains/buildtools/1.1.1/bin:$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"; cd "$HOME/.particle/toolchains/deviceOS/6.6.0/main" && make -s PLATFORM=boron APPDIR="/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline" TARGET_DIR="/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline/localbuild-release" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/obj-baseline-release" 2>&1 | tee "/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/baseline-release-build.log"`

<details>
<summary>23 lines</summary>

```
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline/localbuild-release/platform_user_ram.ld ...
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline//src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
   18 | #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)"
      |  ^~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline//src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
  978 | #if MUON_HAS_TMP112
      |     ^~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'bool LocalTimeSchedule::getNextScheduledTime(LocalTimeConvert&, std::function<bool(LocalTimeScheduleItem&)>) const':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline/lib/LocalTimeRK/src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
  924 |             if (bResult && closestTime == 0 || tmpConvert.time < closestTime) {
      |                 ~~~~~~~~^~~~~~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::prevDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline/lib/LocalTimeRK/src/LocalTimeRK.cpp:1244:12: warning: unused variable 'origTime' [-Wunused-variable]
 1244 |     time_t origTime = time;
      |            ^~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::nextDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline/lib/LocalTimeRK/src/LocalTimeRK.cpp:1255:12: warning: unused variable 'origTime' [-Wunused-variable]
 1255 |     time_t origTime = time;
      |            ^~~~~~~~
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline/localbuild-release/platform_user_ram.ld ...
   text	   data	    bss	    dec	    hex	filename
 151324	   1114	   2264	 154702	  25c4e	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline/localbuild-release/app-baseline.elf
<shellId: 14 completed with exit code 0>
```

</details>


---

<sub>8m 1s</sub>

### `bash`

**Build baseline bench firmware**

`$ set -o pipefail; export PATH="$HOME/.particle/toolchains/buildtools/1.1.1/bin:$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"; cd "$HOME/.particle/toolchains/deviceOS/6.6.0/main" && make -s PLATFORM=boron APPDIR="/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline" TARGET_DIR="/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline/localbuild-bench" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/obj-baseline-bench" EXTRA_CFLAGS=-DBUILD_PROFILE_BENCH=1 2>&1 | tee "/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/baseline-bench-build.log"`

<details>
<summary>23 lines</summary>

```
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline/localbuild-bench/platform_user_ram.ld ...
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline//src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
   18 | #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)"
      |  ^~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline//src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
  978 | #if MUON_HAS_TMP112
      |     ^~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'bool LocalTimeSchedule::getNextScheduledTime(LocalTimeConvert&, std::function<bool(LocalTimeScheduleItem&)>) const':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline/lib/LocalTimeRK/src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
  924 |             if (bResult && closestTime == 0 || tmpConvert.time < closestTime) {
      |                 ~~~~~~~~^~~~~~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::prevDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline/lib/LocalTimeRK/src/LocalTimeRK.cpp:1244:12: warning: unused variable 'origTime' [-Wunused-variable]
 1244 |     time_t origTime = time;
      |            ^~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::nextDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline/lib/LocalTimeRK/src/LocalTimeRK.cpp:1255:12: warning: unused variable 'origTime' [-Wunused-variable]
 1255 |     time_t origTime = time;
      |            ^~~~~~~~
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline/localbuild-bench/platform_user_ram.ld ...
   text	   data	    bss	    dec	    hex	filename
 152296	   1114	   2512	 155922	  26112	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-baseline/localbuild-bench/app-baseline.elf
<shellId: 15 completed with exit code 0>
```

</details>


---

<sub>9m 47s</sub>

### `bash`

**Build candidate release firmware**

`$ set -o pipefail; export PATH="$HOME/.particle/toolchains/buildtools/1.1.1/bin:$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"; cd "$HOME/.particle/toolchains/deviceOS/6.6.0/main" && make -s PLATFORM=boron APPDIR="/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate" TARGET_DIR="/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-release" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/obj-candidate-release" 2>&1 | tee "/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/candidate-release-build.log"`

<details>
<summary>23 lines</summary>

```
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-release/platform_user_ram.ld ...
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate//src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
   18 | #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)"
      |  ^~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate//src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
  978 | #if MUON_HAS_TMP112
      |     ^~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'bool LocalTimeSchedule::getNextScheduledTime(LocalTimeConvert&, std::function<bool(LocalTimeScheduleItem&)>) const':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
  924 |             if (bResult && closestTime == 0 || tmpConvert.time < closestTime) {
      |                 ~~~~~~~~^~~~~~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::prevDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp:1244:12: warning: unused variable 'origTime' [-Wunused-variable]
 1244 |     time_t origTime = time;
      |            ^~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::nextDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp:1255:12: warning: unused variable 'origTime' [-Wunused-variable]
 1255 |     time_t origTime = time;
      |            ^~~~~~~~
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-release/platform_user_ram.ld ...
   text	   data	    bss	    dec	    hex	filename
 151396	   1114	   2264	 154774	  25c96	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-release/app-candidate.elf
<shellId: 16 completed with exit code 0>
```

</details>


---

<sub>9m 47s</sub>

### `bash`

**Build candidate bench firmware**

`$ set -o pipefail; export PATH="$HOME/.particle/toolchains/buildtools/1.1.1/bin:$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"; cd "$HOME/.particle/toolchains/deviceOS/6.6.0/main" && make -s PLATFORM=boron APPDIR="/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate" TARGET_DIR="/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-bench" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/obj-candidate-bench" EXTRA_CFLAGS=-DBUILD_PROFILE_BENCH=1 2>&1 | tee "/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/candidate-bench-build.log"`

<details>
<summary>23 lines</summary>

```
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-bench/platform_user_ram.ld ...
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate//src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
   18 | #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)"
      |  ^~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate//src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
  978 | #if MUON_HAS_TMP112
      |     ^~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'bool LocalTimeSchedule::getNextScheduledTime(LocalTimeConvert&, std::function<bool(LocalTimeScheduleItem&)>) const':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
  924 |             if (bResult && closestTime == 0 || tmpConvert.time < closestTime) {
      |                 ~~~~~~~~^~~~~~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::prevDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp:1244:12: warning: unused variable 'origTime' [-Wunused-variable]
 1244 |     time_t origTime = time;
      |            ^~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::nextDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp:1255:12: warning: unused variable 'origTime' [-Wunused-variable]
 1255 |     time_t origTime = time;
      |            ^~~~~~~~
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-bench/platform_user_ram.ld ...
   text	   data	    bss	    dec	    hex	filename
 152368	   1114	   2512	 155994	  2615a	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-bench/app-candidate.elf
<shellId: 17 completed with exit code 0>
```

</details>


---

<sub>9m 56s</sub>

### Copilot

The first firmware builds succeeded with no new warnings, but a final spec audit found the cap guard should explicitly exclude untrusted pieces rather than merely computing an unused epoch cap for them. I’ll tighten that condition, rerun focused tests, and rebuild the candidate in new fresh object paths; baseline results remain valid.

---

<sub>9m 56s</sub>

### `apply_patch`

<details>
<summary>Arguments</summary>

```json
"*** Begin Patch\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Common.h\n@@\n \t}\n \tconst uint32_t last = CurrentReadings::get_lastOccupancyEvent();\n-\tif (last != 0) {\n+\tif (timeValid && !piece && last != 0) {\n \t\tconst uint32_t elapsed = (uint32_t)millis() - last;\n \t\tconst time_t expiry = now - (time_t)(elapsed / 1000UL) + (time_t)(occupancyDebounceMs() / 1000UL);\n \t\tcloseAt = std::min(closeAt, expiry);\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted_piece_c2_test.sh\n@@\n-mutate \"remove the trusted debounce-expiry cap\" state/State_Common.h $'\\tconst uint32_t last = CurrentReadings::get_lastOccupancyEvent();\\n\\tif (last != 0) {\\n\\t\\tconst uint32_t elapsed = (uint32_t)millis() - last;\\n\\t\\tconst time_t expiry = now - (time_t)(elapsed / 1000UL) + (time_t)(occupancyDebounceMs() / 1000UL);\\n\\t\\tcloseAt = std::min(closeAt, expiry);\\n\\t}\\n' \"\"\n+mutate \"remove the trusted debounce-expiry cap\" state/State_Common.h $'\\tconst uint32_t last = CurrentReadings::get_lastOccupancyEvent();\\n\\tif (timeValid && !piece && last != 0) {\\n\\t\\tconst uint32_t elapsed = (uint32_t)millis() - last;\\n\\t\\tconst time_t expiry = now - (time_t)(elapsed / 1000UL) + (time_t)(occupancyDebounceMs() / 1000UL);\\n\\t\\tcloseAt = std::min(closeAt, expiry);\\n\\t}\\n' \"\"\n@@\n-mutate \"drop the zero-last guard\" state/State_Common.h \"if (last != 0) {\" \"if (true) {\"\n+mutate \"drop the zero-last guard\" state/State_Common.h \"if (timeValid && !piece && last != 0) {\" \"if (timeValid && !piece) {\"\n*** End Patch\n"
```

</details>

```
Modified 2 file(s): /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Common.h, /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted_piece_c2_test.sh
```


---

<sub>10m 10s</sub>

### `bash`

**Verify trusted-only cap and mutations**

`$ rm -rf build-tmp/WO-2026-12-21-001-stage6/untrusted_piece_c2_test && mkdir -p build-tmp/WO-2026-12-21-001-stage6/test-tmp && TMPDIR="$PWD/build-tmp/WO-2026-12-21-001-stage6/test-tmp" zsh tests/untrusted_piece_c2_test.sh`

<details>
<summary>23 lines</summary>

```
driver ok
driver and structure ok
caught: keep the B2 re-arm for an untrusted piece
caught: credit the wall span
caught: credit from the persisted wall start
caught: one-debounce fallback at boot
caught: start a trusted piece on millis()
caught: mark a trusted piece untrusted at open
caught: drop the report call
caught: reuse the old piece's start (awake open)
caught: straddler not marked at boot
caught: wake close gated on the LED again
caught: close leaves the piece start stale
caught: close leaves the piece flag set
caught: boundary reopen without the piece fields
caught: boot restore without occupancyStartMs
caught: restore start==0 check for pieces
caught: restore start>now+5 check for pieces
caught: remove the trusted debounce-expiry cap
caught: turn the trusted debounce cap into a floor
caught: drop the zero-last guard
untrusted_piece_c2_test: piece paths, trusted debounce-expiry caps and all mutations detected
<shellId: 19 completed with exit code 0>
```

</details>


---

<sub>10m 30s</sub>

### `bash`

**Rerun related host tests**

`$ mkdir -p build-tmp/WO-2026-12-21-001-stage6/test-tmp && TMPDIR="$PWD/build-tmp/WO-2026-12-21-001-stage6/test-tmp" zsh tests/occupancy_report_by_mode_test.sh >/dev/null && TMPDIR="$PWD/build-tmp/WO-2026-12-21-001-stage6/test-tmp" zsh tests/occupancy_session_restart_test.sh && TMPDIR="$PWD/build-tmp/WO-2026-12-21-001-stage6/test-tmp" python3 tests/daily_cleanup_boundary_test.py`

```
Occupancy session restart test passed (mid-session restart credited and capped, untrusted clock keeps the session open)
daily_cleanup_boundary_test: source fidelity and acceptance-model checks passed
<shellId: 20 completed with exit code 0>
```


---

<sub>10m 1s</sub>

### `bash`

**Recheck budget and unchanged piece branch**

`$ git --no-pager diff 276417e --numstat -- src/ && git --no-pager diff --check && git show 276417e:src/state/State_Common.h | sed -n '/if (piece) {/,/} else if (timeValid/p' > build-tmp/WO-2026-12-21-001-stage6/base-piece-branch.txt && sed -n '/if (piece) {/,/} else if (timeValid/p' src/state/State_Common.h > build-tmp/WO-2026-12-21-001-stage6/candidate-piece-branch.txt && cmp build-tmp/WO-2026-12-21-001-stage6/base-piece-branch.txt build-tmp/WO-2026-12-21-001-stage6/candidate-piece-branch.txt`

```
6	0	src/state/State_Common.h
<shellId: 18 completed with exit code 0>
```


---

<sub>10m 34s</sub>

### `bash`

**Refresh final candidate build source**

`$ cp src/state/State_Common.h build-tmp/WO-2026-12-21-001-stage6/app-candidate/src/state/State_Common.h && shasum -a 256 src/state/State_Common.h build-tmp/WO-2026-12-21-001-stage6/app-candidate/src/state/State_Common.h`

```
11b06b1bb3bc20bba28667bacd3a5f998ff8ce2596fa986692e199bafd27972f  src/state/State_Common.h
11b06b1bb3bc20bba28667bacd3a5f998ff8ce2596fa986692e199bafd27972f  build-tmp/WO-2026-12-21-001-stage6/app-candidate/src/state/State_Common.h
<shellId: 21 completed with exit code 0>
```


---

<sub>12m 19s</sub>

### `bash`

**Build final candidate release**

`$ set -o pipefail; export PATH="$HOME/.particle/toolchains/buildtools/1.1.1/bin:$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"; cd "$HOME/.particle/toolchains/deviceOS/6.6.0/main" && make -s PLATFORM=boron APPDIR="/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate" TARGET_DIR="/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-final-release" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/obj-final-candidate-release" 2>&1 | tee "/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/final-candidate-release-build.log"`

<details>
<summary>23 lines</summary>

```
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-final-release/platform_user_ram.ld ...
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate//src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
   18 | #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)"
      |  ^~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate//src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
  978 | #if MUON_HAS_TMP112
      |     ^~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'bool LocalTimeSchedule::getNextScheduledTime(LocalTimeConvert&, std::function<bool(LocalTimeScheduleItem&)>) const':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
  924 |             if (bResult && closestTime == 0 || tmpConvert.time < closestTime) {
      |                 ~~~~~~~~^~~~~~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::prevDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp:1244:12: warning: unused variable 'origTime' [-Wunused-variable]
 1244 |     time_t origTime = time;
      |            ^~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::nextDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp:1255:12: warning: unused variable 'origTime' [-Wunused-variable]
 1255 |     time_t origTime = time;
      |            ^~~~~~~~
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-final-release/platform_user_ram.ld ...
   text	   data	    bss	    dec	    hex	filename
 151404	   1114	   2264	 154782	  25c9e	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-final-release/app-candidate.elf
<shellId: 23 completed with exit code 0>
```

</details>


---

<sub>12m 19s</sub>

### `bash`

**Build final candidate bench**

`$ set -o pipefail; export PATH="$HOME/.particle/toolchains/buildtools/1.1.1/bin:$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"; cd "$HOME/.particle/toolchains/deviceOS/6.6.0/main" && make -s PLATFORM=boron APPDIR="/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate" TARGET_DIR="/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-final-bench" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/obj-final-candidate-bench" EXTRA_CFLAGS=-DBUILD_PROFILE_BENCH=1 2>&1 | tee "/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/final-candidate-bench-build.log"`

<details>
<summary>23 lines</summary>

```
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-final-bench/platform_user_ram.ld ...
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate//src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
   18 | #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)"
      |  ^~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate//src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
  978 | #if MUON_HAS_TMP112
      |     ^~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'bool LocalTimeSchedule::getNextScheduledTime(LocalTimeConvert&, std::function<bool(LocalTimeScheduleItem&)>) const':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
  924 |             if (bResult && closestTime == 0 || tmpConvert.time < closestTime) {
      |                 ~~~~~~~~^~~~~~~~~~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::prevDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp:1244:12: warning: unused variable 'origTime' [-Wunused-variable]
 1244 |     time_t origTime = time;
      |            ^~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp: In member function 'void LocalTimeConvert::nextDay(LocalTimeHMS)':
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/lib/LocalTimeRK/src/LocalTimeRK.cpp:1255:12: warning: unused variable 'origTime' [-Wunused-variable]
 1255 |     time_t origTime = time;
      |            ^~~~~~~~
Creating /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-final-bench/platform_user_ram.ld ...
   text	   data	    bss	    dec	    hex	filename
 152376	   1114	   2512	 156002	  26162	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-final-bench/app-candidate.elf
<shellId: 22 completed with exit code 0>
```

</details>


---

<sub>12m 23s</sub>

### `bash`

**Verify linked occupancy callers**

`$ export PATH="$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"; arm-none-eabi-nm -C build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-final-release/app-candidate.elf | grep -E ' (updateOccupancyState\(\)|processSleepWakeEvent\(|handleIdleState\(\))'`

<details>
<summary>9 lines</summary>

```
000c280c T handleIdleState()
000c2dc4 T updateOccupancyState()
000c2f68 T processSleepWakeEvent(bool)
2003d518 d handleIdleState()::lastQueueDepth
2003d51c d handleIdleState()::lastTimeDiagKey
2003dc4c b handleIdleState()::idleCeilingStartMs
2003dc50 b handleIdleState()::lastScheduledSample
2003dc58 b handleIdleState()::enableAttemptedThisOpenWindow
<shellId: 25 completed with exit code 0>
```

</details>


---

<sub>12m 23s</sub>

### `rg`

**closeOccupancySessionSafely\\(**

`"closeOccupancySessionSafely\(" (src/state/State_Modes.cpp, src/state/State_Idle.cpp, src/state/State_Report.cpp)`

```
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Report.cpp:55:      closeOccupancySessionSafely("daily-cleanup", boundary);
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Idle.cpp:52:        const OccupancyCloseResult closeResult = closeOccupancySessionSafely("idle");
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Modes.cpp:127:    const OccupancyCloseResult closeResult = closeOccupancySessionSafely("modes");
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Modes.cpp:151:      const OccupancyCloseResult closeResult = closeOccupancySessionSafely("sleep");
```


---

<sub>12m 23s</sub>

### `bash`

**Compare baseline and candidate warnings**

`$ for kind in baseline-release baseline-bench final-candidate-release final-candidate-bench; do log="build-tmp/WO-2026-12-21-001-stage6/${kind}-build.log"; printf '\n%s warnings:\n' "$kind"; grep 'warning:' "$log" | sed 's#^.*/src/#src/#; s#^.*/lib/#lib/#' || true; done`

<details>
<summary>25 lines</summary>

```
baseline-release warnings:
src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
src/LocalTimeRK.cpp:1244:12: warning: unused variable 'origTime' [-Wunused-variable]
src/LocalTimeRK.cpp:1255:12: warning: unused variable 'origTime' [-Wunused-variable]

baseline-bench warnings:
src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
src/LocalTimeRK.cpp:1244:12: warning: unused variable 'origTime' [-Wunused-variable]
src/LocalTimeRK.cpp:1255:12: warning: unused variable 'origTime' [-Wunused-variable]

final-candidate-release warnings:
src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
src/LocalTimeRK.cpp:1244:12: warning: unused variable 'origTime' [-Wunused-variable]
src/LocalTimeRK.cpp:1255:12: warning: unused variable 'origTime' [-Wunused-variable]

final-candidate-bench warnings:
src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
src/LocalTimeRK.cpp:1244:12: warning: unused variable 'origTime' [-Wunused-variable]
src/LocalTimeRK.cpp:1255:12: warning: unused variable 'origTime' [-Wunused-variable]
<shellId: 24 completed with exit code 0>
```

</details>


---

<sub>12m 23s</sub>

### `bash`

**Summarize firmware sizes**

`$ export PATH="$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"; arm-none-eabi-size build-tmp/WO-2026-12-21-001-stage6/app-baseline/localbuild-release/app-baseline.elf build-tmp/WO-2026-12-21-001-stage6/app-baseline/localbuild-bench/app-baseline.elf build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-final-release/app-candidate.elf build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-final-bench/app-candidate.elf`

<details>
<summary>6 lines</summary>

```
   text	   data	    bss	    dec	    hex	filename
 151324	   1114	   2264	 154702	  25c4e	build-tmp/WO-2026-12-21-001-stage6/app-baseline/localbuild-release/app-baseline.elf
 152296	   1114	   2512	 155922	  26112	build-tmp/WO-2026-12-21-001-stage6/app-baseline/localbuild-bench/app-baseline.elf
 151404	   1114	   2264	 154782	  25c9e	build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-final-release/app-candidate.elf
 152376	   1114	   2512	 156002	  26162	build-tmp/WO-2026-12-21-001-stage6/app-candidate/localbuild-final-bench/app-candidate.elf
<shellId: 26 completed with exit code 0>
```

</details>


---

<sub>12m 30s</sub>

### Copilot

Final candidate builds are clean relative to baseline: both release and bench add **80 bytes text**, with unchanged data/BSS and identical warning sets; all three inlined callers are present in the release ELF. I’ll perform one final complete host-suite run after removing only this work order’s build copies, then capture the final diff/status and clean its scratch artifacts.

---

<sub>16m 30s</sub>

### `bash`

**Run final complete host suite**

`$ rm -rf build-tmp/WO-2026-12-21-001-stage6/app-baseline build-tmp/WO-2026-12-21-001-stage6/app-candidate build-tmp/WO-2026-12-21-001-stage6/obj-baseline-release build-tmp/WO-2026-12-21-001-stage6/obj-baseline-bench build-tmp/WO-2026-12-21-001-stage6/obj-candidate-release build-tmp/WO-2026-12-21-001-stage6/obj-candidate-bench build-tmp/WO-2026-12-21-001-stage6/obj-final-candidate-release build-tmp/WO-2026-12-21-001-stage6/obj-final-candidate-bench build-tmp/WO-2026-12-21-001-stage6/untrusted_piece_c2_test && mkdir -p build-tmp/WO-2026-12-21-001-stage6/final-suite-tmp && : > build-tmp/WO-2026-12-21-001-stage6/final-host-suite.log && total=0; passed=0; failed=0; while IFS= read -r test; do total=$((total+1)); printf '[%03d] %s\n' "$total" "$test" >> build-tmp/WO-2026-12-21-001-stage6/final-host-suite.log; if [[ "$test" == *.sh ]]; then runner=(zsh "$test"); else runner=(python3 "$test"); fi; if TMPDIR="$PWD/build-tmp/WO-2026-12-21-001-stage6/final-suite-tmp" "${runner[@]}" >> build-tmp/WO-2026-12-21-001-stage6/final-host-suite.log 2>&1; then passed=$((passed+1)); else failed=$((failed+1)); printf 'FAILED: %s\n' "$test" | tee -a build-tmp/WO-2026-12-21-001-stage6/final-host-suite.log; fi; done < <(find tests -maxdepth 1 -type f \( -name '*.sh' -o -name '*.py' \) | sort); printf 'RESULT: %d/%d passed; %d failed\n' "$passed" "$total" "$failed" | tee -a build-tmp/WO-2026-12-21-001-stage6/final-host-suite.log; if (( failed > 0 )); then grep '^FAILED:' build-tmp/WO-2026-12-21-001-stage6/final-host-suite.log; exit 1; fi`

```
FAILED: tests/thermal_coupling_structural_test.py
RESULT: 136/137 passed; 1 failed
FAILED: tests/thermal_coupling_structural_test.py
<shellId: 27 completed with exit code 1>
```


---

<sub>16m 35s</sub>

### `bash`

**Capture final diff and status**

`$ git --no-pager diff 276417e --numstat -- src/ tests/ docs/ && printf '\nWorking-tree diff:\n' && git --no-pager diff --stat && printf '\nStatus:\n' && git --no-pager status --short --branch && printf '\nDiff check:\n' && git --no-pager diff --check`

<details>
<summary>16 lines</summary>

```
32	0	docs/work-orders/WO-2026-12-21-001-stage6-copilot-dispatch.md
6	0	src/state/State_Common.h
4	4	tests/occupancy_report_by_mode_test.cpp
61	5	tests/untrusted_piece_c2_test.sh

Working-tree diff:
 src/state/State_Common.h                |  6 +++
 tests/occupancy_report_by_mode_test.cpp |  8 ++--
 tests/untrusted_piece_c2_test.sh        | 66 ++++++++++++++++++++++++++++++---
 3 files changed, 71 insertions(+), 9 deletions(-)

Status:
## wo/2026-12-21-001-credit-to-debounce-expiry
 M src/state/State_Common.h
 M tests/occupancy_report_by_mode_test.cpp
 M tests/untrusted_piece_c2_test.sh

Diff check:
<shellId: 28 completed with exit code 0>
```

</details>


---

<sub>16m 35s</sub>

### `rg`

**FAIL: readTmp112TemperatureC|RESULT:**

`"FAIL: readTmp112TemperatureC|RESULT:" (build-tmp/WO-2026-12-21-001-stage6/final-host-suite.log)`

```
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/final-host-suite.log:1402:FAIL: readTmp112TemperatureC() is referenced from outside SensorManager.h/.cpp: ['/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-09-001-stage6/basesrc/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-896/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/base/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/host-tree/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/work/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-895/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/base/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/new/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6-r2/copy/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-09-001-stage6/basesrc/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-896/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/base/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/host-tree/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/work/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-895/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/base/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/new/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6-r2/copy/src/sensors/SensorManager.h']
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-21-001-stage6/final-host-suite.log:1460:RESULT: 136/137 passed; 1 failed
```


---

<sub>16m 35s</sub>

### `bash`

**Review final implementation diff**

`$ git --no-pager diff -- src/state/State_Common.h tests/untrusted_piece_c2_test.sh tests/occupancy_report_by_mode_test.cpp | sed -n '1,260p'`

<details>
<summary>152 lines</summary>

```diff
diff --git a/src/state/State_Common.h b/src/state/State_Common.h
index 4a7840e..5efa736 100644
--- a/src/state/State_Common.h
+++ b/src/state/State_Common.h
@@ -388,6 +388,12 @@ inline OccupancyCloseResult closeOccupancySessionSafely(const char *path, time_t
 		session.occupancySessionBootAnchor = 0;
 		closeAt = std::min(closeAt, std::min(bootEpoch, anchor + (time_t)(occupancyDebounceMs() / 1000UL)));
 	}
+	const uint32_t last = CurrentReadings::get_lastOccupancyEvent();
+	if (timeValid && !piece && last != 0) {
+		const uint32_t elapsed = (uint32_t)millis() - last;
+		const time_t expiry = now - (time_t)(elapsed / 1000UL) + (time_t)(occupancyDebounceMs() / 1000UL);
+		closeAt = std::min(closeAt, expiry);
+	}
 	const uint32_t previousTotal = CurrentReadings::get_totalOccupiedSeconds();
 	result.totalSeconds = previousTotal;
 
diff --git a/tests/occupancy_report_by_mode_test.cpp b/tests/occupancy_report_by_mode_test.cpp
index ab8e9b8..c760eaa 100644
--- a/tests/occupancy_report_by_mode_test.cpp
+++ b/tests/occupancy_report_by_mode_test.cpp
@@ -766,7 +766,7 @@ void testEndsAtClose() {
 
     // closeHour == 24: the session carried across midnight starts at the boundary (start == boundary). Detections
     // 00:00-06:00 are ignored and it ends on its debounce with normal credit: debounce expiry minus the boundary.
-    constexpr time_t kExpirySec = (kDebounceMs + 1000) / 1000;
+    constexpr time_t kExpirySec = kDebounceMs / 1000;
     armClosed(m, Clock::Openness::Closed);
     CurrentReadings::set_occupied(true);
     CurrentReadings::set_occupancyStartTime(DailyBoundary::boundaryValue);
@@ -778,7 +778,7 @@ void testEndsAtClose() {
     CHECK_MODE(m, CurrentReadings::get_lastOccupancyEvent() == millisValue && CurrentReadings::get_occupied(),
                "close: close 24: a detection does not extend the carried session");
     millisValue += kDebounceMs + 1000;
-    Time.nowValue += kExpirySec;
+    Time.nowValue += (kDebounceMs + 1000) / 1000;
     ledOn = true;
     ledRemainingSec = 0;
     loopOnce();
@@ -816,8 +816,8 @@ void testEndsAtClose() {
       openAtCloseDebounceExpired();
       Time.nowValue += (kDebounceMs + 1000) / 1000;
       loopOnce();
-      CHECK_MODE(m, !CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 600 + (kDebounceMs + 1000) / 1000,
-                 std::string("close: ") + who + ": the debounce close is not clamped");
+      CHECK_MODE(m, !CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 600 + kDebounceMs / 1000,
+                 std::string("close: ") + who + ": the debounce close is capped at its expiry");
     }
   }
 }
diff --git a/tests/untrusted_piece_c2_test.sh b/tests/untrusted_piece_c2_test.sh
index de07526..fb9c92a 100644
--- a/tests/untrusted_piece_c2_test.sh
+++ b/tests/untrusted_piece_c2_test.sh
@@ -5,15 +5,16 @@
 # The REAL closeOccupancySessionSafely(), debounceRemainingMs() and
 # updateOccupancyState() are extracted from the sources and driven against
 # fakes: the Dev-09 replay (23-24 Oct), the reboot straddler (post-boot part
-# only), a piece that keeps millis() when trust returns, a trusted piece that is
-# unchanged, a fresh piece after each close (both piece fields cleared at close
-# and set by every open path), and no wall-start check on a piece. The piece-open and boot sites
+# only), a piece that keeps millis() when trust returns, trusted-piece debounce
+# expiry caps (including millis() wrap and the existing earlier caps), a fresh
+# piece after each close (both piece fields cleared at close and set by every
+# open path), and no wall-start check on a piece. The piece-open and boot sites
 # (not drivable without the whole application) are exact-text checks. Every
 # mutation in the WO must fail this test.
 set -euo pipefail
 
 repo_root="${0:A:h:h}"
-work="$repo_root/build-tmp/wo-2026-11-03-006-stage6-r2/c2_test"
+work="$repo_root/build-tmp/WO-2026-12-21-001-stage6/untrusted_piece_c2_test"
 mkdir -p "$work"
 src="$repo_root/src"
 
@@ -177,6 +178,15 @@ void world(uint32_t set1) {
   DailyBoundary::boundary = 0; SystemConfig::SensorSettings::set1 = set1; g_millis = 7000000; g_now = 1792000000;
   state = IDLE_STATE; reports = 0; unoccupied = 0;
 }
+void trusted_session(time_t start, time_t now, uint32_t last, uint32_t current) {
+  world(300000);
+  Clock::trusted = true;
+  CurrentReadings::occupied = true;
+  CurrentReadings::occupancyStartTime = start;
+  CurrentReadings::lastEvt = last;
+  g_now = now;
+  g_millis = current;
+}
 // A pulsed session: PIR every 30 s for `pulses` pulses, then the debounce runs out.
 void session_of(int pulses) { for (int i = 0; i < pulses; ++i) { pir(); run(30); } }
 
@@ -270,6 +280,45 @@ void testTrustedPieceUnchanged() {
   assert(Log.count("untrusted piece") == 0);
 }
 
+void testTrustedCloseCapsAtDebounceExpiry() {
+  trusted_session(1000, 1570, 370000, 670000);
+  const OccupancyCloseResult onTime = closeOccupancySessionSafely("on-time");
+  assert(onTime.valid && onTime.sessionSeconds == 570);
+
+  trusted_session(1000, 1605, 370000, 705000);
+  const OccupancyCloseResult late = closeOccupancySessionSafely("late");
+  assert(late.valid && late.sessionSeconds == 570);
+
+  trusted_session(1000, 1500, 370000, 600000);
+  const OccupancyCloseResult early = closeOccupancySessionSafely("early");
+  assert(early.valid && early.sessionSeconds == 500);
+}
+
+void testEarlierTrustedCapsStillWin() {
+  trusted_session(1000, 1605, 170000, 505000);
+  session.occupancySessionBootAnchor = 1200;
+  const OccupancyCloseResult boot = closeOccupancySessionSafely("boot");
+  assert(boot.valid && boot.sessionSeconds == 100);
+
+  trusted_session(1000, 1605, 370000, 705000);
+  Clock::open = Clock::Openness::Closed;
+  DailyBoundary::boundary = 1500;
+  const OccupancyCloseResult boundary = closeOccupancySessionSafely("daily-cleanup");
+  assert(boundary.valid && boundary.sessionSeconds == 500);
+}
+
+void testZeroLastEventSkipsCap() {
+  trusted_session(1000, 1605, 0, 705000);
+  const OccupancyCloseResult r = closeOccupancySessionSafely("zero-last");
+  assert(r.valid && r.sessionSeconds == 605);
+}
+
+void testTrustedCapAcrossMillisWrap() {
+  trusted_session(1000, 1605, 4294634296UL, 2000);
+  const OccupancyCloseResult r = closeOccupancySessionSafely("wrap");
+  assert(r.valid && r.sessionSeconds == 570);
+}
+
 // Close clears both piece fields; the boundary reopen (a trusted piece) and a fresh open set them.
 void testClosedPieceClearsFieldsAndReopenSetsThem() {
   world(300000);
@@ -346,6 +395,10 @@ int main() {
   testRebootStraddlerCreditsPostBootOnly();
   testPieceOpenedUntrustedKeepsMillisWhenTrustReturns();
   testTrustedPieceUnchanged();
+  testTrustedCloseCapsAtDebounceExpiry();
+  testEarlierTrustedCapsStillWin();
+  testZeroLastEventSkipsCap();
+  testTrustedCapAcrossMillisWrap();
   testClosedPieceClearsFieldsAndReopenSetsThem();
   testPieceIgnoresWallStartChecks();
   testNextPieceStartsClean();
@@ -410,5 +463,8 @@ mutate "boundary reopen without the piece fields" state/State_Report.cpp "
 mutate "boot restore without occupancyStartMs" Generalized-Core-Counter.cpp " session.occupancyStartMs = millis();  // straddler" "  // straddler"
 mutate "restore start==0 check for pieces" state/State_Common.h "bool invalid = !piece && (!timeValid || start == 0);" "bool invalid = (!timeValid && !piece) || start == 0;"
 mutate "restore start>now+5 check for pieces" state/State_Common.h "if (!piece && timeValid && start > now + 5) {" "if (timeValid && start > now + 5) {"
+mutate "remove the trusted debounce-expiry cap" state/State_Common.h $'\tconst uint32_t last = CurrentReadings::get_lastOccupancyEvent();\n\tif (timeValid && !piece && last != 0) {\n\t\tconst uint32_t elapsed = (uint32_t)millis() - last;\n\t\tconst time_t expiry = now - (time_t)(elapsed / 1000UL) + (time_t)(occupancyDebounceMs() / 1000UL);\n\t\tcloseAt = std::min(closeAt, expiry);\n\t}\n' ""
+mutate "turn the trusted debounce cap into a floor" state/State_Common.h "closeAt = std::min(closeAt, expiry);" "closeAt = std::max(closeAt, expiry);"
+mutate "drop the zero-last guard" state/State_Common.h "if (timeValid && !piece && last != 0) {" "if (timeValid && !piece) {"
 
-print "untrusted_piece_c2_test: Dev-09 replay, straddler, trust-return, trusted-unchanged and all mutations detected"
+print "untrusted_piece_c2_test: piece paths, trusted debounce-expiry caps and all mutations detected"
<shellId: 29 completed with exit code 0>
```

</details>


---

<sub>16m 37s</sub>

### `sql`

**Complete validation tracking**

<details>
<summary>Arguments</summary>

```json
{
  "description": "Complete validation tracking",
  "query": "UPDATE todos SET status='done' WHERE id='run-device-builds'; UPDATE todos SET status='in_progress' WHERE id='report-results'; UPDATE todos SET status='done' WHERE id='report-results'"
}
```

</details>

<details>
<summary>7 lines</summary>

```
Executed 3 statement(s):

1. UPDATE
   1 row(s) updated.

2. UPDATE
   1 row(s) updated.

3. UPDATE
   1 row(s) updated.
```

</details>


---

<sub>16m 39s</sub>

### `bash`

**Clean work-order scratch and verify status**

`$ rm -rf build-tmp/WO-2026-12-21-001-stage6 && git --no-pager status --short --branch && test ! -e build-tmp/WO-2026-12-21-001-stage6`

```
## wo/2026-12-21-001-credit-to-debounce-expiry
 M src/state/State_Common.h
 M tests/occupancy_report_by_mode_test.cpp
 M tests/untrusted_piece_c2_test.sh
<shellId: 30 completed with exit code 0>
```


---

<sub>16m 45s</sub>

### Copilot

Implemented the debounce-expiry cap in `closeOccupancySessionSafely()` and extended real-source host coverage. No commits, pushes, merges, releases, persisted fields, signature changes, or stubs.

- **Model:** GPT-5.6 Sol (`gpt-5.6-sol`), medium reasoning.
- **Focused tests:** Passed. Removing cap, changing `min` to `max`, and removing `last == 0` guard were each detected.
- **Full host suite:** `136/137`; only `thermal_coupling_structural_test.py` failed because of pre-existing source copies under other `build-tmp/` work orders.
- **Device OS 6.6.0 Boron builds:** Passed with no new warnings.
  - Baseline release: `151324/1114/2264` text/data/BSS
  - Candidate release: `151404/1114/2264`
  - Baseline bench: `152296/1114/2512`
  - Candidate bench: `152376/1114/2512`
- **Linkage:** `handleIdleState()`, `updateOccupancyState()`, and `processSleepWakeEvent(bool)` present in the release ELF.
- **Diff from `276417e`:** docs `+32`; source `+6`; tests `+65/-9`.
- Updated `occupancy_report_by_mode_test.cpp` because it previously expected credit through the one-second-late close rather than exact debounce expiry.
- Untrusted-piece branch verified byte-identical; scratch artifacts removed.

---

<sub>Generated by [GitHub Copilot CLI](https://github.com/features/copilot/cli)</sub>
