UNDER REVIEW: wo/2026-12-15-001-daily-total-untrusted @ 04c0f4e12d114a5ddbd5256607a5cf24b2d87022
Findings: src — 0; tests/build — 0; docs — 0.

**VERIFIED**

HEAD is `c02b1fb26587714e2523f55afd40bb91c8ef84fd`; subsequent commits add only documentation. The required `src/tests` diff is empty. Both requested review diffs were examined. Source budget: **+8/−3, net +5**, within cap.

Model actually configured, confirmed in the session log: **gpt-6-astra, high**, Codex CLI 0.174.0.
Interpreter: **`.sh` via zsh 5.9; `.py` via python3 3.15.2.**

1. **PASS — round 1 Medium fixed**, `src/sensors/PIRSensor.cpp:29`.
   The single boundary result controls emission exactly as Amendment 2 requires. With real `PIRSensor.cpp`, `DailyBoundary.cpp`, and `LocalTimeRK`, the 86331-second transition produces `"occupancy":1,`, with one trust query inside `check()`.
   The exact `d842cce` sensor source instead emits `"dailyoccupancy":1438,` and fails both transition assertions. No remaining bypass of the amended untrusted/overdue gate was found inside `reportFields`.

2. **PASS — boundary trust signal**, `src/time/DailyBoundary.cpp:26`.
   Untrusted checks return boundary 0. Trusted boundary calculations stayed positive across **45,000 cases**, including DST transitions, timezone extremes, and close 24.
   Near-zero epochs cannot satisfy production trust: Device OS 6.6.0 `hal/src/nRF52840/rtc_hal.cpp:88` requires time later than 2018-01-01 for `Time.isValid()`.
   Future cleanup stamps make `due=true` but permit emission under the specified predicate; zero cleanup omits the total, as accepted.

3. **PASS — predicate, types, JSON, flow**, `src/sensors/PIRSensor.cpp:30`, `src/cloud/ReportPublisher.cpp:99`, `src/state/State_Report.cpp:65`.
   Margins **86398/89998/90000** emit; recovery **691198** omits. Hibernate recovery, post-cleanup zero, and same-day blips retain the expected behavior. Reporting still precedes cleanup.
   ARM compile-time assertions confirm signed 64-bit `time_t`, addition, and boundary type. Both fragment shapes retain their trailing comma; maximum occupancy fragment is **40 bytes plus NUL**, fitting 48. Counting output remains unchanged.

4. **PASS — side effects**, `src/sensors/PIRSensor.cpp:26`, `src/time/DailyBoundary.cpp:34`.
   `reportFields` remains `const`, adds no state writes or logging, and makes one `DailyBoundary::check` call. That check contains one trust query. ARM `nm -u -C` confirms **no `Clock::isTrusted` reference in `PIRSensor.o`**.

5. **PASS — tests**, `tests/occupancy_report_by_mode_test.cpp:857`, `tests/report_payload_golden_test.cpp:101`.
   Clean-copy suite: **136 passed, 0 failed, 1 accepted skip** (`release_title.sh`). All three named tests passed, including **190 golden vectors**; the thermal structural test passed.
   Both C++ tests compile the real sensor implementation. The transition regression passes on the candidate and fails against round 1.

All six independent mutants compiled and failed runtime assertions:

| Mutant | Result | Detecting case |
|---|---|---|
| Drop `boundary != 0` | Killed | Untrusted/transition |
| Drop overdue check | Killed | Recovery |
| 90000 → 86400 | Killed | 89998/90000 margins |
| `<` → `>` | Killed | Normal close/recovery |
| Always emit — entire guard replaced | Killed | Untrusted/recovery |
| Never emit | Killed | Normal/after-cleanup/blip |

6. **PASS — linkage and build**, `src/cloud/ReportPublisher.cpp:100`.
   Fresh local Device OS 6.6.0 Boron release: **151420/1114/2264** text/data/bss; fresh `f240439` baseline: **151324/1114/2264**. Separate fresh `BUILD_PATH_BASE` directories; all five warning diagnostics match: **no new warnings**.
   Symbolized ELF `nm` confirms `publishData`, `PIRSensor::reportFields`, `DailyBoundary::check`, and `Clock::isTrusted`; source callers and object references establish the production chain.

[Verification record](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage7-r2/verified-candidate/verification.json) and the source-hash-named ELF are retained under authorized scratch. Temporary copies were removed. I edited no tracked files; the concurrent documentation edit and pre-existing artifacts were preserved. No network or device operations occurred.