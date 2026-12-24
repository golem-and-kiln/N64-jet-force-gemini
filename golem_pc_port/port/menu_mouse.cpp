#include "port/menu_mouse.h"
#include "port/controls.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <deque>
#include <mutex>
#include <vector>

extern "C" uint32_t jfg_overlays_find_ram_by_rom(uint32_t rom_addr);

namespace {

constexpr uint32_t kRdramStart = 0x80000000u;
constexpr uint32_t kRdramSize  = 0x00800000u; /* 8 MB Expansion Pak */

/* Verified .main RDRAM symbols */
constexpr uint32_t kAddrStartscreenOption = 0x800A5060u; /* u8 */
constexpr uint32_t kAddrFrontActive       = 0x800A51A0u; /* u8 gEngineDataVar_338 */
constexpr uint32_t kAddrFrontMode         = 0x800A51B0u; /* u8 gEngineDataVar_342 (16 = ingame HUD) */
constexpr uint32_t kAddrNumberOfJoypads   = 0x800FB10Cu; /* s32 */
constexpr uint32_t kAddrPauseMode         = 0x800FD7BDu; /* s8 gEngineStateVar_267 */
constexpr uint32_t kAddrScreenModeBits    = 0x800FF384u; /* u8 gEngineStateVar_426 */

/* Verified frontend modes (gEngineDataVar_342) */
constexpr uint8_t kFrontModeNone        = 0u;
constexpr uint8_t kFrontModeRareIntro   = 2u;
constexpr uint8_t kFrontModeStartScreen = 3u;
constexpr uint8_t kFrontModeOptions     = 4u;
constexpr uint8_t kFrontModeCharSelect  = 5u;
constexpr uint8_t kFrontModeMultiMode   = 6u;
constexpr uint8_t kFrontModeMultiStats  = 8u;
constexpr uint8_t kFrontModeIngameHud   = 16u;
constexpr uint8_t kFrontModeCredits     = 17u;
constexpr uint8_t kFrontModeFileSelect  = 24u;

/* Verified ROM addresses for menu/pause runlink modules */
constexpr uint32_t kRomMod018PausePodium  = 0x01F2F9D8u;
constexpr uint32_t kRomMod019PauseUpdate  = 0x01F39F30u;
constexpr uint32_t kRomMod037Options      = 0x01F562D0u;
constexpr uint32_t kRomMod042FileSelect   = 0x01F5F0C8u;
constexpr uint32_t kRomMod057RareIntro    = 0x01F77270u;
constexpr uint32_t kRomMod059Credits      = 0x01F79D50u;
constexpr uint32_t kRomMod062MultiMode    = 0x01F7FCE0u;
constexpr uint32_t kRomMod063StartScreen  = 0x01F84448u;

/* Overlay variable offsets verified against port_symbols.toml / symbol_addrs.txt */
constexpr uint32_t kOff063ItemsPtr        = 0x0D14u; /* data_8 (u32) */
constexpr uint32_t kOff063ItemsFallback   = 0x0E70u; /* data_11 (JfgStartMenuItem[3]) */
constexpr uint32_t kOff063MaxOpt          = 0x0EC0u; /* bss_1 (s32) */
constexpr uint32_t kOff063State           = 0x0ECCu; /* bss_3 (s32) */
constexpr uint32_t kOff063DrawMode        = 0x0ED0u; /* bss_4 (s32) */

constexpr uint32_t kOff037Mode            = 0x1F34u; /* data_12 (s32) */
constexpr uint32_t kOff037QuitConfirmYes  = 0x2020u; /* bss_5 (s32) */
constexpr uint32_t kOff037SaveConfirmNo   = 0x2024u; /* bss_6 (s32) */
constexpr uint32_t kOff037SelectedOpt     = 0x2030u; /* bss_10 (s32) */
constexpr uint32_t kOff037Disabled        = 0x2038u; /* bss_12 (s32) */
constexpr uint32_t kOff037ControlRow      = 0x2040u; /* bss_14 (s32) */
constexpr uint32_t kOff037CheatRow        = 0x2044u; /* bss_15 (s32) */
constexpr uint32_t kOff037Exiting         = 0x2050u; /* bss_18 (f32) */

constexpr uint32_t kOff042SelectedKey     = 0x2CB8u; /* data_5 (s32) */
constexpr uint32_t kOff042NameBuf         = 0x2F40u; /* bss_4 (char[17]) */
constexpr uint32_t kOff042OptionIdx       = 0x2F5Fu; /* bss_8 (s8) */
constexpr uint32_t kOff042MenuState       = 0x2FA0u; /* bss_15 (u8) */
constexpr uint32_t kOff042ConfirmYes      = 0x2FA2u; /* bss_17 (s8) */
constexpr uint32_t kOff042Icons           = 0x4F00u; /* bss_53 (JfgKbIconEntry[6]) */

constexpr uint32_t kOff057FmvPtr          = 0x09B4u; /* data_6 (JfgFmvState *) */
constexpr uint32_t kOff057State           = 0x09B8u; /* data_7 (s32) */
constexpr uint32_t kOff057Screen0Alpha    = 0x09BCu; /* data_8 (s32) */
constexpr uint32_t kOff057CopyrightAlpha  = 0x09C0u; /* data_9 (s32) */
constexpr uint32_t kOff057DolbyAlpha      = 0x09C4u; /* data_10 (s32) */
constexpr uint32_t kOff057PakAlpha        = 0x09C8u; /* data_11 (s32) */
constexpr uint32_t kOff057Screen1Alpha    = 0x09CCu; /* data_12 (s32) */
constexpr uint32_t kOff057FmvAlpha        = 0x09D0u; /* data_13 (s32) */
constexpr uint32_t kOff057HoldTimer       = 0x09D4u; /* data_14 (s32) */

constexpr uint32_t kOff019ActiveScreen    = 0x13F4u; /* bss_18 (s32) */
constexpr uint32_t kOff019MultiOpt        = 0x1408u; /* bss_23 (s32) */
constexpr uint32_t kOff019MultiDone       = 0x140Cu; /* bss_24 (s32) */
constexpr uint32_t kOff019MultiConfirm    = 0x1410u; /* bss_25 (s32) */

constexpr uint32_t kOff018Exiting         = 0x6680u; /* data_2 (s32) */
constexpr uint32_t kOff018CharSwitch      = 0x67B4u; /* data_14 (s8) */
constexpr uint32_t kOff018SelectedOpt     = 0x6D04u; /* bss_56 (s8) */
constexpr uint32_t kOff018TransitionOpt   = 0x6D05u; /* bss_57 (s8) */

constexpr uint32_t kOff062SelectedRow     = 0x29ACu; /* bss_3 (s32) */

struct MenuMouseState {
    float cur_mx = 640.0f;
    float cur_my = 360.0f;
    float last_hover_mx = -99999.0f;
    float last_hover_my = -99999.0f;
    int win_w = 1280;
    int win_h = 720;
    bool mouse_moved = false;
    bool lmb_held = false;
    bool rmb_held = false;
    int accept_polls = 0;
    int back_polls = 0;
    float click_mx = 640.0f;
    float click_my = 360.0f;
    int click_win_w = 1280;
    int click_win_h = 720;
    int wheel_accum = 0;
    int wheel_pulse_dir = 0;
    int wheel_pulse_polls = 0;
    std::deque<int> key_queue;
    int active_key_idx = -1;
    int key_hold_polls = 0;
    int key_gap_polls = 0;
    bool intro_skip_requested = false;
    uint16_t prev_raw_btns = 0u;
    int intro_skip_cooldown = 0;
};

struct FrameInputCtx {
    float nx;
    float ny;
    bool moved;
    bool lmb_held;
    bool do_accept;
    bool do_back;
    int wheel_step;
    int key_pulse_idx;
    uint16_t extra_btns;
    float out_sx;
    float out_sy;
};

std::mutex g_mm_mutex;
MenuMouseState g_mm;

inline bool is_valid_va(uint32_t va, uint32_t size) {
    if (va < kRdramStart) return false;
    const uint32_t off = va - kRdramStart;
    return off <= (kRdramSize - size);
}

inline uint8_t rdram_u8(const uint8_t *rdram, uint32_t va) {
    if (!rdram || !is_valid_va(va, 1u)) return 0u;
    return rdram[(va - kRdramStart) ^ 3u];
}

inline int8_t rdram_s8(const uint8_t *rdram, uint32_t va) {
    return static_cast<int8_t>(rdram_u8(rdram, va));
}

inline void rdram_w8(uint8_t *rdram, uint32_t va, uint8_t v) {
    if (!rdram || !is_valid_va(va, 1u)) return;
    rdram[(va - kRdramStart) ^ 3u] = v;
}

inline void rdram_ws8(uint8_t *rdram, uint32_t va, int8_t v) {
    rdram_w8(rdram, va, static_cast<uint8_t>(v));
}

inline int16_t rdram_s16(const uint8_t *rdram, uint32_t va) {
    if (!rdram || !is_valid_va(va, 2u)) return 0;
    const uint16_t u = (static_cast<uint16_t>(rdram_u8(rdram, va)) << 8) |
                       static_cast<uint16_t>(rdram_u8(rdram, va + 1u));
    return static_cast<int16_t>(u);
}

inline uint32_t rdram_u32(const uint8_t *rdram, uint32_t va) {
    if (!rdram || !is_valid_va(va, 4u) || (va & 3u) != 0u) return 0u;
    uint32_t val = 0u;
    std::memcpy(&val, rdram + (va - kRdramStart), sizeof(val));
    return val;
}

inline int32_t rdram_s32(const uint8_t *rdram, uint32_t va) {
    return static_cast<int32_t>(rdram_u32(rdram, va));
}

inline float rdram_f32(const uint8_t *rdram, uint32_t va) {
    if (!rdram || !is_valid_va(va, 4u) || (va & 3u) != 0u) return 0.0f;
    float val = 0.0f;
    std::memcpy(&val, rdram + (va - kRdramStart), sizeof(val));
    return val;
}

inline void rdram_w32(uint8_t *rdram, uint32_t va, uint32_t v) {
    if (!rdram || !is_valid_va(va, 4u) || (va & 3u) != 0u) return;
    std::memcpy(rdram + (va - kRdramStart), &v, sizeof(v));
}

inline void rdram_ws32(uint8_t *rdram, uint32_t va, int32_t v) {
    rdram_w32(rdram, va, static_cast<uint32_t>(v));
}

int hit_panel_2x4(float nx, float ny) {
    int col = -1;
    if (nx >= 70.5f && nx <= 113.0f) col = 0;
    else if (nx >= 206.5f && nx <= 249.5f) col = 1;
    if (col < 0) return -1;

    static constexpr float kRowBands[4][2] = {
        { 55.0f,  87.5f },
        { 88.5f, 121.0f },
        {122.0f, 155.5f },
        {156.5f, 191.0f },
    };
    for (int row = 0; row < 4; row++) {
        if (ny >= kRowBands[row][0] && ny <= kRowBands[row][1]) {
            return row * 2 + col;
        }
    }
    return -1;
}

void handle_start_screen(uint8_t *rdram, uint32_t ram063, FrameInputCtx &in) {
    const int32_t state = rdram_s32(rdram, ram063 + kOff063State);
    const int32_t draw_mode = rdram_s32(rdram, ram063 + kOff063DrawMode);
    if (state == 0 || state == 1) {
        if (in.do_accept) in.extra_btns |= (JFG_N64_START | JFG_N64_A);
        if (in.do_back)   in.extra_btns |= JFG_N64_B;
        return;
    }
    if (state != 2 || draw_mode != 1) {
        return;
    }

    uint32_t items_addr = rdram_u32(rdram, ram063 + kOff063ItemsPtr);
    if (!is_valid_va(items_addr, 36u)) {
        items_addr = ram063 + kOff063ItemsFallback;
    }
    const int32_t max_opt = std::clamp<int32_t>(rdram_s32(rdram, ram063 + kOff063MaxOpt), 0, 2);
    const int32_t num_pads = rdram_s32(rdram, kAddrNumberOfJoypads);

    int hovered = -1;
    for (int i = 0; i <= max_opt; i++) {
        if (i == 1 && num_pads < 2) continue;
        const float ix = static_cast<float>(rdram_s16(rdram, items_addr + static_cast<uint32_t>(i * 12) + 0u));
        const float iy = static_cast<float>(rdram_s16(rdram, items_addr + static_cast<uint32_t>(i * 12) + 2u));
        const float dx = std::fabs(in.nx - ix);
        const bool in_icon  = (dx <= 21.5f) && (in.ny >= (iy - 0.5f)) && (in.ny <= (iy + 44.0f));
        const bool in_label = (dx <= 25.5f) && (in.ny >  (iy + 44.0f)) && (in.ny <= (iy + 58.5f));
        if (in_icon || in_label) {
            hovered = i;
            break;
        }
    }

    if ((in.moved || in.do_accept) && hovered >= 0) {
        rdram_w8(rdram, kAddrStartscreenOption, static_cast<uint8_t>(hovered));
    }
    if (in.wheel_step != 0) {
        int cur = static_cast<int>(rdram_u8(rdram, kAddrStartscreenOption));
        const int dir = (in.wheel_step > 0) ? -1 : 1;
        for (int tries = 0; tries < 4; tries++) {
            cur += dir;
            if (cur < 0) cur = max_opt;
            if (cur > max_opt) cur = 0;
            if (cur != 1 || num_pads >= 2) break;
        }
        rdram_w8(rdram, kAddrStartscreenOption, static_cast<uint8_t>(cur));
    }
    if (in.do_accept && hovered >= 0) in.extra_btns |= JFG_N64_A;
    if (in.do_back) in.extra_btns |= JFG_N64_B;
}

void handle_options_page(uint8_t *rdram, uint32_t ram037, FrameInputCtx &in) {
    const int32_t disabled = rdram_s32(rdram, ram037 + kOff037Disabled);
    const float exiting = rdram_f32(rdram, ram037 + kOff037Exiting);
    if (disabled != 0 || exiting != 0.0f) {
        return;
    }

    const int32_t mode = rdram_s32(rdram, ram037 + kOff037Mode);
    if (mode == 8 /* HUB */) {
        const bool widescreen_flag = (rdram_u8(rdram, kAddrScreenModeBits) & 1u) != 0u;
        int hovered = hit_panel_2x4(in.nx, in.ny);
        if (widescreen_flag && hovered == 3) {
            hovered = -1;
        }
        if ((in.moved || in.do_accept) && hovered >= 0) {
            rdram_ws32(rdram, ram037 + kOff037SelectedOpt, hovered);
        }
        if (in.wheel_step != 0) {
            int cur = rdram_s32(rdram, ram037 + kOff037SelectedOpt);
            const int dir = (in.wheel_step > 0) ? -1 : 1;
            for (int t = 0; t < 8; t++) {
                cur = (cur + dir + 8) % 8;
                if (!widescreen_flag || cur != 3) break;
            }
            rdram_ws32(rdram, ram037 + kOff037SelectedOpt, cur);
        }
        if (in.do_accept && hovered >= 0) in.extra_btns |= JFG_N64_A;
        if (in.do_back) in.extra_btns |= JFG_N64_B;
    } else if (mode == 0 /* STEREO */ || mode == 3 /* 2P_SPLIT */ || mode == 6 /* SCREEN */) {
        if (in.do_accept && in.nx >= 92.0f && in.nx <= 228.0f && in.ny >= 96.0f && in.ny <= 156.0f) {
            in.out_sx = (in.nx < 152.0f) ? -1.0f : 1.0f;
        } else if (in.wheel_step != 0) {
            in.out_sx = (in.wheel_step > 0) ? 1.0f : -1.0f;
        }
        if (in.do_back) in.extra_btns |= JFG_N64_B;
    } else if (mode == 1 /* CONTROL */) {
        const int32_t max_rows = std::clamp<int32_t>(rdram_s32(rdram, kAddrNumberOfJoypads), 1, 4);
        int hovered = -1;
        if (in.nx >= 96.0f && in.nx <= 224.0f && in.ny >= 97.0f && in.ny < 97.0f + max_rows * 15.0f) {
            hovered = std::clamp(static_cast<int>((in.ny - 97.0f) / 15.0f), 0, max_rows - 1);
        }
        if ((in.moved || in.do_accept) && hovered >= 0) {
            rdram_ws32(rdram, ram037 + kOff037ControlRow, hovered);
        }
        if (in.do_accept && hovered >= 0) in.out_sx = 1.0f;
        if (in.wheel_step != 0) in.out_sy = (in.wheel_step > 0) ? 1.0f : -1.0f;
        if (in.do_back) in.extra_btns |= JFG_N64_B;
    } else if (mode == 2 /* BGM_VOL */ || mode == 4 /* SFX_VOL */) {
        if ((in.lmb_held || in.do_accept) && in.nx >= 94.0f && in.nx <= 226.0f && in.ny >= 102.0f && in.ny <= 144.0f) {
            if (in.nx < 156.0f) in.out_sx = -1.0f;
            else if (in.nx > 164.0f) in.out_sx = 1.0f;
        } else if (in.wheel_step != 0) {
            in.out_sx = (in.wheel_step > 0) ? 1.0f : -1.0f;
        }
        if (in.do_back) in.extra_btns |= JFG_N64_B;
    } else if (mode == 5 /* CHEATS */) {
        const bool in_box = (in.nx >= 100.0f && in.nx <= 220.0f && in.ny >= 84.0f && in.ny <= 162.0f);
        if ((in.moved || in.do_accept) && in_box) {
            const int row = std::clamp(static_cast<int>((in.ny - 84.0f) / 15.0f) + 1, 1, 6);
            rdram_ws32(rdram, ram037 + kOff037CheatRow, row);
        }
        if (in.do_accept && in_box) in.out_sx = 1.0f;
        if (in.do_back) in.extra_btns |= JFG_N64_B;
    } else if (mode == 7 /* QUIT_CONFIRM */ || mode == 9 /* SAVE_CONFIRM */) {
        int yes_no = -1;
        if (in.ny >= 120.0f && in.ny <= 142.0f) {
            if (in.nx >= 116.0f && in.nx <= 154.0f) yes_no = 1;
            else if (in.nx >= 166.0f && in.nx <= 204.0f) yes_no = 0;
        }
        if ((in.moved || in.do_accept) && yes_no >= 0) {
            if (mode == 7) rdram_ws32(rdram, ram037 + kOff037QuitConfirmYes, yes_no);
            else rdram_ws32(rdram, ram037 + kOff037SaveConfirmNo, yes_no ? 0 : 1);
        }
        if (in.do_accept && yes_no >= 0) in.extra_btns |= JFG_N64_A;
        if (in.do_back) in.extra_btns |= JFG_N64_B;
    }
}

void handle_file_select_kb(uint8_t *rdram, uint32_t ram042, FrameInputCtx &in) {
    const uint8_t menu_state = rdram_u8(rdram, ram042 + kOff042MenuState);
    if (menu_state == 0u /* SLOT_SELECT */ || menu_state == 5u /* COPY_DEST */) {
        static constexpr float kSlotCenters[6] = { 87.5f, 116.2f, 145.2f, 174.7f, 203.5f, 232.5f };
        int hovered = -1;
        if (in.ny >= 172.0f && in.ny <= 197.0f) {
            for (int i = 0; i < 6; i++) {
                if (std::fabs(in.nx - kSlotCenters[i]) <= 11.5f) {
                    if (rdram_s8(rdram, ram042 + kOff042Icons + static_cast<uint32_t>(i * 2) + 1u) != 0) {
                        hovered = i;
                    }
                    break;
                }
            }
        }
        if ((in.moved || in.do_accept) && hovered >= 0) {
            rdram_ws8(rdram, ram042 + kOff042OptionIdx, static_cast<int8_t>(hovered));
        }
        if (in.wheel_step != 0) {
            int cur = static_cast<int>(rdram_s8(rdram, ram042 + kOff042OptionIdx));
            const int dir = (in.wheel_step > 0) ? -1 : 1;
            for (int t = 0; t < 6; t++) {
                cur = (cur + dir + 6) % 6;
                if (rdram_s8(rdram, ram042 + kOff042Icons + static_cast<uint32_t>(cur * 2) + 1u) != 0) break;
            }
            rdram_ws8(rdram, ram042 + kOff042OptionIdx, static_cast<int8_t>(cur));
        }
        if (in.do_accept && hovered >= 0) in.extra_btns |= JFG_N64_A;
        if (in.do_back) in.extra_btns |= JFG_N64_B;
    } else if (menu_state == 4u /* ACTION_MENU */) {
        struct ActionSlot {
            int opt;
            float cx;
        };
        static constexpr ActionSlot kActionSlots[4] = {
            { 0 /* PLAY  */, 105.0f },
            { 3 /* COOP  */, 141.7f },
            { 1 /* COPY  */, 178.3f },
            { 2 /* ERASE */, 215.0f },
        };
        int hovered = -1;
        if (in.ny >= 172.0f && in.ny <= 197.0f) {
            for (const ActionSlot &slot : kActionSlots) {
                if (std::fabs(in.nx - slot.cx) <= 12.0f) {
                    const int8_t tex = rdram_s8(rdram, ram042 + kOff042Icons + static_cast<uint32_t>(slot.opt * 2));
                    const int8_t en  = rdram_s8(rdram, ram042 + kOff042Icons + static_cast<uint32_t>(slot.opt * 2) + 1u);
                    if (tex != -1 && en != 0) {
                        hovered = slot.opt;
                    }
                    break;
                }
            }
        }
        if ((in.moved || in.do_accept) && hovered >= 0) {
            rdram_ws8(rdram, ram042 + kOff042OptionIdx, static_cast<int8_t>(hovered));
        }
        if (in.do_accept && hovered >= 0) in.extra_btns |= JFG_N64_A;
        if (in.do_back) in.extra_btns |= JFG_N64_B;
    } else if (menu_state == 8u /* ERASE_CONF */) {
        int yes_no = -1;
        if ((in.nx >= 110.0f && in.nx <= 144.0f && in.ny >= 128.0f && in.ny <= 146.0f) ||
            (in.nx >= 93.0f  && in.nx <= 117.0f && in.ny >= 172.0f && in.ny <= 197.0f)) {
            yes_no = 1;
        } else if ((in.nx >= 166.0f && in.nx <= 226.0f && in.ny >= 128.0f && in.ny <= 146.0f) ||
                   (in.nx >= 203.0f && in.nx <= 227.0f && in.ny >= 172.0f && in.ny <= 197.0f)) {
            yes_no = 0;
        }
        if ((in.moved || in.do_accept) && yes_no >= 0) {
            rdram_ws8(rdram, ram042 + kOff042ConfirmYes, static_cast<int8_t>(yes_no));
        }
        if (in.do_accept && yes_no >= 0) in.extra_btns |= JFG_N64_A;
        if (in.do_back) in.extra_btns |= JFG_N64_B;
    } else if (menu_state == 1u /* ENTER_NAME */) {
        if (in.key_pulse_idx == -2) {
            in.extra_btns |= JFG_N64_B;
        } else if (in.key_pulse_idx >= 0 && in.key_pulse_idx <= 40) {
            rdram_ws32(rdram, ram042 + kOff042SelectedKey, in.key_pulse_idx);
            in.extra_btns |= JFG_N64_A;
        } else {
            int hovered = -1;
            if (in.nx >= 138.0f && in.nx <= 182.0f && in.ny >= 141.0f && in.ny <= 157.0f) {
                hovered = 40; /* END */
            } else {
                struct KbRowModel {
                    float ym;
                    float slope;
                    float hs;
                    float half_h;
                };
                static constexpr KbRowModel kRows[4] = {
                    {  91.5f, 11.5f, 87.5f, 6.5f },
                    { 104.5f, 13.5f, 90.5f, 6.7f },
                    { 118.5f, 15.5f, 93.5f, 7.0f },
                    { 133.5f, 17.5f, 96.5f, 7.5f },
                };
                float best_d2 = 1e9f;
                for (int r = 0; r < 4; r++) {
                    const KbRowModel &row = kRows[r];
                    const float u = (in.nx - (160.0f - row.hs)) / (2.0f * row.hs);
                    if (u < 0.0f || u > 1.0f) continue;
                    const int col = std::clamp(static_cast<int>(u * 10.0f), 0, 9);
                    const float tx = ((static_cast<float>(col) + 0.5f) / 10.0f) * 2.0f - 1.0f;
                    const float v = std::max(0.0f, std::fabs(tx) - 0.12f);
                    const float cx = 160.0f + tx * row.hs;
                    const float cy = row.ym + row.slope * v;
                    const float dx = in.nx - cx;
                    const float dy = in.ny - cy;
                    if (std::fabs(dx) <= (row.hs * 0.1f) && std::fabs(dy) <= row.half_h) {
                        const float d2 = dx * dx + dy * dy;
                        if (d2 < best_d2) {
                            best_d2 = d2;
                            hovered = r * 10 + col;
                        }
                    }
                }
            }
            if ((in.moved || in.do_accept) && hovered >= 0) {
                rdram_ws32(rdram, ram042 + kOff042SelectedKey, hovered);
            }
            if (in.do_accept && hovered >= 0) in.extra_btns |= JFG_N64_A;
            if (in.do_back) in.extra_btns |= JFG_N64_B;
        }
    } else if (in.do_back) {
        in.extra_btns |= JFG_N64_B;
    }
}

void handle_rare_intro(uint8_t *rdram, uint32_t ram057) {
    const int32_t state = rdram_s32(rdram, ram057 + kOff057State);
    if (state <= 0) {
        return;
    }
    if (state >= 1 && state <= 4) {
        /* Segment 1 (Copyright + Dolby + Pak) -> Segment 2 (Nintendo 64 logo) */
        rdram_ws32(rdram, ram057 + kOff057Screen0Alpha, 0);
        rdram_ws32(rdram, ram057 + kOff057CopyrightAlpha, 0);
        rdram_ws32(rdram, ram057 + kOff057DolbyAlpha, 0);
        rdram_ws32(rdram, ram057 + kOff057PakAlpha, 0);
        rdram_ws32(rdram, ram057 + kOff057HoldTimer, 0x78 /* JFG_RAREPAGE_HOLD_MEDIUM */);
        rdram_ws32(rdram, ram057 + kOff057State, 5 /* SCREEN1_LOGO */);
    } else if (state == 5) {
        /* Segment 2 (Nintendo 64 logo) -> Segment 3 (Rareware FMV) */
        rdram_ws32(rdram, ram057 + kOff057Screen1Alpha, 0);
        rdram_ws32(rdram, ram057 + kOff057FmvAlpha, 0);
        rdram_ws32(rdram, ram057 + kOff057State, 6 /* RARE_FMV */);
    } else if (state == 6) {
        /* Segment 3 (Rareware FMV) -> EXIT_HOLD (1 frame -> mainTitlePageInit) */
        rdram_ws32(rdram, ram057 + kOff057FmvAlpha, 0);
        const uint32_t fmv_va = rdram_u32(rdram, ram057 + kOff057FmvPtr);
        if (is_valid_va(fmv_va, 8u)) {
            rdram_ws32(rdram, fmv_va + 4u, 0x2500 /* JFG_RAREPAGE_FMV_END_FRAME */);
        }
        rdram_ws32(rdram, ram057 + kOff057State, 7 /* EXIT_HOLD */);
        rdram_ws32(rdram, ram057 + kOff057HoldTimer, 1);
    } else if (state == 7) {
        /* Post-FMV Hold -> Title Screen immediately */
        rdram_ws32(rdram, ram057 + kOff057HoldTimer, 1);
    }
}

void handle_multi_mode(uint8_t *rdram, uint32_t ram062, FrameInputCtx &in) {
    const int hovered = hit_panel_2x4(in.nx, in.ny);
    if ((in.moved || in.do_accept) && hovered >= 0) {
        rdram_ws32(rdram, ram062 + kOff062SelectedRow, hovered);
    }
    if (in.do_accept && hovered >= 0) in.extra_btns |= JFG_N64_A;
    if (in.do_back) in.extra_btns |= JFG_N64_B;
    if (in.wheel_step != 0) in.out_sy = (in.wheel_step > 0) ? 1.0f : -1.0f;
}

void handle_pause_menus(uint8_t *rdram, uint32_t ram019, FrameInputCtx &in) {
    const int32_t pause_screen = ram019 ? rdram_s32(rdram, ram019 + kOff019ActiveScreen) : 0;
    if (pause_screen == 6 /* OPTIONS */) {
        if (const uint32_t ram037 = jfg_overlays_find_ram_by_rom(kRomMod037Options)) {
            handle_options_page(rdram, ram037, in);
            return;
        }
    }
    if (pause_screen == 12 /* MULTI */ && ram019 != 0u) {
        if (rdram_s32(rdram, ram019 + kOff019MultiDone) == 0) {
            const int32_t confirm = rdram_s32(rdram, ram019 + kOff019MultiConfirm);
            int hovered = -1;
            if (confirm == 0) {
                if (in.ny >= 85.0f && in.ny <= 122.0f) hovered = 0;
                else if (in.ny >= 123.0f && in.ny <= 165.0f) hovered = 1;
            } else if (in.ny >= 120.0f && in.ny <= 165.0f) {
                hovered = (in.nx < 160.0f) ? 0 : 1;
            }
            if ((in.moved || in.do_accept) && hovered >= 0) {
                rdram_ws32(rdram, ram019 + kOff019MultiOpt, hovered);
            }
            if (in.do_accept && hovered >= 0) in.extra_btns |= JFG_N64_A;
            if (in.do_back) in.extra_btns |= JFG_N64_B;
        }
        return;
    }
    if (pause_screen == 1 /* MENU */) {
        if (const uint32_t ram018 = jfg_overlays_find_ram_by_rom(kRomMod018PausePodium)) {
            const int32_t exiting = rdram_s32(rdram, ram018 + kOff018Exiting);
            const int8_t transition_opt = rdram_s8(rdram, ram018 + kOff018TransitionOpt);
            const int8_t char_switch = rdram_s8(rdram, ram018 + kOff018CharSwitch);
            if (exiting != 0 || transition_opt != -1) return;
            if (char_switch == 0) {
                int hovered = -1;
                if (in.ny >= 38.0f && in.ny <= 162.0f) {
                    const int row = std::clamp(static_cast<int>((in.ny - 38.0f) / 41.33f), 0, 2);
                    int col = -1;
                    if (in.nx >= 58.0f && in.nx <= 124.0f) col = 0;
                    else if (in.nx >= 196.0f && in.nx <= 262.0f) col = 1;
                    if (col >= 0) {
                        hovered = row * 2 + col;
                    }
                } else if (in.ny > 162.0f && in.ny <= 204.0f && in.nx >= 118.0f && in.nx <= 202.0f) {
                    hovered = 6;
                }
                if ((in.moved || in.do_accept) && hovered >= 0) {
                    rdram_ws8(rdram, ram018 + kOff018SelectedOpt, static_cast<int8_t>(hovered));
                }
                if (in.do_accept && hovered >= 0) in.extra_btns |= JFG_N64_A;
                if (in.do_back) in.extra_btns |= JFG_N64_B;
                if (in.wheel_step != 0) in.out_sy = (in.wheel_step > 0) ? 1.0f : -1.0f;
            } else {
                if (in.do_accept) in.out_sx = (in.nx < 160.0f) ? -1.0f : 1.0f;
                if (in.do_back) in.extra_btns |= JFG_N64_B;
            }
            return;
        }
    }

    if (in.do_accept) in.extra_btns |= JFG_N64_A;
    if (in.do_back) in.extra_btns |= JFG_N64_B;
    if (in.wheel_step != 0) in.out_sy = (in.wheel_step > 0) ? 1.0f : -1.0f;
}

} // namespace

extern "C" {

void JfgMenuMouse_Init(void) {
    std::lock_guard<std::mutex> lock(g_mm_mutex);
    g_mm = MenuMouseState{};
}

void JfgMenuMouse_OnMotion(float mx, float my, int win_w, int win_h) {
    std::lock_guard<std::mutex> lock(g_mm_mutex);
    g_mm.cur_mx = mx;
    g_mm.cur_my = my;
    if (win_w > 0) g_mm.win_w = win_w;
    if (win_h > 0) g_mm.win_h = win_h;
    if (g_mm.last_hover_mx < -9000.0f ||
        std::fabs(mx - g_mm.last_hover_mx) >= 1.0f ||
        std::fabs(my - g_mm.last_hover_my) >= 1.0f) {
        g_mm.mouse_moved = true;
        g_mm.last_hover_mx = mx;
        g_mm.last_hover_my = my;
    }
}

void JfgMenuMouse_OnButton(int sdl_button, bool pressed, float mx, float my, int win_w, int win_h) {
    std::lock_guard<std::mutex> lock(g_mm_mutex);
    g_mm.cur_mx = mx;
    g_mm.cur_my = my;
    if (win_w > 0) g_mm.win_w = win_w;
    if (win_h > 0) g_mm.win_h = win_h;
    g_mm.mouse_moved = true;
    g_mm.last_hover_mx = mx;
    g_mm.last_hover_my = my;

    if (sdl_button == 1 /* SDL_BUTTON_LEFT */) {
        if (pressed && !g_mm.lmb_held) {
            g_mm.accept_polls = 3;
            g_mm.click_mx = mx;
            g_mm.click_my = my;
            g_mm.click_win_w = (win_w > 0) ? win_w : g_mm.win_w;
            g_mm.click_win_h = (win_h > 0) ? win_h : g_mm.win_h;
        }
        g_mm.lmb_held = pressed;
    } else if (sdl_button == 3 /* SDL_BUTTON_RIGHT */) {
        if (pressed && !g_mm.rmb_held) {
            g_mm.back_polls = 3;
        }
        g_mm.rmb_held = pressed;
    }
}

void JfgMenuMouse_OnWheel(int wheel_y) {
    if (wheel_y == 0) return;
    std::lock_guard<std::mutex> lock(g_mm_mutex);
    g_mm.wheel_accum += (wheel_y > 0) ? 1 : -1;
}

void JfgMenuMouse_OnKey(int sdl_scancode, bool is_repeat) {
    std::lock_guard<std::mutex> lock(g_mm_mutex);
    const bool is_mod_or_fn =
        (sdl_scancode >= 224 && sdl_scancode <= 231) ||
        (sdl_scancode >= 58 && sdl_scancode <= 69) ||
        (sdl_scancode >= 104 && sdl_scancode <= 115);
    if (!is_repeat && !is_mod_or_fn && sdl_scancode > 0) {
        g_mm.intro_skip_requested = true;
    }

    const int kb_idx = JfgMenuMouse_ScancodeToKbKey(sdl_scancode);
    if (kb_idx >= 0 || kb_idx == -2) {
        if (is_repeat && (kb_idx == 40 || kb_idx == -2)) {
            return;
        }
        if (g_mm.key_queue.size() < 32u) {
            g_mm.key_queue.push_back(kb_idx);
        }
    }
}

void JfgMenuMouse_ClearInput(void) {
    std::lock_guard<std::mutex> lock(g_mm_mutex);
    g_mm.mouse_moved = false;
    g_mm.lmb_held = false;
    g_mm.rmb_held = false;
    g_mm.accept_polls = 0;
    g_mm.back_polls = 0;
    g_mm.wheel_accum = 0;
    g_mm.wheel_pulse_dir = 0;
    g_mm.wheel_pulse_polls = 0;
    g_mm.key_queue.clear();
    g_mm.active_key_idx = -1;
    g_mm.key_hold_polls = 0;
    g_mm.key_gap_polls = 0;
    g_mm.intro_skip_requested = false;
    g_mm.intro_skip_cooldown = 0;
}

bool JfgMenuMouse_IsInMenu(const uint8_t *rdram) {
    if (!rdram) return false;
    if (rdram_s8(rdram, kAddrPauseMode) != 0) {
        return true;
    }
    const uint8_t front_mode = rdram_u8(rdram, kAddrFrontMode);
    if (front_mode == kFrontModeIngameHud) {
        return false;
    }
    const uint8_t front_active = rdram_u8(rdram, kAddrFrontActive);
    if (front_active != 0u && front_mode != kFrontModeNone) {
        return true;
    }
    return (front_mode == kFrontModeStartScreen && jfg_overlays_find_ram_by_rom(kRomMod063StartScreen) != 0u) ||
           (front_mode == kFrontModeRareIntro && jfg_overlays_find_ram_by_rom(kRomMod057RareIntro) != 0u);
}

bool JfgMenuMouse_IsInGameplay(const uint8_t *rdram) {
    if (!rdram) return false;

    /* Layer 2: Frontend mode, pause, engine mode, demo & level-type gate */
    if (rdram_s8(rdram, kAddrPauseMode) != 0) return false;
    if (rdram_u8(rdram, kAddrFrontMode) != kFrontModeIngameHud) return false;
    if (rdram_s32(rdram, 0x800FD7C4u /* mainMode */) != 0) return false;
    if (rdram_s32(rdram, 0x800A3328u /* gEngineDataVar_242 */) != 0) return false;
    if (rdram_s32(rdram, 0x800A32B0u /* joyfail / mainDemoOnly */) == -1) return false;
    if (rdram_u32(rdram, 0x800A32B8u /* arcadeScreen */) != 0u) return false;

    const uint32_t level_ptr = rdram_u32(rdram, 0x800FB118u /* gEngineStateVar_247 */);
    if (!is_valid_va(level_ptr, 0x70u)) return false;
    const int8_t level_type = rdram_s8(rdram, level_ptr + 0x6Cu);
    if (level_type == 1 || level_type == 2) return false;

    /* Layer 3: Non-gameplay runlink overlay exclusions.
     * Note: JFG's runlink lazily caches frontend overlays (e.g. mod_042 File Select, mod_055 FMV)
     * in RDRAM even after transitioning into live gameplay (front_mode == 16, mainMode == 0,
     * level_type == 0), so only check mod_019_pauseupdate here which mainSetPauseMode(0) explicitly frees.
     * All frontend screens are already excluded by Layer 2 (front_mode / mainMode / pauseMode / level_type). */
    if (jfg_overlays_find_ram_by_rom(0x01F39F30u /* mod_019_pauseupdate */) != 0u) return false;

    /* Layer 4: Cutscene / rail / multiplayer-finished exclusions */
    const bool in_duckshoot = (jfg_overlays_find_ram_by_rom(0x01FA34E8u /* mod_069_duckshootinit */) != 0u);
    if (!in_duckshoot && rdram_u32(rdram, 0x801045B8u /* animcamera[0] */) != 0u) return false;
    if (rdram_s32(rdram, 0x800A38FCu /* gEngineDataVar_311 */) == 0) return false;
    if (rdram_u8(rdram, 0x800A4FC4u /* multiPlayerGame */) != 0u &&
        rdram_u8(rdram, 0x800A4FECu /* multiFinished */) != 0u) return false;

    /* Layer 5: Player-instance alive & control-ready gate */
    if (rdram_s32(rdram, 0x800F2D10u /* player_count */) < 1) return false;
    const uint32_t player_list_ptr = rdram_u32(rdram, 0x800F2D0Cu /* JfgObject **playerlist */);
    if (!is_valid_va(player_list_ptr, 4u)) return false;
    const uint32_t p0_obj = rdram_u32(rdram, player_list_ptr /* playerlist[0] */);
    if (!is_valid_va(p0_obj, 0x70u)) return false;
    const uint32_t p0_ctrl = rdram_u32(rdram, p0_obj + 0x68u);
    if (!is_valid_va(p0_ctrl, 0x5D0u)) return false;
    const uint32_t p0_hitbox = rdram_u32(rdram, p0_obj + 0x4Cu);
    if (!is_valid_va(p0_hitbox, 0x10u)) return false;
    if (rdram_s16(rdram, p0_hitbox + 0x06u) < 0x0100) return false;
    if (rdram_u8(rdram, p0_ctrl + 0x568u /* move_state */) == 0x0Au /* DEAD */) return false;

    if (rdram_s32(rdram, p0_ctrl + 0x5C0u /* cam_override_5C0 */) != 0) return false;
    if (rdram_u8(rdram, p0_ctrl + 0x198u /* fade_block_198 */) != 0u) return false;
    if (rdram_u8(rdram, p0_ctrl + 0x1F9u /* fade_block_1F9 */) != 0u) return false;
    if (rdram_u8(rdram, p0_ctrl + 0x1FAu /* fade_block_1FA */) != 0u) return false;
    if (rdram_u8(rdram, p0_ctrl + 0x19Fu /* transformer_active */) != 0u) return false;
    if (rdram_u8(rdram, p0_ctrl + 0x19Du /* cam_mode_19D */) >= 2u) return false;

    return true;
}

bool JfgMenuMouse_IsTypingMode(const uint8_t *rdram) {
    if (!rdram) return false;
    if (rdram_s8(rdram, kAddrPauseMode) != 0) {
        return false;
    }
    if (rdram_u8(rdram, kAddrFrontMode) != kFrontModeFileSelect) {
        return false;
    }
    const uint32_t ram042 = jfg_overlays_find_ram_by_rom(kRomMod042FileSelect);
    if (ram042 == 0u) {
        return false;
    }
    return rdram_u8(rdram, ram042 + kOff042MenuState) == 1u;
}

bool JfgMenuMouse_ApplyToPad(
    uint8_t *rdram,
    bool widescreen,
    bool overlay_open,
    uint16_t *buttons,
    float *stick_x,
    float *stick_y)
{
    if (!rdram || overlay_open || !JfgMenuMouse_IsInMenu(rdram)) {
        return false;
    }

    const int8_t pause_mode = rdram_s8(rdram, kAddrPauseMode);
    const uint8_t front_mode = rdram_u8(rdram, kAddrFrontMode);
    const uint32_t ram042 = (pause_mode == 0 && front_mode == kFrontModeFileSelect)
                          ? jfg_overlays_find_ram_by_rom(kRomMod042FileSelect)
                          : 0u;
    const bool is_typing_now = (ram042 != 0u) && (rdram_u8(rdram, ram042 + kOff042MenuState) == 1u);
    const uint32_t ram057 = (pause_mode == 0 && front_mode == kFrontModeRareIntro)
                          ? jfg_overlays_find_ram_by_rom(kRomMod057RareIntro)
                          : 0u;
    const uint16_t raw_btns = buttons ? *buttons : 0u;

    MenuMouseState snap{};
    bool do_accept = false;
    bool do_back = false;
    int wheel_step = 0;
    int key_pulse_idx = -1;
    bool typing_busy = false;
    bool trigger_intro_skip = false;
    {
        std::lock_guard<std::mutex> lock(g_mm_mutex);
        snap = g_mm;
        if (g_mm.accept_polls > 0) {
            do_accept = true;
            g_mm.accept_polls--;
        }
        if (g_mm.back_polls > 0) {
            do_back = true;
            g_mm.back_polls--;
        }
        if (g_mm.wheel_accum != 0) {
            wheel_step = (g_mm.wheel_accum > 0) ? 1 : -1;
            g_mm.wheel_accum -= wheel_step;
            g_mm.wheel_pulse_dir = wheel_step;
            g_mm.wheel_pulse_polls = 2;
        } else if (g_mm.wheel_pulse_polls > 0) {
            wheel_step = g_mm.wheel_pulse_dir;
            g_mm.wheel_pulse_polls--;
        }

        const bool fresh_pad_btn = (raw_btns & ~g_mm.prev_raw_btns) != 0u;
        g_mm.prev_raw_btns = raw_btns;
        if (g_mm.intro_skip_cooldown > 0) {
            g_mm.intro_skip_cooldown--;
        }
        const bool want_intro_skip = do_accept || do_back || g_mm.intro_skip_requested || fresh_pad_btn;
        g_mm.intro_skip_requested = false;
        if (ram057 != 0u && want_intro_skip && g_mm.intro_skip_cooldown == 0) {
            trigger_intro_skip = true;
            g_mm.intro_skip_cooldown = 12;
            g_mm.accept_polls = 0;
            g_mm.back_polls = 0;
        }

        if (is_typing_now) {
            if (g_mm.key_hold_polls > 0) {
                key_pulse_idx = g_mm.active_key_idx;
                g_mm.key_hold_polls--;
                if (g_mm.key_hold_polls == 0) {
                    g_mm.key_gap_polls = 1;
                    g_mm.active_key_idx = -1;
                }
            } else if (g_mm.key_gap_polls > 0) {
                g_mm.key_gap_polls--;
            } else if (!g_mm.key_queue.empty()) {
                g_mm.active_key_idx = g_mm.key_queue.front();
                g_mm.key_queue.pop_front();
                key_pulse_idx = g_mm.active_key_idx;
                /* Poll 1 runs now; transition straight to 1-frame release gap for crisp typing */
                g_mm.key_gap_polls = 1;
                g_mm.active_key_idx = -1;
            }
            typing_busy = (key_pulse_idx != -1) ||
                          (g_mm.key_hold_polls > 0) ||
                          (g_mm.key_gap_polls > 0) ||
                          !g_mm.key_queue.empty();
        } else {
            g_mm.key_queue.clear();
            g_mm.active_key_idx = -1;
            g_mm.key_hold_polls = 0;
            g_mm.key_gap_polls = 0;
        }
        g_mm.mouse_moved = false;
    }

    const float use_mx = do_accept ? snap.click_mx : snap.cur_mx;
    const float use_my = do_accept ? snap.click_my : snap.cur_my;
    const int use_w = do_accept ? snap.click_win_w : snap.win_w;
    const int use_h = do_accept ? snap.click_win_h : snap.win_h;

    FrameInputCtx in{};
    JfgMenuMouse_WindowToN64(use_mx, use_my, use_w, use_h, widescreen, &in.nx, &in.ny);
    in.moved = typing_busy ? false : snap.mouse_moved;
    in.lmb_held = snap.lmb_held;
    in.do_accept = do_accept;
    in.do_back = do_back;
    in.wheel_step = wheel_step;
    in.key_pulse_idx = key_pulse_idx;
    in.out_sx = stick_x ? *stick_x : 0.0f;
    in.out_sy = stick_y ? *stick_y : 0.0f;

    if (pause_mode != 0) {
        handle_pause_menus(rdram, jfg_overlays_find_ram_by_rom(kRomMod019PauseUpdate), in);
    } else if (ram057 != 0u) {
        if (trigger_intro_skip) {
            handle_rare_intro(rdram, ram057);
        }
    } else if (front_mode == kFrontModeStartScreen) {
        if (const uint32_t ram063 = jfg_overlays_find_ram_by_rom(kRomMod063StartScreen)) {
            handle_start_screen(rdram, ram063, in);
        }
    } else if (front_mode == kFrontModeOptions) {
        if (const uint32_t ram037 = jfg_overlays_find_ram_by_rom(kRomMod037Options)) {
            handle_options_page(rdram, ram037, in);
        }
    } else if (front_mode == kFrontModeFileSelect) {
        if (ram042 != 0u) {
            handle_file_select_kb(rdram, ram042, in);
        }
    } else if (front_mode == kFrontModeMultiMode) {
        if (const uint32_t ram062 = jfg_overlays_find_ram_by_rom(kRomMod062MultiMode)) {
            handle_multi_mode(rdram, ram062, in);
        }
    } else {
        if (in.do_accept) {
            in.extra_btns |= JFG_N64_A;
            if (front_mode == kFrontModeCredits ||
                jfg_overlays_find_ram_by_rom(kRomMod059Credits) != 0u) {
                in.extra_btns |= JFG_N64_START;
            }
        }
        if (in.do_back) in.extra_btns |= JFG_N64_B;
        if (in.wheel_step != 0) in.out_sy = (in.wheel_step > 0) ? 1.0f : -1.0f;
    }

    if (buttons) *buttons |= in.extra_btns;
    if (stick_x) *stick_x = in.out_sx;
    if (stick_y) *stick_y = in.out_sy;
    return true;
}

} // extern "C"
