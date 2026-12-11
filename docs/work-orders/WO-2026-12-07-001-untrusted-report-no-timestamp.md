# WO-2026-12-07-001: A report sent with an untrusted clock carries no timestamp (RC2)

**Author:** architect, 7 Dec 2026 · **Status:** DRAFT for Chip's approval (Stage 5) · **Release:** v50.3 (RC2), second item · **Origin:** fleet-ops design input on Cornelius-02-TCP (5 Dec), item 2; GCC answer of 5 Dec.
**Base:** `main` at `beb62c8` (includes #259) · **Branch:** `wo/2026-12-07-001-untrusted-report-stamp`.
**Workflow:** `AI_DEVELOPMENT_WORKFLOW.md` §3 Stages 5–8; §4 (dispatch format, verdicts, at most two Codex rounds); §6 (WO contents).
**Agents (§5):**
- Step 0: **Claude Code**, read-only.
- Stage 6: **Copilot, standard model, medium reasoning.** One payload field made conditional.
- Stage 7: **Codex, top model, high.** A payload change with a cloud-side effect, but no change to trust logic itself.
- Claude Code resolves the model IDs at dispatch.

Every citation below was re-opened at `beb62c8`.

## Budget
- **`src/`: +4 net target, hard cap +8.** Above +8, stop and report.
- Tests: update the existing payload tests; no new suite.

## Plain goal
A counter must never publish a report stamped with a time it hasn't confirmed. When the clock isn't trusted, leave `timestamp` out of the report; Ubidots then stamps it with the time it arrives. The counts are kept. A report built offline lands at its arrival time instead of the hour it covers. That's accepted: a wrong hour beats a report Ubidots rejects, or one filed in the year 2000.

## The problem (evidence)
- Every report is stamped with the device clock whether or not it's trusted: `nowStampSec` / `endOfPrevHourStampSec` (`src/cloud/ReportPublisher.cpp:64–65`), selected at `:102`, always formatted as `"timestamp":%lu000` (`:104`).
- GCC already knows when the clock is wrong: `Clock::isTrusted()` (`src/time/Clock.h:165`) is false until a cloud sync when the RTC reads outside 2024–2035 (`Clock.cpp:561–565`), and false after 7 days without a sync (#259).
- Legacy unit Cornelius-02-TCP (product 12529) ran on a clock reset to 2000 for about five weeks. Ubidots rejected every report with 400 (out of range), and the counts were lost. A GCC unit in that state would do the same today.

## Change
1. **`src/cloud/ReportPublisher.cpp`:** when `Clock::isTrusted()` is false at the time the report is built, omit the `,"timestamp":…000` member from the payload. Everything else is unchanged, including field order. Simplest shape: build the timestamp member in a small buffer that's empty when untrusted, and format it with `%s` in place of the current literal. Include `time/Clock.h` if it isn't already reachable.
2. **No new payload field.** The missing `timestamp` is itself the signal: fleet-ops flags reports without one, and the status payload already carries `trusted` and `syncAgeSec` (`DeviceStatusPublisher.cpp:289–290`). No new Ubidots variable gets created.
3. **Unchanged:** the trusted path's payload, byte for byte; the occupancy `stampOverride` path when trusted; the webhook response handling; the hourly and daily counting.
4. **The webhook, if Step 0 needs it:** if Ubidots rejects an empty `timestamp=`, Chip changes the integration URL to the Mustache-section form from Step 0 item 1(a), in the Console, after Stage 7 and before any unit runs this build. The firmware change doesn't depend on which form wins.
5. **Docs, same PR:** add a row to the deviation register in `docs/counting/v50-parity-spec.md`: "Report timestamp, clock untrusted: v50 sends its device time regardless (Cornelius-02 lost five weeks to 400s); GCC omits `timestamp` and Ubidots stamps it on arrival. Deviation, Chip, 7 Dec 2026."

## Step 0 (Claude Code, read-only, before Stage 6; 15 lines or fewer; items 1–3 decide whether this design holds)
1. **The webhook URL (Chip, 7 Dec):** the hook posts to `https://industrial.api.ubidots.com/api/v1.6/devices/{{PARTICLE_DEVICE_ID}}/?timestamp={{timestamp}}`. So a missing field renders as `?timestamp=` (empty), not "no timestamp". Find out, with sources: (a) do Particle webhook templates support Mustache sections in the URL, so `{{#timestamp}}?timestamp={{timestamp}}{{/timestamp}}` drops the parameter when the field is absent? (b) What does Ubidots v1.6 do with an empty `timestamp=` parameter: ignore it (stamp on arrival) or reject it? Cite the documentation for both. **Stop and report; nothing in Stage 6 starts until item 3 settles this.**
2. **Ubidots overwrite rule:** cite what Ubidots does with two dots on the same variable with the same timestamp (overwrite or keep both), and the resolution of its arrival stamp (ms or s). Several queued reports published about 1 s apart must not overwrite one another.
3. **Proof (Chip runs it, own Ubidots token, a test device only):** Claude Code writes the exact commands: one POST with `?timestamp=` empty and one with no parameter, each with two variables, then a read-back of the stored dots and their timestamps. Chip runs them and pastes the output. If neither form is accepted and stamped on arrival, stop: the design changes.
4. **Other device-time stamps sent to Ubidots:** list any other payload that sends the device's own time to Ubidots (alerts, status, counting). Scope stays the report only, unless one of those goes to Ubidots with a device stamp; if so, report it, don't fix it.
5. **Logging, question only:** `logTimeDiag()` prints `trusted=` and `openness=` (`src/time/ClockDiagnostics.cpp`), and it's called at the night-sleep decision (`State_Sleep.cpp:503`), yet Dev-14's serial never showed `openness=` before its night sleeps (bench grade, 7 Dec). Why: log level, rate limit, or serial lost at sleep entry? Answer only; no change in this WO.

## Tests (host)
1. **`tests/report_payload_golden_test.sh`** and **`tests/report_payload_fields_test.py`:** the trusted golden payload is unchanged. Add an untrusted case: valid JSON, no `timestamp` key, every other field present in the same order.
2. **A mutation:** always omit `timestamp` → the trusted golden case must fail. Never omit → the untrusted case must fail.
3. **The full suite stays green.** Report a fresh Device OS build's text/data/bss against `beb62c8`.

## Bench (Chip, after Stage 7; can share Dev-14's RC2 run)
- Dev-14 on a bench image of this branch. Disconnect the antenna for **more than 7 days** (past the carry), or force an untrusted clock the way Step 0 suggests is simplest. Then reconnect.
- Pass: the queued reports built while untrusted reach Ubidots **without** a 400, stamped at their arrival time. Reports built while trusted keep their own timestamps.
- If a 7-day run is too long, say so after Step 0, and I'll propose a shorter way to force the untrusted state.

## Expected telemetry
- A healthy unit: no change.
- A unit with an untrusted clock: its reports keep arriving and are accepted; they lack `timestamp`; the status shows `trusted=false`.

## Non-goals
- Re-stamping reports with their true time after a sync (judged too complex, 40–80 lines);
- any change to when the clock counts as trusted;
- the legacy firmware (product 12529 stays on v50/v54);
- the fleet-ops check for reports without a timestamp (fleet-ops' own WO).

## Rollback
Revert the PR. No persisted layout or ledger changes.

## Amendment 1 (architect, 9 Dec 2026): Stage 7 round 1 finding F1, fixed in one last round (round 2 of 2)

Stage 7 round 1 (`3517d2f`): NOT VERIFIED, 1 Medium (`src/`). `publishData()` samples `Time.now()` before it checks `Clock::isTrusted()`, so a cloud sync between the two publishes the old, untrusted time (`WO-2026-12-07-001-stage7-r1-verdict.md`).

- **Fix:** capture trust before sampling the time, and require it both before and after.
- **Tests:** add the false→true and true→false cases.
- **Budget:** `src/` **+4** net for the WO (target +4, cap +8).
- **Agents:** Stage 6 Copilot, standard model, medium reasoning. Stage 7 round 2 Codex, top model, high. It is the last round: anything above Low comes back to the architect.

## Amendment 2 (architect, 9 Dec 2026): bench route (replaces the 7-day run in "Bench")

- **Image:** bench-only, on a `bench/…-NEVER-RELEASE` branch, with `kMaxCarryAgeSec = 3600`. That change stays on that branch and is never merged.
- **Run (Chip, Dev-14):** flash (USB is fine), get a fresh sync, antenna off for about 2 h, then back on.
- **Pass:** reports built after the first hour have no `timestamp` in the archive and land in Ubidots at their arrival time; first-hour reports keep theirs.
- **When:** Chip gets the flash steps once Stage 7 passes.
