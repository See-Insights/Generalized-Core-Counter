# WO-2026-12-03-001: Clock trust carries for days without the cloud (RC2, gates HIBERNATE default true)

**Author:** architect, 3 Dec 2026 · **Status:** DRAFT for Chip's approval (Stage 5) · **Release:** v50.3 (RC2), first item · **Backlog origin:** #257 (one-place map, Time area).
**Base:** `main` at `6f83258` · **Branch:** `wo/2026-12-03-001-clock-carry-days`.
**Workflow:** `AI_DEVELOPMENT_WORKFLOW.md` §3 Stages 5–8; §4 (dispatch format, Stage 7 verdicts, at most two Codex rounds); §5 (time and trust logic: Codex xhigh); §6 (WO contents).
**Agents (§5):**
- Step 0: **Claude Code**, read-only.
- Stage 6: **Copilot, standard model, medium reasoning.** A constant split and its tests; no refactor.
- Stage 7: **Codex, top model, xhigh.** Time and trust logic feeds the sleep and hibernate decisions, so §5 routes it to xhigh.
- Claude Code resolves the model IDs at dispatch.

Every citation below was re-opened at `6f83258`.

## Budget
- **`src/`: +3 net target, hard cap +6.** Above +6, stop and report; don't widen the scope.
- Tests aren't capped, but keep them proportionate: edit the existing carry tests rather than adding a new suite.

## Plain goal
A unit that loses the carrier should keep trusting its AB1805 clock for **7 days** after its last good time sync, instead of 24 h, so it still knows when the park closes and still goes into HIBERNATE overnight.

Distrust keeps coming from **evidence**, as now: the oscillator-fault latch, a sync that corrects the clock by more than 60 s, an out-of-window hibernate wake, or an implausible epoch. Only the age limit changes.

## The problem (evidence)
- Dev-09 (5092) lost the carrier on 25 Nov at 13:25:44Z. About a day later its clock went untrusted (first `Occ: untrusted piece` at 08:40Z on 26 Nov). From then on `Clock::openness()` returned `Unknown`, so the night-sleep branch never ran: it stayed awake in short naps for every closed period, 26–29 Nov (RC1 re-grade, 30 Nov).
- Mechanism: `State_Sleep.cpp:502–504` commits to night sleep only when `Clock::openness()` is `Closed`. `Clock::openness()` (`Clock.cpp:577–586`) returns `Unknown` when `isTrusted()` is false. `isClockTrusted()` (`Clock.cpp:487–489`) is `live sync within kMaxSyncAgeMs || carryEligible()`, and `isCarryEligible()` (`ClockTrust.h:364–366`) also caps the carry at `kMaxSyncAgeMs / 1000` = 24 h (`ClockTrust.h:42`).
- Field units run with HIBERNATE off today, so this has no field effect yet. It must be fixed before HIBERNATE default true.

## Why 7 days is safe
- The AB1805 is reset only when the battery is removed (Chip, 25 Oct). The carry's evidence checks stay as they are (I21, WO-2026-11-05-007).
- Fleet clock corrections: the largest in the last 14 days is 22 s (RC1 re-grade, 30 Nov). Step 0 item 1 turns that into a drift rate, to confirm the worst-case error after 7 days.
- Open/close decisions work at the hour; report stamps tolerate seconds to a few minutes.
- I21 kept 24 h "on purpose" (WO-2026-11-05-007, section 5). That was before we had a unit offline for days. This WO changes only that bound.

## Change
1. **`src/time/ClockTrust.h`:** add `constexpr int64_t kMaxCarryAgeSec = 7LL * 24 * 60 * 60;` next to `kMaxCarryCorrectionSec` (`:363`), with a one-line comment ("WO-2026-12-03-001: carry age, separate from the 24 h resync cadence"). In `isCarryEligible()` (`:365`), replace `(int64_t)(kMaxSyncAgeMs / 1000UL)` with `kMaxCarryAgeSec`.
2. **`src/time/Clock.cpp:158`:** in the `carryEligible()` comment, change "the 24 h age" to "the carry age (`kMaxCarryAgeSec`)".
3. **Unchanged:**
   - `kMaxSyncAgeMs` (24 h): it still sets how often a resync is requested, and how long a live sync counts as fresh;
   - `kMaxCarryCorrectionSec` (60 s), the fault latch, the hibernate-wake verdict and the plausibility checks;
   - every consumer of `Clock::isTrusted()` and `openness()`: no call-site changes.

## Step 0 (Claude Code, read-only, before Stage 6; 15 lines or fewer; stop and report if an answer breaks the plan)
1. **Drift rate:** for field units over the last 14 days, take `correctionSec` divided by the time since the previous sync. Give the worst rate in s/day, and the worst-case error after 7 days.
2. **Consumers:** for each `Clock::isTrusted()` / `openness()` call site, is a 7-day carry safe? In particular `DailyBoundary.cpp:34` (daily reset), `LedgerClient.cpp:132`, `State_Sleep.cpp:575` (interval alignment) and `Generalized-Core-Counter.cpp:372`. Name any where a clock up to the item-1 error off would do harm.
3. **Persistence:** confirm the carry stamp (`SystemConfig::lastTimeSync`) survives a POWER_OFF (failsafe stage 3) and a HIBERNATE wake, so a unit offline for days keeps its carry across both.

## Tests (host)
1. **`tests/clock_trust_carry_test.sh`:** update the "carry ignores age" mutation (`:264`) to the new expression. Add a mutation: replace `kMaxCarryAgeSec` with the old 24 h expression; a test must fail.
2. **The predicate table:** age `24 h + 1 s` is eligible; `7 d − 1 s` eligible; `7 d` not eligible; `7 d + 1 s` not eligible. The existing latch, correction, plausibility and future-stamp rows stay as they are.
3. **`tests/clock_trust_test.cpp`** and **`tests/clock_rtc_writeback_test.cpp`** still use `kMaxSyncAgeMs` for the live-sync and resync rules: unchanged, and must stay green.
4. **The full suite stays green.** Report a fresh Device OS build's text/data/bss against `6f83258`.

## Bench (Chip, after Stage 7)
**Dev-14,** serial log forwarder, with HIBERNATE on in its device ledger (as now):
1. Confirm a fresh time sync (`ClockResync: sync advanced` in serial).
2. Before the 14:00Z close, disconnect the antenna. Leave it off for 3 nights.
3. Pass: each night, serial shows the night-sleep branch (`openness=Closed`, HIBERNATE requested at close), and a boot about 22:00Z each morning. Night 2 is the key one, because it's past 24 h, where the current code fails.
4. Refit the antenna. Pass: it connects, syncs, and the queued `hibernate_wake` events replay with reason 30.

## Expected telemetry
- A unit offline for under 7 days: HIBERNATE every night, as if online. Its morning reports queue until it connects.
- A unit offline for more than 7 days: as today, awake in short naps. The failsafe and the connect hold still pace its attempts.
- A healthy unit: no change.

## Non-goals
- Changing the resync cadence or the 60 s correction rule;
- the breadcrumb-28 sleep hang (its own backlog item);
- moving any decision site;
- HIBERNATE default true itself (a ledger change after RC2 is on every unit).

## Rollback
Revert the PR. Nothing in the persisted layouts or the ledgers changes.

## Step 0 results and rulings (3 Dec 2026)
Step 0 by Claude Code (read-only, `6f83258`); rulings by the architect, 3 Dec 2026.
1. **Drift.** Only the 24–25 Nov device-status ledger archive pairs `correctionSec` with `lastSyncEpoch` (29 sync pairs over 2 days; Particle keeps about 1 h of ledger versions, so 14 days can't be read). Non-zero corrections: Court1 −15 s over 24 h (15 s/day); ChurchSt-1a −4 s over 8 h and −1 s over 0.9 h (short-interval artifacts). Linear worst case after 7 days: about 105 s at 15 s/day, 154 s at the RC1 maximum of 22 s/day. **Ruling: accepted, worst case about 2.5 min at 7 days. The bench and the RC2 soak supply more data; no extra collection.**
2. **Consumers.** No call site is harmed by an error of about 2.5 min: `DailyBoundary.cpp:34` (daily cleanup fires within minutes of the close), `LedgerClient.cpp:132` (hold date against today's open time, hour-level), `State_Sleep.cpp:575` (report-interval alignment, off by seconds to minutes), `Generalized-Core-Counter.cpp:372` (600 s storm window); the sleep and hibernate branches (`State_Sleep.cpp:502/1072/1159`) need hour accuracy only. `Generalized-Core-Counter.cpp:1277` (`lastConnectionAgeSec`) would be off by the same amount. **Ruling: no consumer harmed; the `:1277` offset is telemetry only.**
3. **Persistence.** `SystemConfig::lastTimeSync` lives in StorageHelperRK's flash file, so it survives POWER_OFF and a HIBERNATE wake (read from code, not yet bench-verified). A granted stamp is not flushed synchronously (`Clock.cpp:419`: only a revoke is). **Ruling: no `flushNow()` on a granted stamp; a lost grant fails safe, and the bench run covers persistence.**
