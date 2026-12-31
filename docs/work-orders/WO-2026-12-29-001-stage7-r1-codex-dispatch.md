AGENT: Codex · MODEL: gpt-6-astra (top tier, per the WO; Codex CLI 0.174.0) · REASONING: medium
AUTHORIZATION SCOPE: read the repository and the installed toolchains under ~/.particle; run host tests (zsh for .sh, python3 for .py); local Device OS 6.6.0 (boron) and 6.6.1 (msom) builds; scratch `build-tmp/wo-2026-12-29-001-stage7-r1/` (create it; use only that) for clones, mutation copies and builds / Not authorized: editing any tracked file (mutate copies), commits, pushes, branch changes, `git checkout` or `git restore` of tracked files in this repository, exporting `GIT_DIR` or `GIT_WORK_TREE` (an earlier run did and the tests wrote commits into the real repository), network access, flashing, deleting anything you did not create (including `build-tmp/`).
UNDER REVIEW: wo/2026-12-29-001-muon-m1 @ ac77f76a272ff6550ac38fe69eef176c3274d7c2
TIME-BOX: 90 minutes from dispatch. ROUND 1 OF AT MOST 2; three-level verdicts (VERIFIED, VERIFIED WITH FIXES, NOT VERIFIED), AI_DEVELOPMENT_WORKFLOW.md §4.

# Stage 7 dispatch, round 1: WO-2026-12-29-001, M-SoM bring-up milestone M1

**First line of your verdict: the `UNDER REVIEW` line above, with the full SHA** (check `git rev-parse HEAD` first). **Second line: the finding counts by area.** The complete verdict goes in your final message. At most 80 lines.

Spec (binding): `WO-2026-12-29-001-muon-m1-bring-up.md`, including "Architect rulings (31 Dec 2026)". Step 0 and addendum: `WO-2026-12-29-001-step0-report.md`. Controller check: `WO-2026-12-29-001-stage6-controller-check.md`. Base `f9b3dae` (v50.4). Review `git diff f9b3dae ac77f76a272ff6550ac38fe69eef176c3274d7c2 -- src tests`. HEAD may be later only by the commit that adds this dispatch: confirm with `git diff ac77f76a272ff6550ac38fe69eef176c3274d7c2 HEAD --stat`.

Reported by Copilot (`gpt-5.6-sol`, medium) and re-run by the controller: `src/` +39 net (cap +40); host suite 137/137 in a fresh clone; msom on 6.6.1 147,456 bytes with the same warnings as base; Boron on 6.6.0 differs from base only in build ID, module SHA-256 and CRC (56 bytes).

**Closed, do not raise:** the accepted Boron identity criterion (ruling 2); msom HIBERNATE, charger/thermal, external watchdog, network standby, Wi-Fi/Ethernet and CI (WO non-goals); the Boron fleet's move to 6.6.1.

## Judge each (PASS / FAIL / NOT VERIFIED, `file:line`)
1. **WO change items 1-6** on msom. Item 6 says sleep code is unchanged, but a fix round changed `state/State_Sleep.cpp` (`pinMode(BUTTON_PIN, BUTTON_PIN_MODE)`): was it needed for item 2, and is it the only such site? Check every `pinMode`, interrupt attach/detach and wake configuration that touches D2, D3, D6, D26 before and after ULTRA_LOW_POWER.
2. **Pin conflicts** on msom (M524, M.2 SoM Breakout and Muon): D2, D3, D6, D26 and the D5 watchdog-done pin against `Wire1`, `Serial1`, `SPI1`, PMIC, fuel gauge or anything Device OS 6.6.1 or a library drives.
3. **`PIN_INVALID`** for `BLUE_LED`, `WAKEUP_PIN`, `TMP36_SENSE_PIN`: every use safe on msom (no interrupt attach, wake source or analog read with a bad effect). Is the fallback temperature and its warning on a board without TMP112A acceptable as described, or a fault?
4. **ULP sleep and wake** on msom: wake on the sensor pin and on the timer as configured; button pull held in sleep; anything here that would stop the bench pass conditions.
5. **Boron unchanged.** Reproduce with a plain release build of base and branch on 6.6.0 (same directory path for both, fresh `BUILD_PATH_BASE`), list the differing byte ranges and confirm they are only build ID and module trailer. Are the `#line` directives correct (diagnostics still point at the right lines)? Do they hide anything?
6. **Tests.** The changed tests and stubs (`external_rtc_structural_test.py`, `external_watchdog_feed_test.py`, `s2_hibernate_normalise.py`, `stubs/sleep_teardown/SleepExecutionFakes.h`): correct consequence, or a weakened check? Run your own mutants on scratch copies: drop the msom pull-up in `device_pinout.h`; restore `INPUT` in `State_Sleep.cpp`; restore `interruptPin` on msom; change an msom pin assignment; drop the `#else` Boron branch of `ensureBound`. Report which tests fail; a survivor is a finding (say if only a build would catch it).
7. **Linkage and build (§3 Stage 7 mandatory checks).** Production call sites; symbols in a symbolised ELF (`nm`); one local msom build on 6.6.1 with a fresh `BUILD_PATH_BASE`: no new warning against base. Retirement check: nothing removed without a replacement.

Host suite: run it from a plain `git clone` of this repository inside your scratch directory (a fresh `git init` copy fails six equivalence tests for lack of history).

Report the mutation table, the model and reasoning level actually run, and the interpreter line.
