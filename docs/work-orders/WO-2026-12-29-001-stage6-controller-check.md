# WO-2026-12-29-001: controller check of Stage 6 (Claude Code, 29-30 Dec 2026)

**Stage 7 not dispatched: waiting on a ruling about the Boron byte-identity test.**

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
