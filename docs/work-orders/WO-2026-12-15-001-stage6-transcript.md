# Copilot CLI Session

> [!NOTE]
> - **Session ID:** `3b72de2f-87b4-44c0-ad2a-8f06d84e2953`  
> - **Started:** 12/16/2026, 10:45:53 AM  
> - **Duration:** 16m 36s  
> - **Exported:** 12/16/2026, 11:02:29 AM  

---

<sub>4s</sub>

### User

Implement per the dispatch in docs/work-orders/WO-2026-12-15-001-stage6-copilot-dispatch.md. The WO is the binding spec wherever the dispatch refers to it. Do not commit, push, merge, or release.

---

<sub>9s</sub>

### Copilot

I’ll treat the dispatch and referenced work order as the acceptance contract, then implement and run the prescribed validation without touching Git history.

---

<sub>9s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-15-001-stage6-copilot-dispatch.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-15-001-stage6-copilot-dispatch.md`

<details>
<summary>24 lines</summary>

```
AGENT: Copilot · MODEL: gpt-5.6-sol (standard tier, as WO-2026-12-10-001; probed accepted 16 Dec 2026, Copilot CLI 1.0.125) · REASONING: medium
AUTHORIZATION SCOPE: in this checkout (branch `wo/2026-12-15-001-daily-total-untrusted`), edit `src/sensors/PIRSensor.cpp` (and, only if the host-test harness or a stub needs it, nothing else under `src/`: report instead), edit or add host tests under `tests/` (the three named below and `tests/fixtures/report_payload_golden.txt`, and any host stub the new calls need), run host tests and the local Device OS 6.6.0 build; write scratch files only under `build-tmp/WO-2026-12-15-001-stage6/` / NOT authorized: git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, editing any other file, adding a persisted field, changing the sensor interface (`reportFields` signature), deleting anything you didn't create (including `build-tmp/` itself), touching any file outside this checkout.

# Stage 6 dispatch: WO-2026-12-15-001, no daily total when the clock can't place it

**Binding spec:** `docs/work-orders/WO-2026-12-15-001-no-daily-total-when-untrusted.md`, **including Amendment 1 at the end, which overrides the body where they differ**. Step 0: `WO-2026-12-15-001-step0-report.md`. Base: `f240439` (`src/` equals `main` `9e7d6de`).

## Do
1. In `PIRSensor::reportFields` (`src/sensors/PIRSensor.cpp:25`), occupancy branch: emit `"occupancy":%d,` always. Emit `"dailyoccupancy":%lu,` only when it can be placed on a day: `Clock::isTrusted()` **and not** (`DailyBoundary::check(Time.now()).due` **and** `SystemConfig::get_lastDailyCleanup() + 90000 < boundary`, from the same `check` result). Use the existing 25 h constant as a literal or a named constant; do not add a persisted field or change any signature. The JSON must stay valid with the trailing comma behaviour the caller expects (the member before it ends with a comma; check `ReportPublisher.cpp` and keep the output well formed either way). Counting-mode output stays byte-identical.
2. Include the headers the new calls need (`time/Clock.h`, `time/DailyBoundary.h`, using relative-path style consistent with the file).
3. Update the three tests: `tests/report_payload_golden_test.sh` (+ `tests/fixtures/report_payload_golden.txt` if the golden changes; the trusted normal-day payload should NOT change), `tests/report_payload_fields_test.py`, `tests/occupancy_report_by_mode_test.cpp`. Cases, per the WO "Tests":
   - untrusted: `dailyoccupancy` absent, `occupancy` present, JSON valid;
   - trusted normal day, including the close report (due, `lastDailyCleanup` one day back, with 86400-delay and 90000-delay margins): unchanged;
   - recovery: due and `lastDailyCleanup + 90000 < boundary`: absent; after the boundary (cleanup done, `lastDailyCleanup = now`): fresh total present;
   - same-day blip: untrusted then trusted, total present again;
   - mutation: removing the trust check fails a test; removing the overdue check fails a test. Show each failing (on a scratch copy outside `src/`, not the tracked file).
   Use whatever host stubs exist for `Clock`, `DailyBoundary` and `SystemConfig`; adding a stub setter is allowed, say so.

## Budget
`src/`: **+4 net target, hard cap +8** (`git diff f240439 --numstat -- src/`; removed lines count). Above +8: stop and report. Do not compress code to fit.

## Verify (run, report the real output)
1. New and changed tests pass; each mutation fails the intended test.
2. The full host suite (`.sh` via zsh, `.py` via python3): report `N/N`. `thermal_coupling_structural_test.py` fails while source copies sit under `build-tmp/`; keep none there, and say if that is the only failure.
3. Local Device OS 6.6.0 Boron builds, fresh `BUILD_PATH_BASE` under your scratch directory, **both the default build and the second build type the repo requires (see AI_DEVELOPMENT_WORKFLOW.md §2 "Verifying compile-time flags" and §3 "local toolchain build")**: text/data/bss, any new `src/` warning. Baseline: build `f240439` the same way and report both.
4. Linkage: `nm` on the symbolised ELF shows the new references (`Clock::isTrusted`, `DailyBoundary::check`) are reached from `PIRSensor::reportFields`, which already has its production call site in `ReportPublisher`.

If the change cannot be made as specified, stop and report; do not redesign.

## Report
Model and reasoning level actually used; `git diff f240439 --numstat -- src/ tests/ docs/`; each command with its result; any stub added; any deviation. Leave everything uncommitted.
```

</details>


---

<sub>9s</sub>

### `glob`

**/Users/chipmc/Projects/Firmware/Generalized-Core-Counter**

`"**/{AGENTS.md,CLAUDE.md,README.md,Makefile,package.json,project.properties,platformio.ini}"`

<details>
<summary>34 matches</summary>

```
[glob: 28 path(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; grouped by directory]

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/lib/ (21 path(s))
  AB1805_RK/README.md
  BackgroundPublishRK/README.md
  DeviceInfoLedger/README.md
  DeviceInfoLedger/automated-test/UnitTestLib/README.md
  DeviceInfoLedger/project.properties
  LocalTimeRK/README.md
  LocalTimeRK/automated-test/UnitTestLib/README.md
  LocalTimeRK/more-examples/Clock/project.properties
  LocalTimeRK/project.properties
  PublishQueuePosixRK/README.md
  PublishQueuePosixRK/more-tests/automated-test/README.md
  PublishQueuePosixRK/more-tests/automated-test/project.properties
  PublishQueuePosixRK/project.properties
  SequentialFileRK/README.md
  SequentialFileRK/project.properties
  StorageHelperRK/README.md
  StorageHelperRK/automated-test/UnitTestLib/README.md
  StorageHelperRK/more-examples/51-spiffs/project.properties
  StorageHelperRK/more-examples/52-sdfat/project.properties
  StorageHelperRK/more-examples/53-fram/project.properties
  StorageHelperRK/project.properties

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/ (4 path(s))
  archive/README.md
  archive/docs_2026-11-grok-progress/reviews/2026-11-grok-progress/README.md
  config/README.md
  reviews/2026-11-grok-progress/README.md

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/ (2 path(s))
  README.md
  project.properties

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/ (1 path(s))
  README.md

[extensions: .md=17, .properties=11]
```

</details>


---

<sub>9s</sub>

### `bash`

**Inspect repository status**

`$ git --no-pager status --short --branch`

```
## wo/2026-12-15-001-daily-total-untrusted...origin/wo/2026-12-15-001-daily-total-untrusted
<shellId: 0 completed with exit code 0>
```


---

<sub>12s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-15-001-no-daily-total-when-untrusted.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-15-001-no-daily-total-when-untrusted.md`

<details>
<summary>51 lines</summary>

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
```

</details>


---

<sub>12s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-15-001-step0-report.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-15-001-step0-report.md`

<details>
<summary>7 lines</summary>

```
# WO-2026-12-15-001 Step 0 report (Claude Code, read-only, 15-16 Dec 2026; accepted by the architect)

Base `9e7d6de` (`src/` equals the WO's `4a7cce0`).

1. **Webhook template.** `Ubidots-Sensor-Hook-v1` (Particle integration 698c7f8d0fc4503f57428c3e) maps fields one by one: `"dailyoccupancy": "{{dailyoccupancy}}"`, `noDefaults` true. An absent field most likely renders `""`. Ubidots' handling of an empty variable is not known from here. The response template is `{{occupancy.0.status_code}}`, so a rejection of `dailyoccupancy` alone would still show 201 in the archive. The #264 bench proved an empty `timestamp=` in the URL, not an empty variable.
2. **Recovery report (Dev-09, 4 Dec).** Serial log: 06:08:01Z `ClockResync: sync advanced`; 06:08:15Z `Daily boundary reached (boundary=1796306400 last=1795615202 now=1796364461 close=22)`; 06:08:17Z `OccAnom ... prev=86331`; 06:08:29Z `Report: occ=0 totalMin=1438`; 06:08:32Z `Running Daily Cleanup`. Exactly one report was built trusted before the boundary cleared the total, stamped `boundary-1` (3 Dec 13:59:59Z). The archive holds no event with that stamp (delivery unknown). The next report (stamp 06:08:04Z) carried 0. `boundary - lastDailyCleanup` = 691198 s (8 days). Proposed condition: due and `lastDailyCleanup + 90000 < boundary`, from `DailyBoundary::check` (`src/time/DailyBoundary.cpp:27`) and `SystemConfig::get_lastDailyCleanup()`; no persisted flag. `handleReportingState` (`src/state/State_Report.cpp:35-77`) builds the report (`publishData(due ? boundary - 1 : 0)`) before `dailyCleanup()` and `set_lastDailyCleanup(now)`.
3. **Normal close.** After a cleanup `lastDailyCleanup` is `now` (at or after the boundary), so the next boundary minus it is 86400 - delay (90000 - delay on a 25 h day), never above 90000: the close report keeps its total.
4. **Same-day blips.** Only reports built while untrusted omit the field; the untrusted-piece credit keeps accumulating (`src/state/State_Common.h:401`), and the first trusted report afterwards carries the running total.
Side effect: fresh or factory-reset device (`lastDailyCleanup` 0) omits the total on its first close report.
```

</details>


---

<sub>12s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/AI\_DEVELOPMENT\_WORKFLOW.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/AI_DEVELOPMENT_WORKFLOW.md`

```
File too large to read at once (57.6 KB). Consider using the rg tool to search within the file, or view with view_range to read specific sections.
```


---

<sub>12s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/sensors/PIRSensor.cpp.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/sensors/PIRSensor.cpp`

<details>
<summary>30 lines</summary>

```
// src/PIRSensor.cpp
#include "sensors/PIRSensor.h"
#include "device_pinout.h"
#include "persist/CurrentReadings.h"
#include "persist/SystemConfig.h"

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
        snprintf(out, len, "\"occupancy\":%d,\"dailyoccupancy\":%lu,",
                 CurrentReadings::get_occupied() ? 1 : 0,
                 (unsigned long)(CurrentReadings::get_totalOccupiedSeconds() / 60UL));
    } else {
        snprintf(out, len, "\"hourly\":%i,\"daily\":%i,",
                 CurrentReadings::get_hourlyCount(), CurrentReadings::get_dailyCount());
    }
}
```

</details>


---

<sub>12s</sub>

### `view` — Failed

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/publish/ReportPublisher.cpp.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/publish/ReportPublisher.cpp`

```
Path does not exist
```


---

<sub>12s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report\_payload\_golden\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.sh`

<details>
<summary>135 lines</summary>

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

<sub>12s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report\_payload\_fields\_test.py.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_fields_test.py`

<details>
<summary>192 lines</summary>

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

        untrusted = json.loads(rendered.replace(',"timestamp":%s000' % WORST_VALUE["timestamp"], ""))
        check("timestamp" not in untrusted and list(untrusted) == [k for k in parsed if k != "timestamp"],
              "%s: untrusted payload is valid JSON, has no timestamp and keeps every other key in order" % name)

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
```

</details>


---

<sub>12s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy\_report\_by\_mode\_test.cpp.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp`

```
File too large to read at once (35.5 KB). Consider using the rg tool to search within the file, or view with view_range to read specific sections.
```


---

<sub>12s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/fixtures/report\_payload\_golden.txt.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/fixtures/report_payload_golden.txt`

```
File too large to read at once (44.1 KB). Consider using the rg tool to search within the file, or view with view_range to read specific sections.
```


---

<sub>17s</sub>

### Copilot

The binding condition is precise and fits the source budget. I’m now mapping the existing host harness and build commands so the implementation uses production code paths rather than duplicating behavior in tests.

---

<sub>17s</sub>

### `rg`

**Verifying compile-time flags|local toolchain build|BUILD\_PATH\_BASE|Device OS 6\\.6\\.0**

`"Verifying compile-time flags|local toolchain build|BUILD_PATH_BASE|Device OS 6\.6\.0" (AI_DEVELOPMENT_WORKFLOW.md)`

<details>
<summary>154 matches</summary>

````
[grep content: 152 matches across 1 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; delimited groups]

AI_DEVELOPMENT_WORKFLOW.md (152 match(es)):
  74-   Must not merge or release code.
  75- - Must not merge pull requests. Agents may open PRs; only the user merges. A request to "open a PR" never includes merging. (Added 2026-10-02: the v33 PR was merged when only opening it was intended.)
  76- - Must not operate, configure, restart, or update Fleet devices.
  77- - Fleet Ops access must be read-only.
  78- - May write planning artifacts or draft GitHub issues only where specifically authorized.
  79- - Must not write hidden or cryptically named temporary artifacts. See
  80-   "Temporary build and test artifacts" below.
  81- 
  82: ### Verifying compile-time flags — all agents
  83- 
  84- Applies to Copilot, Codex, and Claude Code equally.
  85- 
  86- Several features in this project are gated by build flags in
  87- `src/BuildProfile.h` (`ENABLE_RTC_SKEW_TEST`, `ENABLE_PMIC_CHARGE_CYCLE_TEST`,
  88- `ENABLE_DIAGNOSTICS_PUBLISH_MODE`, `ENABLE_BORON_USB_SOURCE_OVERRIDE`). Some of
  89- them, when enabled, deliberately do harmful things — the RTC skew hook writes a
  90- knowingly wrong time to the AB1805. The claim "this compiles out of a default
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
  410- cleanly, pass a full unit-test suite, and contribute nothing whatsoever to
  411- device behavior. Passing tests are evidence that code is *correct*, never that
  412- it is *connected*.
  413- 
  414- This check was added on 2026-08-25 after WO-2026-08-25-001 reached Stage 7 with
  415- two of its four functions absent from the artifact, having passed every other
  416- verification.
  417- 
  418: #### Mandatory: local toolchain build
  419- 
  420- Every change must be built with the **local Device OS toolchain** before Stage 7
  421- can pass. The Particle cloud compile is **not** a check at all since 5 Nov 2026:
  422- the release build is the CI build (see "Release gate: the CI build", below).
  423- 
  424- The two use different include-search orders. A source file can compile cleanly in
  425- the cloud and fail locally — or the reverse — so a cloud build passing is **not**
  426- evidence that the firmware builds. The most common form is a header name that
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
  547- 
  548- ```
  549- codex exec -m <model> -c model_reasoning_effort="<level>" -s workspace-write \
  550-   -o docs/work-orders/<WO>-stage7-r<N>-verdict.md - < docs/work-orders/<WO>-stage7-r<N>-codex-dispatch.md
  551- ```
  552- 
  553- `<N>` is the round number. The names are never reused across rounds: fixed names caused a round-2 run to be fed the round-1 dispatch, and an `-o` file to be overwritten by a later message (3 Nov 2026). `-o` stores the agent's last message, so the dispatch asks for the complete verdict in the final message.
  554- 
  555: `codex review --uncommitted` is not used: it rejects custom instructions (CLI 0.154.0). Codex's sandbox has no network; the CI build is the release build (see "Release gate" in §3), and Stage 7 uses the local toolchain build.
  556- 
  557- **Copilot** (Stage 6) is dispatched with its CLI, `copilot -p`:
  558- 
  559- ```
  560- copilot --model <model> --reasoning-effort <level> \
  561-   -p "Implement per the dispatch in docs/work-orders/<WO>-stage6-copilot-dispatch.md. The WO is the binding spec wherever the dispatch refers to it. Do not commit, push, merge, or release." \
  562-   --allow-all-tools --add-dir ~/.particle/toolchains \
  563-   --allow-url=api.particle.io --allow-url=binaries.particle.io \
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
````

</details>


---

<sub>17s</sub>

### `rg`

**PIRSensor|dailyoccupancy|Clock|DailyBoundary|SystemConfig|reportFields|int main**

`"PIRSensor|dailyoccupancy|Clock|DailyBoundary|SystemConfig|reportFields|int main" (tests/occupancy_report_by_mode_test.cpp)`

<details>
<summary>259 matches</summary>

```
[grep content: 257 matches across 1 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests; delimited groups]

occupancy_report_by_mode_test.cpp (257 match(es)):
  39- 
  40- #include "MyPersistentData.h"
  41- #include "persist/CurrentReadings.h"
  42- #include "persist/PowerConfig.h"
  43- #include "persist/RecoveryState.h"
  44: #include "persist/SystemConfig.h"
  45- #include "power/BatteryAuthority.h"
  46- #include "power/ConnectDecision.h"
  47- #include "power/ConnectivityPolicy.h"
  48- #include "power/PowerManager.h"
  49- 
  57- std::vector<size_t> validateSizes;
  58- int initializeCalls = 0;
  59- }  // namespace StorageHelperRK
  60- 
  61- bool publishDiagnosticSafe(const char *, const char *, PublishFlags) { return true; }
  62: bool isClockTrusted() { return true; }
  63: namespace Clock {
  64- enum class Openness { Open, Closed, Unknown };
  65- bool trusted = true;
  66- Openness opennessValue = Openness::Open;
  67- bool isTimeValid() { return true; }
  68- bool isTrusted() { return trusted; }
  69- Openness openness() { return opennessValue; }
  70: }  // namespace Clock
  71- 
  72: // WO-2026-10-29-002: the last close boundary, as DailyBoundary::check() reports it.
  73: namespace DailyBoundary {
  74- struct Result {
  75-   bool due;
  76-   time_t boundary;
  77-   uint8_t close;
  78- };
  79- time_t boundaryValue = 0;
  80- Result check(time_t) { return {false, boundaryValue, 0}; }
  81: }  // namespace DailyBoundary
  82- 
  83- namespace Config {
  84- bool configValid = true;
  85- uint32_t occupancyDebounceMsForRuntime() { return 300000UL; }
  86- bool isValid(bool) { return configValid; }
  248-   handleOccupancyMode();
  249- }
  250- 
  251- namespace {
  252- 
  253: constexpr uint8_t kConnected = SystemConfig::CONNECTED;
  254: constexpr uint8_t kIntermittent = SystemConfig::INTERMITTENT;
  255: constexpr uint8_t kDisconnected = SystemConfig::DISCONNECTED;
  256: constexpr uint8_t kKeepAlive = SystemConfig::INTERMITTENT_KEEP_ALIVE;
  257- 
  258- struct ModeCase {
  259-   const char *name;
  260-   uint8_t configured;
  261-   bool lowBattery;
  271- };
  272- 
  273- constexpr unsigned long kDebounceMs = 300000UL;
  274- 
  275- void arm(const ModeCase &m) {
  276:   SystemConfig::set_sensorMode(SystemConfig::OCCUPANCY);
  277:   SystemConfig::set_connectionMode(m.configured);
  278-   PowerConfig::set_lowBatteryMode(m.lowBattery);
  279:   SystemConfig::set_lastHookResponse(0);
  280:   SystemConfig::set_lastConnection(0);
  281-   RecoveryState::set_lastAlertTime(0);
  282-   CurrentReadings::set_occupied(false);
  283-   CurrentReadings::set_occupancyStartTime(0);
  284-   CurrentReadings::set_totalOccupiedSeconds(0);
  285-   CurrentReadings::set_lastOccupancyEvent(0);
  286:   Clock::trusted = true;
  287:   Clock::opennessValue = Clock::Openness::Open;
  288-   Config::configValid = true;
  289-   Time.nowValue = 1750000000;
  290-   millisValue = 1000000;
  291-   session = SessionState();
  292-   state = IDLE_STATE;
  468- void testWakeClosesUntrustedPieceWithLedOff() {
  469-   for (const ModeCase &m : kModes) {
  470-     arm(m);
  471-     occupiedPastDebounce(SLEEPING_STATE);
  472-     ledOn = false;
  473:     Clock::trusted = false;
  474-     session.pieceUntrusted = true;
  475-     session.occupancyStartMs = CurrentReadings::get_lastOccupancyEvent() - 60000UL;
  476-     const uint32_t before = CurrentReadings::get_totalOccupiedSeconds();
  477-     wakeKind = WAKE_PIR;
  478-     sleepPass();
  482-       CHECK_MODE(m, state == REPORTING_STATE && wentTo("sleep-occupancy-debounce-report"), "untrusted piece, LED low: the close reports");
  483-     }
  484-     arm(m);
  485-     occupiedPastDebounce(SLEEPING_STATE);
  486-     ledOn = false;
  487:     Clock::trusted = true;
  488-     session.pieceUntrusted = false;
  489-     const uint32_t trustedBefore = CurrentReadings::get_totalOccupiedSeconds();
  490-     wakeKind = WAKE_PIR;
  491-     sleepPass();
  492-     CHECK_MODE(m, CurrentReadings::get_totalOccupiedSeconds() == trustedBefore && CurrentReadings::get_occupied(),
  493-                "trusted piece, LED low: the wake path is unchanged (no close)");
  494:     Clock::trusted = true;
  495-   }
  496- }
  497- 
  498- // --- The soak: the end is latched by the main-loop handler while SLEEPING -------
  499- // Pass N is a timer wake whose end gate is false (the LED was switched off).
  597- void setupConfigInvalid() { Config::configValid = false; }
  598- void setupServiceRequest() { session.serviceRequestTriggered = true; }
  599- void setupAlert40() {
  600-   RecoveryState::raiseAlert(40);
  601-   RecoveryState::set_lastAlertTime(0);
  602:   SystemConfig::set_lastHookResponse(Time.nowValue - 7 * 3600);
  603:   SystemConfig::set_lastConnection(Time.nowValue - 3600);
  604- }
  605- 
  606- const ExitCase kExits[] = {
  607-     {"config invalid", "config invalid", setupConfigInvalid},
  608-     {"service request", "service request", setupServiceRequest},
  670- 
  671- // --- WO-2026-10-29-002: occupancy ends at the close ------------------------------
  672- // "close:" checks. The boundary is 300 s before "now"; a session that started 600 s ago was open at it.
  673- constexpr time_t kSinceBoundary = 300;
  674- 
  675: void armClosed(const ModeCase &m, Clock::Openness o) {
  676-   arm(m);
  677:   Clock::opennessValue = o;
  678:   DailyBoundary::boundaryValue = Time.nowValue - kSinceBoundary;
  679- }
  680- 
  681- // A session open at the close, debounce already expired, as the awake loop finds it.
  682- void openAtCloseDebounceExpired() {
  683-   CurrentReadings::set_occupied(true);
  689- }
  690- 
  691- void testEndsAtClose() {
  692-   for (const ModeCase &m : kModes) {
  693-     // The cleanup's explicit-boundary close credits to the boundary and ends the session.
  694:     armClosed(m, Clock::Openness::Closed);
  695-     CurrentReadings::set_occupied(true);
  696-     CurrentReadings::set_occupancyStartTime(Time.nowValue - 600);
  697:     closeOccupancySessionSafely("daily-cleanup", DailyBoundary::boundaryValue);
  698-     CHECK_MODE(m, !CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 300,
  699-                "close: a session open at the close is credited to the close and ended");
  700- 
  701-     // Awake detection after the close: nothing starts, nothing is credited.
  702:     armClosed(m, Clock::Openness::Closed);
  703-     sensorEvent = true;
  704-     loopOnce();
  705-     CHECK_MODE(m, !CurrentReadings::get_occupied() && !ledOn && !session.occupancyChangeTriggered &&
  706-                       state == IDLE_STATE && !anyOccupancyReport(),
  707-                "close: an awake detection after the close starts nothing");
  708-     CHECK_MODE(m, CurrentReadings::get_totalOccupiedSeconds() == 0, "close: an awake detection adds nothing");
  709- 
  710-     // ... and does not extend a session still open (no debounce restart).
  711:     armClosed(m, Clock::Openness::Closed);
  712-     CurrentReadings::set_occupied(true);
  713-     CurrentReadings::set_occupancyStartTime(Time.nowValue - 100);
  714-     CurrentReadings::set_lastOccupancyEvent(millisValue - 5000);
  715-     sensorEvent = true;
  716-     loopOnce();
  717-     CHECK_MODE(m, CurrentReadings::get_lastOccupancyEvent() == millisValue - 5000,
  718-                "close: an awake detection does not extend an open session");
  719- 
  720-     // A PIR wake after the close: nothing starts.
  721:     armClosed(m, Clock::Openness::Closed);
  722-     state = SLEEPING_STATE;
  723-     wakeKind = WAKE_PIR;
  724-     sleepPass();
  725-     CHECK_MODE(m, !CurrentReadings::get_occupied() && !ledOn && !session.occupancyChangeTriggered && !anyOccupancyReport(),
  726-                "close: a PIR wake after the close starts nothing");
  727-     CHECK_MODE(m, CurrentReadings::get_totalOccupiedSeconds() == 0, "close: a PIR wake adds nothing");
  728- 
  729-     // ... and does not extend a session still open.
  730:     armClosed(m, Clock::Openness::Closed);
  731-     CurrentReadings::set_occupied(true);
  732-     CurrentReadings::set_occupancyStartTime(Time.nowValue - 100);
  733-     CurrentReadings::set_lastOccupancyEvent(millisValue - 5000);
  734-     ledOn = true;
  735-     ledRemainingSec = 60000;
  738-     sleepPass();
  739-     CHECK_MODE(m, CurrentReadings::get_lastOccupancyEvent() == millisValue - 5000 && ledRemainingSec == 60000,
  740-                "close: a PIR wake does not extend an open session");
  741- 
  742-     // A debounce that expires after the boundary credits only to the boundary.
  743:     armClosed(m, Clock::Openness::Closed);
  744-     openAtCloseDebounceExpired();
  745-     loopOnce();
  746-     CHECK_MODE(m, !CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 300,
  747-                "close: an awake debounce expiring after the boundary credits only to the boundary");
  748:     armClosed(m, Clock::Openness::Closed);
  749-     openAtCloseDebounceExpired();
  750-     state = SLEEPING_STATE;
  751-     wakeKind = WAKE_OTHER;
  752-     sleepPass();
  753-     CHECK_MODE(m, !CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == 300,
  754-                "close: a wake debounce expiring after the boundary credits only to the boundary");
  755- 
  756-     // The next day starts at 0: after the cleanup's zeroing, a whole night of detections adds nothing.
  757:     armClosed(m, Clock::Openness::Closed);
  758-     for (int i = 0; i < 5; ++i) {
  759-       sensorEvent = true;
  760-       loopOnce();
  761-       Time.nowValue += 60;
  762-       millisValue += 60000;
  763-     }
  764-     CHECK_MODE(m, CurrentReadings::get_totalOccupiedSeconds() == 0 && !CurrentReadings::get_occupied(),
  765:                "close: the next day's first report shows dailyoccupancy 0");
  766- 
  767-     // closeHour == 24: the session carried across midnight starts at the boundary (start == boundary). Detections
  768-     // 00:00-06:00 are ignored and it ends on its debounce with normal credit: debounce expiry minus the boundary.
  769-     constexpr time_t kExpirySec = (kDebounceMs + 1000) / 1000;
  770:     armClosed(m, Clock::Openness::Closed);
  771-     CurrentReadings::set_occupied(true);
  772:     CurrentReadings::set_occupancyStartTime(DailyBoundary::boundaryValue);
  773-     CurrentReadings::set_lastOccupancyEvent(millisValue);
  774-     ledOn = true;
  775-     ledRemainingSec = 60000;
  776-     sensorEvent = true;
  777-     loopOnce();
  784-     loopOnce();
  785-     CHECK_MODE(m, !CurrentReadings::get_occupied() && CurrentReadings::get_totalOccupiedSeconds() == kSinceBoundary + kExpirySec,
  786-                "close: close 24: the carried session ends on its debounce with credit from the boundary");
  787- 
  788-     // A session with start == boundary is not clamped; one with start < boundary is, to the boundary.
  789:     armClosed(m, Clock::Openness::Closed);
  790-     CurrentReadings::set_occupied(true);
  791:     CurrentReadings::set_occupancyStartTime(DailyBoundary::boundaryValue);
  792-     closeOccupancySessionSafely("clamp-test", Time.nowValue);
  793-     CHECK_MODE(m, CurrentReadings::get_totalOccupiedSeconds() == kSinceBoundary,
  794-                "close: a session with start == boundary is not clamped");
  795:     armClosed(m, Clock::Openness::Closed);
  796-     CurrentReadings::set_occupied(true);
  797:     CurrentReadings::set_occupancyStartTime(DailyBoundary::boundaryValue - 1);
  798-     closeOccupancySessionSafely("clamp-test", Time.nowValue + 1000);
  799-     CHECK_MODE(m, CurrentReadings::get_totalOccupiedSeconds() == 1,
  800-                "close: a session with start < boundary is clamped to the boundary");
  801- 
  802-     // Open (0-24 sites are never Closed) and Unknown (untrusted clock): behaviour unchanged.
  803:     const Clock::Openness unchanged[] = {Clock::Openness::Open, Clock::Openness::Unknown};
  804:     for (const Clock::Openness o : unchanged) {
  805:       const char *who = (o == Clock::Openness::Open) ? "open" : "unknown";
  806-       armClosed(m, o);
  807-       sensorEvent = true;
  808-       loopOnce();
  809-       CHECK_MODE(m, CurrentReadings::get_occupied(), std::string("close: ") + who + ": an awake detection starts a session");
  810-       armClosed(m, o);
  822-   }
  823- }
  824- 
  825- }  // namespace
  826- 
  827: int main() {
  828-   // The sites as found in the real sources (set by the .sh).
  829-   CHECK(SLEEP_CONSUMER_PRESENT == 1, "sleep prep has the pending-change check");
  830-   CHECK(SLEEP_CONSUMER_BELOW_RESET == 1,
  831-         "the sleep check sits below the entry reset and the lost-timestamp guard");
  832-   CHECK(SLEEP_CONSUMER_GATED == 1, "the sleep check is gated on !SleepTeardown::disconnectRequested()");
```

</details>


---

<sub>17s</sub>

### `glob`

**/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs**

`"**/*{Clock,DailyBoundary,SystemConfig,Particle,CurrentReadings}*" in tests/stubs`

<details>
<summary>46 matches</summary>

```
[glob: 26 path(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs; grouped by directory]

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/diag_overrides/ (3 path(s))
  Particle.h
  persist/CurrentReadings.h
  persist/SystemConfig.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/pmic_fault_monitor_overrides/ (3 path(s))
  Particle.h
  persist/CurrentReadings.h
  persist/SystemConfig.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/power_source_override_overrides/ (3 path(s))
  Particle.h
  persist/CurrentReadings.h
  persist/SystemConfig.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/persist/ (2 path(s))
  CurrentReadings.h
  SystemConfig.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/reporting_policy_adapter_overrides/ (2 path(s))
  Particle.h
  time/Clock.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/ (1 path(s))
  Particle.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/clock_status_republish_overrides/ (1 path(s))
  Particle.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/connect_decision/ (1 path(s))
  Particle.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/connection_mode_overrides/ (1 path(s))
  Particle.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/external_rtc/ (1 path(s))
  Particle.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/hibernate_result/ (1 path(s))
  Particle.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/hour_rules_overrides/ (1 path(s))
  Particle.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/ledger_no_retry_overrides/ (1 path(s))
  Particle.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/persistence_backend/ (1 path(s))
  Particle.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/pir_lifecycle/ (1 path(s))
  Particle.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/power_composition_overrides/ (1 path(s))
  Particle.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/report_golden/ (1 path(s))
  Particle.h

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/sleep_teardown/ (1 path(s))
  Particle.h

[extensions: .h=26]
```

</details>


---

<sub>17s</sub>

### `rg`

**class Clock|namespace Clock|isTrusted|struct Boundary|DailyBoundary::check|class DailyBoundary|get\_lastDailyCleanup|set\_lastDailyCleanup**

`"class Clock|namespace Clock|isTrusted|struct Boundary|DailyBoundary::check|class DailyBoundary|get_lastDailyCleanup|set_lastDailyCleanup" (src, tests/stubs)`

<details>
<summary>171 matches</summary>

```
[grep content: 392 matches across 23 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; delimited groups]

src/MyPersistentData.h (2 match(es)):
  265- 	bool get_serialConnected() const;
  266- 	void set_serialConnected(bool value);
  267- 
  268: 	time_t get_lastDailyCleanup() const;
  269: 	void set_lastDailyCleanup(time_t value);
  270- 
  271- 	time_t get_lastTimeSync() const;
  272- 	void set_lastTimeSync(time_t value);

src/persist/SystemConfig.h (2 match(es)):
  135- time_t get_lastHookResponse();
  136- void set_lastHookResponse(time_t value);
  137- 
  138: time_t get_lastDailyCleanup();
  139: void set_lastDailyCleanup(time_t value);
  140- 
  141- time_t get_lastTimeSync();
  142- void set_lastTimeSync(time_t value);

src/state/State_Modes.cpp (14 match(es)):
  70-       CurrentReadings::set_occupied(true);
  71-       CurrentReadings::set_occupancyStartTime(Time.now());
  72-       session.occupancyStartMs = millis();
  73:       session.pieceUntrusted = !Clock::isTrusted();
  74-       
  75-       // V3.23: Set LED with debounce timeout from sensor.setting1
  76-       const unsigned long debounceMs = Config::occupancyDebounceMsForRuntime();
  222-           // Implementation Report for the Chief Engineer's review.
  223-           CurrentReadings::set_occupancyStartTime(Time.now());
  224-           session.occupancyStartMs = millis();
  225:           session.pieceUntrusted = !Clock::isTrusted();
  226-           // Treat the PIR wake as an occupancy event for debounce purposes.
  227-           // If lastOccupancyEvent is left at 0, the debounce logic that uses
  228-           // millis()-based timing will immediately expire and mark UNOCCUPIED.

src/reporting/RuntimeReportingPolicy.cpp (14 match(es)):
  24- #include "power/ConnectivityPolicy.h"
  25- #include "state/State_Common.h"
  26- // WO-2026-09-22: clockTrusted now comes from the actual owner
  27: // (Clock::isTrusted()), not raw Time.isValid() - the same class of gap
  28- // Step 3b's decision-site sweep closed everywhere else, missed here because
  29- // this file wasn't in that sweep's original ~13-site list.
  30- #include "time/Clock.h"
  47- 	inputs.batteryTier = tier;
  48- 	inputs.batteryMultiplier = BatteryBackoff::intervalMultiplier(tier);
  49- 	inputs.nowEpoch = nowEpoch;
  50: 	inputs.clockTrusted = Clock::isTrusted();
  51- 	inputs.windowOpen = isWithinOpenHoursAt(nowEpoch);
  52- 	inputs.alignmentToleranceSec = ConnectivityPolicy::CONNECT_ALIGNMENT_TOLERANCE_SEC;
  53- 	return resolve(inputs, runtimeWindowOpenAt, nullptr);

src/state/State_Error.cpp (9 match(es)):
  56-     return 2;   // start with soft reset
  57- 
  58-   case 40: { // repeated webhook failures
  59:     // WO-2026-09-19 Step 3b: Clock::isTrusted(), not isTimeValid() - the
  60-     // age check below (now - lastHook) must not run on an untrusted clock.
  61:     if (!Clock::isTrusted()) {
  62-       Log.info("Alert 40 set but clock is untrusted - deferring corrective action");
  63-       return 0;
  64-     }

src/reporting/ReportingPolicy.h (7 match(es)):
  16- 	uint16_t batteryMultiplier = 1;
  17- 	time_t nowEpoch = 0;
  18- 	// WO-2026-09-22 (RuntimeReportingPolicy Clock routing): this is the
  19: 	// clock's TRUST verdict (Clock::isTrusted()), not raw epoch-existence
  20- 	// (Time.isValid()) - the same distinction Step 3b drew everywhere else.
  21- 	// nowEpoch can hold a plausible-looking but wrong value even when
  22- 	// clockTrusted is false (an RTC-seeded, not-yet-confirmed clock), which

src/state/State_Report.cpp (22 match(es)):
  32-   time_t now = Time.now();
  33-   // WO-2026-09-30-001: the due-test moved to DailyBoundary so the night-sleep
  34-   // commitment can ask the same question. Same locals, same order, same writes.
  35:   const DailyBoundary::Result closeCheck = DailyBoundary::check(now);
  36-   const bool due = closeCheck.due;
  37-   const time_t boundary = closeCheck.boundary;
  38-   const uint8_t close = closeCheck.close;
  39- 
  40-   if (due) {
  41:     const time_t lastDailyCleanup = SystemConfig::get_lastDailyCleanup();
  42-     Log.info("Daily boundary reached (boundary=%lu last=%lu now=%lu close=%u) - preparing dailyCleanup",
  43-              (unsigned long)boundary,
  44-              (unsigned long)lastDailyCleanup,
  74-     if (close == 24 && wasOccupied) {
  75-       CurrentReadings::set_occupied(true);
  76-       CurrentReadings::set_occupancyStartTime(std::max(boundary, originalSessionStart));
  77:       session.occupancyStartMs = millis(); session.pieceUntrusted = !Clock::isTrusted();  // trusted piece
  78-     }
  79:     SystemConfig::set_lastDailyCleanup(now);
  80-     // The night's full modem-off is the verdict: a still-slow modem re-trips
  81-     // through the existing teardown check in State_Sleep.cpp.
  82-     clearAtDailyClose();

src/state/State_Common.h (17 match(es)):
  356- 	OccupancyCloseResult result;
  357- 	const bool occupied = CurrentReadings::get_occupied();
  358- 	const int8_t alertCode = RecoveryState::get_alertCode();
  359: 	// WO-2026-09-19 Step 3b: Clock::isTrusted(), not isTimeValid() - the
  360- 	// duration arithmetic below (now - start) must not run on an RTC-seeded-
  361- 	// but-unconfirmed epoch, which can produce a wildly wrong session length.
  362: 	const bool timeValid = Clock::isTrusted();
  363- 	// WO-2026-11-03-006: a piece opened untrusted is measured on millis() for its
  364- 	// whole life (no wall clock, even if trust returns): credit its on-time up to
  365- 	// the debounce expiry, then close it so the next PIR opens a new piece.
  376- 	// WO-2026-10-29-002: credit no later than the last close boundary. The
  377- 	// daily-cleanup call passes that same boundary, so it is unchanged.
  378- 	if (occupancyIgnoredWhenClosed()) {
  379: 		const time_t boundary = DailyBoundary::check(now).boundary;
  380- 		if (start < boundary) closeAt = std::min(closeAt, boundary);
  381- 	}
  382- 	// WO-2026-10-04-001 item B3: the first trusted close of a session that was

src/state/State_Idle.cpp (10 match(es)):
  137-   // SCHEDULED mode uses time-based sampling (non-interrupt).
  138-   // Interrupt-driven modes (COUNTING/OCCUPANCY) are handled centrally in main loop().
  139-   if (SystemConfig::get_sensorMode() == SystemConfig::MEASUREMENT) {
  140:     // WO-2026-09-19 Step 3b: Clock::isTrusted(), not isTimeValid() - the
  141-     // interval arithmetic below (now - lastScheduledSample) must not run on
  142-     // an untrusted clock.
  143:     if (Clock::isTrusted()) {
  144-       static time_t lastScheduledSample = 0;
  145-       uint16_t intervalSec = Config::reportingIntervalSecForRuntime();
  146- 

src/power/ConnectivityFailsafe.cpp (13 match(es)):
  197-     return;
  198-   }
  199- 
  200:   // WO-2026-09-19 Step 3b: deliberately NOT converted to Clock::isTrusted(),
  201-   // even though this function's connectionAgeSec math below is exactly the
  202-   // kind of untrusted-clock arithmetic Step 3b otherwise guards against.
  203-   // This escalation ladder (system reset -> deep power-down)
  204-   // exists to recover a wedged modem/radio - and a device with a wedged
  205-   // radio has, by definition, never completed a sync this boot either, so
  206:   // gating the recovery on Clock::isTrusted() would disable the recovery
  207-   // mechanism in exactly the case it exists for (circular: the fault this
  208-   // supervisor recovers from is often the same fault that prevents the
  209-   // trust signal from ever going true). The narrower risk of staying on

src/time/DailyBoundary.cpp (17 match(es)):
  28-   time_t boundary = 0;
  29-   uint8_t close = 0;
  30- 
  31:   // WO-2026-09-19 Step 3b: Clock::isTrusted(), not isTimeValid() - the day-
  32-   // boundary logic must not run or stamp state on an untrusted clock, which
  33-   // could permanently consume a missed boundary.
  34:   if (Clock::isTrusted()) {
  35-     close = SystemConfig::get_closeTime();
  36-     boundary = todayAt(close);
  37-     if (now < boundary) {
  38-       boundary -= 86400;
  39-     }
  40- 
  41:     const time_t lastDailyCleanup = SystemConfig::get_lastDailyCleanup();
  42-     due = (lastDailyCleanup < boundary || lastDailyCleanup > now);
  43-   }
  44- 

src/state/State_Sleep.cpp (18 match(es)):
  503-   logTimeDiag(isWithinOpenHours());
  504-   if (parkOpenness == Clock::Openness::Closed) {
  505-     // WO-2026-09-30-001: never commit to night sleep while the close is due.
  506:     if (DailyBoundary::check(Time.now()).due) {
  507-       transitionTo(REPORTING_STATE, "close due before night sleep");
  508-       return true;
  509-     }
  568-     // Within opening hours (or clock Unknown - the short-nap path), align
  569-     // wake to the reporting boundary. Add 1 second margin to ensure we wake
  570-     // slightly after the boundary.
  571:     // WO-2026-09-19 Step 3b: Clock::isTrusted(), not isTimeValid() - this is
  572-     // a plain "can I trust Time.now() for this arithmetic" question, not an
  573-     // open/closed one, so it stays a boolean rather than routing through
  574-     // openness().
  575:     if (Clock::isTrusted() && intervalSec > 0) {
  576-       int boundary = (int)intervalSec;
  577-       time_t now = Time.now();
  578-       int offset = (int)(now % boundary);

[omitted 247 match(es) in 11 file(s); see original output for full results]
```

</details>


---

<sub>17s</sub>

### `rg`

**PIRSensor\\.cpp|occupancy\_report\_by\_mode\_test|report\_payload\_fields\_test|report\_payload\_golden**

`"PIRSensor\.cpp|occupancy_report_by_mode_test|report_payload_fields_test|report_payload_golden" in *.{sh,py,cpp} (tests)`

<details>
<summary>199 matches</summary>

```
[grep content: 130 matches across 14 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests; delimited groups]

reset_wiring_test.sh (1 match(es)):
  50- print("ok: initialize() keeps the full reset; both declarations default to true")
  51- PY
  52- c++ -std=c++17 -Wall -Wextra -I"$work" -I"$tests_dir/stubs/pir_lifecycle" -I"$src_dir" -I"$repo_root/src" \
  53:   "$tests_dir/reset_wiring_test.cpp" "$src_dir/sensors/PIRSensor.cpp" -o "$work/bin"
  54- "$work/bin"
  55- [[ -n "${RESET_WIRING_SRC_DIR:-}" ]] && exit 0
  56- mutant() {  # $1 label, $2 expected failing text, then (file under src/, old, new) triples

pir_sensor_lifecycle_test.sh (1 match(es)):
  13- 
  14- clang++ -std=c++17 -Wall -Wextra -pedantic \
  15-   -I"$tests_dir/stubs/pir_lifecycle" -I"$src_dir" -I"$repo_root/src" \
  16:   "$tests_dir/pir_sensor_lifecycle_test.cpp" "$src_dir/sensors/PIRSensor.cpp" -o "$work/bin"
  17- "$work/bin"

sensor_wake_source_test.sh (7 match(es)):
  29- open(f"{out}/gen_active_sensor.inc", "w").write(mgr[i:mgr.index("\n}\n", i) + 3])
  30- PY
  31- c++ -std=c++17 -Wall -Wextra -I"$work" -I"$tests_dir/stubs/pir_lifecycle" -I"$src_dir" -I"$repo_root/src" \
  32:   "$tests_dir/sensor_wake_source_test.cpp" "$src_dir/sensors/PIRSensor.cpp" -o "$work/bin"
  33- "$work/bin"
  34- [[ -n "${WAKE_SRC_DIR:-}" ]] && exit 0
  35- mutant() {  # $1 label, then (file under src/, old, new) triples

pir_sensor_reset_totals_test.sh (20 match(es)):
  23- open(sys.argv[2], "w").write("\n".join(c for c in calls if "lastCountTime" not in c) + "\n")
  24- PY
  25-   c++ -std=c++17 -Wall -Wextra -pedantic -I"$tests_dir/stubs/pir_lifecycle" -I"$s" -I"$repo_root/src" \
  26:     "$tests_dir/pir_sensor_reset_totals_test.cpp" "$s/sensors/PIRSensor.cpp" -o "$work/bin"
  27-   "$work/bin" "$work/central.txt" || return 1
  28-   # WO-2026-10-15-002: every resetTotals( outside its declarations and the PIR definition is a caller,
  29-   # and the only callers are the daily close and the hourly COUNTING reset.
  55-   echo "mutant caught: $1 ($(grep -m1 FAIL "$dir.out" || echo build/run failure))"
  56- }
  57- 
  58: mutant "swap two Daily setters" sensors/PIRSensor.cpp \
  59-   "CurrentReadings::set_dailyCount(0);
  60-         CurrentReadings::set_occupied(false);" \
  61-   "CurrentReadings::set_occupied(false);
  62-         CurrentReadings::set_dailyCount(0);"
  63: mutant "drop a Daily setter" sensors/PIRSensor.cpp "CurrentReadings::set_totalOccupiedSeconds(0);" ""
  64: mutant "resetTotals clears _motionDetected" sensors/PIRSensor.cpp \
  65-   "CurrentReadings::set_hourlyCount(0);
  66-     if (period" "CurrentReadings::set_hourlyCount(0);
  67-     _motionDetected = false;

occupancy_session_restart_test.sh (7 match(es)):
  179- bool trusted = true;
  180- bool isTrusted() { return trusted; }
  181- // WO-2026-10-29-002: this test runs a normal-hours-Open site; the close-hour gate has its own test
  182: // (occupancy_report_by_mode_test).
  183- enum class Openness { Open, Closed, Unknown };
  184- Openness openness() { return Openness::Open; }
  185- }  // namespace Clock

connect_decision_test.cpp (7 match(es)):
  6- //            - the rows of docs/reviews/2026-11-19-one-place-map.md section 1.3 that the
  7- //              decision owns (R2-R5, R7, R9, R10), each with its "Outcome today" string.
  8- //              R6/R8 (the 30 s defer) are deleted; R0, R1 and R1b stay in State_Report.cpp
  9: //              and are not inputs (their exits are driven by occupancy_report_by_mode_test).
  10- //            - every combination of the five triggers and four modes against oldChain(),
  11- //              a transcription of State_Report.cpp:220-282 at eb398b8 without the defer arms.
  12- // "seq:"     the hold is 1, 2, 4, 6 and 6 h after failures 1-5, and never more than 6 h.

report_payload_fields_test.py (2 match(es)):
  18- 
  19- REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
  20- APP = os.path.join(REPO, "src", "cloud", "ReportPublisher.cpp")
  21: PIR = os.path.join(REPO, "src", "sensors", "PIRSensor.cpp")
  22- 
  23- NEW_KEYS = ("fh", "lfb", "cyc", "slp")
  24- # WO-2026-10-04-001 item D: the cell voltage. Unquoted like the rest, but a
  220-     if failures:
  221-         print("FAILED: %d check(s)" % len(failures))
  222-         return 1
  223:     print("report_payload_fields_test passed")
  224-     return 0
  225- 
  226- 

occupancy_ends_at_close_structural_test.py (1 match(es)):
  1- #!/usr/bin/env python3
  2- """WO-2026-10-29-002: occupancy ends at the close - structural checks on the real sources.
  3- 
  4: The behaviour is driven by occupancy_report_by_mode_test.sh. This test pins the shape the behaviour depends on:
  5- one helper keyed on `== Closed` only, used at both start/extend sites, the credit clamp (only a session that started before the boundary), and the close cleanup's
  6- explicit-boundary close plus the `close == 24` carry-over left unchanged. Each check is then run on a mutated text
  7- (in memory, never in src/) and must fail by name.

report_payload_golden_test.sh (50 match(es)):
  5- # event name and publish flags. The region from `static const char *batteryContext[7] = {`
  6- # through the `publish(webhookName, data, PRIVATE | WITH_ACK);` line is extracted
  7- # verbatim from src/cloud/ReportPublisher.cpp (EXTRACT_FAILED if either marker is
  8: # missing or not unique) and compiled into report_payload_golden_test.cpp, which compares
  9: # it to tests/fixtures/report_payload_golden.txt. The fixture is recorded once from the
  10: # unchanged code (never regenerated by this script): `report_payload_golden_test --dump`.
  11- # Mutants are built from private copies of the app source in the temp dir (never the
  12- # worktree) and each must FAIL at run time; a mutant that does not compile is a broken
  13- # mutation, not a caught one. Set GOLDEN_APP_SRC to test another source file.
  14- #
  15- # WO-2026-10-14-003 (Step 6 2b-3): the sensor's leading fields now come from the real
  16: # src/sensors/PIRSensor.cpp (compiled into the test) and the closed-boot fallback from the
  17- # real SensorManager::activeSensor() body, extracted verbatim from
  18- # src/sensors/SensorManager.cpp (GOLDEN_SENSOR_MANAGER_SRC overrides it).
  19- 
  21- repo_root="${tests_dir:h}"
  22- app_src="${GOLDEN_APP_SRC:-$repo_root/src/cloud/ReportPublisher.cpp}"
  23- sensor_mgr_src="${GOLDEN_SENSOR_MANAGER_SRC:-$repo_root/src/sensors/SensorManager.cpp}"
  24: fixture="$tests_dir/fixtures/report_payload_golden.txt"
  25: work="$(mktemp -d "${TMPDIR:-/tmp}/report_payload_golden.XXXXXX")"
  26- trap 'rm -rf "$work"' EXIT
  27- 
  28- extract_region() {
  45- }
  46- 
  47- compile() {
  48:   # $1 = dir holding the gen_*.inc files (and, for PIR mutants, sensors/PIRSensor.cpp), $2 = binary
  49-   c++ -std=c++14 -Wall -Wextra -Werror -I"$1" -I"$tests_dir/stubs/report_golden" -I"$repo_root/src" \
  50:     "$tests_dir/report_payload_golden_test.cpp" -o "$2"
  51- }
  52- 
  53- extract_active_sensor() {
  82- assert open(sys.argv[2]).read().rstrip("\n") in open(sys.argv[1]).read()
  83- PY
  84- 
  85: # Mutations of private copies of the extracted regions and of PIRSensor.cpp: each must make the golden test fail at run time.
  86- mutate() {
  87-   # $1 = label, $2 = python expression building (old, new) from the source text,
  88:   # $3 = file to mutate: gen_publish_region.inc (default), gen_active_sensor.inc or sensors/PIRSensor.cpp
  89-   local label="$1" file="${3:-gen_publish_region.inc}" dir="$work/mut_${1//[^a-z0-9]/_}"
  90-   mkdir -p "$dir/sensors"
  91-   cp "$work/real/"*.inc "$dir/"
  123- mutate "PIR hourly/daily swapped" '(
  124-   "CurrentReadings::get_hourlyCount(), CurrentReadings::get_dailyCount()",
  125-   "CurrentReadings::get_dailyCount(), CurrentReadings::get_hourlyCount()"
  126: )' sensors/PIRSensor.cpp
  127: mutate "PIR dailyoccupancy not in minutes" '("/ 60UL", "/ 30UL")' sensors/PIRSensor.cpp
  128- mutate "activeSensor null on closed boot" '("if (_sensor) return _sensor;", "return _sensor;")' gen_active_sensor.inc
  129- mutate "activeSensor skips PIR fallback" '(": SensorFactory::createSensor(SensorType::PIR);", ": nullptr;")' gen_active_sensor.inc
  130- mutate "activeSensor consults factory over built sensor" '("if (_sensor) return _sensor;", "")' gen_active_sensor.inc

report_payload_golden_test.cpp (22 match(es)):
  2- // run() is the REAL publishData() body, extracted verbatim by the .sh from
  3- // batteryContext[] through the publish call (gen_publish_region.inc). Each vector
  4- // drives it through counted fakes and an observer of PublishQueuePosix::publish().
  5: // Usage: report_payload_golden_test <fixture>   compares every vector to the fixture
  6: //        report_payload_golden_test --dump       prints the lines (used once to record)
  7- // The fixture is never written by the test; it was recorded from the unchanged src/
  8- // on the host below. NaN/Inf text is host libc.
  9- #include <cfloat>
  19- #include <string>
  20- #include <vector>
  21- 
  22: // Real facade declarations: PIRSensor.cpp (compiled below) reads these, so the fakes
  23- // further down are plain definitions of the real signatures, not private look-alikes.
  24- #include "persist/CurrentReadings.h"
  25- #include "persist/SystemConfig.h"
  89-   float get_internalTempC() { ++calls[TEMP]; return in.temp; } }
  90- // The real PIRSensor::reportFields(), compiled into this test.
  91- const pin_t intPin = 13, disableModule = 12, ledPower = 11;
  92: #include "sensors/PIRSensor.cpp"
  93- struct Cloud { static Cloud &instance() { static Cloud c; return c; }
  94-   const char *getWebhookName() const { ++calls[NAME]; return in.name; } };
  95- static void setAppBreadcrumb(uint8_t) { ++calls[BREAD]; }

watchdog_alert_code_test.cpp (7 match(es)):
  2- // WO-2026-08-10-001: the alert severity tier, its inclusion in
  3- // isAutoClearAfterReportAlert() (WO-2026-10-06-001; it was excluded, so
  4- // sticky, before). The payload's "alerts" field is pinned by
  5: // report_payload_golden_test.sh, which runs the real publishData().
  6- //
  7- // getAlertSeverity() (src/MyPersistentData.cpp) and
  8- // isAutoClearAfterReportAlert() (src/Generalized-Core-Counter.cpp) are both

daily_cleanup_boundary_test.py (1 match(es)):
  257-     )
  258-     if "stampOverride != 0 ? (unsigned long)stampOverride : nowStampSec" not in publish_impl:
  259-         fail("publishData() must apply a nonzero stamp override to the occupancy payload timestamp")
  260:     # The stamp-override branch behaviour is pinned by report_payload_golden_test.sh.
  261- 
  262-     close_helper = extract_function(
  263-         common_text,

occupancy_report_by_mode_test.cpp (1 match(es)):
  858-     std::cerr << failures << " check(s) failed\n";
  859-     return 1;
  860-   }
  861:   std::cout << "occupancy_report_by_mode_test: all checks passed\n";
  862-   return 0;
  863- }

occupancy_report_by_mode_test.sh (3 match(es)):
  7- # the scheduled report). A change is reported once, on every Report path.
  8- #
  9- # The blocks of the real sources that make the decision are extracted
  10: # byte-for-byte (see occupancy_report_by_mode_test.cpp for the list and the
  11- # host limits). A separate step re-reads src/ and fails if any extracted block
  12- # differs from it. The blocks of handleSleepingState() and
  13- # handleReportingState() are emitted in their real source order, so a block
  359-     -I"$repo_root/tests/stubs/connection_mode_overrides" \
  360-     -I"$repo_root/tests/stubs/persistence_backend" \
  361-     -I"$src_root" \
  362:     "$repo_root/tests/occupancy_report_by_mode_test.cpp" \
  363-     "$src_root/MyPersistentData.cpp" \
  364-     "$src_root/power/BatteryAuthorityCommand.cpp" \
  365-     "$src_root/power/PowerManager.cpp" \
  542- mutate_and_expect_failure "clamp with start <= boundary" "close: (close 24|a session with start == boundary)" "state/State_Common.h" \
  543-   "if (start < boundary) closeAt" "if (start <= boundary) closeAt"
  544- 
  545: echo "occupancy_report_by_mode_test: clean run passed and all mutations detected"
```

</details>


---

<sub>17s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/cloud/ReportPublisher.cpp.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/cloud/ReportPublisher.cpp (lines 45-135)`

<details>
<summary>80 lines</summary>

```
 * Queues a comprehensive JSON payload containing counts, occupancy metrics, battery state,
 * connectivity health, and diagnostics. Uses current timestamp in occupancy mode for
 * real-time updates; uses end-of-hour timestamp in counting mode for bucketed aggregation.
 *
 * @note Does not perform immediate publish - queued for delivery during CONNECTING_STATE.
 */
void publishData(time_t stampOverride) {
  // Legacy Ubidots context strings describing battery state
  static const char *batteryContext[7] = {
    "Unknown", "Not Charging", "Charging",
    "Charged", "Discharging", "Fault",
    "Disconnected"
  };

  char data[256];

  // We support two timestamp strategies:
  // - Occupancy mode: use current time so the value updates in Ubidots even
  //   if multiple publishes happen within the same hour.
  // - Counting mode: keep the legacy "end of previous hour" timestamp so
  //   hourly bucket aggregation behavior remains unchanged.
  const bool trustedBefore = Clock::isTrusted();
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
  // An untrusted clock sends no timestamp; Ubidots then stamps the report on arrival.
  char stampMember[32] = "";
  if (trustedBefore && Clock::isTrusted()) snprintf(stampMember, sizeof(stampMember), ",\"timestamp\":%lu000", timeStampValue);
  snprintf(data, sizeof(data),
           "{%s\"battery\":%4.2f,\"vc\":%.2f,\"key1\":\"%s\",\"temp\":%4.2f,\"%s\":%i,\"%s\":%i,\"connecttime\":%i,\"fh\":%lu,\"lfb\":%lu,\"cyc\":%lu,\"slp\":%lu%s}",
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
           stampMember);

  // Get webhook name from cloud configuration (with fallback to convention)
  const char *webhookName = Cloud::instance().getWebhookName();

  setAppBreadcrumb(BREADCRUMB_REPORT_QUEUE_START);
  const unsigned long queueStartMs = millis();
  bool queued = PublishQueuePosix::instance().publish(webhookName, data, PRIVATE | WITH_ACK);
  const unsigned long queueElapsedMs = millis() - queueStartMs;
  setAppBreadcrumb(BREADCRUMB_REPORT_QUEUE_DONE);
  if (!queued) {
    Log.warn("Report webhook queue rejected name=%s", webhookName);
  }
```

</details>


---

<sub>17s</sub>

### `bash`

**Inspect existing worktree changes**

`$ git --no-pager diff --stat && git --no-pager diff -- src tests docs`

```

<shellId: 1 completed with exit code 0>
```


---

<sub>20s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/AI\_DEVELOPMENT\_WORKFLOW.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/AI_DEVELOPMENT_WORKFLOW.md (lines 82-132)`

<details>
<summary>44 lines</summary>

```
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
```

</details>


---

<sub>20s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report\_payload\_golden\_test.cpp.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.cpp (lines 1-180)`

<details>
<summary>170 lines</summary>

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
struct Clock { static bool isTrusted() { return in.trusted; } };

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
    // Untrusted clock: the same report minus the ,"timestamp":...000 member, in every mode and with stampOverride.
    std::string trustedData = obs.data;
    const size_t at = trustedData.rfind(",\"timestamp\":");
    const bool truncated = trustedData.back() != '}';  // the 1e29+ temp sweep overflows 255 bytes; nothing to strip
```

</details>


---

<sub>20s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy\_report\_by\_mode\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.sh (lines 330-390)`

<details>
<summary>54 lines</summary>

```
print(f"-DSLEEP_CONSUMER_GATED={sleep_consumer_gated}")
print(f"-DSLEEP_CONSUMER_BEFORE_SLEEP_DECISIONS={sleep_order_ok}")
print(f"-DSLEEP_CONSUMER_BEFORE_CLOUD_GATE={sleep_before_gate}")
print(f"-DIDLE_CONSUMER_PRESENT={idle_consumer_present}")
print(f"-DIDLE_CONSUMER_AFTER_OCCUPANCY_BLOCK={idle_order_ok}")
print(f"-DREPORT_TAKE_AFTER_PUBLISH_BEFORE_EXITS={report_take_ok}")
print(f"-DPREDICATE_CALL_SITES={call_sites}")
print(f"-DOLD_REPORTNOW_EXPR_REMAINING={old_expr}")
PY

  # Independent check: every extracted block equals the src/ text it came from.
  python3 - "$src_root" "$dir" <<'PY'
import json
import sys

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
    -o "$binary"
}

src_root="${OCC_REPORT_SRC_ROOT:-$repo_root/src}"

# --- Clean run ----------------------------------------------------------------
extract_and_build "$src_root" "$work/clean" "$work/clean_test"
"$work/clean_test"

[[ -n "${OCC_REPORT_SKIP_MUTATIONS:-}" ]] && exit 0

# --- Mutation runs ------------------------------------------------------------
mutate_and_expect_failure() {
  # $1 = name, $2 = regex the failing checks must match, $3 = rel file,
  # then pairs of: old literal, new literal (each applied once, in order)
  local name="$1" expect="$2" rel="$3"
  shift 3
  local dir="$work/mut_${name// /_}"
  mkdir -p "$dir"
  cp -R "$src_root" "$dir/src"
```

</details>


---

<sub>20s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy\_report\_by\_mode\_test.cpp.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp (lines 1-115)`

<details>
<summary>104 lines</summary>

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
```

</details>


---

<sub>20s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy\_report\_by\_mode\_test.cpp.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp (lines 820-865)`

<details>
<summary>41 lines</summary>

```
                 std::string("close: ") + who + ": the debounce close is not clamped");
    }
  }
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
  if (failures != 0) {
    std::cerr << failures << " check(s) failed\n";
    return 1;
  }
  std::cout << "occupancy_report_by_mode_test: all checks passed\n";
  return 0;
}
```

</details>


---

<sub>20s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/report\_golden/Particle.h.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/report_golden/Particle.h`

<details>
<summary>28 lines</summary>

```
#pragma once

// Minimal Particle.h fake for report_payload_golden_test: just enough for the real
// ISensor.h / PIRSensor.h / SensorFactory.h / device_pinout.h to compile. Time and
// millis() are deliberately absent: the test's own counted fakes are used instead.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <ctime>

typedef uint16_t pin_t;
enum PinMode { INPUT, OUTPUT, INPUT_PULLDOWN };
enum PinState { LOW = 0, HIGH = 1 };
enum InterruptMode { CHANGE, RISING, FALLING };
#define PIN_INVALID (0xff)  // Device OS 6.4.1 hal/inc/pinmap_hal.h:75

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

// Counts SensorFactory's "not yet implemented" errors.
static int g_logErrors = 0;
static struct { void error(const char *, ...) { ++g_logErrors; } } Log;
```

</details>


---

<sub>20s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/persist/SystemConfig.h.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/persist/SystemConfig.h`

<details>
<summary>16 lines</summary>

```
#pragma once

// Facade stub (WO-2026-09-23-001 Step 5). Production code calls
// SystemConfig::/PowerConfig::/CurrentReadings::, never a `sysStatus`/`current`
// receiver, so the shared host stub exposes the same narrow surface. Only the
// accessors this harness's sources actually call are declared - a production
// file that starts reading a new field fails to link here rather than silently
// picking up a stale shadow of the full interface.

#include "MyPersistentData.h"

namespace SystemConfig {

enum SensorMode { COUNTING = 0, OCCUPANCY = 1, MEASUREMENT = 2 };
enum ConnectionMode { CONNECTED = 0, INTERMITTENT = 1, DISCONNECTED = 2, INTERMITTENT_KEEP_ALIVE = 3 };

inline uint16_t get_connectAttemptBudgetSec() { return testSysStatus.get_connectAttemptBudgetSec(); }
inline uint8_t get_connectionAttemptCounter() { return testSysStatus.get_connectionAttemptCounter(); }
inline uint8_t get_sensorMode() { return testSysStatus.get_sensorMode(); }
inline uint8_t get_configuredConnectionMode() { return testSysStatus.get_configuredConnectionMode(); }

}  // namespace SystemConfig
```

</details>


---

<sub>20s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/time/Clock.h.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/time/Clock.h`

<details>
<summary>192 lines</summary>

```
/**
 * @file Clock.h
 * @brief Single owner of "what time is it, and can it be trusted" -
 *        open-hours evaluation, the resync/RTC-write-back cycle, and the
 *        sync-recency trust signal.
 *
 * @details WO-2026-09-18 Step 3a of the Structural Ownership Map roadmap
 *          (`docs/architecture-review-2026-09-03.md`'s "Next session -
 *          agreed direction" item 1: "Name the owner... a consolidated
 *          `time/` component"). Before this step, `isWithinOpenHours()`,
 *          `isWithinOpenHoursAt()`, `secondsUntilNextOpen()`,
 *          `checkClockResync()`/`requestClockResync()`, `isClockTrusted()`,
 *          and `reportedSyncAgeMs()` were all defined directly inside
 *          `Generalized-Core-Counter.cpp`, callable only because every
 *          consumer happened to link into the same binary - no single file
 *          could answer "what time is it after this wake" on its own.
 *
 *          This is a RELOCATION, not a redesign: every function below kept
 *          its existing global-scope name and signature so every existing
 *          call site across the tree (every `.cpp` file under `state/`, `reporting/`,
 *          `cloud/`, `diagnostics/`) keeps working unchanged - only the
 *          `.cpp` file that defines them moved. `time/ClockTrust.h` (the
 *          pure, dependency-free trust-gate math these functions call into)
 *          is unchanged and continues to be this module's own dependency,
 *          not something it re-implements.
 *
 *          Two functions are genuinely NEW, added by this step, and are
 *          namespaced under `Clock::` to mark that distinction at a glance:
 *          `Clock::isTimeValid()` (a thin, semantics-preserving wrapper
 *          around `Time.isValid()` that decision sites in `src/state/`'s `.cpp` files
 *          now call instead of reaching for the Particle API directly) and
 *          `Clock::isPlausibleEpoch()` (absorbing the former
 *          `State_Sleep.cpp`-local `isRtcTimeValidForHibernate()`, which
 *          checked exactly this same "is this epoch a real date, not a
 *          reset/underflow artifact" question for one caller only).
 *
 *          Everything else below stays deliberately un-namespaced,
 *          preserving its existing call sites verbatim - this step proves,
 *          via a structural test, that it is only a move. Restructuring the
 *          ~8 sites that gate sleep/connect/report decisions on clock state
 *          is explicitly Step 3b's job, not this one's.
 *
 *          WO-2026-09-19 Step 3b update: that restructuring landed here.
 *          `Clock::isTrusted()` (a thin wrapper around `isClockTrusted()`)
 *          and `Clock::openness()` (a NEW, trust-aware replacement for
 *          `isWithinOpenHours()`'s boolean, fail-open answer) are what the
 *          decision sites now consume - `Time.isValid()` alone was never a
 *          trust signal (see `ClockTrust.h`), so a decision resting on
 *          `Clock::isTimeValid()`/`isWithinOpenHours()` was resting on "an
 *          epoch exists," not "this epoch can be trusted." `isWithinOpenHours()`
 *          and `isClockTrusted()` themselves are UNCHANGED - they remain the
 *          fail-open/telemetry-only helpers for the callers Step 3b did not
 *          touch (see `docs/work-orders/` for the exact reviewed list).
 */

#ifndef __CLOCK_H
#define __CLOCK_H

#include <stdint.h>
#include <time.h>

// ===== Relocated verbatim - global scope, unchanged call sites =====

/**
 * @brief Returns true when the local-time snapshot is inside configured open hours.
 *
 * @return true when the device should behave as within operating hours
 */
bool isWithinOpenHours();

/**
 * @brief Tests whether an epoch falls within configured local open hours.
 *
 * @param epoch UTC epoch to evaluate
 * @return true when reporting is allowed at that local time
 */
bool isWithinOpenHoursAt(time_t epoch);

/**
 * @brief Returns the seconds until the next configured open window begins.
 *
 * @return Seconds until the next open period, or 0 if already open
 */
int secondsUntilNextOpen();

/**
 * @brief Requests a Device OS time sync, paced by the retry floor.
 */
void requestClockResync(const char *reason);

/**
 * @brief Per-loop monotonic-gated resync request and recurring, observed-
 *        state-driven RTC write-back.
 */
void checkClockResync();

/**
 * @brief WO-2026-08-29-002 item 8: is Time.now() currently trustworthy?
 *
 * @return true when Time.now() should be treated as trustworthy.
 */
bool isClockTrusted();
void evaluateClockCarry();  // I21: capture the persisted carry stamp once per boot (setup, after the latch seed and verdict zeroing)

/**
 * @brief Non-blocking substitute for Particle.timeSyncedLast().
 *
 * @return The last real Particle.timeSyncedLast() value observed while
 *         connected, or 0 if this boot has never yet been connected.
 */
uint32_t observedTimeSyncedLastMs();

/**
 * @brief Wrap-aware, sentinel-bearing sync age for TELEMETRY ONLY - not a
 *        control-path signal.
 */
uint32_t reportedSyncAgeMs();

// ===== New in Step 3a - namespaced to mark them as additions, not moves =====

namespace Clock {

/**
 * @brief Thin, semantics-preserving wrapper around `Time.isValid()`.
 *
 * @details Introduced so decision sites in `src/state/`'s `.cpp` files go through this
 *          module instead of calling the Particle API directly - the same
 *          "single owner" reasoning as every other function in this file.
 *          Deliberately just `return Time.isValid();` - Step 3a moves code,
 *          it does not change what any decision site decides. See this
 *          file's own top comment for why `Time.isValid()` alone is not a
 *          trust signal (`ClockTrust.h` has the full writeup); this wrapper
 *          intentionally preserves that exact (limited) meaning rather than
 *          quietly upgrading callers to `isClockTrusted()`, which would be
 *          a real decision-site behavior change reserved for Step 3b.
 */
bool isTimeValid();

/**
 * @brief True when an epoch is a plausible real-world date, not a reset/
 *        underflow artifact.
 *
 * @details Absorbs the former `State_Sleep.cpp`-local
 *          `isRtcTimeValidForHibernate()` - same bounds
 *          (2024-01-01T00:00:00Z inclusive to 2035-01-01T00:00:00Z
 *          exclusive), same one caller
 *          (`shouldUseBoronRtcAlarmHibernate()`), renamed to reflect that
 *          the check itself has nothing hibernate-specific about it: it is
 *          a general epoch-plausibility test that happened to have only one
 *          consumer before this move.
 */
bool isPlausibleEpoch(time_t epoch);

/**
 * @brief WO-2026-09-19 Step 3b: thin wrapper around `isClockTrusted()`.
 *
 * @details Deliberately just `return isClockTrusted();` - `isClockTrusted()`
 *          is already correct (WO-2026-08-29-002 item 8) and keeps its own
 *          six existing telemetry-only callers unchanged. This wrapper exists
 *          so the decision sites this step converts go through `Clock::`
 *          rather than the bare global name, the same "new seam gets a
 *          namespaced name" idiom `Clock::isTimeValid()` established in
 *          Step 3a - not a rename or a reimplementation.
 */
bool isTrusted();

/**
 * @brief Whether the park is Open, Closed, or Unknown right now.
 *
 * @details The trust-aware replacement for `isWithinOpenHours()`'s boolean
 *          answer at the decision sites Step 3b converts. `isWithinOpenHours()`
 *          fails OPEN (returns true) when `Time.isValid()` is false OR the
 *          open/close-hour config isn't loaded yet - a deliberate choice for
 *          its own callers (mostly telemetry/diagnostics, or "let the device
 *          start sensing before it has configuration"), but wrong for a
 *          decision that commits the device to state (an overnight hibernate,
 *          a sleep-ceiling exemption): failing open there means a clock that
 *          is merely RTC-seeded - not confirmed by a recent cloud sync, and
 *          therefore possibly hours wrong (see this file's Step 3a note on
 *          why `Time.isValid()` is not a trust signal) - can commit the
 *          device to a decision based on a wrong belief about what time it
 *          is. `openness()` never fails open: an untrusted clock or missing
 *          config both return `Unknown`, explicitly, so every caller must
 *          decide what `Unknown` means for its own decision rather than
 *          silently inheriting `true`.
 */
enum class Openness : uint8_t {
  Open,
  Closed,
  Unknown,
};

Openness openness();

} // namespace Clock

// ===== New in WO-2026-08-31-004 Amendment A-2 =====

namespace Clock {

/**
 * @brief Signed seconds the RTC was corrected by at the most recent
 *        CONFIRMED successful `checkClockResync()` write.
 *
 * @details Time.now() at write time minus the RTC's own pre-write reading -
 *          positive means the RTC was behind, negative means it was ahead.
 *          -1 is the same "no confirmed sync yet this boot" sentinel
 *          convention `reportedSyncAgeMs()`/`syncAgeSec` already use in the
 *          cloud status payload. Telemetry only, not a control-path signal -
 *          no decision anywhere reads this value.
 */
long lastSyncCorrectionSec();

} // namespace Clock

#endif
```

</details>


---

<sub>20s</sub>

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

<sub>20s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/persist/SystemConfig.h.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/persist/SystemConfig.h (lines 125-145)`

<details>
<summary>13 lines</summary>

```

uint8_t get_closeTime();
void set_closeTime(uint8_t value);

uint16_t get_reportingInterval();
void set_reportingInterval(uint16_t value);

time_t get_lastReport();
void set_lastReport(time_t value);

time_t get_lastHookResponse();
void set_lastHookResponse(time_t value);

time_t get_lastDailyCleanup();
void set_lastDailyCleanup(time_t value);

time_t get_lastTimeSync();
void set_lastTimeSync(time_t value);

// *************** Operating modes ***************
```

</details>


---

<sub>32s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report\_payload\_golden\_test.cpp.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.cpp (lines 175-285)`

<details>
<summary>29 lines</summary>

```
    char head[160]; snprintf(head, sizeof head, "%s|%s|%u|%u|%zu|%d|", vec.id.c_str(), obs.name, obs.f1, obs.f2, obs.len, queued);
    got.push_back(std::string(head) + obs.data);
    // Untrusted clock: the same report minus the ,"timestamp":...000 member, in every mode and with stampOverride.
    std::string trustedData = obs.data;
    const size_t at = trustedData.rfind(",\"timestamp\":");
    const bool truncated = trustedData.back() != '}';  // the 1e29+ temp sweep overflows 255 bytes; nothing to strip
    in.trusted = false; obs = Obs{};
    run(vec.in.stamp);
    if (truncated ? strstr(obs.data, "timestamp") != nullptr : at == std::string::npos ||
        std::string(obs.data) != trustedData.substr(0, at) + "}" || strstr(obs.data, "timestamp")) {
      printf("FAIL %s: untrusted payload %s\n", vec.id.c_str(), obs.data); fails++; }
  }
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

<sub>32s</sub>

### `rg`

**reportFields|PIRSensor|dailyoccupancy|publishData|SystemConfig::get\_lastDailyCleanup**

`"reportFields|PIRSensor|dailyoccupancy|publishData|SystemConfig::get_lastDailyCleanup" (tests/occupancy_report_by_mode_test.sh)`

<details>
<summary>24 matches</summary>

```
[grep content: 22 matches across 1 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests; delimited groups]

occupancy_report_by_mode_test.sh (22 match(es)):
  257- ]
  258- sleep_order_ok = int(pend_idx >= 0 and all(pend_idx < f for f in decision_offsets))
  259- 
  260- # --- State_Report.cpp: the blocks of handleReportingState(), in source order ---
  261- rfn = report.find("void handleReportingState() {")
  262: pub = report.find("publishData(due ? boundary - 1 : 0);", rfn)
  263- take = re.compile(
  264-     r"const bool occupancyChangeTriggered = session\.occupancyChangeTriggered;"
  265-     r"(?:[ \t]*\n[ \t]*session\.occupancyChangeTriggered = false;)?").search(report.text, rfn)
  266- if not take:
  267-     die("State_Report.cpp lost its entry take of occupancyChangeTriggered")
  303-     "} else {\n"
  304-     '#include "extracted_report_connected.inc"\n'
  305-     "}"
  306- )
  307- report_segments = [
  308:     (pub, "modelPublish();  // model: publishData()"),
  309-     (take_s, '#include "extracted_report_take.inc"'),
  310-     (alert_s, '#include "extracted_report_alert40.inc"'),
  311-     (svc_s, '#include "extracted_report_service_take.inc"'),
  312-     (cfg_s, '#include "extracted_report_config_invalid.inc"'),
  313-     (group_s, group),
```

</details>


---

<sub>32s</sub>

### `rg`

**ENABLE\_DIAGNOSTICS\_PUBLISH\_MODE|ENABLE\_RTC\_SKEW\_TEST|CFLAGS|EXTRA\_CFLAGS|CPPFLAGS|bench build|second build**

`"ENABLE_DIAGNOSTICS_PUBLISH_MODE|ENABLE_RTC_SKEW_TEST|CFLAGS|EXTRA_CFLAGS|CPPFLAGS|bench build|second build" in *.md (AI_DEVELOPMENT_WORKFLOW.md, docs/work-orders)`

````
[grep content: 1363 matches across 93 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; compact summary]
AI_DEVELOPMENT_WORKFLOW.md (6 match(es)):
  86- Several features in this project are gated by build flags in
  87: `src/BuildProfile.h` (`ENABLE_RTC_SKEW_TEST`, `ENABLE_PMIC_CHARGE_CYCLE_TEST`,
  88: `ENABLE_DIAGNOSTICS_PUBLISH_MODE`, `ENABLE_BORON_USB_SOURCE_OVERRIDE`). Some of
  89- them, when enabled, deliberately do harmful things — the RTC skew hook writes a
  102- so `make` sees nothing to rebuild and silently links the previous build's
  103: objects. Found 2026-09-28 in WO-2026-09-28-001, when the first bench builds
  104: with `-DENABLE_DIAGNOSTICS_PUBLISH_MODE=1` reused the release objects. In
  105- this Device OS tree (6.6.0):
  142- `src/BuildProfile.h` from a `.bak` with `mv` after temporarily enabling
  143: `ENABLE_RTC_SKEW_TEST`. The `mv` backdated the file to before its own flag=1
  144- builds, so `make` skipped the rebuild and relinked a stale object. The next
  146: `ENABLE_RTC_SKEW_TEST 0`, and `nm` found `retainedRtcSkewTestFired` in a
  ... 20 more context line(s) omitted in this file
docs/work-orders/WO-2026-08-31-002-hibernate-wake-sync-sequencing.md (1 match(es)):
  189- 3. **Publish before teardown, gated by build flag.** Add
  190- `ENABLE_HIBERNATE_PLAN_PUBLISH` to `src/BuildProfile.h`, **default 0**.
  191- This costs one publish of airtime per hibernate; production devices must
  192- not pay it until we choose to. Bench devices set it to 1. Follow the
  193: lifecycle documented for `ENABLE_RTC_SKEW_TEST`.
  194-
  195- 4. **It must not delay, block, or prevent sleep.** Bounded and best-effort:
  196- a failed or unsent publish proceeds to sleep normally. It must not extend
  197- the connected window waiting for an ack, must not trip either watchdog
docs/work-orders/WO-2026-09-19-001-clock-trust-standard.md (27 match(es)):
  105- - recorded plainly below rather than described as executed-as-written.
  107- ### Untrusted-clock case - PASS, by a different route than planned
  110- existing bench hook) **did not fire** - see the new WO filed alongside this
  112- produced instead by a genuinely blocked cellular sync: an attenuator plus
  185-
  188- 2 and 3a), and the `AppBreadcrumb` enum cross-TU-visibility fix
  190- silent-no-op finding is filed separately (`WO-2026-09-20-001`) rather than
  193- ## Provenance
  204- is item 3b of.
  206- this step changes the semantics behind.
  209- - `WO-2026-09-15-001` - the PowerDiag/LedgerPayloadStatus logging-noise
  211- - `WO-2026-08-31-003` - the RTC skew bench hook this step's induction
  ... 15 more match(es) omitted in this file
docs/work-orders/WO-2026-10-13-001-step6-2a-dead-code.md (26 match(es)):
  20- 4. `sensorISR` (`Generalized-Core-Counter.cpp:116`, `:2709`): defined, never attached (WO-2026-10-07-001 evidence).
  22- 6. `BatteryAuthority::clearLowBatteryMode()` if any remnant remains (WO-002 deleted it; confirm).
  25-
  27-
  34- - **Stage 7:** Codex `gpt-5.6-sol`, **medium**.
  36- ## Step 0 questions (read-only; report ≤ 150 lines, committed and pushed on the WO branch)
  39- 2. History first (§12.1): for `sensorISR` and the PIR ISR count only, say wh ... [+62 chars] ... needs (Chip, 2026-10-07). If so, list them as *keep for 2b* rather than delete.
  41- 4. Total net lines, split into two commits: (a) the charge-cycle test alone, (b) everything else — per the Codex report's advice to isolate the large deletion.
  43-
  45-
  48- Rulings:
  50- 2. **Delete `src/cloud/BatteryBackoff.cpp` entirely,** including its history comments. The history stays in git and WO-2026-09-21.
  ... 14 more match(es) omitted in this file
docs/work-orders/WO-2026-10-21-003-sleep-s4-plan.md (1 match(es)):
  99-
  100- ## Ruling recorded here: the S-3 C2 fixture duplication (architect, 21 Oct)
  101-
  102- - **S-3 is not changed** (#131 stays as verified).
  103: - **From S-4 on:** each WO records one build and adds a second build's scenarios only where a flag changes the code under test.
  104- - **S-3's duplicate trace-off replay** (about 2,500 fixture lines) is removed in the simplify series, under ruling 9.
  105-
  106- **S-3 C1** (the dwell test's extractor takes the first raw marker; it can only cause a false failure) is left as it is.
  107-
docs/work-orders/WO-2026-09-29-002-stage6-copilot-report.md (2 match(es)):
  57-
  58- `src/BuildProfile.h` is now the only file that decides what a build contains:
  59-
  60- - **`BUILD_PROFILE_BENCH`** (default `0` = release) with an `#error` if it is neither 0 nor 1.
  61: `ENABLE_DIAGNOSTICS_PUBLISH_MODE` now defaults to `BUILD_PROFILE_BENCH`, so `-DBUILD_PROFILE_BENCH=1`
  62: is the whole bench switch. `ENABLE_RTC_SKEW_TEST` is explicitly held at 0 with a comment saying the
  63- bench profile must not turn it on — it is a deliberate clock-corrupting test, not a diagnostic.
  64- - Retired `ENABLE_PMIC_TRACE` and `ENABLE_PMIC_CHARGE_CYCLE_TEST` (no readers) and the
  65- `ENABLE_PMIC_REGISTER_DUMP` doc line (the flag itself no longer existed).
  66- - Deleted the `DEBUG_SERIAL` convenience block — nothing referenced it; a stale comment in
docs/work-orders/WO-2026-12-10-001-stage7-fixes-r3-transcript.md (20 match(es)):
  2327- ### `bash`
  2329- **Build baseline and working firmware**
  2330-
  2332-
  2334- <summary>6 lines</summary>
  2651- git archive 7c9bacf src lib project.properties | tar -x -C "$scratch/base"
  2652- tar -C "$scratch/host-tree" -cf - src lib project.properties | tar -x -C "$scratch/work"
  2654- cd "$HOME/.particle/toolchains/deviceOS/6.6.0/main"
  2656- base_rc=$?
  2658- work_rc=$?
  2659- printf 'BASE_RC=%s\nWORK_RC=%s\n' "$base_rc" "$work_rc"
  2661- ```
  ... 8 more match(es) omitted in this file
docs/work-orders/WO-2026-09-25-001-report-webhook-loss.md (25 match(es)):
  47- The full report and its evidence are in `WO-2026-09-25-001-stage4-codex/`:
  49- - `REPORT-webhook-loss-investigation.md`: the report, verbatim
  51: - `BENCH-A-publish-diagnostics.diff`, `BENCH-B-explicit-ack.diff`: the two draft bench builds, not applied, not built, not flashed
  54-
  89- | 8 production devices (ToM-MCP-*, Morrisville-Tennis-*) | 21 | 4,491 total | 0 | — | — |
  91- The per-day and full device × firmware × day tables are in `fleet-data/`. De ... [+1 chars] ... es not mean no loss: its 15:00 and 14:41 losses were outside forwarder coverage.
  93: **Draft bench builds (not applied):**
  95- | Draft | Version string | Change |
  97- | A: diagnostics | `v24-Pubq-Diag-A` | TRACE for `app.pubq`/`app.seqfile`, C ... [+43 chars] ...  attempt (event, flags, result, ms since connect). No delivery-policy change. |
  261- - [x] Two pre-authorized lines applied by Claude Code (Chip, 2026-09-27):  ... [+305 chars] ... h_ack_structural_test.py` passes; local ARM build (boron) 150640 / 1090 / 2444.
  263: - [x] Build type for v25 (Chip, 2026-09-27): **bench and release builds fo ... [+485 chars] ...  since the initial import (`8f889ae`), so that check still holds for `c413e1e`.
  265- - [ ] Chip final gate / commit (Stage 8)
  ... 13 more match(es) omitted in this file
docs/work-orders/WO-2026-10-02-001-stage6-copilot-report.md (9 match(es)):
  49-
  50- 1. **Host suite** — `zsh` for every `tests/*.sh`, `python3` for every bare ` ... [+73 chars] ... s). `tests/publish_with_ack_structural_test.py` passes **unchanged** (no diff).
  51- 2. **ARM builds** (boron, Device OS 6.4.1, `make clean-user` then `compile-user`):
  52- - **release: 150612 / 1090 / 2204** vs v31's 150420 / 1090 / 2204 → **+192 t ... [+89 chars] ... ` or `CONN_FAILSAFE`. Rebuilt at the end, so `target/` holds the release image.
  53: - **failsafe test mode** (`EXTRA_CFLAGS=-DCONNECTIVITY_FAILSAFE_TEST_MODE=1`, after `clean-user`): **compiles**, 152180 / 1090 / 2204.
  54- 3. **Linkage** (`arm-none-eabi-nm -C -S`): release ELF has `HAL_Core_Runtim ... [+245 chars] ... `, `U Clock::openness()` — the new paths are really called, not merely present.
  55- 4. **Maximum payload** (worst-case per field type, incl. NUL):
  56-
  57- | Format | Before | After | Buffer |
docs/work-orders/WO-2026-08-31-003-rtc-skew-bench-hook.md (26 match(es)):
  48- plausible-but-wrong RTC value, which can only be written.
  50- ## Requested change
  53- `BuildProfile.h`, following the existing conventions there:
  55- - The `#if (X != 0) && (X != 1)` / `#error` guard every other flag carries.
  80- ## Bench procedure this enables
  82- 1. Power-cycle the device (LiPo + USB disconnected) to clear the RTC to a
  85- boot, so the starting offset is known rather than inherited.
  87- time - the field defect reproduced deliberately.
  273-
  275-
  278- (`Generalized-Core-Counter.cpp:507-508`, within the `#if` at 490 and `#endif` at
  280- Verified: flag=0 rebuilds to `text 148360 data 1090` with no `rtcskew` symbols.
  ... 14 more match(es) omitted in this file
[omitted 1220 match(es) in 83 file(s)]
[extensions: .md=93]
````


---

<sub>32s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/README.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/README.md (lines 1-180)`

<details>
<summary>160 lines</summary>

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
````

</details>


---

<sub>32s</sub>

### `glob`

**/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests**

`"*.sh" in tests`

<details>
<summary>80 matches</summary>

```
[glob: 77 path(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests; grouped by directory]

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/ (77 path(s))
  alert19_clears_after_report_test.sh
  awake_cycle_counters_test.sh
  battery_health_test.sh
  battery_tier_guard_test.sh
  build_flags_witness_test.sh
  bump_version_scheme_test.sh
  charge_inhibit_thermal_test.sh
  clock_openness_test.sh
  clock_status_republish_test.sh
  clock_trust_carry_test.sh
  config_window_hold_test.sh
  conn_phase_modem_off_test.sh
  connect_attempt_counter_test.sh
  connect_decision_test.sh
  connect_hold_wiring_test.sh
  connected_online_last_connection_test.sh
  connection_mode_downgrade_test.sh
  connection_signal_validity_test.sh
  connectivity_failsafe_open_hours_test.sh
  connectivity_failsafe_unknown_openness_test.sh
  debounce_awake_pir_test.sh
  debounce_default_test.sh
  debounce_expiry_c1_test.sh
  debounce_sleep_plan_cap_test.sh
  default_timezone_test.sh
  failsafe_cadence_rule_test.sh
  firmware_update_dwell_test.sh
  hibernate_result_test.sh
  hibernate_wake_diagnostics_test.sh
  hour_rules_test.sh
  hourly_while_occupied_test.sh
  idle_timediag_on_change_test.sh
  ledger_no_retry_test.sh
  modem_health_equivalence_test.sh
  nightly_heap_guard_flush_test.sh
  occupancy_report_by_mode_test.sh
  occupancy_session_restart_test.sh
  occupancy_start_time_clamp_test.sh
  oom_immediate_reset_test.sh
  persistence_facade_behavior_test.sh
  pir_sensor_lifecycle_test.sh
  pir_sensor_reset_totals_test.sh
  pmic_fault_monitor_test.sh
  power_composition_test.sh
  power_constants_values_test.sh
  power_consumer_regression_test.sh
  power_diagnostics_batch_test.sh
  power_diagnostics_log_guard_test.sh
  power_source_override_test.sh
  power_tier_test.sh
  release_flags_guard_test.sh
  release_title.sh
  report_payload_golden_test.sh
  reporting_interval_cap_test.sh
  reporting_policy_adapter_test.sh
  reset_wiring_test.sh
  retained_boot_test.sh
  rtc_skew_test.sh
  s3_timed_power_off_test.sh
  sensor_type_source_test.sh
  sensor_wake_source_test.sh
  sleep_cloud_gate_equivalence_test.sh
  sleep_config_leak_test.sh
  sleep_execution_equivalence_test.sh
  sleep_gate_modem_off_test.sh
  sleep_plan_equivalence_test.sh
  sleep_preflight_equivalence_test.sh
  sleep_teardown_equivalence_test.sh
  sleep_wake_equivalence_test.sh
  standby_latch_daily_clear_test.sh
  storm_reason_qualifies_test.sh
  thermal_threshold_migration_test.sh
  untrusted_piece_c2_test.sh
  version_guard_preprocessor_test.sh
  wake_summary_led_test.sh
  watchdog_alert_code_test.sh
  watchdog_inferred_classification_test.sh

[extensions: .sh=77]
```

</details>


---

<sub>32s</sub>

### `glob`

**/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests**

`"*.py" in tests`

<details>
<summary>63 matches</summary>

```
[glob: 60 path(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests; grouped by directory]

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/ (60 path(s))
  battery_authority_commit_sites_structural_test.py
  battery_authority_seam_structural_test.py
  battery_authority_structural_test.py
  boron_soc_commit_test.py
  clock_hibernate_helpers_move_structural_test.py
  clock_owner_structural_test.py
  clock_resync_wiring_test.py
  clock_trust_standard_structural_test.py
  close_before_night_sleep_test.py
  connect_hold_base_delta.py
  connect_no_modem_wait_structural_test.py
  connection_mode_downgrade_structural_test.py
  connectivity_failsafe_move_structural_test.py
  connectivity_failsafe_stage1_retired_test.py
  daily_cleanup_boundary_test.py
  debounce_single_source_structural_test.py
  default_settings_coverage_test.py
  deliberate_reset_flush_test.py
  exerciser_baseline_test.py
  external_rtc_structural_test.py
  external_watchdog_feed_test.py
  facade_header_isolation_test.py
  firmware_update_wiring_structural_test.py
  hibernate_cycle_single_owner_structural_test.py
  hibernate_result_structural_test.py
  loop_forensics_move_structural_test.py
  loop_stage_sleep_prep_exclusion_test.py
  modem_health_owner_structural_test.py
  modem_teardown_confirmation_logging_test.py
  occupancy_ends_at_close_structural_test.py
  persisted_layout_preservation_test.py
  persistence_facade_fanin_structural_test.py
  pmic_latch_call_site_structural_test.py
  power_constants_structural_test.py
  pre_bind_rtc_test.py
  publish_with_ack_structural_test.py
  release_upload_job_test.py
  report_payload_fields_test.py
  report_publisher_move_structural_test.py
  reporting_interval_store_seam_structural_test.py
  reporting_policy_clock_owner_structural_test.py
  reset_cause_structural_test.py
  reset_reason_guard_structural_test.py
  retained_boot_structural_test.py
  s2_alarm_watchdog_wake_structural_test.py
  s2_hibernate_normalise.py
  s2_transcript_normalise.py
  serial_settle_test.py
  sleep_breadcrumb_sequence_test.py
  sleep_cloud_gate_structural_test.py
  sleep_config_ownership_structural_test.py
  sleep_duration_consumes_openness_test.py
  sleep_execution_structural_test.py
  sleep_plan_structural_test.py
  sleep_preflight_structural_test.py
  sleep_teardown_structural_test.py
  sleep_wake_structural_test.py
  thermal_coupling_structural_test.py
  wake_gate_single_owner_structural_test.py
  webhook_timeout_range_test.py

[extensions: .py=60]
```

</details>


---

<sub>37s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/sensors/PIRSensor.h.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/sensors/PIRSensor.h`

<details>
<summary>164 lines</summary>

```
// src/PIRSensor.h
#ifndef PIRSENSOR_H
#define PIRSENSOR_H

#include "sensors/ISensor.h"
#include "Particle.h"
#include "device_pinout.h"

/**
 * @brief PIR (Passive Infrared) Motion Sensor Implementation
 * 
 * This is a placeholder/template for future PIR sensor implementation.
 * PIR sensors detect motion by measuring infrared light radiating from objects.
 * 
 * Typical usage:
 * - Motion detection for occupancy tracking
 * - Presence detection for people counting
 * - Security/intrusion detection
 * 
 * Hardware Requirements:
 * - PIR sensor module (e.g., HC-SR501, AM312)
 * - Digital input pin for sensor signal
 * - Power supply (typically 3.3V or 5V)
 */
class PIRSensor : public ISensor {
public:
    /**
     * @brief Get singleton instance
     */
    static PIRSensor& instance() {
        static PIRSensor _instance;
        return _instance;
    }

    /**
     * @brief Initialize the PIR sensor hardware (pins, interrupt, state)
     * @return true if initialization successful
     */
    bool initializeHardware() override {
        // Configure PIR-related pins from device_pinout
        pinMode(intPin, INPUT_PULLDOWN);   // PIR interrupt output with pull-down
        pinMode(disableModule, OUTPUT);    // Sensor enable line (active LOW)
        pinMode(ledPower, OUTPUT);         // Sensor indicator LED power

        // Enable sensor and LED by default
        digitalWrite(disableModule, LOW);  // Bring low to turn sensor ON
        digitalWrite(ledPower, LOW);       // Active-LOW: bring low to turn LED ON

        // Attach interrupt on RISING edge (PIR output is active-high).
        attachInterrupt(intPin, pirISR, RISING);

        reset();           // Ensure SensorData is initialized
        _isReady = true;   // Mark as ready
        return true;       // Return true so device doesn't reset
    }

    /**
     * @brief Poll the PIR sensor for motion detection
     * @return true if new motion detected
     * 
     * @note Currently interrupt-driven only. Returns false in polling mode.
     *       Motion is detected via a hardware interrupt (pirISR) which sets
     *       an internal flag. This method returns true once per interrupt
     *       and clears the flag.
     */
    bool loop() override {
        if (!_isReady) {
            return false;
        }

        // If no motion flag, nothing to report
        if (!_motionDetected) {
            return false;
        }

        // Clear flag and apply debounce: ignore events within 500 ms
        _motionDetected = false;
        unsigned long nowMs = millis();
        if (nowMs - _lastEventMs < 500) {
            return false;
        }
        _lastEventMs = nowMs;

        _data.timestamp = Time.now();
        _data.hasNewData = true;
        return true;
    }

    /**
     * @brief Get latest sensor reading
     * @return SensorData with motion detection info
     */
    SensorData getData() const override {
        return _data;
    }

    /**
     * @brief Get sensor type identifier
     */
    const char* getSensorType() const override {
        return "PIR";  // String literal, no allocation
    }

    /**
     * @brief Check if sensor is ready
     */
    bool isReady() const override {
        return _isReady;
    }

    /**
     * @brief Reset sensor state
     */
    void reset() override {
        _data = SensorData();
        strncpy(_data.sensorType, "PIR", sizeof(_data.sensorType) - 1);
        _data.sensorType[sizeof(_data.sensorType) - 1] = '\0';
        // Clear any pending motion
        _motionDetected = false;
    }

    /**
     * @brief This sensor uses a hardware interrupt for motion events.
     */
    bool usesInterrupt() const override { return true; }

    SensorWakeSource wakeSource() const override { return {intPin, RISING}; }

    /** @brief occupancy/dailyoccupancy (OCCUPANCY) or hourly/daily (other modes); at most 40 characters. */
    void reportFields(char* out, size_t len, uint8_t sensorMode) const override;

    /** @brief Clears the hourly or daily totals; leaves _motionDetected alone, unlike reset(). */
    void resetTotals(ResetPeriod period) override;

    /**
     * @brief Prepare sensor for deep sleep: detach ISR and power down.
     */
    void onSleep() override {
        if (!_isReady) {
            return;
        }

        detachInterrupt(intPin);
        digitalWrite(disableModule, HIGH); // Disable sensor module
        digitalWrite(ledPower, HIGH);      // Active-LOW: bring high to turn LED OFF
        _isReady = false;
    }

    /**
     * @brief Wake sensor from deep sleep: power up and re-attach ISR.
     */
    bool onWake() override {
        // For ULTRA_LOW_POWER naps we normally keep the PIR powered
        // and its interrupt attached across sleep so it can wake the
        // MCU. In that case we should NOT clear the motion flag here,
        // otherwise the wake-causing event is lost before the main
        // loop can count it.

        pinMode(disableModule, OUTPUT);
        pinMode(ledPower, OUTPUT);
        pinMode(intPin, INPUT_PULLDOWN);

        digitalWrite(disableModule, LOW);
        digitalWrite(ledPower, LOW);       // Active-LOW: LED ON after wake

        attachInterrupt(intPin, pirISR, RISING);

        _isReady = true;
        return true;
    }

private:
    PIRSensor() : _isReady(false) {
        strncpy(_data.sensorType, "PIR", sizeof(_data.sensorType) - 1);
        _data.sensorType[sizeof(_data.sensorType) - 1] = '\0';  // Ensure null termination
    }
    ~PIRSensor() {}
    
    // Prevent copying
    PIRSensor(const PIRSensor&) = delete;
    PIRSensor& operator=(const PIRSensor&) = delete;

    bool _isReady;
    SensorData _data;

    // Debounce state: last accepted motion event time (ms)
    unsigned long _lastEventMs = 0;

    // PIR-specific state
    static volatile bool _motionDetected;  // Set by ISR, read/cleared in loop()

    // ISR handler
    static void pirISR();
};

#endif /* PIRSENSOR_H */
```

</details>


---

<sub>37s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/Particle.h.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/Particle.h (lines 1-160)`

<details>
<summary>11 lines</summary>

```
#pragma once

#include <cmath>
#include <cstdint>

constexpr int SYSTEM_ERROR_NONE = 0;

struct TestLog {
  template <typename... Args>
  void info(const char *, Args...) {}

  template <typename... Args>
  void warn(const char *, Args...) {}
};

inline TestLog Log;
```

</details>


---

<sub>37s</sub>

### `rg`

**const pin\_t intPin|disableModule|ledPower**

`"const pin_t intPin|disableModule|ledPower" (tests/occupancy_report_by_mode_test.cpp)`

```
No matches found.
```


---

<sub>37s</sub>

### `rg`

**BUILD\_PROFILE\_BENCH=1|EXTRA\_CFLAGS=.\*BUILD\_PROFILE\_BENCH|BUILD\_PATH\_BASE=.\*obj**

`"BUILD_PROFILE_BENCH=1|EXTRA_CFLAGS=.*BUILD_PROFILE_BENCH|BUILD_PATH_BASE=.*obj" in *stage6*report.md (docs/work-orders)`

<details>
<summary>39 matches</summary>

```
[grep content: 22 matches across 4 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders; delimited groups]

WO-2026-11-03-006-stage6-r2-copilot-report.md (7 match(es)):
  54-   - Caveat: `thermal_coupling_structural_test.py` scans the whole repo, so inside the repo it fails on `SensorManager` copies left under `build-tmp/wo-2026-11-03-006-stage6/` and `-stage7-r1/` (not mine, not deleted). It passes on a clean copy of the tracked files, which is what the 109 counts. `standby_latch_daily_clear_test.sh` failed after the `src` change until I added the stubs above, then passed.
  55- - `persisted_layout_preservation_test.py` and `retained_boot_structural_test.py`: green.
  56- - S-4/S-6 fixtures (`tests/fixtures/`): untouched, no diff against the round-1 head.
  57: - Build: Device OS 6.6.0, boron, fresh `BUILD_PATH_BASE=build-tmp/wo-2026-11-03-006-stage6-r2/obj-release`, rc=0, text/data/bss **152036 / 1114 / 2208** (the same as round 1). `nm tree.elf`: `closeOccupancySessionSafely` (W, `c1d40`), `updateOccupancyState` (`c25ac`), `processSleepWakeEvent` (`c2770`), `debounceRemainingMs` (`c2510`). Four `bl c1d40` call sites, at `c2076`, `c25d2`, `c27a4` and `c2ac6` (idle, `updateOccupancyState`, wake, report). The credit log string is in the ELF.
  58- 
  59- ## Deviations and open questions
  60- 

WO-2026-09-29-002-stage6-copilot-report.md (2 match(es)):
  58- `src/BuildProfile.h` is now the only file that decides what a build contains:
  59- 
  60- - **`BUILD_PROFILE_BENCH`** (default `0` = release) with an `#error` if it is neither 0 nor 1.
  61:   `ENABLE_DIAGNOSTICS_PUBLISH_MODE` now defaults to `BUILD_PROFILE_BENCH`, so `-DBUILD_PROFILE_BENCH=1`
  62-   is the whole bench switch. `ENABLE_RTC_SKEW_TEST` is explicitly held at 0 with a comment saying the
  63-   bench profile must not turn it on — it is a deliberate clock-corrupting test, not a diagnostic.
  64- - Retired `ENABLE_PMIC_TRACE` and `ENABLE_PMIC_CHARGE_CYCLE_TEST` (no readers) and the
  86- **Binary evidence:**
  87- - Release: `ad322c5dd8517b78092fdaff95a581b8326382acac4c5183dc03817a4625bf3d`, 151322 bytes —
  88-   **byte-identical to baseline.**
  89: - Bench (`-DBUILD_PROFILE_BENCH=1`): `461350653071e79a…851c`, 152286 bytes. Contains `pdiag` and
  90-   `PowerDiagnostics::flushDiagBatch`; contains no `RtcSkewTest`.
  91- 
  92- **Suite: 45/45.**

WO-2026-11-03-006-stage6-copilot-report.md (6 match(es)):
  39- 
  40- ## Build and linkage
  41- 
  42: Device OS 6.6.0, boron, fresh `BUILD_PATH_BASE=build-tmp/wo-2026-11-03-006-stage6/obj-release`, rc=0, text/data/bss **152036 / 1114 / 2208** (C1: 151692/1114/2200). `nm` on `tree.elf`: `closeOccupancySessionSafely` (W, `c1d38`), `updateOccupancyState` (`c25bc`), `processSleepWakeEvent` (`c2780`), `debounceRemainingMs` (`c2520`); `bl c1d38` from `handleIdleState`, `updateOccupancyState`, `processSleepWakeEvent` and `handleReportingState` (the boundary close). `State_Modes.o` references `session` (U) and `Generalized-Core-Counter.o` defines it (B); the credit and straddler log strings are in the ELF.
  43- 
  44- Scratch left in `build-tmp/wo-2026-11-03-006-stage6/` (git-ignored). Not done: Dev-14 exerciser bench (Chip's step).

WO-2026-11-03-004-stage6-copilot-report.md (7 match(es)):
  6- 
  7- - Host suite: **108/109 on the full run (sh via zsh, py via python3)**. The one failure, `alert19_clears_after_report_test.sh`, is flaky: its log shows PASS and it passed 3 of 3 reruns alone. Counting it as passing, 109/109. Its failure on the full run was not diagnosed (it also failed once earlier, before any test edit).
  8- - No pre-change baseline run was possible (`git checkout` / `git archive` were denied), so "108 before" is assumed, not confirmed.
  9: - Local build: Device OS 6.6.0, boron, fresh `BUILD_PATH_BASE=build-tmp/wo-2026-11-03-004-stage6/obj-release`, rc=0, text 151692 / data 1114 / bss 2200. Log: `build.log` in that directory.
  10- 
  11- ## src/ change (net -4 lines; budget +16)
  12-
```

</details>


---

<sub>37s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/BuildProfile.h.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/BuildProfile.h (lines 1-100)`

<details>
<summary>95 lines</summary>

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
```

</details>


---

<sub>42s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/connection\_mode\_overrides/Particle.h.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/connection_mode_overrides/Particle.h (lines 1-220)`

<details>
<summary>53 lines</summary>

```
#pragma once

// Host stand-in for Particle.h for tests/connection_mode_downgrade_test.sh
// (WO-2026-10-07-002). Same surface as tests/stubs/persistence_backend/Particle.h,
// except Log records every formatted line so the test can assert that a
// downgrade logs once and a re-apply logs nothing.

#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <string>
#include <vector>

using String = std::string;

enum PublishFlags { PRIVATE = 0, PUBLIC = 1 };

struct RecordingLog {
  std::vector<std::string> lines;

  void record(const char *fmt, va_list args) {
    char buf[512];
    vsnprintf(buf, sizeof(buf), fmt, args);
    lines.push_back(buf);
  }
  void info(const char *fmt, ...) __attribute__((format(printf, 2, 3))) {
    va_list args;
    va_start(args, fmt);
    record(fmt, args);
    va_end(args);
  }
  void warn(const char *, ...) {}
  void error(const char *, ...) {}
  void trace(const char *, ...) {}

  int count(const char *needle) const {
    int n = 0;
    for (const std::string &l : lines) {
      if (l.find(needle) != std::string::npos) ++n;
    }
    return n;
  }
};
inline RecordingLog Log;

struct TestTime {
  time_t nowValue = 1750000000;
  time_t now() const { return nowValue; }
  bool isValid() const { return true; }
};
inline TestTime Time;

struct TestParticle {
  bool connectedValue = false;
  bool connected() const { return connectedValue; }
};
inline TestParticle Particle;

inline uint32_t millisValue = 0;
inline uint32_t millis() { return millisValue; }
```

</details>


---

<sub>42s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/device\_pinout.h.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/device_pinout.h (lines 1-100)`

<details>
<summary>91 lines</summary>

```
/**
 * @file   device_pinout.h
 * @author Chip McClelland
 * @email  chip@seeinsights.com
 * @brief  Pinout definitions for the carrier board and sensors
 *
 * @details Logical pin names used by the firmware are defined here so
 *          the rest of the code does not depend on specific pin numbers.
 *          This makes it easy to swap sensors or carrier revisions by
 *          changing only this file.
 *
 * Carrier board header (PIR sensor on carrier)
 * -------------------------------------------------------------
 * Left Side (16 pins)
 * !RESET -
 * 3.3V  -
 * !MODE -
 * GND   -
 * D19 - A0 -
 * D18 - A1 -
 * D17 - A2 -
 * D16 - A3 -
 * D15 - A4 -               TMP32 temp sensor on carrier
 * D14 - A5 / SPI SS -
 * D13 - S2 - SCK  - SPI Clock -  intPin (PIR interrupt)
 * D12 - S0 - MOSI - SPI MOSI -   disableModule (enable line to sensor)
 * D11 - S1 - MISO - SPI MISO -   ledPower (indicator LED power)
 * D10 - UART RX -
 * D9  - UART TX -
 *
 * Right Side (12 pins)
 * Li+
 * ENABLE
 * VUSB -
 * D8  -                  wakeUpPin (watchdog wake)
 * D7  -                  blueLED (status LED)
 * D6  -                  deep-sleep enable (to EN)
 * D5  -                  watchdog DONE pin
 * D4  -                  userSwitch (front-panel button)
 * D3  -
 * D2  -
 * D1  - SCL - I2C Clock - FRAM / RTC / I2C bus
 * D0  - SDA - I2C Data  - FRAM / RTC / I2C bus
 *
 * @copyright Copyright (c) 2026 Chip McClelland
 * @license MIT License
 */

// ******************* Not a Singleton - Just a header file for pin definitions **********************

#ifndef DEVICE_PINOUT_H
#define DEVICE_PINOUT_H

#include "Particle.h"
// Logical pin names used throughout the application.
//
// The intent is to keep all *device-specific* pin numbers (D12 vs MOSI vs S1,
// etc.) inside device_pinout.cpp.  The rest of the firmware should only use
// these logical names so that swapping between Boron, P2, or future
// devices only requires changes in one place.

// ---------------------------------------------------------------------------
// Carrier-board common pins (independent of specific sensor)
// ---------------------------------------------------------------------------
extern const pin_t BUTTON_PIN;        // User switch on carrier (front-panel)
extern const pin_t TMP36_SENSE_PIN;   // Carrier board temperature sensor (A4)
extern const pin_t BLUE_LED;          // On-module blue status LED (D7)
extern const pin_t WAKEUP_PIN;        // AB1805 FOUT/nIRQ wake pin (WKP = D10 on Photon2, was D8 on Argon/Boron)
extern const pin_t WATCHDOG_DONE_PIN;   // AB1805 watchdog DONE (D5)

// Optional hardware override macros (MUON_*) are documented at their use
// sites in sensors/SensorManager.cpp.

// ---------------------------------------------------------------------------
// Sensor-specific logical pins (PIR-on-carrier configuration)
// ---------------------------------------------------------------------------
// NOTE: The actual hardware mapping (D13 vs S2 vs SCK, etc.) is handled in
// device_pinout.cpp using PLATFORM_ID (Boron vs P2, etc.). Application code
// should always use these names, never raw Dxx/Sx/MISO/MOSI identifiers.
extern const pin_t intPin;            // PIR interrupt pin (SPI clock line)
extern const pin_t disableModule;     // Sensor enable line
extern const pin_t ledPower;          // Sensor LED power

/**
 * @brief Initialize carrier-board pin modes used by the firmware.
 *
 * @return true once all required pins have been configured.
 */
bool initializePinModes();

/**
 * @brief Set the on-module blue LED state with an optional auto-off duration.
 *
 * @param state `true` turns the LED on and `false` turns it off.
 * @param durationMs Optional on-time in milliseconds. A value of `0` leaves the
 *        LED on indefinitely until another caller changes it.
 */
void signalLED(bool state, uint32_t durationMs = 0);

/**
```

</details>


---

<sub>42s</sub>

### `rg`

**set\_lastDailyCleanup|get\_lastDailyCleanup**

`"set_lastDailyCleanup|get_lastDailyCleanup" (src/MyPersistentData.cpp)`

<details>
<summary>21 matches</summary>

```
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/MyPersistentData.cpp-136-    sysStatus.set_reportingInterval(Config::DEFAULT_REPORT_INTERVAL_SEC);
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/MyPersistentData.cpp-137-    sysStatus.set_lastConnectionDuration(0);                               // New measure
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/MyPersistentData.cpp:138:    sysStatus.set_lastDailyCleanup(0);                                     // No cleanup has run yet
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/MyPersistentData.cpp-139-    
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/MyPersistentData.cpp-140-    // ********** Operating Mode Defaults **********
--
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/MyPersistentData.cpp-259-}
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/MyPersistentData.cpp-260-
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/MyPersistentData.cpp:261:time_t sysStatusData::get_lastDailyCleanup() const  {
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/MyPersistentData.cpp-262-    return getValue<time_t>(offsetof(SysData,lastDailyCleanup));
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/MyPersistentData.cpp-263-}
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/MyPersistentData.cpp:264:void sysStatusData::set_lastDailyCleanup(time_t value) {
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/MyPersistentData.cpp-265-    setValue<time_t>(offsetof(SysData, lastDailyCleanup), value);
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/MyPersistentData.cpp-266-}
--
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/MyPersistentData.cpp-950-void set_lastHookResponse(time_t value) { sysStatus.set_lastHookResponse(value); }
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/MyPersistentData.cpp-951-
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/MyPersistentData.cpp:952:time_t get_lastDailyCleanup() { return sysStatus.get_lastDailyCleanup(); }
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/MyPersistentData.cpp:953:void set_lastDailyCleanup(time_t value) { sysStatus.set_lastDailyCleanup(value); }
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/MyPersistentData.cpp-954-
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/MyPersistentData.cpp-955-time_t get_lastTimeSync() { return sysStatus.get_lastTimeSync(); }
```

</details>


---

<sub>42s</sub>

### `rg`

**struct TestTime|Time\\.nowValue|inline.\*Time|class Time**

`"struct TestTime|Time\.nowValue|inline.*Time|class Time" (tests/stubs/connection_mode_overrides/Particle.h)`

<details>
<summary>12 matches</summary>

```
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/connection_mode_overrides/Particle.h-46-};
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/connection_mode_overrides/Particle.h-47-inline RecordingLog Log;
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/connection_mode_overrides/Particle.h-48-
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/connection_mode_overrides/Particle.h:49:struct TestTime {
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/connection_mode_overrides/Particle.h-50-  time_t nowValue = 1750000000;
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/connection_mode_overrides/Particle.h-51-  time_t now() const { return nowValue; }
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/connection_mode_overrides/Particle.h-52-  bool isValid() const { return true; }
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/connection_mode_overrides/Particle.h-53-};
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/connection_mode_overrides/Particle.h:54:inline TestTime Time;
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/connection_mode_overrides/Particle.h-55-
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/connection_mode_overrides/Particle.h-56-struct TestParticle {
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/connection_mode_overrides/Particle.h-57-  bool connectedValue = false;
```

</details>


---

<sub>51s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy\_report\_by\_mode\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.sh (lines 500-550)`

<details>
<summary>44 lines</summary>

```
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

echo "occupancy_report_by_mode_test: clean run passed and all mutations detected"
```

</details>


---

<sub>56s</sub>

### Copilot

The existing golden harness already exercises the real publisher and sensor code, and the mode harness can mutation-test private source copies. I’ll extend those seams, preserving the trusted golden payload and counting bytes exactly.

---

<sub>56s</sub>

### `apply_patch`

<details>
<summary>Arguments</summary>

```json
"*** Begin Patch\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/sensors/PIRSensor.cpp\n@@\n #include \"device_pinout.h\"\n #include \"persist/CurrentReadings.h\"\n #include \"persist/SystemConfig.h\"\n+#include \"../time/Clock.h\"\n+#include \"../time/DailyBoundary.h\"\n@@\n void PIRSensor::reportFields(char* out, size_t len, uint8_t sensorMode) const {\n     if (sensorMode == SystemConfig::OCCUPANCY) {\n-        snprintf(out, len, \"\\\"occupancy\\\":%d,\\\"dailyoccupancy\\\":%lu,\",\n-                 CurrentReadings::get_occupied() ? 1 : 0,\n-                 (unsigned long)(CurrentReadings::get_totalOccupiedSeconds() / 60UL));\n+        snprintf(out, len, \"\\\"occupancy\\\":%d,\", CurrentReadings::get_occupied() ? 1 : 0);\n+        const DailyBoundary::Result closeCheck = DailyBoundary::check(Time.now());\n+        if (Clock::isTrusted() && !(closeCheck.due && SystemConfig::get_lastDailyCleanup() + 90000 < closeCheck.boundary)) {\n+            snprintf(out + strlen(out), len - strlen(out), \"\\\"dailyoccupancy\\\":%lu,\",\n+                     (unsigned long)(CurrentReadings::get_totalOccupiedSeconds() / 60UL));\n+        }\n     } else {\n         snprintf(out, len, \"\\\"hourly\\\":%i,\\\"daily\\\":%i,\",\n                  CurrentReadings::get_hourlyCount(), CurrentReadings::get_dailyCount());\n*** End Patch\n"
```

</details>

```
Modified 1 file(s): /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/sensors/PIRSensor.cpp
```


---

<sub>1m 6s</sub>

### `apply_patch`

<details>
<summary>Arguments</summary>

```json
"*** Begin Patch\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.cpp\n@@\n   const char *name = \"my-hook\"; bool queued = true;\n   bool trusted = true; int trustAfterNow = -1;  // >= 0: trust flips to this when Time.now() is sampled\n+  bool boundaryDue = false; time_t boundary = 1791200000; time_t lastDailyCleanup = 1791113600;\n   bool built = true; uint8_t stype = 1;  // sensor built at boot (false = closed boot); configured SensorType\n };\n@@\n-static int calls[NC];\n-struct Clock { static bool isTrusted() { return in.trusted; } };\n+static int calls[NC];\n+namespace Clock { bool isTrusted() { return in.trusted; } }\n+namespace DailyBoundary {\n+Result check(time_t) { return {in.boundaryDue, in.boundary, 22}; }\n+}\n@@\n namespace SystemConfig {\n   uint8_t get_sensorMode() { ++calls[MODE]; return in.mode; }\n   uint16_t get_lastConnectionDuration() { ++calls[CONN]; return in.conn; }\n+  time_t get_lastDailyCleanup() { return in.lastDailyCleanup; }\n   namespace SensorSettings { uint8_t get_sensorType() { ++calls[STYPE]; return in.stype; } } }\n@@\n-    expect[OCC] = expect[TOTOCC] = in.mode == 1; expect[HOURLY] = expect[DAILY] = in.mode != 1;\n+    expect[NOW] = in.mode == 1 ? 2 : 1;\n+    expect[OCC] = in.mode == 1;\n+    expect[TOTOCC] = in.mode == 1 && in.trusted &&\n+                     !(in.boundaryDue && in.lastDailyCleanup + 90000 < in.boundary);\n+    expect[HOURLY] = expect[DAILY] = in.mode != 1;\n@@\n-    // Untrusted clock: the same report minus the ,\"timestamp\":...000 member, in every mode and with stampOverride.\n+    // Untrusted clock: no timestamp in any mode, and no daily total in occupancy mode.\n     std::string trustedData = obs.data;\n     const size_t at = trustedData.rfind(\",\\\"timestamp\\\":\");\n     const bool truncated = trustedData.back() != '}';  // the 1e29+ temp sweep overflows 255 bytes; nothing to strip\n     in.trusted = false; obs = Obs{};\n     run(vec.in.stamp);\n-    if (truncated ? strstr(obs.data, \"timestamp\") != nullptr : at == std::string::npos ||\n-        std::string(obs.data) != trustedData.substr(0, at) + \"}\" || strstr(obs.data, \"timestamp\")) {\n+    std::string expectedUntrusted = trustedData;\n+    if (in.mode == SystemConfig::OCCUPANCY) {\n+      const size_t daily = expectedUntrusted.find(\"\\\"dailyoccupancy\\\":\");\n+      if (daily != std::string::npos) expectedUntrusted.erase(daily, expectedUntrusted.find(',', daily) - daily + 1);\n+    }\n+    const size_t stamp = expectedUntrusted.rfind(\",\\\"timestamp\\\":\");\n+    if (stamp != std::string::npos) expectedUntrusted.erase(stamp, expectedUntrusted.size() - stamp - 1);\n+    if (truncated ? strstr(obs.data, \"timestamp\") != nullptr : at == std::string::npos ||\n+        std::string(obs.data) != expectedUntrusted || strstr(obs.data, \"timestamp\") ||\n+        (in.mode == SystemConfig::OCCUPANCY && strstr(obs.data, \"dailyoccupancy\"))) {\n       printf(\"FAIL %s: untrusted payload %s\\n\", vec.id.c_str(), obs.data); fails++; }\n   }\n+  // Daily totals are present on normal trusted reports, including 24 h and 25 h close margins;\n+  // omitted on the stale recovery report; and present again after cleanup or a same-day trust blip.\n+  auto checkDaily = [&](const char *id, bool trusted, bool due, time_t age, bool expected) {\n+    in = In(); in.mode = SystemConfig::OCCUPANCY; in.trusted = trusted; in.boundaryDue = due;\n+    in.lastDailyCleanup = in.boundary - age; obs = Obs{};\n+    SensorManager::instance()._sensor = &PIRSensor::instance();\n+    run(0);\n+    const bool present = strstr(obs.data, \"\\\"dailyoccupancy\\\":\") != nullptr;\n+    if (present != expected || !strstr(obs.data, \"\\\"occupancy\\\":1\")) {\n+      printf(\"FAIL %s: %s\\n\", id, obs.data); fails++;\n+    }\n+  };\n+  checkDaily(\"daily_untrusted\", false, false, 0, false);\n+  checkDaily(\"daily_normal\", true, false, 0, true);\n+  checkDaily(\"daily_close_86400\", true, true, 86400, true);\n+  checkDaily(\"daily_close_90000\", true, true, 90000, true);\n+  checkDaily(\"daily_recovery\", true, true, 90001, false);\n+  checkDaily(\"daily_after_cleanup\", true, false, 0, true);\n+  checkDaily(\"daily_blip_untrusted\", false, false, 0, false);\n+  checkDaily(\"daily_blip_trusted\", true, false, 0, true);\n*** End Patch\n"
```

</details>

```
Modified 1 file(s): /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.cpp
```


---

<sub>1m 10s</sub>

### `apply_patch`

<details>
<summary>Arguments</summary>

```json
"*** Begin Patch\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.cpp\n@@\n #include \"persist/CurrentReadings.h\"\n #include \"persist/SystemConfig.h\"\n+#include \"time/Clock.h\"\n+#include \"time/DailyBoundary.h\"\n*** End Patch\n"
```

</details>

```
Modified 1 file(s): /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.cpp
```


---

<sub>1m 13s</sub>

### `apply_patch`

<details>
<summary>Arguments</summary>

```json
"*** Begin Patch\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.sh\n@@\n mutate \"PIR dailyoccupancy not in minutes\" '(\"/ 60UL\", \"/ 30UL\")' sensors/PIRSensor.cpp\n+mutate \"PIR dailyoccupancy ignores clock trust\" '(\"Clock::isTrusted() && \", \"\")' sensors/PIRSensor.cpp\n+mutate \"PIR dailyoccupancy ignores overdue close\" '(\"closeCheck.due && \", \"false && \")' sensors/PIRSensor.cpp\n mutate \"activeSensor null on closed boot\" '(\"if (_sensor) return _sensor;\", \"return _sensor;\")' gen_active_sensor.inc\n*** End Patch\n"
```

</details>

```
Modified 1 file(s): /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.sh
```


---

<sub>1m 20s</sub>

### `apply_patch`

<details>
<summary>Arguments</summary>

```json
"*** Begin Patch\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_fields_test.py\n@@\n-    prefixes = [p.replace('\\\\\"', '\"') for p in\n-                re.findall(r'snprintf\\(out, len, \"((?:[^\"\\\\]|\\\\.)*)\"', pir_text)]\n+    prefixes = [p.replace('\\\\\"', '\"') for p in\n+                re.findall(r'snprintf\\(out, len, \"((?:[^\"\\\\]|\\\\.)*)\"', pir_text)]\n+    daily = re.search(\n+        r'snprintf\\(out \\+ strlen\\(out\\), len - strlen\\(out\\), \"((?:[^\"\\\\]|\\\\.)*)\"',\n+        pir_text,\n+    )\n     if len(prefixes) != 2 or common.count('\"%s\":%i') != 2:\n         sys.exit(\"EXTRACT_FAILED: expected 2 sensor field formats and 2 keyed %%i slots\")\n+    if not daily:\n+        sys.exit(\"EXTRACT_FAILED: conditional dailyoccupancy format not found\")\n+    prefixes[0] += daily.group(1).replace('\\\\\"', '\"')\n@@\n-        untrusted = json.loads(rendered.replace(',\"timestamp\":%s000' % WORST_VALUE[\"timestamp\"], \"\"))\n-        check(\"timestamp\" not in untrusted and list(untrusted) == [k for k in parsed if k != \"timestamp\"],\n-              \"%s: untrusted payload is valid JSON, has no timestamp and keeps every other key in order\" % name)\n+        untrusted_text = rendered.replace(',\"timestamp\":%s000' % WORST_VALUE[\"timestamp\"], \"\")\n+        if name == \"occupancy\":\n+            untrusted_text = re.sub(r'\"dailyoccupancy\":\\d+,', \"\", untrusted_text, count=1)\n+        untrusted = json.loads(untrusted_text)\n+        expected_untrusted = [k for k in parsed if k != \"timestamp\" and\n+                              not (name == \"occupancy\" and k == \"dailyoccupancy\")]\n+        check(\"timestamp\" not in untrusted and list(untrusted) == expected_untrusted,\n+              \"%s: untrusted payload is valid JSON and omits only trust-gated fields\" % name)\n+        if name == \"occupancy\":\n+            check(\"occupancy\" in untrusted and \"dailyoccupancy\" not in untrusted,\n+                  \"occupancy: untrusted payload keeps occupancy and omits dailyoccupancy\")\n@@\n     check(\"SensorManager::instance().cachedBatteryVoltage(vc)\" in body,\n           \"vc comes from SensorManager::cachedBatteryVoltage()\")\n     check(\"float vc = 0.0f;\" in body,\n           \"vc starts at 0.0f, so an implausible or unsampled cell voltage publishes 0.00\")\n+    pir_text = open(PIR).read()\n+    check(\"Clock::isTrusted() && !(closeCheck.due &&\" in pir_text,\n+          \"dailyoccupancy requires a trusted clock and checks an overdue boundary\")\n+    check(\"SystemConfig::get_lastDailyCleanup() + 90000 < closeCheck.boundary\" in pir_text,\n+          \"dailyoccupancy uses the accepted 25 h missed-close margin\")\n*** End Patch\n"
```

</details>

```
Modified 1 file(s): /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_fields_test.py
```


---

<sub>1m 31s</sub>

### `apply_patch`

<details>
<summary>Arguments</summary>

```json
"*** Begin Patch\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp\n@@\n #include <string>\n #include <vector>\n \n+using pin_t = uint16_t;\n+enum PinMode { INPUT, OUTPUT, INPUT_PULLDOWN };\n+enum PinState { LOW = 0, HIGH = 1 };\n+enum InterruptMode { CHANGE, RISING, FALLING };\n+inline void pinMode(pin_t, PinMode) {}\n+inline void digitalWrite(pin_t, int) {}\n+inline void attachInterrupt(pin_t, void (*)(), InterruptMode) {}\n+inline void detachInterrupt(pin_t) {}\n+\n namespace StorageHelperRK {\n@@\n namespace DailyBoundary {\n struct Result {\n   bool due;\n   time_t boundary;\n   uint8_t close;\n };\n+bool dueValue = false;\n time_t boundaryValue = 0;\n-Result check(time_t) { return {false, boundaryValue, 0}; }\n+Result check(time_t) { return {dueValue, boundaryValue, 0}; }\n }  // namespace DailyBoundary\n+\n+const pin_t intPin = 13, disableModule = 12, ledPower = 11;\n+#include \"sensors/PIRSensor.cpp\"\n@@\n   Clock::trusted = true;\n   Clock::opennessValue = Clock::Openness::Open;\n+  DailyBoundary::dueValue = false;\n+  DailyBoundary::boundaryValue = 0;\n+  SystemConfig::set_lastDailyCleanup(Time.nowValue);\n   Config::configValid = true;\n@@\n void testEndsAtClose() {\n@@\n   }\n }\n \n+void testDailyOccupancyReportTrust() {\n+  char fields[48];\n+  CurrentReadings::set_occupied(true);\n+  CurrentReadings::set_totalOccupiedSeconds(7384);\n+\n+  auto report = [&]() {\n+    PIRSensor::instance().reportFields(fields, sizeof(fields), SystemConfig::OCCUPANCY);\n+    return std::string(fields);\n+  };\n+  auto validWithCallerSuffix = [&]() {\n+    return std::string(\"{\") + fields + \"\\\"battery\\\":0}\" ==\n+           \"{\\\"occupancy\\\":1,\\\"dailyoccupancy\\\":123,\\\"battery\\\":0}\";\n+  };\n+\n+  Clock::trusted = false;\n+  DailyBoundary::dueValue = false;\n+  CHECK(report() == \"\\\"occupancy\\\":1,\", \"daily report: untrusted omits dailyoccupancy\");\n+  CHECK(std::string(\"{\") + fields + \"\\\"battery\\\":0}\" == \"{\\\"occupancy\\\":1,\\\"battery\\\":0}\",\n+        \"daily report: untrusted keeps occupancy and valid caller JSON\");\n+\n+  Clock::trusted = true;\n+  CHECK(report() == \"\\\"occupancy\\\":1,\\\"dailyoccupancy\\\":123,\",\n+        \"daily report: trusted normal day keeps dailyoccupancy\");\n+  CHECK(validWithCallerSuffix(), \"daily report: trusted output keeps valid caller JSON\");\n+\n+  DailyBoundary::dueValue = true;\n+  DailyBoundary::boundaryValue = Time.nowValue;\n+  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 86400);\n+  CHECK(report().find(\"\\\"dailyoccupancy\\\":123,\") != std::string::npos,\n+        \"daily report: normal close at the 24 h margin keeps dailyoccupancy\");\n+  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 90000);\n+  CHECK(report().find(\"\\\"dailyoccupancy\\\":123,\") != std::string::npos,\n+        \"daily report: normal close at the 25 h margin keeps dailyoccupancy\");\n+\n+  SystemConfig::set_lastDailyCleanup(DailyBoundary::boundaryValue - 90001);\n+  CHECK(report() == \"\\\"occupancy\\\":1,\",\n+        \"daily report: overdue recovery report omits stale dailyoccupancy\");\n+\n+  DailyBoundary::dueValue = false;\n+  SystemConfig::set_lastDailyCleanup(Time.nowValue);\n+  CHECK(report().find(\"\\\"dailyoccupancy\\\":123,\") != std::string::npos,\n+        \"daily report: after cleanup carries the fresh dailyoccupancy\");\n+\n+  Clock::trusted = false;\n+  CHECK(report() == \"\\\"occupancy\\\":1,\", \"daily report: same-day trust blip omits while untrusted\");\n+  Clock::trusted = true;\n+  CHECK(report().find(\"\\\"dailyoccupancy\\\":123,\") != std::string::npos,\n+        \"daily report: same-day trust blip restores dailyoccupancy\");\n+\n+  CurrentReadings::set_hourlyCount(12);\n+  CurrentReadings::set_dailyCount(88);\n+  PIRSensor::instance().reportFields(fields, sizeof(fields), SystemConfig::COUNTING);\n+  CHECK(std::string(fields) == \"\\\"hourly\\\":12,\\\"daily\\\":88,\",\n+        \"daily report: counting-mode bytes are unchanged\");\n+}\n+\n }  // namespace\n@@\n   testConnectedReportsOnce();\n   testConnectedEndToEnd();\n   testEndsAtClose();\n+  testDailyOccupancyReportTrust();\n*** End Patch\n"
```

</details>

```
Modified 1 file(s): /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp
```


---

<sub>1m 33s</sub>

### `apply_patch`

<details>
<summary>Arguments</summary>

```json
"*** Begin Patch\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.sh\n@@\n mutate_and_expect_failure \"clamp with start <= boundary\" \"close: (close 24|a session with start == boundary)\" \"state/State_Common.h\" \\\n   \"if (start < boundary) closeAt\" \"if (start <= boundary) closeAt\"\n+mutate_and_expect_failure \"daily total ignores clock trust\" \"daily report: untrusted\" \"sensors/PIRSensor.cpp\" \\\n+  \"Clock::isTrusted() && \" \"\"\n+mutate_and_expect_failure \"daily total ignores overdue close\" \"daily report: overdue recovery\" \"sensors/PIRSensor.cpp\" \\\n+  \"closeCheck.due && \" \"false && \"\n \n echo \"occupancy_report_by_mode_test: clean run passed and all mutations detected\"\n*** End Patch\n"
```

</details>

```
Modified 1 file(s): /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.sh
```


---

<sub>1m 41s</sub>

### `bash`

**Run report payload golden tests**

`$ zsh tests/report_payload_golden_test.sh`

<details>
<summary>20 lines</summary>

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
In file included from /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.cpp:99:
/var/folders/7m/vkp8mw6152q6dlmckfc5srf00000gn/T//report_payload_golden.mlx5nZ/mut_____hourly_daily_swapped/sensors/PIRSensor.cpp:6:10: error: '../time/Clock.h' file not found, did you mean 'time/Clock.h'?
    6 | #include "../time/Clock.h"
      |          ^~~~~~~~~~~~~~~~~
      |          "time/Clock.h"
/var/folders/7m/vkp8mw6152q6dlmckfc5srf00000gn/T//report_payload_golden.mlx5nZ/mut_____hourly_daily_swapped/sensors/PIRSensor.cpp:7:10: error: '../time/DailyBoundary.h' file not found, did you mean 'time/DailyBoundary.h'?
    7 | #include "../time/DailyBoundary.h"
      |          ^~~~~~~~~~~~~~~~~~~~~~~~~
      |          "time/DailyBoundary.h"
2 errors generated.
<shellId: golden completed with exit code 1>
```

</details>


---

<sub>1m 36s</sub>

### `bash`

**Run report payload field tests**

`$ python3 tests/report_payload_fields_test.py`

<details>
<summary>65 lines</summary>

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
  ok   dailyoccupancy requires a trusted clock and checks an overdue boundary
  ok   dailyoccupancy uses the accepted 25 h missed-close margin

report_payload_fields_test passed
<shellId: fields completed with exit code 0>
```

</details>


---

<sub>1m 37s</sub>

### `bash`

**Run occupancy mode tests**

`$ zsh tests/occupancy_report_by_mode_test.sh`

<details>
<summary>33 lines</summary>

```
In file included from /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp:94:
In file included from /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/sensors/PIRSensor.cpp:2:
In file included from /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/sensors/PIRSensor.h:5:
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/sensors/ISensor.h:156:59: error: use of undeclared identifier 'PIN_INVALID'
  156 |     virtual SensorWakeSource wakeSource() const { return {PIN_INVALID, RISING}; }
      |                                                           ^~~~~~~~~~~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/sensors/ISensor.h:169:5: error: unknown type name 'JSONBufferWriter'
  169 |     JSONBufferWriter writer(buffer, bufferSize);
      |     ^
In file included from /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp:94:
In file included from /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/sensors/PIRSensor.cpp:6:
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/sensors/../time/Clock.h:187:12: error: enumeration redeclared with different underlying type 'uint8_t' (aka 'unsigned char') (was 'int')
  187 | enum class Openness : uint8_t {
      |            ^
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp:73:12: note: previous declaration is here
   73 | enum class Openness { Open, Closed, Unknown };
      |            ^
In file included from /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp:94:
In file included from /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/sensors/PIRSensor.cpp:7:
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/sensors/../time/DailyBoundary.h:24:8: error: redefinition of 'Result'
   24 | struct Result {
      |        ^
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp:83:8: note: previous definition is here
   83 | struct Result {
      |        ^
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp:139:34: error: redefinition of default argument
  139 | void signalLED(bool on, uint32_t ms = 0) {
      |                                  ^    ~
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/device_pinout.h:98:37: note: previous definition is here
   98 | void signalLED(bool state, uint32_t durationMs = 0);
      |                                     ^            ~
5 errors generated.
<shellId: occupancy completed with exit code 1>
```

</details>


---

<sub>1m 36s</sub>

### `bash`

**Check change budget and whitespace**

`$ git --no-pager diff f240439 --numstat -- src/ tests/ docs/ && git --no-pager diff --check`

<details>
<summary>10 lines</summary>

```
6	0	docs/work-orders/WO-2026-12-15-001-no-daily-total-when-untrusted.md
31	0	docs/work-orders/WO-2026-12-15-001-stage6-copilot-dispatch.md
9	0	docs/work-orders/WO-2026-12-15-001-step0-report.md
8	3	src/sensors/PIRSensor.cpp
74	1	tests/occupancy_report_by_mode_test.cpp
4	0	tests/occupancy_report_by_mode_test.sh
23	3	tests/report_payload_fields_test.py
43	4	tests/report_payload_golden_test.cpp
2	0	tests/report_payload_golden_test.sh
<shellId: 2 completed with exit code 0>
```

</details>


---

<sub>1m 48s</sub>

### Copilot

The first targeted run found only harness integration issues: relative production headers were not copied into mutant trees, and the mode harness had local type declarations that now need to use the real time headers. I’m correcting those test seams; production logic and source budget are unchanged.

---

<sub>1m 48s</sub>

### `apply_patch`

<details>
<summary>Arguments</summary>

```json
"*** Begin Patch\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.sh\n@@\n   # $3 = file to mutate: gen_publish_region.inc (default), gen_active_sensor.inc or sensors/PIRSensor.cpp\n   local label=\"$1\" file=\"${3:-gen_publish_region.inc}\" dir=\"$work/mut_${1//[^a-z0-9]/_}\"\n-  mkdir -p \"$dir/sensors\"\n+  mkdir -p \"$dir/sensors\" \"$dir/time\"\n   cp \"$work/real/\"*.inc \"$dir/\"\n+  cp \"$repo_root/src/time/Clock.h\" \"$repo_root/src/time/DailyBoundary.h\" \"$dir/time/\"\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp\n@@\n #include \"power/ConnectivityPolicy.h\"\n #include \"power/PowerManager.h\"\n+#include \"time/Clock.h\"\n+#include \"time/DailyBoundary.h\"\n@@\n enum InterruptMode { CHANGE, RISING, FALLING };\n+#define PIN_INVALID (0xff)\n inline void pinMode(pin_t, PinMode) {}\n inline void digitalWrite(pin_t, int) {}\n inline void attachInterrupt(pin_t, void (*)(), InterruptMode) {}\n inline void detachInterrupt(pin_t) {}\n+struct JSONBufferWriter {\n+  JSONBufferWriter(char *, size_t) {}\n+  void beginObject() {}\n+  void endObject() {}\n+  size_t dataSize() { return 0; }\n+  JSONBufferWriter &name(const char *) { return *this; }\n+  template <typename T> JSONBufferWriter &value(T) { return *this; }\n+};\n@@\n namespace Clock {\n-enum class Openness { Open, Closed, Unknown };\n bool trusted = true;\n Openness opennessValue = Openness::Open;\n@@\n namespace DailyBoundary {\n-struct Result {\n-  bool due;\n-  time_t boundary;\n-  uint8_t close;\n-};\n bool dueValue = false;\n@@\n-void signalLED(bool on, uint32_t ms = 0) {\n+void signalLED(bool on, uint32_t ms) {\n*** End Patch\n"
```

</details>

```
Modified 2 file(s): /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/report_payload_golden_test.sh, /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp
```


---

<sub>2m 0s</sub>

### `bash`

**Rerun report payload golden tests**

`$ zsh tests/report_payload_golden_test.sh`

<details>
<summary>26 lines</summary>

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
mutant caught: PIR dailyoccupancy ignores clock trust
mutant caught: PIR dailyoccupancy ignores overdue close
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
<shellId: golden2 completed with exit code 0>
```

</details>


---

<sub>2m 20s</sub>

### `bash`

**Rerun occupancy mode tests**

`$ zsh tests/occupancy_report_by_mode_test.sh`

<details>
<summary>28 lines</summary>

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
OK (mutation): 'daily total ignores clock trust' caught by /daily report: untrusted/ (3 failed checks, e.g. FAIL: daily report: untrusted omits dailyoccupancy (report() == "\"occupancy\":1,"))
OK (mutation): 'daily total ignores overdue close' caught by /daily report: overdue recovery/ (1 failed checks, e.g. FAIL: daily report: overdue recovery report omits stale dailyoccupancy (report() == "\"occupancy\":1,"))
occupancy_report_by_mode_test: clean run passed and all mutations detected
<shellId: occupancy2 completed with exit code 0>
```

</details>


---

<sub>1m 50s</sub>

### `bash`

**Recheck whitespace and source budget**

`$ git --no-pager diff --check && git --no-pager diff f240439 --numstat -- src/`

```
8	3	src/sensors/PIRSensor.cpp
<shellId: 3 completed with exit code 0>
```


---

<sub>2m 27s</sub>

### Copilot

All three required tests now pass, including both specified mutants; `src/` is net **+5**, within the +8 cap. Next is the clean full host suite before any firmware source copies are created.

---

<sub>6m 12s</sub>

### `bash`

**Run complete host test suite**

`$ scratch='build-tmp/WO-2026-12-15-001-stage6'; mkdir -p "$scratch"; log="$scratch/host-suite.log"; results="$scratch/host-suite-results.txt"; : > "$log"; : > "$results"; total=0; passed=0; failed=0; for f in tests/*.sh; do total=$((total+1)); if zsh "$f" >>"$log" 2>&1; then passed=$((passed+1)); printf 'PASS %s\n' "$f" >>"$results"; else failed=$((failed+1)); printf 'FAIL %s\n' "$f" >>"$results"; fi; done; for f in tests/*.py; do total=$((total+1)); if python3 "$f" >>"$log" 2>&1; then passed=$((passed+1)); printf 'PASS %s\n' "$f" >>"$results"; else failed=$((failed+1)); printf 'FAIL %s\n' "$f" >>"$results"; fi; done; printf 'TOTAL=%d PASSED=%d FAILED=%d\n' "$total" "$passed" "$failed"; if [ "$failed" -ne 0 ]; then grep '^FAIL ' "$results"; exit 1; fi`

<details>
<summary>7 lines</summary>

```
TOTAL=137 PASSED=132 FAILED=5
FAIL tests/pir_sensor_lifecycle_test.sh
FAIL tests/pir_sensor_reset_totals_test.sh
FAIL tests/reset_wiring_test.sh
FAIL tests/sensor_wake_source_test.sh
FAIL tests/thermal_coupling_structural_test.py
<shellId: hostsuite completed with exit code 1>
```

</details>


---

<sub>6m 20s</sub>

### Copilot

The full suite is **132/137**. Four PIR harnesses need the same new time stubs/relative-header copies, and the structural scan is seeing an existing `src/` copy somewhere under `build-tmp/`; I’m isolating those exact failures without deleting unrelated artifacts.

---

<sub>6m 20s</sub>

### `rg`

**error:|FAIL|EXTRACT\_FAILED|No such file|not found|thermal**

`"error:|FAIL|EXTRACT_FAILED|No such file|not found|thermal" (build-tmp/WO-2026-12-15-001-stage6/host-suite.log)`

<details>
<summary>140 matches</summary>

```
[grep content: 138 matches across 1 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6; delimited groups]

host-suite.log (138 match(es)):
  40- Boron-matched witness=16392 (0x4008), non-Boron-shaped witness=8 (0x0008): 0x4000 bit tracks the compiled override guard
  41- Build-flags witness test passed
  42- PASS: bump_version.sh version scheme
  43: ChargeInhibit (F2a) thermal hysteresis tests passed
  44- Fidelity checks passed: real ChargeInhibit.cpp/ChargeInhibitPolicy.h match the corrected mechanism and thresholds
  45- clock_openness_test: all assertions passed
  46- 
  168- 
  169- --- Part 3: mutation - a MODEM_OFF boundary must be caught ---
  170- OK: restoring round 1's boundary behaviour fails the timing checks
  171:        FAIL reproduction: recovery stage 1 fires at 70 s             -> -1, want 70000
  172:        FAIL off then searching: stage1 fires when v31 does           -> 140000, want 70000
  173:        FAIL searching/off alternating: stage1 fires when v31 does    -> 130000, want 70000
  174- 
  175- conn_phase_modem_off_test (real-source behaviour + structural + mutation) passed
  176- Connect attempt counter test passed (failed attempts reach the deep budget)
  177- connect_decision_test: all checks passed
  178- pure: ConnectDecision builds against the empty Particle stub and names no Device OS object, global or log
  179: caught: hold rule dropped (80 'hold: occupancy change waits' check(s) of 245 failed, e.g. FAIL hold: occupancy change waits, failures=1 age=0: is(r, Action::WAIT, "connect hold"))
  180: caught: doubling removed (1 'seq: failure 2 holds 2 h' check(s) of 402 failed, e.g. FAIL seq: failure 2 holds 2 h: ConnectDecision::holdMs(2) == 2 * kHour)
  181: caught: cap removed (1 'seq: failure 4 holds 6 h' check(s) of 352 failed, e.g. FAIL seq: failure 4 holds 6 h: ConnectDecision::holdMs(4) == 6 * kHour)
  182: caught: occupancy change exempt from the hold (80 'hold: occupancy change waits' check(s) of 80 failed, e.g. FAIL hold: occupancy change waits, failures=1 age=0: is(r, Action::WAIT, "connect hold"))
  183: caught: service request held (1280 'service: connects during a hold' check(s) of 1280 failed, e.g. FAIL service: connects during a hold, failures=1 mode=CONNECTED triggers=0x01 age=0: is(r, Actio)
  184: caught: daily close after keep alive (1 'char: R4 daily close, KEEP_ALIVE' check(s) of 62 failed, e.g. FAIL char: R4 daily close, KEEP_ALIVE: is(r, row.action, row.outcome))
  185- connect_decision_test: clean run passed and all mutations detected
  186- connect_hold_wiring_test: all checks passed
  187- structure: order kept, one decision, one stamp on the timeout path, the 30 s defer and its fields are gone
  397- Nightly heap-guard flush-before-reset test passed (flag=1)
  398- Nightly heap-guard reset-only test passed (flag=0)
  399- occupancy_report_by_mode_test: all checks passed
  400: OK (mutation): 'predicate drops CONNECTED' caught by /./ (18 failed checks, e.g. FAIL: CONNECTED: awake start: goes to REPORTING right away (state == REPORTING_STATE && wentTo("occupancy chan)
  401: OK (mutation): 'predicate adds INTERMITTENT' caught by /./ (32 failed checks, e.g. FAIL: INTERMITTENT: awake start: no immediate report (state == IDLE_STATE && !anyOccupancyReport()))
  402: OK (mutation): 'predicate adds DISCONNECTED' caught by /./ (16 failed checks, e.g. FAIL: DISCONNECTED: awake start: no immediate report (state == IDLE_STATE && !anyOccupancyReport()))
  403: OK (mutation): 'sleep-prep check removed' caught by /soak:/ (17 failed checks, e.g. FAIL: KEEP_ALIVE: soak: the next sleep prep goes to REPORTING for the pending change (state == REPORTING_STATE)
  404: OK (mutation): 'Idle consumer removed' caught by /latched/ (11 failed checks, e.g. FAIL: KEEP_ALIVE: latched start: the first Idle pass goes to REPORTING (state == REPORTING_STATE && wentTo("oc)
  405: OK (mutation): 'entry clear removed' caught by /connected-once:/ (29 failed checks, e.g. FAIL: connected-once: the flag is cleared (!session.occupancyChangeTriggered))
  406: OK (mutation): 'flag take moved below the early exits' caught by /norepeat:/ (17 failed checks, e.g. FAIL: KEEP_ALIVE: norepeat: config invalid then Idle: the flag is taken at entry (!session.occupancyChangeTrig)
  407: OK (mutation): 'sleep check ignores disconnectRequested' caught by /teardown:/ (5 failed checks, e.g. FAIL: KEEP_ALIVE: teardown: the flag does not go to REPORTING on this sleep span (!wentTo("occupancy change pe)
  408: OK (mutation): 'mid-gate exit keeps the gate timer' caught by /midgate:/ (4 failed checks, e.g. FAIL: KEEP_ALIVE: midgate: leaving mid-gate resets the gate timer (cloudGate.cloudSyncStartMs == 0))
  409: OK (mutation): 'sleep check moved below suppress' caught by /soak:/ (17 failed checks, e.g. FAIL: KEEP_ALIVE: soak: the next sleep prep goes to REPORTING for the pending change (state == REPORTING_STATE)
  410: OK (mutation): 'sleep check moved below cloudGatePass' caught by /cloud gate|midgate:/ (7 failed checks, e.g. FAIL: the sleep check sits before the handler's cloudGatePass( call (the cloud gate wait) (SLEEP_CONSUMER_BEFO)
  411: OK (mutation): 'sleep check moved below the teardown' caught by /sits before System.sleep\(\)|teardown:/ (12 failed checks, e.g. FAIL: the sleep check sits before System.sleep() and every sleep-or-suppress decision (SLEEP_CONSUMER_BEFORE_S)
  412: OK (mutation): 'sleep check moved below sleepAndResume' caught by /soak:/ (12 failed checks, e.g. FAIL: KEEP_ALIVE: soak: no sleep-or-suppress decision was reached (!sleepReached && !wentTo("sleep-timer-occup)
  413: OK (mutation): 'PIR event processed before the debounce close' caught by /wake pir\+end:/ (13 failed checks, e.g. FAIL: INTERMITTENT: wake pir+end: the PIR event starts a new session after the close (CurrentReadings::get_occ)
  414: OK (mutation): 'wake close gated on the LED for an untrusted piece' caught by /untrusted piece, LED low:/ (7 failed checks, e.g. FAIL: INTERMITTENT: untrusted piece, LED low: the wake closes it and credits its millis() on-time (CurrentRead)
  415: OK (mutation): 'connected clear restored, entry take removed' caught by /norepeat:/ (24 failed checks, e.g. FAIL: KEEP_ALIVE: norepeat: config invalid then Idle: the flag is taken at entry (!session.occupancyChangeTrig)
  416: OK (mutation): 'gate removed' caught by /close: (an awake detection after|a PIR wake after)/ (45 failed checks, e.g. FAIL: INTERMITTENT: close: an awake detection after the close starts nothing (!CurrentReadings::get_occupied())
  417: OK (mutation): 'gate on != Open' caught by /close: unknown:/ (15 failed checks, e.g. FAIL: INTERMITTENT: close: unknown: an awake detection starts a session (CurrentReadings::get_occupied()))
  418: OK (mutation): 'awake gate site removed' caught by /close: an awake detection after/ (20 failed checks, e.g. FAIL: INTERMITTENT: close: an awake detection after the close starts nothing (!CurrentReadings::get_occupied())
  419: OK (mutation): 'wake gate site removed' caught by /close: a PIR wake after/ (10 failed checks, e.g. FAIL: INTERMITTENT: close: a PIR wake after the close starts nothing (!CurrentReadings::get_occupied() && !led)
  420: OK (mutation): 'credit clamp dropped' caught by /close: (an awake|a wake) debounce expiring after the boundary/ (15 failed checks, e.g. FAIL: INTERMITTENT: close: an awake debounce expiring after the boundary credits only to the boundary (!Curren)
  421: OK (mutation): 'clamp without start < boundary' caught by /close: (close 24|a session with start == boundary)/ (10 failed checks, e.g. FAIL: INTERMITTENT: close: close 24: the carried session ends on its debounce with credit from the boundary (!)
  422: OK (mutation): 'clamp with start <= boundary' caught by /close: (close 24|a session with start == boundary)/ (10 failed checks, e.g. FAIL: INTERMITTENT: close: close 24: the carried session ends on its debounce with credit from the boundary (!)
  423: OK (mutation): 'daily total ignores clock trust' caught by /daily report: untrusted/ (3 failed checks, e.g. FAIL: daily report: untrusted omits dailyoccupancy (report() == "\"occupancy\":1,"))
  424: OK (mutation): 'daily total ignores overdue close' caught by /daily report: overdue recovery/ (1 failed checks, e.g. FAIL: daily report: overdue recovery report omits stale dailyoccupancy (report() == "\"occupancy\":1,"))
  425- occupancy_report_by_mode_test: clean run passed and all mutations detected
  426- Occupancy session restart test passed (mid-session restart credited and capped, untrusted clock keeps the session open)
  427- occupancy_start_time_clamp_test: all assertions passed
  440- OK: each facade's loop() services its OWN store; flushNow() stays forced
  441- OK: resetEverything() still performs its cross-store reset-count clear
  442- OK: resetEverything(false) keeps the central work and leaves the sensor totals
  443: OK: thermal threshold set-wise fallback resolves through PowerConfig
  444- persistence_facade_behavior_test: all checks passed
  445- OK (mutation): 'raiseAlert() never escalates upward' correctly detected
  446- OK (mutation): 'CurrentReadings::loop() services a sibling's store' correctly detected
  454-       PIRSensor::reportFields(char*, unsigned long, unsigned char) const in PIRSensor-25d257.o
  455-   "Clock::isTrusted()", referenced from:
  456-       PIRSensor::reportFields(char*, unsigned long, unsigned char) const in PIRSensor-25d257.o
  457: ld: symbol(s) not found for architecture arm64
  458: clang++: error: linker command failed with exit code 1 (use -v to see invocation)
  459- Undefined symbols for architecture arm64:
  460-   "SystemConfig::get_lastDailyCleanup()", referenced from:
  461-       PIRSensor::reportFields(char*, unsigned long, unsigned char) const in PIRSensor-9058ed.o
  463-       PIRSensor::reportFields(char*, unsigned long, unsigned char) const in PIRSensor-9058ed.o
  464-   "Clock::isTrusted()", referenced from:
  465-       PIRSensor::reportFields(char*, unsigned long, unsigned char) const in PIRSensor-9058ed.o
  466: ld: symbol(s) not found for architecture arm64
  467: clang++: error: linker command failed with exit code 1 (use -v to see invocation)
  468- pmic_fault_monitor_test: scenario 1 passed
  469- pmic_fault_monitor_test: scenario 2 passed
  470- pmic_fault_monitor_test: scenario 3 passed
  566-       PIRSensor::reportFields(char*, unsigned long, unsigned char) const in PIRSensor-ac5467.o
  567-   "Clock::isTrusted()", referenced from:
  568-       PIRSensor::reportFields(char*, unsigned long, unsigned char) const in PIRSensor-ac5467.o
  569: ld: symbol(s) not found for architecture arm64
  570: clang++: error: linker command failed with exit code 1 (use -v to see invocation)
  571- PASS retained_boot_test
  572- --- Step 1: static structural checks (not the compiled-artifact proof - see header comment) ---
  573- OK: bench hook block is gated behind PLATFORM_ID==PLATFORM_BORON && ENABLE_RTC_SKEW_TEST
  574- OK: ENABLE_RTC_SKEW_TEST defaults to 0 in BuildProfile.h
  575- OK: ENABLE_RTC_SKEW_TEST carries the same 0/1 #error guard as the other flags
  576: OK: an enabled build emits a #warning, matching CONNECTIVITY_FAILSAFE_TEST_MODE's pattern
  577- OK (A.6 gap 1): ExternalRtc::set( is nested inside the guarded 'if (rtcSkewTestGuard.shouldRun())' block
  578- OK (A.3): Time.setTime( is absent from the bench-hook block
  579- OK (A.4): ExternalRtc::set()'s return value is checked before the write is treated as done
  611- --- helper: POWER_OFF, the real off time, RTC wake only ---
  612-   ok   power cut: watchdog stopped, one POWER_OFF sleep of kPowerOffRecoverySec, no GPIO wake, nothing after
  613-   ok   returned success: watchdog restarted, logs and returns (never resets inside)
  614:   ok   error: watchdog restarted, logs and returns (never resets inside)
  615:   ok   error: watchdog restarted, logs and returns (never resets inside)
  616- --- failsafe stage 3 ---
  617-   ok   power cut: record, log, evidence, flush, then exactly one sleep; nothing follows
  618-   ok   return: clear evidence, downgrade, flush, then System.reset(failsafe cause)
  654-       PIRSensor::reportFields(char*, unsigned long, unsigned char) const in PIRSensor-d7e466.o
  655-   "Clock::isTrusted()", referenced from:
  656-       PIRSensor::reportFields(char*, unsigned long, unsigned char) const in PIRSensor-d7e466.o
  657: ld: symbol(s) not found for architecture arm64
  658: clang++: error: linker command failed with exit code 1 (use -v to see invocation)
  659- caught: mut_alert_44_raised_before_43
  660- caught: mut_budget_edge_off_by_one
  661- caught: mut_lastQueueDepth_progress_update_skipped
  780- caught: clear unconditional (3 check(s), incl. unlatched:)
  781- standby_latch_daily_clear_test: clean run passed and all mutations detected
  782- PASS storm_reason_qualifies_test (16 enumerators)
  783: F2a stored/migrated thermal threshold resolution tests passed
  784: Fidelity checks passed: MyPersistentData resolves stored thermal thresholds via the shared set-wise validator
  785- driver ok
  786- driver and structure ok
  787- caught: keep the B2 re-arm for an untrusted piece
  895-   ok   stage 2 still escalates to stage 3
  896-   ok   failsafeStage never newly takes 1
  897-   ok   stage 2 (System.reset) is still the system-reset action
  898:   ok   stage 2 still resets with RESET_CAUSE_CONNECTIVITY_FAILSAFE (code 2)
  899-   ok   stage 3 is still the deep power-down (now the timed POWER_OFF helper)
  900- 
  901- --- What became unused is gone ---
  902:   ok   BREADCRUMB_CONNECTIVITY_FAILSAFE (9) is gone from src/ (found: )
  903:   ok   breadcrumb 10 (CONN_FAILSAFE_HARD) is unchanged
  904-   ok   the surrounding breadcrumb numbering is unchanged
  905- 
  906- --- The failsafe test-mode build fix (2 lines) ---
  1245- sleep_preflight_structural_test: ok
  1246- sleep_teardown_structural_test: ok
  1247- sleep_wake_structural_test: ok
  1248: FAIL: readTmp112TemperatureC() is referenced from outside SensorManager.h/.cpp: ['/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-09-001-stage6/basesrc/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-896/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/base/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/host-tree/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/work/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-895/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/base/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/new/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6-r2/copy/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-09-001-stage6/basesrc/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-896/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/base/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/host-tree/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/work/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-895/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/base/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/new/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6-r2/copy/src/sensors/SensorManager.h']
  1249- OK: exactly one HibernateCycle::classifyWake( call decides the wake-validation gate
  1250- OK: the old raw WakeReason::ALARM && chain fragment is gone
  1251- wake_gate_single_owner_structural_test: all invariants hold
```

</details>


---

<sub>6m 20s</sub>

### `glob`

**/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp**

`"**/src" in build-tmp`

```
No files matched the pattern.
```


---

<sub>6m 20s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/pir\_sensor\_lifecycle\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/pir_sensor_lifecycle_test.sh`

<details>
<summary>14 lines</summary>

```
#!/bin/zsh
set -euo pipefail

# WO-2026-10-14-002: PIRSensor start/sleep/wake call order and ISR-to-motion-flag path,
# using the real src/sensors/PIRSensor.{h,cpp} and recording fakes. Set PIR_SENSOR_SRC_DIR
# to a copy of src/ (sensors/PIRSensor.{h,cpp}) to test private sources (mutation runs).

tests_dir="${0:A:h}"
repo_root="${tests_dir:h}"
src_dir="${PIR_SENSOR_SRC_DIR:-$repo_root/src}"
work="$(mktemp -d "${TMPDIR:-/tmp}/pir_sensor_lifecycle.XXXXXX")"
trap 'rm -rf "$work"' EXIT

clang++ -std=c++17 -Wall -Wextra -pedantic \
  -I"$tests_dir/stubs/pir_lifecycle" -I"$src_dir" -I"$repo_root/src" \
  "$tests_dir/pir_sensor_lifecycle_test.cpp" "$src_dir/sensors/PIRSensor.cpp" -o "$work/bin"
"$work/bin"
```

</details>


---

<sub>6m 20s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/pir\_sensor\_reset\_totals\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/pir_sensor_reset_totals_test.sh (lines 1-90)`

<details>
<summary>65 lines</summary>

```
#!/bin/zsh
set -euo pipefail

# WO-2026-10-15-001: PIRSensor::resetTotals() setter sequences, central-order match, ISR-pending,
# and the exact-callers check (WO-2026-10-15-002 wired the daily and hourly sites). Set PIR_RESET_SRC_DIR to a copy of src/ to test
# private sources; the mutation runs below do exactly that, in $TMPDIR.

tests_dir="${0:A:h}"
repo_root="${tests_dir:h}"
src_dir="${PIR_RESET_SRC_DIR:-$repo_root/src}"
work="$(mktemp -d "${TMPDIR:-/tmp}/pir_reset_totals.XXXXXX")"
trap 'rm -rf "$work"' EXIT

run() {  # $1 = src dir; prints failures, returns non-zero if any check failed
  local s="$1"
  # Central order: the sensor-total setters of the real resetEverything(), minus lastCountTime.
  python3 - "$s/MyPersistentData.cpp" "$work/central.txt" <<'PY'
import re, sys
t = open(sys.argv[1]).read()
b = t[t.index("void currentStatusData::resetEverything("):]
b = b[:b.index("\n}\n")]
calls = re.findall(r"current\.(set_\w+\([^)]*\));", b)
open(sys.argv[2], "w").write("\n".join(c for c in calls if "lastCountTime" not in c) + "\n")
PY
  c++ -std=c++17 -Wall -Wextra -pedantic -I"$tests_dir/stubs/pir_lifecycle" -I"$s" -I"$repo_root/src" \
    "$tests_dir/pir_sensor_reset_totals_test.cpp" "$s/sensors/PIRSensor.cpp" -o "$work/bin"
  "$work/bin" "$work/central.txt" || return 1
  # WO-2026-10-15-002: every resetTotals( outside its declarations and the PIR definition is a caller,
  # and the only callers are the daily close and the hourly COUNTING reset.
  local callers
  callers="$(grep -rn "resetTotals(" "$s" | grep -v -E "virtual void resetTotals\(ResetPeriod\)|void resetTotals\(ResetPeriod period\) override|PIRSensor::resetTotals\(ResetPeriod period\)" | sed -E 's/^[^:]*\/([^\/:]+):[0-9]+:[[:space:]]*/\1: /' | sort)"
  local expected="State_Report.cpp: SensorManager::instance().activeSensor()->resetTotals(ResetPeriod::Daily);
State_Report.cpp: SensorManager::instance().activeSensor()->resetTotals(ResetPeriod::Hourly);"
  if [[ "$callers" != "$expected" ]]; then
    echo "FAIL: callers of resetTotals( in src/ are not exactly the daily and hourly sites:"
    echo "$callers"
    return 1
  fi
  echo "ok: resetTotals( callers are exactly the daily close and the hourly reset"
}

run "$src_dir"
[[ -n "${PIR_RESET_SRC_DIR:-}" ]] && exit 0

mutant() {  # $1 = label, $2 = file under src/, $3 = old, $4 = new
  local dir="$work/mut"
  rm -rf "$dir"; mkdir -p "$dir"; cp -R "$repo_root/src/." "$dir/"
  python3 - "$dir/$2" "$3" "$4" <<'PY'
import sys
t = open(sys.argv[1]).read()
if t.count(sys.argv[2]) < 1: sys.exit("BROKEN_MUTATION: " + sys.argv[2])
open(sys.argv[1], "w").write(t.replace(sys.argv[2], sys.argv[3], 1))
PY
  if PIR_RESET_SRC_DIR="$dir" "$tests_dir/pir_sensor_reset_totals_test.sh" >"$dir.out" 2>&1; then echo "MUTANT_SURVIVED: $1" >&2; exit 1; fi
  echo "mutant caught: $1 ($(grep -m1 FAIL "$dir.out" || echo build/run failure))"
}

mutant "swap two Daily setters" sensors/PIRSensor.cpp \
  "CurrentReadings::set_dailyCount(0);
        CurrentReadings::set_occupied(false);" \
  "CurrentReadings::set_occupied(false);
        CurrentReadings::set_dailyCount(0);"
mutant "drop a Daily setter" sensors/PIRSensor.cpp "CurrentReadings::set_totalOccupiedSeconds(0);" ""
mutant "resetTotals clears _motionDetected" sensors/PIRSensor.cpp \
  "CurrentReadings::set_hourlyCount(0);
    if (period" "CurrentReadings::set_hourlyCount(0);
    _motionDetected = false;
    if (period"
mutant "extra caller added in State_Report.cpp" state/State_Report.cpp "SensorManager::instance().activeSensor()->resetTotals(ResetPeriod::Hourly);" \
  "SensorManager::instance().activeSensor()->resetTotals(ResetPeriod::Hourly); sensor->resetTotals(ResetPeriod::Hourly);"
echo "pir_sensor_reset_totals_test (with mutants) passed"
```

</details>


---

<sub>6m 20s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/reset\_wiring\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/reset_wiring_test.sh (lines 1-100)`

<details>
<summary>78 lines</summary>

```
#!/bin/zsh
set -euo pipefail
# WO-2026-10-15-002 (Step 6 2b-6): the daily and hourly resets, end to end. Compiles the real PIRSensor and
# activeSensor() with dailyCleanup(), the hourly block of handleReportingState(), the central
# resetEverything(bool) and its wrapper, all extracted verbatim (EXTRACT_FAILED if a marker is missing or
# not unique), then runs mutants on private copies of src/ in $TMPDIR (never the worktree); each must fail
# a named check. RESET_WIRING_SRC_DIR points a run at a copy of src/.
tests_dir="${0:A:h}"; self="${0:A}"; repo_root="${tests_dir:h}"
src_dir="${RESET_WIRING_SRC_DIR:-$repo_root/src}"
work="$(mktemp -d "${TMPDIR:-/tmp}/reset_wiring.XXXXXX")"; trap 'rm -rf "$work"' EXIT
python3 - "$src_dir" "$work" <<'PY'
import re, sys
src, out = sys.argv[1:3]

def one(text, rx, what, flags=0):
    m = list(re.finditer(rx, text, flags))
    if len(m) != 1: sys.exit(f"EXTRACT_FAILED: {len(m)} matches for {what}")
    return m[0].group(0)

pers = open(f"{src}/MyPersistentData.cpp").read()
report = open(f"{src}/state/State_Report.cpp").read()
mgr = open(f"{src}/sensors/SensorManager.cpp").read()
def marker(text, lit, what, kind="start"):  # a boundary line must start exactly once, or the region is ambiguous
    n = len(re.findall("^" + re.escape(lit), text, re.M))
    if n != 1: sys.exit(f"EXTRACT_FAILED: {kind} marker for {what} found {n} times (expected 1): '{lit}'")

marker(report, "void dailyCleanup() {", "dailyCleanup()")
marker(report, "  // After each hourly report, reset the hourly counter so", "hourly block")
marker(report, "  // Long-term webhook supervision", "hourly block", "end")
marker(pers, "void currentStatusData::resetEverything(bool includeSensorTotals) {", "central resetEverything(bool)")
marker(pers, "void resetEverything(bool includeSensorTotals)", "CurrentReadings wrapper")
marker(mgr, "ISensor* SensorManager::activeSensor() {", "activeSensor()")
pieces = {
    "gen_daily_cleanup.inc": one(report, r"void dailyCleanup\(\) \{.*?\n\}\n", "dailyCleanup()", re.S),
    "gen_hourly_block.inc": one(report, r"  // After each hourly report, reset the hourly counter so.*?\n(?=\n  // Long-term webhook supervision)", "hourly block", re.S),
    "gen_central_reset.inc": one(pers, r"void currentStatusData::resetEverything\(bool includeSensorTotals\) \{.*?\n\}\n", "central resetEverything(bool)", re.S),
    "gen_wrapper.inc": one(pers, r"void resetEverything\(bool includeSensorTotals\)[^\n]*\n", "CurrentReadings wrapper"),
    "gen_active_sensor.inc": one(mgr, r"ISensor\* SensorManager::activeSensor\(\) \{.*?\n\}\n", "activeSensor()", re.S),
}
for name, body in pieces.items():
    open(f"{out}/{name}", "w").write(body)

# initialize() keeps the default full reset; the declarations keep the default argument.
init = one(pers, r"void currentStatusData::initialize\(\) \{.*?\n\}\n", "initialize()", re.S)
if not re.search(r"currentStatusData::resetEverything\(\);", init):
    print("FAIL: initialize() must call resetEverything() with the default full reset"); sys.exit(1)
for f in ("MyPersistentData.h", "persist/CurrentReadings.h"):
    if "void resetEverything(bool includeSensorTotals = true);" not in open(f"{src}/{f}").read():
        print(f"FAIL: {f} must declare resetEverything(bool includeSensorTotals = true)"); sys.exit(1)
print("ok: initialize() keeps the full reset; both declarations default to true")
PY
c++ -std=c++17 -Wall -Wextra -I"$work" -I"$tests_dir/stubs/pir_lifecycle" -I"$src_dir" -I"$repo_root/src" \
  "$tests_dir/reset_wiring_test.cpp" "$src_dir/sensors/PIRSensor.cpp" -o "$work/bin"
"$work/bin"
[[ -n "${RESET_WIRING_SRC_DIR:-}" ]] && exit 0
mutant() {  # $1 label, $2 expected failing text, then (file under src/, old, new) triples
  local label="$1" want="$2" d="$work/mut" f text out; shift 2; rm -rf "$d"; mkdir -p "$d"; cp -R "$repo_root/src/." "$d/"
  while (( $# )); do
    f="$d/$1"; text="$(<"$f")"; [[ "$text" == *"$2"* ]] || { echo "BROKEN_MUTATION: $label" >&2; exit 1; }
    print -r -- "${text/"$2"/$3}" > "$f"; shift 3
  done
  out="$(RESET_WIRING_SRC_DIR="$d" zsh "$self" 2>&1)" && { echo "MUTANT SURVIVED: $label" >&2; exit 1; }
  [[ "$out" == *"FAIL: $want"* ]] || { echo "BROKEN_MUTATION (wrong or no check failed): $label" >&2; print -r -- "$out" >&2; exit 1; }
  echo "mutant caught: $label (FAIL: $want...)"
}
mutant "dailyCleanup() calls resetEverything() with no argument (double reset)" "daily (not connected, PIR)" \
  state/State_Report.cpp "CurrentReadings::resetEverything(false);" "CurrentReadings::resetEverything();"
mutant "dailyCleanup() drops the sensor's Daily hook" "daily (not connected, PIR)" \
  state/State_Report.cpp "  SensorManager::instance().activeSensor()->resetTotals(ResetPeriod::Daily);
" ""
mutant "hourly hook moved outside the COUNTING guard" "hourly OCCUPANCY clears nothing" \
  state/State_Report.cpp "  if (SystemConfig::get_sensorMode() == SystemConfig::COUNTING) {
    SensorManager::instance().activeSensor()->resetTotals(ResetPeriod::Hourly);
  }" "  SensorManager::instance().activeSensor()->resetTotals(ResetPeriod::Hourly);"
mutant "resetEverything(false) returns before resetCount" "resetEverything(false) stamps" \
  MyPersistentData.cpp "  sysStatus.set_resetCount(0);                                          // Reset the reset count as well
  if (!includeSensorTotals) return;                                     // The active sensor clears its own totals" \
  "  if (!includeSensorTotals) return;
  sysStatus.set_resetCount(0);"
mutant "initialize() passes false" "initialize() must call resetEverything() with the default" \
  MyPersistentData.cpp "    currentStatusData::resetEverything();" "    currentStatusData::resetEverything(false);"
echo "reset_wiring_test (with mutants) passed"
```

</details>


---

<sub>6m 20s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/sensor\_wake\_source\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/sensor_wake_source_test.sh (lines 1-80)`

<details>
<summary>51 lines</summary>

```
#!/bin/zsh
set -euo pipefail
# WO-2026-10-14-004 (Step 6 2b-4): compiles the real PIRSensor, SensorManager::activeSensor() and the
# sensorWake/wakePin/wakeReturnReason/pirWake statements of State_Sleep.cpp (extracted verbatim;
# EXTRACT_FAILED if a marker is missing or not unique), then runs mutants on private copies of src/ in
# $TMPDIR (never the worktree); each must fail a check. WAKE_SRC_DIR points a run at a copy of src/.
tests_dir="${0:A:h}"; self="${0:A}"; repo_root="${tests_dir:h}"
src_dir="${WAKE_SRC_DIR:-$repo_root/src}"
work="$(mktemp -d "${TMPDIR:-/tmp}/sensor_wake_source.XXXXXX")"; trap 'rm -rf "$work"' EXIT
python3 - "$src_dir" "$work" <<'PY'
import re, sys
src, out = sys.argv[1:3]
sleep = open(f"{src}/state/State_Sleep.cpp").read()
# WO-2026-10-21-001: the statements live in sleepAndResume(); the handler's unpack line
# (bool pirWake = wake.pirWake;) is outside the extraction scope and must not match.
fi = sleep.find("bool sleepAndResume(")
if fi < 0 or sleep.count("bool sleepAndResume(") != 1: sys.exit("EXTRACT_FAILED: sleepAndResume() not found once")
fe = sleep.find("\n}\n", fi)
if fe < 0: sys.exit("EXTRACT_FAILED: end of sleepAndResume() not found")
sleep = sleep[fi:fe + 3]
for name, rx in {"sensor_wake": r"const SensorWakeSource sensorWake =[^;]*;\s*const bool sensorCanWake =[^;]*;",
                 "wake_pin": r"\w+ wakePin = result\.wakeupPin\(\);",
                 "wake_reason": r"const char \*wakeReturnReason =[^;]*;", "pirwake": r"bool pirWake =[^;]*;"}.items():
    m = re.findall(rx, sleep)
    if len(m) != 1: sys.exit(f"EXTRACT_FAILED: {len(m)} matches in State_Sleep.cpp for {rx}")
    open(f"{out}/gen_{name}.inc", "w").write(m[0] + "\n")
mgr = open(f"{src}/sensors/SensorManager.cpp").read()
i = mgr.index("ISensor* SensorManager::activeSensor() {")
open(f"{out}/gen_active_sensor.inc", "w").write(mgr[i:mgr.index("\n}\n", i) + 3])
PY
c++ -std=c++17 -Wall -Wextra -I"$work" -I"$tests_dir/stubs/pir_lifecycle" -I"$src_dir" -I"$repo_root/src" \
  "$tests_dir/sensor_wake_source_test.cpp" "$src_dir/sensors/PIRSensor.cpp" -o "$work/bin"
"$work/bin"
[[ -n "${WAKE_SRC_DIR:-}" ]] && exit 0
mutant() {  # $1 label, then (file under src/, old, new) triples
  local label="$1" d="$work/mut" f text out; shift; rm -rf "$d"; mkdir -p "$d"; cp -R "$repo_root/src/." "$d/"
  while (( $# )); do
    f="$d/$1"; text="$(<"$f")"; [[ "$text" == *"$2"* ]] || { echo "BROKEN_MUTATION: $label" >&2; exit 1; }
    print -r -- "${text/"$2"/$3}" > "$f"; shift 3
  done
  out="$(WAKE_SRC_DIR="$d" zsh "$self" 2>&1)" && { echo "MUTANT SURVIVED: $label" >&2; exit 1; }
  [[ "$out" == *"FAIL: "* ]] || { echo "BROKEN_MUTATION (did not run): $label" >&2; exit 1; }
  echo "mutant caught: $label ($(print -r -- "$out" | grep -m1 'FAIL: '))"
}
n8=(sensors/ISensor.h "    pin_t pin;" "    uint8_t pin;" sensors/PIRSensor.h "{intPin, RISING}" "{(uint8_t)intPin, RISING}")
mutant "stored wake-source pin narrowed to uint8_t" $n8
mutant "stored pin and the wakePin local narrowed to uint8_t" $n8 state/State_Sleep.cpp "pin_t wakePin = result" "uint8_t wakePin = result"
mutant "PIR edge FALLING" sensors/PIRSensor.h "{intPin, RISING}" "{intPin, FALLING}"
mutant "pirWake compares against intPin again" state/State_Sleep.cpp "(wakePin == sensorWake.pin);" "(wakePin == intPin);"
mutant "pirWake drops sensorCanWake" state/State_Sleep.cpp "bool pirWake = sensorCanWake && " "bool pirWake = "
echo "sensor_wake_source_test (with mutants) passed"
```

</details>


---

<sub>6m 20s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/pir\_lifecycle/Particle.h.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/pir_lifecycle/Particle.h`

<details>
<summary>44 lines</summary>

```
#pragma once

// Minimal Particle.h fake for pir_sensor_lifecycle_test: records GPIO/interrupt calls.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

typedef uint16_t pin_t;
enum PinMode { INPUT, OUTPUT, INPUT_PULLDOWN };
enum PinState { LOW = 0, HIGH = 1 };
enum InterruptMode { CHANGE, RISING, FALLING };
#define PIN_INVALID (0xff)  // Device OS 6.4.1 hal/inc/pinmap_hal.h:75

extern std::vector<std::string> g_calls;
extern void (*g_isr)();
extern unsigned long g_millis;

inline const char *pinName(pin_t p) {
  return p == 13 ? "intPin" : p == 12 ? "disableModule" : p == 11 ? "ledPower" : "?";
}
inline void pinMode(pin_t p, PinMode m) {
  g_calls.push_back(std::string("pinMode(") + pinName(p) + "," +
                    (m == OUTPUT ? "OUTPUT" : m == INPUT_PULLDOWN ? "INPUT_PULLDOWN" : "INPUT") + ")");
}
inline void digitalWrite(pin_t p, int v) {
  g_calls.push_back(std::string("digitalWrite(") + pinName(p) + "," + (v ? "HIGH" : "LOW") + ")");
}
inline void attachInterrupt(pin_t p, void (*isr)(), InterruptMode) {
  g_calls.push_back(std::string("attachInterrupt(") + pinName(p) + ",RISING)");
  g_isr = isr;
}
inline void detachInterrupt(pin_t p) {
  g_calls.push_back(std::string("detachInterrupt(") + pinName(p) + ")");
  g_isr = nullptr;
}
inline unsigned long millis() { return g_millis; }

struct TimeFake { long now() { return 1000; } };
inline TimeFake Time;

struct JSONBufferWriter {
  JSONBufferWriter(char *, size_t) {}
  void beginObject() {}
  void endObject() {}
  size_t dataSize() { return 0; }
  JSONBufferWriter &name(const char *) { return *this; }
  template <typename T> JSONBufferWriter &value(T) { return *this; }
};
```

</details>


---

<sub>6m 20s</sub>

### `rg`

**build-tmp|rglob|os.walk|src**

`"build-tmp|rglob|os.walk|src" (tests/thermal_coupling_structural_test.py)`

<details>
<summary>52 matches</summary>

```
[grep content: 9 matches across 1 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests; delimited groups]

thermal_coupling_structural_test.py (9 match(es)):
  4- test (AC-C1/AC-C2/AC-C3/AC-C8).
  5- 
  6- This is a source-invariant check on the REAL production files
  7: (src/sensors/SensorManager.h / .cpp), not a mirror or reimplementation. It is
  8- a deliberate COMPLEMENT to (not a substitute for) a full runtime/link test:
  9- SensorManager.cpp pulls in PublishQueuePosixRK, SensorFactory, StateMachine,
  10- and Connectivity - a stub surface large enough that building a host-linkable
  68- 
  69-   7. No `refreshInputProfile()` call occurs after the coupled
  70-      `batteryState(BatterySampleContext::Setup)` call inside `setup()` in
  71:      `src/Generalized-Core-Counter.cpp`. A trailing refresh there was found to
  72-      be redundant (SensorManager's internal refresh always runs before the
  73-      coupled decision on Boron) and, on a real profile transition, capable of
  74-      clearing the thermal inhibit the coupled call just applied, with no
  92- from pathlib import Path
  93- 
  94- REPO_ROOT = Path(__file__).resolve().parent.parent
  95: HEADER = REPO_ROOT / "src" / "sensors" / "SensorManager.h"
  96: SOURCE = REPO_ROOT / "src" / "sensors" / "SensorManager.cpp"
  97: SETUP_SOURCE = REPO_ROOT / "src" / "Generalized-Core-Counter.cpp"
  98- 
  99- FUNC_NAME = "measureTemperatureAndApplyChargeDecision"
  100- 
  231-             "reachable."
  232-         )
  233- 
  234:     # --- Invariant: no other .cpp/.h in src/ calls this function. Comments
  235-     # are stripped first so prose (e.g. rationale comments explaining WHY a
  236-     # call site elsewhere runs measure.batteryState(), which internally
  237-     # reaches this function) does not produce a false positive - this checks
  238-     # for an actual CALL, not a mention of the name. ---
  239-     call_sites_elsewhere = []
  240:     for path in (REPO_ROOT / "src").rglob("*.cpp"):
  241-         if path == SOURCE:
  242-             continue
  243-         text_code_only = strip_comments(path.read_text(errors="ignore"))
  253-     # acquisition half was still separately callable). Comments are stripped
  254-     # first for the same reason as above. ---
  255-     acquisition_call_sites_elsewhere = []
  256:     for path in REPO_ROOT.rglob("*.cpp"):
  257-         if ".claude" in path.parts:
  258-             continue
  259-         if path == SOURCE:
  261-         text_code_only = strip_comments(path.read_text(errors="ignore"))
  262-         if re.search(r"\breadTmp112TemperatureC\s*\(", text_code_only):
  263-             acquisition_call_sites_elsewhere.append(str(path))
  264:     for path in REPO_ROOT.rglob("*.h"):
  265-         if ".claude" in path.parts or path == HEADER:
  266-             continue
  267-         text_code_only = strip_comments(path.read_text(errors="ignore"))
```

</details>


---

<sub>6m 31s</sub>

### `apply_patch`

<details>
<summary>Arguments</summary>

```json
"*** Begin Patch\n*** Add File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/pir_lifecycle/ReportFieldsTime.cpp\n+#include \"persist/SystemConfig.h\"\n+#include \"time/Clock.h\"\n+#include \"time/DailyBoundary.h\"\n+\n+namespace Clock {\n+bool isTrusted() { return true; }\n+}\n+\n+namespace DailyBoundary {\n+Result check(time_t) { return {false, 0, 0}; }\n+}\n+\n+namespace SystemConfig {\n+time_t get_lastDailyCleanup() { return 0; }\n+}\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/pir_sensor_lifecycle_test.sh\n@@\n clang++ -std=c++17 -Wall -Wextra -pedantic \\\n   -I\"$tests_dir/stubs/pir_lifecycle\" -I\"$src_dir\" -I\"$repo_root/src\" \\\n-  \"$tests_dir/pir_sensor_lifecycle_test.cpp\" \"$src_dir/sensors/PIRSensor.cpp\" -o \"$work/bin\"\n+  \"$tests_dir/pir_sensor_lifecycle_test.cpp\" \"$src_dir/sensors/PIRSensor.cpp\" \\\n+  \"$tests_dir/stubs/pir_lifecycle/ReportFieldsTime.cpp\" -o \"$work/bin\"\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/pir_sensor_reset_totals_test.sh\n@@\n   c++ -std=c++17 -Wall -Wextra -pedantic -I\"$tests_dir/stubs/pir_lifecycle\" -I\"$s\" -I\"$repo_root/src\" \\\n-    \"$tests_dir/pir_sensor_reset_totals_test.cpp\" \"$s/sensors/PIRSensor.cpp\" -o \"$work/bin\"\n+    \"$tests_dir/pir_sensor_reset_totals_test.cpp\" \"$s/sensors/PIRSensor.cpp\" \\\n+    \"$tests_dir/stubs/pir_lifecycle/ReportFieldsTime.cpp\" -o \"$work/bin\"\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/reset_wiring_test.sh\n@@\n c++ -std=c++17 -Wall -Wextra -I\"$work\" -I\"$tests_dir/stubs/pir_lifecycle\" -I\"$src_dir\" -I\"$repo_root/src\" \\\n-  \"$tests_dir/reset_wiring_test.cpp\" \"$src_dir/sensors/PIRSensor.cpp\" -o \"$work/bin\"\n+  \"$tests_dir/reset_wiring_test.cpp\" \"$src_dir/sensors/PIRSensor.cpp\" \\\n+  \"$tests_dir/stubs/pir_lifecycle/ReportFieldsTime.cpp\" -o \"$work/bin\"\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/sensor_wake_source_test.sh\n@@\n c++ -std=c++17 -Wall -Wextra -I\"$work\" -I\"$tests_dir/stubs/pir_lifecycle\" -I\"$src_dir\" -I\"$repo_root/src\" \\\n-  \"$tests_dir/sensor_wake_source_test.cpp\" \"$src_dir/sensors/PIRSensor.cpp\" -o \"$work/bin\"\n+  \"$tests_dir/sensor_wake_source_test.cpp\" \"$src_dir/sensors/PIRSensor.cpp\" \\\n+  \"$tests_dir/stubs/pir_lifecycle/ReportFieldsTime.cpp\" -o \"$work/bin\"\n*** End Patch\n"
```

</details>

```
Added 1 file(s): /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/pir_lifecycle/ReportFieldsTime.cpp
Modified 4 file(s): /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/pir_sensor_lifecycle_test.sh, /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/pir_sensor_reset_totals_test.sh, /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/reset_wiring_test.sh, /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/sensor_wake_source_test.sh
```


---

<sub>6m 33s</sub>

### `bash`

**Run PIR lifecycle test**

`$ zsh tests/pir_sensor_lifecycle_test.sh`

<details>
<summary>33 lines</summary>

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
<shellId: pirlife completed with exit code 0>
```

</details>


---

<sub>6m 36s</sub>

### `bash`

**Run PIR reset totals test**

`$ zsh tests/pir_sensor_reset_totals_test.sh`

<details>
<summary>17 lines</summary>

```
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
<shellId: pirreset completed with exit code 0>
```

</details>


---

<sub>6m 36s</sub>

### `bash`

**Run reset wiring test**

`$ zsh tests/reset_wiring_test.sh`

<details>
<summary>45 lines</summary>

```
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
<shellId: resetwire completed with exit code 0>
```

</details>


---

<sub>6m 37s</sub>

### `bash`

**Run sensor wake source test**

`$ zsh tests/sensor_wake_source_test.sh`

<details>
<summary>19 lines</summary>

```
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
<shellId: wake completed with exit code 0>
```

</details>


---

<sub>9m 8s</sub>

### `bash`

**Rerun complete host suite**

`$ scratch='build-tmp/WO-2026-12-15-001-stage6'; log="$scratch/host-suite-r2.log"; results="$scratch/host-suite-r2-results.txt"; : > "$log"; : > "$results"; total=0; passed=0; failed=0; for f in tests/*.sh; do total=$((total+1)); if zsh "$f" >>"$log" 2>&1; then passed=$((passed+1)); printf 'PASS %s\n' "$f" >>"$results"; else failed=$((failed+1)); printf 'FAIL %s\n' "$f" >>"$results"; fi; done; for f in tests/*.py; do total=$((total+1)); if python3 "$f" >>"$log" 2>&1; then passed=$((passed+1)); printf 'PASS %s\n' "$f" >>"$results"; else failed=$((failed+1)); printf 'FAIL %s\n' "$f" >>"$results"; fi; done; printf 'TOTAL=%d PASSED=%d FAILED=%d\n' "$total" "$passed" "$failed"; grep '^FAIL ' "$results" || true; if [ "$failed" -gt 1 ] || { [ "$failed" -eq 1 ] && ! grep -q '^FAIL tests/thermal_coupling_structural_test.py$' "$results"; }; then exit 1; fi`

```
TOTAL=137 PASSED=136 FAILED=1
FAIL tests/thermal_coupling_structural_test.py
<shellId: hostsuite2 completed with exit code 0>
```


---

<sub>9m 14s</sub>

### Copilot

The host suite is now **136/137**; the sole failure is the documented structural scanner finding unrelated pre-existing source copies under older `build-tmp/` work orders. With host validation complete, I’m preparing isolated baseline/candidate release and bench builds under this WO’s scratch path.

---

<sub>9m 14s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-10-001-stage7-fixes-r3-transcript.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-10-001-stage7-fixes-r3-transcript.md (lines 2640-2685)`

````
<sub>8m 57s</sub>

### `bash`

**Build baseline and working Boron firmware**

```
$ set -euo pipefail
root="$PWD"
scratch="$root/build-tmp/WO-2026-12-10-001-stage7-fixes-r3"
mkdir -p "$scratch/base" "$scratch/work"
git archive 7c9bacf src lib project.properties | tar -x -C "$scratch/base"
tar -C "$scratch/host-tree" -cf - src lib project.properties | tar -x -C "$scratch/work"
export PATH="$HOME/.particle/toolchains/buildtools/1.1.1/bin:$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"
cd "$HOME/.particle/toolchains/deviceOS/6.6.0/main"
make -s PLATFORM=boron APPDIR="$scratch/base" TARGET_DIR="$scratch/base-target" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="$scratch/base-obj" 'EXTRA_CFLAGS=-frandom-seed=$$@' >"$scratch/base-build.log" 2>&1
base_rc=$?
make -s PLATFORM=boron APPDIR="$scratch/work" TARGET_DIR="$scratch/work-target" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="$scratch/work-obj" 'EXTRA_CFLAGS=-frandom-seed=$$@' >"$scratch/work-build.log" 2>&1
work_rc=$?
printf 'BASE_RC=%s\nWORK_RC=%s\n' "$base_rc" "$work_rc"
arm-none-eabi-size "$scratch/base-target"/*.elf "$scratch/work-target"/*.elf
```

<details>
<summary>6 lines</summary>

```
BASE_RC=0
WORK_RC=0
   text	   data	    bss	    dec	    hex	filename
 151316	   1114	   2256	 154686	  25c3e	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/base-target/base.elf
 151324	   1114	   2264	 154702	  25c4e	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/work-target/work.elf
<shellId: 8 completed with exit code 0>
```

</details>


---

<sub>9m 2s</sub>

### `bash`

**Compare firmware build warnings**

````


---

<sub>9m 14s</sub>

### `rg`

**make -s PLATFORM=boron|BUILD\_PROFILE\_BENCH|EXTRA\_CFLAGS|TARGET\_DIR**

`"make -s PLATFORM=boron|BUILD_PROFILE_BENCH|EXTRA_CFLAGS|TARGET_DIR" (docs/work-orders/WO-2026-12-10-001-stage7-fixes-r3-transcript.md)`

```
[grep content: 16 matches across 1 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders; delimited groups]

WO-2026-12-10-001-stage7-fixes-r3-transcript.md (16 match(es)):
  2328- 
  2329- **Build baseline and working firmware**
  2330- 
  2331: `$ set -euo pipefail; root="$PWD"; scratch="$root/build-tmp/WO-2026-12-10-001-stage6"; mkdir -p "$scratch/base" "$scratch/work"; git archive 7c9bacf src lib project.properties | tar -x -C "$scratch/base"; tar -cf - src lib project.properties | tar -x -C "$scratch/work"; export PATH="$HOME/.particle/toolchains/buildtools/1.1.1/bin:$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"; cd "$HOME/.particle/toolchains/deviceOS/6.6.0/main"; make -s PLATFORM=boron APPDIR="$scratch/base" TARGET_DIR="$scratch/base-target" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="$scratch/base-obj" 'EXTRA_CFLAGS=-frandom-seed=$$@' >"$scratch/base-build.log" 2>&1; base_rc=$?; make -s PLATFORM=boron APPDIR="$scratch/work" TARGET_DIR="$scratch/work-target" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="$scratch/work-obj" 'EXTRA_CFLAGS=-frandom-seed=$$@' >"$scratch/work-build.log" 2>&1; work_rc=$?; printf 'BASE_RC=%s\nWORK_RC=%s\n' "$base_rc" "$work_rc"; arm-none-eabi-size "$scratch/base-target"/*.elf "$scratch/work-target"/*.elf`
  2332- 
  2333- <details>
  2334- <summary>6 lines</summary>
  2652- tar -C "$scratch/host-tree" -cf - src lib project.properties | tar -x -C "$scratch/work"
  2653- export PATH="$HOME/.particle/toolchains/buildtools/1.1.1/bin:$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"
  2654- cd "$HOME/.particle/toolchains/deviceOS/6.6.0/main"
  2655: make -s PLATFORM=boron APPDIR="$scratch/base" TARGET_DIR="$scratch/base-target" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="$scratch/base-obj" 'EXTRA_CFLAGS=-frandom-seed=$$@' >"$scratch/base-build.log" 2>&1
  2656- base_rc=$?
  2657: make -s PLATFORM=boron APPDIR="$scratch/work" TARGET_DIR="$scratch/work-target" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="$scratch/work-obj" 'EXTRA_CFLAGS=-frandom-seed=$$@' >"$scratch/work-build.log" 2>&1
  2658- work_rc=$?
  2659- printf 'BASE_RC=%s\nWORK_RC=%s\n' "$base_rc" "$work_rc"
  2660- arm-none-eabi-size "$scratch/base-target"/*.elf "$scratch/work-target"/*.elf
```


---

<sub>9m 14s</sub>

### `bash`

**Inspect work order scratch directory**

`$ ls -ld build-tmp/WO-2026-12-15-001-stage6 && find build-tmp/WO-2026-12-15-001-stage6 -maxdepth 2 -type d -print | sort`

```
drwxr-xr-x  7 chipmc  staff  224 Dec 16 10:52 build-tmp/WO-2026-12-15-001-stage6
build-tmp/WO-2026-12-15-001-stage6
<shellId: 4 completed with exit code 0>
```


---

<sub>12m 40s</sub>

### `bash`

**Build baseline and candidate release firmware**

`$ set -u; root="$PWD"; scratch="$root/build-tmp/WO-2026-12-15-001-stage6"; mkdir -p "$scratch/base-app" "$scratch/candidate-app"; git archive f240439 src lib project.properties | tar -x -C "$scratch/base-app"; tar -cf - src lib project.properties | tar -x -C "$scratch/candidate-app"; export PATH="$HOME/.particle/toolchains/buildtools/1.1.1/bin:$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"; cd "$HOME/.particle/toolchains/deviceOS/6.6.0/main"; make -s PLATFORM=boron APPDIR="$scratch/base-app" TARGET_DIR="$scratch/base-release-target" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="$scratch/base-release-obj" 'EXTRA_CFLAGS=-frandom-seed=$$@' >"$scratch/base-release-build.log" 2>&1; base_rc=$?; make -s PLATFORM=boron APPDIR="$scratch/candidate-app" TARGET_DIR="$scratch/candidate-release-target" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="$scratch/candidate-release-obj" 'EXTRA_CFLAGS=-frandom-seed=$$@' >"$scratch/candidate-release-build.log" 2>&1; candidate_rc=$?; printf 'BASE_RELEASE_RC=%s\nCANDIDATE_RELEASE_RC=%s\n' "$base_rc" "$candidate_rc"; if [ "$base_rc" -eq 0 ] && [ "$candidate_rc" -eq 0 ]; then arm-none-eabi-size "$scratch/base-release-target"/*.elf "$scratch/candidate-release-target"/*.elf; fi; [ "$base_rc" -eq 0 ] && [ "$candidate_rc" -eq 0 ]`

<details>
<summary>6 lines</summary>

```
BASE_RELEASE_RC=0
CANDIDATE_RELEASE_RC=0
   text	   data	    bss	    dec	    hex	filename
 151324	   1114	   2264	 154702	  25c4e	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/base-release-target/base-app.elf
 151420	   1114	   2264	 154798	  25cae	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/candidate-release-target/candidate-app.elf
<shellId: releasebuild completed with exit code 0>
```

</details>


---

<sub>15m 56s</sub>

### `bash`

**Build baseline and candidate bench firmware**

`$ set -u; root="$PWD"; scratch="$root/build-tmp/WO-2026-12-15-001-stage6"; export PATH="$HOME/.particle/toolchains/buildtools/1.1.1/bin:$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"; cd "$HOME/.particle/toolchains/deviceOS/6.6.0/main"; make -s PLATFORM=boron APPDIR="$scratch/base-app" TARGET_DIR="$scratch/base-bench-target" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="$scratch/base-bench-obj" 'EXTRA_CFLAGS=-frandom-seed=$$@ -DBUILD_PROFILE_BENCH=1' >"$scratch/base-bench-build.log" 2>&1; base_rc=$?; make -s PLATFORM=boron APPDIR="$scratch/candidate-app" TARGET_DIR="$scratch/candidate-bench-target" DEVICE_OS_PATH="$HOME/.particle/toolchains/deviceOS/6.6.0" BUILD_PATH_BASE="$scratch/candidate-bench-obj" 'EXTRA_CFLAGS=-frandom-seed=$$@ -DBUILD_PROFILE_BENCH=1' >"$scratch/candidate-bench-build.log" 2>&1; candidate_rc=$?; printf 'BASE_BENCH_RC=%s\nCANDIDATE_BENCH_RC=%s\n' "$base_rc" "$candidate_rc"; if [ "$base_rc" -eq 0 ] && [ "$candidate_rc" -eq 0 ]; then arm-none-eabi-size "$scratch/base-bench-target"/*.elf "$scratch/candidate-bench-target"/*.elf; fi; [ "$base_rc" -eq 0 ] && [ "$candidate_rc" -eq 0 ]`

<details>
<summary>6 lines</summary>

```
BASE_BENCH_RC=0
CANDIDATE_BENCH_RC=0
   text	   data	    bss	    dec	    hex	filename
 152296	   1114	   2512	 155922	  26112	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/base-bench-target/base-app.elf
 152392	   1114	   2512	 156018	  26172	/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/candidate-bench-target/candidate-app.elf
<shellId: benchbuild completed with exit code 0>
```

</details>


---

<sub>16m 5s</sub>

### Copilot

Both Device OS 6.6.0 Boron build profiles pass for baseline and candidate from fresh object roots. I’m now comparing warnings and proving the production call chain in the linked artifact and translation-unit objects.

---

<sub>16m 5s</sub>

### `bash`

**Compare firmware build warnings**

`$ scratch="$PWD/build-tmp/WO-2026-12-15-001-stage6"; for kind in release bench; do echo "[$kind baseline warnings]"; grep -E 'warning:|Warning:' "$scratch/base-$kind-build.log" || true; echo "[$kind candidate warnings]"; grep -E 'warning:|Warning:' "$scratch/candidate-$kind-build.log" || true; done`

<details>
<summary>25 lines</summary>

```
[release baseline warnings]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/base-app//src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/base-app//src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/base-app/lib/LocalTimeRK/src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/base-app/lib/LocalTimeRK/src/LocalTimeRK.cpp:1244:12: warning: unused variable 'origTime' [-Wunused-variable]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/base-app/lib/LocalTimeRK/src/LocalTimeRK.cpp:1255:12: warning: unused variable 'origTime' [-Wunused-variable]
[release candidate warnings]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/candidate-app//src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/candidate-app//src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/candidate-app/lib/LocalTimeRK/src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/candidate-app/lib/LocalTimeRK/src/LocalTimeRK.cpp:1244:12: warning: unused variable 'origTime' [-Wunused-variable]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/candidate-app/lib/LocalTimeRK/src/LocalTimeRK.cpp:1255:12: warning: unused variable 'origTime' [-Wunused-variable]
[bench baseline warnings]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/base-app//src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/base-app//src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/base-app/lib/LocalTimeRK/src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/base-app/lib/LocalTimeRK/src/LocalTimeRK.cpp:1244:12: warning: unused variable 'origTime' [-Wunused-variable]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/base-app/lib/LocalTimeRK/src/LocalTimeRK.cpp:1255:12: warning: unused variable 'origTime' [-Wunused-variable]
[bench candidate warnings]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/candidate-app//src/diagnostics/ConnectivityFailsafeTest.cpp:18:2: warning: #warning "CONNECTIVITY_FAILSAFE_TEST_MODE=0 (production timings enabled)" [-Wcpp]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/candidate-app//src/sensors/SensorManager.cpp:978:5: warning: "MUON_HAS_TMP112" is not defined, evaluates to 0 [-Wundef]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/candidate-app/lib/LocalTimeRK/src/LocalTimeRK.cpp:924:25: warning: suggest parentheses around '&&' within '||' [-Wparentheses]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/candidate-app/lib/LocalTimeRK/src/LocalTimeRK.cpp:1244:12: warning: unused variable 'origTime' [-Wunused-variable]
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/candidate-app/lib/LocalTimeRK/src/LocalTimeRK.cpp:1255:12: warning: unused variable 'origTime' [-Wunused-variable]
<shellId: 7 completed with exit code 0>
```

</details>


---

<sub>16m 5s</sub>

### `bash`

**Inspect linkage symbols**

`$ scratch="$PWD/build-tmp/WO-2026-12-15-001-stage6"; find "$scratch/candidate-release-obj" -type f \( -name 'PIRSensor.o' -o -name 'ReportPublisher.o' \) -print | sort; echo '[ELF symbols]'; arm-none-eabi-nm -C "$scratch/candidate-release-target/candidate-app.elf" | grep -E 'PIRSensor::reportFields|Clock::isTrusted|DailyBoundary::check|ReportPublisher|publishData'`

```
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/user/platform-13-m/candidate-app/src/cloud/ReportPublisher.o
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/user/platform-13-m/candidate-app/src/sensors/PIRSensor.o
[ELF symbols]
/bin/bash: arm-none-eabi-nm: command not found
<shellId: 6 completed with exit code 1>
```


---

<sub>16m 5s</sub>

### `bash`

**Inspect object references**

`$ scratch="$PWD/build-tmp/WO-2026-12-15-001-stage6"; pir=$(find "$scratch/candidate-release-obj" -type f -name 'PIRSensor.o' -print -quit); pub=$(find "$scratch/candidate-release-obj" -type f -name 'ReportPublisher.o' -print -quit); echo "PIR_OBJECT=$pir"; arm-none-eabi-nm -C "$pir" | grep -E 'PIRSensor::reportFields|Clock::isTrusted|DailyBoundary::check|SystemConfig::get_lastDailyCleanup'; echo "PUBLISHER_OBJECT=$pub"; arm-none-eabi-nm -C "$pub" | grep -E 'PIRSensor::reportFields|ISensor::reportFields|publishData'`

```
PIR_OBJECT=/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/user/platform-13-m/candidate-app/src/sensors/PIRSensor.o
/bin/bash: arm-none-eabi-nm: command not found
PUBLISHER_OBJECT=/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/user/platform-13-m/candidate-app/src/cloud/ReportPublisher.o
/bin/bash: arm-none-eabi-nm: command not found
<shellId: 8 completed with exit code 1>
```


---

<sub>16m 5s</sub>

### `bash`

**Disassemble report field calls**

`$ scratch="$PWD/build-tmp/WO-2026-12-15-001-stage6"; arm-none-eabi-objdump -Cd "$scratch/candidate-release-target/candidate-app.elf" | sed -n '/<PIRSensor::reportFields(char\*, unsigned int, unsigned char) const>:/,/^$/p' | grep -E 'PIRSensor::reportFields|Clock::isTrusted|DailyBoundary::check|SystemConfig::get_lastDailyCleanup|bl[[:space:]]'`

```
/bin/bash: arm-none-eabi-objdump: command not found
<shellId: 5 completed with exit code 1>
```


---

<sub>16m 5s</sub>

### `bash`

**Summarize final worktree changes**

`$ git --no-pager diff f240439 --numstat -- src/ tests/ docs/; echo '[status]'; git --no-pager status --short; echo '[fixture diff]'; git --no-pager diff -- tests/fixtures/report_payload_golden.txt; echo '[diff check]'; git --no-pager diff --check`

<details>
<summary>28 lines</summary>

```
6	0	docs/work-orders/WO-2026-12-15-001-no-daily-total-when-untrusted.md
31	0	docs/work-orders/WO-2026-12-15-001-stage6-copilot-dispatch.md
9	0	docs/work-orders/WO-2026-12-15-001-step0-report.md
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
[status]
 M src/sensors/PIRSensor.cpp
 M tests/occupancy_report_by_mode_test.cpp
 M tests/occupancy_report_by_mode_test.sh
 M tests/pir_sensor_lifecycle_test.sh
 M tests/pir_sensor_reset_totals_test.sh
 M tests/report_payload_fields_test.py
 M tests/report_payload_golden_test.cpp
 M tests/report_payload_golden_test.sh
 M tests/reset_wiring_test.sh
 M tests/sensor_wake_source_test.sh
?? tests/stubs/pir_lifecycle/ReportFieldsTime.cpp
[fixture diff]
[diff check]
<shellId: 9 completed with exit code 0>
```

</details>


---

<sub>16m 11s</sub>

### `bash`

**Inspect linked firmware symbols**

`$ export PATH="$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"; scratch="$PWD/build-tmp/WO-2026-12-15-001-stage6"; echo '[ELF symbols]'; arm-none-eabi-nm -C "$scratch/candidate-release-target/candidate-app.elf" | grep -E 'PIRSensor::reportFields|Clock::isTrusted|DailyBoundary::check|publishData'`

<details>
<summary>9 lines</summary>

```
[ELF symbols]
000bd2ec t _GLOBAL__sub_I__Z11publishDatax
000bcd8c T publishData(long long)
000c5410 T DailyBoundary::check(long long)
000c50c8 T Clock::isTrusted()
000bc044 T Cloud::publishDataToLedger(char const*)
000bfeec T PIRSensor::reportFields(char*, unsigned int, unsigned char) const
000d3dd0 t publishData(long long)::batteryContext
<shellId: 10 completed with exit code 0>
```

</details>


---

<sub>16m 11s</sub>

### `bash`

**Inspect firmware object references**

`$ export PATH="$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"; scratch="$PWD/build-tmp/WO-2026-12-15-001-stage6"; pir=$(find "$scratch/candidate-release-obj" -type f -name 'PIRSensor.o' -print -quit); pub=$(find "$scratch/candidate-release-obj" -type f -name 'ReportPublisher.o' -print -quit); echo "PIR_OBJECT=$pir"; arm-none-eabi-nm -C "$pir" | grep -E 'PIRSensor::reportFields|Clock::isTrusted|DailyBoundary::check|SystemConfig::get_lastDailyCleanup'; echo "PUBLISHER_OBJECT=$pub"; arm-none-eabi-nm -C "$pub" | grep -E 'publishData|SensorManager::activeSensor'`

<details>
<summary>12 lines</summary>

```
PIR_OBJECT=/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/user/platform-13-m/candidate-app/src/sensors/PIRSensor.o
         U SystemConfig::get_lastDailyCleanup()
         U DailyBoundary::check(long long)
         U Clock::isTrusted()
00000000 T PIRSensor::reportFields(char*, unsigned int, unsigned char) const
PUBLISHER_OBJECT=/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/user/platform-13-m/candidate-app/src/cloud/ReportPublisher.o
00000000 t _GLOBAL__sub_I__Z11publishDatax
00000000 T publishData(long long)
         U SensorManager::activeSensor()
         U Cloud::publishDataToLedger(char const*)
00000000 r publishData(long long)::batteryContext
<shellId: 12 completed with exit code 0>
```

</details>


---

<sub>16m 11s</sub>

### `bash`

**Verify report field call instructions**

`$ export PATH="$HOME/.particle/toolchains/gcc-arm/10.2.1/bin:$PATH"; scratch="$PWD/build-tmp/WO-2026-12-15-001-stage6"; arm-none-eabi-objdump -Cd "$scratch/candidate-release-target/candidate-app.elf" | sed -n '/<PIRSensor::reportFields(char\*, unsigned int, unsigned char) const>:/,/^$/p' | grep -E 'PIRSensor::reportFields|Clock::isTrusted|DailyBoundary::check|SystemConfig::get_lastDailyCleanup|bl[[:space:]]'`

<details>
<summary>23 lines</summary>

```
000bfeec <PIRSensor::reportFields(char*, unsigned int, unsigned char) const>:
   bfef6:	d137      	bne.n	bff68 <PIRSensor::reportFields(char*, unsigned int, unsigned char) const+0x7c>
   bfef8:	f7f7 fac9 	bl	b748e <CurrentReadings::get_occupied()>
   bfefc:	4a21      	ldr	r2, [pc, #132]	; (bff84 <PIRSensor::reportFields(char*, unsigned int, unsigned char) const+0x98>)
   bff04:	f008 ff52 	bl	c8dac <snprintf>
   bff08:	f00c fe2a 	bl	ccb60 <__fetch_global_Time()>
   bff0c:	f00c fdf6 	bl	ccafc <TimeClass::now()>
   bff16:	f005 fa7b 	bl	c5410 <DailyBoundary::check(long long)>
   bff1a:	f005 f8d5 	bl	c50c8 <Clock::isTrusted()>
   bff1e:	b308      	cbz	r0, bff64 <PIRSensor::reportFields(char*, unsigned int, unsigned char) const+0x78>
   bff24:	b993      	cbnz	r3, bff4c <PIRSensor::reportFields(char*, unsigned int, unsigned char) const+0x60>
   bff28:	f7f5 f886 	bl	b5038 <strlen>
   bff32:	f7f7 fca9 	bl	b7888 <CurrentReadings::get_totalOccupiedSeconds()>
   bff36:	4a14      	ldr	r2, [pc, #80]	; (bff88 <PIRSensor::reportFields(char*, unsigned int, unsigned char) const+0x9c>)
   bff4c:	f7f7 fae8 	bl	b7520 <SystemConfig::get_lastDailyCleanup()>
   bff50:	4b0e      	ldr	r3, [pc, #56]	; (bff8c <PIRSensor::reportFields(char*, unsigned int, unsigned char) const+0xa0>)
   bff62:	dae0      	bge.n	bff26 <PIRSensor::reportFields(char*, unsigned int, unsigned char) const+0x3a>
   bff68:	f7f7 fbf6 	bl	b7758 <CurrentReadings::get_hourlyCount()>
   bff6e:	f7f7 fbff 	bl	b7770 <CurrentReadings::get_dailyCount()>
   bff76:	4a06      	ldr	r2, [pc, #24]	; (bff90 <PIRSensor::reportFields(char*, unsigned int, unsigned char) const+0xa4>)
   bff7c:	f008 ff16 	bl	c8dac <snprintf>
   bff80:	e7f0      	b.n	bff64 <PIRSensor::reportFields(char*, unsigned int, unsigned char) const+0x78>
<shellId: 11 completed with exit code 0>
```

</details>


---

<sub>16m 11s</sub>

### `rg`

**activeSensor\\(\\)->reportFields**

`"activeSensor\(\)->reportFields" (src/cloud/ReportPublisher.cpp)`

```
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/cloud/ReportPublisher.cpp:100:  SensorManager::instance().activeSensor()->reportFields(sensorFields, sizeof(sensorFields), sensorMode);
```


---

<sub>16m 17s</sub>

### Copilot

Linkage is confirmed: the linked ELF contains all three symbols, `PIRSensor.o` has undefined references to the new owners, and disassembly shows direct calls from `PIRSensor::reportFields`; `ReportPublisher.cpp:100` remains the production call site. I’m removing only the two source-copy directories created for builds, as required.

---

<sub>16m 18s</sub>

### `bash`

**Remove build source copies and recheck scanner**

`$ rm -rf build-tmp/WO-2026-12-15-001-stage6/base-app build-tmp/WO-2026-12-15-001-stage6/candidate-app; echo '[remaining source dirs in this WO scratch]'; find build-tmp/WO-2026-12-15-001-stage6 -type d -name src -print; echo '[thermal recheck]'; python3 tests/thermal_coupling_structural_test.py`

<details>
<summary>76 lines</summary>

```
[remaining source dirs in this WO scratch]
build-tmp/WO-2026-12-15-001-stage6/candidate-bench-obj/wiring_globals/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/candidate-bench-obj/system-dynalib/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/candidate-bench-obj/platform/platform-13-m/MCU/nRF52840/src
build-tmp/WO-2026-12-15-001-stage6/candidate-bench-obj/rt-dynalib/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/candidate-bench-obj/nrf5_sdk/platform-13-m/nrf5_sdk/modules/nrfx/drivers/src
build-tmp/WO-2026-12-15-001-stage6/candidate-bench-obj/user/platform-13-m/candidate-app/PublishQueuePosixRK/src
build-tmp/WO-2026-12-15-001-stage6/candidate-bench-obj/user/platform-13-m/candidate-app/BackgroundPublishRK/src
build-tmp/WO-2026-12-15-001-stage6/candidate-bench-obj/user/platform-13-m/candidate-app/LocalTimeRK/src
build-tmp/WO-2026-12-15-001-stage6/candidate-bench-obj/user/platform-13-m/candidate-app/SequentialFileRK/src
build-tmp/WO-2026-12-15-001-stage6/candidate-bench-obj/user/platform-13-m/candidate-app/DeviceInfoLedger/src
build-tmp/WO-2026-12-15-001-stage6/candidate-bench-obj/user/platform-13-m/candidate-app/AB1805_RK/src
build-tmp/WO-2026-12-15-001-stage6/candidate-bench-obj/user/platform-13-m/candidate-app/StorageHelperRK/src
build-tmp/WO-2026-12-15-001-stage6/candidate-bench-obj/user/platform-13-m/candidate-app/src
build-tmp/WO-2026-12-15-001-stage6/candidate-bench-obj/wiring/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/candidate-bench-obj/hal-dynalib/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/candidate-bench-obj/communication-dynalib/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/candidate-bench-obj/services-dynalib/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/candidate-bench-target/obj/src
build-tmp/WO-2026-12-15-001-stage6/base-bench-target/obj/src
build-tmp/WO-2026-12-15-001-stage6/candidate-release-target/obj/src
build-tmp/WO-2026-12-15-001-stage6/base-bench-obj/wiring_globals/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/base-bench-obj/system-dynalib/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/base-bench-obj/platform/platform-13-m/MCU/nRF52840/src
build-tmp/WO-2026-12-15-001-stage6/base-bench-obj/rt-dynalib/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/base-bench-obj/nrf5_sdk/platform-13-m/nrf5_sdk/modules/nrfx/drivers/src
build-tmp/WO-2026-12-15-001-stage6/base-bench-obj/user/platform-13-m/base-app/PublishQueuePosixRK/src
build-tmp/WO-2026-12-15-001-stage6/base-bench-obj/user/platform-13-m/base-app/BackgroundPublishRK/src
build-tmp/WO-2026-12-15-001-stage6/base-bench-obj/user/platform-13-m/base-app/LocalTimeRK/src
build-tmp/WO-2026-12-15-001-stage6/base-bench-obj/user/platform-13-m/base-app/SequentialFileRK/src
build-tmp/WO-2026-12-15-001-stage6/base-bench-obj/user/platform-13-m/base-app/DeviceInfoLedger/src
build-tmp/WO-2026-12-15-001-stage6/base-bench-obj/user/platform-13-m/base-app/AB1805_RK/src
build-tmp/WO-2026-12-15-001-stage6/base-bench-obj/user/platform-13-m/base-app/StorageHelperRK/src
build-tmp/WO-2026-12-15-001-stage6/base-bench-obj/user/platform-13-m/base-app/src
build-tmp/WO-2026-12-15-001-stage6/base-bench-obj/wiring/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/base-bench-obj/hal-dynalib/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/base-bench-obj/communication-dynalib/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/base-bench-obj/services-dynalib/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/base-release-obj/wiring_globals/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/base-release-obj/system-dynalib/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/base-release-obj/platform/platform-13-m/MCU/nRF52840/src
build-tmp/WO-2026-12-15-001-stage6/base-release-obj/rt-dynalib/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/base-release-obj/nrf5_sdk/platform-13-m/nrf5_sdk/modules/nrfx/drivers/src
build-tmp/WO-2026-12-15-001-stage6/base-release-obj/user/platform-13-m/base-app/PublishQueuePosixRK/src
build-tmp/WO-2026-12-15-001-stage6/base-release-obj/user/platform-13-m/base-app/BackgroundPublishRK/src
build-tmp/WO-2026-12-15-001-stage6/base-release-obj/user/platform-13-m/base-app/LocalTimeRK/src
build-tmp/WO-2026-12-15-001-stage6/base-release-obj/user/platform-13-m/base-app/SequentialFileRK/src
build-tmp/WO-2026-12-15-001-stage6/base-release-obj/user/platform-13-m/base-app/DeviceInfoLedger/src
build-tmp/WO-2026-12-15-001-stage6/base-release-obj/user/platform-13-m/base-app/AB1805_RK/src
build-tmp/WO-2026-12-15-001-stage6/base-release-obj/user/platform-13-m/base-app/StorageHelperRK/src
build-tmp/WO-2026-12-15-001-stage6/base-release-obj/user/platform-13-m/base-app/src
build-tmp/WO-2026-12-15-001-stage6/base-release-obj/wiring/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/base-release-obj/hal-dynalib/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/base-release-obj/communication-dynalib/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/base-release-obj/services-dynalib/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/base-release-target/obj/src
build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/wiring_globals/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/system-dynalib/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/platform/platform-13-m/MCU/nRF52840/src
build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/rt-dynalib/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/nrf5_sdk/platform-13-m/nrf5_sdk/modules/nrfx/drivers/src
build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/user/platform-13-m/candidate-app/PublishQueuePosixRK/src
build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/user/platform-13-m/candidate-app/BackgroundPublishRK/src
build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/user/platform-13-m/candidate-app/LocalTimeRK/src
build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/user/platform-13-m/candidate-app/SequentialFileRK/src
build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/user/platform-13-m/candidate-app/DeviceInfoLedger/src
build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/user/platform-13-m/candidate-app/AB1805_RK/src
build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/user/platform-13-m/candidate-app/StorageHelperRK/src
build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/user/platform-13-m/candidate-app/src
build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/wiring/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/hal-dynalib/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/communication-dynalib/platform-13-m/src
build-tmp/WO-2026-12-15-001-stage6/candidate-release-obj/services-dynalib/platform-13-m/src
[thermal recheck]
FAIL: readTmp112TemperatureC() is referenced from outside SensorManager.h/.cpp: ['/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-09-001-stage6/basesrc/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-896/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/base/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/host-tree/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/work/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-895/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/base/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/new/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6-r2/copy/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-09-001-stage6/basesrc/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-896/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/base/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/host-tree/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/work/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-895/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/base/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/new/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6-r2/copy/src/sensors/SensorManager.h']
<shellId: cleanup completed with exit code 1>
```

</details>


---

<sub>16m 26s</sub>

### `bash`

**Capture final diff and status**

`$ git --no-pager diff f240439 --numstat -- src/ tests/ docs/; printf 'UNTRACKED_STUB_LINES='; wc -l < tests/stubs/pir_lifecycle/ReportFieldsTime.cpp; git --no-pager status --short`

<details>
<summary>26 lines</summary>

```
6	0	docs/work-orders/WO-2026-12-15-001-no-daily-total-when-untrusted.md
31	0	docs/work-orders/WO-2026-12-15-001-stage6-copilot-dispatch.md
9	0	docs/work-orders/WO-2026-12-15-001-step0-report.md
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
UNTRACKED_STUB_LINES=      15
 M src/sensors/PIRSensor.cpp
 M tests/occupancy_report_by_mode_test.cpp
 M tests/occupancy_report_by_mode_test.sh
 M tests/pir_sensor_lifecycle_test.sh
 M tests/pir_sensor_reset_totals_test.sh
 M tests/report_payload_fields_test.py
 M tests/report_payload_golden_test.cpp
 M tests/report_payload_golden_test.sh
 M tests/reset_wiring_test.sh
 M tests/sensor_wake_source_test.sh
?? tests/stubs/pir_lifecycle/ReportFieldsTime.cpp
<shellId: 13 completed with exit code 0>
```

</details>


---

<sub>16m 26s</sub>

### `bash`

**Check scratch for source copies**

`$ find build-tmp/WO-2026-12-15-001-stage6 -type f \( -name '*.cpp' -o -name '*.h' \) -print | head -20`

```

<shellId: 15 completed with exit code 0>
```


---

<sub>16m 26s</sub>

### `bash`

**Review final implementation diff**

`$ git --no-pager diff -- src/sensors/PIRSensor.cpp tests/report_payload_golden_test.sh tests/report_payload_fields_test.py tests/occupancy_report_by_mode_test.sh tests/pir_sensor_lifecycle_test.sh tests/pir_sensor_reset_totals_test.sh tests/reset_wiring_test.sh tests/sensor_wake_source_test.sh && git --no-pager diff --check`

<details>
<summary>167 lines</summary>

```diff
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
diff --git a/tests/occupancy_report_by_mode_test.sh b/tests/occupancy_report_by_mode_test.sh
index 5b0b176..19104d0 100644
--- a/tests/occupancy_report_by_mode_test.sh
+++ b/tests/occupancy_report_by_mode_test.sh
@@ -541,5 +541,9 @@ mutate_and_expect_failure "clamp without start < boundary" "close: (close 24|a s
   "if (start < boundary) closeAt" "closeAt"
 mutate_and_expect_failure "clamp with start <= boundary" "close: (close 24|a session with start == boundary)" "state/State_Common.h" \
   "if (start < boundary) closeAt" "if (start <= boundary) closeAt"
+mutate_and_expect_failure "daily total ignores clock trust" "daily report: untrusted" "sensors/PIRSensor.cpp" \
+  "Clock::isTrusted() && " ""
+mutate_and_expect_failure "daily total ignores overdue close" "daily report: overdue recovery" "sensors/PIRSensor.cpp" \
+  "closeCheck.due && " "false && "
 
 echo "occupancy_report_by_mode_test: clean run passed and all mutations detected"
diff --git a/tests/pir_sensor_lifecycle_test.sh b/tests/pir_sensor_lifecycle_test.sh
index ea6abd0..1a7a0c9 100755
--- a/tests/pir_sensor_lifecycle_test.sh
+++ b/tests/pir_sensor_lifecycle_test.sh
@@ -13,5 +13,6 @@ trap 'rm -rf "$work"' EXIT
 
 clang++ -std=c++17 -Wall -Wextra -pedantic \
   -I"$tests_dir/stubs/pir_lifecycle" -I"$src_dir" -I"$repo_root/src" \
-  "$tests_dir/pir_sensor_lifecycle_test.cpp" "$src_dir/sensors/PIRSensor.cpp" -o "$work/bin"
+  "$tests_dir/pir_sensor_lifecycle_test.cpp" "$src_dir/sensors/PIRSensor.cpp" \
+  "$tests_dir/stubs/pir_lifecycle/ReportFieldsTime.cpp" -o "$work/bin"
 "$work/bin"
diff --git a/tests/pir_sensor_reset_totals_test.sh b/tests/pir_sensor_reset_totals_test.sh
index 17cee57..a1a78e6 100755
--- a/tests/pir_sensor_reset_totals_test.sh
+++ b/tests/pir_sensor_reset_totals_test.sh
@@ -23,7 +23,8 @@ calls = re.findall(r"current\.(set_\w+\([^)]*\));", b)
 open(sys.argv[2], "w").write("\n".join(c for c in calls if "lastCountTime" not in c) + "\n")
 PY
   c++ -std=c++17 -Wall -Wextra -pedantic -I"$tests_dir/stubs/pir_lifecycle" -I"$s" -I"$repo_root/src" \
-    "$tests_dir/pir_sensor_reset_totals_test.cpp" "$s/sensors/PIRSensor.cpp" -o "$work/bin"
+    "$tests_dir/pir_sensor_reset_totals_test.cpp" "$s/sensors/PIRSensor.cpp" \
+    "$tests_dir/stubs/pir_lifecycle/ReportFieldsTime.cpp" -o "$work/bin"
   "$work/bin" "$work/central.txt" || return 1
   # WO-2026-10-15-002: every resetTotals( outside its declarations and the PIR definition is a caller,
   # and the only callers are the daily close and the hourly COUNTING reset.
diff --git a/tests/report_payload_fields_test.py b/tests/report_payload_fields_test.py
index e5a148d..d419159 100644
--- a/tests/report_payload_fields_test.py
+++ b/tests/report_payload_fields_test.py
@@ -103,8 +103,15 @@ def formats(text, pir_text):
     common = common[:-len("%s}")] + ',"timestamp":%lu000}'
     prefixes = [p.replace('\\"', '"') for p in
                 re.findall(r'snprintf\(out, len, "((?:[^"\\]|\\.)*)"', pir_text)]
+    daily = re.search(
+        r'snprintf\(out \+ strlen\(out\), len - strlen\(out\), "((?:[^"\\]|\\.)*)"',
+        pir_text,
+    )
     if len(prefixes) != 2 or common.count('"%s":%i') != 2:
         sys.exit("EXTRACT_FAILED: expected 2 sensor field formats and 2 keyed %%i slots")
+    if not daily:
+        sys.exit("EXTRACT_FAILED: conditional dailyoccupancy format not found")
+    prefixes[0] += daily.group(1).replace('\\"', '"')
     out = []
     for prefix, keys in zip(prefixes, (("alerts", "resets"), ("resets", "alerts"))):
         slots = iter(keys)
@@ -176,9 +183,17 @@ def main():
         check(isinstance(parsed.get(VC_KEY), float),
               "%s: %r parses as an unquoted JSON number" % (name, VC_KEY))
 
-        untrusted = json.loads(rendered.replace(',"timestamp":%s000' % WORST_VALUE["timestamp"], ""))
-        check("timestamp" not in untrusted and list(untrusted) == [k for k in parsed if k != "timestamp"],
-              "%s: untrusted payload is valid JSON, has no timestamp and keeps every other key in order" % name)
+        untrusted_text = rendered.replace(',"timestamp":%s000' % WORST_VALUE["timestamp"], "")
+        if name == "occupancy":
+            untrusted_text = re.sub(r'"dailyoccupancy":\d+,', "", untrusted_text, count=1)
+        untrusted = json.loads(untrusted_text)
+        expected_untrusted = [k for k in parsed if k != "timestamp" and
+                              not (name == "occupancy" and k == "dailyoccupancy")]
+        check("timestamp" not in untrusted and list(untrusted) == expected_untrusted,
+              "%s: untrusted payload is valid JSON and omits only trust-gated fields" % name)
+        if name == "occupancy":
+            check("occupancy" in untrusted and "dailyoccupancy" not in untrusted,
+                  "occupancy: untrusted payload keeps occupancy and omits dailyoccupancy")
 
         string_keys = sorted(k for k, v in parsed.items() if isinstance(v, str))
         check(string_keys == ["key1"],
@@ -215,6 +230,11 @@ def main():
           "vc comes from SensorManager::cachedBatteryVoltage()")
     check("float vc = 0.0f;" in body,
           "vc starts at 0.0f, so an implausible or unsampled cell voltage publishes 0.00")
+    pir_text = open(PIR).read()
+    check("Clock::isTrusted() && !(closeCheck.due &&" in pir_text,
+          "dailyoccupancy requires a trusted clock and checks an overdue boundary")
+    check("SystemConfig::get_lastDailyCleanup() + 90000 < closeCheck.boundary" in pir_text,
+          "dailyoccupancy uses the accepted 25 h missed-close margin")
 
     print("")
     if failures:
diff --git a/tests/report_payload_golden_test.sh b/tests/report_payload_golden_test.sh
index 78e782a..2dd8a4a 100644
--- a/tests/report_payload_golden_test.sh
+++ b/tests/report_payload_golden_test.sh
@@ -87,8 +87,9 @@ mutate() {
   # $1 = label, $2 = python expression building (old, new) from the source text,
   # $3 = file to mutate: gen_publish_region.inc (default), gen_active_sensor.inc or sensors/PIRSensor.cpp
   local label="$1" file="${3:-gen_publish_region.inc}" dir="$work/mut_${1//[^a-z0-9]/_}"
-  mkdir -p "$dir/sensors"
+  mkdir -p "$dir/sensors" "$dir/time"
   cp "$work/real/"*.inc "$dir/"
+  cp "$repo_root/src/time/Clock.h" "$repo_root/src/time/DailyBoundary.h" "$dir/time/"
   local from="$work/real/$file"
   [[ "$file" == sensors/* ]] && from="$repo_root/src/$file"
   python3 - "$from" "$dir/$file" "$2" <<'PY'
@@ -125,6 +126,8 @@ mutate "PIR hourly/daily swapped" '(
   "CurrentReadings::get_dailyCount(), CurrentReadings::get_hourlyCount()"
 )' sensors/PIRSensor.cpp
 mutate "PIR dailyoccupancy not in minutes" '("/ 60UL", "/ 30UL")' sensors/PIRSensor.cpp
+mutate "PIR dailyoccupancy ignores clock trust" '("Clock::isTrusted() && ", "")' sensors/PIRSensor.cpp
+mutate "PIR dailyoccupancy ignores overdue close" '("closeCheck.due && ", "false && ")' sensors/PIRSensor.cpp
 mutate "activeSensor null on closed boot" '("if (_sensor) return _sensor;", "return _sensor;")' gen_active_sensor.inc
 mutate "activeSensor skips PIR fallback" '(": SensorFactory::createSensor(SensorType::PIR);", ": nullptr;")' gen_active_sensor.inc
 mutate "activeSensor consults factory over built sensor" '("if (_sensor) return _sensor;", "")' gen_active_sensor.inc
diff --git a/tests/reset_wiring_test.sh b/tests/reset_wiring_test.sh
index f67ea4b..e622023 100644
--- a/tests/reset_wiring_test.sh
+++ b/tests/reset_wiring_test.sh
@@ -50,7 +50,8 @@ for f in ("MyPersistentData.h", "persist/CurrentReadings.h"):
 print("ok: initialize() keeps the full reset; both declarations default to true")
 PY
 c++ -std=c++17 -Wall -Wextra -I"$work" -I"$tests_dir/stubs/pir_lifecycle" -I"$src_dir" -I"$repo_root/src" \
-  "$tests_dir/reset_wiring_test.cpp" "$src_dir/sensors/PIRSensor.cpp" -o "$work/bin"
+  "$tests_dir/reset_wiring_test.cpp" "$src_dir/sensors/PIRSensor.cpp" \
+  "$tests_dir/stubs/pir_lifecycle/ReportFieldsTime.cpp" -o "$work/bin"
 "$work/bin"
 [[ -n "${RESET_WIRING_SRC_DIR:-}" ]] && exit 0
 mutant() {  # $1 label, $2 expected failing text, then (file under src/, old, new) triples
diff --git a/tests/sensor_wake_source_test.sh b/tests/sensor_wake_source_test.sh
index c6b219c..669472c 100644
--- a/tests/sensor_wake_source_test.sh
+++ b/tests/sensor_wake_source_test.sh
@@ -29,7 +29,8 @@ i = mgr.index("ISensor* SensorManager::activeSensor() {")
 open(f"{out}/gen_active_sensor.inc", "w").write(mgr[i:mgr.index("\n}\n", i) + 3])
 PY
 c++ -std=c++17 -Wall -Wextra -I"$work" -I"$tests_dir/stubs/pir_lifecycle" -I"$src_dir" -I"$repo_root/src" \
-  "$tests_dir/sensor_wake_source_test.cpp" "$src_dir/sensors/PIRSensor.cpp" -o "$work/bin"
+  "$tests_dir/sensor_wake_source_test.cpp" "$src_dir/sensors/PIRSensor.cpp" \
+  "$tests_dir/stubs/pir_lifecycle/ReportFieldsTime.cpp" -o "$work/bin"
 "$work/bin"
 [[ -n "${WAKE_SRC_DIR:-}" ]] && exit 0
 mutant() {  # $1 label, then (file under src/, old, new) triples
<shellId: 14 completed with exit code 0>
```

</details>


---

<sub>16m 36s</sub>

### Copilot

**Implemented** WO-2026-12-15-001 using GPT-5.6 Sol (`gpt-5.6-sol`), medium reasoning. `dailyoccupancy` is now omitted for untrusted clocks and overdue recovery reports; `occupancy` remains present and counting mode is byte-identical. Added a 15-line host linkage stub; golden fixture unchanged.

**Verification**
- Required tests pass; both trust-check and overdue-check mutants fail as intended.
- Full host suite: **136/137**. Sole failure: `thermal_coupling_structural_test.py`, caused by pre-existing source copies under older `build-tmp/` directories. This WO’s source copies were removed.
- Device OS 6.6.0 Boron builds:
  - Release baseline/candidate: **151324/1114/2264** → **151420/1114/2264**
  - Bench baseline/candidate: **152296/1114/2512** → **152392/1114/2512**
  - No new warnings.
- ELF/object linkage confirms `PIRSensor::reportFields` calls `Clock::isTrusted`, `DailyBoundary::check`, and `SystemConfig::get_lastDailyCleanup`; production call remains `ReportPublisher.cpp:100`.
- `src/` budget: **8 added, 3 removed; net +5**.
- `git diff --check`: clean.
- Work remains uncommitted; no push, merge, release, flash, rebase, reset, checkout, switch, or stash performed.

---

<sub>Generated by [GitHub Copilot CLI](https://github.com/features/copilot/cli)</sub>
