AGENT: Copilot · MODEL: gpt-5.6-sol (standard tier; probed accepted 11 Dec 2026, Copilot CLI 1.0.124) · REASONING: medium
AUTHORIZATION SCOPE: in this checkout (branch `wo/2026-12-10-001-hibernate-result` at `af83c81`), edit `src/time/HibernateCycle.h`, `src/time/HibernateEligibility.cpp`, `src/state/State_Sleep.cpp`, `src/Generalized-Core-Counter.cpp`; edit tests and stubs under `tests/`, and delete `tests/hibernate_result_base_delta.py`; edit `docs/contracts/ledger-contracts.md`; run host tests and the local Device OS 6.6.0 build; write scratch files only under `build-tmp/WO-2026-12-10-001-stage7-fixes/` / NOT authorized: git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, editing any other file, any behaviour change beyond what is listed, deleting anything else you didn't create (including `build-tmp/` itself), touching any file outside this checkout.

# Stage 7 fix round: WO-2026-12-10-001 (verdict VERIFIED WITH FIXES)

**Binding:** the WO with Amendments 1–3 and the ruling under Amendment 3; the Stage 7 round 1 verdict `docs/work-orders/WO-2026-12-10-001-stage7-r1-verdict.md` (F1–F3); and the architect's **pre-rulings (11 Dec 2026)** below. Base for counts: `7c9bacf`. Code under fix: `cb8514b`.

## Do
1. **F1 + pre-ruling 2: unwrap the budget lambdas.** Remove the lambda wrappers. Each site keeps its original `Log` call exactly as in `7c9bacf`, at the same position, followed by a plain `HibernateCycle::recordResult("<code>");` that only stores the code and `Time.now()` (the log stays at the site, so the helper no longer logs). Format `HibernateCycle.h`'s `Result` struct and accessor conventionally: one member and one statement per line. Do not compress anywhere. Budget: **`src/` +14 net hard cap** (`git diff 7c9bacf --numstat -- src/`; removed lines count). Above +14: stop and report.
2. **Pre-ruling 1: `ok` after the RTC restore.** The `ok` record must come after the RTC bind (`ExternalRtc::ensureBound`, `src/Generalized-Core-Counter.cpp:295`, where Device OS seeds system time) and after `HibernateCycle::classifyWake()` (`:752`); it already does. Do not move it. Add a structural check that fails if the `ok` record moves before `ensureBound` or before `classifyWake(`.
3. **Pre-ruling 3: no shim.** Delete `tests/hibernate_result_base_delta.py`. The five `tests/sleep_*_structural_test.py` that use it read the real `src/state/State_Sleep.cpp` again; update their patterns where needed so they match the new code (each original `Log.warn` line now followed by `recordResult`). Keep every check they made on the base code; do not loosen a pattern beyond what the new lines need.
4. **F2: fixture.** In `tests/power_source_override_test.cpp` (about `:397`), set `startup.resetCount` to 255, its real maximum (a `uint8_t` recovery counter, `src/observability/StartupSnapshotRuntime.cpp:15`, `src/persist/RecoveryState.h:43`). Expected worst case 867/896.
5. **F3: docs.** `docs/contracts/ledger-contracts.md:210`: `hib` is an array, not an object.
6. Update the helper's own tests (`tests/hibernate_result_*`) for the new helper signature: each outcome still records its code and `at`, and each original log line is still present and byte-identical at its site.

If any item cannot be done as written, stop and report; do not redesign.

## Verify (run, report the real output)
1. Mutations on scratch copies, each caught: drop the record call at any one of the nine sites (show all nine); move the `ok` record before `classifyWake(`; `hib` as an object; `startup.deviceOS` kept; fixture at exactly 896 bytes (with a 895-byte control passing).
2. The worst-case fixture size and JSON.
3. The full host suite from a clean copy of the tree under your scratch directory (`.sh` via zsh, `.py` via python3): `N/N`.
4. Two local Device OS 6.6.0 Boron builds with fresh `BUILD_PATH_BASE`s: base `7c9bacf` (clean export) and the working tree: text/data/bss and any new `src/` warning.

## Report
Model and reasoning level actually used; `git diff 7c9bacf --numstat -- src/` and its net; `git diff cb8514b --stat`; each command with its result; any deviation. Leave everything uncommitted.
