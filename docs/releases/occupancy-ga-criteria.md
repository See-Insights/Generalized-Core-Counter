# GCC occupancy: path to GA

Status: agreed in principle by Chip, 3 Dec 2026; the numbers in criteria 2–3 confirmed by Chip, 11 Dec 2026; the criterion 4 tolerance set 15 Dec 2026.
Governs: release stages per `AI_DEVELOPMENT_WORKFLOW.md` §3 (Stage 9) and §4 (verdicts).

## What GA means

GA is declared when all four hold over one continuous 14-day soak:

1. **One release everywhere.** Every occupancy unit in product 42131 runs the same tagged release, with `modes.enableHibernateSleep` = true in the product default ledger.
   - Units waiting on hardware work are excluded from the soak: Court1, ChurchSt-2 and PCKL3 (batteries); ChurchSt-1, ChurchSt-3 and Court2 (Boron swaps). After Chip's Raleigh site visit on 11 Jan 2027 they move to the soak release and need 3 clean days before GA; the 14 days do not restart.
   - Vaughan units are excluded: the pilot has ended and they are being decommissioned.
2. **Stability.** No stop event except an acknowledged known class (recorded in the rollout check's `_ackedBeforeReason`). Watchdog resets per unit-day no higher than the 4901 baseline.
3. **Delivery and power.** At least 98 % of hourly reports delivered within 2 h of their stamp. No unit's daily minimum battery charge trending down over the 14 days.
4. **Trusted counts.** Hourly and daily occupancy on a bench unit matches the sensor exerciser's known baseline within an agreed tolerance (set by Chip, 15 Dec 2026, from the Dev-14 and Dev-09 count check, 17 Nov to 15 Dec):
   - **Stable hour:** 27 to 30 occupied minutes (baseline 28.5: three sessions of 9.5 min).
   - **Stable day** (06:00 to 22:00): 453 to 464 occupied minutes at the close report (baseline 456: 48 sessions).
   - **Conditions:** 300 s debounce and the V1 exerciser (10 pulses, 30 s apart, every 20 min). A window is stable when it, and the hour before it, has no flash, reset, antenna change, setting change or power event; a planned HIBERNATE wake at open is not one. A day is stable when every open hour in it is stable.
   - **Basis:** 418 of 419 stable hours fell in 27 to 30 and all 7 stable days in 456 to 462, with no firmware version differing beyond the spread (hourly SD 0.4 to 0.75 min). The 5003 evidence was thin (13 stable hours, no stable day), so the soak must give Dev-14 at least three untouched days on the soak tag.

## Path

| Step | What | Gate to the next step |
|---|---|---|
| 1 | v50.2 (5002) on every occupancy unit. Healthy 4901 units next; Court1, ChurchSt-2 and PCKL3 after battery checks; ChurchSt-1, ChurchSt-3 and Court2 after the Boron swaps. | Rollout check READY for each wave |
| 2 | RC2 = v50.3: clock trust without the cloud (AB1805 keeps time trusted for days; #257), #232 debounce default (on `main`), #231 alert reporting. | Bench soak plus wave 1 clean, same as RC1 |
| 3 | v50.3 on every occupancy unit; breadcrumb-28 sleep hang investigated (not necessarily fixed) before HIBERNATE default true; then HIBERNATE default true in the product ledger. | Two clean closes with HIBERNATE on, fleet-wide |
| 4 | 14-day GA soak against the criteria above. | Grok GA-readiness review done and GA-blocking findings fixed; all four criteria met: Chip declares GA |

## When the GA soak starts

Development and bench testing move to visitation counting (product 12529):

- The soak runs on a frozen tag. Any soak fix goes on `release/v50.x` only; `main` is free for counting work.
- Ready before the soak starts: counting C2-2 and C2-4 done, C2 code work orders queued, pilot units LAB-TINKER-01 and -02 on v54, product 12529 archived to S3 (fleet-ops).
- GCC visitation deploys only to units already on v54, and counts exactly as v50/v54 unless a change is a recorded decision (`docs/counting/v50-parity-spec.md`).
