# WO-2026-12-07-001: closing record (a report built with an untrusted clock carries no timestamp, RC2)

**Outcome (9 Dec 2026):** **NOT VERIFIED, accepted by the architect:** the residual case (carry expiry between the two checks, then a sync) samples a clock that was trusted moments earlier; it can't produce an unconfirmed stamp; no fix. (§12 guardrail 4.)
Branch `wo/2026-12-07-001-untrusted-report-stamp`; base `09b1d95`; reviewed code `adf2512`. Merge is **HOLD until the Dev-14 bench**.

## Budget versus actual
| Item | Budget (`src/`) | Raised to | Actual net `src/` | Tests |
|---|---|---|---|---|
| Timestamp member omitted when untrusted; trust required before and after the time sample (`ReportPublisher.cpp`) | +4 target, cap +8 | not raised | **+4** (+6 −2) | `report_payload_golden_test.cpp` and `.sh`, `report_payload_fields_test.py` |

## Stages
- **Step 0 (Claude Code):** Ubidots accepts an empty `?timestamp=` and stamps on arrival; it overwrites an identical timestamp. No webhook change.
- **Stage 6:** Copilot `claude-sonnet-5.5` (`3517d2f`). `src/` +3.
- **Stage 7 round 1:** Codex `gpt-6-astra` high on `3517d2f`: NOT VERIFIED, 1 Medium (`src/`): the time was sampled before the trust check.
- **Amendment 1 (architect):** capture trust before sampling, require it before and after, test both transitions. Applied by Copilot (`adf2512`); it reported that it could not confirm the reasoning level was medium. One mutant was not the after-only check the dispatch asked for; Copilot corrected it in a second run, before review.
- **Controller checks on `adf2512`:** suite 135/135 (sh via zsh, py via python3) in a clean worktree; Device OS 6.6.0 Boron text/data/bss 151348/1114/2256; no new warnings.
- **Stage 7 round 2 (last):** Codex `gpt-6-astra` high: NOT VERIFIED, 1 Medium (`src/`), accepted above.
- **Amendment 2 (architect):** bench route with a bench-only image, `kMaxCarryAgeSec = 3600`.

## Known gaps (none fixed here)
- The accepted residual case above.
- NaN/Inf temperatures produce invalid JSON in stress vectors; predates this change.
- `tools/exerciser_baseline.py` skips reports without a timestamp.
- `report_payload_fields_test.py` alone misses two mutations; the golden test catches them.

## Bench (Amendment 2): pending
**Controller note (9 Dec):** the carry age alone does not make a running unit untrusted. Trust is a sync within 24 h on the current boot (`kMaxSyncAgeMs`, `Clock.cpp:488`) **or** the carry. The run therefore adds one step the amendment does not list: **reset Dev-14 after the antenna is off**, so the new boot has only the carry. The image is exactly as ruled.

**Image:** `bench/2026-12-09-nostamp-5095-NEVER-RELEASE` at `58c4ff6`; CI run `48209794390`; `firmware-boron-6.6.0.bin`, 152618 B, SHA-256 `63ffac6b1bf61885175a12ffcc67d1bdc2b1f07ffe654aa2bc369a3528010b4a`; product 13 at version 5095, `v50.2-NOSTAMP-BENCH-ONLY`; the 3600 compare is in `isClockTrusted()` in the CI ELF. **PR:** #264 (draft, HOLD until bench).

### Run (11 Dec 2026, Dev-14): grade pending
Sources: S3 `particle-events/2026-12-11/` for Dev-14 (`serialLog`, `status`, `watchdog`, `Ubidots-Sensor-Hook-v1`). Serial is incomplete: the forwarder drops lines and lags 8–16 s.
- **Image confirmed:** the `status` and `watchdog` events at 02:11:55–02:12:03Z carry `fw_version` 5095. The boot banner is missing from serial (dropped).
- **Sync T = 02:11:51Z:** `ClockResync: sync advanced, rtcUpdated=1 epoch=1796955111 correctionSec=0`, uptime 39 s, after `Connect: ok elapsed=37271ms`. The resyncs at 01:52Z and 02:02Z came from 5091 before the flash and do not count.
- **Antenna off + RESET 02:19Z** (the controller's added step); **antenna on 04:28Z** (Chip). Carry expiry is T + 3600 s = **03:11:51Z**.
- **Trust lost as expected:** `Occ: untrusted piece credit=573` at 03:49:15Z, then `Report: occ=0 totalMin=162 alert=0 ok=1 ledger=req`.
- **Offline:** `Connect: fail elapsed=660024ms` (02:39:54Z) and `660003ms` (04:00:13Z), both `CELLULAR_ACQUIRE`; the queue reached q=11 (03:49Z) and q=12 (04:00Z).
- **Archive at 04:31Z:** no Sensor-Hook report from 5095 yet; the newest is 02:01:58Z (`fw_version` 5091). The unit had not reconnected after 04:28Z (timer wake at 04:29:22Z, no connect). The pass/fail grade waits for the flush.
- **Not visible to this archive:** Ubidots' HTTP response. A 400 can only be inferred from serial (webhook errors, alert 40) or confirmed in Ubidots.

### Observations (not graded)
1. **02:07Z post-flash boot** (uptime 31 s): `SLEEP: disconnect/modem-off exceeded budget (30018 ms ...) - raising alert 15`, `MODEM_HEALTH: unstable reason=slow_teardown`, `Sleep->Error reason=sleep-disconnect-timeout`, `ERROR_STATE with alert=19, resetCount=2`, then `[ncp.client] ERROR: Failed to turn off` and `NCP client is not ready`. The unit booted again at about 02:11:14Z (uptime 4.3 s at 02:11:18Z); serial does not show whether that was a manual RESET.
2. **02:19–02:21Z, after the antenna-off RESET:** the same alert 15 → `Sleep->Error` alert 19 cycle repeated four times at 30 s intervals (`resetCount=4`, `offline with 2 queued event(s)`).
3. **02:12:07Z:** `[app.pubq] INFO: discarding corrupted file 1`, on the first connected boot of 5095. One queued file (possibly a pre-flash report) was dropped, so a missing report in the archive may have this cause and not the timestamp change.
4. **02:12Z connect:** q=5 at connect, but only `status` (×2) and `watchdog` (×2) reached the archive; no Sensor-Hook report was published (`Low-power idle: no updates pending - handing queue (q=5) to sleep gate`).
