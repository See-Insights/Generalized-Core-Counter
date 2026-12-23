UNDER REVIEW: wo/2026-12-21-001-credit-to-debounce-expiry @ 263a4dbb0d6e529d132ffbd96c58084ab25441e4
Findings: 1 Medium (src), 1 Medium (tests), 1 Low (docs); 0 High.

**NOT VERIFIED**

HEAD is `db945d0f3bc6a389d31abc98eff4d70d753dba1d`; only the dispatch file differs from the reviewed commit.

1. **Cap — PASS.** [State_Common.h:391](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Common.h:391): exactly +6 source lines. Elapsed arithmetic is unsigned 32-bit; target `time_t` is signed 64-bit. The cap handles 2³² wrap, skips zero `last`, excludes untrusted pieces, and leaves the trust-loss early return unchanged. Earlier boundary/boot caps still win. The downstream `effectiveStart` clamp safely produces zero when expiry precedes start; independently exercised.

2. **Never undercredits — FAIL, Medium (src).** [State_Common.h:395](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Common.h:395), [State_Idle.cpp:52](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Idle.cpp:52), [State_Modes.cpp:151](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Modes.cpp:151).
   A pending PIR can make `last` older than real motion when these callers close. Reproduced using extracted production code against candidate and baseline:
   - Session opens at relative 0, with a nonzero millis anchor.
   - PIR arrives at +299 s; processing resumes at +335 s.
   - Idle/sleep closes the old session, then consumes the PIR and opens another.
   - Daily boundary at +599 s: candidate credits **300 + 264 = 564 s**; baseline credits **335 + 264 = 599 s**. Real occupancy is 599 s.
   The regression assertion fails candidate and passes baseline. Preserve pending-motion credit before closing/splitting; this requires an architectural ruling.
   Direct awake processing stamps motion before checking expiry and passes. Ordinary daily boundaries and boot re-arming pass; predicate and cap use the same debounce provider.
   Clock steps remain an existing limitation: a trusted −30 s correction yields 540 s for a real 570 s session. The universal “never undercredits” claim therefore also needs a stable-clock qualification.

3. **Truncation — PASS.** [State_Common.h:394](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Common.h:394): aligned 270 s pulses + 300 s debounce credits **570 s**. A million millisecond-phase combinations produced 570–571 s: 48 sessions total 456–456.8 min. More generally, a conservative ±2 s/session rounding bound gives ±1.6 min/day, still inside 453–464 min. This excludes clock steps and the source finding above.

4. **Changed expectations — PASS.** [occupancy_report_by_mode_test.cpp:769](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/occupancy_report_by_mode_test.cpp:769), `:819`: advancing observation by debounce +1 s while crediting only debounce is correct. These changes do not mask the pending-motion case; that case is absent.

5. **Tests — FAIL, Medium (tests).** The close helper is genuinely extracted from production source (`untrusted_piece_c2_test.sh:145`). However, [the wrap case at :316](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted_piece_c2_test.sh:316) misses signed subtraction overflowing across 2³¹. Add that case with UBSan; my added check passes candidate and rejects the signed mutant.

| Scratch mutant | Existing driver | Independent additional check |
|---|---|---|
| Remove cap | Assertion fails | — |
| `min` → `max` | Assertion fails | — |
| Drop `last != 0` | Assertion fails | — |
| Drop `timeValid` | Survives | Cap-scope contract fails |
| Drop `!piece` | Survives | Cap-scope contract fails |
| `elapsed/1000` → `/100` | Assertion fails | — |
| Signed elapsed/subtraction | Survives | 2³¹ crossing fails UBSan |
| Omit debounce term | Assertion fails | — |

The two guard deletions are behaviorally equivalent for valid credit paths because of the surrounding branches; their additional checks enforce the explicitly required scope, not a demonstrated credit difference.

6. **Linkage/build — PASS.** Production callers: `State_Modes.cpp:127,151`, `State_Idle.cpp:52`, `State_Report.cpp:55`. Fresh Device OS 6.6.0 release build: **151404/1114/2264**, versus independently built baseline **151324/1114/2264**. All five warnings match baseline. `nm` finds the helper and callers; disassembly confirms all four call paths invoke it.

7. **Docs — FAIL, Low (docs).** [FIELD_MEANINGS_REFERENCE.md:3](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/FIELD_MEANINGS_REFERENCE.md:3) needs an `Occ: session/total` explanation distinguishing credited expiry from observation/log time, including earlier caps. `docs/counting/v50-parity-spec.md:1` describes legacy counting behavior and needs no change.

**Host suite: 133/133**, including thermal from the clean copy; four Git-dependent checks passed after explicitly setting the scratch work-tree path.
**Interpreter:** `.sh` via zsh 5.9; `.py` via python3 3.15.2.
**Actual run:** Codex CLI 0.174.0, `gpt-6-astra`, reasoning `high`, confirmed in the launch log.
Tracked files remain unchanged. Only review-created scratch artifacts were removed; pre-existing files were preserved.