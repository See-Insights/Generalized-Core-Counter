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
| A | ≤ +1 (cap +2) | — | _filled at close_ | _filled at close_ |
