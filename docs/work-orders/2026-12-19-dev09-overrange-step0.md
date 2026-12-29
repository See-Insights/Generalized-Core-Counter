# Dev-09 over-range closes, 17 and 18 Dec: Step 0 (read-only)

**Claude Code, 19 Dec 2026.** Dev-09 (`e00fce68399ee6244a963935`) on 5003 since 15 Dec. Sources: S3 `particle-events/2026-12-16..19/` hooks, status, watchdog, hibernate_wake and `serialLog` (7289 LOG lines, 16–19 Dec). No code changed.

## Answer
**No session is credited twice across a watchdog reset in this data.** The one reset I can follow end to end *loses* a credit instead. The two over-range closes are not a reset effect: sessions run long.

## Evidence
1. **Hour table was wrong for Dev-09.** It has no `:00:02` hourly report, so my "hour" is the span between the last reports before each boundary (about 61–80 min). The 33–35 min hours are that artifact; per report the increments are 9–11 min. Do not grade Dev-09 by the hourly method.
2. **Close 465 (17 Dec), 469 (18 Dec)** against 456. Report increments are mostly +10, with some +11, where the exerciser's 9.5 min would give +9/+10 alternating. Serial `Occ: state=0 ... session=` values: 17 Dec 606, 636, 611 s; 18 Dec 631, 636, 646, 616 s; the exerciser's 9.5 min is 570–580 s. About +10 s a session over 48 sessions gives +8 and +13 min. Cause not yet found; a session closes late when it spans a `pir-wake reset=1` restart (that text is the debounce restart, `State_Modes.cpp:249`, not a reboot).
3. **Real watchdog resets** (status `resetReason` 60, alert 19; matched to serial uptime drops by `appBreadcrumbMs`): 17 Dec 09:43 (bc 4), 12:00 (bc 28), 13:42 (bc 4), 17:25, 18:40, 19:07, 21:50; 18 Dec 08:17 (bc 28), 11:56, 13:24 (bc 4), 15:49 (bc 18), 16:00, 17:34 (bc 24), 21:41. Breadcrumbs 4, 18, 24 and 28 are the state at reset.
4. **The followable case: 17 Dec 13:42:49.** Watchdog (bc 4) while a session was open (`pir-wake` 13:28:22, `reset=1` restarts to 13:32:01). First line after boot: `Occ: state=0 reason=debounce session=572s total=13377s`.
   - Credited once, 572 s, capped by the boot anchor.
   - Before the reset the total was 13380 s (report 13:18:26, 223 min). After it, 13377 = 12805 + 572. The 575 s credit made at about 13:08 was **lost**: the report at 13:42:45 reads 222 (-1).
   - Cause: the credit sat in the 250 ms deferred save (`MyPersistentData.cpp:633` `withSaveDelayMs(250)`, flushed in `loop()` at `:638`, forced only in `State_Error.cpp:117`), and the reset came before the flush, or the flash write did not land.
5. **18 Dec 13:24:46, 16:20** each show +20/+19 in one report: two normal sessions with the report between them missing, not a double credit.
6. The +1/+2 at the 21:59:59 close reports are the planned close.

## Where a session start is persisted and credited on boot
- **Persisted:** `State_Modes.cpp:71` (awake open), `:223` (PIR wake from sleep); `State_Report.cpp:76` (close==24 reopen). Setter `MyPersistentData.cpp:882`, saved by the deferred flush above.
- **Cleared:** `State_Common.h:454`, after the total is written at `:425`. A reset between `:425` and the flush that holds `:454` (both deferred) restores the old total and the old start: the lost-credit case, and the only path that could double-credit.
- **Credited on boot:** `Generalized-Core-Counter.cpp:501-503` sets the anchor `max(occupancyStartTime, lastReport)`; the first trusted close, `State_Common.h:384-390`, caps `closeAt` at `min(bootEpoch, anchor + debounce)`, then `:410-427` credits `closeAt - start` once.
- **Untrusted boot:** `Generalized-Core-Counter.cpp:497-499` drops the pre-boot part.

## Not established
- Serial is lossy while Dev-09 sleeps (70 `state=0` lines against about 96 sessions in two days), so I cannot sum every session.
- The cause of the +10 s long sessions.
- Whether 5092-era Dev-09 resets behaved the same.
