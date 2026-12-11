AGENT: Copilot · MODEL: claude-sonnet-5.5 · REASONING: medium
AUTHORIZATION SCOPE: edit `tests/report_payload_golden_test.sh` and `tests/report_payload_golden_test.cpp` in this checkout, run host tests, write scratch only under `build-tmp/WO-2026-12-07-001-stage6-r2/` / NOT authorized: any `src/` change, git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, editing any other file, deleting anything you didn't create.

# Stage 6 round 2, correction: one mutant is not the one the dispatch asked for

"trust checked only after the time sample" replaces the condition with `Clock::isTrusted() || !trustedBefore`. That is not an after-only check, and the steady untrusted vectors catch it on their own. Replace it with a mutant that behaves exactly as `Clock::isTrusted()` alone (it must still compile with `trustedBefore` otherwise unused, for example by keeping a `(void)trustedBefore;`).
Then show, from the mutant's actual output, that it is caught by the `trust 0->1` transition check and by nothing else, and that the "only before" mutant is caught by `trust 1->0`. Report the failing lines. Do not commit.
