<div align="center">
  <h1>Jet Force Gemini (N64)</h1>
  <h3>Kiln Decomp &amp; Golem PC Port</h3>
  <p>
    <img src=".github/badges/badge-decomp.svg" alt="Decomp Status" />
    <img src=".github/badges/badge-pc-port.svg" alt="PC Port Status" />
    <br />
    <img src=".github/badges/badge-playable.svg" alt="Playable" />
    <img src=".github/badges/badge-finished.svg" alt="Finished" />
  </p>
  <p>Vibe coded by <a href="https://github.com/sheeshfr"><b>SheeshFr</b></a></p>
  <p><a href="https://github.com/Golem-and-Kiln/golem"><img src="https://raw.githubusercontent.com/Golem-and-Kiln/golem/main/src/Assets/golem-logo.png" alt="Golem Logo" width="80" /></a></p>
  <p><a href="https://github.com/Golem-and-Kiln/golem"><b>Play it via Golem NOW!</b></a></p>
</div>

> [!IMPORTANT]
> **Not a Vanilla Recomp:** This is a **heavily modded PC port** built to the personal standards of [SheeshFr](https://github.com/sheeshfr), the author of all these projects. **Do not come looking for a vanilla experience.** If this game doesn't have a vanilla recomp yet and you want one, I am not going to make a vanilla PC port for you — use **[Kiln](https://github.com/Golem-and-Kiln/kiln)** to make it yourself.

---

> **Start Here:** New to the decompilation? Read the **[Explorer's Guide (`kiln_decomp/docs/GUIDE.md`)](kiln_decomp/docs/GUIDE.md)** to jump straight to gameplay, combat, menu, audio, or save code.

## Kiln Decomp Progress

- 443 files totaling 148,786 lines of code
- 2,663 functions with 2,923 symbols named
- 3,212 structs, 24,823 fields, 5,425 globals

| Folder | Files | Purpose |
|---|---:|---|
| [`kiln_decomp/src/game/ai/`](kiln_decomp/src/game/ai/) | 9 | Enemy/NPC behavior states, pathing, and encounter drops |
| [`kiln_decomp/src/game/audio/`](kiln_decomp/src/game/audio/) | 12 | Sound banks, audio mixer channels, voice streams, and music playback |
| [`kiln_decomp/src/game/boot/`](kiln_decomp/src/game/boot/) | 5 | Main loop, display setup, DMA, and scene submission |
| [`kiln_decomp/src/game/camera/`](kiln_decomp/src/game/camera/) | 12 | Camera projection, target tracking, and viewport math |
| [`kiln_decomp/src/game/core/`](kiln_decomp/src/game/core/) | 6 | Core engine tasks, draw slots, overlays, and mesh submission |
| [`kiln_decomp/src/game/hud/`](kiln_decomp/src/game/hud/) | 11 | Hud subsystem routines and state |
| [`kiln_decomp/src/game/level/`](kiln_decomp/src/game/level/) | 14 | Level loading, streaming, and stage state |
| [`kiln_decomp/src/game/math/`](kiln_decomp/src/game/math/) | 2 | Vector, matrix, interpolation, and math helpers |
| [`kiln_decomp/src/game/memory/`](kiln_decomp/src/game/memory/) | 8 | Memory subsystem routines and state |
| [`kiln_decomp/src/game/menu/`](kiln_decomp/src/game/menu/) | 19 | Pause menus, inventory UI, status screens, and dialog panels |
| [`kiln_decomp/src/game/modules/`](kiln_decomp/src/game/modules/) | 252 | Modules subsystem routines and state |
| [`kiln_decomp/src/game/objects/`](kiln_decomp/src/game/objects/) | 37 | Objects subsystem routines and state |
| [`kiln_decomp/src/game/player/`](kiln_decomp/src/game/player/) | 25 | Player state machine, actions, and movement physics |
| [`kiln_decomp/src/game/render/`](kiln_decomp/src/game/render/) | 22 | Scene rendering, particle emitters, lighting, and draw queues |
| [`kiln_decomp/src/game/runlink/`](kiln_decomp/src/game/runlink/) | 3 | Runlink subsystem routines and state |
| [`kiln_decomp/src/game/save/`](kiln_decomp/src/game/save/) | 3 | Save state serialization and memory card integration |
| [`kiln_decomp/src/game/weapons/`](kiln_decomp/src/game/weapons/) | 3 | Weapons subsystem routines and state |

## Legal & Clean-Room Notice

This repository contains **no copyrighted game assets, retail ROMs/ISOs, retail binaries, raw disassembly, static recompilation output, or console SDK files**. Supply your own lawfully dumped copy locally to build or play.
