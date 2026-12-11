AGENT: Copilot · MODEL: gpt-5.6-sol (standard tier; probed accepted 11 Dec 2026, Copilot CLI 1.0.124) · REASONING: medium
AUTHORIZATION SCOPE: in this checkout (branch `wo/2026-12-10-001-hibernate-result`), continue from the existing uncommitted round-1 changes; edit `src/time/HibernateEligibility.cpp`, `src/state/State_Sleep.cpp`, `src/Generalized-Core-Counter.cpp`, `src/cloud/DeviceStatusPublisher.cpp`, `src/time/HibernateCycle.h` (and its `.cpp` only if needed); edit or add host tests and stubs under `tests/`; edit `docs/FIELD_MEANINGS_REFERENCE.md` and `docs/contracts/ledger-contracts.md`; run host tests and the local Device OS 6.6.0 build; write scratch files only under `build-tmp/WO-2026-12-10-001-stage6/` / NOT authorized: git commit, push, merge, rebase, reset, checkout, switch, stash, any `gh pr`, `particle flash`, editing any other file, raising `DEVICE_STATUS_PAYLOAD_CAPACITY`, bumping `kLedgerSchemaVersion`, trimming any status field not named below, deleting anything you didn't create (including `build-tmp/` itself), touching any file outside this checkout.

# Stage 6 round 2 dispatch: WO-2026-12-10-001, last HIBERNATE result in the status ledger

**Binding spec:** `docs/work-orders/WO-2026-12-10-001-hibernate-result-in-status.md` with **Amendments 1, 2 and 3 and the architect's ruling under Amendment 3**; where they differ, the later one wins. Round 1 stopped at 905/896 (`WO-2026-12-10-001-stage6-stop-report.md`). Base for all counts: `7c9bacf` (its `src/` equals `main` `3c74cc2`).

## Do (on top of your round-1 working tree)
1. **`hib` shape (Amendment 2):** `"hib":["<code>",<epoch>]`, a 2-item array, text code first, written next to `clock` only when a result has been recorded this boot; otherwise omit the key. The helper, the codes, `ok` on the verified wake boot and the byte-identical log text stay as in round 1.
2. **Remove `startup.firmware` and `startup.deviceOS`** from the status payload (Amendments 2 and 3; fleet-ops impact accepted by the architect). Keep `startup.epoch`, `reason` and `resetCount`. `oscStatus`/`oscCtrl` stay removed.
3. **Worst-case fixture (Amendment 3), built from the real writer:** every field at the widest value the code can produce:
   - the firmware version: a 24-character string;
   - `configuredIntervalSec`: 65535 (a `uint16_t` setting, `Config.cpp:141`);
   - `effectiveIntervalSec`: 786420 (65535 × the largest battery multiplier, 12);
   - `connection.elapsedMs`: bounded by the connect budget (660000 ms plus the overrun seen in the field, e.g. 660024);
   - `clock.syncAgeSec`: 4294967;
   - epochs: 10 digits; `correctionSec`: −2147483648;
   - every label: the longest the code can return (the real label functions, not placeholders);
   - `hib`: `["sleep_returned",<10-digit epoch>]`;
   - −1 only where it is the widest.
   
   List each field's chosen value and its source (file:line) in your report. Expected about 874/896.
4. **Stop rule (Amendment 3 item 4):** if the fixture's `dataSize()` is ≥ 896, stop and report the size and the fields that make it up. No further trimming, no cap change.
5. **Tests and docs to match:** structural test(s) for the removed keys (absent, not null) and the `hib` array; the log-text, per-outcome and mutation tests from round 1, adjusted for the array; `docs/FIELD_MEANINGS_REFERENCE.md` and `docs/contracts/ledger-contracts.md` (remove `startup.firmware`/`startup.deviceOS`, document `hib`).

## Budget
`src/`: **+12 hard cap** (`git diff 7c9bacf --numstat -- src/`; removed lines count against it). Above +12: stop and report. Do not compress code to fit.

## Verify (run, report the real output)
1. The new and changed tests pass; each mutation (on a scratch copy, not the tracked file) fails the test that should catch it: dropping the record call from any one branch; writing `hib` as an object; leaving `startup.deviceOS` in.
2. The worst-case fixture size and JSON.
3. The full host suite (`.sh` via zsh, `.py` via python3): report `N/N`. `thermal_coupling_structural_test.py` fails while source copies sit under `build-tmp/`; keep none there, and say if that is the only failure.
4. Two local Device OS 6.6.0 Boron builds, each with a fresh `BUILD_PATH_BASE` under your scratch directory: the baseline `7c9bacf` (from a clean export of that commit under your scratch directory, not by switching branches) and the working tree. Report text/data/bss for both and any new `src/` warning.

If the change cannot be made as specified, stop and report; do not redesign.

## Report
Model and reasoning level actually used; `git diff 7c9bacf --numstat -- src/ tests/ docs/`; the worst-case table; each command with its result; any deviation. Leave everything uncommitted.
