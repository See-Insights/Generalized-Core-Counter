AGENT: Codex · MODEL: gpt-6-astra (top accepted model; probed OK 8 Dec 2026, Codex CLI 0.174.0) · REASONING: high
AUTHORIZATION SCOPE: read the repository; run host tests (zsh for .sh, python3 for .py; inside this checkout); local Device OS 6.6.0 builds; scratch `build-tmp/WO-2026-12-07-001-stage7-r1/` (create it; use only that) for mutation copies and builds / Not authorized: editing any tracked file (mutate copies, or back up and restore with `cp`), commits, pushes, branch changes, `git checkout` or `git restore` of tracked files, network access, flashing, deleting anything you did not create (including `build-tmp/`).
UNDER REVIEW: wo/2026-12-07-001-untrusted-report-stamp @ 3517d2fb05578c566db4d563f3c447a12da41b0a
TIME-BOX: 90 minutes from dispatch. ROUND 1 OF AT MOST 2; three-level verdicts (VERIFIED, VERIFIED WITH FIXES, NOT VERIFIED) with the fixed two-line header of AI_DEVELOPMENT_WORKFLOW.md §4.

# Stage 7 dispatch, round 1: WO-2026-12-07-001 (a report built with an untrusted clock carries no timestamp)

**First line of your verdict: the `UNDER REVIEW` line above, with the full SHA** (check `git rev-parse HEAD` equals it first; this dispatch file and your verdict are untracked). **Second line: the finding counts by area.** The complete verdict goes in your final message. At most 150 lines.

Spec (binding): `docs/work-orders/WO-2026-12-07-001-untrusted-report-no-timestamp.md`, with `WO-2026-12-07-001-step0-report.md` (item 3 results and Chip's ruling: Ubidots stamps an empty `?timestamp=` on arrival and overwrites an identical timestamp; no webhook change). Stage 6 dispatch and transcript beside them.
Base: `09b1d95` (main merged into the branch because #231 touched `ReportPublisher.cpp` and the golden test). Review `git diff 09b1d95 -- src tests docs/counting`.
Controller measured: `src/` +5/−2 = net **+3** (target +4, cap +8). Suite 134/135 in this checkout: `thermal_coupling_structural_test.py` fails here only because it scans the source copies Stage 6 left under `build-tmp/`; it passes in a clean worktree with the change. Copilot reports local builds: base text 151308, change 151340, data 1114, bss 2256, no new warnings.
**Documented, do not raise as findings:** a report built untrusted lands at its arrival time (accepted by the WO); no re-stamping after a sync; nothing flashed or bench-tested; constructed evasions of the test tooling are documented limits (§4).

## Judge each (PASS / FAIL / NOT VERIFIED, `file:line`; for a finding: severity, the path that breaks, the smallest fix)
1. **Scope and goal.** Only the timestamp member is conditional; no path publishes a Ubidots payload with a device stamp while `Clock::isTrusted()` is false (counting, occupancy, measurement, `stampOverride`, the daily close report, any other publisher). Check where `publishData()` is called with an override and whether a value computed while untrusted can be sent as trusted, or the reverse, within one call.
2. **Trusted payload byte-identical**, including at the 256-byte boundary: truncation behaviour of the old literal versus `%s` (a partial timestamp member, a missing brace), and `stampMember[32]` against the largest `unsigned long`.
3. **Untrusted payload** is valid JSON in every mode and keeps field order.
4. **Consumers of the report.** Does anything on the device or in the tests parse, compare or depend on `timestamp` in the queued payload (webhook response handling, queue replay, daily boundary, occupancy bookkeeping)? Does `isTrusted()` have a side effect or thread hazard at this call site?
5. **Docs.** The deviation-register row matches WO Change 5.
6. **Tests and mutations.** Suite `N/N (sh via zsh, py via python3)`. The untrusted checks in the golden and fields tests: do they really fail if the member is kept, partly kept, or another field is lost? Run your own mutations on scratch copies, classified accidental or constructed: condition inverted; `Time.isValid()` used instead of `Clock::isTrusted()`; the comma left outside the conditional; `stampOverride` bypassing the condition.
7. **Budget, build, linkage.** Re-run `git diff 09b1d95 --numstat -- src`; one local toolchain build with a fresh `BUILD_PATH_BASE` (§3), no new `src/` warning; show the new behaviour is in the linked ELF (`nm`/`objdump`, not `strings`).

## Verdict format
Line 1: the `UNDER REVIEW` line. Line 2: counts by area. Then the verdict, a table of 1-7, findings, documented limits and known gaps listed separately, the mutation table, the model and reasoning level actually run, the interpreter line.
