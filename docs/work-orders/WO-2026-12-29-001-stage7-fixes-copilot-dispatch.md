AGENT: Copilot · MODEL: gpt-5.6-sol (standard tier) · REASONING: medium
AUTHORIZATION SCOPE: in this checkout (branch `wo/2026-12-29-001-muon-m1`), add or edit files under `tests/` only; run host tests and, if needed, a local msom build on Device OS 6.6.1; write scratch files only under `build-tmp/wo-2026-12-29-001-stage7-fixes/` / NOT authorized: any edit under `src/`, `lib/` or `docs/`, git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, network access, exporting `GIT_DIR` or `GIT_WORK_TREE` (an earlier run did and the tests wrote commits into the real repository), deleting anything you didn't create (including `build-tmp/` itself).

# Stage 7 fixes: WO-2026-12-29-001, msom test coverage (findings F1 and F2)

Verdict: `WO-2026-12-29-001-stage7-r1-verdict.md`. Binding spec: the WO, "Change" items 1-4. No `src/` behaviour is wrong; the tests do not notice if it becomes wrong. F3 is handled in the records, not by you.

## Fix
- **F1:** host coverage of the msom pin map and its initialisation, against the real `src/device_pinout.h` and `.cpp` (not a copy of their values in a stub): D2, D26, D6, D3, `BLUE_LED` and `WAKEUP_PIN` invalid, and the button initialised `INPUT_PULLUP`. Also assert Boron keeps `INPUT` for the button.
- **F2:** host coverage that after a ULP wake the button is restored `INPUT_PULLUP` on msom and `INPUT` on Boron, taken from the real `State_Sleep.cpp` and `device_pinout.h`.
Keep it small: prefer one new test that follows an existing pattern. Do not weaken an existing test.

## Verify (report the real output)
1. Host suite `N/N`, from a plain `git clone` in your scratch directory with your test files copied in, with the interpreter line.
2. On scratch copies, each of these must now fail a test; name it: (a) remove the msom pull-up in `device_pinout.h`; (b) `INPUT` in place of `BUTTON_PIN_MODE` at `State_Sleep.cpp:910`; (c) msom `intPin` D2 to D4.
3. `git diff HEAD --stat` shows only `tests/`.

## Report
Model and reasoning level used, commands and results, deviations. Leave everything uncommitted.
