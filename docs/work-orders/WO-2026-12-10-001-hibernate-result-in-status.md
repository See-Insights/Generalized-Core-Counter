# WO-2026-12-10-001: Publish the last HIBERNATE result in the device-status ledger (RC2)

**Author:** architect, 10 Dec 2026 · **Status:** APPROVED by Chip, 10 Dec 2026 (Stage 5) · **Release:** v50.3 (RC2) · **Origin:** the Trail02 investigation (8–10 Dec): HIBERNATE is skipped silently, and only serial shows why.
**Base:** `main` at `7bcef5a` · **Branch:** `wo/2026-12-10-001-hibernate-result`.
**Workflow:** `AI_DEVELOPMENT_WORKFLOW.md` §3 Stages 5–8; §4 (dispatch format, verdicts, at most two Codex rounds); §6 (WO contents).
**Agents (§5):**
- Step 0: **Claude Code**, read-only.
- Stage 6: **Copilot, standard model, medium reasoning.**
- Stage 7: **Codex, top model, high.** It touches the sleep path.
- Claude Code resolves the model IDs at dispatch.

Every citation below was re-opened at `7bcef5a`.

## Budget
- **`src/`: +7 net target, hard cap +12.** Above +12, stop and report.

## Plain goal
When a unit decides to HIBERNATE for the night, record **what happened**, either "hibernated" or the reason it didn't, and put it in the device-status ledger. Then fleet-ops can see it from the cloud for every unit, without serial. Today seven different outcomes only reach serial, and Trail02 (no serial) has been skipping HIBERNATE since 4 Dec with no way to tell why. Once HIBERNATE is on by default, this is how we'll spot any unit that silently doesn't.

## Evidence
- Trail02's settings are applied on 5002 (close 23, HIBERNATE on; `config.generation` `4E84F8C0` matches; Claude Code, 10 Dec). It sleeps through closed hours but takes ULTRA_LOW_POWER, not HIBERNATE.
- The possible outcomes, all serial-only:
  - `src/time/HibernateEligibility.cpp`: `fail=disabled` (`:30`), `device_os` (`:35`), `duration` (`:42`), `rtc_not_set` (`:47`), `rtc_read` (`:52`), `rtc_invalid` (`:57`), and `pass` (`:61`);
  - `src/state/State_Sleep.cpp`: `hibernateAttempt()` (`:688`), a wake pin held low (`:740`), and `System.sleep()` returning (`:737`).

## Change
1. **Record the result in one place:** a small helper that logs the existing line **and** stores the outcome (a short string code from a fixed set: `disabled`, `device_os`, `duration`, `rtc_not_set`, `rtc_read`, `rtc_invalid`, `wake_pin_low`, `sleep_returned`, `ok`) and the current epoch. Replace the existing `HibernateDiag` and HIBERNATE `Log` lines in the two files with calls to it, so the log text stays the same and there's no second copy of each reason.
2. **Where it's kept:** in RAM. It survives the ULTRA_LOW_POWER fallback nap (the case we need), and a real HIBERNATE resets the MCU, after which the boot status already says so (30/0 with `hibernateCount`).
3. **Publish:** in the device-status ledger, add `"hibernate": {"last": "<code>", "at": <epoch>}` next to the `clock` object (`src/cloud/DeviceStatusPublisher.cpp:288`). Use the existing publish triggers; add a status-publish request only if Step 0 shows the ledger otherwise wouldn't be written before the next night.
4. **Unchanged:** every eligibility rule, the order of checks, the wake-pin behaviour, the log text, the webhook payload (no new Ubidots variable), and the boot status event.

## Step 0 (Claude Code, read-only, before Stage 6; 10 lines or fewer)
1. **Is `hibernateAttempt()` reached at all on a closed night?** At `State_Sleep.cpp:1235` it's called with `overnightFallbackSleep`. When is that false on a closed night (for example an untrusted clock, or openness not Closed)? If Trail02 might never reach the eligibility checks, `at` staying old or zero shows "not attempted". Confirm that's enough, or name the one extra outcome to record (`not_attempted`) and where.
2. **Ledger timing:** when is the device-status ledger written after an overnight nap (the next connect, close, or only on change)? Is a status-publish request needed so the result reaches the cloud by the next morning? File:line.
3. **Fleet-ops reach:** does fleet-ops already read the device-status ledger (the ledger refresh into `DeviceCurrentState`)? If so, the new field is visible with no fleet-ops code; otherwise note the follow-up for their thread.
4. **Size:** the 896-byte ledger cap. How much room is left with the new object at its longest?

## Tests (host)
- Each outcome records its code and `at`; `ok` on the HIBERNATE path; the ledger JSON carries the object and stays valid and under the cap.
- The log text is unchanged (an existing log-text check, or a new one).
- A mutation: dropping the record call from any one branch fails a test.
- The full suite stays green, and the Device OS build has no new warnings.

## Bench
Dev-14 (HIBERNATE on), ⚪ MACBOOK USB flash of a bench image from this branch:
- **Night 1, normal:** next morning the ledger shows `last: "ok"`.
- **Forced skip:** set `modes.enableHibernateSleep` to `false` in Dev-14's device-settings ledger for one night, then restore it. The ledger shows `last: "disabled"`.

Can share a bench window with WO-2026-12-07-001's run if convenient.

## Expected telemetry
Every unit's device-status ledger shows its last HIBERNATE outcome and when. Trail02, once on RC2, names its blocker.

## Non-goals
Fixing Trail02's cause (a follow-up once the field names it); changing any eligibility rule; adding fields to the webhook payload.

## Rollback
Revert the PR. The ledger field disappears, and no consumer depends on it.

## Amendment 1 (architect, 11 Dec 2026): Step 0 blockers A and B

- **(A) `ok` on the wake boot.** `ok` is recorded on the wake boot when `HibernateCycle`'s verdict is verified (around `Generalized-Core-Counter.cpp:835`), with `at` = the time it is recorded. An unverified wake leaves the field absent. Failure codes stay RAM-only, as written.
- **(B) Field and room.** The status field is `"hib":{"last":"<code>","at":<epoch>}`. Remove the always-null `oscStatus`/`oscCtrl` (`DeviceStatusPublisher.cpp:313-314`); update `tests/external_rtc_structural_test.py:48-49` and `docs/FIELD_MEANINGS_REFERENCE.md:202` to match. No schema bump. The size test uses a worst-case fixture; if worst case + `hib` exceeds 896, stop and report. Don't raise the cap.
- **Bench:** Night 1 pass stays `last:"ok"`.
- **Budget unchanged:** `src/` +7 net target, +12 hard cap (removed lines count).

## Amendment 2 (architect, 11 Dec 2026): Stage 6 round 1 stop (905/896)

1. Remove `startup.firmware` from the status payload (a duplicate of `firmware.version`).
2. `hib` is `"hib":["<code>",<epoch>]`, a 2-item array, text code first.
3. Expected worst case: **893/896** (corrected 11 Dec under Amendment 3 from the architect's 873; Claude Code's measurement on Copilot's real-writer fixture with `startup.firmware` removed, a 24-character version and `"hib":["sleep_returned",1796955111]`).
4. The worst-case fixture uses a 24-character version string and must pass under 896.
5. The cap stays 896. Backlog line added to the one-place map (`docs/reviews/2026-11-19-one-place-map.md`, area 7): "status payload at cap — review status ledger contents after GA".

Gate (Claude Code, 11 Dec): no code in `particle-fleet-operations` (`d920862`), `particle-fleet-operations-deploy` (`f91dab3`) or `fleet-pulse-display` (`0ff42e8`) reads `startup.firmware`; fleet-ops reads only `startup.resetCount` (`lambda/src/storage/current-state.ts:473`, type `lambda/src/types/index.ts:357`). Passed.

## Amendment 3 (architect, 11 Dec 2026): worst-case fixture, `startup.deviceOS`

1. The worst-case fixture uses, field by field, the widest value the code can produce (realistic maxima, e.g. `syncAgeSec` 4294967, `elapsedMs` bounded by the connect budget; -1 only where it is the widest), plus the 24-character version.
2. Also remove `startup.deviceOS` (static per build).
3. `hib` stays `["<code>",<epoch>]`.
4. If the realistic worst case exceeds 896, stop: no further trimming; a cap-raise WO follows.

Amendment 2 item 3's 873 is corrected above to the measured 893.

**Gate (Claude Code, 11 Dec): FAILED, Stage 6 not resumed.** `particle-fleet-operations` (`f91dab3`) reads `startup.deviceOS`: `tools/telemetry:1345`, the last fallback in `extractDeviceOsVersion()`. Before it come `particle.system_firmware_version`, `particle.systemFirmwareVersion`, `particle.firmware_version`, `particle.firmwareVersion` and the status-ledger paths `system.firmwareVersion` and `deviceOS.version`. The function feeds the summary's `deviceOs` distribution (`:1133`) and the `DEVICE OS` column (`:1481`). Same code in `particle-fleet-operations-deploy` (`f91dab3`); none in `fleet-pulse-display` (`0ff42e8`).

**Worst case (Claude Code's arithmetic from Copilot's 857 B real-writer fixture, not yet a test run):** `startup.firmware` removed −19; 24-character version +19; `configuredIntervalSec` at 65535 (a `uint16_t` setting, `Config.cpp:141`) instead of 4294967295 −5; `effectiveIntervalSec` at 65535 × 12 = 786420 (largest battery multiplier) −4; `elapsedMs` at 660024 (the connect budget, as Dev-14 logged 11 Dec) +4; `syncAgeSec` at 4294967 +5; `hib` +36. **Result: 893/896 with `startup.deviceOS` kept; 874/896 with it removed.** Both fit, so item 2 is not needed for size; the margin with it kept is 2 B (`dataSize()` must stay below 896).

**Architect ruling on the gate (11 Dec 2026):** keep Amendment 3 item 2: remove `startup.deviceOS`. Losing fleet-ops' 7th fallback (`tools/telemetry:1345`) is accepted, since the `particle.*` firmware fields are always present; the fleet-ops cleanup goes to its own thread. Expected worst case **874/896**; the real-writer fixture decides.

## Stage 7 fix-round rulings (architect, 11 Dec 2026)

Stage 7 round 1 (`cb8514b`): VERIFIED WITH FIXES, 3 Low (F1 lambda/one-line formatting; F2 fixture `startup.resetCount`; F3 `hib` called an object).

- **Pre-ruling 1:** `ok` must be recorded after the RTC restore in `setup()`; move it if not (no `at`=0 for `ok`). Controller check: it already follows `ExternalRtc::ensureBound` (`Generalized-Core-Counter.cpp:295`) and `classifyWake()` (`:752`); a structural check is added.
- **Pre-ruling 2 (revised, superseding "unwrap lambdas, cap +14", which measured +24):** `HibernateCycle::recordResult(code)` both records the outcome and logs `HIBERNATE: result=<code>`; at each site it replaces the existing `Log` line one-for-one. Keep a site's original `Log` line only where it carries runtime values worth keeping. No lambdas; conventional formatting. **`src/` hard cap +16** (removed lines count); if over, stop and report per-site counts. This supersedes "the log text stays the same" (Change 1 and 4) for the replaced lines.
- **Pre-ruling 3:** the sleep structural tests read the real `State_Sleep.cpp`; replace the `hibernate_result_base_delta.py` shim with updated patterns.
- The same round applies F2 and F3. Then Stage 7 round 2 (Codex).
