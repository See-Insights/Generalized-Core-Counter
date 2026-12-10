# WO-2026-12-09-001: closing record (TimeDiag field reorder)

**Outcome (10 Dec 2026):** Stage 8 PASS (architect): the diff matches the WO exactly; `src/` net 0. Ready to merge on green CI; **no bench**. Branch `wo/2026-12-09-001-timediag-order`; base `8840c36`; reviewed code `499923b`.

## Budget versus actual
| Item | Budget (`src/`) | Cap | Actual net `src/` | Tests |
|---|---|---|---|---|
| Reorder the `TimeDiag:` format string and its arguments in `logTimeDiag()` (`src/time/ClockDiagnostics.cpp`): `trusted=` and `openness=` first | 0 net | +2, not raised | **0** (+9 −9) | `clock_resync_wiring_test.py` +4: `trusted=%d` and `openness=%d` must come before `tz=%s` |

No value, cast or log-level change.

## Stages
- **Step 0 (Claude Code, read-only):** clean. No test, tool or fleet-ops parser depends on a TimeDiag field position (`WO-2026-12-09-001-step0-report.md`). New positions (default time zone, worst case): `trusted=` 10, `openness=` 20, `lastSyncEpoch=` 61, all under the 160-character log cut. The worst-case line is 220 characters, so `tz=` and the tail of `local=` are still cut at the extreme.
- **Stage 6:** Copilot, `claude-sonnet-5.5`, low requested. **Reasoning actually used: Copilot did not confirm it could see or had set the level; recorded as unconfirmed.** The result was checked by the controller diff read, the full suite (131/131; `.sh` via zsh, `.py` via python3, run from a clean worktree) and a local Device OS 6.6.0 build (text/data/bss 151276/1114/2256 against 151308/1114/2256 for the base; the same five `src/` warnings, no `-Wformat`).
- **Stage 7 round 1:** Codex `gpt-5.6-sol`, medium, on `499923b`: **VERIFIED**, 0 High, 0 Medium, 0 Low. All five judged items PASS, including 22 specifier/argument pairs and two mutants (`tz=%s` first; `openness=%d` after `tz=%s`), both caught by the new check. No second round.
- **Controller edits:** none to tracked source or tests.

## Process notes
- **Empty-prompt relaunch:** the first Codex launch had its stdin redirected a second time (`</dev/null` after the dispatch), so it received an empty prompt. I killed it and relaunched with the dispatch as stdin (`cat dispatch | codex exec ... -`). The verdict is from the relaunch only.
- **`build-tmp/` leftover:** Codex left a scratch directory `build-tmp/WO-2026-12-09-001-stage7-r1/`; its own removal attempts were rejected. `build-tmp/` is untracked, so nothing in the diff. Source copies under `build-tmp/` make `thermal_coupling_structural_test.py` fail in the main checkout, so the suite is run from a clean worktree.
- **Pre-commit:** the repo's pre-commit hook has no config; docs commits used `PRE_COMMIT_ALLOW_NO_CONFIG=1`. Removal is Chip's decision.

## Accepted limits
No bench: the change is a log-format reorder with no behaviour change. The next image built from main will show `trusted=` and `openness=` at the front of the `TimeDiag:` line.

## Open
PR for this branch. Nothing else.
