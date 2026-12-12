AGENT: Copilot · MODEL: gpt-5.6-sol (GPT-5.x standard tier per Chip; probed accepted 11 Dec 2026, Copilot CLI 1.0.124) · REASONING: medium
AUTHORIZATION SCOPE: in this checkout (branch `wo/2026-12-10-001-hibernate-result`), edit `src/time/HibernateEligibility.cpp`, `src/state/State_Sleep.cpp`, `src/Generalized-Core-Counter.cpp`, `src/cloud/DeviceStatusPublisher.cpp`, and the one existing header or source file that holds the new helper (see Do 1); edit or add host tests under `tests/`; edit `docs/FIELD_MEANINGS_REFERENCE.md` and `docs/contracts/ledger-contracts.md`; run host tests and the local Device OS 6.6.0 build; write scratch files only under `build-tmp/WO-2026-12-10-001-stage6/` / NOT authorized: git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, editing any other file, raising `DEVICE_STATUS_PAYLOAD_CAPACITY`, bumping `kLedgerSchemaVersion`, deleting anything you didn't create (including `build-tmp/` itself), touching any file outside this checkout.

# Stage 6 dispatch: WO-2026-12-10-001, last HIBERNATE result in the status ledger

**Binding spec:** `docs/work-orders/WO-2026-12-10-001-hibernate-result-in-status.md`, **including Amendment 1 at the end, which overrides the body where they differ** (field name `hib`, `ok` on the wake boot, the osc keys removed). Step 0: `WO-2026-12-10-001-step0-report.md`. Base: `7c9bacf` (its `src/` equals `main` `3c74cc2`).

## Do
1. **One recording helper** that logs the existing line and stores the outcome code and the current epoch in RAM. Codes, exactly: `disabled`, `device_os`, `duration`, `rtc_not_set`, `rtc_read`, `rtc_invalid`, `wake_pin_low`, `sleep_returned`, `ok`. Put it in an existing file that already owns HIBERNATE state (for example `HibernateCycle` or `HibernateEligibility`); do not add a new module unless the budget forces it, and say which you chose and why.
2. **Failure outcomes (RAM only):** replace the `HibernateDiag: fail=...` lines in `shouldUseBoronRtcAlarmHibernate()` (`src/time/HibernateEligibility.cpp:30-57`) and the two HIBERNATE fallback warnings in `hibernateAttempt()` (`src/state/State_Sleep.cpp`: wake pin held low, `:740`; `System.sleep()` returned, `:737`) with calls to the helper. **The log text must stay byte-identical**, format specifiers and arguments included. No second copy of any reason string. The check order and every eligibility rule stay unchanged; `HibernateDiag: check` and `pass` lines stay as they are.
3. **`ok` on the wake boot (Amendment 1 A):** in the verified branch at `src/Generalized-Core-Counter.cpp:835` (`wakeVerdict.gateArm == HibernateWakeDiagnostics::GateArm::kNone`), record `ok` with `at` = the time it is recorded. An unverified wake records nothing, so the field stays absent.
4. **Publish (Amendment 1 B):** in `src/cloud/DeviceStatusPublisher.cpp`, next to the `clock` object, write `"hib":{"last":"<code>","at":<epoch>}` only when a result has been recorded this boot; otherwise omit the key. Remove the always-null `oscStatus` and `oscCtrl` (`:313-314`). No schema bump. Use the existing publish triggers; no new status-publish request (Step 0 item 2).
5. **Tests and docs to match:** update `tests/external_rtc_structural_test.py:48-49` (assert the two keys are absent, not null) and `docs/FIELD_MEANINGS_REFERENCE.md:202`; also the two `schemaVersion` rows in `docs/contracts/ledger-contracts.md` (`:108`, `:212`) that say the keys are always `null`; document `hib` there. Host tests per the WO's "Tests" section:
   - each outcome records its code and `at`; `ok` only on the verified wake;
   - the status JSON carries `hib`, stays valid, and stays under 896 with a **worst-case fixture**: every field at its longest value (longest strings, widest numbers, negative where signed) plus `hib` at its longest code (`sleep_returned`) and a 10-digit epoch. Build the fixture from the real writer, not a hand-written string;
   - the log text is unchanged (an existing log-text check, or a new one);
   - a mutation: dropping the record call from any one branch fails a test.

**Stop rule (Amendment 1 B):** if the worst case plus `hib` exceeds 896 (that is, `dataSize() >= 896`), **stop and report the worst-case size and the fields that make it up. Do not raise the cap, shorten other fields or redesign.**

## Budget
`src/`: **+7 net target, hard cap +12** (`git diff 7c9bacf --numstat -- src/`; removed lines count against it). Above +12: stop and report. Do not compress code to fit.

## Verify (run, report the real output)
1. The new and changed tests pass; show each mutation (on a scratch copy outside `src/`, not the tracked file) failing the test that should catch it.
2. The full host suite (`.sh` via zsh, `.py` via python3): report `N/N`. `thermal_coupling_structural_test.py` fails while source copies sit under `build-tmp/`; keep none there, and say if that is the only failure.
3. A local Device OS 6.6.0 Boron build with a fresh `BUILD_PATH_BASE` under your scratch directory: text/data/bss, and any new `src/` warning. Baseline: build `7c9bacf` the same way and report both.
4. The worst-case status size from the fixture, before and after.

If the change cannot be made as specified, stop and report; do not redesign.

## Report
Model and reasoning level actually used; `git diff 7c9bacf --numstat -- src/ tests/ docs/`; where the helper lives; each command with its result; the worst-case size; any deviation. Leave everything uncommitted.
