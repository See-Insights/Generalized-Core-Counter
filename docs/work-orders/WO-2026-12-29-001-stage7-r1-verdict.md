UNDER REVIEW: wo/2026-12-29-001-muon-m1 @ ac77f76a272ff6550ac38fe69eef176c3274d7c2
Findings: 0 High; 2 Medium (tests); 1 Low (src diagnostics).

**VERDICT: VERIFIED WITH FIXES.** No source-behavior defect found.

HEAD checked before and after: `1e38e7dc7318ec5dd85aeea1b029f10ae2c51349`; only the dispatch document follows the reviewed commit.
Model/reasoning: dispatch specifies **gpt-6-astra / medium**; actual backend model/effort metadata is not exposed for independent confirmation.
Interpreter: **137/137, `.sh` via zsh 5.9, `.py` via python3 3.15.2**, from a fresh plain clone with history; no `GIT_DIR`/`GIT_WORK_TREE` export.

- **F1 — Medium, tests:** Missing msom pinout coverage. Removing its pull-up (`src/device_pinout.h:67`) and changing D2→D4 (`src/device_pinout.cpp:81`) each survive **137/137** and a fresh msom build. Add platform-specific assertions against the real pinout and initialization.
- **F2 — Medium, tests:** The post-wake pull-up regression survives **137/137** and a fresh msom build. [SleepExecutionFakes.h:37](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/stubs/sleep_teardown/SleepExecutionFakes.h:37) fixes the mode to `INPUT`; [s2_hibernate_normalise.py:60](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/s2_hibernate_normalise.py:60) and `:81` normalize away the distinction. Add msom wake-behavior coverage requiring `INPUT_PULLUP`.
- **F3 — Low, diagnostics:** [device_pinout.cpp:107](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/device_pinout.cpp:107), `device_pinout.h:71`, and `Generalized-Core-Counter.cpp:304` preserve baseline logical coordinates, not current physical lines. An ARM-preprocessor probe at physical line **111** reports **85**, even displaying the wrong source excerpt. Document the mapping while preserving the accepted Boron identity requirement. No hidden executable change was found.

1. **WO items 1–6 — PASS**, with the necessary item-2 correction to sleep code:

| Item | Evidence |
|---|---|
| 1: Sensor map | D2/D26/D6: `src/device_pinout.cpp:81` |
| 2: Button | D3 and `INPUT_PULLUP`: `device_pinout.cpp:48`, `device_pinout.h:67` |
| 3: No status LED | `PIN_INVALID`: `device_pinout.cpp:49` |
| 4: No RTC interrupt | No interrupt pin in msom binding; invalid wake pin: `Generalized-Core-Counter.cpp:296`, `device_pinout.cpp:50` |
| 5: No TMP36 | Invalid sense pin; TMP112A autodetection remains: `device_pinout.cpp:35`, `sensors/SensorManager.cpp:966` |
| 6: Otherwise unchanged | Sole sleep edit is `State_Sleep.cpp:910`; necessary to preserve item 2 after wake. All other power/cellular/reporting code is unchanged. |

The GPIO lifecycle audit found:
- **D3:** initialization `device_pinout.cpp:111`; interrupt attachments `Generalized-Core-Counter.cpp:1075` and `State_Sleep.cpp:967`; wake sources `State_Sleep.cpp:754,854`; post-wake mode `:910`. Those are the only application button mode-setting sites.
- **D2:** pull-down/attach at `PIRSensor.h:41,50`; detach at `:143`; wake configuration at `State_Sleep.cpp:755,855`; temporary input reset at `:911`; pull-down/attachment restored at `PIRSensor.h:161,166`.
- **D26/D6:** output setup and active-low control at `PIRSensor.h:42,143,159`, `SensorManager.cpp:363`, and `Generalized-Core-Counter.cpp:644`. Neither is an interrupt or wake source. Daytime naps retain sensor power; night shutdown remains unchanged.

2. **Pin conflicts — PASS by source review.** D2/D3 overlap SPI1 clock/select and Serial1 RTS/CTS, but neither interface is started by production application/library code. msom has one I²C interface on D0/D1, shared with PMIC/fuel gauge; no Wire1 ownership. Cellular uses separate NCP pins. D6/D26 have no competing active owner; D5 is declared but unused, and RTC watchdog-pin configuration remains invalid. Evidence: Device OS 6.6.1 `hal/src/msom/pinmap_defines.h:72`, `hal_platform_config.h:12`, `hal/src/rtl872x/usart_hal.cpp:550`; application `device_pinout.cpp:60`. Carrier wiring assessment uses the supplied Step-0/addendum.

3. **`PIN_INVALID` — PASS.** LED setup/write/read uses (`device_pinout.cpp:113,125,146,169`) safely no-op/read LOW. Wake-pin initialization (`:112`) safely no-ops; RTC interrupt/wake configuration is absent on msom, with remaining sleep uses Boron-guarded (`State_Sleep.cpp:689`). TMP36 calls (`SensorManager.cpp:1035,1041`) return zero before ADC access. Device OS guards: `wiring_globals/src/spark_wiring_gpio.cpp:41,113,183`. Without TMP112A, prior-temperature/25°C fallback and its warning are acceptable for M1; `measuredThisCall` remains false (`SensorManager.cpp:1058`).

4. **ULP sleep/wake — PASS by source/binary analysis; bench NOT VERIFIED.** D2 RISING, D3 FALLING and timer are configured (`State_Sleep.cpp:753,769`). The 32,760-second night clamp fits Device OS’s 32,767,933-ms limit. Sleep GPIO configuration and bundled ROM disassembly confirm falling-edge pull-up/rising-edge pull-down behavior (`bootloader/prebootloader/src/rtl872x/part1/sleep_handler.cpp:129`). No source-level bench blocker found; actual power retention, Singtel reporting and occupancy totals remain unmeasured.

5. **Boron identity — PASS; physical diagnostic locations — FAIL (F3).** Plain release builds used the same `APPDIR`, separate fresh `BUILD_PATH_BASE`s, Device OS 6.6.0 and gcc-arm 10.2.1, without seed/debug overrides. Both binaries are **152,618 bytes**.

| Zero-based inclusive range | Bytes | Verified meaning |
|---|---:|---|
| 151444–151463 | 20 | GNU build ID, matching each ELF’s `readelf -n` |
| 152580–152611 | 32 | Module SHA-256 |
| 152614–152617 | 4 | Module CRC-32 |

Base SHA-256: `7a5b727c785019753f8d9899b3d5266e44edd1a927d3ebad3226bf4680bd998a`
Candidate SHA-256: `116476870b944a70dc2fa10c23c316b533729e46b6559405cebb9fddb8ae7665`
Exactly **56 bytes** differ. Disassembly and symbol addresses/sizes match. Both trailers recompute correctly; substituting the base build ID and recomputing the candidate trailer produces byte identity.

6. **Tests — FAIL coverage requirements (F1/F2).** RTC structural changes correctly check both configurations (`tests/external_rtc_structural_test.py:34`); the watchdog test now rejects a watchdog pin in either configuration (`external_watchdog_feed_test.py:32`). Sleep normalization/stubs preserve Boron equivalence but leave msom behavior untested.

| Requested mutation | Observed result |
|---|---|
| Drop msom pull-up | **SURVIVES:** 137/137; fresh msom build passes |
| Restore post-wake `INPUT` | **SURVIVES:** 137/137; fresh msom build passes |
| Restore msom `interruptPin(WKP)` | **CAUGHT:** `external_rtc_structural_test.py`; watchdog test passes |
| Change msom sensor D2→D4 | **SURVIVES:** 137/137; fresh msom build passes |
| Remove Boron `#else` binding branch | **CAUGHT:** RTC structural test; watchdog test additionally aborts on its missing mutation anchor |

The two RTC mutants used the two targeted RTC/watchdog tests; survivors received full suites. None of the three survivors is caught only by building.

7. **Linkage/build/retirement — PASS.** Fresh msom 6.6.1 build: **147,456 bytes**, SHA-256 `fcb9bde04558f80bd99a96d3088b724dcb72af0c2ed3ad8d33c6bc290366f158`; text/data/bss **143190/1076/5452**. Same seven warnings as base; Boron likewise retains its five warnings. Production callers at `Generalized-Core-Counter.cpp:296,486`, `SensorManager.cpp:301`, and `State_Sleep.cpp:1267` correspond to linked `setup`, `initializePinModes`, PIR methods and `handleSleepingState`; disassembly confirms inlined binding/wake behavior. No interface was retired without replacement. Budget: **+39 net src**, cap +40; tests +14 net.

Tracked files and HEAD are unchanged; the pre-existing untracked verdict was untouched. Temporary copies/build objects were removed. [Reviewed ELFs and provenance](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/wo-2026-12-29-001-stage7-r1/reviewed-elf) remain for reproducibility.