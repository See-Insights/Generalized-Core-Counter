UNDER REVIEW: wo/2026-12-15-001-daily-total-untrusted @ d842cceb73a82848a8d63ef482804da17b775672
Findings: src — 1 Medium, 1 Low; docs — 1 Low; tests/build — 0 separate defects.

**NOT VERIFIED — recovery can still emit a stale daily total during a trust transition.**

HEAD verified as `4ca06180710255196972572fe95dc322ce181188`; its only committed difference from the reviewed SHA is the dispatch file. Source change: +8/−3, net +5, within the +8 cap.

Model actually configured, confirmed in the session log: **gpt-6-astra, high**, Codex CLI 0.174.0.
Interpreter: **`.sh` via zsh 5.9; `.py` via python3 3.15.2.**

1. **PASS — amended predicate and types**, `src/sensors/PIRSensor.cpp:27`.
   The expression matches Amendment 1 item 2; `occupancy` remains present and counting-mode formatting is unchanged. ARM compile-time assertions confirmed signed 64-bit `time_t`, signed 64-bit addition/comparison, and matching `boundary` type: no 32-bit overflow in `+90000`. Zero cleanup omits the first due close as accepted.

2. **PASS — JSON and capacity**, `src/sensors/PIRSensor.cpp:29`, `src/cloud/ReportPublisher.cpp:99`.
   Both shapes end with a comma. The longest fragment, using `UINT32_MAX / 60 = 71582788`, is **40 bytes plus NUL**, fitting 48. The first write terminates safely, so the `strlen` append has sufficient space. Caller composition parses correctly; the format test’s worst-case occupancy payload is 238 bytes including NUL, within 256.

3. **FAIL — Medium: trust-transition recovery leak**, [PIRSensor.cpp:30](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/sensors/PIRSensor.cpp:30), `src/time/DailyBoundary.cpp:34`.
   When the boundary check observes untrusted time, it returns `{due=false, boundary=0}`. If cloud sync completes before the following `Clock::isTrusted()`, that check returns true and the stale total is emitted.
   Reproduced with real `PIRSensor.cpp`, real `DailyBoundary.cpp`, and real `LocalTimeRK`: `86331` stored seconds produced `"occupancy":1,"dailyoccupancy":1438,`. A separate full-publisher probe emitted the stale total without a timestamp.
   **Required correction:** ensure the boundary result was evaluated under trusted time before permitting the total; add this transition as a behavioral regression test.
   Stable-flow checks passed: normal close gaps **86398**, DST **89998/90000**, Dev-09 recovery **691198**, hibernate wake, post-cleanup zero, and same-day blips.
   Repeated checks are **not guaranteed identical**: crossing close changed `due=false` to `true` and advanced the boundary. Reporting precedes cleanup at `State_Report.cpp:65–79`. Session reports use this same path; startup diagnostics are separate, and queued retries reuse payload bytes.

4. **FAIL — Low: literal “no state writes” requirement**, `src/time/Clock.cpp:212`.
   `Clock::isTrusted()` refreshes `cachedTimeSyncedLastMs` while connected. This is an existing RAM-cache side effect, not a persistent/session-state write. The architect should explicitly accept this exception.
   The sensor method remains `const`; these calls add no logging and execute on the application thread, not in the ISR. Cost includes another local-time conversion/String copies and connected system-thread queries; this is not a pure, allocation-free query.

5. **NOT VERIFIED — complete suite; targeted checks PASS**, `tests/report_payload_golden_test.cpp:97`, `tests/occupancy_report_by_mode_test.cpp:99`.
   **136 passed, 0 failed, 1 skipped** from the clean candidate copy after correcting its Git context. `thermal_coupling_structural_test.py` passed.
   `release_title.sh:26` was skipped because its fixture commits and branch switch exceed the explicit authorization; the requested exception was not received.
   All three named tests passed, including **190 golden vectors**. The C++ tests compile real `reportFields`; the Python test checks extracted formats/schema.
   `ReportFieldsTime.cpp:5` supplies only dependency defaults. The four stub-link additions and golden-test header-copy change preserve real sensor compilation. Existing boundary stubs do not exercise finding 3.

All six independent scratch mutants compiled and failed targeted runtime assertions in `occupancy_report_by_mode_test.cpp:846`:

| Mutant | Result | Detecting case |
|---|---|---|
| Drop trust check | Killed | Untrusted/blip |
| Drop overdue check | Killed | Recovery |
| 90000 → 86400 | Killed | 25-hour close |
| `<` → `>` | Killed | Normal close/recovery |
| Always emit | Killed | Untrusted/recovery |
| Never emit | Killed | Normal/after-cleanup/blip |

6. **PASS — linkage/build**, `src/cloud/ReportPublisher.cpp:100`.
   Fresh local Device OS 6.6.0 Boron release build: **151420/1114/2264** text/data/bss; fresh baseline: **151324/1114/2264**. All five warning diagnostics matched: **no new warnings**.
   Separate fresh `BUILD_PATH_BASE` directories were used under the authorized scratch directory. Symbolized ELF `nm` confirmed `PIRSensor::reportFields`, `DailyBoundary::check(long long)`, and `Clock::isTrusted`; the PIR object references both dependencies.

7. **FAIL — Low: field optionality undocumented**, `docs/reference/alert-codes.md:65`.
   Add that `dailyoccupancy` may be absent under the amended conditions. `docs/FIELD_MEANINGS_REFERENCE.md:3` describes logging, and `docs/API.md:5` describes REST/ledger relationships; neither currently defines this webhook field list.

Tracked files remained unchanged. Only scratch artifacts created by this review were removed; pre-existing files were preserved. No network or device operations occurred.