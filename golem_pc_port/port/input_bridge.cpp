#include "port/controls.h"
#include "port/menu_mouse.h"
#include "port/modern_camera.h"

#include <ultramodern/input.hpp>

#include <atomic>
#include <cstdint>
#include <cstring>

namespace {
constexpr uint32_t kRdramStart = 0x80000000u;
constexpr uint32_t kRdramSize  = 0x00800000u;

inline bool ib_valid_va(uint32_t va, uint32_t size) {
    return va >= kRdramStart && (va - kRdramStart) <= kRdramSize - size;
}
inline uint32_t ib_u32(const uint8_t *rdram, uint32_t va) {
    uint32_t v = 0u;
    std::memcpy(&v, rdram + (va - kRdramStart), 4u);
    return v;
}
inline uint8_t ib_u8(const uint8_t *rdram, uint32_t va) {
    return rdram[(va - kRdramStart) ^ 3u];
}
} // namespace

namespace {
std::atomic<bool> g_rumble_allowed{true};
std::atomic<uint8_t *> g_runtime_rdram{nullptr};
std::atomic<bool> g_runtime_widescreen{true};
std::atomic<bool> g_runtime_overlay_open{false};
JfgControlConfig g_active_cfg;
bool g_cfg_initialized = false;
} // namespace

void JfgInputBridge_SetConfig(const JfgControlConfig *cfg) {
    if (cfg) {
        g_active_cfg = *cfg;
        g_cfg_initialized = true;
        g_rumble_allowed.store(cfg->rumble_enabled);
    }
}

void JfgInputBridge_SetRuntimeState(uint8_t *rdram, bool widescreen, bool overlay_open) {
    g_runtime_rdram.store(rdram, std::memory_order_release);
    g_runtime_widescreen.store(widescreen, std::memory_order_release);
    g_runtime_overlay_open.store(overlay_open, std::memory_order_release);
}

static void bridge_poll_input(void) {
    if (!g_cfg_initialized) {
        JfgControls_InitDefaultConfig(&g_active_cfg);
        g_cfg_initialized = true;
    }
    JfgControls_Poll(&g_active_cfg);
}

static bool bridge_get_input(int controller_num, uint16_t *buttons, float *x, float *y) {
    if (controller_num < 0 || controller_num >= JFG_MAX_PADS) {
        return false;
    }
    JfgN64Pad pad{};
    JfgControls_GetN64Pad(controller_num, &pad);
    if (pad.errnum != 0) {
        return false;
    }
    if (g_runtime_overlay_open.load(std::memory_order_acquire)) {
        *buttons = 0;
        *x = 0.0f;
        *y = 0.0f;
        return true;
    }
    uint16_t out_btns = pad.buttons;
    float out_x = static_cast<float>(pad.stick_x) / static_cast<float>(JFG_N64_STICK_MAX);
    float out_y = static_cast<float>(pad.stick_y) / static_cast<float>(JFG_N64_STICK_MAX);

    if (controller_num == 0) {
        uint8_t *const rdram = g_runtime_rdram.load(std::memory_order_acquire);
        const bool ovl_open = g_runtime_overlay_open.load(std::memory_order_acquire);
        JfgMenuMouse_ApplyToPad(
            rdram,
            g_runtime_widescreen.load(std::memory_order_acquire),
            ovl_open,
            &out_btns,
            &out_x,
            &out_y);

        bool backpedal = false;
        const JfgControlProfile prof = JfgControls_GetEffectiveProfile(&g_active_cfg);
        const bool is_modern = (prof == JFG_PROFILE_MKB || prof == JFG_PROFILE_MODERN);
        if (rdram && !ovl_open && is_modern && JfgMenuMouse_IsInGameplay(rdram)) {
            /* Step 2: Keep Space/A = Jump and C/LCtrl/B = Crouch in BOTH JFG control modes */
            const uint32_t mode_keys_va = ib_u32(rdram, 0x800A18B0u);
            if (mode_keys_va == 0x800A18D8u /* Expert / Target Control */) {
                const bool ca  = (out_btns & JFG_N64_A) != 0;
                const bool cb  = (out_btns & JFG_N64_B) != 0;
                const bool ccu = (out_btns & JFG_N64_C_UP) != 0;
                const bool ccd = (out_btns & JFG_N64_C_DOWN) != 0;
                out_btns &= static_cast<uint16_t>(~(JFG_N64_A | JFG_N64_B | JFG_N64_C_UP | JFG_N64_C_DOWN));
                if (ca)  out_btns |= JFG_N64_C_UP;   /* Jump */
                if (cb)  out_btns |= JFG_N64_C_DOWN; /* Crouch */
                if (ccu) out_btns |= JFG_N64_B;      /* Next weapon */
                if (ccd) out_btns |= JFG_N64_A;      /* Prev weapon */
            }

            /* Step 3: Route left/right movement to native strafe (C-Left/C-Right) and flag backpedal */
            if ((out_btns & JFG_N64_R) == 0u) {
                const uint32_t plp = ib_u32(rdram, 0x800F2D0Cu);
                const uint32_t p0_obj = ib_valid_va(plp, 4u) ? ib_u32(rdram, plp) : 0u;
                const uint32_t p0_ctrl = ib_valid_va(p0_obj, 0x70u) ? ib_u32(rdram, p0_obj + 0x68u) : 0u;
                if (ib_valid_va(p0_ctrl, 0x5D0u)) {
                    const uint8_t ms = ib_u8(rdram, p0_ctrl + 0x568u);
                    const uint8_t in_water = ib_u8(rdram, p0_ctrl + 0x02u);
                    const uint8_t sidekick = ib_u8(rdram, p0_ctrl + 0x10Du);
                    if ((ms == 0u || ms == 3u) && in_water == 0u && sidekick == 0u) {
                        if (out_x < -0.20f) out_btns |= JFG_N64_C_LEFT;
                        else if (out_x > 0.20f) out_btns |= JFG_N64_C_RIGHT;
                        out_x = 0.0f;
                        if (out_y < -0.15f) {
                            backpedal = true;
                            out_y = 0.0f;
                        }
                    }
                }
            }
        }
        JfgModernCamera_SetBackpedalHeld(backpedal);
    }

    if (buttons) *buttons = out_btns;
    if (x) *x = out_x;
    if (y) *y = out_y;
    return true;
}

static void bridge_set_rumble(int controller_num, bool rumble) {
    if (!g_rumble_allowed.load() || g_runtime_overlay_open.load(std::memory_order_acquire)) {
        JfgControls_SetRumble(controller_num, 0.0f, 0.0f, 0);
        return;
    }
    if (rumble) {
        JfgControls_SetRumble(controller_num, 0.55f, 0.70f, 150);
    } else {
        JfgControls_SetRumble(controller_num, 0.0f, 0.0f, 0);
    }
}

static ultramodern::input::connected_device_info_t bridge_get_connected_device_info(int controller_num) {
    ultramodern::input::connected_device_info_t info{};
    if (controller_num == 0) {
        info.connected_device = ultramodern::input::Device::Controller;
        info.connected_pak = ultramodern::input::Pak::ControllerAndRumblePak;
    } else {
        JfgN64Pad pad{};
        JfgControls_GetN64Pad(controller_num, &pad);
        if (pad.errnum == 0) {
            info.connected_device = ultramodern::input::Device::Controller;
            info.connected_pak = ultramodern::input::Pak::ControllerAndRumblePak;
        } else {
            info.connected_device = ultramodern::input::Device::None;
            info.connected_pak = ultramodern::input::Pak::None;
        }
    }
    return info;
}

ultramodern::input::callbacks_t jfg_get_input_callbacks(void) {
    ultramodern::input::callbacks_t cb{};
    cb.poll_input = bridge_poll_input;
    cb.get_input = bridge_get_input;
    cb.set_rumble = bridge_set_rumble;
    cb.get_connected_device_info = bridge_get_connected_device_info;
    return cb;
}
