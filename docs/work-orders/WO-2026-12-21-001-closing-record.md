# WO-2026-12-21-001: closing record (credit a trusted session up to its debounce expiry)

**Status (29 Dec 2026):** cleared to merge on plan B (below). PR #274; reviewed code `77eff88`. The live field check is open, for the first v50.4 wave.

## Bench basis: plan B (architect and Chip, 29 Dec 2026)

v50.4 ships on this basis instead of the pass conditions in the WO's "Bench" section:

- **Host tests and two Codex verification rounds.** Round 1 NOT VERIFIED (`263a4db`: one Medium in `src/`, one Medium in tests, one Low in docs); Amendments 1 and 2 accepted the pending-PIR limitation; round 2 VERIFIED WITH FIXES (`f236cff`, one Low in docs, applied in `77eff88`). CI host tests passed on `77eff88`.
- **Dev-09 serial, 25–27 Dec:** trust lost at the reboot, both closes skipped, naps, no night sleep. Confirmed by Claude Code from the serial log (DynamoDB, 29 Dec): a restart at 25 Dec 08:01Z, then no `trusted=1` line through 27 Dec 06:30Z (where the lines read for this end); the daily total read 469 at the 25 Dec close, 1087 after the 26 Dec close and 1430 on 27 Dec, so it never reset; the only `Sleep:` lines are `reason=debounce` (300 s or less). The log has no version line: that the bench image ran from 08:01Z is inferred from the behaviour (still trusted before it with a sync over 1 h old).
- **Bench item 4 (WO-2026-12-15-001, empty `dailyoccupancy`): PASS** by Chip's direct Ubidots test.
- **Live field check: moved to the first v50.4 wave**, because the Singapore Borons can't register.

**Not shown on a device:** this change. It runs only on a trusted session, and after the 08:01Z restart Dev-09 was never trusted, so its closes there were untrusted pieces (32, longest 594 s), a path this WO does not touch. The absence of sessions over 600 s in that span is therefore not evidence for the change. The two 606 s sessions on 25 Dec (00:55Z, 01:55Z) were before the restart, on the earlier image by the same inference. So the WO's Bench conditions (closes of Dev-14 and Dev-09 in 453–464 min; Dev-09's sessions over 600 s gone) are not met by this serial; Dev-14's serial was not read for this record.

## Accepted limit
The pending-PIR under-credit case in Amendment 2 (option c), documented in `docs/FIELD_MEANINGS_REFERENCE.md`.
