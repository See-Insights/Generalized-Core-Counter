# WO-2026-12-03-001: closing record (clock trust carries for days without the cloud, RC2)

**Outcome (3 Dec 2026):** Stage 8 PASS (architect): the diff matches the WO. Merge was **HOLD until the Dev-14 bench**; the bench passed on 7 Dec (see "Bench result"). Branch `wo/2026-12-03-001-clock-carry-days`; base `6f83258`; reviewed code `47ba390`; fix commit `5e0a251`.

## Budget versus actual
| Item | Budget (`src/`) | Raised to | Actual net `src/` | Tests |
|---|---|---|---|---|
| Carry age 7 days (`kMaxCarryAgeSec` in `ClockTrust.h`, its use in `isCarryEligible()`, one comment in `Clock.cpp`) | +3 target | cap +6, not raised | **+1** (+3 −2) | `clock_trust_carry_test.cpp` +2 −1; `clock_trust_carry_test.sh` +7 −4 (rows, one new mutation, the printed count) |

## Stages
- **Step 0 (Claude Code, read-only):** drift, consumers and persistence answered; architect rulings 1–3 appended to the WO (7e33877).
- **Stage 6:** Copilot, `claude-sonnet-5.5`, medium requested. **Reasoning actually used: Copilot reported it cannot see the level in the first run, and in the fix run it reported that it ran at low, not the medium the dispatch named.** Recorded as self-reported; the result was checked by the controller diff read, the carry test (29 mutation checks) and the full suite.
- **Stage 7 round 1:** Codex `gpt-6-astra`, xhigh (confirmed in the run log header; CLI 0.154.0), on `47ba390`: **VERIFIED WITH FIXES**, 1 Low (tests), 1 Low (build acceptance), 0 High, 0 Medium. Items 1–6 and 8 PASS; item 7 fails only on its warning clause. All six independent mutations caught. Linkage: the 604800 constant is in `isClockTrusted()` (`0xc4e34`, literal at `0xc4efc`); text/data/bss 151236 / 1114 / 2256, identical to the `6f83258` base build. No second round (VERIFIED WITH FIXES).
- **Finding 1 (Low, tests):** the carry test printed 28 mutation checks, and 29 run. Copilot fixed the count (`5e0a251`, 1 line); the suite re-ran 135/135 (sh via zsh, py via python3).
- **Finding 2 (Low, build acceptance): accepted by the architect.** The criterion is "no new warnings". The baseline warnings (`ConnectivityFailsafeTest.cpp:18`, `SensorManager.cpp:978`, three vendored-library warnings) are identical to the base and are already on the backlog.
- **Controller edits:** none to tracked files. Scratch build copies were moved out of the worktree after one run of `thermal_coupling_structural_test.py` scanned them (a controller housekeeping step, not a defect).

## Accepted limits and rulings carried
Worst-case drift about 2.5 min at 7 days; `lastConnectionAgeSec` offset is telemetry only; no `flushNow()` on a granted stamp (a lost grant fails safe; the bench covers persistence); HIBERNATE default stays off; nothing flashed or bench-tested yet.

## Bench result (7 Dec 2026)
**Bench verdict: PASS on the WO goal (architect, 7 Dec 2026).** Dev-14, image 5091 (`v50.2-CLOCKCARRY-BENCH-ONLY`), antenna off from 4 Dec 08:12Z to 6 Dec 23:55Z; sync at 06:17:12Z on 4 Dec (`correctionSec=0`). The serial evidence is sufficient.
- **Closes:** the 4, 5 and 6 Dec 14:00Z close connects each failed (CELLULAR_ACQUIRE at about 14:11Z), then the serial stayed dark for 7.8 h and the unit booted at 21:59:54Z or 22:00:02Z (hibernate wake).
- **Key nights:** night 2 (5 Dec close, 31.7 h after the sync) and night 3 (6 Dec close, 55.7 h) both hibernated; an untrusted clock would have napped every 5-10 min. No `Occ: untrusted` line and no `ClockResync` over about 66 h, so the carry was unbroken.
- **Other boots, all explained:** the 4 Dec 06:15Z USB flash; the failsafe stage 2 at 11:05:24Z on 4 Dec and stage 3 at about 01:00Z on 5 Dec (timing from the code constants; reset reasons not yet confirmed); the three 22:00Z hibernate wakes.
- **Not in the serial:** this build logs neither `openness=Closed` nor HIBERNATE at the close; the night-sleep branch is shown by the dark gap and the boot. Logging it is an RC2 candidate (one-place map, Sleep backlog).
- **Replay: graded 8 Dec 2026 (Claude Code): no finding.** Replayed `status` events from S3 (`particle-events/2026-12-07/status/e00fce688e592afaf23ac4fb/`), each paired with a `hibernate_wake`:

  | Published (7 Dec, Z) | reset | `actualSleep` s | `sleepError` s | `hibernateCount` | `lastConnectionAgeSec` | Wake it reports |
  |---|---|---|---|---|---|---|
  | 01:43:43 | 30/0 | 28142 | 2 | 10 | 50099 | 4 Dec 22:00Z |
  | 02:01:14 | 30/0 | 28141 | 1 | 1 | 136500 | 5 Dec 22:00Z |
  | 02:12:05 | 30/0 | 28141 | 1 | 2 | 222920 | 6 Dec 22:00Z |
  | 02:20:51 | 30/0 | 28141 | 1 | 2 | 222920 | duplicate of 02:12:05 |
  | 22:00:56 (live) | 30/0 | 28799 | 1 | 3 | 28822 | 7 Dec 22:00Z |

  - `sleepError` is 1-2 s on every wake, in window.
  - `hibernateCount` goes 10, then 1, 2, 3. The drop follows the stage-3 power-off (`resetReason` 40, `status` at 01:50:29Z, `failsafeStage` 3): the count lives in retained RAM (`HibernateCycle.cpp:85`), so a power-off clears it. Expected.
  - The three replayed wakes are 86,400 s apart by `lastConnectionAgeSec`, one per night.
  - **02:20:51Z is a delivery duplicate, not a second wake.** It is byte-identical to 02:12:05Z and has no `hibernate_wake` partner. Dev-14's serial shows no reboot between them (uptime 15117043 → 15629501 ms): the link failed 2 s after the 02:12 publish (`GateFail: reason=queue`, `PPP link failed: error 5`), and the queue resent the event at the next connect (02:20:48Z, `q=33`). The cloud received it once already and the device saw no ACK, which is the at-least-once behaviour of `WITH_ACK`. Inference from timing; not a firmware fault. Not a finding.
  - Also seen: 01:42:59Z `status` 140/2 (the stage-2 user reset, `failsafeStage` 2) and 01:50:29Z 40/0 (stage 3), which confirms the reset reasons the bench section left unconfirmed.

## Open
PR #259 merged. Replay confirmed 8 Dec 2026 (no finding; see Bench result). Nothing open.
