# GCC occupancy: path to GA

Status: agreed in principle by Chip, 3 Dec 2026; the numbers in criteria 2–3 confirmed by Chip, 11 Dec 2026.
Governs: release stages per `AI_DEVELOPMENT_WORKFLOW.md` §3 (Stage 9) and §4 (verdicts).

## What GA means

GA is declared when all four hold over one continuous 14-day soak:

1. **One release everywhere.** Every occupancy unit in product 42131 runs the same tagged release, with `modes.enableHibernateSleep` = true in the product default ledger.
   - Units waiting on hardware work are excluded from the soak: Court1, ChurchSt-2 and PCKL3 (batteries); ChurchSt-1 and ChurchSt-3 (Boron swaps). After Chip's Raleigh site visit on 11 Jan 2027 they move to the soak release and need 3 clean days before GA; the 14 days do not restart.
   - Vaughan units are excluded: the pilot has ended and they are being decommissioned.
2. **Stability.** No stop event except an acknowledged known class (recorded in the rollout check's `_ackedBeforeReason`). Watchdog resets per unit-day no higher than the 4901 baseline.
3. **Delivery and power.** At least 98 % of hourly reports delivered within 2 h of their stamp. No unit's daily minimum battery charge trending down over the 14 days.
4. **Trusted counts.** Hourly and daily occupancy on a bench unit matches the sensor exerciser's known baseline within an agreed tolerance *(tolerance to be set, from a first Dev-14 run against the sensor exerciser)*.

## Path

| Step | What | Gate to the next step |
|---|---|---|
| 1 | v50.2 (5002) on every occupancy unit. Healthy 4901 units next; Court1, ChurchSt-2 and PCKL3 after battery checks; ChurchSt-1 and ChurchSt-3 after the BRN404X swaps. | Rollout check READY for each wave |
| 2 | RC2 = v50.3: clock trust without the cloud (AB1805 keeps time trusted for days; #257), #232 debounce default (on `main`), #231 alert reporting. | Bench soak plus wave 1 clean, same as RC1 |
| 3 | v50.3 on every occupancy unit; breadcrumb-28 sleep hang investigated (not necessarily fixed) before HIBERNATE default true; then HIBERNATE default true in the product ledger. | Two clean closes with HIBERNATE on, fleet-wide |
| 4 | 14-day GA soak against the criteria above. | All four criteria met: Chip declares GA |

## When the GA soak starts

Development and bench testing move to visitation counting (product 12529):

- The soak runs on a frozen tag. Any soak fix goes on `release/v50.x` only; `main` is free for counting work.
- Ready before the soak starts: counting C2-2 and C2-4 done, C2 code work orders queued, pilot units LAB-TINKER-01 and -02 on v54, product 12529 archived to S3 (fleet-ops).
- GCC visitation deploys only to units already on v54, and counts exactly as v50/v54 unless a change is a recorded decision (`docs/counting/v50-parity-spec.md`).
