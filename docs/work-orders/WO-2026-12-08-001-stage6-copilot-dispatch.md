AGENT: Copilot · MODEL: claude-sonnet-5.5 (standard tier; probed accepted 8 Dec 2026) · REASONING: low
AUTHORIZATION SCOPE: edit `src/power/BatteryHealth.cpp` in this checkout (branch `wo/2026-12-08-001-batteryhealth-cstddef`, base `beb62c8`), run host tests, write scratch files only under `build-tmp/WO-2026-12-08-001-stage6/` / NOT authorized: git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, editing any other file, deleting anything you didn't create (including `build-tmp/` itself), touching any file outside this checkout.

# Stage 6 dispatch: WO-2026-12-08-001 (BatteryHealth.cpp `<cstddef>`)

**Binding spec:** `docs/work-orders/WO-2026-12-08-001-batteryhealth-cstddef.md`. Where this file and the WO differ, the WO wins.

**Branch / base:** `wo/2026-12-08-001-batteryhealth-cstddef`, base `beb62c8`. Leave the change uncommitted.

## Do
1. In `src/power/BatteryHealth.cpp`, add `#include <cstddef>` on its own line next to `#include <cmath>` (alphabetical: `<cmath>` then `<cstddef>`).
2. Nothing else. Do not change any `size_t` spelling, any other file, or any test.

## Budget
`src/`: +1 net, **hard cap +2**. Count with `git diff --numstat -- src/`. Above +2: stop and report.

## Verify (run, report the real output)
1. `zsh tests/battery_health_test.sh` and `zsh tests/power_tier_test.sh` pass.
2. Do not run the local Device OS build: the 6.6.0 toolchain is not installed on this machine (Claude Code records this). Claude Code runs the full host suite.

## Report
Model and reasoning level actually used; `git diff --numstat -- src/ tests/`; each command with its result; any deviation. Do not commit.
