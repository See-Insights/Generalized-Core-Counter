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
int isTrustedCalls = 0;
Openness opennessValue = Openness::Open;
bool isTimeValid() { return true; }
bool isTrusted() {
  ++isTrustedCalls;
  return trusted;
}
Openness openness() { return opennessValue; }
}  // namespace Clock

// WO-2026-10-29-002: the last close boundary, as DailyBoundary::check() reports it.
namespace DailyBoundary {
bool dueValue = false;
time_t boundaryValue = 0;
bool trustAfterCheck = false;
Result check(time_t) {
  const Result result = {dueValue, boundaryValue, 0};
  if (trustAfterCheck) Clock::trusted = true;
  return result;
}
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
void signalLED(bool on, uint32_t ms) {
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
  if (!disconnectRequested && teardownWanted) {
    disconnectRequested = true;
    return false;
  }
  disconnectRequested = false;
  return true;
}
// model: System.sleep() returning to the wake processing.
void modelSleep() { sleepReached = true; }

// model: the cloud-ops gate ("Only wait for cloud operations *before*
// requesting disconnect"). Like the real gate it starts its timer on the first
// pass, waits while under budget, and gives up (resetting the timer) once the
// budget has elapsed.
struct { unsigned long cloudSyncStartMs = 0; } cloudGate;
bool gateWanted = false;
bool gateTimedOut = false;
unsigned long gateElapsedMs = 0;
const unsigned long kGateBudgetMs = 30000;
bool modelGate() {
  if (!gateWanted || disconnectRequested) return true;
  if (cloudGate.cloudSyncStartMs == 0) cloudGate.cloudSyncStartMs = millis();
  gateElapsedMs = millis() - cloudGate.cloudSyncStartMs;
  if (gateElapsedMs < kGateBudgetMs) return false;
  gateTimedOut = true;
  cloudGate.cloudSyncStartMs = 0;
  return true;
}

void sleepPass() {
  sleepReached = false;
  wakeFellThrough = false;
  const bool pirWake = (wakeKind == WAKE_PIR);
  const bool timerWake = (wakeKind == WAKE_TIMER);
  (void)pirWake;
  (void)timerWake;
#include "sleep_pass.inc"
  wakeFellThrough = true;
}

// ----- Report: the real order of handleReportingState() ------------------------
int publishCount = 0;
bool flagAtPublish = false;
// model: publishData() queues the payload from the current readings.
void modelPublish() {
  ++publishCount;
  flagAtPublish = session.occupancyChangeTriggered;
}

void reportPass() {
  const time_t now = Time.now();
  bool forceConnectForLongTermWebhook = false;
  (void)forceConnectForLongTermWebhook;
  const bool due = false;                                       // model: no daily close on these passes
  const struct { bool cadenceDue; } reportingPolicy = {false};  // model: the cadence is not due
#include "report_pass.inc"
}

// One main-loop pass: the state switch, then the centralized sensor handler.
void loopOnce() {
  oldState = state;
  switch (state) {
    case IDLE_STATE: idleHead(); break;
    case REPORTING_STATE: reportPass(); break;
    case SLEEPING_STATE: sleepPass(); break;
    default: break;
  }
  handleOccupancyMode();
}

namespace {

constexpr uint8_t kConnected = SystemConfig::CONNECTED;
constexpr uint8_t kIntermittent = SystemConfig::INTERMITTENT;
constexpr uint8_t kDisconnected = SystemConfig::DISCONNECTED;
constexpr uint8_t kKeepAlive = SystemConfig::INTERMITTENT_KEEP_ALIVE;

struct ModeCase {
  const char *name;
  uint8_t configured;
  bool lowBattery;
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
  Clock::isTrustedCalls = 0;
  Clock::opennessValue = Clock::Openness::Open;
  DailyBoundary::dueValue = false;
  DailyBoundary::boundaryValue = 0;
  DailyBoundary::trustAfterCheck = false;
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
  gateWanted = false;
  gateTimedOut = false;
  gateElapsedMs = 0;
  publishCount = 0;
  flagAtPublish = false;
  Particle.connectedValue = false;
}

// An open session whose debounce has just run out.
void occupiedPastDebounce(State where) {
  CurrentReadings::set_occupied(true);
  CurrentReadings::set_occupancyStartTime(Time.nowValue - 600);
  CurrentReadings::set_lastOccupancyEvent(millisValue);
  millisValue += kDebounceMs + 1000;
  Time.nowValue += (kDebounceMs + 1000) / 1000;
  ledOn = true;
  ledRemainingSec = 0;
  state = where;
  oldState = where;
}

bool wentTo(const char *reason) {
  return std::find(reasons.begin(), reasons.end(), reason) != reasons.end();
}

bool anyOccupancyReport() {
  return wentTo("occupancy change") || wentTo("occupancy cleared") || wentTo("occupancy transition") ||
         wentTo("occupancy change pending") || wentTo("sleep-occupancy-debounce-report") ||
         wentTo("sleep-pir-occupancy-report");
}

std::string label(const ModeCase &m, const std::string &what) { return std::string(m.name) + ": " + what; }

#define CHECK_MODE(m, cond, what) CHECK(cond, label(m, what))

// --- The rule table: awake path -------------------------------------------------
void testAwakeStart() {
  for (const ModeCase &m : kModes) {
    arm(m);
    sensorEvent = true;
    loopOnce();
    CHECK_MODE(m, CurrentReadings::get_occupied(), "awake start: the session opens");
    if (m.reportsNow) {
      CHECK_MODE(m, state == REPORTING_STATE && wentTo("occupancy change"), "awake start: goes to REPORTING right away");
      CHECK_MODE(m, session.occupancyChangeTriggered, "awake start: flag set for the report");
    } else {
      CHECK_MODE(m, state == IDLE_STATE && !anyOccupancyReport(), "awake start: no immediate report");
      CHECK_MODE(m, !session.occupancyChangeTriggered, "awake start: no flag set");
    }
  }
}

void testAwakeEnd() {
  for (const ModeCase &m : kModes) {
    arm(m);
    occupiedPastDebounce(IDLE_STATE);
    loopOnce();
    CHECK_MODE(m, !CurrentReadings::get_occupied(), "awake end: the session closes");
    if (m.reportsNow) {
      CHECK_MODE(m, state == REPORTING_STATE && wentTo("occupancy transition"), "awake end: goes to REPORTING right away");
    } else {
      CHECK_MODE(m, state == IDLE_STATE && !anyOccupancyReport(), "awake end: no immediate report");
      CHECK_MODE(m, !session.occupancyChangeTriggered, "awake end: no flag set");
    }
  }
}

// A change the main-loop handler latches outside Idle goes out from the first Idle pass.
void testAwakeLatchedOutsideIdle() {
  for (const ModeCase &m : kModes) {
    arm(m);
    state = CONNECTING_STATE;
    sensorEvent = true;
    loopOnce();
    sensorEvent = false;
    CHECK_MODE(m, state == CONNECTING_STATE, "latched start: no transition outside Idle");
    CHECK_MODE(m, session.occupancyChangeTriggered == m.reportsNow, "latched start: flag follows the rule");
    state = IDLE_STATE;
    reasons.clear();
    loopOnce();
    if (m.reportsNow) {
      CHECK_MODE(m, state == REPORTING_STATE && wentTo("occupancy change pending"),
                 "latched start: the first Idle pass goes to REPORTING");
    } else {
      CHECK_MODE(m, state == IDLE_STATE && !anyOccupancyReport(), "latched start: Idle does not report");
    }

    arm(m);
    occupiedPastDebounce(CONNECTING_STATE);
    loopOnce();
    CHECK_MODE(m, state == CONNECTING_STATE, "latched end: no transition outside Idle");
    CHECK_MODE(m, session.occupancyChangeTriggered == m.reportsNow, "latched end: flag follows the rule");
    state = IDLE_STATE;
    reasons.clear();
    loopOnce();
    if (m.reportsNow) {
      CHECK_MODE(m, state == REPORTING_STATE && wentTo("occupancy change pending"),
                 "latched end: the first Idle pass goes to REPORTING");
    } else {
      CHECK_MODE(m, state == IDLE_STATE && !anyOccupancyReport(), "latched end: Idle does not report");
    }
  }
}

// --- The rule table: wake-from-sleep path ---------------------------------------
// WAKE_OTHER isolates the wake blocks from the timer-wake decision below them.
void testWakeStart() {
  for (const ModeCase &m : kModes) {
    arm(m);
    state = SLEEPING_STATE;
    wakeKind = WAKE_PIR;
    sleepPass();
    CHECK_MODE(m, CurrentReadings::get_occupied(), "wake start: the session opens");
    if (m.reportsNow) {
      CHECK_MODE(m, state == REPORTING_STATE && wentTo("sleep-pir-occupancy-report"),
                 "wake start: goes to REPORTING right away");
    } else {
      CHECK_MODE(m, state == SLEEPING_STATE && wakeFellThrough && !anyOccupancyReport(), "wake start: no immediate report");
      CHECK_MODE(m, !session.occupancyChangeTriggered, "wake start: no flag set");
    }
  }
}

void testWakeEnd() {
  for (const ModeCase &m : kModes) {
    arm(m);
    occupiedPastDebounce(SLEEPING_STATE);
    wakeKind = WAKE_OTHER;
    sleepPass();
    CHECK_MODE(m, !CurrentReadings::get_occupied(), "wake end: the session closes");
    if (m.reportsNow) {
      CHECK_MODE(m, state == REPORTING_STATE && wentTo("sleep-occupancy-debounce-report"),
                 "wake end: goes to REPORTING right away");
    } else {
      CHECK_MODE(m, state == SLEEPING_STATE && wakeFellThrough && !anyOccupancyReport(), "wake end: no immediate report");
      CHECK_MODE(m, !session.occupancyChangeTriggered, "wake end: no flag set");
    }
  }
}

// WO-2026-10-22-001: a PIR wake whose LED timer ran out. processSleepWakeEvent() closes the session first
// and processes the PIR event after it, so a reporting mode reports the close, and any other mode opens a
// new session at the wake's time.
void testWakePirAfterEnd() {
  for (const ModeCase &m : kModes) {
    arm(m);
    occupiedPastDebounce(SLEEPING_STATE);
    const time_t before = CurrentReadings::get_occupancyStartTime();
    wakeKind = WAKE_PIR;
    sleepPass();
    if (m.reportsNow) {
      CHECK_MODE(m, state == REPORTING_STATE && wentTo("sleep-occupancy-debounce-report") && !wentTo("sleep-pir-occupancy-report"),
                 "wake pir+end: the close reports before the PIR event is processed");
    } else {
      CHECK_MODE(m, state == SLEEPING_STATE && wakeFellThrough && !anyOccupancyReport(), "wake pir+end: no immediate report");
      CHECK_MODE(m, CurrentReadings::get_occupied() && CurrentReadings::get_occupancyStartTime() > before,
                 "wake pir+end: the PIR event starts a new session after the close");
    }
  }
}

// WO-2026-11-03-006: the LED can be low while a session is open (a reset, a night-sleep prep). An open untrusted
// piece is still closed on the debounce predicate alone; a trusted piece keeps the old LED gate.
void testWakeClosesUntrustedPieceWithLedOff() {
  for (const ModeCase &m : kModes) {
    arm(m);
    occupiedPastDebounce(SLEEPING_STATE);
    ledOn = false;
    Clock::trusted = false;
    session.pieceUntrusted = true;
    session.occupancyStartMs = CurrentReadings::get_lastOccupancyEvent() - 60000UL;
    const uint32_t before = CurrentReadings::get_totalOccupiedSeconds();
    wakeKind = WAKE_PIR;
    sleepPass();
    CHECK_MODE(m, CurrentReadings::get_totalOccupiedSeconds() == before + 60 + kDebounceMs / 1000,
               "untrusted piece, LED low: the wake closes it and credits its millis() on-time");
    if (m.reportsNow) {
      CHECK_MODE(m, state == REPORTING_STATE && wentTo("sleep-occupancy-debounce-report"), "untrusted piece, LED low: the close reports");
    }
    arm(m);
    occupiedPastDebounce(SLEEPING_STATE);
    ledOn = false;
    Clock::trusted = true;
    session.pieceUntrusted = false;
    const uint32_t trustedBefore = CurrentReadings::get_totalOccupiedSeconds();
    wakeKind = WAKE_PIR;
    sleepPass();
    CHECK_MODE(m, CurrentReadings::get_totalOccupiedSeconds() == trustedBefore && CurrentReadings::get_occupied(),
               "trusted piece, LED low: the wake path is unchanged (no close)");
    Clock::trusted = true;
  }
}

// --- The soak: the end is latched by the main-loop handler while SLEEPING -------
// Pass N is a timer wake whose end gate is false (the LED was switched off).
// The tail then latches the end. Pass N+1 must report before it sleeps again;
// the order of the pending check against the suppress decision is the real one.
void testSoakLatchedWhileSleeping() {
  for (const ModeCase &m : kModes) {
    arm(m);
    occupiedPastDebounce(SLEEPING_STATE);
    ledOn = false;
    wakeKind = WAKE_TIMER;
    sleepPass();
    CHECK_MODE(m, CurrentReadings::get_occupied(), "soak: the wake end gate does not fire");
    const bool suppresses = m.reportsNow && m.configured == kKeepAlive;
    CHECK_MODE(m, wentTo(suppresses ? "sleep-timer-occupied-suppress-report" : "sleep-timer-report"),
               "soak: the first wake takes its scheduled decision");
    state = SLEEPING_STATE;
    handleOccupancyMode();  // the main-loop tail, state already SLEEPING
    CHECK_MODE(m, !CurrentReadings::get_occupied(), "soak: the tail closes the session");
    CHECK_MODE(m, state == SLEEPING_STATE, "soak: the tail cannot transition");
    CHECK_MODE(m, session.occupancyChangeTriggered == m.reportsNow, "soak: flag follows the rule");

    reasons.clear();
    loopOnce();  // the next sleep-prep pass
    if (m.reportsNow) {
      CHECK_MODE(m, state == REPORTING_STATE && wentTo("occupancy change pending"),
                 "soak: the next sleep prep goes to REPORTING for the pending change");
      CHECK_MODE(m, !sleepReached && !wentTo("sleep-timer-occupied-suppress-report"),
                 "soak: no sleep-or-suppress decision was reached");
    } else {
      CHECK_MODE(m, !wentTo("occupancy change pending") && sleepReached,
                 "soak: sleep prep proceeds to sleep without an occupancy report");
    }
  }
}

// --- Mid-gate: leaving for a pending change resets the gate timer ---------------
void testPendingMidGateResetsGateTimer() {
  for (const ModeCase &m : kModes) {
    if (!m.reportsNow) continue;
    arm(m);
    state = SLEEPING_STATE;
    oldState = SLEEPING_STATE;
    gateWanted = true;
    wakeKind = WAKE_OTHER;
    sleepPass();  // pass 1: the gate starts its timer and waits
    CHECK_MODE(m, cloudGate.cloudSyncStartMs != 0 && !sleepReached && state == SLEEPING_STATE,
               "midgate: the first pass starts the gate and waits");
    millisValue += 20000;
    session.occupancyChangeTriggered = true;  // the main-loop tail latches a change mid-gate
    sleepPass();  // pass 2: the pending check leaves for REPORTING
    CHECK_MODE(m, state == REPORTING_STATE && wentTo("occupancy change pending"),
               "midgate: the pending change goes to REPORTING");
    CHECK_MODE(m, cloudGate.cloudSyncStartMs == 0, "midgate: leaving mid-gate resets the gate timer");

    // Report and Connect run; a later sleep span starts its own gate.
    session.occupancyChangeTriggered = false;
    state = SLEEPING_STATE;
    oldState = SLEEPING_STATE;
    millisValue += 60000;
    sleepPass();
    CHECK_MODE(m, gateElapsedMs == 0 && !gateTimedOut && !sleepReached,
               "midgate: the next sleep's gate gets its full budget");
  }
}

// --- Teardown: a flag latched after the teardown request waits for the wake ------
void testTeardownLatchedAfterRequest() {
  for (const ModeCase &m : kModes) {
    if (!m.reportsNow) continue;
    arm(m);
    occupiedPastDebounce(SLEEPING_STATE);
    ledOn = false;
    teardownWanted = true;
    wakeKind = WAKE_OTHER;
    sleepPass();  // pass 1: requests the teardown and returns
    CHECK_MODE(m, disconnectRequested && state == SLEEPING_STATE && !sleepReached,
               "teardown: the first pass requests teardown and returns");
    handleOccupancyMode();  // the tail latches the end after the request
    CHECK_MODE(m, session.occupancyChangeTriggered, "teardown: the flag latches after the request");

    sleepPass();  // pass 2: the teardown completes and the device sleeps
    CHECK_MODE(m, !wentTo("occupancy change pending") && state == SLEEPING_STATE,
               "teardown: the flag does not go to REPORTING on this sleep span");
    CHECK_MODE(m, sleepReached && !disconnectRequested, "teardown: the span completes and sleeps");
    CHECK_MODE(m, session.occupancyChangeTriggered, "teardown: the flag stays latched across the sleep");

    sleepPass();  // pass 3: the first pass after the wake
    CHECK_MODE(m, state == REPORTING_STATE && wentTo("occupancy change pending"),
               "teardown: the first pass after the wake goes to REPORTING");
  }
}

// --- One report per change, on every Report path ----------------------------------
struct ExitCase {
  const char *name;
  const char *reason;
  void (*setup)();
};

void setupConfigInvalid() { Config::configValid = false; }
void setupServiceRequest() { session.serviceRequestTriggered = true; }
void setupAlert40() {
  RecoveryState::raiseAlert(40);
  RecoveryState::set_lastAlertTime(0);
  SystemConfig::set_lastHookResponse(Time.nowValue - 7 * 3600);
  SystemConfig::set_lastConnection(Time.nowValue - 3600);
}

const ExitCase kExits[] = {
    {"config invalid", "config invalid", setupConfigInvalid},
    {"service request", "service request", setupServiceRequest},
    {"alert-40 escalation", "webhook long-term failure", setupAlert40},
};

void testNoRepeat() {
  const ModeCase *modes[] = {&kModes[1], &kModes[2]};
  for (const ModeCase *m : modes) {
    for (const ExitCase &e : kExits) {
      for (int followUp = 0; followUp < 2; ++followUp) {
        const std::string tag = std::string("norepeat: ") + e.name + (followUp == 0 ? " then Idle" : " then Sleep");
        arm(*m);
        session.occupancyChangeTriggered = true;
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
    constexpr time_t kExpirySec = kDebounceMs / 1000;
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
    Time.nowValue += (kDebounceMs + 1000) / 1000;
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
      CHECK_MODE(m, !CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 600 + kDebounceMs / 1000,
                 std::string("close: ") + who + ": the debounce close is capped at its expiry");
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
  DailyBoundary::boundaryValue = 0;
  CHECK(report() == "\"occupancy\":1,", "daily report: untrusted omits dailyoccupancy");
  CHECK(std::string("{") + fields + "\"battery\":0}" == "{\"occupancy\":1,\"battery\":0}",
        "daily report: untrusted keeps occupancy and valid caller JSON");

  Clock::trusted = true;
  DailyBoundary::boundaryValue = Time.nowValue - 3600;
  CHECK(report() == "\"occupancy\":1,\"dailyoccupancy\":123,",
        "daily report: trusted normal day keeps dailyoccupancy");
  CHECK(validWithCallerSuffix(), "daily report: trusted output keeps valid caller JSON");

  DailyBoundary::dueValue = true;
  DailyBoundary::boundaryValue = Time.nowValue;
  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 86398);
  CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
        "daily report: normal close keeps dailyoccupancy");
  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 89998);
  CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
        "daily report: DST close below the 25 h margin keeps dailyoccupancy");
  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 90000);
  CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
        "daily report: normal close at the 25 h margin keeps dailyoccupancy");

  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 691198);
  CHECK(report() == "\"occupancy\":1,",
        "daily report: overdue recovery report omits stale dailyoccupancy");

  DailyBoundary::dueValue = false;
  DailyBoundary::boundaryValue = Time.nowValue;
  SystemConfig::set_lastDailyCleanup(Time.nowValue);
  CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
        "daily report: after cleanup carries the fresh dailyoccupancy");

  Clock::trusted = false;
  DailyBoundary::boundaryValue = 0;
  CHECK(report() == "\"occupancy\":1,", "daily report: same-day trust blip omits while untrusted");
  Clock::trusted = true;
  DailyBoundary::boundaryValue = Time.nowValue;
  CHECK(report().find("\"dailyoccupancy\":123,") != std::string::npos,
        "daily report: same-day trust blip restores dailyoccupancy");

  Clock::trusted = false;
  Clock::isTrustedCalls = 0;
  DailyBoundary::dueValue = false;
  DailyBoundary::boundaryValue = 0;
  DailyBoundary::trustAfterCheck = true;
  CurrentReadings::set_totalOccupiedSeconds(86331);
  CHECK(report() == "\"occupancy\":1,",
        "daily report: check-time untrusted transition omits stale dailyoccupancy");
  CHECK(Clock::trusted, "daily report: transition stub makes the clock trusted after check");
  CHECK(Clock::isTrustedCalls == 0,
        "daily report: reportFields does not consult Clock::isTrusted after check");
  DailyBoundary::trustAfterCheck = false;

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
        "the Idle consumer follows the occupancy block and precedes the park-closed sleep");
  CHECK(REPORT_TAKE_AFTER_PUBLISH_BEFORE_EXITS == 1,
        "Report takes the flag after publishData() and before the first early exit");
  CHECK(PREDICATE_CALL_SITES == 5, "the five report-now sites all call reportsOccupancyChangesNow()");
  CHECK(OLD_REPORTNOW_EXPR_REMAINING == 0, "no site keeps its own KEEP_ALIVE-only reportNow expression");

  testAwakeStart();
  testAwakeEnd();
  testAwakeLatchedOutsideIdle();
  testWakeStart();
  testWakeEnd();
  testWakePirAfterEnd();  testWakeClosesUntrustedPieceWithLedOff();  testSoakLatchedWhileSleeping();
  testTeardownLatchedAfterRequest();
  testPendingMidGateResetsGateTimer();
  testNoRepeat();
  testConnectedReportsOnce();
  testConnectedEndToEnd();
  testEndsAtClose();
  testDailyOccupancyReportTrust();
  if (failures != 0) {
    std::cerr << failures << " check(s) failed\n";
    return 1;
  }
  std::cout << "occupancy_report_by_mode_test: all checks passed\n";
  return 0;
}
