# WO-2026-12-07-001: closing record (a report built with an untrusted clock carries no timestamp, RC2)

**Outcome (9 Dec 2026):** **NOT VERIFIED, accepted by the architect:** the residual case (carry expiry between the two checks, then a sync) samples a clock that was trusted moments earlier; it can't produce an unconfirmed stamp; no fix. (§12 guardrail 4.)
Branch `wo/2026-12-07-001-untrusted-report-stamp`; base `09b1d95`; reviewed code `adf2512`. Merge is **HOLD until the Dev-14 bench**.

## Budget versus actual
| Item | Budget (`src/`) | Raised to | Actual net `src/` | Tests |
|---|---|---|---|---|
| Timestamp member omitted when untrusted; trust required before and after the time sample (`ReportPublisher.cpp`) | +4 target, cap +8 | not raised | **+4** (+6 −2) | `report_payload_golden_test.cpp` and `.sh`, `report_payload_fields_test.py` |

## Stages
- **Step 0 (Claude Code):** Ubidots accepts an empty `?timestamp=` and stamps on arrival; it overwrites an identical timestamp. No webhook change.
- **Stage 6:** Copilot `claude-sonnet-5.5` (`3517d2f`). `src/` +3.
- **Stage 7 round 1:** Codex `gpt-6-astra` high on `3517d2f`: NOT VERIFIED, 1 Medium (`src/`): the time was sampled before the trust check.
- **Amendment 1 (architect):** capture trust before sampling, require it before and after, test both transitions. Applied by Copilot (`adf2512`); it reported that it could not confirm the reasoning level was medium. One mutant was not the after-only check the dispatch asked for; Copilot corrected it in a second run, before review.
- **Controller checks on `adf2512`:** suite 135/135 (sh via zsh, py via python3) in a clean worktree; Device OS 6.6.0 Boron text/data/bss 151348/1114/2256; no new warnings.
- **Stage 7 round 2 (last):** Codex `gpt-6-astra` high: NOT VERIFIED, 1 Medium (`src/`), accepted above.
- **Amendment 2 (architect):** bench route with a bench-only image, `kMaxCarryAgeSec = 3600`.

## Known gaps (none fixed here)
- The accepted residual case above.
- NaN/Inf temperatures produce invalid JSON in stress vectors; predates this change.
- `tools/exerciser_baseline.py` skips reports without a timestamp.
- `report_payload_fields_test.py` alone misses two mutations; the golden test catches them.

## Bench (Amendment 2): pending
**Controller note (9 Dec):** the carry age alone does not make a running unit untrusted. Trust is a sync within 24 h on the current boot (`kMaxSyncAgeMs`, `Clock.cpp:488`) **or** the carry. The run therefore adds one step the amendment does not list: **reset Dev-14 after the antenna is off**, so the new boot has only the carry. The image is exactly as ruled.

**Image:** `bench/2026-12-09-nostamp-5095-NEVER-RELEASE` at `58c4ff6`; CI run `48209794390`; `firmware-boron-6.6.0.bin`, 152618 B, SHA-256 `63ffac6b1bf61885175a12ffcc67d1bdc2b1f07ffe654aa2bc369a3528010b4a`; product 13 at version 5095, `v50.2-NOSTAMP-BENCH-ONLY`; the 3600 compare is in `isClockTrusted()` in the CI ELF. **PR:** #264 (draft, HOLD until bench).
