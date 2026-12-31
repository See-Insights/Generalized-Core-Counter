# WO-2026-12-29-001: M-SoM bring-up (Muon and M.2 SoM Breakout v1.0), milestone M1: boot, count, report, ULP sleep

**Author:** architect, 29 Dec 2026 · **Status:** APPROVED (Chip, 29 Dec 2026, Stage 5) · **Release:** none (bench only; not in v50.4) · **Origin:** the Singapore Boron bench can no longer register on Singtel (BRN404X is a North America device); Chip needs a local Singapore bench on M-SoMs. **Bench hardware (Chip, 29 Dec):** an M.2 SoM Breakout Board v1.0 is the first target; a Muon later. **Bench SoM: M524** (Chip, 29 Dec; LTE Cat 1 on SingTel and StarHub). The M635e that was fitted is LTE-M/2G (no NB-IoT). Also on hand: an M.2 SoM Eval Board v1.1 with M524 and B404 SoMs.
**Base:** `main` after the v50.4 tag · **Branch:** `wo/2026-12-29-001-muon-m1`.
**Workflow:** `AI_DEVELOPMENT_WORKFLOW.md` §3 Stages 5–8; §4; §6.
**Agents (§5):**
- Stage 6: **Copilot, standard model, medium reasoning.**
- Stage 7: **Codex, top model, medium.** The change is platform-guarded pin mapping; the main risk is touching the Boron build.
- Claude Code resolves the model IDs at dispatch.

Step 0 is done (Claude Code, 29 Dec, read-only; record: `WO-2026-12-29-001-step0-report.md`). The architect spot-checked `device_pinout.cpp:41-45`, `:66-80`, `:83-89` and `Generalized-Core-Counter.cpp:295`.

## Budget
- **`src/`: +25 net target, hard cap +40.** Above +40, stop and report.
- **The Boron build must not change:** that is the test that M1 can't affect the fleet. Criterion as amended by ruling 2 below: identical code and data; only build fingerprints differ.

## Architect rulings (31 Dec 2026)
1. **Device OS 6.6.1:** the msom bench image builds on 6.6.1, and installing that toolchain is part of this WO. The Boron stays on 6.6.0 here; the Boron fleet moves to 6.6.1 in its own release with its own soak (v50.5 if breadcrumb 28 forces one, otherwise after GA).
2. **Boron check:** "identical code and data; only build fingerprints differ" is accepted, **provided the closing record lists the differing byte ranges and shows they are only the build fingerprint and module trailer (checksum or hash).** The ranges and the proof are in `WO-2026-12-29-001-stage6-controller-check.md`.

## Amendment 2 (architect, Stage 8 read, 31 Dec 2026)
1. Remove every `#line` directive added by this WO.
2. `WATCHDOG_DONE_PIN = D5` appears once, outside the platform `#if`.
3. The Boron criterion (Budget, "Tests and builds" and ruling 2) is replaced by: **the Boron image differs from base only in `__LINE__`-derived constants.** Each differing byte range is listed in the controller check and shown to map to a line number. If anything else differs, stop.
4. Fix round: Copilot (standard, medium), Stage 6; `src/` cap +40. Then the controller re-runs the suite, the msom build on 6.6.1 and the Boron proof. No second Codex round.

**Stage 8 (architect, 31 Dec): PASS on `f6213c6`.** Boron criterion as accepted: "differs from base only in `__LINE__`-derived constants, the build ID and the module trailer". PR held until the Muon bench passes. See `WO-2026-12-29-001-closing-record.md`.

## Plain goal
GCC boots on an M-SoM on the Singapore bench (the Breakout Board first, the Muon with the same build), counts the exerciser, reports, and sleeps in ULTRA_LOW_POWER. Nothing more. HIBERNATE, the charger and thermal protection, the external watchdog and CI come later, each on its own.

## Change (all under `#if PLATFORM_ID == PLATFORM_MSOM`, in `device_pinout.cpp` unless stated)
One pin map for every M-SoM board, using plain SoM pins that both boards bring out. No board flag unless Step 0 shows the two boards can't share a map.
1. **Sensor pins on the 40-pin header:** `intPin` = D2 (header 11), `disableModule` = D26 (35), `ledPower` = D6 (12). Not the SPI pins: that bus is shared with the Muon's I/O expander and Ethernet chip.
2. **Button:** `BUTTON_PIN` = D3 (header 36), configured `INPUT_PULLUP` (no carrier pull-up on a Muon).
3. **No status LED:** `BLUE_LED` = `PIN_INVALID`. On a Muon, D7 switches the auxiliary 3V3/5V rail that feeds the header, so driving it as an LED would cut the sensor's power.
4. **No RTC interrupt pin:** on msom, bind the AM18x5 without `interruptPin(WKP)` (`Generalized-Core-Counter.cpp:295`). WKP is the PMIC interrupt on a Muon. `WAKEUP_PIN` = `PIN_INVALID`.
5. **TMP36:** not used on msom (A4 is the Ethernet interrupt); the on-board TMP112A at 0x48 is already auto-detected.
6. **Unchanged:** everything on Boron; all power, sleep, HIBERNATE (already off on msom), cellular and reporting code.

## Step 0 addendum (Claude Code, read-only, before Stage 6; 10 lines or fewer)
1. **Breakout v1.0 pins:** are D2, D3, D6 and D26 brought out on its headers, and is anything on the board already wired to them (LED, button, PMIC, SD card)? What does D7 do on the breakout?
2. **No RTC on the breakout:** does it have an AM1805? If not, confirm GCC boots without a reset loop when the AM18x5 bind fails (`PreBindRtc`, `ExternalRtc::ensureBound` with `AUTO_CLOCK_SOURCE_INTERNAL_ON_FAIL`, `ExternalWatchdog.init` failing), and that clock trust then comes from cloud syncs only (as on Trail02).
3. **Power on the breakout:** PMIC and fuel gauge present? Same MAX17043 as the Muon? How it's powered (USB-C, LiPo).
4. **SoM choice for Singapore:** M635 (LTE-M/2G, global; no NB-IoT) versus M524 (Cat 1, APAC). Which is the safer bench SoM on Singtel? Both build as `msom`. (The B404 is a B-SoM, `bsom`, North America LTE-M: out of scope.)

## Before Stage 6 (Copilot confirms, in its transcript)
- Every use of `BLUE_LED`, `WAKEUP_PIN` and `TMP36_SENSE_PIN` is safe with `PIN_INVALID` on msom (no `attachInterrupt`, no wake-source add on an invalid pin). File:line for each.

## Tests and builds
- Host suite green.
- **Boron (Device OS 6.6.0):** release build from this branch and from its base; code and data identical, only the build fingerprint and module trailer may differ (ruling 2). Both SHA-256 values and the differing byte ranges recorded.
- **msom:** a local Device OS **6.6.1** build succeeds with no new warnings (ruling 1). CI for msom is a later WO.

## Chip's setup (not code; before the bench)
1. A new Particle product for the M-SoM bench (msom platform; 42131 is Boron-only), with a default-settings ledger copied from 42131 and the Ubidots webhook shared to it.
2. The SoM set up once at setup.particle.io (on a Muon this also turns on PMIC detection and the header power rail).
3. Power as the board requires (Muon: USB-C PD; breakout: per Step 0 addendum item 3); indoors only (no thermal charge cut-off yet).
4. Jumpers: exerciser output to D2, ground to GND (on the Muon: header pins 11 and 9; **on the breakout: header pin 28 (D2) and pin 9 (GND)**); check the exerciser's output is 3.3 V.
   - **Exerciser supply on the breakout:** main (always-on) 3V3, not the D23 aux rail. The 60-way header has **no** always-on 3V3 pin: pin 8 is 3V3_AUX (v1.0 schematic). Take 3V3 from the test point marked **3V3**, or give the exerciser its own supply.

## Bench (Singapore, Breakout v1.0 first, USB flash of a local msom build)
Pass: boots without a reset loop; reports arrive on Singtel; the header stays powered through ULP sleep; it wakes on both an exerciser pulse and the timer; on an undisturbed day, `dailyoccupancy` lands in 453–464 min.

## Non-goals
HIBERNATE on msom; charger and thermal protection; whether the Muon's AM1805 can reset or power-cut the board (external watchdog and failsafe power-off); network standby; Wi-Fi and Ethernet; msom CI and release pipeline.

## Rollback
Delete the branch. Boron is untouched by construction.
