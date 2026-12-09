UNDER REVIEW: wo/2026-12-07-001-untrusted-report-stamp @ adf2512c1dcfc0026f2371b9eb533d0bddc33d02
Findings: 1 Medium (src); 0 High; 0 Low; 0 additional findings (tests/docs/tooling).

**NOT VERIFIED. F1 remains open.** Trust can expire after the first check and recover through a sync before the second check. Both checks then pass despite an intervening untrusted clock sample. This requires the architect’s ruling; this is the last review round.

| Requirement | Judgment | Evidence |
|---|---|---|
| 1. F1 closed for all interleavings | **FAIL** | `src/cloud/ReportPublisher.cpp:66`, `:67`, `:68`, `:108`: endpoint trust checks miss an intervening expiry followed by sync. |
| 2. Trusted payload unchanged | **PASS** | `src/cloud/ReportPublisher.cpp:105`, `:110`: all 190 trusted records match base `09b1d95` byte for byte, including overrides, lengths and flags. |
| 3. Single-transition tests catch either missing check | **PASS** | `tests/report_payload_golden_test.cpp:188`: independent after-only and before-only mutants compile and fail the corresponding transition cases in all three modes. |
| 4. Budget, fresh build and linkage | **PASS** | `src/cloud/ReportPublisher.cpp:66`, `:108`: net **+4** source lines; fresh Device OS 6.6.0 Boron build succeeds; both checks appear in the linked ELF. |

**F1 — Medium: two true endpoints do not establish trust during sampling.**

The seven-day carry expires at the strict boundary in [ClockTrust.h:366](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/time/ClockTrust.h:366). A fresh sync can immediately restore trust through [Clock.cpp:488](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/time/Clock.cpp:488).

A deterministic host probe compiled the extracted production publisher, production trust composition and actual trust predicates. It reproduced:

1. Carry stamp `1790600000`; first check at epoch `1791204799` returns **true**.
2. Before `Time.now()` samples, the clock reaches `1791204800`: carry age is exactly seven days, so trust is **false**.
3. A system-thread sync corrects the clock to `1791204920` and records a fresh sync.
4. The final check returns **true**. Occupancy publishes **`"timestamp":1791204800000`**, the untrusted sample.

The probe also placed expiry before `Time.minute()` and the sync between `Time.minute()` and `Time.second()`. Counting/measurement published **`1791201598000`**, incorporating the untrusted minute sample. Expiry before the second read likewise escaped suppression.

Across those placements, **seven cases violated the payload contract**; the probe exited nonzero. Device OS 6.6.0 independently samples `now()` inside `minute()` and `second()` (`wiring/src/spark_wiring_time.cpp:145`, `:158`); its sync handler sets the clock before updating sync metadata (`communication/src/timesyncmanager.h:38`).

Amendment 1’s prescribed checks are implemented, but they do not satisfy the dispatch’s stronger interleaving requirement. The architect must resolve that gap and require an expiry→sync regression case.

**Independent mutation results**

Every mutant compiled; detection below means executable assertions failed.

| Scratch mutation | Result |
|---|---|
| Check only after sampling | Caught: false→true, all three modes |
| Check only before sampling | Caught: true→false, all three modes |
| Replace `&&` with `||` | Caught: both directions, all three modes |
| Always omit timestamp | Caught: trusted payload assertions |
| Never omit timestamp | Caught: untrusted payload assertions |

**Build and linkage**

- Previously nonexistent `BUILD_PATH_BASE`: authorized scratch directory’s `obj-release`.
- **text/data/bss: 151348/1114/2256**, matching the controller; all five warning diagnostics match.
- ELF: `publishData(long long)` at `0xbcd60`; first trust call at `0xbcd6e`, before the clock reads.
- Saved first result gates the second trust call at `0xbce44`; branches at `0xbce42` and `0xbce48` skip timestamp formatting. The reporting caller reaches the function at `0xc3252`.
- Object `nm` independently confirms the `Clock::isTrusted()` dependency.

**Interpreter/tests:** `.sh` via **zsh 5.9**; `.py` via **Python 3.15.2**. All **131/131 `*_test` entries verified**, plus three helper entries completed. Six initial copy-environment failures passed after correcting copied executable permissions or rerunning Git-root-dependent checks unchanged in the checkout. Thermal passed in the isolated copy. `release_title.sh` was not rerun because it creates commits and branches, outside authorization; no independent 135/135 claim is made.

**Model/reasoning:** dispatch specifies **gpt-6-astra / high**. Actual backend identity and reasoning configuration are not exposed in-session and cannot be independently attested.

HEAD remained `f7426a90b001b7924e9ac7d19d3968cfa5763848`. `git diff adf2512 HEAD --stat` confirms only the dispatch file changed: **1 file, 23 insertions**. All 2,141 tracked files remained hash-identical. Existing untracked files were untouched; only this review’s scratch directory was removed.