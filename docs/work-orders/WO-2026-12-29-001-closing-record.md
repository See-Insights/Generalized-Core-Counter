# WO-2026-12-29-001: closing record (M-SoM bring-up, milestone M1)

**Status (31 Dec 2026):** architect Stage 8 **PASS** on `f6213c6`. The PR is open and **held until the Muon bench passes**. Bench only; no release.

## Accepted Boron criterion (architect, Stage 8)
The Boron image **differs from base only in `__LINE__`-derived constants, the build ID and the module trailer.** (Replaces the WO's byte-identical criterion, ruling 2 and Amendment 2's wording.)

Device OS 6.6.0, base `f9b3dae` against `f6213c6`, same build directory path, fresh `BUILD_PATH_BASE` each, both 152,618 bytes:

| Offsets (0-based, inclusive) | Bytes | What it is |
|---|---|---|
| 151444-151463 | 20 | GNU build ID |
| 152580-152611 | 32 | Module SHA-256 (module trailer) |
| 152614-152617 | 4 | Module CRC-32 (module trailer) |

56 bytes in total. **No `__LINE__`-derived constant differs, and no other code or data.** Base SHA-256 `24fb3b36c27225892046e79f92d2bcb4fb2f3ea83bdc53ee54a09b6e4dcbaa04`, branch `6363f9d500bf504d5c09eee721a8ab458cb9681f835979163cc5e8d1501a05be` (image hashes depend on the build directory path). Method: `WO-2026-12-29-001-stage6-controller-check.md`.

## What was delivered
- One M-SoM pin map (sensor D2/D26/D6, button D3 with pull-up, no status LED, RTC bound without an interrupt pin, no TMP36). Boron behaviour unchanged. `src/` +32 net (cap +40).
- A button pull-up fix in the sleep wake path (`State_Sleep.cpp`), and a host test for the pin map and wake mode.
- msom image on Device OS 6.6.1: 147,456 bytes, SHA-256 `fcb9bde04558f80bd99a96d3088b724dcb72af0c2ed3ad8d33c6bc290366f158`, same warnings as base. Not flashed.

## Review
- Stage 7 round 1 at `ac77f76` (Codex `gpt-6-astra`, medium): VERIFIED WITH FIXES (two Medium test gaps, one Low diagnostics). Tests fixed by Copilot; all five named mutations fail a test.
- Amendment 2: `#line` directives removed (resolves the Low finding); `WATCHDOG_DONE_PIN` defined once. No second Codex round. Controller re-run: 138/138 (`.sh` via zsh, `.py` via python3).

## Open: bench (not run)
Needs the M-SoM product, its default-settings ledger and webhook, and the M524 on Device OS 6.6.1. Then rebuild the msom image from the branch and flash over USB. Pass conditions are the WO's "Bench" section: no reset loop; reports arrive on Singtel; the header stays powered through ULP sleep; wakes on an exerciser pulse and on the timer; an undisturbed day lands in 453-464 min.

## Incidents
A Copilot test run exported `GIT_DIR` and wrote two empty commits and a branch into the local repository. Repaired; nothing stray reached the remote (controller check).
