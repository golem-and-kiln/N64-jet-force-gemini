<div align="center">
  <h1>Jet Force Gemini (N64)</h1>
  <h3>Kiln Decomp &amp; Golem PC Port</h3>
  <p>
    <img src="Kiln%20Decomp/docs/progress/badge-progress.svg" alt="Progress Status" />
    <img src="Kiln%20Decomp/docs/progress/badge-named.svg" alt="Named Symbols" />
    <img src="Kiln%20Decomp/docs/progress/badge-structs.svg" alt="Structs" />
  </p>
  <p>Vibe coded by <a href="https://github.com/sheeshfr"><b>SheeshFr</b></a></p>
  <p><a href="https://github.com/Golem-and-Kiln/golem"><b>Play it via Golem NOW!</b></a></p>
</div>

---

**`jfg64`** splits the clean vanilla decompilation and the native PC port / mods into two unmistakable top-level folders for **Jet Force Gemini** (N64):

| Folder | Purpose |
|---|---|
| **[`Kiln Decomp/`](Kiln%20Decomp/)** | Clean-room vanilla semantic C99 decompilation (`src/`, `include/`, `config/`, `docs/`, `bridge/`) &mdash; kept strictly separate from PC port changes and mods so researchers can inspect or appraise the vanilla decomp directly. |
| **[`Golem PC Port/`](Golem%20PC%20Port/)** | Native PC port source, HAL, patches, CMake build configuration, and siloed `mods/` built with **Kiln** for **Golem**. |

Clean-room semantic C99 decompilation, recovered type definitions, symbol maps, and hardware documentation live under **`Kiln Decomp/`**, while the native PC port source and mods live under **`Golem PC Port/`**.

> **Start Here:** New to the decompilation? Read the **[Explorer's Guide (`Kiln Decomp/docs/GUIDE.md`)](Kiln%20Decomp/docs/GUIDE.md)** to jump straight to gameplay, combat, menu, audio, or save code.

## Kiln Decomp Progress

- **C99 Source Units:** `443` clean files (`148,786` lines, `0` lint findings)
- **Functions & Symbols:** `2,663` semantic C99 functions / `2,923` named symbols
- **Recovered Types:** `3,212` structs / `24,823` named fields / `5,425` named globals

## Subsystem Map (`Kiln Decomp/src/game/`)

| Folder | Files | Purpose |
|---|---:|---|
| [`Kiln Decomp/src/game/ai/`](Kiln%20Decomp/src/game/ai/) | 9 | Enemy/NPC behavior states, pathing, and encounter drops |
| [`Kiln Decomp/src/game/audio/`](Kiln%20Decomp/src/game/audio/) | 12 | Sound banks, audio mixer channels, voice streams, and music playback |
| [`Kiln Decomp/src/game/boot/`](Kiln%20Decomp/src/game/boot/) | 5 | Main loop, display setup, DMA, and scene submission |
| [`Kiln Decomp/src/game/camera/`](Kiln%20Decomp/src/game/camera/) | 12 | Camera projection, target tracking, and viewport math |
| [`Kiln Decomp/src/game/core/`](Kiln%20Decomp/src/game/core/) | 6 | Core engine tasks, draw slots, overlays, and mesh submission |
| [`Kiln Decomp/src/game/hud/`](Kiln%20Decomp/src/game/hud/) | 11 | Hud subsystem routines and state |
| [`Kiln Decomp/src/game/level/`](Kiln%20Decomp/src/game/level/) | 14 | Level loading, streaming, and stage state |
| [`Kiln Decomp/src/game/math/`](Kiln%20Decomp/src/game/math/) | 2 | Vector, matrix, interpolation, and math helpers |
| [`Kiln Decomp/src/game/memory/`](Kiln%20Decomp/src/game/memory/) | 8 | Memory subsystem routines and state |
| [`Kiln Decomp/src/game/menu/`](Kiln%20Decomp/src/game/menu/) | 19 | Pause menus, inventory UI, status screens, and dialog panels |
| [`Kiln Decomp/src/game/modules/`](Kiln%20Decomp/src/game/modules/) | 252 | Modules subsystem routines and state |
| [`Kiln Decomp/src/game/objects/`](Kiln%20Decomp/src/game/objects/) | 37 | Objects subsystem routines and state |
| [`Kiln Decomp/src/game/player/`](Kiln%20Decomp/src/game/player/) | 25 | Player state machine, actions, and movement physics |
| [`Kiln Decomp/src/game/render/`](Kiln%20Decomp/src/game/render/) | 22 | Scene rendering, particle emitters, lighting, and draw queues |
| [`Kiln Decomp/src/game/runlink/`](Kiln%20Decomp/src/game/runlink/) | 3 | Runlink subsystem routines and state |
| [`Kiln Decomp/src/game/save/`](Kiln%20Decomp/src/game/save/) | 3 | Save state serialization and memory card integration |
| [`Kiln Decomp/src/game/weapons/`](Kiln%20Decomp/src/game/weapons/) | 3 | Weapons subsystem routines and state |

## Golem PC Port Contents (`Golem PC Port/`)

Native Windows x64 PC port source (port/, game/, patches/, CMakeLists.txt).

## Legal & Clean-Room Notice

This repository contains **no copyrighted game assets, retail ROMs/ISOs, retail binaries, raw disassembly, static recompilation output, or console SDK files**. Supply your own lawfully dumped copy locally to build or play.
