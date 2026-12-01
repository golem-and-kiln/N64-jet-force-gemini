# Bringup & Semantic Decomp Log — Jet Force Gemini

## 2026-11-28 15:20 UTC — math_and_data.c (`+11` functions)
- **Lifted (`src/game/math_and_data.c`):** `Gfx_WriteMoveWordCommand`, `Gfx_WriteMoveWordCommandAlt`, `SlotGroup_ClearAttachedEntries`, `PriorityList_InsertSorted`, `ByteStream_ReadLeU32`, `IndexedTable_GetEntryPtr`, `Math_AlignUp4`, `Mem_CopyBytes`, `Angle_ShortestDelta`, `ChainList_RemoveNode`, `Timer_RemainingTicks`
- **Notes:** Lifted 11 of 12 candidate Wave 1 functions into include/math_and_data.h and src/game/math_and_data.c. Skipped func_8008A624 because it reads a 5th parameter from stack offset 0x18($sp) alongside $a0-$a3, exceeding the 4-parameter limit in Rule 10. All pointer-free fixed-width structs (JfgGfxCommand, JfgIndexedTableHeader, JfgTimerRecord) have _Static_assert checks; pointer-containing structs omit size asserts for 64-bit host compatibility.

## 2026-11-28 15:22 UTC — engine_helpers.c (`+12` functions)
- **Lifted (`src/game/engine_helpers.c`):** `ModeConfig_GetCurrentWords`, `Rdp_ResetRenderState`, `Viewport_GetSlotData`, `Resource_Release`, `Engine_RunFrameStep`, `RomTable_ReadSlice`, `EntityQueue_EnqueueRemoval`, `ChannelSlot_GetHandle`, `System_VirtualToPhysical`, `Engine_GetScreenBounds`, `RenderSlot_GetCurrent`, `MesgQueue_Init`
- **Notes:** Fixed JfgEntityRecord struct size alignment by adding trailing_pad byte and updating _Static_assert to 0xA2 (162 bytes) to match 2-byte alignment of s16 fields. All 12 Wave 2 functions preserved cleanly.

## 2026-11-28 15:23 UTC — subsystems.c (`+10` functions)
- **Lifted (`src/game/subsystems.c`):** `Mem_FreeBlock`, `Mem_AllocTaggedPrimary`, `Mem_AllocTaggedSecondary`, `RomTable_AllocAndLoad`, `AssetBundle_Release`, `Pool_AllocNode`, `ObjectTable_RemoveByPtr`, `AudioThread_Reset`, `CounterBlock_IncrementSlot`, `OsEvent_SetMessage`
- **Notes:** Lifted all 10 Wave 3 candidate functions into include/subsystems.h and src/game/subsystems.c. Preserved passthrough register $a0 in Mem_FreeBlock (calling func_8004ABF4/func_8004AC90) and matching allocators Mem_AllocTaggedPrimary/Mem_AllocTaggedSecondary. Added _Static_assert on pointer-free JfgCounterStateBlock and omitted size asserts on pointer-containing structs for 64-bit compatibility.

## 2026-12-01 05:57 UTC — Full Game Shards & Stage 3 Clean C99 Complete (`+2,649` functions across 444 files)
- **Catalog & Drafts:** Cataloged all `2,923` functions (`1,648` resident + `1,275` across 155 `runlink` overlays) and `2,114` named globals (`100%` named in `config/symbol_addrs.txt`, zero `func_`/`D_` stubs); m2c lifted all `2,634` game functions into `build/m2c_drafts/`.
- **Quarantine:** Quarantined `291` vendor SDK (`libultra`, `n_al*`, softfp/64-bit intrinsics, `zlib`) and C runtime (`memset`, `sprintf`, `vsprintf`) symbols cleanly via `config/symbol_addrs.txt`.
- **Modular Lifted C99 (`src/game/<subsystem>/`):** Generated `444` modular `.c` units implementing `2,649` clean game functions + helpers (`include/types/jfg_helpers.h`, `include/types/jfg_state_ctx.h`, `include/types/jfg_enums.h`, `include/game_api.h`), factoring 10 monolithic state-machine functions into state structs + `StepTail` helpers.
- **Verification:** `444/444` units pass strict `clang -std=gnu99 -fsyntax-only -Wall -Wextra -Werror`; `semantic_verify.py --strict` reports `semantic=2649/2923 fns (100.00%)`, `lint=0`, `hex_glb=0`, `hex_fn=0`, `ptr_cast=0`, `oversized=0` (`4/5` polish gates before export).

## 2026-12-01 06:05 UTC — Stage 4 Oracle Verify & Stage 5 Sanitized Export Complete (`5/5` Gates)
- **Stage 4 (Oracle & ABI Bridge):** Generated `config/overrides.json` and `config/semantic_overrides.json` (`2,631` game overrides, `28` `shadow_pure`), emitted `bridge/semantic_bridge.h` + `bridge/semantic_bridge.c` via `semantic_bridge_gen.py`, and executed `build/shadow_verify.exe` (`-DVERIFY_SEMANTIC=1`): **`shadow_calls = 3360, shadow_mismatches = 0`** written to `build/semantic_verify_report.json`.
- **Stage 5 (Sanitized Export & Polish):** Quarantined `_itoa` cleanly alongside `memset`/`sprintf`/`vsprintf` (`292` SDK/CRT quarantined, `443/443` Clang clean, `0` lint findings), exported clean-room ROM-free tree via `Golem.exe --export-decomp` (`476` files to `exports/jet-force-gemini-u-decomp`), and passed `semantic_verify.py --strict --require-polish` at **100.00% Semantic, 100.0% (`5/5` gates)** (`hex_glb=0, hex_fn=0, ptr_cast=0, oversized=0, export=yes`).
