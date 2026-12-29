# WO-2026-12-15-001: closing record (no daily total when the day can't be placed)

**Status (29 Dec 2026):** cleared to merge on plan B (below). PR #273. The live field check is open, for the first v50.4 wave.

## Bench basis: plan B (architect and Chip, 29 Dec 2026)

v50.4 ships on this basis instead of the pass conditions in the WO's "Bench" section:

- **Host tests and two Codex verification rounds.** Round 1 NOT VERIFIED (one Medium in `src/`), fixed by Amendment 2; round 2 VERIFIED at `04c0f4e` with 0 findings. CI host tests run on the PR.
- **Dev-09 serial, 25–27 Dec:** trust lost at the reboot, both closes skipped, naps, no night sleep. Confirmed by Claude Code from the serial log (DynamoDB, 29 Dec): a restart at 25 Dec 08:01Z, then no `trusted=1` line through 27 Dec 06:30Z (where the lines read for this end); the daily total read 469 at the 25 Dec close, 1087 after the 26 Dec close and 1430 on 27 Dec, so it never reset; the only `Sleep:` lines are `reason=debounce` (300 s or less). The log has no version line: that the bench image ran from 08:01Z is inferred from the behaviour (still trusted before it with a sync over 1 h old).
- **Bench item 4 (WO-2026-12-15-001, empty `dailyoccupancy`): PASS** by Chip's direct Ubidots test.
- **Live field check: moved to the first v50.4 wave**, because the Singapore Borons can't register.

**Not shown on a device:** the WO's two antenna-off runs, past the carry expiry and across a close, are not recorded as run. So no device result shows the total omitted when untrusted and correct again on the next stable day. The serial does not print report payloads, so it does not show `dailyoccupancy` being left out.

## Bench item 4: what Ubidots does with an empty `dailyoccupancy` — PASS

**Source:** Chip's direct test against Ubidots, 29 Dec 2026, as reported by Chip. Script: `tools/bench/ubidots-empty-field-test.zsh`.

| Report posted | Result |
|---|---|
| with `"dailyoccupancy":""` | HTTP 200 overall; 201 for the other variables; a per-variable 400 (NaN) for `dailyoccupancy`. Nothing is stored for it, so the series has a gap |
| without the `dailyoccupancy` field | 201 on all variables |

The gap is the behaviour the WO expects ("Expected telemetry"): a missing day, not a wrong total.

**Method:** Amendment 1 item 1 planned this check through the Particle webhook log, with no separate Ubidots test. The result above comes from posting to Ubidots directly, so it shows how Ubidots treats an empty value, not what the hook template sends.

**Decision:** no webhook template change for v50.4.

## Backlog
- Optional: change the `Ubidots-Sensor-Hook-v1` template to leave `dailyoccupancy` out when it is empty, so Ubidots no longer returns the per-variable 400. A Particle integration change by Chip, outside this WO.
