# WO-2026-12-10-001 closing record: last HIBERNATE result in the device-status ledger

Branch `wo/2026-12-10-001-hibernate-result`; base `7c9bacf` (`src/` = `main` `3c74cc2`). Status: **Stage 8 PASS (architect, 11 Dec 2026, on `b697567`).** PR opened (ready for review).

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
- **Fix round 2** (`9f602e2`): stopped on budget, `src/` +22 (+32/−10) against +16. Per site: helper +14 (struct, accessor with function-local static, `recordResult`, two blank lines); include +1; five replaced sites 0; three kept-line sites (`duration`, `rtc_invalid`, `sleep_returned`) +1 each; `ok` +1; publisher +3. Targeted checks passed (nine drop mutations; `ok` order, `hib` object, `startup.deviceOS`, kept-line mutations; worst case 867/896 with F2).
  - **Deviation:** the dispatch said to leave tracked files unchanged when over the cap; Copilot left its changes in the working tree, uncommitted. Not reverted: the architect read that tree, and fix round 3 builds on it.

## Architect ruling for fix round 3 (11 Dec 2026)
Option 1 approved: the helper becomes C++17 inline variables (Device OS 6.6.0 builds with `-std=gnu++17`, `lang-std.mk:2`): `inline const char *lastResultCode = nullptr;`, `inline time_t lastResultAt = 0;`, and `recordResult()` logging `HIBERNATE: result=<code>` then setting both, conventionally formatted, under the **+16** cap. The three original log lines with runtime values (`duration`, `rtc_invalid`, `sleep_returned`) and the `HibernateWake:` line stay. Stage 7 round 2 checks the new storage shape and the publisher read.

## Fix round 3 and Stage 7 round 2
- **Fix round 3** (Copilot `gpt-5.6-sol`, medium; committed with round 2's changes as `a2814d7`): inline-variable helper; `src/` +26/−10, **+16 net** (cap +16); worst case 867/896; host suite 133/133 (seven need git history, so run in the checkout; thermal on a clean copy); DOS 6.6.0 text/data/bss 151324/1114/2264 vs base 151316/1114/2256, five warnings each, none new.
- **Stage 7 round 2** (Codex `gpt-6-astra`, high; dispatch `24be778`): **VERIFIED**, 0 High, 0 Medium, 0 Low. F1–F3 closed. Storage: one instance each in `.bss` (`lastResultCode` 2003d728, `lastResultAt` 2003d720), all codes static string literals, application thread only; publisher read sound; nine sites correct; `ok` after `ensureBound` and `classifyWake`; shim removed with every base check kept; 15 mutations caught; same builds and warnings. Verdict: `WO-2026-12-10-001-stage7-r2-verdict.md`.

## Stage 8 (architect, 11 Dec 2026): PASS on `b697567`
- `src/` net +16, at the cap.
- **Log text change (by ruling):** at the five replaced sites, `HibernateDiag: fail=<reason>` (and the `HIBERNATE bypass: wake pin held low…` warning) became `HIBERNATE: result=<code>` (`disabled`, `device_os`, `rtc_not_set`, `rtc_read`, `wake_pin_low`). The four sites with runtime values keep their original lines (`HibernateDiag: fail=duration requested=…`, `HibernateDiag: fail=rtc_invalid epoch=…`, `HIBERNATE sleep failed err=…`, `HibernateWake: reason=…`) followed by `HIBERNATE: result=<code>`. Serial readers looking for the old text must use the new one.

## Open after merge
- **Bench moved into the RC2 bench on Dev-14:** Night 1 shows `hib` `["ok",…]`; one night with `modes.enableHibernateSleep` false shows `["disabled",…]`.
- Fleet-ops thread: `tools/telemetry:1345` reads the removed `startup.deviceOS` (accepted loss); cleanup there.
- One-place map backlog: status payload at cap; review status ledger contents after GA.
