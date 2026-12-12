AGENT: Copilot · MODEL: gpt-5.6-sol (standard tier; probed accepted 11 Dec 2026, Copilot CLI 1.0.124) · REASONING: medium
AUTHORIZATION SCOPE: in this checkout (branch `wo/2026-12-10-001-hibernate-result` at `f77b374`; code as reviewed at `cb8514b`), edit `src/time/HibernateCycle.h` (and `src/time/HibernateCycle.cpp` if you place definitions there), `src/time/HibernateEligibility.cpp`, `src/state/State_Sleep.cpp`, `src/Generalized-Core-Counter.cpp`; edit tests, stubs and fixtures under `tests/`, and delete `tests/hibernate_result_base_delta.py`; edit `docs/contracts/ledger-contracts.md` and `docs/FIELD_MEANINGS_REFERENCE.md`; run host tests and the local Device OS 6.6.0 build; write scratch files only under `build-tmp/WO-2026-12-10-001-stage7-fixes-r2/` / NOT authorized: git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, editing any other file, any behaviour change beyond what is listed, deleting anything else you didn't create (including `build-tmp/` itself), touching any file outside this checkout.

# Stage 7 fix round 2: WO-2026-12-10-001

**Binding:** the WO with Amendments 1–3, the ruling under Amendment 3, and **"Stage 7 fix-round rulings (architect, 11 Dec 2026)"** at the end of the WO; the Stage 7 round 1 verdict `WO-2026-12-10-001-stage7-r1-verdict.md` (F1–F3). Fix round 1 stopped at +24 against +14 (`WO-2026-12-10-001-stage7-fixes-transcript.md`). Base for counts: `7c9bacf`.

## Do
1. **Helper (revised pre-ruling 2):** `HibernateCycle::recordResult(const char *code)` stores the code and `Time.now()` **and** logs `HIBERNATE: result=<code>` (`Log.info`). No lambdas, no `LogFn` template. Conventional formatting: one member and one statement per line, nothing packed.
2. **Sites:** at each of the nine sites, `recordResult(code)` **replaces** the existing `Log` line one-for-one. **Keep a site's original `Log` line (unchanged, before the `recordResult` call) only where it carries runtime values worth keeping.** Apply exactly this:
   - replace: `disabled`, `device_os`, `rtc_not_set`, `rtc_read` (`HibernateEligibility.cpp`), `wake_pin_low` (`State_Sleep.cpp`);
   - keep the original line, then `recordResult`: `duration` (`requested=%lu`), `rtc_invalid` (`epoch=%ld`), `sleep_returned` (`err=%d`), `ok` (`HibernateWake: reason=... req=... actual=... err=... count=...`).
   
   The `HibernateDiag: check` and `pass` lines stay as they are. No control-flow change.
3. **Pre-ruling 1:** the `ok` record stays where it is (after `ExternalRtc::ensureBound`, `Generalized-Core-Counter.cpp:295`, and `classifyWake()`, `:752`). Add a structural check that fails if it moves before either.
4. **Pre-ruling 3:** delete `tests/hibernate_result_base_delta.py`; the five `tests/sleep_*_structural_test.py` read the real `src/state/State_Sleep.cpp` again, with patterns updated only as far as the new lines need. Keep every check they made.
5. **Log-text consumers:** update whatever parses the replaced lines to the new `HIBERNATE: result=<code>` text: `tests/s2_hibernate_normalise.py`, `tests/s2_transcript_normalise.py`, `tests/sleep_execution_equivalence_test.sh` and `tests/fixtures/sleep_execution_transcript.txt`, `tests/hibernate_wake_diagnostics_test.sh`, `tests/hibernate_result_structural_test.py`, and `docs/FIELD_MEANINGS_REFERENCE.md`. A log-text test checks the new line and that each kept line is byte-identical to `7c9bacf`.
6. **F2:** `tests/power_source_override_test.cpp` (about `:397`): `startup.resetCount` = 255 (a `uint8_t` counter, `src/observability/StartupSnapshotRuntime.cpp:15`). Expected worst case 867/896.
7. **F3:** `docs/contracts/ledger-contracts.md:210`: `hib` is an array, not an object.

## Budget
**`src/` hard cap +16 net** (`git diff 7c9bacf --numstat -- src/`; removed lines count). **Measure first**, before running the suite or builds. If over +16: stop, leave tracked files unchanged, and report the added/removed count **per site** (each of the nine sites, the helper, the includes, the publisher). Do not compress code to fit.

## Verify (run, report the real output)
1. Mutations on scratch copies, each caught: drop `recordResult` at each of the nine sites (show all nine); move the `ok` record before `classifyWake(`; `hib` as an object; `startup.deviceOS` kept; fixture at exactly 896 bytes (with a 895-byte control passing); one kept `Log` line altered.
2. The worst-case fixture size and JSON.
3. The full host suite from a clean copy of the tree under your scratch directory (`.sh` via zsh, `.py` via python3): `N/N`.
4. Two local Device OS 6.6.0 Boron builds with fresh `BUILD_PATH_BASE`s: base `7c9bacf` (clean export) and the working tree: text/data/bss and any new `src/` warning.

If any item cannot be done as written, stop and report; do not redesign.

## Report
Model and reasoning level actually used; `git diff 7c9bacf --numstat -- src/` and its net, with the per-site breakdown; `git diff cb8514b --stat`; each command with its result; any deviation. Leave everything uncommitted.
