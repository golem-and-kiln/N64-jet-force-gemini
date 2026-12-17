# Jet Force Gemini (U) [!] — Native Windows PC Port

Standalone clean-room static recompilation PC port of **Jet Force Gemini (U) [!]** built on N64Recomp, N64ModernRuntime (`librecomp` + `ultramodern`), recompiled `n_aspmain` audio RSP, and RT64 (Vulkan / Direct3D 12) with a port-local `F3DJFG` GBI extension.

## Retail Media Requirement
No retail ROM bytes are bundled in this repository. On launch, the port reads the external retail ROM read-only in memory (`userdata/settings.json` -> `rom_path`, default `<path/to/Jet Force Gemini (U) [!].v64>`). You can also override the path with `--rom <path>` or via the **ROM Path** tab (`F1`).

## Hotkeys & Controls
- **F1**: Open / Close ImGui Settings Overlay (Controls, Video, Audio, Saves & Debug, ROM Path)
- **F5 / F9**: Quick Save / Quick Load (`userdata/savestates/quick_save.jfg`, including active `runlink` overlays)
- **F8**: Toggle Fast-Forward
- **F11**: Toggle Fullscreen / Windowed
- **F12**: Open Bug Report Packager (`userdata/reports/*.zip` with screenshot, last 20s IMA-ADPCM WAV audio, `note.txt`, `system.txt`, `state.json`, `settings.json`)
- **Controller Profiles**: `Retro N64` (with `Swap Z and L` and `Swap Left Stick and D-Pad`), `Modern Twin Stick`, `Mouse & Keyboard`, and `Custom`.

## Building
```powershell
cmake --preset windows-clang-release
cmake --build --preset windows-clang-release
```

Outputs `out/JfgPort.exe` + `out/SDL2.dll`, plus `build/test_controls.exe`.
