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
	const uint32_t last = CurrentReadings::get_lastOccupancyEvent();
	if (timeValid && !piece && last != 0) {
		const uint32_t elapsed = (uint32_t)millis() - last;
		const time_t expiry = now - (time_t)(elapsed / 1000UL) + (time_t)(occupancyDebounceMs() / 1000UL);
		closeAt = std::min(closeAt, expiry);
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
