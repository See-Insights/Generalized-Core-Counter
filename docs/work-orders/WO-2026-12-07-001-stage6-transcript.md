# Copilot CLI Session

> [!NOTE]
> - **Session ID:** `37b152c5-dac1-4145-8a5d-b2c22a05ca84`  
> - **Started:** 12/8/2026, 5:03:12 PM  
> - **Duration:** 8m 46s  
> - **Exported:** 12/8/2026, 5:11:58 PM  

---

<sub>3s</sub>

### User

Implement per the dispatch in docs/work-orders/WO-2026-12-07-001-stage6-copilot-dispatch.md. The WO is the binding spec wherever the dispatch refers to it. Do not commit, push, merge, or release.

---

<sub>7s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-07-001-stage6-copilot-dispatch.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-07-001-stage6-copilot-dispatch.md`

<details>
<summary>20 lines</summary>

```
AGENT: Copilot · MODEL: claude-sonnet-5.5 (standard tier; probed accepted 8 Dec 2026) · REASONING: medium
AUTHORIZATION SCOPE: edit `src/cloud/ReportPublisher.cpp`, `tests/report_payload_golden_test.cpp`, `tests/report_payload_golden_test.sh`, `tests/report_payload_fields_test.py` (and test stubs those tests need) and the deviation register in `docs/counting/v50-parity-spec.md`, in this checkout (branch `wo/2026-12-07-001-untrusted-report-stamp`), run host tests and the local Device OS 6.6.0 build, write scratch files only under `build-tmp/WO-2026-12-07-001-stage6/` / NOT authorized: git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, editing any other file, deleting anything you didn't create (including `build-tmp/` itself), touching any file outside this checkout.

# Stage 6 dispatch: WO-2026-12-07-001 (a report built with an untrusted clock carries no timestamp)

**Binding spec:** `docs/work-orders/WO-2026-12-07-001-untrusted-report-no-timestamp.md`, with `WO-2026-12-07-001-step0-report.md`. Where this file and the WO differ, the WO wins, except for the two controller notes below.

**Controller notes.**
1. **Base.** `main` was merged into the branch after the WO was written (#231 touched `ReportPublisher.cpp` and the golden test). The base for the diff and the budget is the branch HEAD you start from, not `beb62c8`; the WO's line numbers have shifted by about 2.
2. **No webhook change.** Chip's proof (8 Dec) showed Ubidots accepts an empty `?timestamp=` and stamps on arrival, so WO Change 4 does not apply.

## Do
1. WO Change 1, 2, 3: in `publishData()`, omit the `,"timestamp":…000` member when `Clock::isTrusted()` is false; everything else byte-identical. Leave the change uncommitted.
2. WO Change 5: the deviation register row.
3. WO Tests 1 and 2: untrusted case(s), and the two mutations (always omit; never omit). Cover counting and occupancy (including `stampOverride`) in the untrusted case.

## Budget
`src/`: +4 net target, **hard cap +8**. Count with `git diff --numstat -- src/`. Above +8: stop and report.

## Verify (run, report the real output)
1. `zsh tests/report_payload_golden_test.sh` and `python3 tests/report_payload_fields_test.py` pass.
2. The full host suite (`.sh` via zsh, `.py` via python3): report `N/N`.
3. A local Device OS 6.6.0 Boron build of the base and of your change (`AI_DEVELOPMENT_WORKFLOW.md` §3, "Mandatory: local toolchain build"; a fresh `BUILD_PATH_BASE` each, under your scratch directory): report text/data/bss for both and any `src/` warning.

If the change cannot be made as specified, stop and report; do not redesign.

## Report
Model and reasoning level actually used; `git diff --numstat -- src/ tests/ docs/`; each command with its result; any deviation. Do not commit.
```

</details>


---

<sub>9s</sub>

### `bash`

**cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; git status --short|head; git log --oneline|head -3; cat docs/work-orders/WO-2026-12-07-001-untrusted-report-no-timestamp.md; grep -n -i "timestamp\\|isTrusted\\|stampOverride" src/cloud/ReportPublisher.cpp**

`$ cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; git status --short|head; git log --oneline|head -3; cat docs/work-orders/WO-2026-12-07-001-untrusted-report-no-timestamp.md; grep -n -i "timestamp\|isTrusted\|stampOverride" src/cloud/ReportPublisher.cpp`

<details>
<summary>63 lines</summary>

```
09b1d95 WO-2026-12-07-001: Stage 6 dispatch
29e5942 Merge main into wo/2026-12-07-001-untrusted-report-stamp (#231 touched ReportPublisher.cpp and the golden test)
0fedb92 WO-2026-12-07-001 Step 0: item 3 results (201 on arrival stamp; same timestamp overwrites); no webhook change
# WO-2026-12-07-001: A report sent with an untrusted clock carries no timestamp (RC2)

**Author:** architect, 7 Dec 2026 · **Status:** DRAFT for Chip's approval (Stage 5) · **Release:** v50.3 (RC2), second item · **Origin:** fleet-ops design input on Cornelius-02-TCP (5 Dec), item 2; GCC answer of 5 Dec.
**Base:** `main` at `beb62c8` (includes #259) · **Branch:** `wo/2026-12-07-001-untrusted-report-stamp`.
**Workflow:** `AI_DEVELOPMENT_WORKFLOW.md` §3 Stages 5–8; §4 (dispatch format, verdicts, at most two Codex rounds); §6 (WO contents).
**Agents (§5):**
- Step 0: **Claude Code**, read-only.
- Stage 6: **Copilot, standard model, medium reasoning.** One payload field made conditional.
- Stage 7: **Codex, top model, high.** A payload change with a cloud-side effect, but no change to trust logic itself.
- Claude Code resolves the model IDs at dispatch.

Every citation below was re-opened at `beb62c8`.

## Budget
- **`src/`: +4 net target, hard cap +8.** Above +8, stop and report.
- Tests: update the existing payload tests; no new suite.

## Plain goal
A counter must never publish a report stamped with a time it hasn't confirmed. When the clock isn't trusted, leave `timestamp` out of the report; Ubidots then stamps it with the time it arrives. The counts are kept. A report built offline lands at its arrival time instead of the hour it covers. That's accepted: a wrong hour beats a report Ubidots rejects, or one filed in the year 2000.

## The problem (evidence)
- Every report is stamped with the device clock whether or not it's trusted: `nowStampSec` / `endOfPrevHourStampSec` (`src/cloud/ReportPublisher.cpp:64–65`), selected at `:102`, always formatted as `"timestamp":%lu000` (`:104`).
- GCC already knows when the clock is wrong: `Clock::isTrusted()` (`src/time/Clock.h:165`) is false until a cloud sync when the RTC reads outside 2024–2035 (`Clock.cpp:561–565`), and false after 7 days without a sync (#259).
- Legacy unit Cornelius-02-TCP (product 12529) ran on a clock reset to 2000 for about five weeks. Ubidots rejected every report with 400 (out of range), and the counts were lost. A GCC unit in that state would do the same today.

## Change
1. **`src/cloud/ReportPublisher.cpp`:** when `Clock::isTrusted()` is false at the time the report is built, omit the `,"timestamp":…000` member from the payload. Everything else is unchanged, including field order. Simplest shape: build the timestamp member in a small buffer that's empty when untrusted, and format it with `%s` in place of the current literal. Include `time/Clock.h` if it isn't already reachable.
2. **No new payload field.** The missing `timestamp` is itself the signal: fleet-ops flags reports without one, and the status payload already carries `trusted` and `syncAgeSec` (`DeviceStatusPublisher.cpp:289–290`). No new Ubidots variable gets created.
3. **Unchanged:** the trusted path's payload, byte for byte; the occupancy `stampOverride` path when trusted; the webhook response handling; the hourly and daily counting.
4. **The webhook, if Step 0 needs it:** if Ubidots rejects an empty `timestamp=`, Chip changes the integration URL to the Mustache-section form from Step 0 item 1(a), in the Console, after Stage 7 and before any unit runs this build. The firmware change doesn't depend on which form wins.
5. **Docs, same PR:** add a row to the deviation register in `docs/counting/v50-parity-spec.md`: "Report timestamp, clock untrusted: v50 sends its device time regardless (Cornelius-02 lost five weeks to 400s); GCC omits `timestamp` and Ubidots stamps it on arrival. Deviation, Chip, 7 Dec 2026."

## Step 0 (Claude Code, read-only, before Stage 6; 15 lines or fewer; items 1–3 decide whether this design holds)
1. **The webhook URL (Chip, 7 Dec):** the hook posts to `https://industrial.api.ubidots.com/api/v1.6/devices/{{PARTICLE_DEVICE_ID}}/?timestamp={{timestamp}}`. So a missing field renders as `?timestamp=` (empty), not "no timestamp". Find out, with sources: (a) do Particle webhook templates support Mustache sections in the URL, so `{{#timestamp}}?timestamp={{timestamp}}{{/timestamp}}` drops the parameter when the field is absent? (b) What does Ubidots v1.6 do with an empty `timestamp=` parameter: ignore it (stamp on arrival) or reject it? Cite the documentation for both. **Stop and report; nothing in Stage 6 starts until item 3 settles this.**
2. **Ubidots overwrite rule:** cite what Ubidots does with two dots on the same variable with the same timestamp (overwrite or keep both), and the resolution of its arrival stamp (ms or s). Several queued reports published about 1 s apart must not overwrite one another.
3. **Proof (Chip runs it, own Ubidots token, a test device only):** Claude Code writes the exact commands: one POST with `?timestamp=` empty and one with no parameter, each with two variables, then a read-back of the stored dots and their timestamps. Chip runs them and pastes the output. If neither form is accepted and stamped on arrival, stop: the design changes.
4. **Other device-time stamps sent to Ubidots:** list any other payload that sends the device's own time to Ubidots (alerts, status, counting). Scope stays the report only, unless one of those goes to Ubidots with a device stamp; if so, report it, don't fix it.
5. **Logging, question only:** `logTimeDiag()` prints `trusted=` and `openness=` (`src/time/ClockDiagnostics.cpp`), and it's called at the night-sleep decision (`State_Sleep.cpp:503`), yet Dev-14's serial never showed `openness=` before its night sleeps (bench grade, 7 Dec). Why: log level, rate limit, or serial lost at sleep entry? Answer only; no change in this WO.

## Tests (host)
1. **`tests/report_payload_golden_test.sh`** and **`tests/report_payload_fields_test.py`:** the trusted golden payload is unchanged. Add an untrusted case: valid JSON, no `timestamp` key, every other field present in the same order.
2. **A mutation:** always omit `timestamp` → the trusted golden case must fail. Never omit → the untrusted case must fail.
3. **The full suite stays green.** Report a fresh Device OS build's text/data/bss against `beb62c8`.

## Bench (Chip, after Stage 7; can share Dev-14's RC2 run)
- Dev-14 on a bench image of this branch. Disconnect the antenna for **more than 7 days** (past the carry), or force an untrusted clock the way Step 0 suggests is simplest. Then reconnect.
- Pass: the queued reports built while untrusted reach Ubidots **without** a 400, stamped at their arrival time. Reports built while trusted keep their own timestamps.
- If a 7-day run is too long, say so after Step 0, and I'll propose a shorter way to force the untrusted state.

## Expected telemetry
- A healthy unit: no change.
- A unit with an untrusted clock: its reports keep arriving and are accepted; they lack `timestamp`; the status shows `trusted=false`.

## Non-goals
- Re-stamping reports with their true time after a sync (judged too complex, 40–80 lines);
- any change to when the clock counts as trusted;
- the legacy firmware (product 12529 stays on v50/v54);
- the fleet-ops check for reports without a timestamp (fleet-ops' own WO).

## Rollback
Revert the PR. No persisted layout or ledger changes.
46: * connectivity health, and diagnostics. Uses current timestamp in occupancy mode for
47: * real-time updates; uses end-of-hour timestamp in counting mode for bucketed aggregation.
51:void publishData(time_t stampOverride) {
61:  // We support two timestamp strategies:
64:  // - Counting mode: keep the legacy "end of previous hour" timestamp so
101:  // Occupancy keeps alerts before resets and the current/override timestamp; counting
102:  // (and MEASUREMENT) keeps resets before alerts and the end-of-previous-hour timestamp.
104:  const unsigned long timeStampValue = occupancyMode ? (stampOverride != 0 ? (unsigned long)stampOverride : nowStampSec) : endOfPrevHourStampSec;
106:           "{%s\"battery\":%4.2f,\"vc\":%.2f,\"key1\":\"%s\",\"temp\":%4.2f,\"%s\":%i,\"%s\":%i,\"connecttime\":%i,\"fh\":%lu,\"lfb\":%lu,\"cyc\":%lu,\"slp\":%lu,\"timestamp\":%lu000}",
119:           timeStampValue);
<shellId: 0 completed with exit code 0>
```

</details>


---

<sub>10s</sub>

### `bash`

**cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; sed -n 1,25p src/cloud/ReportPublisher.cpp; sed -n 95,125p src/cloud/ReportPublisher.cpp; cat tests/report\_payload\_golden\_test.sh; cat tests/report\_payload\_golden\_test.cpp; cat tests/report\_payload\_fields\_test.py; grep -n -i "deviation" docs/counting/v50-parity-spec.md|head**

`$ cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; sed -n 1,25p src/cloud/ReportPublisher.cpp; sed -n 95,125p src/cloud/ReportPublisher.cpp; cat tests/report_payload_golden_test.sh; cat tests/report_payload_golden_test.cpp; cat tests/report_payload_fields_test.py; grep -n -i "deviation" docs/counting/v50-parity-spec.md|head`

<details>
<summary>18 lines</summary>

```
Output too large to read at once (31.2 KB). Saved to: /var/folders/7m/vkp8mw6152q6dlmckfc5srf00000gn/T/1796720603293-copilot-tool-output-91749-563dd46f-23e1-4c35-a54d-6f8e179a66ee.txt
Consider using tools like grep (for searching), head/tail (for viewing start/end), view with view_range (for specific sections), or jq (for JSON) to examine portions of the output.

Preview (first 500 chars):
#include "cloud/ReportPublisher.h"
#include "cloud/Cloud.h"
#include "observability/AwakeCycleCounters.h"
#include "observability/LoopForensics.h"
#include "PublishQueuePosixRK.h"
#include "sensors/SensorManager.h"
#include "state/StateMachine.h"
#include "state/State_Common.h"

namespace {
constexpr unsigned long REPORT_FORENSICS_SLOW_LOG_THRESHOLD_MS = 250UL;
constexpr unsigned long REPORT_FORENSICS_ABNORMAL_WARN_THRESHOLD_MS = 1000UL;
} // namespace

/**
 * @brief Returns true for transient a
<shellId: 1 completed with exit code 0>
```

</details>


---

<sub>12s</sub>

### Copilot

Too big at once; read separately.

---

<sub>12s</sub>

### `bash`

**cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; sed -n 55,125p src/cloud/ReportPublisher.cpp; wc -l tests/report\_payload\_\*; cat tests/report\_payload\_golden\_test.sh; grep -n -i "deviation" docs/counting/v50-parity-spec.md|head**

`$ cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; sed -n 55,125p src/cloud/ReportPublisher.cpp; wc -l tests/report_payload_*; cat tests/report_payload_golden_test.sh; grep -n -i "deviation" docs/counting/v50-parity-spec.md|head`

<details>
<summary>199 lines</summary>

```
    "Charged", "Discharging", "Fault",
    "Disconnected"
  };

  char data[256];

  // We support two timestamp strategies:
  // - Occupancy mode: use current time so the value updates in Ubidots even
  //   if multiple publishes happen within the same hour.
  // - Counting mode: keep the legacy "end of previous hour" timestamp so
  //   hourly bucket aggregation behavior remains unchanged.
  const unsigned long nowStampSec = Time.now();
  const unsigned long endOfPrevHourStampSec = nowStampSec - (Time.minute() * 60L + Time.second() + 1L);

  // Bounds check battery state index for safety
  uint8_t battState = PowerManager::instance().batteryState();
  if (battState > 6) {
    battState = 0;
  }

  uint8_t sensorMode = SystemConfig::get_sensorMode();
  const int8_t reportedAlertCode = RecoveryState::get_alertCode();

  // Ensure battery value is always a finite number for webhook ingestion.
  // Ubidots rejects NaN/Inf with a 400 response.
  float stateOfCharge = PowerManager::instance().soc();
  if (!(stateOfCharge == stateOfCharge) || stateOfCharge < 0.0f || stateOfCharge > 100.0f) {
    stateOfCharge = 0.0f;
    battState = 0;
  }

  // WO-2026-10-02-001 items D/E: heap and awake-cycle visibility. Every new
  // field is an unquoted JSON number (Ubidots auto-creates a variable per new
  // top-level key, and a quoted value would create a text variable).
  runtime_info_t rtInfo = {};
  rtInfo.size = sizeof(rtInfo);
  HAL_Core_Runtime_Info(&rtInfo, nullptr);

  // WO-2026-10-04-001 item D: cell voltage, 0.00 when no plausible sample.
  float vc = 0.0f;
  (void)SensorManager::instance().cachedBatteryVoltage(vc);

  // The active sensor renders its own leading fields; everything else is common.
  char sensorFields[48];
  SensorManager::instance().activeSensor()->reportFields(sensorFields, sizeof(sensorFields), sensorMode);

  // Occupancy keeps alerts before resets and the current/override timestamp; counting
  // (and MEASUREMENT) keeps resets before alerts and the end-of-previous-hour timestamp.
  const bool occupancyMode = sensorMode == SystemConfig::OCCUPANCY;
  const unsigned long timeStampValue = occupancyMode ? (stampOverride != 0 ? (unsigned long)stampOverride : nowStampSec) : endOfPrevHourStampSec;
  snprintf(data, sizeof(data),
           "{%s\"battery\":%4.2f,\"vc\":%.2f,\"key1\":\"%s\",\"temp\":%4.2f,\"%s\":%i,\"%s\":%i,\"connecttime\":%i,\"fh\":%lu,\"lfb\":%lu,\"cyc\":%lu,\"slp\":%lu,\"timestamp\":%lu000}",
           sensorFields,
           stateOfCharge,
           (double)vc,
           batteryContext[battState],
           CurrentReadings::get_internalTempC(),
           occupancyMode ? "alerts" : "resets",
           occupancyMode ? reportedAlertCode : RecoveryState::get_resetCount(),
           occupancyMode ? "resets" : "alerts",
           occupancyMode ? RecoveryState::get_resetCount() : reportedAlertCode,
           SystemConfig::get_lastConnectionDuration(),
           (unsigned long)System.freeMemory(), (unsigned long)rtInfo.largest_free_block_heap,
           (unsigned long)AwakeCycles::cycles, (unsigned long)AwakeCycles::sleeps,
           timeStampValue);

  // Get webhook name from cloud configuration (with fallback to convention)
  const char *webhookName = Cloud::instance().getWebhookName();

  setAppBreadcrumb(BREADCRUMB_REPORT_QUEUE_START);
  const unsigned long queueStartMs = millis();
     219 tests/report_payload_fields_test.py
     184 tests/report_payload_golden_test.cpp
     145 tests/report_payload_golden_test.sh
     548 total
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
  mkdir -p "$dir/sensors"
  cp "$work/real/"*.inc "$dir/"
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
mutate "activeSensor null on closed boot" '("if (_sensor) return _sensor;", "return _sensor;")' gen_active_sensor.inc
mutate "activeSensor skips PIR fallback" '(": SensorFactory::createSensor(SensorType::PIR);", ": nullptr;")' gen_active_sensor.inc
mutate "activeSensor consults factory over built sensor" '("if (_sensor) return _sensor;", "")' gen_active_sensor.inc
mutate "key1 Discharging renamed" '("\"Discharging\"", "\"Discharge\"")'
mutate "PRIVATE dropped from flags" '("PRIVATE | WITH_ACK", "WITH_ACK")'
mutate "event name changed" '("Cloud::instance().getWebhookName()", "\"wrong-event\"")'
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
264:## Deviation register (GCC versus v50/v54)
270:| Debounce / lockout | Edges merged inside a `delay(200)` lockout, flag cleared after (`src/Visitation-Counters.cpp:788`, `:803`) | Any edge under 500 ms after the last accepted count is discarded (`src/sensors/PIRSensor.h:79`) | **Match v50: about 200 ms merge.** Not a deviation; GCC is to change (gap analysis, work item 5). Open until implemented. | 2026-11-24 |
272:| Report timestamp | Last count time for a non-zero hour, else report time (`:823-827`; spec §2) | Always xx:59:59 of the previous clock hour (`src/cloud/ReportPublisher.cpp:65`, `:102`) | **Deviation kept (GCC timestamp).** Risk to check: two GCC reports in one clock hour carry the same timestamp (gap analysis UNKNOWN 2). | 2026-11-24 |
<shellId: 2 completed with exit code 0>
```

</details>


---

<sub>14s</sub>

### `bash`

**cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; sed -n 262,285p docs/counting/v50-parity-spec.md|cut -c1-260; cat tests/report\_payload\_golden\_test.cpp; ls tests/stubs/report\_golden; cat tests/fixtures/report\_payload\_golden.txt; grep -n "Clock\\|isTrusted" -r tests/stubs/report\_golden**

`$ cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; sed -n 262,285p docs/counting/v50-parity-spec.md|cut -c1-260; cat tests/report_payload_golden_test.cpp; ls tests/stubs/report_golden; cat tests/fixtures/report_payload_golden.txt; grep -n "Clock\|isTrusted" -r tests/stubs/report_golden`

<details>
<summary>10 lines</summary>

```
Output too large to read at once (58.4 KB). Saved to: /var/folders/7m/vkp8mw6152q6dlmckfc5srf00000gn/T/1796720607136-copilot-tool-output-91749-30f4fb36-a6ed-4a37-a56c-9791b1de4163.txt
Consider using tools like grep (for searching), head/tail (for viewing start/end), view with view_range (for specific sections), or jq (for JSON) to examine portions of the output.

Preview (first 500 chars):
- The exact v50 source. This tree is v54; the change log line at src/Visitation-Counters.cpp:132 is the only statement of how it differs from v50.

## Deviation register (GCC versus v50/v54)

Rows are added only for a recorded, conscious decision.

| Behaviour | v50 | GCC | Decision | Date |
|---|---|---|---|---|
| Debounce / lockout | Edges merged inside a `delay(200)` lockout, flag cleared after (`src/Visitation-Counters.cpp:788`, `:803`) | Any edge under 500 ms after the last accepted count i
<shellId: 3 completed with exit code 1>
```

</details>


---

<sub>14s</sub>

### `bash`

**cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; cat tests/report\_payload\_fields\_test.py**

`$ cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; cat tests/report_payload_fields_test.py`

<details>
<summary>185 lines</summary>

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
    prefixes = [p.replace('\\"', '"') for p in
                re.findall(r'snprintf\(out, len, "((?:[^"\\]|\\.)*)"', pir_text)]
    if len(prefixes) != 2 or common.count('"%s":%i') != 2:
        sys.exit("EXTRACT_FAILED: expected 2 sensor field formats and 2 keyed %%i slots")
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

    print("")
    if failures:
        print("FAILED: %d check(s)" % len(failures))
        return 1
    print("report_payload_fields_test passed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
<shellId: 4 completed with exit code 0>
```

</details>


---

<sub>16s</sub>

### `bash`

**cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; cat tests/report\_payload\_golden\_test.cpp; ls tests/stubs/report\_golden; cat tests/fixtures/report\_payload\_golden.txt|cut -c1-300; grep -n "Clock\\|isTrusted" -r tests/stubs/report\_golden; grep -n "include" src/time/Clock.h | head**

`$ cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; cat tests/report_payload_golden_test.cpp; ls tests/stubs/report_golden; cat tests/fixtures/report_payload_golden.txt|cut -c1-300; grep -n "Clock\|isTrusted" -r tests/stubs/report_golden; grep -n "include" src/time/Clock.h | head`

<details>
<summary>10 lines</summary>

```
Output too large to read at once (56.1 KB). Saved to: /var/folders/7m/vkp8mw6152q6dlmckfc5srf00000gn/T/1796720609337-copilot-tool-output-91749-27584d8b-309a-4571-baf5-9a0b4f56dc6f.txt
Consider using tools like grep (for searching), head/tail (for viewing start/end), view with view_range (for specific sections), or jq (for JSON) to examine portions of the output.

Preview (first 500 chars):
// WO-2026-10-14-001 (Step 6 2b-1): golden test for publishData()'s webhook payload.
// run() is the REAL publishData() body, extracted verbatim by the .sh from
// batteryContext[] through the publish call (gen_publish_region.inc). Each vector
// drives it through counted fakes and an observer of PublishQueuePosix::publish().
// Usage: report_payload_golden_test <fixture>   compares every vector to the fixture
//        report_payload_golden_test --dump       prints the lines (used once to recor
<shellId: 5 completed with exit code 0>
```

</details>


---

<sub>18s</sub>

### Copilot

Odd; something in the files is large. Check sizes.

---

<sub>18s</sub>

### `bash`

**cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; wc -c tests/report\_payload\_golden\_test.cpp tests/fixtures/report\_payload\_golden.txt; ls tests/stubs/report\_golden; grep -rn "Clock\\|isTrusted" tests/stubs/report\_golden | head; cat tests/report\_payload\_golden\_test.cpp | cut -c1-220 | head -190**

`$ cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; wc -c tests/report_payload_golden_test.cpp tests/fixtures/report_payload_golden.txt; ls tests/stubs/report_golden; grep -rn "Clock\|isTrusted" tests/stubs/report_golden | head; cat tests/report_payload_golden_test.cpp | cut -c1-220 | head -190`

<details>
<summary>179 lines</summary>

```
   12276 tests/report_payload_golden_test.cpp
   45122 tests/fixtures/report_payload_golden.txt
   57398 total
Particle.h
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

// Device OS values (lib/StorageHelperRK/automated-test/UnitTestLib/Particle.h:203-206).
struct PublishFlags { uint8_t v; constexpr PublishFlags(uint8_t x = 0) : v(x) {} };
constexpr PublishFlags operator|(PublishFlags a, PublishFlags b) { return PublishFlags(a.v | b.v); }
__attribute__((unused)) const PublishFlags PRIVATE(0x1), WITH_ACK(0x8);

static struct { time_t now() { ++calls[NOW]; return 1791200000; } int minute() { ++calls[MIN]; return in.minute; }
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
  const char *getWebhookName() const { ++calls[NAME]; return in.name; } };
static void setAppBreadcrumb(uint8_t) { ++calls[BREAD]; }
static const uint8_t BREADCRUMB_REPORT_QUEUE_START = 1;

// Observer of the real queue call; static storage only so heap use stays observable.
static struct Obs { const char *name; char data[512]; size_t len; uint8_t f1, f2;
  bool publish(const char *n, const char *d, PublishFlags a, PublishFlags b = PublishFlags()) {
    ++calls[PUB]; name = n; len = strlen(d); memcpy(data, d, len < 511 ? len + 1 : 511); data[511] = 0;
    f1 = a.v; f2 = b.v; return in.queued; } } obs;
struct PublishQueuePosix { static Obs &instance() { return obs; } };

static bool run(time_t stampOverride) {
#include "gen_publish_region.inc"
  (void)queueStartMs;
  return queued;
}

struct V { std::string id; In in; };
static std::string S(const char *f, int a = 0, int b = 0, int c = 0) { char t[96]; snprintf(t, sizeof t, f, a, b, c); return t; }

static std::vector<V> vectors() {
  std::vector<V> v;
  auto add = [&](const std::string &id, In i) { v.push_back({id, i}); };
  const int8_t alerts[] = {-128, -1, 0, 19, 42, 127};
  const float socs[] = {NAN, INFINITY, -INFINITY, -0.01f, 0.0f, 87.5f, 100.0f, 100.01f};
  const uint8_t states[] = {0, 2, 6, 7, 255};
  const float temps[] = {23.4f, -999.99f, NAN, INFINITY, -INFINITY, FLT_MAX, -FLT_MAX};
  const char *names[] = {"", "my-hook", "counting-webhook-v1"};
  for (int m = 0; m < 3; m++) for (int s = 0; s < 2; s++) for (int t = 0; t < 2; t++) {
    In i; i.mode = m; i.stamp = s ? 1791100000 : 0; i.minute = t ? 0 : 27; i.second = t ? 0 : 14;
    add(S("mode%d_stamp%d_ms%d", m, s, t), i); }
  for (int m = 0; m < 2; m++) for (int a = 0; a < 6; a++) { In i; i.mode = m; i.alert = alerts[a]; add(S("alert_m%d_%d", m, a), i); }
  for (int s = 0; s < 8; s++) for (int b = 0; b < 5; b++) { In i; i.soc = socs[s]; i.bs = states[b]; add(S("soc%d_bs%d", s, b), i); }
  for (int k = 0; k < 3; k++) { In i; i.vcOk = k != 0; i.vc = k == 1 ? 3.91f : 4.20f; add(S("vc%d", k), i); }
  for (int m = 0; m < 2; m++) for (int k = 0; k < 7; k++) { In i; i.mode = m; i.temp = temps[k]; add(S("temp_m%d_%d", m, k), i); }
  In wide;
  for (int m = 0; m < 2; m++) {  // all fields at their widest; %lu inputs stay within 32 bits
    In i; i.mode = m; i.stamp = 4294967295U; i.minute = 59; i.second = 59; i.bs = 6; i.soc = 100.0f; i.vc = 4.20f;
    i.temp = -99.99f; i.alert = -128; i.resets = 255; i.conn = 65535; i.occSec = 4294967295U; i.hourly = i.daily = 65535;
    i.freeMem = i.lfb = i.cycles = i.sleeps = 4294967295U; add(S("maxwidth_m%d", m), i);
    if (m == 1) wide = i;
    i.temp = FLT_MAX; add(S("maxwidth_fltmax_m%d", m), i); }
  for (int k = 0; k <= 38; k++) {  // temp = 1e0..1e38 on the widest occupancy payload: straddles 255/256 bytes
    In i = wide; i.temp = strtof(S("1e%d", k).c_str(), nullptr); add(S("sweep_1e%d", k), i); }
  for (int n = 0; n < 3; n++) { In i; i.name = names[n]; add(S("name%d", n), i); }
  for (int m = 0; m < 2; m++) { In i; i.mode = m; i.queued = false; add(S("queuefalse_m%d", m), i); }
  // Occupancy-mode mirrors of the SOC/battState, vc and name vectors (appended; queue false and alert/temp already cover mode 1).
  for (int s = 0; s < 8; s++) for (int b = 0; b < 5; b++) { In i; i.mode = 1; i.soc = socs[s]; i.bs = states[b]; add(S("occ_soc%d_bs%d", s, b), i); }
  for (int k = 0; k < 3; k++) { In i; i.mode = 1; i.vcOk = k != 0; i.vc = k == 1 ? 3.91f : 4.20f; add(S("occ_vc%d", k), i); }
  for (int n = 0; n < 3; n++) { In i; i.mode = 1; i.name = names[n]; add(S("occ_name%d", n), i); }
  // A built sensor must win over any configured type: no factory call, no error.
  for (int m = 0; m < 2; m++) { In i; i.mode = m; i.stype = 99; add(S("built_badtype99_m%d", m), i); }
  // Closed boot (_sensor == nullptr): the configured PIR type, then invalid types that fall back to PIR.
  for (int m = 0; m < 3; m++) { In i; i.mode = m; i.built = false; add(S("closed_pir_m%d", m), i); }
  const uint8_t badTypes[] = {0, 3, 99};
  for (int m = 0; m < 2; m++) for (int k = 0; k < 3; k++) {
    In i; i.mode = m; i.built = false; i.stype = badTypes[k]; add(S("closed_badtype%d_m%d", badTypes[k], m), i); }
  // Pin every batteryContext[] string (key1): states 1, 3, 4, 5 are not covered above.
  for (uint8_t b : {1, 3, 4, 5}) { In i; i.bs = b; add(S("key1_bs%d", b), i); }
  return v;
}

int main(int argc, char **argv) {
  setlocale(LC_ALL, "C");
  const bool dump = argc > 1 && !strcmp(argv[1], "--dump");
  std::vector<std::string> got, want;
  int fails = 0;
  for (const V &vec : vectors()) {
    in = vec.in; memset(calls, 0, sizeof calls); obs = Obs{}; rtSizeOk = true; g_logErrors = 0;
    SensorManager::instance()._sensor = vec.in.built ? &PIRSensor::instance() : nullptr;
    const long heap0 = g_heap;
    const bool queued = run(vec.in.stamp);
    const long heapUsed = g_heap - heap0;
    int expect[NC]; for (int &e : expect) e = 1;
    expect[OCC] = expect[TOTOCC] = in.mode == 1; expect[HOURLY] = expect[DAILY] = in.mode != 1;
    // The factory is only consulted (type read first) when no sensor was built; it errors once per unimplemented type.
    expect[STYPE] = !in.built;
    for (int c = 0; c < NC; c++) if (calls[c] != expect[c]) { printf("FAIL %s: %s called %d times\n", vec.id.c_str(), cn[c], calls[c]); fails++; }
    if (g_logErrors != (!in.built && in.stype != 1)) { printf("FAIL %s: factory errors %d\n", vec.id.c_str(), g_logErrors); fails++; }
    if (obs.name != in.name || obs.f1 != 0x9 || obs.f2 != 0 || queued != in.queued || obs.len > 255 || heapUsed != 0 || !rtSizeOk) {
      printf("FAIL %s: name/flags/return/length/heap (%p f1=%u f2=%u len=%zu heap=%ld)\n", vec.id.c_str(), (const void *)obs.name, obs.f1, obs.f2, obs.len, heapUsed); fails++; }
    char head[160]; snprintf(head, sizeof head, "%s|%s|%u|%u|%zu|%d|", vec.id.c_str(), obs.name, obs.f1, obs.f2, obs.len, queued);
    got.push_back(std::string(head) + obs.data);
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
<shellId: 6 completed with exit code 0>
```

</details>


---

<sub>25s</sub>

### `bash`

**cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; grep -n "Clock" src/state/State\_Common.h src/state/StateMachine.h src/cloud/Cloud.h | head -5; grep -n "isTrusted" src/time/Clock.h; grep -n "^#include" src/time/Clock.h; git diff --stat HEAD | tail -1; ls tests/\*.sh | wc -l; ls tests/\*.py | wc -l**

`$ cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; grep -n "Clock" src/state/State_Common.h src/state/StateMachine.h src/cloud/Cloud.h | head -5; grep -n "isTrusted" src/time/Clock.h; grep -n "^#include" src/time/Clock.h; git diff --stat HEAD | tail -1; ls tests/*.sh | wc -l; ls tests/*.py | wc -l`

<details>
<summary>12 lines</summary>

```
src/state/State_Common.h:13:#include "time/Clock.h"
src/state/State_Common.h:63:inline bool occupancyIgnoredWhenClosed() { return Clock::openness() == Clock::Openness::Closed; }
src/state/State_Common.h:210: *          within ClockTrust::kMaxSyncAgeMs (Particle.timeSyncedLast()
src/state/State_Common.h:217:bool isClockTrusted();
src/state/State_Common.h:228: *          snapshot while disconnected, so callers (isClockTrusted(),
44: *          `Clock::isTrusted()` (a thin wrapper around `isClockTrusted()`)
165:bool isTrusted();
59:#include <stdint.h>
60:#include <time.h>
      76
      59
<shellId: 7 completed with exit code 0>
```

</details>


---

<sub>28s</sub>

### Copilot

Clock.h is reachable. Edit source.

---

<sub>28s</sub>

### `bash`

**cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; python3 - \<\<'E' p='src/cloud/ReportPublisher.cpp' t=open(p).read() t=t.replace(''' snprintf(data, sizeof(data), "{%s\\\\"battery''',''' // An untrusted clock sends no timestamp; Ubidots then stamps the report on arrival. char stampMember\[32\] = ""; if (Clock::isTrusted()) snprintf(stampMember, sizeof(stampMember), ",\\\\"timestamp\\\\":%lu000", timeStampValue); snprintf(data, sizeof(data), "{%s\\\\"battery''',1) t=t.replace('\\\\"slp\\\\":%lu,\\\\"timestamp\\\\":%lu000}"','\\\\"slp\\\\":%lu%s}"',1) t=t.replace(' timeStampValue);',' stampMember);',1) open(p,'w').write(t) E git diff --numstat -- src/; git diff src | grep '^\[+-\]'**

```
$ cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; python3 - <<'E'
p='src/cloud/ReportPublisher.cpp'
t=open(p).read()
t=t.replace('''  snprintf(data, sizeof(data),
           "{%s\\"battery''','''  // An untrusted clock sends no timestamp; Ubidots then stamps the report on arrival.
  char stampMember[32] = "";
  if (Clock::isTrusted()) snprintf(stampMember, sizeof(stampMember), ",\\"timestamp\\":%lu000", timeStampValue);
  snprintf(data, sizeof(data),
           "{%s\\"battery''',1)
t=t.replace('\\"slp\\":%lu,\\"timestamp\\":%lu000}"','\\"slp\\":%lu%s}"',1)
t=t.replace('           timeStampValue);','           stampMember);',1)
open(p,'w').write(t)
E
git diff --numstat -- src/; git diff src | grep '^[+-]'
```

<details>
<summary>11 lines</summary>

```
5	2	src/cloud/ReportPublisher.cpp
--- a/src/cloud/ReportPublisher.cpp
+++ b/src/cloud/ReportPublisher.cpp
+  // An untrusted clock sends no timestamp; Ubidots then stamps the report on arrival.
+  char stampMember[32] = "";
+  if (Clock::isTrusted()) snprintf(stampMember, sizeof(stampMember), ",\"timestamp\":%lu000", timeStampValue);
-           "{%s\"battery\":%4.2f,\"vc\":%.2f,\"key1\":\"%s\",\"temp\":%4.2f,\"%s\":%i,\"%s\":%i,\"connecttime\":%i,\"fh\":%lu,\"lfb\":%lu,\"cyc\":%lu,\"slp\":%lu,\"timestamp\":%lu000}",
+           "{%s\"battery\":%4.2f,\"vc\":%.2f,\"key1\":\"%s\",\"temp\":%4.2f,\"%s\":%i,\"%s\":%i,\"connecttime\":%i,\"fh\":%lu,\"lfb\":%lu,\"cyc\":%lu,\"slp\":%lu%s}",
-           timeStampValue);
+           stampMember);
<shellId: 8 completed with exit code 0>
```

</details>


---

<sub>34s</sub>

### `bash`

**cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; python3 - \<\<'E' p='tests/report\_payload\_golden\_test.cpp' t=open(p).read() t=t.replace("bool built = true; uint8\_t stype = 1;","bool trusted = true;\\n bool built = true; uint8\_t stype = 1;",1) t=t.replace("static int calls\[NC\];","static int calls\[NC\];\\nstruct Clock { static bool isTrusted() { return in.trusted; } };",1) t=t.replace(''' got.push\_back(std::string(head) + obs.data); ''',''' got.push\_back(std::string(head) + obs.data); // Untrusted clock: the same report minus the ,"timestamp":...000 member, in every mode and with stampOverride. std::string trustedData = obs.data; const size\_t at = trustedData.rfind(",\\\\"timestamp\\\\":"); in.trusted = false; obs = Obs{}; run(vec.in.stamp); if (at == std::string::npos || trustedData.compare(at + 14, std::string::npos, trustedData.substr(at + 14)) != 0 || std::string(obs.data) != trustedData.substr(0, at) + "}" || strstr(obs.data, "timestamp")) { printf("FAIL %s: untrusted payload %s\\\\n", vec.id.c\_str(), obs.data); fails++; } ''',1) open(p,'w').write(t) E**

```
$ cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; python3 - <<'E'
p='tests/report_payload_golden_test.cpp'
t=open(p).read()
t=t.replace("bool built = true; uint8_t stype = 1;","bool trusted = true;\n  bool built = true; uint8_t stype = 1;",1)
t=t.replace("static int calls[NC];","static int calls[NC];\nstruct Clock { static bool isTrusted() { return in.trusted; } };",1)
t=t.replace('''    got.push_back(std::string(head) + obs.data);
''','''    got.push_back(std::string(head) + obs.data);
    // Untrusted clock: the same report minus the ,"timestamp":...000 member, in every mode and with stampOverride.
    std::string trustedData = obs.data;
    const size_t at = trustedData.rfind(",\\"timestamp\\":");
    in.trusted = false; obs = Obs{};
    run(vec.in.stamp);
    if (at == std::string::npos || trustedData.compare(at + 14, std::string::npos, trustedData.substr(at + 14)) != 0 ||
        std::string(obs.data) != trustedData.substr(0, at) + "}" || strstr(obs.data, "timestamp")) {
      printf("FAIL %s: untrusted payload %s\\n", vec.id.c_str(), obs.data); fails++; }
''',1)
open(p,'w').write(t)
E
```

```

<shellId: 9 completed with exit code 0>
```


---

<sub>37s</sub>

### `bash`

**cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; python3 - \<\<'E' p='tests/report\_payload\_golden\_test.cpp' t=open(p).read() t=t.replace(" trustedData.compare(at + 14, std::string::npos, trustedData.substr(at + 14)) != 0 ||\\n ","\\n ",1) open(p,'w').write(t) E grep -n "at == std" -A3 tests/report\_payload\_golden\_test.cpp**

```
$ cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; python3 - <<'E'
p='tests/report_payload_golden_test.cpp'
t=open(p).read()
t=t.replace(" trustedData.compare(at + 14, std::string::npos, trustedData.substr(at + 14)) != 0 ||\n       ","\n       ",1)
open(p,'w').write(t)
E
grep -n "at == std" -A3 tests/report_payload_golden_test.cpp
```

```
182:    if (at == std::string::npos ||
183-        std::string(obs.data) != trustedData.substr(0, at) + "}" || strstr(obs.data, "timestamp")) {
184-      printf("FAIL %s: untrusted payload %s\n", vec.id.c_str(), obs.data); fails++; }
185-  }
<shellId: 10 completed with exit code 0>
```


---

<sub>44s</sub>

### `bash`

**cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; python3 - \<\<'E' p='tests/report\_payload\_golden\_test.sh' t=open(p).read() t=t.replace('''mutate "buffer size 256''','''mutate "timestamp always omitted" '("if (Clock::isTrusted()) snprintf", "if (false) snprintf")' mutate "timestamp never omitted" '("if (Clock::isTrusted()) snprintf", "if (true) snprintf")' mutate "buffer size 256''',1) open(p,'w').write(t) p='tests/report\_payload\_fields\_test.py' t=open(p).read() t=t.replace(''' common = found\[0\].replace('\\\\\\\\"', '"') ''',''' common = found\[0\].replace('\\\\\\\\"', '"') # WO-2026-12-07-001: the timestamp member is a trailing %s, empty when the clock is untrusted. stamp\_src = '",\\\\\\\\"timestamp\\\\\\\\":%lu000"' if not common.endswith('"slp":%lu%s}') or "if (Clock::isTrusted()) snprintf(stampMember" not in body or stamp\_src not in body: sys.exit("EXTRACT\_FAILED: timestamp is not a conditional trailing member") common = common\[:-len("%s}")\] + ',"timestamp":%lu000}' ''',1) t=t.replace(''' string\_keys = sorted''',''' untrusted = json.loads(rendered.replace(',"timestamp":%s000' % WORST\_VALUE\["timestamp"\], "")) check("timestamp" not in untrusted and list(untrusted) == \[k for k in parsed if k != "timestamp"\], "%s: untrusted payload is valid JSON, has no timestamp and keeps every other key in order" % name) string\_keys = sorted''',1) open(p,'w').write(t) E zsh tests/report\_payload\_golden\_test.sh 2>\&1|tail -30; python3 tests/report\_payload\_fields\_test.py|grep -v " ok"**

```
$ cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; python3 - <<'E'
p='tests/report_payload_golden_test.sh'
t=open(p).read()
t=t.replace('''mutate "buffer size 256''','''mutate "timestamp always omitted" '("if (Clock::isTrusted()) snprintf", "if (false) snprintf")'
mutate "timestamp never omitted" '("if (Clock::isTrusted()) snprintf", "if (true) snprintf")'
mutate "buffer size 256''',1)
open(p,'w').write(t)
p='tests/report_payload_fields_test.py'
t=open(p).read()
t=t.replace('''    common = found[0].replace('\\\\"', '"')
''','''    common = found[0].replace('\\\\"', '"')
    # WO-2026-12-07-001: the timestamp member is a trailing %s, empty when the clock is untrusted.
    stamp_src = '",\\\\"timestamp\\\\":%lu000"'
    if not common.endswith('"slp":%lu%s}') or "if (Clock::isTrusted()) snprintf(stampMember" not in body or stamp_src not in body:
        sys.exit("EXTRACT_FAILED: timestamp is not a conditional trailing member")
    common = common[:-len("%s}")] + ',"timestamp":%lu000}'
''',1)
t=t.replace('''        string_keys = sorted''','''        untrusted = json.loads(rendered.replace(',"timestamp":%s000' % WORST_VALUE["timestamp"], ""))
        check("timestamp" not in untrusted and list(untrusted) == [k for k in parsed if k != "timestamp"],
              "%s: untrusted payload is valid JSON, has no timestamp and keeps every other key in order" % name)

        string_keys = sorted''',1)
open(p,'w').write(t)
E
zsh tests/report_payload_golden_test.sh 2>&1|tail -30; python3 tests/report_payload_fields_test.py|grep -v "  ok"
```

<details>
<summary>19 lines</summary>

```
FAIL maxwidth_fltmax_m1: untrusted payload {"occupancy":1,"dailyoccupancy":71582788,"battery":100.00,"vc":4.20,"key1":"Disconnected","temp":340282346638528859811704183484516925440.00,"alerts":-128,"resets":255,"connecttime":65535,"fh":4294967295,"lfb":4294967295,"cyc":4294967295,"slp":4294967295}
FAIL sweep_1e29: untrusted payload {"occupancy":1,"dailyoccupancy":71582788,"battery":100.00,"vc":4.20,"key1":"Disconnected","temp":100000001504746621987668885504.00,"alerts":-128,"resets":255,"connecttime":65535,"fh":4294967295,"lfb":4294967295,"cyc":4294967295,"slp":4294967295}
FAIL sweep_1e30: untrusted payload {"occupancy":1,"dailyoccupancy":71582788,"battery":100.00,"vc":4.20,"key1":"Disconnected","temp":1000000015047466219876688855040.00,"alerts":-128,"resets":255,"connecttime":65535,"fh":4294967295,"lfb":4294967295,"cyc":4294967295,"slp":4294967295}
FAIL sweep_1e31: untrusted payload {"occupancy":1,"dailyoccupancy":71582788,"battery":100.00,"vc":4.20,"key1":"Disconnected","temp":9999999848243207295109594873856.00,"alerts":-128,"resets":255,"connecttime":65535,"fh":4294967295,"lfb":4294967295,"cyc":4294967295,"slp":4294967295}
FAIL sweep_1e32: untrusted payload {"occupancy":1,"dailyoccupancy":71582788,"battery":100.00,"vc":4.20,"key1":"Disconnected","temp":100000003318135351409612647563264.00,"alerts":-128,"resets":255,"connecttime":65535,"fh":4294967295,"lfb":4294967295,"cyc":4294967295,"slp":4294967295}
FAIL sweep_1e33: untrusted payload {"occupancy":1,"dailyoccupancy":71582788,"battery":100.00,"vc":4.20,"key1":"Disconnected","temp":999999994495727286427992885035008.00,"alerts":-128,"resets":255,"connecttime":65535,"fh":4294967295,"lfb":4294967295,"cyc":4294967295,"slp":4294967295}
FAIL sweep_1e34: untrusted payload {"occupancy":1,"dailyoccupancy":71582788,"battery":100.00,"vc":4.20,"key1":"Disconnected","temp":9999999790214767953607394487959552.00,"alerts":-128,"resets":255,"connecttime":65535,"fh":4294967295,"lfb":4294967295,"cyc":4294967295,"slp":4294967295}
FAIL sweep_1e35: untrusted payload {"occupancy":1,"dailyoccupancy":71582788,"battery":100.00,"vc":4.20,"key1":"Disconnected","temp":100000004091847875962975319375216640.00,"alerts":-128,"resets":255,"connecttime":65535,"fh":4294967295,"lfb":4294967295,"cyc":4294967295,"slp":4294967295}
FAIL sweep_1e36: untrusted payload {"occupancy":1,"dailyoccupancy":71582788,"battery":100.00,"vc":4.20,"key1":"Disconnected","temp":999999961690316245365415600208216064.00,"alerts":-128,"resets":255,"connecttime":65535,"fh":4294967295,"lfb":4294967295,"cyc":4294967295,"slp":4294967295}
FAIL sweep_1e37: untrusted payload {"occupancy":1,"dailyoccupancy":71582788,"battery":100.00,"vc":4.20,"key1":"Disconnected","temp":9999999933815812510711506376257961984.00,"alerts":-128,"resets":255,"connecttime":65535,"fh":4294967295,"lfb":4294967295,"cyc":4294967295,"slp":4294967295}
FAIL sweep_1e38: untrusted payload {"occupancy":1,"dailyoccupancy":71582788,"battery":100.00,"vc":4.20,"key1":"Disconnected","temp":99999996802856924650656260769173209088.00,"alerts":-128,"resets":255,"connecttime":65535,"fh":4294967295,"lfb":4294967295,"cyc":4294967295,"slp":4294967295}
190 vectors, 11 failures

--- occupancy format ---
       maximum payload: 238 bytes incl. NUL (buffer 256, longest key1 'Not Charging')

--- counting format ---
       maximum payload: 227 bytes incl. NUL (buffer 256, longest key1 'Not Charging')

--- the values behind the fields ---

report_payload_fields_test passed
<shellId: 11 completed with exit code 0>
```

</details>


---

<sub>1m 0s</sub>

### `bash`

**cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; python3 - \<\<'E' p='tests/report\_payload\_golden\_test.cpp' t=open(p).read() t=t.replace(''' const size\_t at = trustedData.rfind(",\\\\"timestamp\\\\":"); ''',''' const size\_t at = trustedData.rfind(",\\\\"timestamp\\\\":"); const bool truncated = trustedData.back() != '}'; // the 1e29+ temp sweep overflows 255 bytes; nothing to strip ''',1) t=t.replace("if (at == std::string::npos ||\\n std::string(obs.data) != trustedData.substr(0, at) + \\"}\\" ||","if (truncated ? strstr(obs.data, \\"timestamp\\") != nullptr : at == std::string::npos ||\\n std::string(obs.data) != trustedData.substr(0, at) + \\"}\\" ||",1) open(p,'w').write(t) E zsh tests/report\_payload\_golden\_test.sh 2>\&1|tail -30**

```
$ cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; python3 - <<'E'
p='tests/report_payload_golden_test.cpp'
t=open(p).read()
t=t.replace('''    const size_t at = trustedData.rfind(",\\"timestamp\\":");
''','''    const size_t at = trustedData.rfind(",\\"timestamp\\":");
    const bool truncated = trustedData.back() != '}';  // the 1e29+ temp sweep overflows 255 bytes; nothing to strip
''',1)
t=t.replace("if (at == std::string::npos ||\n        std::string(obs.data) != trustedData.substr(0, at) + \"}\" ||","if (truncated ? strstr(obs.data, \"timestamp\") != nullptr : at == std::string::npos ||\n        std::string(obs.data) != trustedData.substr(0, at) + \"}\" ||",1)
open(p,'w').write(t)
E
zsh tests/report_payload_golden_test.sh 2>&1|tail -30
```

<details>
<summary>22 lines</summary>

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
mutant caught: activeSensor null on closed boot
mutant caught: activeSensor skips PIR fallback
mutant caught: activeSensor consults factory over built sensor
mutant caught: key1 Discharging renamed
mutant caught: PRIVATE dropped from flags
mutant caught: event name changed
mutant caught: timestamp always omitted
mutant caught: timestamp never omitted
mutant caught: buffer size 256 -> 512
Report payload golden test passed
<shellId: 12 completed with exit code 0>
```

</details>


---

<sub>5m 12s</sub>

### `bash`

**cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; python3 - \<\<'E' p='docs/counting/v50-parity-spec.md' L=open(p).read().split('\\n') i=\[k for k,l in enumerate(L) if l.startswith('| Report timestamp |')\]\[0\] L.insert(i+1,'| Report timestamp, clock untrusted | v50 sends its device time regardless (Cornelius-02 lost five weeks to 400s) | GCC omits \`timestamp\` when \`Clock::isTrusted()\` is false and Ubidots stamps the report on arrival (\`src/cloud/ReportPublisher.cpp\`) | \*\*Deviation.\*\* Chip. | 2026-12-07 |') open(p,'w').write('\\n'.join(L)) E git diff docs | grep '^\[+-\]' | cut -c1-80 fail=0;n=0 for f in tests/\*.sh; do n=\$((n+1)); zsh \$f >/dev/null 2>\&1 || { echo FAIL \$f; fail=\$((fail+1)); }; done for f in tests/\*.py; do n=\$((n+1)); python3 \$f >/dev/null 2>\&1 || { echo FAIL \$f; fail=\$((fail+1)); }; done echo "\$((n-fail))/\$n"**

```
$ cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; python3 - <<'E'
p='docs/counting/v50-parity-spec.md'
L=open(p).read().split('\n')
i=[k for k,l in enumerate(L) if l.startswith('| Report timestamp |')][0]
L.insert(i+1,'| Report timestamp, clock untrusted | v50 sends its device time regardless (Cornelius-02 lost five weeks to 400s) | GCC omits `timestamp` when `Clock::isTrusted()` is false and Ubidots stamps the report on arrival (`src/cloud/ReportPublisher.cpp`) | **Deviation.** Chip. | 2026-12-07 |')
open(p,'w').write('\n'.join(L))
E
git diff docs | grep '^[+-]' | cut -c1-80
fail=0;n=0
for f in tests/*.sh; do n=$((n+1)); zsh $f >/dev/null 2>&1 || { echo FAIL $f; fail=$((fail+1)); }; done
for f in tests/*.py; do n=$((n+1)); python3 $f >/dev/null 2>&1 || { echo FAIL $f; fail=$((fail+1)); }; done
echo "$((n-fail))/$n"
```

```
--- a/docs/counting/v50-parity-spec.md
+++ b/docs/counting/v50-parity-spec.md
+| Report timestamp, clock untrusted | v50 sends its device time regardless (Cor
135/135
<shellId: 13 completed with exit code 0>
```


---

<sub>1m 6s</sub>

### `bash`

**cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; grep -n -B3 -A25 "Mandatory: local toolchain" AI\_DEVELOPMENT\_WORKFLOW.md | head -70**

`$ cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; grep -n -B3 -A25 "Mandatory: local toolchain" AI_DEVELOPMENT_WORKFLOW.md | head -70`

<details>
<summary>30 lines</summary>

```
415-two of its four functions absent from the artifact, having passed every other
416-verification.
417-
418:#### Mandatory: local toolchain build
419-
420-Every change must be built with the **local Device OS toolchain** before Stage 7
421-can pass. The Particle cloud compile is **not** a check at all since 5 Nov 2026:
422-the release build is the CI build (see "Release gate: the CI build", below).
423-
424-The two use different include-search orders. A source file can compile cleanly in
425-the cloud and fail locally — or the reverse — so a cloud build passing is **not**
426-evidence that the firmware builds. The most common form is a header name that
427-collides with one Device OS ships (`Config.h` is the known case; Device OS has
428-`services/inc/Config.h`). Within `src/`, subdirectory files include app headers
429-by relative path (`"../Config.h"`) precisely to avoid this; a bare include is
430-resolution-order dependent and may work only by accident.
431-
432-    export PATH=~/.particle/toolchains/buildtools/1.1.1/bin:~/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH
433-    cd ~/.particle/toolchains/deviceOS/6.6.0/main
434-    make -s PLATFORM=boron APPDIR=<copy-of-tree> TARGET_DIR=<copy>/localbuild \
435-         DEVICE_OS_PATH=~/.particle/toolchains/deviceOS/6.6.0 \
436-         BUILD_PATH_BASE=<fresh scratch dir that doesn't exist yet>
437-
438-This is also the build that produces the symbolised ELF the linkage check above
439-requires, so the two checks share the work.
440-
441-Use a new `BUILD_PATH_BASE` for each build type (see §2, "Verifying compile-time
442-flags"); `make clean-user` does not clean this path.
443-
<shellId: 14 completed with exit code 0>
```

</details>


---

<sub>8m 34s</sub>

### `bash`

**cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; S=build-tmp/WO-2026-12-07-001-stage6; mkdir -p \$S/base \$S/new git archive HEAD | tar -x -C \$S/base rsync -a --exclude .git --exclude build-tmp ./ \$S/new/ export PATH=\~/.particle/toolchains/buildtools/1.1.1/bin:\~/.particle/toolchains/gcc-arm/10.2.1/bin:\$PATH for v in base new; do ( cd \~/.particle/toolchains/deviceOS/6.6.0/main \&\& make -s PLATFORM=boron APPDIR=\$OLDPWD/\$S/\$v TARGET\_DIR=\$OLDPWD/\$S/\$v/localbuild DEVICE\_OS\_PATH=\~/.particle/toolchains/deviceOS/6.6.0 BUILD\_PATH\_BASE=\$OLDPWD/\$S/bp\_\$v >\$OLDPWD/\$S/\$v.log 2>\&1; echo \$v rc=\$? ) ; done**

```
$ cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; S=build-tmp/WO-2026-12-07-001-stage6; mkdir -p $S/base $S/new
git archive HEAD | tar -x -C $S/base
rsync -a --exclude .git --exclude build-tmp ./ $S/new/
export PATH=~/.particle/toolchains/buildtools/1.1.1/bin:~/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH
for v in base new; do ( cd ~/.particle/toolchains/deviceOS/6.6.0/main && make -s PLATFORM=boron APPDIR=$OLDPWD/$S/$v TARGET_DIR=$OLDPWD/$S/$v/localbuild DEVICE_OS_PATH=~/.particle/toolchains/deviceOS/6.6.0 BUILD_PATH_BASE=$OLDPWD/$S/bp_$v >$OLDPWD/$S/$v.log 2>&1; echo $v rc=$? ) ; done
```

```
base rc=0
new rc=0
<shellId: 15 completed with exit code 0>
```


---

<sub>8m 37s</sub>

### `bash`

**cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6; export PATH=\~/.particle/toolchains/gcc-arm/10.2.1/bin:\$PATH; for v in base new; do ls \$v/localbuild/\*.elf; arm-none-eabi-size \$v/localbuild/\*.elf; grep -ci "warning" \$v.log; grep -i "warning" \$v.log|grep "src/"|head -3; done**

`$ cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6; export PATH=~/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH; for v in base new; do ls $v/localbuild/*.elf; arm-none-eabi-size $v/localbuild/*.elf; grep -ci "warning" $v.log; grep -i "warning" $v.log|grep "src/"|head -3; done`

<details>
<summary>15 lines</summary>

```
base/localbuild/base.elf
   text	   data	    bss	    dec	    hex	filename
 151308	   1114	   2256	 154678	  25c36	base/localbuild/base.elf
6
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/base//src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/base//src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/base/lib/LocalTimeRK/src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
new/localbuild/new.elf
   text	   data	    bss	    dec	    hex	filename
 151340	   1114	   2256	 154710	  25c56	new/localbuild/new.elf
6
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/new//src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/new//src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/new/lib/LocalTimeRK/src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
<shellId: 16 completed with exit code 0>
```

</details>


---

<sub>8m 39s</sub>

### `bash`

**cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; git diff --numstat -- src/ tests/ docs/; git status --short**

`$ cd /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; git diff --numstat -- src/ tests/ docs/; git status --short`

<details>
<summary>11 lines</summary>

```
1	0	docs/counting/v50-parity-spec.md
5	2	src/cloud/ReportPublisher.cpp
9	0	tests/report_payload_fields_test.py
11	0	tests/report_payload_golden_test.cpp
2	0	tests/report_payload_golden_test.sh
 M docs/counting/v50-parity-spec.md
 M src/cloud/ReportPublisher.cpp
 M tests/report_payload_fields_test.py
 M tests/report_payload_golden_test.cpp
 M tests/report_payload_golden_test.sh
<shellId: 17 completed with exit code 0>
```

</details>


---

<sub>8m 46s</sub>

### Copilot

An untrusted clock now drops `,"timestamp":…000` from the report, and the trusted payload is unchanged. Nothing is committed; the changes are uncommitted on the branch. I'm Claude Sonnet 5.5; I did not set a reasoning level.

**`git diff --numstat`**
- `src/cloud/ReportPublisher.cpp`: +5/−2, net +3 (target +4, cap +8).
- `docs/counting/v50-parity-spec.md`: +1.
- `tests/report_payload_fields_test.py`: +9.
- `tests/report_payload_golden_test.cpp`: +11.
- `tests/report_payload_golden_test.sh`: +2.

**Verification**
- **Golden test:** `zsh tests/report_payload_golden_test.sh` passes with 190 vectors and 0 failures. Both new mutants were caught ("timestamp always omitted" and "timestamp never omitted"), along with all the existing ones.
- **Fields test:** `python3 tests/report_payload_fields_test.py` passes.
- **Full host suite:** 135/135 (`.sh` via zsh, `.py` via python3).
- **Device OS 6.6.0 Boron build:** both builds succeeded, each with its own fresh `BUILD_PATH_BASE`.

| Build | text | data | bss |
|---|---|---|---|
| Base (HEAD) | 151308 | 1114 | 2256 |
| Change | 151340 | 1114 | 2256 |

Text grows by 32 bytes. Both builds show the same 6 warnings, so the change adds none. The ones in `src/` are `ConnectivityFailsafeTest.cpp` and `SensorManager.cpp`.

**Notes**
- **Untrusted coverage:** the golden test replays every existing vector with an untrusted clock. That covers counting, occupancy, and `stampOverride`. It checks that the output equals the trusted payload minus the timestamp member. I did not touch the fixture.
- **Truncated payloads:** the 1e29–1e38 temp vectors already overflow the 255-byte buffer when trusted, so they have no timestamp to strip. For those the test only checks that the untrusted payload has no `timestamp`.
- **Fields test:** `report_payload_fields_test.py` now expects the conditional trailing `%s`. It also checks that the untrusted payload parses as JSON and keeps every other key in order.
- **Include:** I did not add `#include "time/Clock.h"`. It already arrives through `State_Common.h`, and an explicit include would have cost a budget line.
- **Scratch files:** they are in `build-tmp/WO-2026-12-07-001-stage6/`.

---

<sub>Generated by [GitHub Copilot CLI](https://github.com/features/copilot/cli)</sub>
