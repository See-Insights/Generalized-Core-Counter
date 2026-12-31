AGENT: Copilot · MODEL: gpt-5.6-sol (standard tier; probed accepted 29 Dec 2026, Copilot CLI) · REASONING: medium
AUTHORIZATION SCOPE: in this checkout (branch `wo/2026-12-29-001-muon-m1`), edit `src/device_pinout.cpp`, `src/device_pinout.h` and `src/Generalized-Core-Counter.cpp`; edit or add host tests under `tests/` only if an existing test needs it; run host tests and local Device OS 6.6.0 builds (boron and msom); write scratch files only under `build-tmp/WO-2026-12-29-001-stage6/` / NOT authorized: git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, network access, editing any other file (see item 3 for the one exception), deleting anything you didn't create (including `build-tmp/` itself).

# Stage 6 dispatch: WO-2026-12-29-001, M-SoM M1 (boot, count, report, ULP sleep)

**Binding spec:** `docs/work-orders/WO-2026-12-29-001-muon-m1-bring-up.md` ("Change" items 1-6, "Budget", "Before Stage 6", "Tests and builds"). Step 0 and addendum: `WO-2026-12-29-001-step0-report.md`. Base: `main` `f9b3dae` (v50.4); `src/` on this branch still equals it.

## Do
1. Implement "Change" items 1-6. Every change is under `#if PLATFORM_ID == PLATFORM_MSOM`; what Boron compiles must not change.
2. In your report, give the "Before Stage 6" confirmation: every use of `BLUE_LED`, `WAKEUP_PIN` and `TMP36_SENSE_PIN` with `PIN_INVALID` on msom, file:line and why it is safe (read the Device OS 6.6.0 HAL where safety depends on it). Include `signalLED*`, `initializePinModes()` and the TMP36 fallback read in `SensorManager.cpp`: the breakout has no TMP112A, so say what temperature it will report and what it logs, and how often.
3. If one of those uses is unsafe, you may add the smallest msom-guarded guard at that use (this is the one exception to the file list). Report it as a deviation.

## Budget
`src/`: **+25 net target, hard cap +40** (`git diff f9b3dae --numstat -- src/`). Above +40: stop and report. Do not compress code to fit.

## Verify (run, report the real output)
1. Full host suite (`.sh` via zsh, `.py` via python3): report `N/N`. Run it with no copy of `src/` under `build-tmp/`; if a copy from another WO makes `thermal_coupling_structural_test.py` fail, say so and don't delete it.
2. **Boron byte-identity.** Build the Boron release from `f9b3dae` (`git archive f9b3dae`) and from your working tree. Both must be built **from the same directory path** (populate it, build, save the `.bin`, replace its contents, build again) with a fresh `BUILD_PATH_BASE` each time, so paths cannot differ. Report both sizes and SHA-256. If they differ, stop and report where (`cmp`, `nm --size-sort`); do not paper over it.
3. **msom** local Device OS 6.6.0 release build (`PLATFORM=msom`), fresh `BUILD_PATH_BASE`, for the tree and for `f9b3dae`: sizes, SHA-256 of yours, and any warning from `src/` that the base does not have.
4. Linkage: on the symbolised msom ELF, show the msom pin values took effect (`nm`/`objdump` of `intPin`, `disableModule`, `ledPower`, `BUTTON_PIN`, `BLUE_LED`, `WAKEUP_PIN`) and that `interruptPin` is not applied to the RTC configuration on msom.

Build command (AI_DEVELOPMENT_WORKFLOW.md §3, "local toolchain build"): `PATH` with `~/.particle/toolchains/buildtools/1.1.1/bin` and `gcc-arm/10.2.1/bin`; `make -s PLATFORM=<boron|msom> APPDIR=<copy> TARGET_DIR=<copy>/localbuild DEVICE_OS_PATH=~/.particle/toolchains/deviceOS/6.6.0 BUILD_PATH_BASE=<fresh>` in `deviceOS/6.6.0/main`.

If the change cannot be made as specified, stop and report; do not redesign.

## Report
Model and reasoning level actually used; `git diff f9b3dae --numstat -- src/ tests/`; each command with its result and the interpreter line; any deviation. Leave everything uncommitted. Remove your own scratch directory except the built `.bin` and `.elf` files.
