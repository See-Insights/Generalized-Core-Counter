UNDER REVIEW: wo/2026-12-03-001-clock-carry-days @ 47ba3909b70d46e801cc7ba502c6e661a247e278
1 Low (tests), 1 Low (build acceptance); 0 High, 0 Medium.

**VERIFIED WITH FIXES**

HEAD matched the full SHA before and after verification. No firmware behavior defect found. All 2,114 tracked files remained byte-identical; reviewer-created scratch artifacts were removed, preserving the controller’s log.

| # | Judgment | Evidence |
|---|---|---|
| 1. Scope | PASS | `src/time/ClockTrust.h:363` adds the constant; `:366` uses it; `src/time/Clock.cpp:158` updates the comment. These are the complete source changes. Resync cadence, correction threshold, latch, wake verdict, plausibility and consumer call sites are unchanged. |
| 2. Withdrawal | PASS | A seven-day carry cannot survive any named rejection: live oscillator latch (`Clock.cpp:161`, durable withdrawal at `:367`); correction beyond ±60 s (`ClockTrust.h:369`, cache/persistence update at `Clock.cpp:417`); failed RTC arm (`Generalized-Core-Counter.cpp:753`); implausible now/stamp, future stamp or zero stamp (`Clock.cpp:160`, `ClockTrust.h:366`). A fresh live sync can independently supply trust, intentionally unchanged. |
| 3. Arithmetic | PASS | `ClockTrust.h:363` computes 604800 using `long long`; predicate operands are `int64_t`. The ARM `time_t` cache is eight bytes; `Time.now()` is promoted before subtraction. Production plausibility checks restrict both epochs to 2024–2035, so reachable subtraction cannot overflow. Age 604799 passes; 604800 fails. Searches across `src/`, `lib/`, `tests/` found no remaining 24-hour carry dependency: `kMaxSyncAgeMs` still controls resync/live freshness at `ClockTrust.h:94`, `:112`, `:286`, `:298`; `syncAgeSec` remains telemetry. |
| 4. Consumers | PASS | Reviewed `DailyBoundary.cpp:34`, `LedgerClient.cpp:132`, `State_Sleep.cpp:502`, `:575`, `:1072`, `:1159`, `ConnectivityFailsafe.cpp:240`, and `Generalized-Core-Counter.cpp:372`. Opening, closing and cleanup can occur minutes early/late under the accepted drift. During continuous carry, the cleanup stamp suppresses repeat consumption (`DailyBoundary.cpp:42`); due cleanup precedes night sleep (`State_Sleep.cpp:506`). Report alignment remains bounded; ledger waits use millis; failsafe timing retains its opening/cadence guards. The early boot-storm check precedes carry evaluation. |
| 5. HIBERNATE | PASS | `State_Sleep.cpp:519` targets the next opening, with the existing 546-minute clamp and HIBERNATE duration at `:703`. Wake follows the carried clock’s opening time, including its accepted offset. Short residual sleeps use the existing fallback (`HibernateEligibility.cpp:39`). Expiry at seven days returns subsequent decisions to Unknown. Failed RTC arms still revoke before cache evaluation; no new interaction found. |
| 6. Assertions | PASS | Predicate rows at `clock_trust_carry_test.cpp:34` and cache rows at `clock_trust_carry_test.sh:143` cover 24 h+1 s, 7 d−1 s, 7 d and 7 d+1 s. Existing rejection/correction assertions remain. The old-expression mutation at `:267` fails. No old 24-hour `kAge` remains. Both unchanged C++ tests passed separately. |
| 7. Budget/build/linkage | FAIL — warning clause only | Source +3/−2 = **net +1**, within cap +6. One fresh Device OS 6.6.0 Boron build succeeded. Text/data/bss **151236/1114/2256**, each delta zero against the supplied base. Linkage passed as detailed below. The requested absence of `src/` warnings was not achieved; finding 2. |
| 8. Suite/mutations | PASS | Final results **135/135**; all **29** built-in carry mutations caught; all six requested independent mutations caught by both predicate and cache tests. The script’s printed count is stale; finding 1. |

`nm -SC` and `objdump -dC` confirmed `isClockTrusted()` at **0xc4e34**, size **0xcc**, and its load from **0xc4efc**, containing **0x00093a80 = 604800**. The signed comparison implements `<`. Both carry helpers are inlined; neither has a separate symbol. `Clock::isTrusted()`, `Clock::openness()` and production callers reach this code. The fresh `Clock.o` independently contains the same constant and comparison.

Findings requiring resolution:

1. **Low — tests**, `tests/clock_trust_carry_test.sh:314`: adding the new mutation increased execution to **29**, but the success message still reports **28**. This misstates verification evidence; all 29 actually passed. **Smallest fix:** change the printed count to 29.
2. **Low — build acceptance**, `src/diagnostics/ConnectivityFailsafeTest.cpp:18` and `src/sensors/SensorManager.cpp:978`: the default build emits the production-mode `#warning` and an undefined `MUON_HAS_TMP112` warning. Thus item 7’s literal warning-free requirement fails. Both warnings, plus three vendored-library warnings, exactly match the supplied base log; none originates in the changed clock files. **Smallest scope-preserving resolution:** explicitly accept these unchanged baseline diagnostics in the build criterion. Otherwise, warning cleanup needs separate authorization beyond this constant-only WO.

| Independent mutation | Classification | Caught by predicate test | Caught by cache test |
|---|---|---|---|
| Carry age → 6 days | Plausibly accidental | `clock_trust_carry_test.cpp:35` | `.sh:144`, 7 d−1 s |
| Carry age → 8 days | Plausibly accidental | `.cpp:36`, `:37` | `.sh:145`, 7 d |
| `<` → `<=` | Plausibly accidental | `.cpp:36` | `.sh:145` |
| Restore old 24-hour expression | Plausibly accidental | `.cpp:34`, `:35` | `.sh:143` |
| Drop `nowEpoch >= lastSyncEpoch` | Plausibly accidental | `.cpp:32` | `.sh:148` |
| Drop `!faultSeen` | Plausibly accidental | `.cpp:30`, `:64` | `.sh:151` |

All six mutants compiled and failed runtime assertions; the unmodified controls passed.

Documented limits:

- Accepted drift, telemetry offset and unflushed grant persistence are not findings.
- HIBERNATE default remains off. No flashing or bench testing occurred.
- Constructed evasions of structural/extraction tooling remain documented limits.

Known gaps:

- Physical RTC drift, persistence across power loss, and multi-night wake behavior remain for the specified bench run.
- “Out of window” means failed RTC arms, per the earlier ruling (`WO-2026-11-05-007-stage6-copilot-report.md:14`). `HibernateCycle.cpp:68` has no separate `abs(sleepErrorSec)` tolerance; this is unchanged.

**Interpreters/results:** **135/135 (sh via zsh, py via python3)**, without `-I`. The byte-identical scratch-copy run initially returned 131/135 because four Git-history checks resolved paths relative to the copy. Those four and two related Git-dependent checks passed when rerun from the actual worktree. Additionally, `clock_trust_test.cpp` and `clock_rtc_writeback_test.cpp` passed with `c++ -std=c++17 -Wall -Wextra -pedantic`.

**Actual run configuration:** Codex CLI **0.154.0**, model **gpt-6-astra**, reasoning **xhigh**, confirmed in the run log header.