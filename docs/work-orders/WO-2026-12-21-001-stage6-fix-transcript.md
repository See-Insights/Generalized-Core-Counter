# Copilot CLI Session

> [!NOTE]
> - **Session ID:** `3476e9ae-fcdf-4c82-aefd-55419e2569bf`  
> - **Started:** 12/22/2026, 8:04:12 PM  
> - **Duration:** 5m 29s  
> - **Exported:** 12/22/2026, 8:09:42 PM  

---

<sub>4s</sub>

### User

Implement per the dispatch in docs/work-orders/WO-2026-12-21-001-stage6-fix-copilot-dispatch.md. The WO is the binding spec wherever the dispatch refers to it. Do not commit, push, merge, or release.

---

<sub>9s</sub>

### Copilot

I’m reading the binding work order and repository state first, then I’ll trace the affected implementation and tests.

---

<sub>9s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-21-001-stage6-fix-copilot-dispatch.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-21-001-stage6-fix-copilot-dispatch.md`

<details>
<summary>17 lines</summary>

```
AGENT: Copilot · MODEL: gpt-5.6-sol (standard tier; probed accepted 21 Dec 2026) · REASONING: medium
AUTHORIZATION SCOPE: in this checkout (branch `wo/2026-12-21-001-credit-to-debounce-expiry`), edit `tests/untrusted_piece_c2_test.sh` and `docs/FIELD_MEANINGS_REFERENCE.md`; run host tests; write scratch files only under `build-tmp/WO-2026-12-21-001-stage6-fix/` / NOT authorized: **any change under `src/`**, git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, editing any other file, deleting anything you didn't create (including `build-tmp/` itself), touching any file outside this checkout.

# Stage 6 fix round: WO-2026-12-21-001 Amendment 1 items 2-4 and Amendment 2

**Binding spec:** `docs/work-orders/WO-2026-12-21-001-credit-to-debounce-expiry.md`, **Amendment 2 at the end replaces Amendment 1 item 1; items 2-4 stand**. Verdict being answered: `WO-2026-12-21-001-stage7-r1-verdict.md`. Base: this branch's HEAD (the Stage 6 cap is `263a4db`; **`src/` must not change**: `git diff 263a4db -- src/` stays empty).

## Do
1. **2^31 wrap check** in `tests/untrusted_piece_c2_test.sh` (the existing driver that runs the real `closeOccupancySessionSafely`): a case where `lastOccupancyEvent` and `millis()` straddle 2^31 (for example `last = 2147483000`, `millis() = 2147484000`, elapsed 1000 ms plus a longer one, and a case across 2^32 as the existing one) so that a **signed** elapsed or signed subtraction gives a different credit. Build the driver's test binary with UBSan (`-fsanitize=undefined`, and `-fno-sanitize-recover` so a hit aborts) for this case, or add a second UBSan build of the same driver. Show the mutant "signed elapsed" (`const int32_t elapsed = (int32_t)millis() - (int32_t)last;` and the equivalent signed arithmetic) fails it, on a scratch copy outside `src/`.
2. **Guard scope checks** (Codex round 1, item 5): the guards `timeValid` and `!piece` in the cap's condition are behaviourally equivalent on valid credit paths, so a behaviour test cannot kill their deletion. Add exact-text checks, in the style the file already uses for the piece-open and boot sites, that the cap's condition in `State_Common.h` still contains `timeValid`, `!piece` and `last != 0`, and sits after the boot-anchor block and before `previousTotal`. Show the two mutants "drop `timeValid`" and "drop `!piece`" now fail (they survived in round 1).
3. **Docs.** In `docs/FIELD_MEANINGS_REFERENCE.md`, find the `Occ:` log or session/total description (Codex pointed at line 3, the file's top; use the place where the `Occ:` line fields are described, or add a short entry in the existing style if none exists). Add, in the file's existing style and no more than a few lines:
   - `Occ: ... session=<s> total=<s>`: the session credit runs to the **debounce expiry** (last motion plus the debounce), not to the time the device woke and logged the close; the boot-anchor and daily-boundary caps still win when earlier.
   - Limitation, beside it: if a PIR edge arrives during a stall and is consumed only after the idle or sleep path has closed the expiring session, that edge starts the next session and up to the stall length can go uncredited (bounded, rare); the claim that a session is never credited less than its real length holds on a stable clock (no wall-clock step between open and close).

## Verify (run, report the real output)
1. The changed test passes; each named mutant (the three round-1 mutants that already failed, plus signed elapsed, drop `timeValid`, drop `!piece`) fails it.
2. The full host suite (`.sh` via zsh, `.py` via python3): report `N/N`; `thermal_coupling_structural_test.py` fails while source copies sit under `build-tmp/` (keep none there; say if that is the only failure).
3. `git diff 263a4db --numstat -- src/` is empty. No build needed (no `src/` change).

If it cannot be done as specified, stop and report; do not redesign.

## Report
Model and reasoning level actually used; `git diff 263a4db --numstat -- src/ tests/ docs/`; each command with its result; any deviation. Leave everything uncommitted.
```

</details>


---

<sub>9s</sub>

### `glob`

**{AGENTS.md,CLAUDE.md,.github/copilot-instructions.md,README.md,package.json,pyproject.toml,Makefile,Particle.\*}**

`"{AGENTS.md,CLAUDE.md,.github/copilot-instructions.md,README.md,package.json,pyproject.toml,Makefile,Particle.*}"`

```
/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/README.md
```


---

<sub>9s</sub>

### `bash`

**Inspect repository status**

`$ git --no-pager status --short --branch`

```
## wo/2026-12-21-001-credit-to-debounce-expiry
<shellId: 0 completed with exit code 0>
```


---

<sub>11s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-21-001-credit-to-debounce-expiry.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-21-001-credit-to-debounce-expiry.md (lines 1-end)`

<details>
<summary>51 lines</summary>

```
# WO-2026-12-21-001: Credit a session up to its debounce expiry, not to when the device notices (v50.4 candidate)

**Author:** architect, 21 Dec 2026 · **Status:** APPROVED by Chip, 21 Dec 2026 (Stage 5) · **Release:** v50.4, with WO-2026-12-15-001 · **Origin:** the Dev-09 count check (19–21 Dec): closes of 465 and 469 min against 453–464.
**Base:** `main` at `9e7d6de` · **Branch:** `wo/2026-12-21-001-credit-to-debounce-expiry`.
**Workflow:** `AI_DEVELOPMENT_WORKFLOW.md` §3 Stages 5–8; §4 (dispatch format, verdicts, at most two Codex rounds); §6 (WO contents).
**Agents (§5):**
- Step 0: **Claude Code**, read-only.
- Stage 6: **Copilot, standard model, medium reasoning.**
- Stage 7: **Codex, top model, high.** It changes how occupancy is credited (GA criterion 4).
- Claude Code resolves the model IDs at dispatch.

Citations re-opened by the architect at `4a7cce0` (`src/` is unchanged at `9e7d6de`).

## Budget
- **`src/`: +3 net target, hard cap +6.** Above +6, stop and report.

## Plain goal
A session is over when the debounce runs out after the last motion. Credit it up to that moment, not up to whenever the device happens to wake and notice. Then the daily total depends only on the motion, not on how quickly the unit wakes.

## Evidence (Claude Code, 21 Dec, read-only)
- Dev-09 on 5003 ran the 300 s debounce throughout (boot logs). Dev-14, same firmware, stayed in range.
- From 16–17 Dec Dev-09's timer wakes, which end a session, ran late: 305–340 s against 305 s before. Sessions grew by 10–30 s each, and 48 sessions a day gave the +8 to +13 min.
- The late wakes line up with Dev-09's watchdog resets rising (89 → 114). Their cause is not known and is out of scope here.
- Mechanism: `closeOccupancySessionSafely()` defaults `closeAt` to `Time.now()` (`src/state/State_Common.h:355`). The `modes`, `sleep` and `idle` callers (`State_Modes.cpp:127`, `:151`; `State_Idle.cpp:52`) use that default, so a late wake is credited as occupied time.
- The untrusted-piece path already credits only up to the debounce expiry (`State_Common.h:399`). The daily cleanup passes the close boundary (`State_Report.cpp:55`).

## Change
1. In `closeOccupancySessionSafely()`, cap `closeAt` at the debounce expiry: the last occupancy event plus the debounce, converted to an epoch from `millis()`. One `std::min`, next to the existing caps (`State_Common.h:377-390`).
2. **Unchanged:** the daily-cleanup boundary cap, the boot-anchor cap, the untrusted-piece path, the 86400 s cap, the debounce value, counting mode.

## Step 0 (Claude Code, read-only, before Stage 6; 8 lines or fewer)
1. Is `CurrentReadings::get_lastOccupancyEvent()` the `millis()` of the last PIR edge in every path that reaches the three default callers? Any case where it is 0 or stale (just after boot, after a reset)? File:line.
2. Does capping at the debounce expiry ever credit less than the real session (for example a PIR edge arriving while the device is asleep and only seen at wake)? If so, which value should anchor the cap?
3. `millis()` wrap: confirm the existing wrap-safe pattern (`State_Common.h:340-342`) covers the conversion.

## Tests (host)
- A session whose close runs 35 s late credits the same as one closed on time.
- A close before the debounce expiry is unchanged (it can't be credited past `now`).
- The boot-anchor and daily-cleanup caps still win when they are earlier.
- Mutation: removing the new cap fails a test.
- Full suite green; no new Device OS build warnings.

## Bench
With WO-2026-12-15-001's bench on Dev-14 and Dev-09 after 24 Dec: on undisturbed days (late delivery doesn't count as disturbance) both units' closes land in 453–464 min. Dev-09's long tail (sessions over 600 s) disappears from the `Occ:` credits.

## Non-goals
Why Dev-09's wakes run late (a sleep-path question; it may belong with the breadcrumb-28 investigation). The deferred-save lost credit (backlog, persistence).

## Rollback
Revert the PR. Sessions are credited to the wake time again.

## Amendment 1 (Chip, 22 Dec 2026, after Stage 7 round 1 on `263a4db`: NOT VERIFIED; recorded by Claude Code; it overrides the body where they differ)
Round 1 finding (Medium, src): a PIR edge pending when the idle or sleep path closes (the close runs before the edge is consumed and opens the next session) makes the cap credit less than baseline (564 s against 599 s in Codex's replay).
1. **Cap only when no PIR edge is pending at close.** With an edge pending, keep today's `closeAt`. The no-under-credit claim is stated **on a stable clock** (a trusted step of the wall clock between open and close is an existing limitation). If the pending signal cannot be read cleanly at both close sites, stop and report.
2. **Add Codex's 2^31 wrap check** (`last` and `millis()` straddling 2^31 so a signed subtraction fails; run under UBSan) to the host test.
3. **Add the `Occ: session/total` line to `docs/FIELD_MEANINGS_REFERENCE.md`:** the credit runs to the debounce expiry, not to the log time, and the earlier caps (boundary, boot anchor) still win.
4. Keep Codex's added guard scope checks (`timeValid`, `!piece`). Fix round by Copilot (standard, medium); `src/` hard cap +6; then Stage 7 round 2 (final) by Codex (top, high).

**Read-site finding (Claude Code, 22 Dec, before dispatch): item 1 is not a clean read at both sites; stopped for the architect.** `PIRSensor::_motionDetected` is a private static (`PIRSensor.h:190`) with no accessor, no `ISensor` or `SensorManager` query exists, and the awake path clears it in `loop()` before the close. At the sleep site the pending edge is the `pirWake` argument of `processSleepWakeEvent` (`State_Modes.cpp:145`); the code there says the ISR flag may not survive ULTRA_LOW_POWER sleep (`:164-166`), so the flag is not a reliable signal at that site. The idle site (`State_Idle.cpp:52`) has only the flag. Two different signals, and `closeOccupancySessionSafely()` (default `closeAt` parameter) has no way to receive either today.

## Amendment 2 (architect, 22 Dec 2026; recorded by Claude Code; replaces Amendment 1 item 1, items 2-4 stand)
**Option (c): accept the limitation.** The Stage 6 cap (`263a4db`) is kept unchanged: no `edgePending` parameter, no accessor, **no `src/` change in this round** (`src/` stays at +6 net against `276417e`, the hard cap).
- **Documented limitation (stable clock):** the cap credits a session to its debounce expiry. When a PIR edge arrives during a stall and is consumed only after the idle or sleep path has closed the expiring session, that edge opens the next session instead of extending the old one, and the stretch up to the stall length can go uncredited (Codex's replay: 564 s against 599 s). Bounded by the stall, rare, and the same split exists in baseline (baseline credited the stall as occupied time). The no-under-credit claim holds on a stable clock and with no edge pending at close.
- **Fix round (Copilot, standard, medium):** Amendment 1 items 2 (2^31 wrap check under UBSan), 3 (the `Occ: session/total` line) and 4 (guard scope checks), plus the limitation as a line beside the `Occ: session/total` line in `docs/FIELD_MEANINGS_REFERENCE.md`.
- **Stage 7 round 2 (final, Codex, top, high):** also confirm that the documented limitation matches the code.
```

</details>


---

<sub>11s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-21-001-stage7-r1-verdict.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/work-orders/WO-2026-12-21-001-stage7-r1-verdict.md (lines 1-end)`

<details>
<summary>34 lines</summary>

```
UNDER REVIEW: wo/2026-12-21-001-credit-to-debounce-expiry @ 263a4dbb0d6e529d132ffbd96c58084ab25441e4
Findings: 1 Medium (src), 1 Medium (tests), 1 Low (docs); 0 High.

**NOT VERIFIED**

HEAD is `db945d0f3bc6a389d31abc98eff4d70d753dba1d`; only the dispatch file differs from the reviewed commit.

1. **Cap — PASS.** [State_Common.h:391](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Common.h:391): exactly +6 source lines. Elapsed arithmetic is unsigned 32-bit; target `time_t` is signed 64-bit. The cap handles 2³² wrap, skips zero `last`, excludes untrusted pieces, and leaves the trust-loss early return unchanged. Earlier boundary/boot caps still win. The downstream `effectiveStart` clamp safely produces zero when expiry precedes start; independently exercised.

2. **Never undercredits — FAIL, Medium (src).** [State_Common.h:395](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Common.h:395), [State_Idle.cpp:52](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Idle.cpp:52), [State_Modes.cpp:151](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Modes.cpp:151).
   A pending PIR can make `last` older than real motion when these callers close. Reproduced using extracted production code against candidate and baseline:
   - Session opens at relative 0, with a nonzero millis anchor.
   - PIR arrives at +299 s; processing resumes at +335 s.
   - Idle/sleep closes the old session, then consumes the PIR and opens another.
   - Daily boundary at +599 s: candidate credits **300 + 264 = 564 s**; baseline credits **335 + 264 = 599 s**. Real occupancy is 599 s.
   The regression assertion fails candidate and passes baseline. Preserve pending-motion credit before closing/splitting; this requires an architectural ruling.
   Direct awake processing stamps motion before checking expiry and passes. Ordinary daily boundaries and boot re-arming pass; predicate and cap use the same debounce provider.
   Clock steps remain an existing limitation: a trusted −30 s correction yields 540 s for a real 570 s session. The universal “never undercredits” claim therefore also needs a stable-clock qualification.

3. **Truncation — PASS.** [State_Common.h:394](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Common.h:394): aligned 270 s pulses + 300 s debounce credits **570 s**. A million millisecond-phase combinations produced 570–571 s: 48 sessions total 456–456.8 min. More generally, a conservative ±2 s/session rounding bound gives ±1.6 min/day, still inside 453–464 min. This excludes clock steps and the source finding above.

4. **Changed expectations — PASS.** [occupancy_report_by_mode_test.cpp:769](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp:769), `:819`: advancing observation by debounce +1 s while crediting only debounce is correct. These changes do not mask the pending-motion case; that case is absent.

5. **Tests — FAIL, Medium (tests).** The close helper is genuinely extracted from production source (`untrusted_piece_c2_test.sh:145`). However, [the wrap case at :316](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted_piece_c2_test.sh:316) misses signed subtraction overflowing across 2³¹. Add that case with UBSan; my added check passes candidate and rejects the signed mutant.

| Scratch mutant | Existing driver | Independent additional check |
|---|---|---|
| Remove cap | Assertion fails | — |
| `min` → `max` | Assertion fails | — |
| Drop `last != 0` | Assertion fails | — |
| Drop `timeValid` | Survives | Cap-scope contract fails |
| Drop `!piece` | Survives | Cap-scope contract fails |
| `elapsed/1000` → `/100` | Assertion fails | — |
| Signed elapsed/subtraction | Survives | 2³¹ crossing fails UBSan |
| Omit debounce term | Assertion fails | — |

The two guard deletions are behaviorally equivalent for valid credit paths because of the surrounding branches; their additional checks enforce the explicitly required scope, not a demonstrated credit difference.

6. **Linkage/build — PASS.** Production callers: `State_Modes.cpp:127,151`, `State_Idle.cpp:52`, `State_Report.cpp:55`. Fresh Device OS 6.6.0 release build: **151404/1114/2264**, versus independently built baseline **151324/1114/2264**. All five warnings match baseline. `nm` finds the helper and callers; disassembly confirms all four call paths invoke it.

7. **Docs — FAIL, Low (docs).** [FIELD_MEANINGS_REFERENCE.md:3](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/FIELD_MEANINGS_REFERENCE.md:3) needs an `Occ: session/total` explanation distinguishing credited expiry from observation/log time, including earlier caps. `docs/counting/v50-parity-spec.md:1` describes legacy counting behavior and needs no change.

**Host suite: 133/133**, including thermal from the clean copy; four Git-dependent checks passed after explicitly setting the scratch work-tree path.
**Interpreter:** `.sh` via zsh 5.9; `.py` via python3 3.15.2.
**Actual run:** Codex CLI 0.174.0, `gpt-6-astra`, reasoning `high`, confirmed in the launch log.
Tracked files remain unchanged. Only review-created scratch artifacts were removed; pre-existing files were preserved.
```

</details>


---

<sub>11s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted\_piece\_c2\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted_piece_c2_test.sh (lines 1-end)`

<details>
<summary>398 lines</summary>

```
#!/bin/zsh
# WO-2026-11-03-006 item 19 C2 - an untrusted session piece is credited, closed
# and reported on millis().
#
# The REAL closeOccupancySessionSafely(), debounceRemainingMs() and
# updateOccupancyState() are extracted from the sources and driven against
# fakes: the Dev-09 replay (23-24 Oct), the reboot straddler (post-boot part
# only), a piece that keeps millis() when trust returns, trusted-piece debounce
# expiry caps (including millis() wrap and the existing earlier caps), a fresh
# piece after each close (both piece fields cleared at close and set by every
# open path), and no wall-start check on a piece. The piece-open and boot sites
# (not drivable without the whole application) are exact-text checks. Every
# mutation in the WO must fail this test.
set -euo pipefail

repo_root="${0:A:h:h}"
work="$repo_root/build-tmp/WO-2026-12-21-001-stage6/untrusted_piece_c2_test"
mkdir -p "$work"
src="$repo_root/src"

extract_braced_block() {
  awk -v marker="$2" '
    !active && index($0, marker) { active = 1 }
    active {
      print
      opens = gsub(/\{/, "{"); closes = gsub(/\}/, "}")
      depth += opens - closes
      if (seen_open && depth == 0) exit
      if (opens > 0) seen_open = 1
    }' "$1"
}

# --- structural checks (the sites that cannot be driven on the host) ----------
check_structure() {  # $1 = src root
  local r="$1" modes="$1/state/State_Modes.cpp" app="$1/Generalized-Core-Counter.cpp"
  local open_pair
  open_pair=$'session.occupancyStartMs = millis();\n'
  python3 - "$modes" "$app" "$r/state/StateMachine.h" "$r/state/State_Report.cpp" <<'PY'
import re, sys
modes, app, sm, report = (open(p).read() for p in sys.argv[1:5])
def need(cond, msg):
    if not cond:
        print("FAILED:", msg); sys.exit(1)
# Both sites that open a session record the millis() start and the trust, right after the epoch start.
pat = re.compile(r"set_occupied\(true\);\n(?:\s*//.*\n)*\s*CurrentReadings::set_occupancyStartTime\(Time\.now\(\)\);\n(?:\s*//.*\n)*\s*session\.occupancyStartMs = millis\(\);\n\s*session\.pieceUntrusted = !Clock::isTrusted\(\);\n")
need(len(pat.findall(modes)) == 2, "both piece-open sites must set occupancyStartMs = millis() and pieceUntrusted = !Clock::isTrusted()")
# The wake-close must not hang on the LED when an untrusted piece is open (the C1 verdict's LED-gate gap).
need("OCCUPANCY && (signalLEDStatus() || (session.pieceUntrusted && CurrentReadings::get_occupied())) && debounceRemainingMs() == 0" in modes, "the wake close must also fire for an open untrusted piece")
# The reboot straddler: untrusted piece starting at boot (millis() 0), no B3 anchor for it.
need("session.pieceUntrusted = CurrentReadings::get_occupied() && !Clock::isTrusted();" in app, "setup() must mark an open session at an untrusted boot as an untrusted piece")
need("session.occupancyStartMs = millis();  // straddler" in app, "the boot restore must set occupancyStartMs = millis()")
# The close==24 boundary reopen is a trusted piece: it sets both fields.
need(re.search(r"set_occupancyStartTime\(std::max\(boundary, originalSessionStart\)\);\n\s*session\.occupancyStartMs = millis\(\); session\.pieceUntrusted = !Clock::isTrusted\(\);", report) is not None, "the boundary reopen must set occupancyStartMs = millis() and pieceUntrusted = !Clock::isTrusted()")
need("session.occupancySessionBootAnchor = CurrentReadings::get_occupied() && !session.pieceUntrusted" in app, "the B3 boot anchor must stay for a trusted boot only")
need("pre-boot part dropped" in app, "setup() must log the dropped straddler part")
# RAM only.
need("uint32_t occupancyStartMs" in sm and "bool pieceUntrusted" in sm, "piece fields must be SessionState (RAM) members")
PY
}
check_structure "$src" || exit 1
for f in MyPersistentData.h device_pinout.cpp; do
  if grep -qE 'occupancyStartMs|pieceUntrusted' "$src/$f"; then print -u2 "FAILED: piece fields leaked into $f"; exit 1; fi
done

# --- behavioural driver --------------------------------------------------------
build_and_run() {  # $1 = State_Common.h $2 = State_Modes.cpp
  local out="$work/driver.cpp"
  {
    cat <<'CPP'
#include <algorithm>
#include <cassert>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>
static unsigned long g_millis = 0;
unsigned long millis() { return g_millis; }
static time_t g_now = 0;
struct FakeTime { time_t now() const { return g_now; } };
FakeTime Time;
struct FakeLog {
  std::vector<std::string> lines;
  void add(const char *fmt, va_list ap) { char b[256]; vsnprintf(b, sizeof(b), fmt, ap); lines.push_back(b); }
  void warn(const char *fmt, ...) { va_list ap; va_start(ap, fmt); add(fmt, ap); va_end(ap); }
  void info(const char *fmt, ...) { va_list ap; va_start(ap, fmt); add(fmt, ap); va_end(ap); }
  int count(const char *n) const { int c = 0; for (auto &l : lines) if (l.find(n) != std::string::npos) ++c; return c; }
};
FakeLog Log;
namespace CurrentReadings {
bool occupied = false; time_t occupancyStartTime = 0; uint32_t total = 0; uint32_t lastEvt = 0;
bool get_occupied() { return occupied; }
void set_occupied(bool v) { occupied = v; }
time_t get_occupancyStartTime() { return occupancyStartTime; }
void set_occupancyStartTime(time_t v) { occupancyStartTime = v; }
uint32_t get_totalOccupiedSeconds() { return total; }
void set_totalOccupiedSeconds(uint32_t v) { total = v; }
uint32_t get_lastOccupancyEvent() { return lastEvt; }
void set_lastOccupancyEvent(uint32_t v) { lastEvt = v; }
}
namespace RecoveryState { int8_t get_alertCode() { return 0; } }
namespace Clock {
bool trusted = false;
bool isTrusted() { return trusted; }
enum class Openness { Open, Closed, Unknown };
Openness open = Openness::Unknown;
Openness openness() { return open; }
}
namespace DailyBoundary {
struct Result { bool due; time_t boundary; uint8_t close; };
time_t boundary = 0;
Result check(time_t) { return {false, boundary, 0}; }
}
namespace SystemConfig {
enum ConnectionMode { CONNECTED = 0, DISCONNECTED_KEEP_ALIVE = 2, INTERMITTENT_KEEP_ALIVE = 3 };
uint8_t connectionMode = INTERMITTENT_KEEP_ALIVE;
uint8_t get_configuredConnectionMode() { return connectionMode; }
namespace SensorSettings { uint32_t set1 = 300000; uint32_t get_sensorSetting1() { return set1; } }
}
struct PowerManager {
  static PowerManager &instance() { static PowerManager pm; return pm; }
  uint8_t effectiveConnectionMode() const { return SystemConfig::get_configuredConnectionMode(); }
};
namespace Config { uint32_t occupancyDebounceMsForRuntime() { return SystemConfig::SensorSettings::set1 != 0 ? SystemConfig::SensorSettings::set1 : 300000UL; } }
struct SessionState {
  time_t occupancySessionBootAnchor = 0;
  bool occupancyChangeTriggered = false;
  uint32_t occupancyStartMs = 0;
  bool pieceUntrusted = false;
};
SessionState session;
enum State { IDLE_STATE, REPORTING_STATE };
State state = IDLE_STATE;
int reports = 0;
void transitionTo(State next, const char *) { state = next; ++reports; }
void signalLED(bool) {}
int unoccupied = 0;
void logUnoccupiedEvent(const char *, uint32_t, uint32_t, bool) { ++unoccupied; }
CPP
    extract_braced_block "$1" "inline bool reportsOccupancyChangesNow() {"
    extract_braced_block "$1" "inline bool occupancyIgnoredWhenClosed() {"
    extract_braced_block "$1" "struct OccupancyCloseResult {"
    extract_braced_block "$1" "inline uint32_t occupancyDebounceMs() {"
    extract_braced_block "$1" "inline uint32_t debounceRemainingMs() {"
    extract_braced_block "$1" "inline OccupancyCloseResult closeOccupancySessionSafely(const char *path, time_t closeAt = Time.now()) {"
    extract_braced_block "$2" "void updateOccupancyState() {"
    cat <<'CPP'

// The two piece-open sites, as the (text-checked) source writes them.
void pir() {
  if (!CurrentReadings::occupied) {
    CurrentReadings::occupied = true;
    CurrentReadings::occupancyStartTime = g_now;
    session.occupancyStartMs = millis();
    session.pieceUntrusted = !Clock::isTrusted();
  }
  CurrentReadings::lastEvt = millis();
}
// The close==24 boundary reopen in State_Report.cpp (text-checked): a trusted piece.
void boundaryReopen() {
  CurrentReadings::set_occupied(true);
  CurrentReadings::set_occupancyStartTime(g_now);
  session.occupancyStartMs = millis(); session.pieceUntrusted = !Clock::isTrusted();
}
// One loop pass per second of real time; epoch and millis() advance together.
void run(long seconds) { for (long i = 0; i < seconds; ++i) { g_now += 1; g_millis += 1000; updateOccupancyState(); state = IDLE_STATE; } }
void reset() {  // a reboot with a persisted open session: setup() clears lastEvt, millis() restarts
  g_millis = 0; CurrentReadings::lastEvt = 0;
  session = SessionState();
  session.pieceUntrusted = CurrentReadings::occupied && !Clock::isTrusted();
}
void world(uint32_t set1) {
  Log.lines.clear(); CurrentReadings::occupied = false; CurrentReadings::occupancyStartTime = 0; CurrentReadings::total = 0;
  CurrentReadings::lastEvt = 0; session = SessionState(); Clock::trusted = false; Clock::open = Clock::Openness::Unknown;
  DailyBoundary::boundary = 0; SystemConfig::SensorSettings::set1 = set1; g_millis = 7000000; g_now = 1792000000;
  state = IDLE_STATE; reports = 0; unoccupied = 0;
}
void trusted_session(time_t start, time_t now, uint32_t last, uint32_t current) {
  world(300000);
  Clock::trusted = true;
  CurrentReadings::occupied = true;
  CurrentReadings::occupancyStartTime = start;
  CurrentReadings::lastEvt = last;
  g_now = now;
  g_millis = current;
}
// A pulsed session: PIR every 30 s for `pulses` pulses, then the debounce runs out.
void session_of(int pulses) { for (int i = 0; i < pulses; ++i) { pir(); run(30); } }

// Dev-09 timeline: a session every 20 min; ten PIR pulses 30 s apart (270 s) then a 300 s debounce = 570 s.
void gap(long total, long used) { run(total - used); }

void testControlCreditsEachPieceItsOwnOnTime() {
  world(300000);
  for (int k = 0; k < 10; ++k) {
    session_of(10);
    gap(1200, 300);
    assert(!CurrentReadings::occupied);
    assert(CurrentReadings::total == (uint32_t)(570 * (k + 1)));
  }
  assert(unoccupied == 10 && reports == 10);            // every close raises the occupancy-change report
  assert(Log.count("Occ: untrusted piece credit=570") == 10);
}

// The reset at 10:40:55 (334 s into the first session): the straddler credits its post-boot part only.
void testRebootStraddlerCreditsPostBootOnly() {
  world(300000);
  session_of(10);                                        // pulses to 270 s, then 30 s more
  // reboot 300 s into the piece (persisted open, untrusted clock): millis() restarts
  reset();
  run(1000);
  assert(!CurrentReadings::occupied);
  // no PIR after the reboot: the debounce re-arms at the first loop pass (1 s) and runs 300 s => 301 s, not 570 s
  assert(CurrentReadings::total == 301);
  assert(Log.count("Occ: untrusted piece credit=301") == 1);

  // The 236 s case (only with a 60 s debounce, not the 300 s Dev-14 setting): 60 s debounce, PIR pulses continue 176 s after the reboot.
  world(60000);
  for (int i = 0; i < 11; ++i) { pir(); run(30); }       // 0..330 s, session open
  reset();
  for (int i = 0; i < 6; ++i) { run(i == 0 ? 26 : 30); pir(); }   // post-boot PIRs at 26..176 s
  run(1000);
  assert(CurrentReadings::total == 236);                 // 176 + 60; 536 would be a one-debounce fallback
}

void testDev09Replay() {
  // Control: ten pieces close by 14:00 (the eleventh opens at 13:55:21), each its own 570 s.
  world(300000);
  for (int k = 0; k < 10; ++k) { session_of(10); gap(1200, 300); }
  assert(CurrentReadings::total == 5700);                 // pre-boundary checkpoint (14:00): 95.0 min; v45 credited 205 min
  {  // the eleventh piece (opened 13:55:21) at the close report after trust returns past the boundary: full 570 s
    session_of(10);
    Clock::trusted = true; Clock::open = Clock::Openness::Closed; DailyBoundary::boundary = g_now - 9;
    const OccupancyCloseResult r = closeOccupancySessionSafely("daily-cleanup", DailyBoundary::boundary);
    assert(r.valid && r.sessionSeconds == 570);
    assert(CurrentReadings::total == 6270);               // 104.5 min (payload 104)
    Clock::open = Clock::Openness::Unknown;
  }
  // Fault pass: reset 334 s into the first piece (after its last pulse at 270 s); the other nine are whole.
  world(300000);
  session_of(10);                                         // 300 s: pulses to 270 s, piece open
  run(34);                                                // 334 s: the reset
  reset();
  gap(1200 - 334, 0);                                     // no PIR after the reboot: the straddler closes post-boot
  for (int k = 1; k < 10; ++k) { session_of(10); gap(1200, 300); }
  assert(CurrentReadings::total == 301 + 9 * 570);        // pre-boundary: 5,431 s = 90.5 min, never the 205 of the merged span
  assert(Log.count("Occ: untrusted piece credit=301") == 1);
  assert(unoccupied == 10);
  session_of(10);                                         // the eleventh piece, closed at the report after the boundary
  Clock::trusted = true; Clock::open = Clock::Openness::Closed; DailyBoundary::boundary = g_now - 9;
  assert(closeOccupancySessionSafely("daily-cleanup", DailyBoundary::boundary).sessionSeconds == 570);
  assert(CurrentReadings::total == 6001);                 // 100.0 min (payload 100)
  Clock::open = Clock::Openness::Unknown;
}

// Trust returns while the piece is open: the wall clock jumps, the credit stays on millis().
void testPieceOpenedUntrustedKeepsMillisWhenTrustReturns() {
  world(300000);
  pir(); run(60); pir();
  Clock::trusted = true; g_now += 36000;                 // the sync step
  run(1000);
  assert(!CurrentReadings::occupied);
  assert(CurrentReadings::total == 360);                 // 60 + 300, not 36360
  assert(session.pieceUntrusted == false);
  // ... and the next piece, opened trusted, is a wall piece: the same code credits its wall span.
  pir(); run(60); pir(); g_now += 100; run(1000);
  assert(CurrentReadings::total == 360 + 460);
}

// A piece opened trusted is unchanged: it credits the wall span (a wall step shows through).
void testTrustedPieceUnchanged() {
  world(300000);
  Clock::trusted = true;
  pir(); run(60); pir(); g_now += 100; run(1000);
  assert(!CurrentReadings::occupied);
  assert(CurrentReadings::total == 460);                 // wall: 60 + 100 + 300; millis would say 360
  assert(Log.count("untrusted piece") == 0);
}

void testTrustedCloseCapsAtDebounceExpiry() {
  trusted_session(1000, 1570, 370000, 670000);
  const OccupancyCloseResult onTime = closeOccupancySessionSafely("on-time");
  assert(onTime.valid && onTime.sessionSeconds == 570);

  trusted_session(1000, 1605, 370000, 705000);
  const OccupancyCloseResult late = closeOccupancySessionSafely("late");
  assert(late.valid && late.sessionSeconds == 570);

  trusted_session(1000, 1500, 370000, 600000);
  const OccupancyCloseResult early = closeOccupancySessionSafely("early");
  assert(early.valid && early.sessionSeconds == 500);
}

void testEarlierTrustedCapsStillWin() {
  trusted_session(1000, 1605, 170000, 505000);
  session.occupancySessionBootAnchor = 1200;
  const OccupancyCloseResult boot = closeOccupancySessionSafely("boot");
  assert(boot.valid && boot.sessionSeconds == 100);

  trusted_session(1000, 1605, 370000, 705000);
  Clock::open = Clock::Openness::Closed;
  DailyBoundary::boundary = 1500;
  const OccupancyCloseResult boundary = closeOccupancySessionSafely("daily-cleanup");
  assert(boundary.valid && boundary.sessionSeconds == 500);
}

void testZeroLastEventSkipsCap() {
  trusted_session(1000, 1605, 0, 705000);
  const OccupancyCloseResult r = closeOccupancySessionSafely("zero-last");
  assert(r.valid && r.sessionSeconds == 605);
}

void testTrustedCapAcrossMillisWrap() {
  trusted_session(1000, 1605, 4294634296UL, 2000);
  const OccupancyCloseResult r = closeOccupancySessionSafely("wrap");
  assert(r.valid && r.sessionSeconds == 570);
}

// Close clears both piece fields; the boundary reopen (a trusted piece) and a fresh open set them.
void testClosedPieceClearsFieldsAndReopenSetsThem() {
  world(300000);
  pir(); run(400);
  assert(!CurrentReadings::occupied && !session.pieceUntrusted && session.occupancyStartMs == 0);
  Clock::trusted = true; g_millis += 12345;
  boundaryReopen();
  assert(CurrentReadings::occupied && !session.pieceUntrusted && session.occupancyStartMs == g_millis);
  CurrentReadings::lastEvt = g_millis;
  run(400);                                              // trusted: credits the wall span 0..300 + 100 elapsed
  assert(!CurrentReadings::occupied && CurrentReadings::total == 300 + 300);
  assert(Log.count("untrusted piece credit") == 1);      // only the first, untrusted piece used millis
}

// Wall-start checks belong to the trusted wall path only (a piece is wholly on millis()).
void testPieceIgnoresWallStartChecks() {
  world(300000);
  pir(); run(60); pir();
  Clock::trusted = true; g_now -= 36000;                 // ten-hour backward correction
  run(1000);
  assert(!CurrentReadings::occupied && CurrentReadings::total == 360);
  world(300000);
  pir(); run(60); pir();
  CurrentReadings::occupancyStartTime = 0;               // zero wall start
  Clock::trusted = true;
  run(1000);
  assert(!CurrentReadings::occupied && CurrentReadings::total == 360);
  // A trusted piece with a backward step is still discarded; so is a trusted zero start.
  world(300000);
  Clock::trusted = true;
  pir(); run(60); pir(); g_now -= 36000; run(1000);
  assert(!CurrentReadings::occupied && CurrentReadings::total == 0 && Log.count("OccAnom") == 1);
  world(300000);
  Clock::trusted = true;
  pir(); CurrentReadings::occupancyStartTime = 0; run(1000);
  assert(!CurrentReadings::occupied && CurrentReadings::total == 0 && Log.count("OccAnom") == 1);
}

// A fresh piece after each close: its start is its own (millis and flag are not carried over).
void testNextPieceStartsClean() {
  world(300000);
  pir(); const uint32_t before = session.occupancyStartMs; run(400);
  assert(!CurrentReadings::occupied && CurrentReadings::total == 300);
  run(5000);
  pir();
  assert(session.occupancyStartMs > before + 5000000UL);
  run(400);
  assert(CurrentReadings::total == 600);                 // not 300 + 5300
}

// A mode that does not report on occupancy changes still credits, without a REPORTING transition.
void testNoReportInQuietModes() {
  world(300000);
  SystemConfig::connectionMode = SystemConfig::DISCONNECTED_KEEP_ALIVE;
  pir(); run(400);
  assert(CurrentReadings::total == 300 && reports == 0 && unoccupied == 1);
  SystemConfig::connectionMode = SystemConfig::INTERMITTENT_KEEP_ALIVE;
}

// Trust returned mid-piece and the day's boundary is due: the explicit-closeAt close still credits on-time.
void testBoundaryCloseOfAnUntrustedPiece() {
  world(300000);
  pir(); run(100);
  Clock::trusted = true; Clock::open = Clock::Openness::Closed; DailyBoundary::boundary = g_now - 50;
  const OccupancyCloseResult r = closeOccupancySessionSafely("daily-cleanup", DailyBoundary::boundary);
  assert(r.valid && !r.stillOpen && !CurrentReadings::occupied);
  assert(r.sessionSeconds == 300);                       // measured (last PIR to expiry), not the wall span
  Clock::open = Clock::Openness::Unknown;
}

int main() {
  testDev09Replay();
  testControlCreditsEachPieceItsOwnOnTime();
  testRebootStraddlerCreditsPostBootOnly();
  testPieceOpenedUntrustedKeepsMillisWhenTrustReturns();
  testTrustedPieceUnchanged();
  testTrustedCloseCapsAtDebounceExpiry();
  testEarlierTrustedCapsStillWin();
  testZeroLastEventSkipsCap();
  testTrustedCapAcrossMillisWrap();
  testClosedPieceClearsFieldsAndReopenSetsThem();
  testPieceIgnoresWallStartChecks();
  testNextPieceStartsClean();
  testNoReportInQuietModes();
  testBoundaryCloseOfAnUntrustedPiece();
  std::cout << "driver ok\n";
  return 0;
}
CPP
  } > "$out"
  clang++ -std=c++17 -w -o "$work/driver" "$out" && "$work/driver"
}
build_and_run "$src/state/State_Common.h" "$src/state/State_Modes.cpp"
print "driver and structure ok"

# --- mutations: each must fail the driver or the structural checks ------------
mutate() {  # name file old new
  local name="$1" file="$2" old="$3" new="$4" m="$work/mut"
  rm -rf "$m"; mkdir -p "$m/state"
  cp "$src/state/State_Common.h" "$src/state/State_Modes.cpp" "$src/state/StateMachine.h" "$m/state/"
  cp "$src/Generalized-Core-Counter.cpp" "$m/"
  cp "$src/state/State_Report.cpp" "$m/state/"

[Output truncated. Use view_range=[424, ...] to continue reading. In your next response, you may batch this with other view calls. File has at least 471 lines.]
```

</details>


---

<sub>11s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/FIELD\_MEANINGS\_REFERENCE.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/FIELD_MEANINGS_REFERENCE.md (lines 1-120)`

<details>
<summary>82 lines</summary>

```
# Field Meanings Reference

This document captures source-traced interpretations of logging fields and patterns observed in field telemetry. These are established through code inspection and live testing, not pattern-matching — intended to prevent repeated re-derivation and misreading across health checks and investigations.

## Sleep and Teardown Logging

### `Sleep: td=Xms cloud=Xms modem=Xms standby=Y/Y mode=Z tier=W occ=V`

**Source:** `State_Sleep.cpp` lines ~1085, disconnect-detection branch  
**Represents:** Teardown-completion measurement, fired **BEFORE** actual sleep-mode decision (not the sleep mode itself)

**Components:**
- `td=` = total teardown elapsed (disconnect request to ready-to-sleep)
- `cloud=` = cloud disconnect elapsed
- `modem=` = modem-off elapsed
- `standby=Y/Y` = network standby requested/effective flags
- `mode=` = **connectivity mode** (INT=INTERMITTENT, IKA=INTERMITTENT_KEEP_ALIVE, DISC=DISCONNECTED, CONN=CONNECTED), **NOT sleep mode**
- `tier=` = battery reporting tier (H/HEALTHY, C/CONSERVING, CR/CRITICAL, S/SURVIVAL)
- `occ=` = occupancy state

**When HIBERNATE actually occurs:** Logged separately as `Sleep: HIBERNATE reason=closed dur=Xs wakePin=X` (source line ~1085, after teardown measurement).

**Important:** A standard `Sleep: td=...` line with `mode=INT` does NOT indicate INTERMITTENT sleep mode; it indicates INTERMITTENT connectivity mode at the time of teardown measurement. The actual sleep decision happens after this line fires. **To distinguish HIBERNATE from INTERMITTENT sleep, check uptime counter behavior at wake, not this teardown log.**

---

### `TimeDiag: tz=... valid=... epoch=... utc=... local=... open=... close=... isOpen=... trusted=... openness=... syncAgeMs=... lastSyncEpoch=...`

**Represents:** Time diagnostic. Logged on entry to Idle, when `isOpen`, `openness`, `trusted` or `valid` changes while CONNECTED in Idle, and once per sleep prep.  
**Components:**
- `isOpen` = whether currently within business hours (open/close window); 0=closed, 1=open
- `open=` and `close=` = configured business hours (6-22 by default)
- `utc=` and `local=` = time readings in both zones

---

### `LoopStage: stage=SLEEP_PREP elapsed=Xms state=Y q=Z connMs=...`

**Represents:** Sleep-preparation-span timing measurement (how long the SLEEP_PREP stage took)  
**Components:**
- `elapsed=` = time since SLEEP_PREP began
- `connMs=` = connection attempt duration in this cycle
- `q=` = queue depth at time of measurement

---

### `HibernateDiag: ...`

**Represents:** HIBERNATE eligibility check (various conditions logged as pass/fail)  
**Patterns:**
- `HibernateDiag: pass` = all checks passed, HIBERNATE will be attempted
- `HibernateDiag: fail=REASON` = HIBERNATE blocked by reason (e.g., `fail=disabled`, `fail=rtc_invalid`, `fail=duration requested=X`)

---

## Serial Communication and Disconnect Patterns

### USB CDC Disconnection After Sleep Modes

**Mechanism:** The `Sleep: td=...` log followed by rapid `SERIAL_DISCONNECTED` event indicates a **CDC peripheral power-down race condition**.

The USB CDC connection drops as part of sleep (HIBERNATE or other low-power modes) power-down sequence — the MCU cuts power to peripherals during entry. Any log line printed immediately before disconnect competes with the USB link shutdown; may or may not reach the forwarder's buffer before the connection is lost.

**This is NOT a cloud transmission issue.** The serial forwarder reads USB CDC locally and independently of cellular/cloud connectivity. Expected behavior: last received log may be incomplete or missing in timeline when device powers down hard.

---

## Reset Codes and Boot Paths

### `Boot: reset=X` Codes

**Source:** Device OS boot diagnostics  
**Meanings:**
- **30 (POWER_MANAGEMENT):** Proper wake from HIBERNATE (expected after HIBERNATE cycle)
- **20 (PIN_RESET):** External pin reset or other wake source (not HIBERNATE)
- **40 (WATCHDOG):** Watchdog timer expired (device stalled/hung)
- **Other codes:** See Device OS documentation for complete reference

**Important:** Uptime counter behavior distinguishes sleep modes reliably:
- **Continuous climb:** Device running without reboot (INTERMITTENT sleep, cloud operations, etc.)
- **Reset to low value:** MCU reboot occurred (HIBERNATE exit, watchdog reset, hard reset)
- **Interpretation:** If uptime **decreases** between two timestamped log entries, an MCU reboot definitely occurred between them. HIBERNATE causes MCU reset on wake; INTERMITTENT sleep never resets uptime.

---

## Power Source and Profile Selection

### PowerDiag Fields: `source=` and `profile=`

**Sources (from Device OS `System.powerSource()`):**
- `USB_HOST` = USB enumerated + VBUS present (code 2)
- `USB_ADAPTER` = USB adapter (code 3)
- `VIN` = VIN line power (code 1)
- `UNKNOWN` = Power source unrecognized (code 0)
- `UNAVAILABLE` = Initial/transient state before first valid reading

**Profiles (PMIC power configuration):**
- `UsbBench` = USB charging profile (3.88V min, 4.112V charge, 896mA limit)
- `Solar` = Solar charging profile (5.08V min, 4.208V charge, 900mA limit)
- `NotApplicable` = No PMIC or uninitialized state

**Selection Logic (PowerManager.cpp):**
- VIN source → always select Solar profile
- USB source → always select UsbBench profile
- BATTERY or UNKNOWN source → use last-applied profile (if valid), else fallback to configured default (Solar if `solarPowerMode` enabled, else UsbBench)

---

### `ChargeDiag src=` Is Raw; `PowerDiag source=` Is Effective

`ChargeDiag`'s `src=` field is the **raw, uncorrected** PMIC sample, deliberately
kept independent of `PowerSourceOverride` so it survives as ground-truth
evidence. `PowerDiag`'s `source=` is the **corrected, effective** value actually
used for profile selection and cloud telemetry. The two diverging in adjacent
log lines is expected, not a defect.

Read `source=` for analysis. See the section "Mixed Corrected/Raw Power Source
Values: `ChargeDiag src=` vs `PowerDiag source=`" below for the full
explanation and a confirmed instance.
```

</details>


---

<sub>11s</sub>

### `view` — Failed

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/State\_Common.h.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/State_Common.h (lines 1-end)`

```
Path does not exist
```


---

<sub>11s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/README.md.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/README.md (lines 1-160)`

<details>
<summary>109 lines</summary>

````
## Project Context

This repository includes key documentation files that contributors and AI coding assistants should review before proposing major changes:

- `PROJECT_STATUS.md` - Project purpose, current priorities, architecture principles, and constraints
- `ARCHITECTURE_OVERVIEW.md` - Detailed system architecture and design patterns
- `AI_DEVELOPMENT_WORKFLOW.md` - Development workflow and guidelines for AI-assisted engineering

# Generalized-Core-Counter

**Version:** v50.3 | **Latest:** Clock trust carries for days without the cloud (#259), alert reporting (#231), occupancy debounce default 300000 ms (#232), BatteryHealth cstddef build fix (#261), no report timestamp while the clock is untrusted (#264), TimeDiag trusted=/openness= first (#266), last HIBERNATE result in the device-status ledger (#268)

Generalized-Core-Counter is a Particle firmware core for low-power outdoor sensor deployments that need flexible sensing modes, field-safe connectivity behavior, and durable configuration management. The v14 release packages cloud recovery tuning and release-safe logging cleanup without changing the existing production power, sleep, connectivity, watchdog, ledger, or PMIC behavior.

## Release Focus

- Production-ready Raleigh Boron soak release built from the tested watchdog-forensics baseline.
- Watchdog forensic visibility across resets via retained counters and startup telemetry.
- Occupancy close validation and anomaly logging to block impossible unsigned-wrap totals.
- PMIC contradiction forensic capture for low-SOC `Charged` or `Not Charging` events with no automatic remediation.

## Supported Platforms

- Particle Boron, Device OS `6.6.0`
- Particle Photon 2 / P2, Device OS `6.4.1` (does not currently build; see Build And Validation)
- Particle Argon, Device OS `6.4.1` (does not currently build; see Build And Validation)

The firmware is written to keep platform-specific power behavior behind platform guards. Cellular-only behaviors such as modem standby and AB1805 deep power-down apply only where the hardware supports them.

## Supported Sensor Patterns

- Counting mode for discrete events.
- Occupancy mode for occupied/unoccupied state with debounce and accumulated occupied time.
- Measurement mode for threshold-driven analog or custom sensors.
- Interrupt-driven and polling-driven sampling paths.

The current repository ships PIR support and the abstractions needed to add additional sensors through the `ISensor` interface and `SensorFactory`.

## Core Architecture

The application is a small explicit state machine with focused handler modules:

- `INITIALIZATION_STATE`
- `IDLE_STATE`
- `CONNECTING_STATE`
- `REPORTING_STATE`
- `SLEEPING_STATE`
- `FIRMWARE_UPDATE_STATE`
- `ERROR_STATE`

`Generalized-Core-Counter.cpp` owns global lifecycle, retained breadcrumbs, startup telemetry, and top-level supervision. State-specific behavior lives under `src/state/`. Power and connectivity policies live under `src/power/`. Cloud configuration and ledger publishing live under `src/cloud/`.

## Release Guardrails

Release v14 focuses on production-safe cloud recovery tuning and logging cleanup:

- No new runtime behavior changes.
- No sleep-policy changes.
- No watchdog-policy changes.
- No ledger lifecycle changes.
- No PMIC remediation-policy changes.

## Recovery Architecture

v11 adds a persisted long-duration connectivity failsafe on top of the existing bounded connect and teardown budgets.

Normal protection layers:

- Per-wake connect attempt budgets prevent indefinite cloud connect waits.
- Service and disconnect gates prevent the modem from remaining powered after work is complete or stuck.
- ThrashGuard detects no-progress state machine behavior.

Long-duration recovery ladder:

1. Stage 1: radio reset
2. Stage 2: `System.reset()`
3. Stage 3: AB1805 `deepPowerDown()`

The ladder persists its stage and count in `sysStatus` so it can escalate across resets. A successful cloud connection clears the recovery state. The supervisor now defers action while `CONNECTING_STATE` still owns an in-budget connect attempt, which prevents the long-duration monitor from fighting the short-term connect policy.

See [docs/recovery-architecture.md](docs/recovery-architecture.md) for the operator-facing description.

## Power And Connectivity Model

Connectivity and power policy are centralized in `ConnectivityPolicy.h`. The important operational guardrails are:

- Production failsafe stale threshold: `12h`
- Production failsafe cooldown: `6h`
- Production failsafe jitter cap: `30m`
- Connect attempt default budget: `5m`
- Periodic deep connect budget: `11m`
- Cloud operations gate: `30s`
- Output-ledger sync gate: `70s` cellular, `30s` Wi-Fi

Battery-aware connection behavior can reduce connectivity aggressiveness as state of charge drops. Occupancy keep-alive is retained only when the platform and current battery tier can justify it.

## Build Flags

### `CONNECTIVITY_FAILSAFE_TEST_MODE`

`CONNECTIVITY_FAILSAFE_TEST_MODE` exists only to validate the long-duration recovery ladder on the bench.

When enabled, it changes only the failsafe timing:

- stale threshold: `5m`
- cooldown: `15m`
- jitter: `0s`
- closed-hours sleep cap: `60s`

Production rules:

- Default is `OFF` in `BuildProfile.h`.
- Do not enable it for soak or production builds.
- If you enabled it via `EXTRA_CFLAGS`, remove the flag or force `-DCONNECTIVITY_FAILSAFE_TEST_MODE=0` before cutting a release build.
- Production validation must confirm `FailsafeTest=0` in logs and production timing values in the failsafe boot line.

See <a href="docs/bench-validation.md">docs/bench-validation.md</a> for the short-threshold validation workflow.

### `ENABLE_PMIC_FORENSICS`

`ENABLE_PMIC_FORENSICS` gates only the PMIC contradiction forensic path introduced for v13.

- Default is `ON` in `BuildProfile.h` for release builds.
- When enabled, the firmware records retained PMIC contradiction counters and includes PMIC forensic fields in startup and device-status telemetry.
- When disabled, PMIC contradiction logging, counters, and PMIC-specific startup/device-status telemetry are compiled out.
- It does not affect watchdog breadcrumbs, occupancy protection, charging policy, connectivity policy, sleep policy, or watchdog policy.

## Ledger Configuration Model

The firmware uses Particle Ledger for both cloud-to-device configuration and device-to-cloud status visibility.

| Ledger | Scope | Direction | Purpose |
| --- | --- | --- | --- |
| `default-settings` | Product | Cloud to device | Product-wide default configuration |
| `device-settings` | Device | Cloud to device | Per-device overrides |
| `device-status` | Device | Device to cloud | Current applied configuration and status snapshot |
| `device-data` | Device | Device to cloud | Latest sensor data |

Typical flow:

1. Device boots and connects.
2. Product defaults sync first.
3. Device overrides sync if present.
4. Merged configuration is applied to persistent storage.
5. Device publishes `device-status` so Console reflects what is actually running.

This split allows offline edits in Console without requiring the device to stay continuously connected.

### Configuration Shape

```json
{
  "messaging": {
    "serial": false,
    "verboseMode": false,
    "verboseTimeoutMin": 60
  },
  "sensor": {
    "type": 1,
    "setting1": 5000,
````

</details>


---

<sub>15s</sub>

### Copilot

The work order limits changes to the host driver and field reference. I found the driver’s scratch path also needs updating to the authorized `stage6-fix` directory; next I’m reading the mutation harness and exact production condition before making the two-file change.

---

<sub>15s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted\_piece\_c2\_test.sh.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted_piece_c2_test.sh (lines 424-end)`

<details>
<summary>44 lines</summary>

```
  python3 - "$m/$file" "$old" "$new" <<'PY'
import sys
p, old, new = sys.argv[1:]
s = open(p).read()
if s.count(old) != 1:
    print("MUTATION_NOT_APPLIED:", old, s.count(old)); sys.exit(3)
open(p, "w").write(s.replace(old, new))
PY
  (( $? == 0 )) || { print -u2 "mutation did not apply: $name"; exit 1; }
  local caught=0
  check_structure "$m" >/dev/null 2>&1 || caught=1
  build_and_run "$m/state/State_Common.h" "$m/state/State_Modes.cpp" >/dev/null 2>&1 || caught=1
  if (( caught )); then print "caught: $name"; else print -u2 "NOT CAUGHT: $name"; exit 1; fi
}

mutate "keep the B2 re-arm for an untrusted piece" state/State_Common.h "const bool piece = occupied && session.pieceUntrusted;" "const bool piece = false;"
mutate "credit the wall span" state/State_Common.h "rawSessionSeconds = (CurrentReadings::get_lastOccupancyEvent() - session.occupancyStartMs + occupancyDebounceMs()) / 1000UL;" "rawSessionSeconds = (long long)Time.now() - (long long)start;"
mutate "credit from the persisted wall start" state/State_Common.h "- session.occupancyStartMs +" "- (uint32_t)CurrentReadings::get_occupancyStartTime() +"
mutate "one-debounce fallback at boot" state/State_Common.h "		durationComputable = true;
		Log.info(\"Occ: untrusted" "		if (session.occupancyStartMs == 0) rawSessionSeconds += occupancyDebounceMs() / 1000UL;
		durationComputable = true;
		Log.info(\"Occ: untrusted"
mutate "start a trusted piece on millis()" state/State_Common.h "const bool piece = occupied && session.pieceUntrusted;" "const bool piece = occupied;"
mutate "mark a trusted piece untrusted at open" state/State_Modes.cpp $'\n      session.pieceUntrusted = !Clock::isTrusted();' $'\n      session.pieceUntrusted = true;'
mutate "drop the report call" state/State_Modes.cpp "if (reportNow && !closeResult.stillOpen) {
      session.occupancyChangeTriggered = true;
      if (state == IDLE_STATE) {
        transitionTo(REPORTING_STATE, \"occupancy cleared\");" "if (false) {
      session.occupancyChangeTriggered = true;
      if (state == IDLE_STATE) {
        transitionTo(REPORTING_STATE, \"occupancy cleared\");"
mutate "reuse the old piece's start (awake open)" state/State_Modes.cpp $'\n      session.occupancyStartMs = millis();\n' $'\n'
mutate "straddler not marked at boot" Generalized-Core-Counter.cpp "session.pieceUntrusted = CurrentReadings::get_occupied() && !Clock::isTrusted();" "session.pieceUntrusted = false;"
mutate "wake close gated on the LED again" state/State_Modes.cpp "(signalLEDStatus() || (session.pieceUntrusted && CurrentReadings::get_occupied()))" "signalLEDStatus()"

mutate "close leaves the piece start stale" state/State_Common.h "session.pieceUntrusted = false; session.occupancyStartMs = 0;" "session.pieceUntrusted = false;"
mutate "close leaves the piece flag set" state/State_Common.h "session.pieceUntrusted = false; session.occupancyStartMs = 0;" "session.occupancyStartMs = 0;"
mutate "boundary reopen without the piece fields" state/State_Report.cpp "      session.occupancyStartMs = millis(); session.pieceUntrusted = !Clock::isTrusted();  // trusted piece
" ""
mutate "boot restore without occupancyStartMs" Generalized-Core-Counter.cpp " session.occupancyStartMs = millis();  // straddler" "  // straddler"
mutate "restore start==0 check for pieces" state/State_Common.h "bool invalid = !piece && (!timeValid || start == 0);" "bool invalid = (!timeValid && !piece) || start == 0;"
mutate "restore start>now+5 check for pieces" state/State_Common.h "if (!piece && timeValid && start > now + 5) {" "if (timeValid && start > now + 5) {"
mutate "remove the trusted debounce-expiry cap" state/State_Common.h $'\tconst uint32_t last = CurrentReadings::get_lastOccupancyEvent();\n\tif (timeValid && !piece && last != 0) {\n\t\tconst uint32_t elapsed = (uint32_t)millis() - last;\n\t\tconst time_t expiry = now - (time_t)(elapsed / 1000UL) + (time_t)(occupancyDebounceMs() / 1000UL);\n\t\tcloseAt = std::min(closeAt, expiry);\n\t}\n' ""
mutate "turn the trusted debounce cap into a floor" state/State_Common.h "closeAt = std::min(closeAt, expiry);" "closeAt = std::max(closeAt, expiry);"
mutate "drop the zero-last guard" state/State_Common.h "if (timeValid && !piece && last != 0) {" "if (timeValid && !piece) {"

print "untrusted_piece_c2_test: piece paths, trusted debounce-expiry caps and all mutations detected"
```

</details>


---

<sub>15s</sub>

### `rg`

**closeOccupancySessionSafely|previousTotal|occupancySessionBootAnchor**

`"closeOccupancySessionSafely|previousTotal|occupancySessionBootAnchor" (src/state/State_Common.h)`

<details>
<summary>162 matches</summary>

```
[grep content: 160 matches across 1 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state; delimited groups]

State_Common.h (160 match(es)):
  303- 					 report ? 1 : 0);
  304- }
  305- 
  306- /**
  307-  * @brief Result of safely closing an occupancy session.
  308-  */
  309- struct OccupancyCloseResult {
  310- 	bool valid = false;
  311- 	uint32_t sessionSeconds = 0;
  312- 	uint32_t totalSeconds = 0;
  313- 	bool stillOpen = false;
  314- };
  315- 
  316- /**
  317-  * @brief The occupancy debounce period in milliseconds.
  318-  *
  319-  * @details sensor.setting1 when configured, otherwise the runtime default.
  320-  *          This is the single definition used by the debounce checks and by
  321:  *          the cross-boot credit cap in closeOccupancySessionSafely().
  322-  */
  323- inline uint32_t occupancyDebounceMs() {
  324- 	return Config::occupancyDebounceMsForRuntime();
  325- }
  326- 
  327- /**
  328-  * @brief Milliseconds until the occupancy debounce expires (0 when expired).
  329-  *
  330-  * @details The single debounce-expiry predicate, on millis() and
  331-  *          lastOccupancyEvent only (no wall clock). A zero lastOccupancyEvent
  332-  *          (boot clear) re-arms to now so it never expires immediately.
  333-  */
  334- inline uint32_t debounceRemainingMs() {
  335- 	uint32_t last = CurrentReadings::get_lastOccupancyEvent();
  336- 	if (last == 0) {
  337- 		last = millis();
  338- 		CurrentReadings::set_lastOccupancyEvent(last);
  339- 	}
  340- 	const uint32_t elapsed = millis() - last;
  341- 	const uint32_t debounceMs = occupancyDebounceMs();
  342- 	return elapsed >= debounceMs ? 0 : debounceMs - elapsed;
  343- }
  344- 
  345- /**
  346-  * @brief Safely closes the current occupancy session and guards wrapped time math.
  347-  *
  348-  * Unsigned subtraction of closeAt - occupancyStartTime can wrap into a huge
  349-  * bogus duration if the stored start time is zero or in the future.
  350-  *
  351-  * @param path Short caller label for anomaly logs
  352-  * @param closeAt Epoch to credit the current occupancy session through
  353-  * @return Close result including the session duration and new total on valid close
  354-  */
  355: inline OccupancyCloseResult closeOccupancySessionSafely(const char *path, time_t closeAt = Time.now()) {
  356- 	OccupancyCloseResult result;
  357- 	const bool occupied = CurrentReadings::get_occupied();
  358- 	const int8_t alertCode = RecoveryState::get_alertCode();
  359- 	// WO-2026-09-19 Step 3b: Clock::isTrusted(), not isTimeValid() - the
  360- 	// duration arithmetic below (now - start) must not run on an RTC-seeded-
  361- 	// but-unconfirmed epoch, which can produce a wildly wrong session length.
  362- 	const bool timeValid = Clock::isTrusted();
  363- 	// WO-2026-11-03-006: a piece opened untrusted is measured on millis() for its
  364- 	// whole life (no wall clock, even if trust returns): credit its on-time up to
  365- 	// the debounce expiry, then close it so the next PIR opens a new piece.
  366- 	const bool piece = occupied && session.pieceUntrusted;
  367- 	// WO-2026-10-04-001 item B2 (a trusted piece that loses trust): keep it open,
  368- 	// credit nothing and re-arm the debounce.
  369- 	if (!timeValid && occupied && !piece) {
  370- 		CurrentReadings::set_lastOccupancyEvent(millis());
  371- 		result.stillOpen = true;
  372- 		return result;
  373- 	}
  374- 	const time_t now = Time.now();
  375- 	const time_t start = CurrentReadings::get_occupancyStartTime();
  376- 	// WO-2026-10-29-002: credit no later than the last close boundary. The
  377- 	// daily-cleanup call passes that same boundary, so it is unchanged.
  378- 	if (occupancyIgnoredWhenClosed()) {
  379- 		const time_t boundary = DailyBoundary::check(now).boundary;
  380- 		if (start < boundary) closeAt = std::min(closeAt, boundary);
  381- 	}
  382- 	// WO-2026-10-04-001 item B3: the first trusted close of a session that was
  383- 	// already open at boot credits no later than this boot started, and no
  384- 	// later than one debounce past the last evidence the session was open.
  385: 	if (session.occupancySessionBootAnchor != 0) {
  386- 		const time_t bootEpoch = now - (time_t)(millis() / 1000UL);
  387: 		const time_t anchor = session.occupancySessionBootAnchor;
  388: 		session.occupancySessionBootAnchor = 0;
  389- 		closeAt = std::min(closeAt, std::min(bootEpoch, anchor + (time_t)(occupancyDebounceMs() / 1000UL)));
  390- 	}
  391- 	const uint32_t last = CurrentReadings::get_lastOccupancyEvent();
  392- 	if (timeValid && !piece && last != 0) {
  393- 		const uint32_t elapsed = (uint32_t)millis() - last;
  394- 		const time_t expiry = now - (time_t)(elapsed / 1000UL) + (time_t)(occupancyDebounceMs() / 1000UL);
  395- 		closeAt = std::min(closeAt, expiry);
  396- 	}
  397: 	const uint32_t previousTotal = CurrentReadings::get_totalOccupiedSeconds();
  398: 	result.totalSeconds = previousTotal;
  399- 
  400- 	bool durationComputable = false;
  401- 	long long rawSessionSeconds = 0;
  402- 	uint32_t sessionSeconds = 0;
  403- 	bool invalid = !piece && (!timeValid || start == 0);
  404- 
  405- 	if (piece) {
  406- 		rawSessionSeconds = (CurrentReadings::get_lastOccupancyEvent() - session.occupancyStartMs + occupancyDebounceMs()) / 1000UL;
  407- 		durationComputable = true;
  408- 		Log.info("Occ: untrusted piece credit=%lld start=%lu", rawSessionSeconds, (unsigned long)session.occupancyStartMs);
  409- 	} else if (timeValid && start != 0) {
  410- 		time_t effectiveStart = start;
  411- 		if (start > now && start <= now + 5) {
  412- 			effectiveStart = now;
  413- 		}
  414- 		if (effectiveStart > closeAt) {
  415- 			effectiveStart = closeAt;
  416- 		}
  417- 		rawSessionSeconds = (long long)closeAt - (long long)effectiveStart;
  418- 		durationComputable = true;
  419- 	}
  420- 
  421- 	if (!piece && timeValid && start > now + 5) {
  422- 		invalid = true;
  423- 	}
  424- 
  425- 	if (!invalid && durationComputable) {
  426- 		sessionSeconds = (uint32_t)rawSessionSeconds;
  427: 		const uint32_t newTotal = previousTotal + sessionSeconds;
  428- 		if (sessionSeconds > 86400UL || newTotal > 86400UL) {
  429- 			invalid = true;
  430- 		} else {
  431- 			CurrentReadings::set_totalOccupiedSeconds(newTotal);
  432- 			result.valid = true;
  433- 			result.sessionSeconds = sessionSeconds;
  434- 			result.totalSeconds = newTotal;
  435- 		}
  436- 	} else if (!invalid) {
  437- 		invalid = true;
  438- 	}
  439- 
  440- 	if (invalid) {
  441- 		char sessionBuf[24];
  442- 		if (durationComputable) {
  443- 			snprintf(sessionBuf, sizeof(sessionBuf), "%lld", rawSessionSeconds);
  444- 		} else {
  445- 			strncpy(sessionBuf, "na", sizeof(sessionBuf));
  446- 			sessionBuf[sizeof(sessionBuf) - 1] = '\0';
  447- 		}
  448- 		Log.warn("OccAnom: path=%s now=%lu start=%lu prev=%lu dur=%s occ=%d alert=%d",
  449- 					 path ? path : "?",
  450- 					 (unsigned long)closeAt,
  451- 					 (unsigned long)start,
  452: 					 (unsigned long)previousTotal,
  453- 					 sessionBuf,
  454- 					 occupied ? 1 : 0,
  455- 					 (int)alertCode);
  456- 	}
  457- 
  458- 	CurrentReadings::set_occupied(false);
  459- 	session.pieceUntrusted = false; session.occupancyStartMs = 0;
  460- 	CurrentReadings::set_occupancyStartTime(0);
  461- 	return result;
  462- }
```

</details>


---

<sub>15s</sub>

### `rg`

**Occ:|session=|total=**

`"Occ:|session=|total=" (docs/FIELD_MEANINGS_REFERENCE.md)`

```
No matches found.
```


---

<sub>15s</sub>

### `glob`

**tests/\*.{sh,py}**

`"tests/*.{sh,py}"`

<details>
<summary>140 matches</summary>

```
[glob: 137 path(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests; grouped by directory]

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/ (137 path(s))
  alert19_clears_after_report_test.sh
  awake_cycle_counters_test.sh
  battery_authority_commit_sites_structural_test.py
  battery_authority_seam_structural_test.py
  battery_authority_structural_test.py
  battery_health_test.sh
  battery_tier_guard_test.sh
  boron_soc_commit_test.py
  build_flags_witness_test.sh
  bump_version_scheme_test.sh
  charge_inhibit_thermal_test.sh
  clock_hibernate_helpers_move_structural_test.py
  clock_openness_test.sh
  clock_owner_structural_test.py
  clock_resync_wiring_test.py
  clock_status_republish_test.sh
  clock_trust_carry_test.sh
  clock_trust_standard_structural_test.py
  close_before_night_sleep_test.py
  config_window_hold_test.sh
  conn_phase_modem_off_test.sh
  connect_attempt_counter_test.sh
  connect_decision_test.sh
  connect_hold_base_delta.py
  connect_hold_wiring_test.sh
  connect_no_modem_wait_structural_test.py
  connected_online_last_connection_test.sh
  connection_mode_downgrade_structural_test.py
  connection_mode_downgrade_test.sh
  connection_signal_validity_test.sh
  connectivity_failsafe_move_structural_test.py
  connectivity_failsafe_open_hours_test.sh
  connectivity_failsafe_stage1_retired_test.py
  connectivity_failsafe_unknown_openness_test.sh
  daily_cleanup_boundary_test.py
  debounce_awake_pir_test.sh
  debounce_default_test.sh
  debounce_expiry_c1_test.sh
  debounce_single_source_structural_test.py
  debounce_sleep_plan_cap_test.sh
  default_settings_coverage_test.py
  default_timezone_test.sh
  deliberate_reset_flush_test.py
  exerciser_baseline_test.py
  external_rtc_structural_test.py
  external_watchdog_feed_test.py
  facade_header_isolation_test.py
  failsafe_cadence_rule_test.sh
  firmware_update_dwell_test.sh
  firmware_update_wiring_structural_test.py
  hibernate_cycle_single_owner_structural_test.py
  hibernate_result_structural_test.py
  hibernate_result_test.sh
  hibernate_wake_diagnostics_test.sh
  hour_rules_test.sh
  hourly_while_occupied_test.sh
  idle_timediag_on_change_test.sh
  ledger_no_retry_test.sh
  loop_forensics_move_structural_test.py
  loop_stage_sleep_prep_exclusion_test.py
  modem_health_equivalence_test.sh
  modem_health_owner_structural_test.py
  modem_teardown_confirmation_logging_test.py
  nightly_heap_guard_flush_test.sh
  occupancy_ends_at_close_structural_test.py
  occupancy_report_by_mode_test.sh
  occupancy_session_restart_test.sh
  occupancy_start_time_clamp_test.sh
  oom_immediate_reset_test.sh
  persisted_layout_preservation_test.py
  persistence_facade_behavior_test.sh
  persistence_facade_fanin_structural_test.py
  pir_sensor_lifecycle_test.sh
  pir_sensor_reset_totals_test.sh
  pmic_fault_monitor_test.sh
  pmic_latch_call_site_structural_test.py
  power_composition_test.sh
  power_constants_structural_test.py
  power_constants_values_test.sh
  power_consumer_regression_test.sh
  power_diagnostics_batch_test.sh
  power_diagnostics_log_guard_test.sh
  power_source_override_test.sh
  power_tier_test.sh
  pre_bind_rtc_test.py
  publish_with_ack_structural_test.py
  release_flags_guard_test.sh
  release_title.sh
  release_upload_job_test.py
  report_payload_fields_test.py
  report_payload_golden_test.sh
  report_publisher_move_structural_test.py
  reporting_interval_cap_test.sh
  reporting_interval_store_seam_structural_test.py
  reporting_policy_adapter_test.sh
  reporting_policy_clock_owner_structural_test.py
  reset_cause_structural_test.py
  reset_reason_guard_structural_test.py
  reset_wiring_test.sh
  retained_boot_structural_test.py
  retained_boot_test.sh
  rtc_skew_test.sh
  s2_alarm_watchdog_wake_structural_test.py
  s2_hibernate_normalise.py
  s2_transcript_normalise.py
  s3_timed_power_off_test.sh
  sensor_type_source_test.sh
  sensor_wake_source_test.sh
  serial_settle_test.py
  sleep_breadcrumb_sequence_test.py
  sleep_cloud_gate_equivalence_test.sh
  sleep_cloud_gate_structural_test.py
  sleep_config_leak_test.sh
  sleep_config_ownership_structural_test.py
  sleep_duration_consumes_openness_test.py
  sleep_execution_equivalence_test.sh
  sleep_execution_structural_test.py
  sleep_gate_modem_off_test.sh
  sleep_plan_equivalence_test.sh
  sleep_plan_structural_test.py
  sleep_preflight_equivalence_test.sh
  sleep_preflight_structural_test.py
  sleep_teardown_equivalence_test.sh
  sleep_teardown_structural_test.py
  sleep_wake_equivalence_test.sh
  sleep_wake_structural_test.py
  standby_latch_daily_clear_test.sh
  storm_reason_qualifies_test.sh
  thermal_coupling_structural_test.py
  thermal_threshold_migration_test.sh
  untrusted_piece_c2_test.sh
  version_guard_preprocessor_test.sh
  wake_gate_single_owner_structural_test.py
  wake_summary_led_test.sh
  watchdog_alert_code_test.sh
  watchdog_inferred_classification_test.sh
  webhook_timeout_range_test.py

[extensions: .sh=77, .py=60]
```

</details>


---

<sub>15s</sub>

### `glob`

**tests/\*\*/\*.{sh,py}**

`"tests/**/*.{sh,py}"`

<details>
<summary>140 matches</summary>

```
[glob: 137 path(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests; grouped by directory]

/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/ (137 path(s))
  alert19_clears_after_report_test.sh
  awake_cycle_counters_test.sh
  battery_authority_commit_sites_structural_test.py
  battery_authority_seam_structural_test.py
  battery_authority_structural_test.py
  battery_health_test.sh
  battery_tier_guard_test.sh
  boron_soc_commit_test.py
  build_flags_witness_test.sh
  bump_version_scheme_test.sh
  charge_inhibit_thermal_test.sh
  clock_hibernate_helpers_move_structural_test.py
  clock_openness_test.sh
  clock_owner_structural_test.py
  clock_resync_wiring_test.py
  clock_status_republish_test.sh
  clock_trust_carry_test.sh
  clock_trust_standard_structural_test.py
  close_before_night_sleep_test.py
  config_window_hold_test.sh
  conn_phase_modem_off_test.sh
  connect_attempt_counter_test.sh
  connect_decision_test.sh
  connect_hold_base_delta.py
  connect_hold_wiring_test.sh
  connect_no_modem_wait_structural_test.py
  connected_online_last_connection_test.sh
  connection_mode_downgrade_structural_test.py
  connection_mode_downgrade_test.sh
  connection_signal_validity_test.sh
  connectivity_failsafe_move_structural_test.py
  connectivity_failsafe_open_hours_test.sh
  connectivity_failsafe_stage1_retired_test.py
  connectivity_failsafe_unknown_openness_test.sh
  daily_cleanup_boundary_test.py
  debounce_awake_pir_test.sh
  debounce_default_test.sh
  debounce_expiry_c1_test.sh
  debounce_single_source_structural_test.py
  debounce_sleep_plan_cap_test.sh
  default_settings_coverage_test.py
  default_timezone_test.sh
  deliberate_reset_flush_test.py
  exerciser_baseline_test.py
  external_rtc_structural_test.py
  external_watchdog_feed_test.py
  facade_header_isolation_test.py
  failsafe_cadence_rule_test.sh
  firmware_update_dwell_test.sh
  firmware_update_wiring_structural_test.py
  hibernate_cycle_single_owner_structural_test.py
  hibernate_result_structural_test.py
  hibernate_result_test.sh
  hibernate_wake_diagnostics_test.sh
  hour_rules_test.sh
  hourly_while_occupied_test.sh
  idle_timediag_on_change_test.sh
  ledger_no_retry_test.sh
  loop_forensics_move_structural_test.py
  loop_stage_sleep_prep_exclusion_test.py
  modem_health_equivalence_test.sh
  modem_health_owner_structural_test.py
  modem_teardown_confirmation_logging_test.py
  nightly_heap_guard_flush_test.sh
  occupancy_ends_at_close_structural_test.py
  occupancy_report_by_mode_test.sh
  occupancy_session_restart_test.sh
  occupancy_start_time_clamp_test.sh
  oom_immediate_reset_test.sh
  persisted_layout_preservation_test.py
  persistence_facade_behavior_test.sh
  persistence_facade_fanin_structural_test.py
  pir_sensor_lifecycle_test.sh
  pir_sensor_reset_totals_test.sh
  pmic_fault_monitor_test.sh
  pmic_latch_call_site_structural_test.py
  power_composition_test.sh
  power_constants_structural_test.py
  power_constants_values_test.sh
  power_consumer_regression_test.sh
  power_diagnostics_batch_test.sh
  power_diagnostics_log_guard_test.sh
  power_source_override_test.sh
  power_tier_test.sh
  pre_bind_rtc_test.py
  publish_with_ack_structural_test.py
  release_flags_guard_test.sh
  release_title.sh
  release_upload_job_test.py
  report_payload_fields_test.py
  report_payload_golden_test.sh
  report_publisher_move_structural_test.py
  reporting_interval_cap_test.sh
  reporting_interval_store_seam_structural_test.py
  reporting_policy_adapter_test.sh
  reporting_policy_clock_owner_structural_test.py
  reset_cause_structural_test.py
  reset_reason_guard_structural_test.py
  reset_wiring_test.sh
  retained_boot_structural_test.py
  retained_boot_test.sh
  rtc_skew_test.sh
  s2_alarm_watchdog_wake_structural_test.py
  s2_hibernate_normalise.py
  s2_transcript_normalise.py
  s3_timed_power_off_test.sh
  sensor_type_source_test.sh
  sensor_wake_source_test.sh
  serial_settle_test.py
  sleep_breadcrumb_sequence_test.py
  sleep_cloud_gate_equivalence_test.sh
  sleep_cloud_gate_structural_test.py
  sleep_config_leak_test.sh
  sleep_config_ownership_structural_test.py
  sleep_duration_consumes_openness_test.py
  sleep_execution_equivalence_test.sh
  sleep_execution_structural_test.py
  sleep_gate_modem_off_test.sh
  sleep_plan_equivalence_test.sh
  sleep_plan_structural_test.py
  sleep_preflight_equivalence_test.sh
  sleep_preflight_structural_test.py
  sleep_teardown_equivalence_test.sh
  sleep_teardown_structural_test.py
  sleep_wake_equivalence_test.sh
  sleep_wake_structural_test.py
  standby_latch_daily_clear_test.sh
  storm_reason_qualifies_test.sh
  thermal_coupling_structural_test.py
  thermal_threshold_migration_test.sh
  untrusted_piece_c2_test.sh
  version_guard_preprocessor_test.sh
  wake_gate_single_owner_structural_test.py
  wake_summary_led_test.sh
  watchdog_alert_code_test.sh
  watchdog_inferred_classification_test.sh
  webhook_timeout_range_test.py

[extensions: .sh=77, .py=60]
```

</details>


---

<sub>29s</sub>

### Copilot

The implementation will add one structural contract check, two 2³¹-crossing behavioral cases under UBSan, the three required mutants, and a concise `Occ:` reference entry. Production source remains untouched.

---

<sub>29s</sub>

### `apply_patch`

<details>
<summary>Arguments</summary>

```json
"*** Begin Patch\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted_piece_c2_test.sh\n@@\n-work=\"$repo_root/build-tmp/WO-2026-12-21-001-stage6/untrusted_piece_c2_test\"\n+work=\"$repo_root/build-tmp/WO-2026-12-21-001-stage6-fix/untrusted_piece_c2_test\"\n@@\n-  python3 - \"$modes\" \"$app\" \"$r/state/StateMachine.h\" \"$r/state/State_Report.cpp\" <<'PY'\n+  python3 - \"$modes\" \"$app\" \"$r/state/StateMachine.h\" \"$r/state/State_Report.cpp\" \"$r/state/State_Common.h\" <<'PY'\n import re, sys\n-modes, app, sm, report = (open(p).read() for p in sys.argv[1:5])\n+modes, app, sm, report, common = (open(p).read() for p in sys.argv[1:6])\n def need(cond, msg):\n     if not cond:\n         print(\"FAILED:\", msg); sys.exit(1)\n@@\n need(\"session.occupancySessionBootAnchor = CurrentReadings::get_occupied() && !session.pieceUntrusted\" in app, \"the B3 boot anchor must stay for a trusted boot only\")\n need(\"pre-boot part dropped\" in app, \"setup() must log the dropped straddler part\")\n+# The trusted debounce-expiry cap keeps all three guards and remains between the boot cap and total arithmetic.\n+cap = \"if (timeValid && !piece && last != 0) {\"\n+need(common.count(cap) == 1, \"the trusted debounce-expiry cap must retain timeValid, !piece and last != 0\")\n+need(common.index(\"if (session.occupancySessionBootAnchor != 0) {\") < common.index(cap) < common.index(\"const uint32_t previousTotal\"), \"the trusted debounce-expiry cap must remain after the boot-anchor block and before previousTotal\")\n # RAM only.\n need(\"uint32_t occupancyStartMs\" in sm and \"bool pieceUntrusted\" in sm, \"piece fields must be SessionState (RAM) members\")\n PY\n@@\n void testTrustedCapAcrossMillisWrap() {\n   trusted_session(1000, 1605, 4294634296UL, 2000);\n   const OccupancyCloseResult r = closeOccupancySessionSafely(\"wrap\");\n   assert(r.valid && r.sessionSeconds == 570);\n }\n \n+void testTrustedCapAcrossSignedMillisBoundary() {\n+  trusted_session(1000, 1605, 2147483000UL, 2147484000UL);\n+  const OccupancyCloseResult shortElapsed = closeOccupancySessionSafely(\"signed-boundary-short\");\n+  assert(shortElapsed.valid && shortElapsed.sessionSeconds == 605);\n+\n+  trusted_session(1000, 1605, 2147483000UL, 2147884000UL);\n+  const OccupancyCloseResult longElapsed = closeOccupancySessionSafely(\"signed-boundary-long\");\n+  assert(longElapsed.valid && longElapsed.sessionSeconds == 504);\n+}\n+\n // Close clears both piece fields; the boundary reopen (a trusted piece) and a fresh open set them.\n void testClosedPieceClearsFieldsAndReopenSetsThem() {\n@@\n   testEarlierTrustedCapsStillWin();\n   testZeroLastEventSkipsCap();\n   testTrustedCapAcrossMillisWrap();\n+  testTrustedCapAcrossSignedMillisBoundary();\n   testClosedPieceClearsFieldsAndReopenSetsThem();\n@@\n-  clang++ -std=c++17 -w -o \"$work/driver\" \"$out\" && \"$work/driver\"\n+  clang++ -std=c++17 -w -fsanitize=undefined -fno-sanitize-recover -o \"$work/driver\" \"$out\" && \"$work/driver\"\n@@\n mutate \"turn the trusted debounce cap into a floor\" state/State_Common.h \"closeAt = std::min(closeAt, expiry);\" \"closeAt = std::max(closeAt, expiry);\"\n mutate \"drop the zero-last guard\" state/State_Common.h \"if (timeValid && !piece && last != 0) {\" \"if (timeValid && !piece) {\"\n+mutate \"use signed elapsed at the 2^31 boundary\" state/State_Common.h \"const uint32_t elapsed = (uint32_t)millis() - last;\" \"const int32_t elapsed = (int32_t)millis() - (int32_t)last;\"\n+mutate \"drop the timeValid cap guard\" state/State_Common.h \"if (timeValid && !piece && last != 0) {\" \"if (!piece && last != 0) {\"\n+mutate \"drop the piece cap guard\" state/State_Common.h \"if (timeValid && !piece && last != 0) {\" \"if (timeValid && last != 0) {\"\n \n print \"untrusted_piece_c2_test: piece paths, trusted debounce-expiry caps and all mutations detected\"\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/FIELD_MEANINGS_REFERENCE.md\n@@\n This document captures source-traced interpretations of logging fields and patterns observed in field telemetry. These are established through code inspection and live testing, not pattern-matching — intended to prevent repeated re-derivation and misreading across health checks and investigations.\n \n+### `Occ: ... session=<s> total=<s>`\n+\n+**Represents:** Session credit runs through the debounce expiry (last motion plus the debounce), not through the later wake or log time; an earlier boot-anchor or daily-boundary cap still wins.  \n+**Limitation:** If a PIR edge arrives during a stall but is consumed only after idle or sleep closes the expiring session, it starts the next session and up to the stall length can go uncredited (bounded and rare). The no-under-credit claim requires a stable clock with no wall-clock step between open and close.\n+\n ## Sleep and Teardown Logging\n*** End Patch\n"
```

</details>

```
Modified 2 file(s): /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted_piece_c2_test.sh, /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/FIELD_MEANINGS_REFERENCE.md
```


---

<sub>42s</sub>

### `bash`

**Run changed occupancy host test**

`$ zsh tests/untrusted_piece_c2_test.sh`

<details>
<summary>26 lines</summary>

```
driver ok
driver and structure ok
caught: keep the B2 re-arm for an untrusted piece
caught: credit the wall span
caught: credit from the persisted wall start
caught: one-debounce fallback at boot
caught: start a trusted piece on millis()
caught: mark a trusted piece untrusted at open
caught: drop the report call
caught: reuse the old piece's start (awake open)
caught: straddler not marked at boot
caught: wake close gated on the LED again
caught: close leaves the piece start stale
caught: close leaves the piece flag set
caught: boundary reopen without the piece fields
caught: boot restore without occupancyStartMs
caught: restore start==0 check for pieces
caught: restore start>now+5 check for pieces
caught: remove the trusted debounce-expiry cap
caught: turn the trusted debounce cap into a floor
caught: drop the zero-last guard
caught: use signed elapsed at the 2^31 boundary
caught: drop the timeValid cap guard
caught: drop the piece cap guard
untrusted_piece_c2_test: piece paths, trusted debounce-expiry caps and all mutations detected
<shellId: targeted-test completed with exit code 0>
```

</details>


---

<sub>48s</sub>

### Copilot

The targeted test passes and catches all six required mutants. I’m now cleaning only its authorized scratch directory, identifying the repository’s canonical host-suite exclusions, and then I’ll run the full `.sh`/`.py` suite with the mandated interpreters.

---

<sub>48s</sub>

### `rg`

**133/133|host suite|tests/\\\*\\.sh|release\_title\\.sh|s2\_transcript\_normalise**

`"133/133|host suite|tests/\*\.sh|release_title\.sh|s2_transcript_normalise" in *.{md,sh,py,yml,yaml}`

<details>
<summary>27 matches</summary>

```
[grep content: 715 matches across 331 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter; delimited groups]

AI_DEVELOPMENT_WORKFLOW.md (4 match(es)):
  120: - **Keep build copies out of the repo while the host suite runs.** Structural
  756: The tests in `tests/*.sh` are zsh scripts (`#!/bin/zsh`, `set -euo pipefail`, zsh-only `${0:A:h:h}`). Run them via their shebang (`./tests/<name>.sh`) or `zsh <script>`. Never use `bash` or `sh`.
  764: **Discovery matches CI (added 2026-11-07).** The local suite runs exactly CI's discovery: every `tests/*.sh` via zsh and every `tests/*.py` via python3. Not `*_test.*`. Local green must equal CI green, so helper scripts under `tests/` count: a helper that is not a test must exit 0 when run with no arguments (or live outside `tests/*.py`). Before reporting "ready", confirm CI is green on the PR (`gh pr checks <PR>`), not just the local suite. (Origin: S2 PR #201, where `tests/s2_transcript_normalise.py`, a helper that needs an argument, passed a `*_test.py` loop and failed CI's `tests/*.py` loop.)
  857: - **Tests:** a host suite run with no copy of `src/` under the repo.

tests/s2_transcript_normalise.py (2 match(es)):
  9: usage: s2_transcript_normalise.py <base transcript>   (writes the normalised transcript to stdout)
  95:         print("usage: s2_transcript_normalise.py <raw transcript>  (helper; used by sleep_execution_equivalence_test.sh)")

.github/workflows/build.yml:47:           for t in tests/*.sh; do

tests/sleep_execution_equivalence_test.sh (4 match(es)):
  9: # by tests/s2_transcript_normalise.py (AB1805 alarm pre-arm and watchdog events, the duration on the HIBERNATE call).
  102:   python3 "$tests_dir/s2_transcript_normalise.py" "$work/regen_raw.txt" > "$work/regen.txt"
  113: head = f"""# Frozen output of the pre-change sleep execution (standby decision, hibernate attempt, ULP/STOP cascade): WO-2026-10-21-001 (Sleep S-2), with the approved v50 S2 substitutions normalised (tests/s2_transcript_normalise.py).
  158:   python3 "$tests_dir/s2_transcript_normalise.py" "$work/old_raw.txt" > "$work/old.txt"

docs/work-orders/WO-2026-10-19-004-stage6-copilot-dispatch.md:12: - **Run** the host suite and local ARM release builds.

docs/work-orders/WO-2026-10-02-002-hourly-while-occupied.md:82:    - every `tests/*.sh` with zsh, plus every bare `tests/*.py` with python3; the `WITH_ACK` structural test green;

docs/work-orders/WO-2026-09-30-001-stage7-verdict.md:1: **Overall: NOT VERIFIED — size-budget finding only.** The behavioral checks, mutation check, host suite, and ARM build passed.

docs/work-orders/WO-2026-11-11-003-stage7-r2-verdict.md:13: | 6 | PASS | Budget, host suite, two fresh Device OS builds, `nm`, and `objdump` passed. |

docs/work-orders/WO-2026-11-05-003-stage7-r2-codex-dispatch.md:19: A. WO items 1-5 and Amendments 1-4 (the budget is now +21; recount it yourself). B. Linkage and the local toolchain build (record text/data/bss; Copilot reports 152708 / 1114 / 2240 for this tree). C. The host suite `N/N (sh via zsh, py via python3)` (the controller measured 116/116 in a worktree; `thermal_coupling_structural_test.py` on a clean export; some tests need `git`). D. Mutations: at least four of the Copilot-listed ones across both follow-ups plus two of your own that you did not use in round 1. E. Anything else that changes behaviour at boot, in the status/ledger payload or in time handling that you did not already report.

docs/RECOVERY_PLAN_2026-09-26.md (3 match(es)):
  220:    - **Gap:** nothing in the host suite pins the `CONNECTIVITY_FAILSAFE_TEST_MODE` arms of the connectivity failsafe (`src/power/ConnectivityFailsafe.cpp`, formerly `Generalized-Core-Counter.cpp:226–345` and `:2067–2246` at `3975e9c`). A 1 s change to the test-mode `jitterSec(stage)` arm passes all 8 related tests at `HEAD` (before the move: `connectivity_failsafe_open_hours`, `failsafe_cadence_rule`, `power_consumer_regression`, `connection_mode_downgrade`, `connectivity_failsafe_stage1_retired`, `connection_mode_downgrade_structural`, `clock_trust_standard_structural`, `battery_authority_commit_sites_structural`) and the P-2 move test.
  228:    - **Gap:** inserting `return true;` at the top of `clearAb1805StaleAlarmInterrupts()` (now `src/time/HibernateEligibility.cpp:24–51`; formerly `State_Sleep.cpp:239–267`) bypasses the AB1805 status clear, the interrupt-mask clear and the timer-repeat disable, and the whole host suite still passes (86/86 at `HEAD` before the move, 87/87 after).
  229:    - **Not a P-4 defect:** the move is byte-identical; the gap was there before. A future regression that leaves stale AB1805 alarm state uncleared before a Boron RTC-alarm hibernate would not be detected by the host suite.

docs/work-orders/WO-2026-12-10-001-stage6-r2-copilot-dispatch.md:32: 3. The full host suite (`.sh` via zsh, `.py` via python3): report `N/N`. `thermal_coupling_structural_test.py` fails while source copies sit under `build-tmp/`; keep none there, and say if that is the only failure.

docs/work-orders/WO-2026-11-03-006-stage7-r1-codex-dispatch.md:18: 8. **Tests:** `tests/untrusted_piece_c2_test.sh` uses the real extracted functions; the existing B2/B3 expectations changed only as reported (list each changed assertion with before/after); apply at least 5 mutations yourself in scratch (keep B2 re-arm; credit wall span; credit from the persisted start; one-debounce fallback at boot; start a trusted piece on millis; drop the report call; stale start reused) and show each is caught. Run the full host suite (expect 109/109; count with `p=$((p+1))`, not `((p++))`, in zsh).

[omitted 694 match(es) in 319 file(s); see original output for full results]
```

</details>


---

<sub>48s</sub>

### `bash`

**Inspect authorized scratch files**

`$ find build-tmp/WO-2026-12-21-001-stage6-fix -maxdepth 4 -type f -print 2>/dev/null | sort | head -100`

<details>
<summary>8 lines</summary>

```
build-tmp/WO-2026-12-21-001-stage6-fix/untrusted_piece_c2_test/driver
build-tmp/WO-2026-12-21-001-stage6-fix/untrusted_piece_c2_test/driver.cpp
build-tmp/WO-2026-12-21-001-stage6-fix/untrusted_piece_c2_test/mut/Generalized-Core-Counter.cpp
build-tmp/WO-2026-12-21-001-stage6-fix/untrusted_piece_c2_test/mut/state/StateMachine.h
build-tmp/WO-2026-12-21-001-stage6-fix/untrusted_piece_c2_test/mut/state/State_Common.h
build-tmp/WO-2026-12-21-001-stage6-fix/untrusted_piece_c2_test/mut/state/State_Modes.cpp
build-tmp/WO-2026-12-21-001-stage6-fix/untrusted_piece_c2_test/mut/state/State_Report.cpp
<shellId: 2 completed with exit code 0>
```

</details>


---

<sub>48s</sub>

### `bash`

**Inspect scoped changes**

`$ git --no-pager diff -- tests/untrusted_piece_c2_test.sh docs/FIELD_MEANINGS_REFERENCE.md && git --no-pager diff 263a4db --numstat -- src/ tests/ docs/`

<details>
<summary>95 lines</summary>

```diff
diff --git a/docs/FIELD_MEANINGS_REFERENCE.md b/docs/FIELD_MEANINGS_REFERENCE.md
index 40f22ee..ef44292 100644
--- a/docs/FIELD_MEANINGS_REFERENCE.md
+++ b/docs/FIELD_MEANINGS_REFERENCE.md
@@ -2,6 +2,11 @@
 
 This document captures source-traced interpretations of logging fields and patterns observed in field telemetry. These are established through code inspection and live testing, not pattern-matching — intended to prevent repeated re-derivation and misreading across health checks and investigations.
 
+### `Occ: ... session=<s> total=<s>`
+
+**Represents:** Session credit runs through the debounce expiry (last motion plus the debounce), not through the later wake or log time; an earlier boot-anchor or daily-boundary cap still wins.  
+**Limitation:** If a PIR edge arrives during a stall but is consumed only after idle or sleep closes the expiring session, it starts the next session and up to the stall length can go uncredited (bounded and rare). The no-under-credit claim requires a stable clock with no wall-clock step between open and close.
+
 ## Sleep and Teardown Logging
 
 ### `Sleep: td=Xms cloud=Xms modem=Xms standby=Y/Y mode=Z tier=W occ=V`
diff --git a/tests/untrusted_piece_c2_test.sh b/tests/untrusted_piece_c2_test.sh
index fb9c92a..51b2a17 100644
--- a/tests/untrusted_piece_c2_test.sh
+++ b/tests/untrusted_piece_c2_test.sh
@@ -14,7 +14,7 @@
 set -euo pipefail
 
 repo_root="${0:A:h:h}"
-work="$repo_root/build-tmp/WO-2026-12-21-001-stage6/untrusted_piece_c2_test"
+work="$repo_root/build-tmp/WO-2026-12-21-001-stage6-fix/untrusted_piece_c2_test"
 mkdir -p "$work"
 src="$repo_root/src"
 
@@ -35,9 +35,9 @@ check_structure() {  # $1 = src root
   local r="$1" modes="$1/state/State_Modes.cpp" app="$1/Generalized-Core-Counter.cpp"
   local open_pair
   open_pair=$'session.occupancyStartMs = millis();\n'
-  python3 - "$modes" "$app" "$r/state/StateMachine.h" "$r/state/State_Report.cpp" <<'PY'
+  python3 - "$modes" "$app" "$r/state/StateMachine.h" "$r/state/State_Report.cpp" "$r/state/State_Common.h" <<'PY'
 import re, sys
-modes, app, sm, report = (open(p).read() for p in sys.argv[1:5])
+modes, app, sm, report, common = (open(p).read() for p in sys.argv[1:6])
 def need(cond, msg):
     if not cond:
         print("FAILED:", msg); sys.exit(1)
@@ -53,6 +53,10 @@ need("session.occupancyStartMs = millis();  // straddler" in app, "the boot rest
 need(re.search(r"set_occupancyStartTime\(std::max\(boundary, originalSessionStart\)\);\n\s*session\.occupancyStartMs = millis\(\); session\.pieceUntrusted = !Clock::isTrusted\(\);", report) is not None, "the boundary reopen must set occupancyStartMs = millis() and pieceUntrusted = !Clock::isTrusted()")
 need("session.occupancySessionBootAnchor = CurrentReadings::get_occupied() && !session.pieceUntrusted" in app, "the B3 boot anchor must stay for a trusted boot only")
 need("pre-boot part dropped" in app, "setup() must log the dropped straddler part")
+# The trusted debounce-expiry cap keeps all three guards and remains between the boot cap and total arithmetic.
+cap = "if (timeValid && !piece && last != 0) {"
+need(common.count(cap) == 1, "the trusted debounce-expiry cap must retain timeValid, !piece and last != 0")
+need(common.index("if (session.occupancySessionBootAnchor != 0) {") < common.index(cap) < common.index("const uint32_t previousTotal"), "the trusted debounce-expiry cap must remain after the boot-anchor block and before previousTotal")
 # RAM only.
 need("uint32_t occupancyStartMs" in sm and "bool pieceUntrusted" in sm, "piece fields must be SessionState (RAM) members")
 PY
@@ -319,6 +323,16 @@ void testTrustedCapAcrossMillisWrap() {
   assert(r.valid && r.sessionSeconds == 570);
 }
 
+void testTrustedCapAcrossSignedMillisBoundary() {
+  trusted_session(1000, 1605, 2147483000UL, 2147484000UL);
+  const OccupancyCloseResult shortElapsed = closeOccupancySessionSafely("signed-boundary-short");
+  assert(shortElapsed.valid && shortElapsed.sessionSeconds == 605);
+
+  trusted_session(1000, 1605, 2147483000UL, 2147884000UL);
+  const OccupancyCloseResult longElapsed = closeOccupancySessionSafely("signed-boundary-long");
+  assert(longElapsed.valid && longElapsed.sessionSeconds == 504);
+}
+
 // Close clears both piece fields; the boundary reopen (a trusted piece) and a fresh open set them.
 void testClosedPieceClearsFieldsAndReopenSetsThem() {
   world(300000);
@@ -399,6 +413,7 @@ int main() {
   testEarlierTrustedCapsStillWin();
   testZeroLastEventSkipsCap();
   testTrustedCapAcrossMillisWrap();
+  testTrustedCapAcrossSignedMillisBoundary();
   testClosedPieceClearsFieldsAndReopenSetsThem();
   testPieceIgnoresWallStartChecks();
   testNextPieceStartsClean();
@@ -409,7 +424,7 @@ int main() {
 }
 CPP
   } > "$out"
-  clang++ -std=c++17 -w -o "$work/driver" "$out" && "$work/driver"
+  clang++ -std=c++17 -w -fsanitize=undefined -fno-sanitize-recover -o "$work/driver" "$out" && "$work/driver"
 }
 build_and_run "$src/state/State_Common.h" "$src/state/State_Modes.cpp"
 print "driver and structure ok"
@@ -466,5 +481,8 @@ mutate "restore start>now+5 check for pieces" state/State_Common.h "if (!piece &
 mutate "remove the trusted debounce-expiry cap" state/State_Common.h $'\tconst uint32_t last = CurrentReadings::get_lastOccupancyEvent();\n\tif (timeValid && !piece && last != 0) {\n\t\tconst uint32_t elapsed = (uint32_t)millis() - last;\n\t\tconst time_t expiry = now - (time_t)(elapsed / 1000UL) + (time_t)(occupancyDebounceMs() / 1000UL);\n\t\tcloseAt = std::min(closeAt, expiry);\n\t}\n' ""
 mutate "turn the trusted debounce cap into a floor" state/State_Common.h "closeAt = std::min(closeAt, expiry);" "closeAt = std::max(closeAt, expiry);"
 mutate "drop the zero-last guard" state/State_Common.h "if (timeValid && !piece && last != 0) {" "if (timeValid && !piece) {"
+mutate "use signed elapsed at the 2^31 boundary" state/State_Common.h "const uint32_t elapsed = (uint32_t)millis() - last;" "const int32_t elapsed = (int32_t)millis() - (int32_t)last;"
+mutate "drop the timeValid cap guard" state/State_Common.h "if (timeValid && !piece && last != 0) {" "if (!piece && last != 0) {"
+mutate "drop the piece cap guard" state/State_Common.h "if (timeValid && !piece && last != 0) {" "if (timeValid && last != 0) {"
 
 print "untrusted_piece_c2_test: piece paths, trusted debounce-expiry caps and all mutations detected"
5	0	docs/FIELD_MEANINGS_REFERENCE.md
15	0	docs/work-orders/WO-2026-12-21-001-credit-to-debounce-expiry.md
23	0	docs/work-orders/WO-2026-12-21-001-stage6-fix-copilot-dispatch.md
25	0	docs/work-orders/WO-2026-12-21-001-stage7-r1-codex-dispatch.md
46	0	docs/work-orders/WO-2026-12-21-001-stage7-r1-verdict.md
22	4	tests/untrusted_piece_c2_test.sh
<shellId: 1 completed with exit code 0>
```

</details>


---

<sub>54s</sub>

### `view`

**view the file at /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/thermal\_coupling\_structural\_test.py.**

`/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/thermal_coupling_structural_test.py (lines 1-220)`

<details>
<summary>195 lines</summary>

```
#!/usr/bin/env python3
"""
WO-2026-08-25-001 Amendment C, Decision C1 - structural coupling regression
test (AC-C1/AC-C2/AC-C3/AC-C8).

This is a source-invariant check on the REAL production files
(src/sensors/SensorManager.h / .cpp), not a mirror or reimplementation. It is
a deliberate COMPLEMENT to (not a substitute for) a full runtime/link test:
SensorManager.cpp pulls in PublishQueuePosixRK, SensorFactory, StateMachine,
and Connectivity - a stub surface large enough that building a host-linkable
test harness for it was judged disproportionate to this dispatch's remaining
scope (see IMPLEMENTATION_REPORT_R4B.md). The mandatory
`particle compile boron` build is the actual integration-level validation
that this function compiles and links correctly on-device; this test instead
asserts, directly against the checked-in source text, the specific structural
properties Amendment C requires and that a future edit could otherwise
silently violate:

  1. There is exactly ONE function that reads enclosure temperature AND
     exactly one call site per platform (AC-C1 point 1 / AC-C8) - no public
     entry point exists to read temperature or evaluate the charge decision
     independently (the old `isItSafeToCharge()` public API must not exist).
  2. The decision consumes the LOCAL values read this call
     (`measuredThisCall`, `tempC`), never re-reading
     `current.get_internalTempC()` as the evaluation input (AC-C1 point 2).
  3. No `return` statement appears between the start of the function body and
     the decision call - i.e. no path can read a temperature and skip the
     decision (AC-C1 point 3 / AC-C3).
  4. The coupled function AND the genuine acquisition half
     (`readTmp112TemperatureC()`) are both declared `private` - not merely
     non-`public` - and no OTHER `public:` or `protected:` member in
     `SensorManager` can read the enclosure temperature sensor. `protected`
     was rejected as sufficient here: a derived class can call a protected
     member, so a `protected` coupled function or acquisition half would
     still be a separately reachable entry point from a future subclass. The
     class currently has no subclasses, but the ACCESS SPECIFIER itself, not
     the absence of a subclass today, is what this test asserts (AC-C1
     point 4 / AC-C8).

This test MUST FAIL if any of these invariants is violated by a future edit -
including the exact regressions Codex Stage 7 Round 3 found (early return
before the decision at old line 990; decision reading persisted
`current.internalTempC` instead of the just-read value; a separately
callable `isItSafeToCharge()` public entry point) AND the regression Codex
Stage 7 Final found (a separately callable PUBLIC `readTmp112TemperatureC()`
acquisition half - the coupled function being non-public did not close the
loophole, because the acquisition half itself was still reachable without it).

WO-2026-08-25-001 Decision C4 (AC-C9/AC-C10) additionally verifies that the
TMP36 sampling loop inside this same function takes all 8 samples INLINE,
within a single call, with NO `static` (or otherwise cross-call-persistent)
accumulator state:

  5. No `static` declaration exists anywhere inside the `if (!tmp112Present)`
     TMP36-sampling block (AC-C9). This is the specific regression this
     dispatch resolves: `static int sampleIndex` / `static int tmpRawSum`
     spread 8 samples across multiple coupled calls, which a hibernate-
     induced MCU reset could wipe mid-cycle, indefinitely deferring a
     genuine reading (AC-C5, resolved by Decision C4).
  6. The TMP36-sampling block contains a single bounded loop
     (`for (...; i < TMP36_SAMPLES; ...)`) that collects all samples before
     computing the average, rather than a partial-sample branch that
     collects one sample per call and falls through without a reading
     (AC-C10) - i.e. the old `sampleIndex < TMP36_SAMPLES` deferral pattern
     must not reappear.

WO-2026-08-25-001 Decision C5 additionally verifies (AC-C11):

  7. No `refreshInputProfile()` call occurs after the coupled
     `batteryState(BatterySampleContext::Setup)` call inside `setup()` in
     `src/Generalized-Core-Counter.cpp`. A trailing refresh there was found to
     be redundant (SensorManager's internal refresh always runs before the
     coupled decision on Boron) and, on a real profile transition, capable of
     clearing the thermal inhibit the coupled call just applied, with no
     bounded interval to the next thermal re-assertion.

WHAT THIS TEST DOES NOT PROVE (stated honestly, per Codex Stage 7 Final):
this is a regex-based parser over the checked-in source TEXT, not a compiler,
linker, or semantic analyzer. It cannot see macro expansion, preprocessor
conditionals actually taken for a given platform build, friend declarations,
pointer-to-member extraction, reflection, or any other language mechanism that
could theoretically expose a private member outside its class. It does not
prove the ELF contains only the expected symbols (the `nm` linkage check in
the implementation report does that, separately, for the shipped build). It
proves the SOURCE TEXT, as checked in, declares both halves `private` with no
other public/protected acquisition method present, and that the coupled
function's body has the specific control-flow properties above - not that no
exotic C++ construct could ever circumvent `private` in principle.
"""
import re
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
HEADER = REPO_ROOT / "src" / "sensors" / "SensorManager.h"
SOURCE = REPO_ROOT / "src" / "sensors" / "SensorManager.cpp"
SETUP_SOURCE = REPO_ROOT / "src" / "Generalized-Core-Counter.cpp"

FUNC_NAME = "measureTemperatureAndApplyChargeDecision"


def strip_comments(code: str) -> str:
    """Remove // line comments and /* */ block comments so prose mentioning
    keywords like `return` (there is plenty of it in this heavily-documented
    function) does not produce false positives."""
    code = re.sub(r"/\*.*?\*/", "", code, flags=re.DOTALL)
    code = re.sub(r"//[^\n]*", "", code)
    return code


def fail(msg):
    print(f"FAIL: {msg}")
    sys.exit(1)


def extract_function_body(source_text: str, qualified_name: str) -> str:
    """Extract the full body (between the outermost { and matching }) of a
    top-level function definition `bool SensorManager::qualified_name() {`."""
    marker = re.search(
        r"bool\s+SensorManager::" + re.escape(qualified_name) + r"\s*\(\s*\)\s*\{",
        source_text,
    )
    if not marker:
        fail(f"could not find definition of SensorManager::{qualified_name}() in {SOURCE}")
    start = marker.end() - 1  # position of the opening '{'
    depth = 0
    for i in range(start, len(source_text)):
        if source_text[i] == "{":
            depth += 1
        elif source_text[i] == "}":
            depth -= 1
            if depth == 0:
                return source_text[start + 1 : i]
    fail(f"unbalanced braces while extracting SensorManager::{qualified_name}() body")


def main():
    header_text = HEADER.read_text()
    source_text = SOURCE.read_text()

    # --- Invariant: no separately-callable old entry point. ---
    if "isItSafeToCharge" in header_text or "isItSafeToCharge" in source_text:
        fail(
            "isItSafeToCharge() (the old, separately-callable public entry "
            "point) still exists - it must be fully replaced by the coupled "
            f"{FUNC_NAME}()."
        )

    # --- Invariant: exactly one function definition. ---
    def_count = len(
        re.findall(r"bool\s+SensorManager::" + re.escape(FUNC_NAME) + r"\s*\(\s*\)\s*\{", source_text)
    )
    if def_count != 1:
        fail(f"expected exactly 1 definition of {FUNC_NAME}(), found {def_count}")

    # --- Invariant: both the coupled function and the genuine acquisition
    # half are declared PRIVATE (not merely non-public) in the header. ---
    def access_specifier_for(header_text, decl_regex, label):
        decl_match = re.search(decl_regex, header_text)
        if not decl_match:
            fail(f"could not find declaration of {label} in {HEADER}")
        preceding = header_text[: decl_match.start()]
        specifiers = re.findall(r"^\s*(public|protected|private)\s*:", preceding, re.MULTILINE)
        if not specifiers:
            fail(f"could not determine the access specifier governing {label}'s declaration")
        return specifiers[-1]

    coupled_access = access_specifier_for(
        header_text, r"bool\s+" + re.escape(FUNC_NAME) + r"\s*\(\s*\)\s*;", f"{FUNC_NAME}()"
    )
    if coupled_access != "private":
        fail(
            f"{FUNC_NAME}() is declared `{coupled_access}`, not `private` - "
            "`protected` is NOT sufficient (a derived class could still call "
            "it, separating the measurement half from the decision half "
            "without the code failing to compile). AC-C1 point 4 requires "
            "the coupling be structural, not conventional."
        )

    acquisition_access = access_specifier_for(
        header_text, r"bool\s+readTmp112TemperatureC\s*\(\s*float\s*&\s*\w+\s*\)\s*;",
        "readTmp112TemperatureC()"
    )
    if acquisition_access != "private":
        fail(
            f"readTmp112TemperatureC() is declared `{acquisition_access}`, not "
            "`private` - this is the genuine enclosure-temperature ACQUISITION "
            "half (Codex Stage 7 Final finding). A public or protected "
            "acquisition method lets any caller obtain an enclosure "
            "temperature reading WITHOUT the charge decision being evaluated, "
            "regardless of what access the coupled evaluation function has."
        )

    # --- Invariant: no OTHER public/protected member can read enclosure
    # temperature. This is the check the Codex Stage 7 Final finding says was
    # previously missing entirely: checking that one specific old name
    # (isItSafeToCharge) is gone is not the same as checking no other
    # acquisition door exists. Enumerate every public:/protected: member
    # declaration and reject any name that plausibly reads a temperature
    # sensor, with a narrow, explicitly-justified exception for
    # tmp36TemperatureC(int adcValue) - a pure ADC-code-to-Celsius
    # CONVERSION that takes an already-acquired raw value as its argument
    # and performs no hardware I/O itself (the actual acquisition,
    # `analogRead(TMP36_SENSE_PIN)`, only happens inside the private
    # sampling loop in measureTemperatureAndApplyChargeDecision()).
    ALLOWED_PUBLIC_TEMP_HELPERS = {"tmp36TemperatureC"}
    TEMP_ACQUISITION_NAME_RE = re.compile(
        r"\b(?:bool|float|int|void)\s+(\w*(?:Temp|TMP112|Tmp112)\w*)\s*\(([^;{}]*)\)\s*;"
    )

    access_sections = re.split(r"^\s*(public|protected|private)\s*:", header_text, flags=re.MULTILINE)
    # re.split with a capturing group yields [prefix, spec1, body1, spec2, body2, ...]
    forbidden_found = []
    for idx in range(1, len(access_sections), 2):
        spec = access_sections[idx]
        body_text = access_sections[idx + 1] if idx + 1 < len(access_sections) else ""
        if spec not in ("public", "protected"):
            continue
        for m in TEMP_ACQUISITION_NAME_RE.finditer(body_text):
            name, params = m.group(1), m.group(2)
```

</details>


---

<sub>54s</sub>

### `bash`

**Find source-copy directories**

`$ find build-tmp -type d -name src -print 2>/dev/null | sort | head -100`

<details>
<summary>101 lines</summary>

```
build-tmp/WO-2026-12-07-001-stage6-r2/copy/lib/AB1805_RK/src
build-tmp/WO-2026-12-07-001-stage6-r2/copy/lib/BackgroundPublishRK/src
build-tmp/WO-2026-12-07-001-stage6-r2/copy/lib/DeviceInfoLedger/src
build-tmp/WO-2026-12-07-001-stage6-r2/copy/lib/LocalTimeRK/more-examples/Clock/src
build-tmp/WO-2026-12-07-001-stage6-r2/copy/lib/LocalTimeRK/src
build-tmp/WO-2026-12-07-001-stage6-r2/copy/lib/PublishQueuePosixRK/more-tests/automated-test/src
build-tmp/WO-2026-12-07-001-stage6-r2/copy/lib/PublishQueuePosixRK/src
build-tmp/WO-2026-12-07-001-stage6-r2/copy/lib/SequentialFileRK/src
build-tmp/WO-2026-12-07-001-stage6-r2/copy/lib/StorageHelperRK/more-examples/51-spiffs/src
build-tmp/WO-2026-12-07-001-stage6-r2/copy/lib/StorageHelperRK/more-examples/52-sdfat/src
build-tmp/WO-2026-12-07-001-stage6-r2/copy/lib/StorageHelperRK/more-examples/53-fram/src
build-tmp/WO-2026-12-07-001-stage6-r2/copy/lib/StorageHelperRK/src
build-tmp/WO-2026-12-07-001-stage6-r2/copy/localbuild/obj/src
build-tmp/WO-2026-12-07-001-stage6-r2/copy/src
build-tmp/WO-2026-12-07-001-stage6-r2/obj-release/communication-dynalib/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6-r2/obj-release/hal-dynalib/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6-r2/obj-release/nrf5_sdk/platform-13-m/nrf5_sdk/modules/nrfx/drivers/src
build-tmp/WO-2026-12-07-001-stage6-r2/obj-release/platform/platform-13-m/MCU/nRF52840/src
build-tmp/WO-2026-12-07-001-stage6-r2/obj-release/rt-dynalib/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6-r2/obj-release/services-dynalib/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6-r2/obj-release/system-dynalib/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6-r2/obj-release/user/platform-13-m/copy/AB1805_RK/src
build-tmp/WO-2026-12-07-001-stage6-r2/obj-release/user/platform-13-m/copy/BackgroundPublishRK/src
build-tmp/WO-2026-12-07-001-stage6-r2/obj-release/user/platform-13-m/copy/DeviceInfoLedger/src
build-tmp/WO-2026-12-07-001-stage6-r2/obj-release/user/platform-13-m/copy/LocalTimeRK/src
build-tmp/WO-2026-12-07-001-stage6-r2/obj-release/user/platform-13-m/copy/PublishQueuePosixRK/src
build-tmp/WO-2026-12-07-001-stage6-r2/obj-release/user/platform-13-m/copy/SequentialFileRK/src
build-tmp/WO-2026-12-07-001-stage6-r2/obj-release/user/platform-13-m/copy/StorageHelperRK/src
build-tmp/WO-2026-12-07-001-stage6-r2/obj-release/user/platform-13-m/copy/src
build-tmp/WO-2026-12-07-001-stage6-r2/obj-release/wiring/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6-r2/obj-release/wiring_globals/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6/base/lib/AB1805_RK/src
build-tmp/WO-2026-12-07-001-stage6/base/lib/BackgroundPublishRK/src
build-tmp/WO-2026-12-07-001-stage6/base/lib/DeviceInfoLedger/src
build-tmp/WO-2026-12-07-001-stage6/base/lib/LocalTimeRK/more-examples/Clock/src
build-tmp/WO-2026-12-07-001-stage6/base/lib/LocalTimeRK/src
build-tmp/WO-2026-12-07-001-stage6/base/lib/PublishQueuePosixRK/more-tests/automated-test/src
build-tmp/WO-2026-12-07-001-stage6/base/lib/PublishQueuePosixRK/src
build-tmp/WO-2026-12-07-001-stage6/base/lib/SequentialFileRK/src
build-tmp/WO-2026-12-07-001-stage6/base/lib/StorageHelperRK/more-examples/51-spiffs/src
build-tmp/WO-2026-12-07-001-stage6/base/lib/StorageHelperRK/more-examples/52-sdfat/src
build-tmp/WO-2026-12-07-001-stage6/base/lib/StorageHelperRK/more-examples/53-fram/src
build-tmp/WO-2026-12-07-001-stage6/base/lib/StorageHelperRK/src
build-tmp/WO-2026-12-07-001-stage6/base/localbuild/obj/src
build-tmp/WO-2026-12-07-001-stage6/base/src
build-tmp/WO-2026-12-07-001-stage6/bp_base/communication-dynalib/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6/bp_base/hal-dynalib/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6/bp_base/nrf5_sdk/platform-13-m/nrf5_sdk/modules/nrfx/drivers/src
build-tmp/WO-2026-12-07-001-stage6/bp_base/platform/platform-13-m/MCU/nRF52840/src
build-tmp/WO-2026-12-07-001-stage6/bp_base/rt-dynalib/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6/bp_base/services-dynalib/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6/bp_base/system-dynalib/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6/bp_base/user/platform-13-m/base/AB1805_RK/src
build-tmp/WO-2026-12-07-001-stage6/bp_base/user/platform-13-m/base/BackgroundPublishRK/src
build-tmp/WO-2026-12-07-001-stage6/bp_base/user/platform-13-m/base/DeviceInfoLedger/src
build-tmp/WO-2026-12-07-001-stage6/bp_base/user/platform-13-m/base/LocalTimeRK/src
build-tmp/WO-2026-12-07-001-stage6/bp_base/user/platform-13-m/base/PublishQueuePosixRK/src
build-tmp/WO-2026-12-07-001-stage6/bp_base/user/platform-13-m/base/SequentialFileRK/src
build-tmp/WO-2026-12-07-001-stage6/bp_base/user/platform-13-m/base/StorageHelperRK/src
build-tmp/WO-2026-12-07-001-stage6/bp_base/user/platform-13-m/base/src
build-tmp/WO-2026-12-07-001-stage6/bp_base/wiring/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6/bp_base/wiring_globals/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6/bp_new/communication-dynalib/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6/bp_new/hal-dynalib/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6/bp_new/nrf5_sdk/platform-13-m/nrf5_sdk/modules/nrfx/drivers/src
build-tmp/WO-2026-12-07-001-stage6/bp_new/platform/platform-13-m/MCU/nRF52840/src
build-tmp/WO-2026-12-07-001-stage6/bp_new/rt-dynalib/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6/bp_new/services-dynalib/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6/bp_new/system-dynalib/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6/bp_new/user/platform-13-m/new/AB1805_RK/src
build-tmp/WO-2026-12-07-001-stage6/bp_new/user/platform-13-m/new/BackgroundPublishRK/src
build-tmp/WO-2026-12-07-001-stage6/bp_new/user/platform-13-m/new/DeviceInfoLedger/src
build-tmp/WO-2026-12-07-001-stage6/bp_new/user/platform-13-m/new/LocalTimeRK/src
build-tmp/WO-2026-12-07-001-stage6/bp_new/user/platform-13-m/new/PublishQueuePosixRK/src
build-tmp/WO-2026-12-07-001-stage6/bp_new/user/platform-13-m/new/SequentialFileRK/src
build-tmp/WO-2026-12-07-001-stage6/bp_new/user/platform-13-m/new/StorageHelperRK/src
build-tmp/WO-2026-12-07-001-stage6/bp_new/user/platform-13-m/new/src
build-tmp/WO-2026-12-07-001-stage6/bp_new/wiring/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6/bp_new/wiring_globals/platform-13-m/src
build-tmp/WO-2026-12-07-001-stage6/new/lib/AB1805_RK/src
build-tmp/WO-2026-12-07-001-stage6/new/lib/BackgroundPublishRK/src
build-tmp/WO-2026-12-07-001-stage6/new/lib/DeviceInfoLedger/src
build-tmp/WO-2026-12-07-001-stage6/new/lib/LocalTimeRK/more-examples/Clock/src
build-tmp/WO-2026-12-07-001-stage6/new/lib/LocalTimeRK/src
build-tmp/WO-2026-12-07-001-stage6/new/lib/PublishQueuePosixRK/more-tests/automated-test/src
build-tmp/WO-2026-12-07-001-stage6/new/lib/PublishQueuePosixRK/src
build-tmp/WO-2026-12-07-001-stage6/new/lib/SequentialFileRK/src
build-tmp/WO-2026-12-07-001-stage6/new/lib/StorageHelperRK/more-examples/51-spiffs/src
build-tmp/WO-2026-12-07-001-stage6/new/lib/StorageHelperRK/more-examples/52-sdfat/src
build-tmp/WO-2026-12-07-001-stage6/new/lib/StorageHelperRK/more-examples/53-fram/src
build-tmp/WO-2026-12-07-001-stage6/new/lib/StorageHelperRK/src
build-tmp/WO-2026-12-07-001-stage6/new/localbuild/obj/src
build-tmp/WO-2026-12-07-001-stage6/new/src
build-tmp/WO-2026-12-09-001-stage6/base/bp/communication-dynalib/platform-13-m/src
build-tmp/WO-2026-12-09-001-stage6/base/bp/hal-dynalib/platform-13-m/src
build-tmp/WO-2026-12-09-001-stage6/base/bp/nrf5_sdk/platform-13-m/nrf5_sdk/modules/nrfx/drivers/src
build-tmp/WO-2026-12-09-001-stage6/base/bp/platform/platform-13-m/MCU/nRF52840/src
build-tmp/WO-2026-12-09-001-stage6/base/bp/rt-dynalib/platform-13-m/src
build-tmp/WO-2026-12-09-001-stage6/base/bp/services-dynalib/platform-13-m/src
build-tmp/WO-2026-12-09-001-stage6/base/bp/system-dynalib/platform-13-m/src
<shellId: 3 completed with exit code 0>
```

</details>


---

<sub>57s</sub>

### `rg`

**rglob|glob|build-tmp|REPO\_ROOT**

`"rglob|glob|build-tmp|REPO_ROOT" (tests/thermal_coupling_structural_test.py)`

<details>
<summary>25 matches</summary>

```
[grep content: 7 matches across 1 file(s) under /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests; delimited groups]

thermal_coupling_structural_test.py (7 match(es)):
  92- from pathlib import Path
  93- 
  94: REPO_ROOT = Path(__file__).resolve().parent.parent
  95: HEADER = REPO_ROOT / "src" / "sensors" / "SensorManager.h"
  96: SOURCE = REPO_ROOT / "src" / "sensors" / "SensorManager.cpp"
  97: SETUP_SOURCE = REPO_ROOT / "src" / "Generalized-Core-Counter.cpp"
  98- 
  99- FUNC_NAME = "measureTemperatureAndApplyChargeDecision"
  238-     # for an actual CALL, not a mention of the name. ---
  239-     call_sites_elsewhere = []
  240:     for path in (REPO_ROOT / "src").rglob("*.cpp"):
  241-         if path == SOURCE:
  242-             continue
  254-     # first for the same reason as above. ---
  255-     acquisition_call_sites_elsewhere = []
  256:     for path in REPO_ROOT.rglob("*.cpp"):
  257-         if ".claude" in path.parts:
  258-             continue
  262-         if re.search(r"\breadTmp112TemperatureC\s*\(", text_code_only):
  263-             acquisition_call_sites_elsewhere.append(str(path))
  264:     for path in REPO_ROOT.rglob("*.h"):
  265-         if ".claude" in path.parts or path == HEADER:
  266-             continue
```

</details>


---

<sub>1m 0s</sub>

### `bash`

**Run full host test suite**

`$ rm -rf build-tmp/WO-2026-12-21-001-stage6-fix && mkdir -p build-tmp/WO-2026-12-21-001-stage6-fix/suite-logs && passed=0 && total=0 && failed=0 && for t in tests/*.sh; do total=$((total + 1)); log="build-tmp/WO-2026-12-21-001-stage6-fix/suite-logs/${t:t}.log"; if zsh "$t" >"$log" 2>&1; then passed=$((passed + 1)); print "PASS $t"; else failed=$((failed + 1)); print "FAIL $t"; tail -20 "$log"; fi; done; for t in tests/*.py; do total=$((total + 1)); log="build-tmp/WO-2026-12-21-001-stage6-fix/suite-logs/${t:t}.log"; if python3 "$t" >"$log" 2>&1; then passed=$((passed + 1)); print "PASS $t"; else failed=$((failed + 1)); print "FAIL $t"; tail -20 "$log"; fi; done; print "SUMMARY $passed/$total failed=$failed"; (( failed == 0 ))`

```
/bin/bash: t: tests/alert19_clears_after_report_test.sh: syntax error: invalid arithmetic operator (error token is ".sh")
<shellId: full-suite completed with exit code 1>
```


---

<sub>5m 2s</sub>

### `bash`

**Run full host test suite**

`$ rm -rf build-tmp/WO-2026-12-21-001-stage6-fix && mkdir -p build-tmp/WO-2026-12-21-001-stage6-fix/suite-logs && passed=0 && total=0 && failed=0 && for t in tests/*.sh; do total=$((total + 1)); name=$(basename "$t"); log="build-tmp/WO-2026-12-21-001-stage6-fix/suite-logs/$name.log"; if zsh "$t" >"$log" 2>&1; then passed=$((passed + 1)); printf 'PASS %s\n' "$t"; else failed=$((failed + 1)); printf 'FAIL %s\n' "$t"; tail -20 "$log"; fi; done; for t in tests/*.py; do total=$((total + 1)); name=$(basename "$t"); log="build-tmp/WO-2026-12-21-001-stage6-fix/suite-logs/$name.log"; if python3 "$t" >"$log" 2>&1; then passed=$((passed + 1)); printf 'PASS %s\n' "$t"; else failed=$((failed + 1)); printf 'FAIL %s\n' "$t"; tail -20 "$log"; fi; done; printf 'SUMMARY %s/%s failed=%s\n' "$passed" "$total" "$failed"; test "$failed" -eq 0`

<details>
<summary>140 lines</summary>

```
PASS tests/alert19_clears_after_report_test.sh
PASS tests/awake_cycle_counters_test.sh
PASS tests/battery_health_test.sh
PASS tests/battery_tier_guard_test.sh
PASS tests/build_flags_witness_test.sh
PASS tests/bump_version_scheme_test.sh
PASS tests/charge_inhibit_thermal_test.sh
PASS tests/clock_openness_test.sh
PASS tests/clock_status_republish_test.sh
PASS tests/clock_trust_carry_test.sh
PASS tests/config_window_hold_test.sh
PASS tests/conn_phase_modem_off_test.sh
PASS tests/connect_attempt_counter_test.sh
PASS tests/connect_decision_test.sh
PASS tests/connect_hold_wiring_test.sh
PASS tests/connected_online_last_connection_test.sh
PASS tests/connection_mode_downgrade_test.sh
PASS tests/connection_signal_validity_test.sh
PASS tests/connectivity_failsafe_open_hours_test.sh
PASS tests/connectivity_failsafe_unknown_openness_test.sh
PASS tests/debounce_awake_pir_test.sh
PASS tests/debounce_default_test.sh
PASS tests/debounce_expiry_c1_test.sh
PASS tests/debounce_sleep_plan_cap_test.sh
PASS tests/default_timezone_test.sh
PASS tests/failsafe_cadence_rule_test.sh
PASS tests/firmware_update_dwell_test.sh
PASS tests/hibernate_result_test.sh
PASS tests/hibernate_wake_diagnostics_test.sh
PASS tests/hour_rules_test.sh
PASS tests/hourly_while_occupied_test.sh
PASS tests/idle_timediag_on_change_test.sh
PASS tests/ledger_no_retry_test.sh
PASS tests/modem_health_equivalence_test.sh
PASS tests/nightly_heap_guard_flush_test.sh
PASS tests/occupancy_report_by_mode_test.sh
PASS tests/occupancy_session_restart_test.sh
PASS tests/occupancy_start_time_clamp_test.sh
PASS tests/oom_immediate_reset_test.sh
PASS tests/persistence_facade_behavior_test.sh
PASS tests/pir_sensor_lifecycle_test.sh
PASS tests/pir_sensor_reset_totals_test.sh
PASS tests/pmic_fault_monitor_test.sh
PASS tests/power_composition_test.sh
PASS tests/power_constants_values_test.sh
PASS tests/power_consumer_regression_test.sh
PASS tests/power_diagnostics_batch_test.sh
PASS tests/power_diagnostics_log_guard_test.sh
PASS tests/power_source_override_test.sh
PASS tests/power_tier_test.sh
PASS tests/release_flags_guard_test.sh
PASS tests/release_title.sh
PASS tests/report_payload_golden_test.sh
PASS tests/reporting_interval_cap_test.sh
PASS tests/reporting_policy_adapter_test.sh
PASS tests/reset_wiring_test.sh
PASS tests/retained_boot_test.sh
PASS tests/rtc_skew_test.sh
PASS tests/s3_timed_power_off_test.sh
PASS tests/sensor_type_source_test.sh
PASS tests/sensor_wake_source_test.sh
PASS tests/sleep_cloud_gate_equivalence_test.sh
PASS tests/sleep_config_leak_test.sh
PASS tests/sleep_execution_equivalence_test.sh
PASS tests/sleep_gate_modem_off_test.sh
PASS tests/sleep_plan_equivalence_test.sh
PASS tests/sleep_preflight_equivalence_test.sh
PASS tests/sleep_teardown_equivalence_test.sh
PASS tests/sleep_wake_equivalence_test.sh
PASS tests/standby_latch_daily_clear_test.sh
PASS tests/storm_reason_qualifies_test.sh
PASS tests/thermal_threshold_migration_test.sh
PASS tests/untrusted_piece_c2_test.sh
PASS tests/version_guard_preprocessor_test.sh
PASS tests/wake_summary_led_test.sh
PASS tests/watchdog_alert_code_test.sh
PASS tests/watchdog_inferred_classification_test.sh
PASS tests/battery_authority_commit_sites_structural_test.py
PASS tests/battery_authority_seam_structural_test.py
PASS tests/battery_authority_structural_test.py
PASS tests/boron_soc_commit_test.py
PASS tests/clock_hibernate_helpers_move_structural_test.py
PASS tests/clock_owner_structural_test.py
PASS tests/clock_resync_wiring_test.py
PASS tests/clock_trust_standard_structural_test.py
PASS tests/close_before_night_sleep_test.py
PASS tests/connect_hold_base_delta.py
PASS tests/connect_no_modem_wait_structural_test.py
PASS tests/connection_mode_downgrade_structural_test.py
PASS tests/connectivity_failsafe_move_structural_test.py
PASS tests/connectivity_failsafe_stage1_retired_test.py
PASS tests/daily_cleanup_boundary_test.py
PASS tests/debounce_single_source_structural_test.py
PASS tests/default_settings_coverage_test.py
PASS tests/deliberate_reset_flush_test.py
PASS tests/exerciser_baseline_test.py
PASS tests/external_rtc_structural_test.py
PASS tests/external_watchdog_feed_test.py
PASS tests/facade_header_isolation_test.py
PASS tests/firmware_update_wiring_structural_test.py
PASS tests/hibernate_cycle_single_owner_structural_test.py
PASS tests/hibernate_result_structural_test.py
PASS tests/loop_forensics_move_structural_test.py
PASS tests/loop_stage_sleep_prep_exclusion_test.py
PASS tests/modem_health_owner_structural_test.py
PASS tests/modem_teardown_confirmation_logging_test.py
PASS tests/occupancy_ends_at_close_structural_test.py
PASS tests/persisted_layout_preservation_test.py
PASS tests/persistence_facade_fanin_structural_test.py
PASS tests/pmic_latch_call_site_structural_test.py
PASS tests/power_constants_structural_test.py
PASS tests/pre_bind_rtc_test.py
PASS tests/publish_with_ack_structural_test.py
PASS tests/release_upload_job_test.py
PASS tests/report_payload_fields_test.py
PASS tests/report_publisher_move_structural_test.py
PASS tests/reporting_interval_store_seam_structural_test.py
PASS tests/reporting_policy_clock_owner_structural_test.py
PASS tests/reset_cause_structural_test.py
PASS tests/reset_reason_guard_structural_test.py
PASS tests/retained_boot_structural_test.py
PASS tests/s2_alarm_watchdog_wake_structural_test.py
PASS tests/s2_hibernate_normalise.py
PASS tests/s2_transcript_normalise.py
PASS tests/serial_settle_test.py
PASS tests/sleep_breadcrumb_sequence_test.py
PASS tests/sleep_cloud_gate_structural_test.py
PASS tests/sleep_config_ownership_structural_test.py
PASS tests/sleep_duration_consumes_openness_test.py
PASS tests/sleep_execution_structural_test.py
PASS tests/sleep_plan_structural_test.py
PASS tests/sleep_preflight_structural_test.py
PASS tests/sleep_teardown_structural_test.py
PASS tests/sleep_wake_structural_test.py
FAIL tests/thermal_coupling_structural_test.py
FAIL: readTmp112TemperatureC() is referenced from outside SensorManager.h/.cpp: ['/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-09-001-stage6/basesrc/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-896/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/base/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/host-tree/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/work/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-895/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/base/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/new/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6-r2/copy/src/sensors/SensorManager.cpp', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-current/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-f240439/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-15-001-stage6-r2/app-d842cce/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-09-001-stage6/basesrc/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-896/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/base/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/host-tree/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/work/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-10-001-stage7-fixes-r3/fixture-895/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/base/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6/new/src/sensors/SensorManager.h', '/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/build-tmp/WO-2026-12-07-001-stage6-r2/copy/src/sensors/SensorManager.h']
PASS tests/wake_gate_single_owner_structural_test.py
PASS tests/webhook_timeout_range_test.py
SUMMARY 136/137 failed=1
<shellId: full-suite completed with exit code 1>
```

</details>


---

<sub>5m 15s</sub>

### Copilot

The full suite is **136/137**; the sole failure is the documented thermal structural scan finding pre-existing source copies under shared `build-tmp/`. I’m validating that test in a clean authorized export, then removing only this work order’s scratch and recording the final scoped diff/source invariant.

---

<sub>5m 15s</sub>

### `bash`

**Validate thermal test in clean export**

`$ rm -rf build-tmp/WO-2026-12-21-001-stage6-fix && mkdir -p build-tmp/WO-2026-12-21-001-stage6-fix/clean && git archive HEAD | tar -x -C build-tmp/WO-2026-12-21-001-stage6-fix/clean && python3 build-tmp/WO-2026-12-21-001-stage6-fix/clean/tests/thermal_coupling_structural_test.py; result=$?; rm -rf build-tmp/WO-2026-12-21-001-stage6-fix; exit $result`

<details>
<summary>8 lines</summary>

```
PASS: measureTemperatureAndApplyChargeDecision() and readTmp112TemperatureC() are both `private`,
      not merely non-public; no other public/protected member can
      read enclosure temperature; no `return` separates measurement
      from the decision; the decision consumes this call's local
      reading, not the persisted field. TMP36 sampling is inline
      with no `static` cross-call accumulator (AC-C9) and all
      samples are collected within a single bounded loop (AC-C10).
<shellId: thermal-clean completed with exit code 0>
```

</details>


---

<sub>5m 17s</sub>

### `bash`

**Validate diff and report numstat**

`$ git --no-pager diff --check -- tests/untrusted_piece_c2_test.sh docs/FIELD_MEANINGS_REFERENCE.md && git --no-pager diff 263a4db --numstat -- src/ tests/ docs/`

```
docs/FIELD_MEANINGS_REFERENCE.md:7: trailing whitespace.
+**Represents:** Session credit runs through the debounce expiry (last motion plus the debounce), not through the later wake or log time; an earlier boot-anchor or daily-boundary cap still wins.
<shellId: 4 completed with exit code 2>
```


---

<sub>5m 17s</sub>

### `bash`

**Verify source unchanged and status**

`$ git --no-pager diff 263a4db --numstat -- src/; git --no-pager status --short --branch`

```
## wo/2026-12-21-001-credit-to-debounce-expiry
 M docs/FIELD_MEANINGS_REFERENCE.md
 M tests/untrusted_piece_c2_test.sh
<shellId: 5 completed with exit code 0>
```


---

<sub>5m 17s</sub>

### `bash`

**Verify scratch cleanup**

`$ test ! -e build-tmp/WO-2026-12-21-001-stage6-fix && printf 'scratch cleaned\n'`

```
scratch cleaned
<shellId: 6 completed with exit code 0>
```


---

<sub>5m 21s</sub>

### `apply_patch`

<details>
<summary>Arguments</summary>

```json
"*** Begin Patch\n*** Update File: /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/FIELD_MEANINGS_REFERENCE.md\n@@\n-**Represents:** Session credit runs through the debounce expiry (last motion plus the debounce), not through the later wake or log time; an earlier boot-anchor or daily-boundary cap still wins.  \n+**Represents:** Session credit runs through the debounce expiry (last motion plus the debounce), not through the later wake or log time; an earlier boot-anchor or daily-boundary cap still wins.\n+\n **Limitation:** If a PIR edge arrives during a stall but is consumed only after idle or sleep closes the expiring session, it starts the next session and up to the stall length can go uncredited (bounded and rare). The no-under-credit claim requires a stable clock with no wall-clock step between open and close.\n*** End Patch\n"
```

</details>

```
Modified 1 file(s): /Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/FIELD_MEANINGS_REFERENCE.md
```


---

<sub>5m 23s</sub>

### `bash`

**Validate final scoped diff**

`$ git --no-pager diff --check -- tests/untrusted_piece_c2_test.sh docs/FIELD_MEANINGS_REFERENCE.md && printf '%s\n' '--- numstat from 263a4db (src/tests/docs) ---' && git --no-pager diff 263a4db --numstat -- src/ tests/ docs/`

<details>
<summary>8 lines</summary>

```
--- numstat from 263a4db (src/tests/docs) ---
6	0	docs/FIELD_MEANINGS_REFERENCE.md
15	0	docs/work-orders/WO-2026-12-21-001-credit-to-debounce-expiry.md
23	0	docs/work-orders/WO-2026-12-21-001-stage6-fix-copilot-dispatch.md
25	0	docs/work-orders/WO-2026-12-21-001-stage7-r1-codex-dispatch.md
46	0	docs/work-orders/WO-2026-12-21-001-stage7-r1-verdict.md
22	4	tests/untrusted_piece_c2_test.sh
<shellId: 8 completed with exit code 0>
```

</details>


---

<sub>5m 23s</sub>

### `bash`

**Verify final source invariant**

`$ printf '%s\n' '--- src numstat from 263a4db ---' && git --no-pager diff 263a4db --numstat -- src/ && printf '%s\n' '--- status ---' && git --no-pager status --short --branch`

<details>
<summary>6 lines</summary>

```
--- src numstat from 263a4db ---
--- status ---
## wo/2026-12-21-001-credit-to-debounce-expiry
 M docs/FIELD_MEANINGS_REFERENCE.md
 M tests/untrusted_piece_c2_test.sh
<shellId: 7 completed with exit code 0>
```

</details>


---

<sub>5m 23s</sub>

### `bash`

**Confirm final scratch cleanup**

`$ test ! -e build-tmp/WO-2026-12-21-001-stage6-fix && printf 'scratch cleaned\n'`

```
scratch cleaned
<shellId: 9 completed with exit code 0>
```


---

<sub>5m 29s</sub>

### Copilot

Implemented the Stage 6 fix without changing `src/`.

- Added 2³¹ boundary cases, UBSan, guard/order checks, and required mutants.
- Documented `Occ:` debounce-expiry semantics and limitation.
- Targeted test: **PASS**, all six named mutants caught.
- Host suite: **136/137**; only thermal failed due pre-existing shared `build-tmp/` source copies. Clean-export thermal test: **PASS**.
- `git diff --check`: **PASS**.
- `git diff 263a4db --numstat -- src/`: empty.
- Scratch cleaned; no build performed.
- No commit, push, merge, or release.

`git diff 263a4db --numstat -- src/ tests/ docs/`:
```text
6  0 docs/FIELD_MEANINGS_REFERENCE.md
15 0 docs/work-orders/WO-2026-12-21-001-credit-to-debounce-expiry.md
23 0 docs/work-orders/WO-2026-12-21-001-stage6-fix-copilot-dispatch.md
25 0 docs/work-orders/WO-2026-12-21-001-stage7-r1-codex-dispatch.md
46 0 docs/work-orders/WO-2026-12-21-001-stage7-r1-verdict.md
22 4 tests/untrusted_piece_c2_test.sh
```

**Agent:** GPT-5.6 Sol · **Reasoning:** medium. One initial suite wrapper failed before running tests due zsh-specific syntax under Bash; the corrected run produced the results above.

---

<sub>Generated by [GitHub Copilot CLI](https://github.com/features/copilot/cli)</sub>
