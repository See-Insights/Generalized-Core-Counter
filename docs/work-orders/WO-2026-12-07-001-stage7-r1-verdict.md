UNDER REVIEW: wo/2026-12-07-001-untrusted-report-stamp @ 3517d2fb05578c566db4d563f3c447a12da41b0a
0 High; 1 Medium (src); 0 findings (tests/docs/tooling); 0 Low.

**NOT VERIFIED.** A cloud sync during report construction can cause an untrusted timestamp captured earlier in the call to be published.

| # | Judgment | Evidence |
|---|---|---|
| 1. Scope and goal | **FAIL — F1** | Only the timestamp member changed. Steady-untrusted counting, occupancy, measurement and overrides omit it, but `src/cloud/ReportPublisher.cpp:66` captures time before the trust check at `:107`. |
| 2. Trusted bytes and boundary | **PASS** | Base/change match across all 190 golden vectors and 1,806 additional truncation cases. Partial timestamp members and missing closing braces remain byte-identical. At `ReportPublisher.cpp:106`, ARM32 `ULONG_MAX` needs 27 bytes including NUL; capacity is 32. |
| 3. Untrusted JSON/order | **PASS for production sensor values** | Actual emitted payloads preserve fields/order across all three modes and overrides (`ReportPublisher.cpp:109`). Independent parsing passed 184 vectors; six pre-existing nonfinite-temperature stress vectors remain invalid, described below. |
| 4. Consumers and trust call | **FAIL — F1; consumers PASS** | Queue storage/replay copies opaque bytes (`lib/PublishQueuePosixRK/src/PublishQueuePosixRK.cpp:116`, `:331`). Response handling reads HTTP codes (`ReportPublisher.cpp:309`). Daily/occupancy bookkeeping does not parse the payload. Trust refreshes cached sync state (`src/time/Clock.cpp:212`), enabling F1. |
| 5. Docs | **PASS** | `docs/counting/v50-parity-spec.md:273` matches WO Change 5, including Chip and the date. |
| 6. Tests and mutations | **PASS, with limits below** | All 135 suite entries verified; all eight independent mutations caught by executable golden checks (`tests/report_payload_golden_test.cpp:177`). |
| 7. Budget/build/linkage | **PASS** | `git diff 09b1d95 --numstat -- src`: +5/−2, net **+3**. Fresh Device OS 6.6.0 Boron build passed; conditional behavior is reachable in the linked ELF. |

**F1 — Medium (src): trust is checked after the timestamp was captured.**

At [ReportPublisher.cpp:66](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/cloud/ReportPublisher.cpp:66), `Time.now()` is saved while the clock can be untrusted. A system-thread cloud sync can then correct the clock before [the check at line 107](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/cloud/ReportPublisher.cpp:107). That check accepts the **old saved value**.

An extracted-production-body probe reproduced this in all three modes: capture epoch `946686434` while untrusted, complete a sync to `1791200000`, then evaluate trust. Occupancy publishes `"timestamp":946686434000`; counting/measurement publish `946684799000`. This retains the out-of-range timestamp failure the WO intends to prevent. Device OS’s `timesyncmanager.h:38` and `system_cloud_internal.cpp:648` establish the asynchronous correction path.

**Smallest fix:** capture trust immediately before sampling the timestamp and require both that captured trust and the final trust check. Add false→true and true→false regression cases. A scratch-only candidate added one net line, omitted timestamps in all six transition probes, and preserved all 190 golden vectors. No fix was applied to tracked files.

The only production override caller is `src/state/State_Report.cpp:65`; `DailyBoundary::check()` gates its boundary calculation on trust (`src/time/DailyBoundary.cpp:34`). A trusted→untrusted transition before the publisher’s check correctly suppresses that override.

**Mutation results.** Every mutant compiled; “caught” means runtime assertion failure for golden, structural rejection for fields. The `Time.isValid()` probe supplied a true validity stub independently of false trust.

| Mutation | Classification | Golden | Fields |
|---|---|---|---|
| Condition inverted | Plausibly accidental | Caught | Caught |
| `Time.isValid()` replaces trust | Plausibly accidental | Caught | Caught |
| Comma outside conditional member | Plausibly accidental | Caught | Caught |
| `stampOverride` bypasses condition | Plausibly accidental | Caught | Caught |
| Timestamp always kept | Plausibly accidental | Caught | Caught |
| Timestamp always omitted | Plausibly accidental | Caught | Caught |
| Partial timestamp member retained | Plausibly accidental | Caught | Survived |
| Sensor fields lost when untrusted | Plausibly accidental | Caught | Survived |

**Build and linkage evidence.**

- Fresh `BUILD_PATH_BASE`: authorized scratch directory’s previously nonexistent `obj-release`.
- Fresh change: **text 151340, data 1114, bss 2256**. Existing Stage 6 base ELF: **151308/1114/2256**; text delta **+32**.
- All five compiler warning diagnostics match the baseline: two in `src/`, three in vendored code. No new source warning.
- ELF `nm`: `publishData(long long)` at `0x000bcd60`; `Clock::isTrusted()` at `0x000c4ff8`.
- ELF disassembly: reporting caller branches to `publishData` at `0xc324a`; trust call at `0xbce3e`; conditional branch at `0xbce42` skips timestamp formatting; queue call at `0xbcf0c`. Object `nm` also confirms the trust dependency.

**Documented limits — not findings.**

- Arrival-time stamping, no later re-stamping, and identical-timestamp overwrite behavior remain accepted under Chip’s Step 0 ruling; no webhook change.
- Fields-test JSON is synthesized by deleting its expected timestamp (`tests/report_payload_fields_test.py:179`), so it alone misses the last two mutations. Golden catches both.
- Golden’s truncated-vector branch checks only absence of the full `timestamp` substring (`tests/report_payload_golden_test.cpp:183`). Independent byte comparisons and JSON parsing supplemented it here.
- Constructed tooling evasions remain outside finding counts; none was needed for F1.

**Known gaps.**

- Six existing NaN/Inf temperature stress vectors produce invalid JSON. Production temperature acquisition bounds/falls back before reporting (`src/sensors/SensorManager.cpp:984`, `:1059`); this change introduces no difference there.
- Offline exerciser analysis skips timestamp-free reports by default (`tools/exerciser_baseline.py:41`); its test explicitly expects that behavior. Device consumers do not depend on the payload timestamp.
- No flashing, bench run, network access, or independent repetition of Chip’s Ubidots proof.

**Interpreter/suite:** **135/135 verified**, `.sh` via **zsh 5.9**, `.py` via **python3 3.15.2**. The byte-identical scratch-tree run passed 131; four Git-root-dependent structural tests passed when rerun unchanged in the checkout. The checkout’s documented thermal scan contamination reproduced; that test passed in the isolated copy.

**Model/reasoning:** dispatch specifies `gpt-6-astra` / `high`; actual backend model metadata is not exposed in-session.

HEAD was checked before and after review. All 2,134 copied tracked files remained byte-identical. Tracked files are unchanged; only this review’s scratch directory was removed.