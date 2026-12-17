# Jet Force Gemini (N64) â€” Explorer's Guide

A plain-English map of the **Jet Force Gemini (N64)** semantic C99 codebase for researchers, modders, and contributors.

## Quick Stats

- **Source Units:** `443` C99 files (`148,786` lines, `0` readability lint findings)
- **Functions & Symbols:** `2,663` lifted functions / `2,923` named symbols
- **Recovered Types:** `3,213` structs, `25,101` named fields, `5,425` named globals

## Where to Find Things (`src/game/`)

| Subsystem | Files | What It Controls | Example Entry Points |
|---|---:|---|---|
| [`ai/`](../src/game/ai/) | 9 | Enemy/NPC behavior states, pathing, and encounter drops | `ai_helper_1`, `wakeSetupRipple`, `ai_helper_2` |
| [`audio/`](../src/game/audio/) | 12 | Sound banks, N64 audio/AL channels, voice streams, and music playback | `amCalcSfxStereo`, `amSndPlayXYZ`, `amSndSetVolXYZ` |
| [`boot/`](../src/game/boot/) | 5 | Main loop, RDP/RSP/VI DMA setup, display buffers, and scene submission | `boot`, `bootCheckStack`, `scMain` |
| [`camera/`](../src/game/camera/) | 12 | Camera projection, target tracking, and viewport math | `camlightInit`, `camlightFlush`, `camlightAdd` |
| [`core/`](../src/game/core/) | 6 | Core engine tasks, draw slots, overlays, and mesh submission | `mainLoadGlobalFlags`, `mainSaveGlobalFlags`, `mainPauseDisable` |
| [`hud/`](../src/game/hud/) | 11 | HUD, on-screen text, and instrument overlays | `hud_helper_34`, `hud_helper_35`, `cpuXYPrintf` |
| [`level/`](../src/game/level/) | 14 | Level subsystem routines and state | `level_helper_17`, `dAngle`, `level_helper_18` |
| [`math/`](../src/game/math/) | 2 | Vector, matrix, interpolation, and N64 math helpers | `mathMtxXFMF`, `mathMtxFastXFMF`, `mathMtxCatF` |
| [`memory/`](../src/game/memory/) | 8 | Memory subsystem routines and state | `packSaveCharacter`, `packLoadGameEprom`, `packSaveGameEprom` |
| [`menu/`](../src/game/menu/) | 19 | Pause menus, inventory UI, status screens, and dialog panels | `frontFreeMode`, `frontInitMode`, `frontSetMode` |
| [`modules/`](../src/game/modules/) | 252 | Dynamically loaded Runlink gameplay, boss, menu, AI, and object overlays | `RecceNodeMover`, `squadstidyeventlist_step_1`, `squadstidyeventlist_step_2` |
| [`objects/`](../src/game/objects/) | 37 | Objects subsystem routines and state | `objPrintShardCluster`, `objPrintSeveredLimb`, `objDrawSimpleObject` |
| [`player/`](../src/game/player/) | 25 | Player state machine, actions, and movement physics | `waterbubbleControl`, `invisibilityInit`, `invisibilityControl` |
| [`render/`](../src/game/render/) | 22 | Scene rendering, particle emitters, lighting, and draw queues | `shadowInitBuffers`, `shadowFreeBuffers`, `shadowChangeBuffer` |
| [`runlink/`](../src/game/runlink/) | 3 | Dynamic Runlink overlay loader and jump relocation | `runlinkDownloadCode`, `runlinkEnsureJumpIsValid`, `runlinkIsModuleLoaded` |
| [`save/`](../src/game/save/) | 3 | Save state serialization and FlashROM / EEPROM integration | `flashROMInit`, `hitGetModCompareMask`, `hitGetInelasticVelocity` |
| [`weapons/`](../src/game/weapons/) | 3 | Weapons subsystem routines and state | `muzzleFlashInit`, `explosionStart`, `explosionInit` |

## Repository Layout Explained

- **`src/game/`** â€” The readable C99 game code, organized by subsystem folder. Every file is standard C99 with named functions, structs, and fields.
- **`include/`** â€” Header files (`*.h`) defining recovered game structs, constants, and function prototypes, mirroring `src/game/`.
- **`config/symbol_addrs.txt`** â€” Master address-to-name map (`Symbol = 0xADDR;`) for every function and global variable. Ideal for importing into Ghidra or Binary Ninja.
- **`bridge/`** â€” Auto-generated ABI glue (`semantic_bridge.c` / `.h`) that connects these C99 functions to a local static recompiler. You do **not** need to read or edit these files to understand the game.
- **`docs/`** â€” Progress telemetry (`progress/`), hardware/memory documentation, and this guide.

## Browsing & Local Syntax Check

- **Search a function or global address:** look up any name in `config/symbol_addrs.txt` (or `config/functions_catalog.json`).
- **Compile-check any C file locally** (requires Clang):

```sh
clang -std=gnu99 -fsyntax-only -Wall -Wextra -Werror -Iinclude -Isrc/game src/game/<subsystem>/<file>.c
```

