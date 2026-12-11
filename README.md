<div align="center">
  <h1>Jet Force Gemini (N64) — Golem Project</h1>
  <p>
    <img src="docs/progress/badge-progress.svg" alt="Progress Status" />
    <img src="docs/progress/badge-named.svg" alt="Named Symbols" />
    <img src="docs/progress/badge-structs.svg" alt="Structs" />
  </p>
  <p>Vibe coded by <a href="https://github.com/sheeshfr"><b>SheeshFr</b></a></p>
</div>

---

**`jfg64-golem`** is the Golem repository for **Jet Force Gemini** (NTSC-U) — housing its clean-room semantic C99 decompilation, recovered type definitions, symbol maps, hardware docs, PC port builds, and mods for **Golem Play**.

> **Start Here:** New to this codebase? Read the plain-English **[Explorer's Guide (`docs/GUIDE.md`)](docs/GUIDE.md)** to jump straight to gameplay, combat, menu, audio, or save code.

## Current Progress

- **C99 Source Units:** `443` clean files (`148,786` lines, `0` lint findings)
- **Functions & Symbols:** `2,663` semantic C99 functions / `2,923` named symbols
- **Recovered Types:** `3,213` structs / `25,101` named fields / `5,425` named globals

## Subsystem Map (`src/game/`)

| Folder | Files | Purpose |
|---|---:|---|
| [`src/game/ai/`](src/game/ai/) | 9 | Enemy/NPC behavior states, pathing, and encounter drops |
| [`src/game/audio/`](src/game/audio/) | 12 | Sound banks, N64 audio/AL channels, voice streams, and music playback |
| [`src/game/boot/`](src/game/boot/) | 5 | Main loop, RDP/RSP/VI DMA setup, display buffers, and scene submission |
| [`src/game/camera/`](src/game/camera/) | 12 | Camera projection, target tracking, and viewport math |
| [`src/game/core/`](src/game/core/) | 6 | Core engine tasks, draw slots, overlays, and mesh submission |
| [`src/game/hud/`](src/game/hud/) | 11 | HUD, on-screen text, and instrument overlays |
| [`src/game/level/`](src/game/level/) | 14 | Level subsystem routines and state |
| [`src/game/math/`](src/game/math/) | 2 | Vector, matrix, interpolation, and N64 math helpers |
| [`src/game/memory/`](src/game/memory/) | 8 | Memory subsystem routines and state |
| [`src/game/menu/`](src/game/menu/) | 19 | Pause menus, inventory UI, status screens, and dialog panels |
| [`src/game/modules/`](src/game/modules/) | 252 | Dynamically loaded Runlink gameplay, boss, menu, AI, and object overlays |
| [`src/game/objects/`](src/game/objects/) | 37 | Objects subsystem routines and state |
| [`src/game/player/`](src/game/player/) | 25 | Player state machine, actions, and movement physics |
| [`src/game/render/`](src/game/render/) | 22 | Scene rendering, particle emitters, lighting, and draw queues |
| [`src/game/runlink/`](src/game/runlink/) | 3 | Dynamic Runlink overlay loader and jump relocation |
| [`src/game/save/`](src/game/save/) | 3 | Save state serialization and FlashROM / EEPROM integration |
| [`src/game/weapons/`](src/game/weapons/) | 3 | Weapons subsystem routines and state |

## Repository Structure

- `src/game/` — Clean-room semantic C99 source units organized by subsystem
- `include/` — Game, engine, and subsystem header files
- `config/` — Symbol tables (`symbol_addrs.txt`), function catalogs, and override manifests
- `docs/` — Explorer's Guide (`GUIDE.md`), architecture notes, hardware atlases, and progress badges
- `bridge/` — Auto-generated ABI glue connecting C99 units to a local recompiler (no manual editing needed)

## PC Port & Golem Play Releases

Compiled Windows/Linux PC port builds and mods for **Jet Force Gemini** will be published via this repository's GitHub Releases for automatic installation and updates in **Golem Play** (paired with your own legally dumped NTSC-U `.z64` ROM).

## Legal & Clean-Room Notice

This is an unofficial clean-room project and is not affiliated with or endorsed by the original publisher or rights holders.

This repository contains **no copyrighted game assets, retail binaries, raw disassembly, static recompilation output, or console SDK files**.

To verify or build locally, supply your own legally dumped copy of **Jet Force Gemini (U) [!]** (`jet_force_gemini.z64`):

- **Size:** `33,554,432` bytes
- **SHA-1:** `493ced9008dbe932d6e91179b68e8630cf23a023`
- **SHA-256:** `159dde164c475976a3e527fbb20978431d4765f2c63019b3530c3aa8772595aa`
