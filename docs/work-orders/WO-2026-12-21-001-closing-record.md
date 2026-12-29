# WO-2026-12-21-001: closing record (credit a trusted session up to its debounce expiry)

**Status (29 Dec 2026):** cleared to merge on plan B (below). PR #274; reviewed code `77eff88`. The live field check is open, for the first v50.4 wave.

## Bench basis: plan B (architect and Chip, 29 Dec 2026)

v50.4 ships on this basis instead of the pass conditions in the WO's "Bench" section:

- **Host tests and two Codex verification rounds.** Round 1 NOT VERIFIED (`263a4db`: one Medium in `src/`, one Medium in tests, one Low in docs); Amendments 1 and 2 accepted the pending-PIR limitation; round 2 VERIFIED WITH FIXES (`f236cff`, one Low in docs, applied in `77eff88`). CI host tests passed on `77eff88`.
- **Dev-09 serial, 25–27 Dec:** trust lost at the reboot, both closes skipped, naps, no night sleep. As stated by the architect and Chip; Claude Code did not re-read the serial for this record (AWS sign-in expired).
- **Bench item 4 (WO-2026-12-15-001, empty `dailyoccupancy`): PASS** by Chip's direct Ubidots test.
- **Live field check: moved to the first v50.4 wave**, because the Singapore Borons can't register.

**Not shown on a device:** closes of Dev-14 and Dev-09 landing in 453–464 min, and Dev-09's sessions over 600 s disappearing from the `Occ:` credits.

## Accepted limit
The pending-PIR under-credit case in Amendment 2 (option c), documented in `docs/FIELD_MEANINGS_REFERENCE.md`.
