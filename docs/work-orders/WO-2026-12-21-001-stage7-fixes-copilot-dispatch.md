AGENT: Copilot · MODEL: gpt-5.6-sol (standard tier; probed accepted 21 Dec 2026) · REASONING: medium
AUTHORIZATION SCOPE: in this checkout (branch `wo/2026-12-21-001-credit-to-debounce-expiry`), edit `docs/FIELD_MEANINGS_REFERENCE.md` only; run host tests; scratch only under `build-tmp/WO-2026-12-21-001-stage7-fixes/` / NOT authorized: any change under `src/` or `tests/`, git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, editing any other file, deleting anything you didn't create (including `build-tmp/` itself).

# Stage 7 fixes: WO-2026-12-21-001, round 2 verdict VERIFIED WITH FIXES (Low, docs)

**Spec:** `WO-2026-12-21-001-stage7-r2-verdict.md` item 1, with Amendment 2 of the WO. No further Codex round.

## Do
Reword the two entries under `### Occ: ... session=<s> total=<s>` in `docs/FIELD_MEANINGS_REFERENCE.md` (lines 5-9), keeping the file's style and at most about 10 lines in all:
1. **Represents:** credit runs to the debounce expiry, where "last motion" is the **recorded processing timestamp** of the last PIR edge, not necessarily the physical edge. Earlier boundary and boot-anchor caps win **on the trusted path only**; an untrusted-open piece ignores them and is credited from its own millis() (for example 300 s despite a boundary 50 s after opening).
2. **Limitation (stable clock):** (a) a PIR edge pending during a stall and consumed only after idle or sleep has closed the expiring session starts the next session; the stretch up to the processing delay can go uncredited (replay: 564 s credited against 599 s); (b) conversely, delayed processing can extend the credited tail (motion at 0 and +250 s, the +250 s edge consumed at +400 s, expiry at +700 s: 600 s credited against 550 s of real occupancy); (c) a trusted wall-clock step between open and close shifts the credit by the step (a -30 s step: 540 s for a real 570 s session). State that "rare" is an expectation, not a measured frequency.

## Verify
`git diff --numstat -- src tests` is empty; the full host suite passes as before (`N/N`, `.sh` via zsh, `.py` via python3; `thermal_coupling_structural_test.py` fails only while source copies sit under `build-tmp/`). Report model and reasoning level actually used and `git diff --numstat`. Leave everything uncommitted.
