AGENT: Copilot · MODEL: gpt-5.6-sol (standard tier) · REASONING: medium
AUTHORIZATION SCOPE: in this checkout (branch `wo/2026-12-29-001-muon-m1`), edit `src/device_pinout.h`, `src/device_pinout.cpp` and the one `pinMode(BUTTON_PIN, ...)` line in `src/state/State_Sleep.cpp`; edit a host test only if an existing one needs it; run host tests and local Device OS 6.6.0 builds; write scratch files only under `build-tmp/WO-2026-12-29-001-stage6-fix/` / NOT authorized: git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, network access, editing any other file or any other line of `State_Sleep.cpp`, deleting anything you didn't create (including `build-tmp/` itself).

# Stage 6 fix: WO-2026-12-29-001, the button pull-up is lost after the first wake

Base of this fix: the Stage 6 commit at HEAD. WO base: `f9b3dae`. Binding spec: the WO, "Change" item 2 (`BUTTON_PIN` = D3, `INPUT_PULLUP`, no carrier pull-up).

## Finding (controller)
`src/state/State_Sleep.cpp:910` runs `pinMode(BUTTON_PIN, INPUT)` after every ULP wake. On rtl872x that sets no pull, and neither `hal_interrupt_attach` nor the GPIO wake source adds one. On msom, D3 therefore floats from the first wake on.

## Do
One definition of the button's pin mode per platform (a compile-time constant in `device_pinout.h` is suggested), used by both `initializePinModes()` and the line in `State_Sleep.cpp`. msom: `INPUT_PULLUP`; every other platform: `INPUT`, as now. The separate `#if` block this replaces in `initializePinModes()` goes, with any `#line` that only served it. Then check there is no other place that reconfigures `BUTTON_PIN`.

## Budget
`src/`: hard cap **+40 net** against `f9b3dae` (now +39; this should lower it). Above +40: stop and report.

## Verify (report the real output)
1. Host suite, `N/N`, with the interpreter line.
2. Boron release build from `f9b3dae` and from your tree, **from the same directory path**, fresh `BUILD_PATH_BASE` each: byte-identical, SHA-256. If not, stop and report.
3. msom release build: size, SHA-256, no new `src/` warning. Show from the disassembly that both button `pinMode` calls pass `INPUT_PULLUP`.
4. `git diff f9b3dae --numstat -- src/ tests/`.

## Report
Model and reasoning level used, commands and results, deviations. List any `#line` directive you keep and why. Leave everything uncommitted. Remove your scratch except `.bin`/`.elf`.
