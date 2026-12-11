AGENT: Copilot · MODEL: claude-sonnet-5.5 (standard tier; probed accepted 9 Dec 2026) · REASONING: medium
AUTHORIZATION SCOPE: edit `src/cloud/ReportPublisher.cpp`, `tests/report_payload_golden_test.cpp`, `tests/report_payload_golden_test.sh`, `tests/report_payload_fields_test.py` (and test stubs those tests need), in this checkout (branch `wo/2026-12-07-001-untrusted-report-stamp`), run host tests and the local Device OS 6.6.0 build, write scratch files only under `build-tmp/WO-2026-12-07-001-stage6-r2/` / NOT authorized: git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, editing any other file, deleting anything you didn't create (including `build-tmp/` itself), touching any file outside this checkout.

# Stage 6 dispatch, round 2: WO-2026-12-07-001, Amendment 1 (trust captured before the time is sampled)

**Binding spec:** Amendment 1 in `docs/work-orders/WO-2026-12-07-001-untrusted-report-no-timestamp.md`. Finding F1 is in `WO-2026-12-07-001-stage7-r1-verdict.md`.

## Do
1. In `publishData()`, capture `Clock::isTrusted()` before `Time.now()` is sampled, and include the timestamp member only if trust holds both then and at the existing later check. Everything else stays byte-identical. Leave the change uncommitted.
2. Add executable tests for both transitions within one call: untrusted before the sample and trusted after (false→true), and trusted before and untrusted after (true→false). Neither may carry a `timestamp`. A fix that checks only one of the two points must fail one of these cases; add both of those mutants.

## Budget
`src/`: the WO total against `09b1d95` is **+4 net target, hard cap +8** (round 1 used +3). Count with `git diff 09b1d95 --numstat -- src/`. Above +8: stop and report. Don't compress code to meet it.

## Verify (run, report the real output)
1. `zsh tests/report_payload_golden_test.sh` and `python3 tests/report_payload_fields_test.py` pass.
2. The full host suite (`.sh` via zsh, `.py` via python3): report `N/N`. `thermal_coupling_structural_test.py` fails while source copies sit under `build-tmp/` (an earlier stage left some); say if that is the only failure.
3. A local Device OS 6.6.0 Boron build of your change with a fresh `BUILD_PATH_BASE` under your scratch directory: text/data/bss and any new `src/` warning (round 1 change: 151340/1114/2256).

If the change cannot be made as specified, stop and report; do not redesign.

## Report
Model and reasoning level actually used; `git diff 09b1d95 --numstat -- src/ tests/`; each command with its result; any deviation. Do not commit.
