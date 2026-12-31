AGENT: Copilot · MODEL: gpt-5.6-sol (standard tier) · REASONING: medium
AUTHORIZATION SCOPE: in this checkout (branch `wo/2026-12-29-001-muon-m1`), edit `src/device_pinout.h`, `src/device_pinout.cpp` and `src/Generalized-Core-Counter.cpp`; edit a host test only if an existing one needs it; run host tests and local Device OS builds (6.6.0 boron, 6.6.1 msom); write scratch files only under `build-tmp/wo-2026-12-29-001-amendment2/` / NOT authorized: git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, network access, editing any other file, adding compiler flags to a build to make a comparison pass, exporting `GIT_DIR` or `GIT_WORK_TREE`, deleting anything you didn't create (including `build-tmp/` itself).

# Stage 6 fix: WO-2026-12-29-001, Amendment 2

Binding spec: the WO, "Amendment 2" (it replaces the earlier Boron byte-identical criterion). Base of this fix: HEAD. WO base: `f9b3dae`.

## Do
1. Remove all eight `#line` directives this WO added (`f9b3dae` has none in `src/`), and any `#if`/`#else` scaffolding that only served them.
2. `WATCHDOG_DONE_PIN = D5` once, outside the platform `#if`. Its position in the file can change the Boron data layout: place it so that the Boron image passes the check below (keeping the base's definition order is the likely way).
3. Change nothing else in behaviour, on either platform.

## Budget
`src/`: hard cap +40 net against `f9b3dae` (now +39; this should lower it).

## Verify (report the real output)
1. Host suite `N/N`, from a plain `git clone` in your scratch directory with your changes copied in, with the interpreter line.
2. Boron release build on 6.6.0 of `f9b3dae` and of your tree, from the same directory path, fresh `BUILD_PATH_BASE` each. Compare the disassembly and the bytes. The only differences allowed are constants derived from `__LINE__`, apart from the GNU build ID and the module's SHA-256 and CRC, which follow from any change. **If anything else differs, stop and report it.**
3. msom release build on 6.6.1: size, SHA-256, no new warning against base.
4. `git diff f9b3dae --numstat -- src/ tests/`.

## Report
Model and reasoning level used, commands and results, deviations. Leave everything uncommitted. Remove your scratch except `.bin`/`.elf`.
