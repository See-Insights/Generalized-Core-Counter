UNDER REVIEW: wo/2026-12-21-001-credit-to-debounce-expiry @ f236cffc6fcca6d69c62534f50f5dfb63bb44d1a
Findings: 1 Low (docs); 0 (src), 0 (tests), 0 (build); 0 High/Medium.

**VERIFIED WITH FIXES — documentation only.**

HEAD is `986f17e602f561f4559a820f73a1cdfaa95acadd`; only the dispatch file differs from the reviewed commit.

1. **Documentation — FAIL, Low.** [FIELD_MEANINGS_REFERENCE.md:7](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/docs/FIELD_MEANINGS_REFERENCE.md:7), `:9` need narrower claims:
   - The accepted pending-edge replay reproduces **564 s versus 599 s** through extracted production idle/sleep paths. The missing stretch is bounded by the processing delay.
   - “Last motion” must distinguish the **recorded processing timestamp** from the physical edge. Stable-clock replay: motion at 0 and +250 s, pending edge consumed at +400 s, final expiry at +700 s. Both paths credit **300 + 300 = 600 s**, versus **550 s** of real occupancy. Document that delayed processing can also extend the credited tail ([State_Modes.cpp:100](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Modes.cpp:100), `:229`).
   - Earlier boundary/boot caps win **on the trusted path**. An untrusted-open piece ignores `closeAt`; reproduced **300 s** credit despite a boundary only **50 s** after opening ([State_Common.h:405](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Common.h:405)).
   - The stable-clock qualification is correct: trusted ±30 s steps produced **540/600 s** for a real **570 s** session. “Rare” is an accepted expectation, not a frequency established by the supplied evidence; label it accordingly.

   These are wording corrections to the accepted behavior; no `src/` change is requested.

2. **2³¹ check — PASS.** [untrusted_piece_c2_test.sh:326](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted_piece_c2_test.sh:326): both crossing cases pass unchanged code. The signed mutant compiles, then UBSan rejects `-2147483296 - 2147483000`. At `:427`, sanitizer flags apply to the real extracted driver, including production `closeOccupancySessionSafely()`.

3. **Guard scope — PASS.** [untrusted_piece_c2_test.sh:57](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/tests/untrusted_piece_c2_test.sh:57): deleting either `timeValid` or `!piece` fails the exact-condition check. Moving the cap before the boot block or after `previousTotal` fails the position check. No plausibly accidental escape was found for these edits. The two guard deletions remain behaviorally equivalent, as established in round 1.

4. **Mutation table — PASS.** Scratch-copy checks against [State_Common.h:392](/Users/chipmc/Projects/Firmware/Generalized-Core-Counter/src/state/State_Common.h:392); unchanged control passes. Runtime failures below were verified independently of the structural check.

| Mutation | Observed rejection |
|---|---|
| Remove cap | Late-close assertion; also scope check |
| `min` → `max` | Late-close assertion |
| Drop `last != 0` | Zero-last assertion; also scope check |
| Drop `timeValid` | Scope check |
| Drop `!piece` | Scope check |
| Signed elapsed | UBSan signed-overflow failure |
| `/1000` → `/100` | Trusted-piece credit assertion |
| Omit debounce term | Trusted-piece credit assertion |

5. **Source/build — PASS.** The requested `git diff 263a4db f236cff… --stat -- src` is empty. Source remains **+6 net** against `276417e`; all three source trees (`263a4db`, reviewed SHA, HEAD) are `bf256e9fe2b223b2fcdcb915c2c705a2aed3b668`. Fresh local Device OS 6.6.0 Boron release build: **text/data/bss = 151404/1114/2264**. All five warnings match the prior build. Fresh `BUILD_PATH_BASE`: `build-tmp/WO-2026-12-21-001-stage7-r2/review-run/obj-release`.

**Host suite:** 136 passed, 0 failed, 1 not run out of 137 discovered. Thermal coupling passes from the clean copy. `release_title.sh:26` was not run because it creates commits and changes branches, prohibited by this dispatch.

**Interpreter:** `.sh` via zsh 5.9; `.py` via python3 3.15.2.  
**Actual run:** Codex CLI 0.174.0, `gpt-6-astra`, reasoning `high`, confirmed in the launch log.

Tracked files remain unchanged. Only review-created scratch artifacts were removed; pre-existing files were preserved.