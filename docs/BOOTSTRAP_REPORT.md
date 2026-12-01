# N64 Semantic Bootstrap — Jet Force Gemini (`NJFE`)

- **ROM (Read-Only):** `Jet Force Gemini (U) [!].v64` (32.0 MiB, `v64 (byte-swapped)`, `.z64` SHA-1 `493ced9008dbe932d6e91179b68e8630cf23a023`)
- **CIC / Entry:** `CIC-6105 / 7105` | `0x80000400`
- **Source Compiler Fingerprint:** `IDO` (semantic host build uses `clang -std=gnu99`)
- **Code Span:** `~1404 KB` `.text` across `8` regions (`3153` `jr $ra`, `2011` non-leaf prologs)
- **Markers:** none

## Semantic-Only Workflow
1. Generate the untouched `N64Recomp` + `RT64` oracle inside `recomp/`.
2. Quarantine `libultra` / RSP microcodes / decompression first in `config/symbol_addrs.txt`.
3. Lift studio C99 into `decomp/src/game/` via `splat64` + `m2c` + Ghidra 12.2 (`MIPS:BE:32:default`).
4. Register lifted functions in `config/overrides.json` and run `python tools/decomp_tools.py bridge`.
5. Run `python tools/decomp_tools.py verify --observer` after each milestone.
