# Jet Force Gemini (U) [!] — Explorer's Guide

A plain-English map of the **Jet Force Gemini (U) [!]** semantic C99 codebase for researchers, modders, and contributors.

## Quick Stats

- 443 files totaling 148,786 lines of code
- 2,663 functions with 2,923 symbols named
- 3,212 structs, 24,823 fields, 5,425 globals

## Where to Find Things (`src/game/`)

| Subsystem | Files | What It Controls | Example Entry Points |
|---|---:|---|---|
| [`ai/`](../src/game/ai/) | 9 | Enemy/NPC behavior states, pathing, and encounter drops | `ai_helper_1`, `wakeSetupRipple`, `ai_helper_2` |
| [`audio/`](../src/game/audio/) | 12 | Sound banks, SPU2 channels, voice streams, and music playback | `amCalcSfxStereo`, `amSndPlayXYZ`, `amSndSetVolXYZ` |
| [`boot/`](../src/game/boot/) | 5 | Main loop, GS/VIF1 DMA setup, display buffers, and scene submission | `boot`, `bootCheckStack`, `scMain` |
| [`camera/`](../src/game/camera/) | 12 | Camera projection, target tracking, and viewport math | `camlightInit`, `camlightFlush`, `camlightAdd` |
| [`core/`](../src/game/core/) | 6 | Core engine tasks, draw slots, overlays, and mesh submission | `mainLoadGlobalFlags`, `mainSaveGlobalFlags`, `mainPauseDisable` |
| [`hud/`](../src/game/hud/) | 11 | Hud subsystem routines and state | `hud_helper_34`, `hud_helper_35`, `cpuXYPrintf` |
| [`level/`](../src/game/level/) | 14 | Level subsystem routines and state | `level_helper_17`, `dAngle`, `level_helper_18` |
| [`math/`](../src/game/math/) | 2 | Vector, matrix, interpolation, and VU0 math helpers | `mathMtxXFMF`, `mathMtxFastXFMF`, `mathMtxCatF` |
| [`memory/`](../src/game/memory/) | 8 | Memory subsystem routines and state | `packSaveCharacter`, `packLoadGameEprom`, `packSaveGameEprom` |
| [`menu/`](../src/game/menu/) | 19 | Pause menus, inventory UI, status screens, and dialog panels | `frontFreeMode`, `frontInitMode`, `frontSetMode` |
| [`modules/`](../src/game/modules/) | 252 | Modules subsystem routines and state | `RecceNodeMover`, `squadstidyeventlist_step_1`, `squadstidyeventlist_step_2` |
| [`objects/`](../src/game/objects/) | 37 | Objects subsystem routines and state | `objPrintShardCluster`, `objPrintSeveredLimb`, `objDrawSimpleObject` |
| [`player/`](../src/game/player/) | 25 | Player state machine, actions, and movement physics | `waterbubbleControl`, `invisibilityInit`, `invisibilityControl` |
| [`render/`](../src/game/render/) | 22 | Scene rendering, particle emitters, lighting, and draw queues | `shadowInitBuffers`, `shadowFreeBuffers`, `shadowChangeBuffer` |
| [`runlink/`](../src/game/runlink/) | 3 | Runlink subsystem routines and state | `runlinkDownloadCode`, `runlinkEnsureJumpIsValid`, `runlinkIsModuleLoaded` |
| [`save/`](../src/game/save/) | 3 | Save state serialization and memory card integration | `flashROMInit`, `hitGetModCompareMask`, `hitGetInelasticVelocity` |
| [`weapons/`](../src/game/weapons/) | 3 | Weapons subsystem routines and state | `muzzleFlashInit`, `explosionStart`, `explosionInit` |

## Repository Layout Explained

- **`src/game/`** — The readable C99 game code, organized by subsystem folder. Every file is standard C99 with named functions, structs, and fields.
- **`include/`** — Header files (`*.h`) defining recovered game structs, constants, and function prototypes, mirroring `src/game/`.
- **`config/symbol_addrs.txt`** — Master address-to-name map (`Symbol = 0xADDR;`) for every function and global variable. Ideal for importing into Ghidra or Binary Ninja.
- **`bridge/`** — Auto-generated ABI glue (`semantic_bridge.c` / `.h`) that connects these C99 functions to a local static recompiler. You do **not** need to read or edit these files to understand the game.
- **`docs/`** — Progress telemetry (`progress/`), hardware/memory documentation, and this guide.

## Browsing & Local Syntax Check

- **Search a function or global address:** look up any name in `config/symbol_addrs.txt` (or `config/functions_catalog.json`).
- **Compile-check any C file locally** (requires Clang):

```sh
clang -std=gnu99 -fsyntax-only -Wall -Wextra -Werror -Iinclude -Isrc/game src/game/<subsystem>/<file>.c
```

