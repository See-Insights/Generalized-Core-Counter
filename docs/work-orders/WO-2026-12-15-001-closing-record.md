# WO-2026-12-15-001: closing record (no daily total when the day can't be placed)

**Status (29 Dec 2026): in progress.** Bench item 4 (the empty-value case) is recorded below. This file does not yet record the antenna-off runs in the WO's "Bench" section. PR #273 stays held until they are recorded.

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
