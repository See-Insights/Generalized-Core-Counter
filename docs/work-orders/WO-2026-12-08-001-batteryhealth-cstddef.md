# WO-2026-12-08-001: BatteryHealth.cpp host build fix (`<cstddef>`)

**Work Order ID:** WO-2026-12-08-001
**Branch / base:** `wo/2026-12-08-001-batteryhealth-cstddef`, base `beb62c8`
**Approval:** Chip, 8 Dec 2026 (relayed in the Claude Code session): Copilot, standard model, low reasoning; `src/` +1, cap +2; Stage 7 waived.

## Problem statement
On the Mac mini (first run, 8 Dec 2026; Apple clang 21.0.0, clang-2100.4.1.1) six host tests fail to compile:
`battery_health_test.sh`, `battery_tier_guard_test.sh`, `connection_mode_downgrade_test.sh`,
`occupancy_report_by_mode_test.sh`, `power_tier_test.sh`, `reporting_policy_adapter_test.sh`.
All six stop at the same place:

```
src/power/BatteryHealth.cpp:33:11: error: unknown type name 'size_t'; did you mean 'std::size_t'?
src/power/BatteryHealth.cpp:64:8: error: unknown type name 'size_t'; did you mean 'std::size_t'?
```

`BatteryHealth.cpp` uses unqualified `size_t` but includes only `"power/BatteryHealth.h"` and `<cmath>`; it relied on `size_t` arriving transitively, which this libc++ no longer provides.

## Operational impact
None on devices. Host-test coverage of the battery-health/tier code is lost on any machine with this compiler.

## Change (approved architecture)
Add `#include <cstddef>` to `src/power/BatteryHealth.cpp`, next to `#include <cmath>`. Nothing else.

## Permitted files
`src/power/BatteryHealth.cpp` only. No test changes.

## Protected / non-goals
- No change to `size_t` spellings, the OCV table, thresholds, or any logic.
- No change to tests, the header, or any other `src/` file.
- The three tests that need the Device OS 6.6.0 headers (`sleep_config_leak_test.sh`, `storm_reason_qualifies_test.sh`, `reset_reason_guard_structural_test.py`) are out of scope; they pass once the toolchain is installed on this machine.

## Budget
`src/`: +1 net, **hard cap +2**.

## Acceptance criteria
- The six tests above pass.
- Full host suite (sh via zsh, py via python3): 128/131 on the Mac mini; the 3 remaining failures are only the missing 6.6.0 toolchain tests named above.

## Stage 7
**Waived** (Chip, 8 Dec 2026): header include, no behaviour change. Recorded in the PR body.

## Rollback
Revert the one-line include.

## Budget versus actual

| Item | Budget | Raised to (reason) | Actual net `src/` lines | Tests |
|---|---|---|---|---|
| A | ≤ +1 (cap +2) | — | +1 | no test changes; the 6 affected tests pass |

## Results (8 Dec 2026)

- **Stage 6:** Copilot CLI 1.0.121, `claude-sonnet-5.5`, reasoning low. Diff: `src/power/BatteryHealth.cpp` +1 / −0. Copilot ran `battery_health_test.sh` and `power_tier_test.sh`: both pass. No deviations reported.
- **Dispatch deviation (controller):** §4's `--add-dir ~/.particle/toolchains` was dropped; the CLI rejected it because the directory did not exist when the dispatch ran. It only serves the local Device OS build, which this dispatch skipped.
- **Full host suite (Claude Code), sh via zsh, py via python3: 129/131.** The Device OS 6.4.1/6.6.0 and gcc-arm 10.2.1 toolchains were installed on the Mac mini (11:10) while the suite ran, so the 3 tests expected to fail on missing 6.6.0 headers passed. 2 tests failed for an unrelated environment reason: `facade_header_isolation_test.py` and `persisted_layout_preservation_test.py` run `~/.particle/toolchains/gcc-arm/10.2.1/bin/arm-none-eabi-g++`, which is an x86_64 binary; this arm64 machine has no Rosetta (`OSError: [Errno 86] Bad CPU type in executable`). Neither test involves `BatteryHealth`. The 6 tests in the problem statement all pass.
- **Stage 7:** waived (Chip): header include, no behaviour change.
