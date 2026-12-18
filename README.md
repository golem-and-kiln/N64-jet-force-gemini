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

---

> [!IMPORTANT]
> **Not a Vanilla Recomp:** This is a **heavily modded PC port** built to the personal standards of [SheeshFr](https://github.com/sheeshfr), the author of all these projects. **Do not come looking for a vanilla experience.** If this game doesn't have a vanilla recomp yet and you want one, I am not going to make a vanilla PC port for you — use **[Kiln](https://github.com/Golem-and-Kiln/kiln)** to make it yourself.

> **Start Here:** New to the decompilation? Read the **[Explorer's Guide (`Kiln Decomp/docs/GUIDE.md`)](Kiln%20Decomp/docs/GUIDE.md)** to jump straight to gameplay, combat, menu, audio, or save code.

## Kiln Decomp Progress

- 443 files totaling 148,786 lines of code
- 2,663 functions with 2,923 symbols named
- 3,212 structs, 24,823 fields, 5,425 globals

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

## Legal & Clean-Room Notice

This repository contains **no copyrighted game assets, retail ROMs/ISOs, retail binaries, raw disassembly, static recompilation output, or console SDK files**. Supply your own lawfully dumped copy locally to build or play.
