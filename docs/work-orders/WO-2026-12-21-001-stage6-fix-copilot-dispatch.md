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
