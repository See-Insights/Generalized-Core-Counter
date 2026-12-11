# WO-2026-12-10-001 closing record: last HIBERNATE result in the device-status ledger

Branch `wo/2026-12-10-001-hibernate-result`; base `7c9bacf` (`src/` = `main` `3c74cc2`). Status: **in progress (Stage 7 fix round)**.

## Stages
- **Step 0** (`3947626`): two blockers, ruled in Amendment 1 (`ok` on the wake boot; `hib` field and the null `osc` keys removed).
- **Stage 6 round 1** (Copilot `gpt-5.6-sol`, medium): stopped at 905/896 (`stage6-stop-report.md`). Amendment 2 (`startup.firmware` removed; `hib` as a 2-item array; 873 corrected to 893). Amendment 3 (worst case field by field; `startup.deviceOS` removed; fleet-ops' 7th fallback `tools/telemetry:1345` lost by ruling).
- **Stage 6 round 2** (`cb8514b`): `src/` +10; worst case 874/896; suite pass; DOS 6.6.0 151540/1114/2272 vs 151316/1114/2256, no new warnings.
- **Stage 7 round 1** (Codex `gpt-6-astra`, high; `af83c81`): **VERIFIED WITH FIXES**, 0 High, 0 Medium, 3 Low (F1 formatting/lambdas, F2 fixture `startup.resetCount` 255 → worst case 867, F3 docs `hib` array). Codex confirmed the `ok` epoch: Device OS restores system time from the RTC before `setup()` (`rtc_hal.cpp:83`).
- **Fix round 1** (`bc30803`): stopped on budget; unwrapping the lambdas measured +24 against the +14 cap. Tree unchanged.

## Architect rulings for the fix round (11 Dec 2026)
1. `ok` recorded after the RTC restore in `setup()` (already so; structural check added).
2. Revised: `recordResult(code)` records and logs `HIBERNATE: result=<code>`, replacing each site's `Log` line one-for-one; original lines kept only where they carry runtime values worth keeping; no lambdas; conventional formatting; `src/` cap +16.
3. Sleep structural tests read the real `State_Sleep.cpp`; the shim is removed.
