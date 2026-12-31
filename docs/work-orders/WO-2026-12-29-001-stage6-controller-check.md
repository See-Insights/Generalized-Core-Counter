# WO-2026-12-29-001: controller check of Stage 6 (Claude Code, 29-30 Dec 2026)

**Ruled 31 Dec 2026 (architect):** code and data identity is accepted for Boron, with the differing byte ranges listed below, and the msom bench image builds on Device OS 6.6.1. Stage 7 follows.

- **Fix round:** the Stage 6 commit `8df0390` left D3 floating on msom after the first ULP wake (`State_Sleep.cpp:910` reset the pin to `INPUT`). Fixed by `BUTTON_PIN_MODE` in `device_pinout.h`, used there and in `initializePinModes()`. `src/` +39 net (cap +40).
- **Host suite:** 137/137 in a fresh clone (`.sh` via zsh, `.py` via python3).
- **msom:** 147,456 bytes, SHA-256 `67ed003eb01ecc347da3ddbbfd3b4d9f379c0e5ae71dcaef7c1b06fa6712207b`, no new `src/` warning.
- **Boron: not byte-identical** with the plain build command, same directory path, fresh `BUILD_PATH_BASE`. Base `10171f7b...` (reproduced twice), candidate `762c3bd7...`, both 152,618 bytes.
  - 56 bytes differ: GNU build ID (20), module SHA-256 (32), module CRC (4).
  - Disassembly, symbol sizes and section sizes are identical, except `.debug_str` (+22 bytes: the new macro's name). The build ID hashes debug information.
- **Copilot's report of "byte-identical"** used added flags (`-g2`, a fixed `-frandom-seed`), which is not the WO's test.
- **The `#line` directives** are needed: without them the Boron image differs.

## Incident during the fix round: the host suite wrote to the real repository

- Copilot ran the suite from a copy with `export GIT_DIR="$root/.git"` (fix transcript, "Run clean full host suite"). `tests/release_title.sh` builds a scratch repo with `git init`, `commit` and `checkout -b side`; with `GIT_DIR` set those ran on this repository.
- Effect (local only): empty commits `ee6f2dc` ("one") on the WO branch and `add97fd` ("two") on a new branch `side`, which was left checked out.
- Repair (Claude Code, 30 Dec): the fix commit was recreated on `034f6d4` with the same tree (`e92bf91`), `HEAD` returned to the WO branch, `side` deleted. Nothing stray reached the remote; local tags match the remote.

## Boron: the differing byte ranges (for the closing record; checked 31 Dec)

Device OS 6.6.0, both images 152,618 bytes. Offsets are 0-based and inclusive.

| Offsets | Bytes | What it is |
|---|---|---|
| 151444-151463 | 20 | GNU build ID (equals `readelf -n` on each ELF) |
| 152580-152611 | 32 | Module trailer: SHA-256 of the module |
| 152614-152617 | 4 | Module CRC-32 |

- Nothing else differs (`cmp` over the whole file; the 2-byte suffix size between hash and CRC is the same).
- The hash and CRC in both images recompute correctly from their own contents.
- Copying the base build ID into the candidate and recomputing the hash and CRC gives a file **byte-identical to the base**.
- Base `10171f7be3c5dd37a6b2d055371204b66e11b9100914f702ac24091893969aa1`, candidate `762c3bd7c60ed59554d795155c4aba16ca1f4984abdf16c1c04c6251e3cc547b`.

## msom on Device OS 6.6.1 (ruling 1; 31 Dec)

- Toolchain: `v6.6.1` cloned with submodules to `~/.particle/toolchains/deviceOS/6.6.1`; gcc-arm 10.2.1, buildtools 1.1.1.
- Branch head (`src/` as of `e92bf91`): 147,456 bytes, SHA-256 `fcb9bde04558f80bd99a96d3088b724dcb72af0c2ed3ad8d33c6bc290366f158`.
- Base `f9b3dae`: SHA-256 `42a77fa4f935b62c9a55460d29549afdc5e5d1d6bfca12137541ce37e9c34148`. Same set of warnings as the branch.
- Not yet flashed. The bench M524 also needs Device OS 6.6.1.

## Stage 7 round 1 and fixes (31 Dec)

- **Verdict:** VERIFIED WITH FIXES (Codex `gpt-6-astra`, medium), at `ac77f76`: F1, F2 Medium (tests), F3 Low (diagnostics). No second Codex round (§4).
- **F1, F2 fixed** by Copilot (`gpt-5.6-sol`, medium): one new test, `tests/msom_pinout_wake_test.sh`, using the real `device_pinout.h`/`.cpp` and the post-wake `pinMode` line from `State_Sleep.cpp`. No `src/` change, so the binaries reviewed in Stage 7 are unchanged.
- **Controller re-run** (fresh clone plus the new test): 138/138, `.sh` via zsh, `.py` via python3. All five mutations from the verdict now fail a test: msom pull-up removed, post-wake `INPUT`, and D2 to D4 (new test); msom `interruptPin(WKP)` restored (RTC structural test); Boron `#else` branch removed (RTC structural and watchdog tests).
- **F3:** was recorded here as a line mapping; Amendment 2 removed the `#line` directives, so the mapping no longer applies and line numbers are correct.

## Amendment 2 (31 Dec): fix round and re-run

**This replaces the earlier `#line` notes, the byte-identical results and the `src/` +39 figure above.**

- Copilot (`gpt-5.6-sol`, medium): all eight `#line` directives removed; `WATCHDOG_DONE_PIN = D5` defined once, outside the platform `#if`, in the base's definition order. `src/` +32 net (cap +40).
- Host suite (controller, fresh clone): 138/138, `.sh` via zsh, `.py` via python3.
- msom, Device OS 6.6.1: 147,456 bytes, SHA-256 `fcb9bde04558f80bd99a96d3088b724dcb72af0c2ed3ad8d33c6bc290366f158` (the same image as before the amendment), base `42a77fa4...`, same warnings as base.

### Boron proof, Device OS 6.6.0 (same directory path, fresh `BUILD_PATH_BASE` each)
Both 152,618 bytes; base `24fb3b36c27225892046e79f92d2bcb4fb2f3ea83bdc53ee54a09b6e4dcbaa04`, candidate `6363f9d500bf504d5c09eee721a8ab458cb9681f835979163cc5e8d1501a05be`; same warnings. (Image hashes depend on the build directory path; compare only within one run.)

| Offsets (0-based, inclusive) | Bytes | What it is | Line number? |
|---|---|---|---|
| 151444-151463 | 20 | GNU build ID, a hash that covers debug information | Not a `__LINE__` constant |
| 152580-152611 | 32 | Module SHA-256 | Follows from the build ID |
| 152614-152617 | 4 | Module CRC-32 | Follows from the build ID |

- **No `__LINE__`-derived constant differs, and no other code or data:** disassembly and `nm -S` output are identical; with debug information and the build ID removed, the only ELF sections that differ are `.module_info_suffix` and `.module_info_crc`.
- Copying the base build ID into the candidate and recomputing the hash and CRC gives the base file exactly.
- What changed the build ID: debug information only. `.debug_line` is 1 byte longer (line numbers) and `.debug_str` 22 bytes longer (the macro name `BUTTON_PIN_MODE`).
- **For Stage 8:** the three ranges are the fingerprint and trailer accepted in ruling 2. None maps to a line number, so Amendment 2's wording needs them named as allowed.
