AGENT: Copilot · MODEL: claude-sonnet-5.5 (standard tier; probed accepted 8 Dec 2026) · REASONING: medium
AUTHORIZATION SCOPE: edit `src/cloud/ReportPublisher.cpp`, `tests/report_payload_golden_test.cpp`, `tests/report_payload_golden_test.sh`, `tests/report_payload_fields_test.py` (and test stubs those tests need) and the deviation register in `docs/counting/v50-parity-spec.md`, in this checkout (branch `wo/2026-12-07-001-untrusted-report-stamp`), run host tests and the local Device OS 6.6.0 build, write scratch files only under `build-tmp/WO-2026-12-07-001-stage6/` / NOT authorized: git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, editing any other file, deleting anything you didn't create (including `build-tmp/` itself), touching any file outside this checkout.

# Stage 6 dispatch: WO-2026-12-07-001 (a report built with an untrusted clock carries no timestamp)

**Binding spec:** `docs/work-orders/WO-2026-12-07-001-untrusted-report-no-timestamp.md`, with `WO-2026-12-07-001-step0-report.md`. Where this file and the WO differ, the WO wins, except for the two controller notes below.

**Controller notes.**
1. **Base.** `main` was merged into the branch after the WO was written (#231 touched `ReportPublisher.cpp` and the golden test). The base for the diff and the budget is the branch HEAD you start from, not `beb62c8`; the WO's line numbers have shifted by about 2.
2. **No webhook change.** Chip's proof (8 Dec) showed Ubidots accepts an empty `?timestamp=` and stamps on arrival, so WO Change 4 does not apply.

## Do
1. WO Change 1, 2, 3: in `publishData()`, omit the `,"timestamp":…000` member when `Clock::isTrusted()` is false; everything else byte-identical. Leave the change uncommitted.
2. WO Change 5: the deviation register row.
3. WO Tests 1 and 2: untrusted case(s), and the two mutations (always omit; never omit). Cover counting and occupancy (including `stampOverride`) in the untrusted case.

## Budget
`src/`: +4 net target, **hard cap +8**. Count with `git diff --numstat -- src/`. Above +8: stop and report.

## Verify (run, report the real output)
1. `zsh tests/report_payload_golden_test.sh` and `python3 tests/report_payload_fields_test.py` pass.
2. The full host suite (`.sh` via zsh, `.py` via python3): report `N/N`.
3. A local Device OS 6.6.0 Boron build of the base and of your change (`AI_DEVELOPMENT_WORKFLOW.md` §3, "Mandatory: local toolchain build"; a fresh `BUILD_PATH_BASE` each, under your scratch directory): report text/data/bss for both and any `src/` warning.

If the change cannot be made as specified, stop and report; do not redesign.

## Report
Model and reasoning level actually used; `git diff --numstat -- src/ tests/ docs/`; each command with its result; any deviation. Do not commit.
