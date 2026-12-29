AGENT: Codex · MODEL: gpt-6-astra (top tier, as round 1; probed accepted 21 Dec 2026, Codex CLI 0.174.0) · REASONING: high
AUTHORIZATION SCOPE: read the repository; run host tests (zsh for .sh, python3 for .py); local Device OS 6.6.0 builds; scratch `build-tmp/WO-2026-12-21-001-stage7-r2/` (create it; use only that) for mutation copies and builds / Not authorized: editing any tracked file (mutate copies), commits, pushes, branch changes, `git checkout` or `git restore` of tracked files, network access, flashing, deleting anything you did not create (including `build-tmp/`).
UNDER REVIEW: wo/2026-12-21-001-credit-to-debounce-expiry @ f236cffc6fcca6d69c62534f50f5dfb63bb44d1a
TIME-BOX: 90 minutes from dispatch. ROUND 2 OF AT MOST 2 (FINAL); three-level verdicts (VERIFIED, VERIFIED WITH FIXES, NOT VERIFIED), AI_DEVELOPMENT_WORKFLOW.md §4.

# Stage 7 dispatch, round 2: WO-2026-12-21-001, credit a session up to its debounce expiry

**First line of your verdict: the `UNDER REVIEW` line above, with the full SHA** (check `git rev-parse HEAD` first). **Second line: the finding counts by area.** The complete verdict goes in your final message. At most 80 lines.

Spec (binding): `WO-2026-12-21-001-credit-to-debounce-expiry.md` **with Amendment 1 (items 2-4) and Amendment 2 (it replaces Amendment 1 item 1: option (c), the Stage 6 cap is kept, no `src/` change in the fix round)**. Round 1 verdict: `WO-2026-12-21-001-stage7-r1-verdict.md` (on `263a4db`). Base `276417e`. The cap commit is `263a4db`; the fix round (`f236cffc6fcca6d69c62534f50f5dfb63bb44d1a`) changes only `tests/untrusted_piece_c2_test.sh` and `docs/FIELD_MEANINGS_REFERENCE.md`: confirm `git diff 263a4db f236cffc6fcca6d69c62534f50f5dfb63bb44d1a --stat -- src` is empty. HEAD may be later only by commits that add this dispatch file.

Reported by Copilot (`gpt-5.6-sol`, medium) and re-run by the controller: `src/` +6 net against base (at the cap, unchanged since round 1); `untrusted_piece_c2_test.sh` passes with the new cases and all mutants caught; host suite 136/137 with only `thermal_coupling_structural_test.py` failing (other WOs' source copies under `build-tmp/`; run from a clean copy).

**Closed, do not raise:** the pending-PIR split (accepted limitation, Amendment 2: judge only whether the documentation matches the code); why Dev-09's wakes run late; constructed evasions of test tooling; the round 1 items you passed (cap arithmetic, truncation, linkage, builds) unless the fix round changed them.

## Judge each (PASS / FAIL / NOT VERIFIED, `file:line`)
1. **The limitation is documented and matches the code.** Read the two new entries in `docs/FIELD_MEANINGS_REFERENCE.md` against `State_Common.h` (cap), `State_Idle.cpp:52`, `State_Modes.cpp:127,151` and your round 1 replay. Is every claim true: credit to the debounce expiry; the boot-anchor and boundary caps still win; the stall bound; "rare"; the stable-clock qualifier? Anything overstated or missing (for example the clock-step case you found, or a case where credit exceeds the real session)?
2. **2^31 wrap check.** Does the new case in `tests/untrusted_piece_c2_test.sh` kill a signed elapsed under UBSan, as your round 1 check did? Is the UBSan build applied to the real driver?
3. **Guard scope checks.** The exact-text check of the cap's condition and position: does it fail when `timeValid` or `!piece` is dropped (round 1: survived)? Is it plausibly accidental to defeat?
4. **Mutation table** (scratch copies): remove cap; min->max; drop `last != 0`; drop `timeValid`; drop `!piece`; signed elapsed; `elapsed/1000`->`/100`; omit the debounce term. Each must fail a test.
5. **`src/` unchanged since the cap commit; one local release build, fresh `BUILD_PATH_BASE`, no new warning** (a sanity check only; round 1 numbers: 151404/1114/2264).

Report the mutation table, the model and reasoning level actually run, and the interpreter line.
