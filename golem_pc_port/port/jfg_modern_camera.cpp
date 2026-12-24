#include "port/modern_camera.h"
#include "port/controls.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <mutex>

extern "C" {
void level_helper_5(uint8_t *rdram, recomp_context *ctx);
void level_helper_9(uint8_t *rdram, recomp_context *ctx);
void level_helper_10(uint8_t *rdram, recomp_context *ctx);
void mainGetGameCharacter(uint8_t *rdram, recomp_context *ctx);
}

namespace {

constexpr uint32_t kRdramStart = 0x80000000u;
constexpr uint32_t kRdramSize  = 0x00800000u; /* 8 MB Expansion Pak */

constexpr float kPi       = 3.14159265358979323846f;
constexpr float kTwoPi    = 6.28318530717958647692f;
constexpr float kRadToS16 = 65536.0f / kTwoPi;
constexpr float kS16ToRad = kTwoPi / 65536.0f;

/* Calibrated 1:1 mouse sensitivity (modern-movement.md §3.2) */
constexpr float kMouseYawRadPerPx   = (2.4f / 3.0f) / 651.89862f;       /* ~0.00122718 rad/px */
constexpr float kMousePitchRadPerPx = (0.0022f / 3.0f) * 1.57079632679f; /* ~0.00115192 rad/px */

/* Verified JFG .main RDRAM addresses */
constexpr uint32_t kAddrControlCam     = 0x800F6DC0u; /* JfgControlCam * */
constexpr uint32_t kAddrCamSlots       = 0x800F6E58u; /* JfgCamSlot[4], stride 0x2C */
constexpr uint32_t kAddrCamPresets     = 0x800A2C60u; /* JfgCamPreset[6], stride 0x24 */
constexpr uint32_t kAddrFovCache       = 0x800FB078u; /* gEngineStateVar_224 (f32) */
constexpr uint32_t kAddrControlKeys    = 0x800F6DA0u; /* u32 held button mask */
constexpr uint32_t kAddrControlModePtr = 0x800A18B0u; /* u32 *controlModeKeys */
constexpr uint32_t kAddrRawStickX      = 0x800F6DB4u; /* s32 gEngineStateVar_162 */
constexpr uint32_t kAddrRawStickY      = 0x800F6DB8u; /* s32 gEngineStateVar_163 */

/* JfgPlayerActorObj offsets */
constexpr uint32_t kObjRotX    = 0x00u; /* s16 actor world yaw */
constexpr uint32_t kObjRotY    = 0x02u; /* s16 actor pitch */
constexpr uint32_t kObjPosX    = 0x0Cu; /* f32 */
constexpr uint32_t kObjPosY    = 0x10u; /* f32 */
constexpr uint32_t kObjPosZ    = 0x14u; /* f32 */
constexpr uint32_t kObjType    = 0x48u; /* s16 (1 = player) */
constexpr uint32_t kObjCtrlPtr = 0x68u; /* JfgPlayerCtrlState * */

/* JfgPlayerCtrlState offsets */
constexpr uint32_t kCtrlPlayerId      = 0x00u;  /* s8 */
constexpr uint32_t kCtrlCharSlot      = 0x01u;  /* s8 */
constexpr uint32_t kCtrlInWater       = 0x02u;  /* u8 */
constexpr uint32_t kCtrlForwardVel    = 0x04u;  /* f32 (negative = forward) */
constexpr uint32_t kCtrlSideVel       = 0x10u;  /* f32 (negative = left, positive = right) */
constexpr uint32_t kCtrlGunMtx        = 0x78u;  /* float[16] row-major Mtx44 */
constexpr uint32_t kCtrlCamYaw        = 0x104u; /* s16 */
constexpr uint32_t kCtrlCamYawOffset  = 0x10Au; /* s16 */
constexpr uint32_t kCtrlCamYawDecay   = 0x10Cu; /* u8 */
constexpr uint32_t kCtrlSidekickMode  = 0x10Du; /* u8 (bit 0 = Floyd flight) */
constexpr uint32_t kCtrlCamLeadZ      = 0x118u; /* f32 */
constexpr uint32_t kCtrlFacingYaw     = 0x11Cu; /* s16 */
constexpr uint32_t kCtrlHalfTurn      = 0x13Eu; /* u8 */
constexpr uint32_t kCtrlJetActive     = 0x14Au; /* s8 */
constexpr uint32_t kCtrlLockCamPos    = 0x186u; /* s8 */
constexpr uint32_t kCtrlZoomDisabled  = 0x18Eu; /* u8 */
constexpr uint32_t kCtrlFadeBlock198  = 0x198u; /* u8 */
constexpr uint32_t kCtrlCamMode19D    = 0x19Du; /* u8 */
constexpr uint32_t kCtrlTransformer   = 0x19Fu; /* u8 */
constexpr uint32_t kCtrlAimPitch      = 0x1E2u; /* s16 */
constexpr uint32_t kCtrlAimTurnVx     = 0x1E4u; /* f32 */
constexpr uint32_t kCtrlAimTurnVy     = 0x1E8u; /* f32 */
constexpr uint32_t kCtrlZoomFactor    = 0x1ECu; /* f32 */
constexpr uint32_t kCtrlZoomVel       = 0x1F0u; /* f32 */
constexpr uint32_t kCtrlRecoilTimer   = 0x1F6u; /* s16 */
constexpr uint32_t kCtrlFadeBlock1F9  = 0x1F9u; /* u8 */
constexpr uint32_t kCtrlFadeBlock1FA  = 0x1FAu; /* u8 */
constexpr uint32_t kCtrlCamSpring1FC  = 0x1FCu; /* s16 */
constexpr uint32_t kCtrlMoveState     = 0x568u; /* u8 */
constexpr uint32_t kCtrlWalkingBack   = 0x569u; /* u8 */
constexpr uint32_t kCtrlSmoothCam     = 0x574u; /* u8 */
constexpr uint32_t kCtrlCamOverride   = 0x5C0u; /* s32 */

/* JfgControlCam offsets */
constexpr uint32_t kCamRotX    = 0x00u; /* s16 */
constexpr uint32_t kCamRotY    = 0x02u; /* s16 */
constexpr uint32_t kCamRotZ    = 0x04u; /* s16 */
constexpr uint32_t kCamPosX    = 0x0Cu; /* f32 */
constexpr uint32_t kCamPosY    = 0x10u; /* f32 */
constexpr uint32_t kCamPosZ    = 0x14u; /* f32 */
constexpr uint32_t kCamPrevX   = 0x18u; /* f32 */
constexpr uint32_t kCamPrevY   = 0x1Cu; /* f32 */
constexpr uint32_t kCamPrevZ   = 0x20u; /* f32 */
constexpr uint32_t kCamFov     = 0x2Cu; /* f32 */

constexpr float kPitchMinRad     = -0.55f; /* ~-31.5 deg look up */
constexpr float kPitchMaxRad     =  1.15f; /* ~+65.9 deg look down */
constexpr float kFpPitchLimitRad =  1.22f; /* ~+-70 deg in first-person */
constexpr float kDefaultPitchRad =  0.14f; /* ~+8.0 deg gentle over-shoulder tilt */
constexpr float kBaseCamDist     = 150.0f;
constexpr float kBaseFov         = 52.0f;
constexpr float kAimWalkSpeed    = 5.2f;
constexpr float kAimStrafeSpeed  = 5.0f;
constexpr float kBossStrafeSpeed = 6.0f;
constexpr uint8_t kWeaponSniper  = 7u;
constexpr uint32_t kGbiNoOpMaskTag = 0x004A4647u; /* 'JFG' */
constexpr uint32_t kGbiNoOpPauseBorderTag = 0x004A4648u; /* 'JFH' */
constexpr uint32_t kGbiNoOpHudTag         = 0x004A4649u; /* 'JFI' */
constexpr uint32_t kAddrFrontDlPtr = 0x800FF398u;
constexpr uint32_t kAddrFrontObjs  = 0x800FF780u;
constexpr uint32_t kAddrPauseMode  = 0x800FD7BDu;
constexpr uint32_t kAddrPlayerCount = 0x800A4FCCu;
static bool g_pause_border_marked = false;
static bool g_pause_border_logged = false;
static bool g_hud_marked = false;

std::mutex g_cfg_mutex;
JfgControlConfig g_cfg{};
bool g_cfg_init = false;
std::atomic<bool> g_overlay_open{false};
std::atomic<bool> g_relative_mouse_active{false};
std::atomic<bool> g_in_gameplay{false};
std::atomic<bool> g_backpedal_held{false};
std::atomic<bool> g_fp_enabled{false};
std::atomic<bool> g_fp_active{false};
std::atomic<bool> g_fp_dirty_fov_cache{false};

/* Orbit & aim state (recomp CPU thread only) */
uint32_t g_last_ctrl_va = 0u;
bool g_orbit_valid = false;
bool g_was_aiming = false;
int16_t g_orbit_yaw = 0;       /* JFG cam_yaw: increasing turns RIGHT */
float g_orbit_pitch = kDefaultPitchRad; /* positive = eye higher (looking down) */
bool g_recenter_active = false;
int16_t g_recenter_target_yaw = 0;
JfgTwinStickCamState g_stick_state{};
JfgTwinStickCamState g_sidekick_stick_state{};
std::chrono::steady_clock::time_point g_last_cam_tick{};
bool g_cam_tick_valid = false;

/* First-person state (recomp CPU thread only) */
bool g_fp_prev_active = false;
bool g_fp_is_aiming = false;
bool g_fp_is_sniper_scoped = false;
float g_fp_eye_y = 0.0f;
bool g_fp_eye_valid = false;
float g_fp_bob_phase = 0.0f;
float g_fp_bob_amp = 0.0f;
bool g_body_mask_emitted = false;
bool g_viewmodel_swapped = false;
uint32_t g_viewmodel_ctrl_va = 0u;
float g_saved_gun_mtx[16]{};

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

inline uint16_t rdram_u16(const uint8_t *rdram, uint32_t va) {
    if (!rdram || !is_valid_va(va, 2u)) return 0u;
    uint16_t val = 0u;
    std::memcpy(&val, &rdram[(va - kRdramStart) ^ 2u], sizeof(val));
    return val;
}

inline int16_t rdram_s16(const uint8_t *rdram, uint32_t va) {
    return static_cast<int16_t>(rdram_u16(rdram, va));
}

inline uint32_t rdram_u32(const uint8_t *rdram, uint32_t va) {
    if (!rdram || !is_valid_va(va, 4u)) return 0u;
    uint32_t val = 0u;
    std::memcpy(&val, &rdram[va - kRdramStart], sizeof(val));
    return val;
}

inline int32_t rdram_s32(const uint8_t *rdram, uint32_t va) {
    return static_cast<int32_t>(rdram_u32(rdram, va));
}

inline float rdram_f32(const uint8_t *rdram, uint32_t va) {
    if (!rdram || !is_valid_va(va, 4u)) return 0.0f;
    float val = 0.0f;
    std::memcpy(&val, &rdram[va - kRdramStart], sizeof(val));
    return val;
}

inline void rdram_w8(uint8_t *rdram, uint32_t va, uint8_t val) {
    if (!rdram || !is_valid_va(va, 1u)) return;
    rdram[(va - kRdramStart) ^ 3u] = val;
}

inline void rdram_ws16(uint8_t *rdram, uint32_t va, int16_t val) {
    if (!rdram || !is_valid_va(va, 2u)) return;
    std::memcpy(&rdram[(va - kRdramStart) ^ 2u], &val, sizeof(val));
}

inline void rdram_w32(uint8_t *rdram, uint32_t va, uint32_t val) {
    if (!rdram || !is_valid_va(va, 4u)) return;
    std::memcpy(&rdram[va - kRdramStart], &val, sizeof(val));
}

inline void rdram_ws32(uint8_t *rdram, uint32_t va, int32_t val) {
    rdram_w32(rdram, va, static_cast<uint32_t>(val));
}

inline void rdram_wf32(uint8_t *rdram, uint32_t va, float val) {
    if (!rdram || !is_valid_va(va, 4u)) return;
    std::memcpy(&rdram[va - kRdramStart], &val, sizeof(val));
}

inline uint32_t f32_to_u32_bits(float v) {
    uint32_t bits = 0u;
    std::memcpy(&bits, &v, sizeof(bits));
    return bits;
}

JfgControlConfig snapshot_config(void) {
    std::lock_guard<std::mutex> lock(g_cfg_mutex);
    if (!g_cfg_init) {
        JfgControls_InitDefaultConfig(&g_cfg);
        g_cfg_init = true;
    }
    return g_cfg;
}

bool is_modern_or_mkb(JfgControlProfile prof) {
    return (prof == JFG_PROFILE_MODERN) || (prof == JFG_PROFILE_MKB);
}

float compute_dt_scale(void) {
    const auto now = std::chrono::steady_clock::now();
    float dt = 1.0f / 30.0f;
    if (g_cam_tick_valid) {
        const float elapsed = std::chrono::duration<float>(now - g_last_cam_tick).count();
        if (elapsed >= 0.002f && elapsed <= 0.15f) {
            dt = elapsed;
        }
    }
    g_last_cam_tick = now;
    g_cam_tick_valid = true;
    return std::clamp(dt * 30.0f, 0.25f, 2.0f);
}

void compute_look_deltas(const JfgControlConfig &cfg,
                         JfgControlProfile prof,
                         const JfgModernInputState &mi,
                         bool aiming,
                         float zoom,
                         float dt_scale,
                         JfgTwinStickCamState &stick_state,
                         float *out_yaw_rad,
                         float *out_pitch_rad) {
    float yaw_rad = 0.0f;
    float pitch_rad = 0.0f;

    if (prof == JFG_PROFILE_MKB) {
        stick_state = {};
        if (!g_overlay_open.load(std::memory_order_acquire) &&
            g_relative_mouse_active.load(std::memory_order_acquire)) {
            const float eff = JfgControls_ComputeEffectiveMouseSens(cfg.mouse_sensitivity, aiming);
            const float inv_zoom = (zoom > 1.0f) ? (1.0f / zoom) : 1.0f;
            const float x_sign = cfg.invert_look_x ? -1.0f : 1.0f;
            const float y_sign = cfg.invert_look_y ? -1.0f : 1.0f;
            yaw_rad   = (mi.mouse_dx * kMouseYawRadPerPx * eff * x_sign) * inv_zoom;
            pitch_rad = (-mi.mouse_dy * kMousePitchRadPerPx * eff * y_sign) * inv_zoom;
        }
    } else if (prof == JFG_PROFILE_MODERN) {
        const float rx = g_overlay_open.load(std::memory_order_acquire) ? 0.0f : mi.right_stick_x;
        const float ry = g_overlay_open.load(std::memory_order_acquire) ? 0.0f : mi.right_stick_y;
        JfgControls_StepTwinStickCameraVel(
            rx, ry,
            cfg.twin_stick_sensitivity,
            aiming, zoom,
            cfg.invert_look_x, cfg.invert_look_y,
            dt_scale,
            &stick_state,
            &yaw_rad, &pitch_rad);
    }

    if (out_yaw_rad) *out_yaw_rad = yaw_rad;
    if (out_pitch_rad) *out_pitch_rad = pitch_rad;
}

float s16_wrap_diff_rad(int16_t to, int16_t from) {
    const int16_t diff = static_cast<int16_t>(static_cast<uint16_t>(to) - static_cast<uint16_t>(from));
    return static_cast<float>(diff) * kS16ToRad;
}

void write_cam_angles_toward(uint8_t *rdram, uint32_t cam,
                             float eye_x, float eye_y, float eye_z,
                             float focus_x, float focus_y, float focus_z) {
    const float dx = eye_x - focus_x;
    const float dy = eye_y - focus_y;
    const float dz = eye_z - focus_z;
    const float xz = std::hypot(dx, dz);
    const int16_t cam_yaw = static_cast<int16_t>(0x8000 - static_cast<int32_t>(std::lround(std::atan2(dx, dz) * kRadToS16)));
    const int16_t cam_pitch = static_cast<int16_t>(std::lround(std::atan2(dy, xz) * kRadToS16));
    rdram_ws16(rdram, cam + kCamRotX, cam_yaw);
    rdram_ws16(rdram, cam + kCamRotY, cam_pitch);
    rdram_ws16(rdram, cam + kCamRotZ, 0);
}

bool jfg_should_allow_fp(const uint8_t *rdram, uint32_t obj, uint32_t ctrl) {
    if (!g_fp_enabled.load(std::memory_order_acquire)) return false;
    if (!rdram || !is_valid_va(obj, 0x70u) || !is_valid_va(ctrl, 0x5D0u)) return false;
    if (g_overlay_open.load(std::memory_order_acquire) || JfgControls_IsMenuMode()) return false;
    if (rdram_s8(rdram, ctrl + kCtrlPlayerId) != 0) return false;
    if ((rdram_s8(rdram, ctrl + kCtrlCharSlot) & 3) == 3) return false; /* Slot 3 / special / Floyd */
    if ((rdram_u8(rdram, ctrl + kCtrlSidekickMode) & 0x03u) != 0u) return false;
    if (rdram_s32(rdram, ctrl + kCtrlCamOverride) != 0) return false;
    if (rdram_u8(rdram, ctrl + kCtrlFadeBlock1FA) != 0u) return false;
    if (rdram_u8(rdram, ctrl + kCtrlFadeBlock198) != 0u) return false;
    if (rdram_u8(rdram, ctrl + kCtrlFadeBlock1F9) != 0u) return false;
    if (rdram_u8(rdram, ctrl + kCtrlCamMode19D) >= 2u) return false;
    if (rdram_s8(rdram, ctrl + kCtrlLockCamPos) != 0) return false;
    if (rdram_u8(rdram, ctrl + kCtrlTransformer) != 0u) return false;
    if (rdram_s16(rdram, ctrl + kCtrlCamSpring1FC) >= 0) return false;
    const uint8_t ms = rdram_u8(rdram, ctrl + kCtrlMoveState);
    if (ms == 0x0Au || ms == 0x2Au) return false; /* Dead */
    return true;
}

float jfg_compute_fp_eye_y(const uint8_t *rdram, uint32_t obj, uint32_t ctrl) {
    const int slot = rdram_s8(rdram, ctrl + kCtrlCharSlot) & 3;
    const uint8_t in_water = rdram_u8(rdram, ctrl + kCtrlInWater);
    const uint8_t ms = rdram_u8(rdram, ctrl + kCtrlMoveState);
    const bool crouched_or_swim = (in_water != 0u) || (ms == 1u) || (ms == 2u) || (ms == 3u);
    float off = 50.0f;
    if (slot == 1) {
        off = crouched_or_swim ? 43.0f : 57.0f; /* Vela */
    } else if (slot == 2) {
        off = crouched_or_swim ? 24.0f : 31.0f; /* Lupus */
    } else {
        off = crouched_or_swim ? 36.0f : 50.0f; /* Juno */
    }
    const float target_y = rdram_f32(rdram, obj + kObjPosY) + off;
    if (!g_fp_eye_valid || std::fabs(target_y - g_fp_eye_y) > 45.0f) {
        g_fp_eye_y = target_y;
        g_fp_eye_valid = true;
    } else {
        g_fp_eye_y += (target_y - g_fp_eye_y) * 0.42f;
    }
    return g_fp_eye_y;
}

void jfg_emit_dl_mask(uint8_t *rdram, uint32_t dl_state_va, uint32_t mask) {
    if (!rdram || !is_valid_va(dl_state_va, 4u)) return;
    const uint32_t dl_va = rdram_u32(rdram, dl_state_va);
    if (!is_valid_va(dl_va, 8u)) return;
    rdram_w32(rdram, dl_va + 0u, kGbiNoOpMaskTag);
    rdram_w32(rdram, dl_va + 4u, mask);
    rdram_w32(rdram, dl_state_va, dl_va + 8u);
}

void jfg_sync_fov_cache(uint8_t *rdram, bool fp_now) {
    const bool dirty = g_fp_dirty_fov_cache.exchange(false, std::memory_order_acq_rel);
    if (dirty || fp_now != g_fp_prev_active) {
        g_fp_prev_active = fp_now;
        rdram_w32(rdram, kAddrFovCache, 0u);
    }
}

} // namespace

extern "C" {

void JfgModernCamera_SetConfig(const JfgControlConfig *cfg) {
    if (!cfg) return;
    std::lock_guard<std::mutex> lock(g_cfg_mutex);
    g_cfg = *cfg;
    g_cfg_init = true;
}

void JfgModernCamera_SetRuntimeState(bool overlay_open, bool relative_mouse_active) {
    g_overlay_open.store(overlay_open, std::memory_order_release);
    g_relative_mouse_active.store(relative_mouse_active, std::memory_order_release);
}

void JfgModernCamera_SetInGameplay(bool in_gameplay) {
    g_in_gameplay.store(in_gameplay, std::memory_order_release);
}

void JfgModernCamera_SetBackpedalHeld(bool held) {
    g_backpedal_held.store(held, std::memory_order_release);
}

bool JfgModernCamera_ShouldDrawCrosshairDot(void) {
    if (g_overlay_open.load(std::memory_order_acquire)) return false;
    if (!g_in_gameplay.load(std::memory_order_acquire)) return false;
    if (JfgControls_IsMenuMode()) return false;
    const JfgControlConfig cfg = snapshot_config();
    const JfgControlProfile prof = JfgControls_GetEffectiveProfile(&cfg);
    if (!is_modern_or_mkb(prof)) return false;
    if (g_fp_is_sniper_scoped) return false;
    if (g_was_aiming) return false;
    return true;
}

void JfgModernCamera_SetFirstPerson(bool enabled) {
    const bool prev = g_fp_enabled.exchange(enabled, std::memory_order_acq_rel);
    if (prev != enabled) {
        g_fp_dirty_fov_cache.store(true, std::memory_order_release);
        if (!enabled) {
            g_fp_active.store(false, std::memory_order_release);
            g_fp_is_aiming = false;
            g_fp_is_sniper_scoped = false;
            g_fp_eye_valid = false;
            g_orbit_pitch = std::clamp(g_orbit_pitch, kPitchMinRad, kPitchMaxRad);
        } else {
            g_fp_eye_valid = false;
        }
    }
}

bool JfgModernCamera_IsFirstPersonEnabled(void) {
    return g_fp_enabled.load(std::memory_order_acquire);
}

bool JfgModernCamera_IsFirstPersonActive(void) {
    return g_fp_active.load(std::memory_order_acquire);
}

void JfgModernCamera_ResetState(void) {
    g_last_ctrl_va = 0u;
    g_orbit_valid = false;
    g_was_aiming = false;
    g_recenter_active = false;
    g_stick_state = {};
    g_sidekick_stick_state = {};
    g_cam_tick_valid = false;
    g_fp_active.store(false, std::memory_order_release);
    g_fp_is_aiming = false;
    g_fp_is_sniper_scoped = false;
    g_fp_eye_valid = false;
    g_body_mask_emitted = false;
    g_viewmodel_swapped = false;
    g_viewmodel_ctrl_va = 0u;
}

void jfg_hook_modern_player_cam_entry(uint8_t *rdram, recomp_context *ctx) {
    (void)ctx;
    const bool prev = g_fp_active.exchange(false, std::memory_order_acq_rel);
    g_fp_is_aiming = false;
    g_fp_is_sniper_scoped = false;
    if (rdram) {
        jfg_sync_fov_cache(rdram, prev);
    }
}

int jfg_hook_modern_free_camera(uint8_t *rdram, recomp_context *ctx) {
    if (!rdram || !ctx) return 0;

    const JfgControlConfig cfg = snapshot_config();
    const JfgControlProfile prof = JfgControls_GetEffectiveProfile(&cfg);
    if (!is_modern_or_mkb(prof)) {
        g_orbit_valid = false;
        g_was_aiming = false;
        g_stick_state = {};
        return 0;
    }

    const uint32_t obj  = static_cast<uint32_t>(ctx->r4);
    const uint32_t ctrl = static_cast<uint32_t>(ctx->r5);
    if (!is_valid_va(obj, 0x70u) || !is_valid_va(ctrl, 0x5D0u)) {
        return 0;
    }

    const int8_t player_id = rdram_s8(rdram, ctrl + kCtrlPlayerId);
    if (player_id != 0) {
        return 0;
    }

    if (g_overlay_open.load(std::memory_order_acquire) || JfgControls_IsMenuMode()) {
        return 0;
    }

    /* Yield to explicit locked/fixed camera positions */
    if (rdram_s8(rdram, ctrl + kCtrlLockCamPos) != 0) {
        return 0;
    }

    const uint32_t cam = rdram_u32(rdram, kAddrControlCam);
    if (!is_valid_va(cam, 0x4Cu)) {
        return 0;
    }

    const recomp_context saved_ctx = *ctx;
    const uint32_t orig_sp = static_cast<uint32_t>(saved_ctx.r29);
    const uint8_t smooth_cam = rdram_u8(rdram, ctrl + kCtrlSmoothCam);
    const int8_t char_slot = rdram_s8(rdram, ctrl + kCtrlCharSlot);
    const float obj_x = rdram_f32(rdram, obj + kObjPosX);
    const float obj_y = rdram_f32(rdram, obj + kObjPosY);
    const float obj_z = rdram_f32(rdram, obj + kObjPosZ);
    const int16_t obj_rot_x = rdram_s16(rdram, obj + kObjRotX);
    if (!std::isfinite(obj_x) || !std::isfinite(obj_y) || !std::isfinite(obj_z)) {
        return 0;
    }

    /* Query level_helper_10 so gEngineDataVar_137 preset[0] reflects active character height/dist */
    float preset_dist = kBaseCamDist;
    float preset_height = 40.0f;
    float preset_look_y = 40.0f;
    if (is_valid_va(orig_sp - 0x100u, 0x100u)) {
        const uint32_t slot_va = kAddrCamSlots + static_cast<uint32_t>(player_id & 3) * 0x2Cu;
        float zoom_blend = rdram_f32(rdram, slot_va + 0x14u);
        if (!std::isfinite(zoom_blend) || zoom_blend < 0.25f || zoom_blend > 1.5f) {
            zoom_blend = 1.0f;
        }
        recomp_context sub = saved_ctx;
        sub.r29 = static_cast<int32_t>((orig_sp - 0x40u) & ~0xFu);
        sub.r4 = static_cast<int32_t>(char_slot);
        sub.r5 = static_cast<int32_t>(f32_to_u32_bits(zoom_blend));
        level_helper_10(rdram, &sub);

        const float ply = rdram_f32(rdram, kAddrCamPresets + 0x04u); /* look_offset_y */
        const float pd  = rdram_f32(rdram, kAddrCamPresets + 0x0Cu); /* dist */
        const float ph  = rdram_f32(rdram, kAddrCamPresets + 0x10u); /* height */
        if (std::isfinite(pd)  && pd  >= 40.0f && pd  <= 400.0f) preset_dist   = pd;
        if (std::isfinite(ph)  && ph  >=  5.0f && ph  <= 160.0f) preset_height = ph;
        if (std::isfinite(ply) && ply >=  5.0f && ply <= 160.0f) preset_look_y = ply;

        /* Check level_helper_9 for fixed camera zone override */
        const uint32_t scratch = (orig_sp - 0xC0u) & ~0xFu;
        const uint32_t va_dist = scratch + 0x00u;
        const uint32_t va_height = scratch + 0x04u;
        const uint32_t va_override = scratch + 0x08u;
        const uint32_t va_target = scratch + 0x10u; /* Vec3f */
        const uint32_t va_allow_yaw = scratch + 0x20u;
        const int32_t sub_sp = static_cast<int32_t>(scratch - 0x40u);

        rdram_wf32(rdram, va_dist, preset_dist);
        rdram_wf32(rdram, va_height, preset_height);
        rdram_ws32(rdram, va_override, 0);
        rdram_wf32(rdram, va_target + 0x00u, 0.0f);
        rdram_wf32(rdram, va_target + 0x04u, 0.0f);
        rdram_wf32(rdram, va_target + 0x08u, 0.0f);
        rdram_ws32(rdram, va_allow_yaw, 0);

        float dt_f = 1.0f;
        const uint32_t dt_bits = static_cast<uint32_t>(saved_ctx.r6);
        std::memcpy(&dt_f, &dt_bits, sizeof(dt_f));
        const int32_t dt_int = std::isfinite(dt_f) ? std::max(1, static_cast<int32_t>(dt_f)) : 1;

        recomp_context sub9 = saved_ctx;
        sub9.r29 = sub_sp;
        sub9.r4 = static_cast<int32_t>(player_id);
        sub9.r5 = static_cast<int32_t>(va_dist);
        sub9.r6 = static_cast<int32_t>(va_height);
        sub9.r7 = static_cast<int32_t>(va_override);
        rdram_w32(rdram, static_cast<uint32_t>(sub_sp) + 0x10u, va_target);
        rdram_w32(rdram, static_cast<uint32_t>(sub_sp) + 0x14u, va_allow_yaw);
        rdram_ws32(rdram, static_cast<uint32_t>(sub_sp) + 0x18u, static_cast<int32_t>(smooth_cam));
        rdram_ws32(rdram, static_cast<uint32_t>(sub_sp) + 0x1Cu, dt_int);
        level_helper_9(rdram, &sub9);

        if (rdram_s32(rdram, va_override) != 0) {
            *ctx = saved_ctx;
            return 0; /* Yield cleanly to fixed camera zone override */
        }
        const float zd = rdram_f32(rdram, va_dist);
        if (std::isfinite(zd) && zd >= 40.0f && zd <= 400.0f) {
            preset_dist = zd;
        }
    }

    const bool fp_ok = jfg_should_allow_fp(rdram, obj, ctrl);
    const float pitch_min = fp_ok ? -kFpPitchLimitRad : kPitchMinRad;
    const float pitch_max = fp_ok ?  kFpPitchLimitRad : kPitchMaxRad;
    const float recenter_pitch = fp_ok ? 0.0f : kDefaultPitchRad;

    if (!g_orbit_valid || ctrl != g_last_ctrl_va || smooth_cam == 0u) {
        g_last_ctrl_va = ctrl;
        g_orbit_valid = true;
        g_was_aiming = false;
        g_recenter_active = false;
        g_orbit_yaw = static_cast<int16_t>(0x8000 - static_cast<int32_t>(obj_rot_x));
        g_orbit_pitch = recenter_pitch;
        g_stick_state = {};
    } else if (g_was_aiming) {
        g_was_aiming = false;
        g_orbit_yaw = static_cast<int16_t>(0x8000 - static_cast<int32_t>(rdram_s16(rdram, ctrl + kCtrlFacingYaw)));
        g_orbit_pitch = std::clamp(-static_cast<float>(rdram_s16(rdram, ctrl + kCtrlAimPitch)) * kS16ToRad,
                                   pitch_min, pitch_max);
    }

    const float dt_scale = compute_dt_scale();
    JfgModernInputState mi{};
    JfgControls_ConsumeModernInput(&mi);

    float yaw_rad = 0.0f;
    float pitch_rad = 0.0f;
    compute_look_deltas(cfg, prof, mi, false, 1.0f, dt_scale, g_stick_state, &yaw_rad, &pitch_rad);

    if (mi.recenter_edge) {
        g_recenter_active = true;
        g_recenter_target_yaw = static_cast<int16_t>(0x8000 - static_cast<int32_t>(obj_rot_x));
    }
    if (std::fabs(yaw_rad) > 0.0005f || std::fabs(pitch_rad) > 0.0005f) {
        g_recenter_active = false;
    }

    if (g_recenter_active) {
        const float err = s16_wrap_diff_rad(g_recenter_target_yaw, g_orbit_yaw);
        if (std::fabs(err) < 0.04f) {
            g_orbit_yaw = g_recenter_target_yaw;
            g_orbit_pitch = recenter_pitch;
            g_recenter_active = false;
        } else {
            g_orbit_yaw = static_cast<int16_t>(g_orbit_yaw + static_cast<int32_t>(std::lround(err * 0.24f * kRadToS16)));
            g_orbit_pitch += (recenter_pitch - g_orbit_pitch) * 0.20f;
        }
    } else {
        g_orbit_yaw = static_cast<int16_t>(g_orbit_yaw + static_cast<int32_t>(std::lround(yaw_rad * kRadToS16)));
        g_orbit_pitch = std::clamp(g_orbit_pitch - pitch_rad, pitch_min, pitch_max);
    }

    /* Suppress native auto-follow, C-button yaw nudge/decay, and side-lead offset */
    rdram_ws16(rdram, ctrl + kCtrlCamYaw, g_orbit_yaw);
    rdram_ws16(rdram, ctrl + kCtrlCamYawOffset, 0);
    rdram_w8(rdram, ctrl + kCtrlCamYawDecay, 0u);
    rdram_wf32(rdram, ctrl + kCtrlCamLeadZ, 0.0f);

    /* Strafe / Backpedal facing lock: keep character facing & shooting along camera forward axis */
    {
        const uint8_t ms = rdram_u8(rdram, ctrl + kCtrlMoveState);
        const uint8_t in_water = rdram_u8(rdram, ctrl + kCtrlInWater);
        const uint8_t sidekick = rdram_u8(rdram, ctrl + kCtrlSidekickMode);
        const bool strafe_ok = (ms == 0u || ms == 3u) && (in_water == 0u) && (sidekick == 0u);
        if (strafe_ok) {
            const int16_t cam_fwd_yaw = static_cast<int16_t>(0x8000 - static_cast<int32_t>(g_orbit_yaw));
            rdram_ws16(rdram, ctrl + kCtrlFacingYaw, cam_fwd_yaw);
            rdram_ws16(rdram, obj + kObjRotX, cam_fwd_yaw);
            rdram_w8(rdram, ctrl + kCtrlHalfTurn, 0u);
            const bool bp = g_backpedal_held.load(std::memory_order_acquire);
            rdram_w8(rdram, ctrl + kCtrlWalkingBack, bp ? 1u : 0u);
            if (bp) {
                const float cur_fwd = rdram_f32(rdram, ctrl + kCtrlForwardVel);
                rdram_wf32(rdram, ctrl + kCtrlForwardVel, cur_fwd + (4.2f - cur_fwd) * 0.45f);
            }
        }
    }

    if (fp_ok) {
        g_fp_active.store(true, std::memory_order_release);
        g_fp_is_aiming = false;
        g_fp_is_sniper_scoped = false;
        jfg_sync_fov_cache(rdram, true);

        const float eye_y = jfg_compute_fp_eye_y(rdram, obj, ctrl);
        const float yaw_r = static_cast<float>(g_orbit_yaw) * kS16ToRad;
        const float fwd_fx = -std::sin(yaw_r);
        const float fwd_fz =  std::cos(yaw_r);
        float eye_x = obj_x + fwd_fx * 3.0f;
        float eye_z = obj_z + fwd_fz * 3.0f;
        float final_eye_y = eye_y;

        if (is_valid_va(orig_sp - 0x100u, 0x100u)) {
            const uint32_t scratch = (orig_sp - 0xC0u) & ~0xFu;
            const uint32_t va_look = scratch + 0x00u;
            const uint32_t va_cam_tgt = scratch + 0x10u;
            rdram_wf32(rdram, va_look + 0x00u, obj_x);
            rdram_wf32(rdram, va_look + 0x04u, eye_y);
            rdram_wf32(rdram, va_look + 0x08u, obj_z);
            rdram_wf32(rdram, va_cam_tgt + 0x00u, eye_x);
            rdram_wf32(rdram, va_cam_tgt + 0x04u, eye_y);
            rdram_wf32(rdram, va_cam_tgt + 0x08u, eye_z);

            recomp_context sub5 = saved_ctx;
            sub5.r29 = static_cast<int32_t>(scratch - 0x40u);
            sub5.r4 = static_cast<int32_t>(va_look);
            sub5.r5 = static_cast<int32_t>(va_cam_tgt);
            sub5.r6 = static_cast<int32_t>(f32_to_u32_bits(16.0f));
            level_helper_5(rdram, &sub5);

            const float cx = rdram_f32(rdram, va_cam_tgt + 0x00u);
            const float cy = rdram_f32(rdram, va_cam_tgt + 0x04u);
            const float cz = rdram_f32(rdram, va_cam_tgt + 0x08u);
            if (std::isfinite(cx) && std::isfinite(cy) && std::isfinite(cz)) {
                eye_x = cx;
                final_eye_y = std::max(eye_y - 6.0f, cy);
                eye_z = cz;
            }
        }
        *ctx = saved_ctx;

        const float hspd = std::hypot(rdram_f32(rdram, ctrl + kCtrlForwardVel),
                                      rdram_f32(rdram, ctrl + kCtrlSideVel));
        const float target_bob = std::clamp(hspd / 6.0f, 0.0f, 1.0f);
        g_fp_bob_amp += (target_bob - g_fp_bob_amp) * 0.25f;
        g_fp_bob_phase += dt_scale * (0.20f + 0.16f * g_fp_bob_amp);

        rdram_wf32(rdram, cam + kCamPosX, eye_x);
        rdram_wf32(rdram, cam + kCamPosY, final_eye_y);
        rdram_wf32(rdram, cam + kCamPosZ, eye_z);
        rdram_wf32(rdram, cam + kCamPrevX, eye_x);
        rdram_wf32(rdram, cam + kCamPrevY, final_eye_y);
        rdram_wf32(rdram, cam + kCamPrevZ, eye_z);
        rdram_wf32(rdram, cam + kCamFov, kBaseFov);
        rdram_ws16(rdram, cam + kCamRotX, g_orbit_yaw);
        rdram_ws16(rdram, cam + kCamRotY, static_cast<int16_t>(std::lround(g_orbit_pitch * kRadToS16)));
        rdram_ws16(rdram, cam + kCamRotZ, 0);
        return 1;
    }

    const uint8_t move_state = rdram_u8(rdram, ctrl + kCtrlMoveState);
    const bool crouched = (move_state == 1u || move_state == 2u);
    const bool jetpack = (rdram_s8(rdram, ctrl + kCtrlJetActive) != 0);
    const float focus_y_off = crouched ? (preset_look_y * 0.70f)
                            : jetpack  ? (preset_look_y + 6.0f)
                                       : preset_look_y;

    const float focus_x = obj_x;
    const float focus_y = obj_y + focus_y_off;
    const float focus_z = obj_z;

    /* Pull smoothly slightly closer when looking up steeply so camera skims above terrain */
    const float up_t = (g_orbit_pitch < 0.0f) ? std::clamp(-g_orbit_pitch / (-kPitchMinRad), 0.0f, 1.0f) : 0.0f;
    const float desired_dist = std::max(70.0f, preset_dist * (1.0f - 0.30f * up_t));

    const float yaw_r = static_cast<float>(g_orbit_yaw) * kS16ToRad;
    const float cos_p = std::cos(g_orbit_pitch);
    const float sin_p = std::sin(g_orbit_pitch);
    float target_x = focus_x + std::sin(yaw_r) * cos_p * desired_dist;
    float target_y = focus_y + sin_p * desired_dist;
    float target_z = focus_z - std::cos(yaw_r) * cos_p * desired_dist;

    /* Native JFG collision clamp (trackNearestIntersection + trackCylinderHeights) */
    if (is_valid_va(orig_sp - 0x100u, 0x100u)) {
        const uint32_t scratch = (orig_sp - 0xC0u) & ~0xFu;
        const uint32_t va_look = scratch + 0x00u;
        const uint32_t va_cam_tgt = scratch + 0x10u;
        rdram_wf32(rdram, va_look + 0x00u, focus_x);
        rdram_wf32(rdram, va_look + 0x04u, focus_y);
        rdram_wf32(rdram, va_look + 0x08u, focus_z);
        rdram_wf32(rdram, va_cam_tgt + 0x00u, target_x);
        rdram_wf32(rdram, va_cam_tgt + 0x04u, target_y);
        rdram_wf32(rdram, va_cam_tgt + 0x08u, target_z);

        recomp_context sub5 = saved_ctx;
        sub5.r29 = static_cast<int32_t>(scratch - 0x40u);
        sub5.r4 = static_cast<int32_t>(va_look);
        sub5.r5 = static_cast<int32_t>(va_cam_tgt);
        sub5.r6 = static_cast<int32_t>(f32_to_u32_bits(std::max(16.0f, focus_y_off)));
        level_helper_5(rdram, &sub5);

        const float cx = rdram_f32(rdram, va_cam_tgt + 0x00u);
        const float cy = rdram_f32(rdram, va_cam_tgt + 0x04u);
        const float cz = rdram_f32(rdram, va_cam_tgt + 0x08u);
        if (std::isfinite(cx) && std::isfinite(cy) && std::isfinite(cz)) {
            target_x = cx;
            target_y = cy;
            target_z = cz;
        }
    }

    *ctx = saved_ctx;

    /* Crisp snap-free orbit follow (avoid rubber-band lag during fast mouse flicks) */
    const float prev_x = rdram_f32(rdram, cam + kCamPosX);
    const float prev_y = rdram_f32(rdram, cam + kCamPosY);
    const float prev_z = rdram_f32(rdram, cam + kCamPosZ);
    const float jump_dist = std::sqrt((target_x - prev_x) * (target_x - prev_x) +
                                      (target_y - prev_y) * (target_y - prev_y) +
                                      (target_z - prev_z) * (target_z - prev_z));
    const bool snap = (smooth_cam == 0u) || !std::isfinite(jump_dist) || (jump_dist > 280.0f);
    const float alpha = snap ? 1.0f : 0.60f;
    const float final_x = prev_x + (target_x - prev_x) * alpha;
    const float final_y = prev_y + (target_y - prev_y) * alpha;
    const float final_z = prev_z + (target_z - prev_z) * alpha;

    rdram_wf32(rdram, cam + kCamPosX, final_x);
    rdram_wf32(rdram, cam + kCamPosY, final_y);
    rdram_wf32(rdram, cam + kCamPosZ, final_z);
    rdram_wf32(rdram, cam + kCamPrevX, final_x);
    rdram_wf32(rdram, cam + kCamPrevY, final_y);
    rdram_wf32(rdram, cam + kCamPrevZ, final_z);
    rdram_wf32(rdram, cam + kCamFov, kBaseFov);

    write_cam_angles_toward(rdram, cam, final_x, final_y, final_z, focus_x, focus_y, focus_z);
    return 1;
}

int jfg_hook_modern_manual_aim(uint8_t *rdram, recomp_context *ctx) {
    if (!rdram || !ctx) return 0;

    const JfgControlConfig cfg = snapshot_config();
    const JfgControlProfile prof = JfgControls_GetEffectiveProfile(&cfg);
    if (!is_modern_or_mkb(prof)) {
        g_was_aiming = false;
        return 0;
    }

    const uint32_t ctrl = static_cast<uint32_t>(ctx->r5);
    if (!is_valid_va(ctrl, 0x5D0u)) {
        return 0;
    }

    const int8_t player_id = rdram_s8(rdram, ctrl + kCtrlPlayerId);
    if (player_id != 0) {
        return 0;
    }

    if (g_overlay_open.load(std::memory_order_acquire) || JfgControls_IsMenuMode()) {
        return 0;
    }

    const recomp_context saved_ctx = *ctx;
    const uint32_t sp = static_cast<uint32_t>(saved_ctx.r29);
    const int32_t min_pitch = rdram_s32(rdram, sp + 0x10u);
    const int32_t max_pitch = rdram_s32(rdram, sp + 0x14u);
    const uint32_t out_dx_va = rdram_u32(rdram, sp + 0x18u);
    const uint32_t out_dy_va = rdram_u32(rdram, sp + 0x1Cu);
    const float dt = rdram_f32(rdram, sp + 0x20u);
    const int8_t char_slot = rdram_s8(rdram, ctrl + kCtrlCharSlot);
    const uint8_t move_state = rdram_u8(rdram, ctrl + kCtrlMoveState);
    const bool is_boss = (move_state & 0x20u) != 0u;

    /* Check if player holds Sniper Rifle (weapon 7) for zoom support */
    int32_t can_zoom = 0;
    if (rdram_u8(rdram, ctrl + kCtrlZoomDisabled) == 0u && is_valid_va(sp - 0x60u, 0x60u)) {
        recomp_context sub = saved_ctx;
        sub.r29 = static_cast<int32_t>((sp - 0x40u) & ~0xFu);
        sub.r4 = static_cast<int32_t>(player_id);
        sub.r5 = static_cast<int32_t>(char_slot);
        mainGetGameCharacter(rdram, &sub);
        const uint32_t char_state = static_cast<uint32_t>(sub.r2);
        if (is_valid_va(char_state, 0x80u) && rdram_u8(rdram, char_state + 0x70u) == kWeaponSniper) {
            can_zoom = 1;
        }
    }
    *ctx = saved_ctx;

    /* Transition from free-roam into R-aim: seed aim yaw/pitch from current orbit camera */
    if (!g_was_aiming) {
        g_was_aiming = true;
        g_stick_state = {};
        if (g_orbit_valid && !is_boss) {
            rdram_ws16(rdram, ctrl + kCtrlFacingYaw, static_cast<int16_t>(0x8000 - static_cast<int32_t>(g_orbit_yaw)));
            const int32_t seed_pitch = std::clamp(static_cast<int32_t>(std::lround(-g_orbit_pitch * kRadToS16)),
                                                  min_pitch, max_pitch);
            rdram_ws16(rdram, ctrl + kCtrlAimPitch, static_cast<int16_t>(seed_pitch));
        }
    }

    const float dt_scale = compute_dt_scale();
    JfgModernInputState mi{};
    JfgControls_ConsumeModernInput(&mi);

    float zoom_factor = std::clamp(rdram_f32(rdram, ctrl + kCtrlZoomFactor), 1.0f, 5.0f);
    if (!std::isfinite(zoom_factor) || zoom_factor < 1.0f) {
        zoom_factor = 1.0f;
    }

    if (can_zoom != 0) {
        const uint32_t mode_keys_va = rdram_u32(rdram, kAddrControlModePtr);
        const uint32_t held_keys = rdram_u32(rdram, kAddrControlKeys);
        float zoom_delta = 0.0f;
        if (is_valid_va(mode_keys_va, 0x24u)) {
            const uint32_t zoom_in_key  = rdram_u32(rdram, mode_keys_va + 0x1Cu);
            const uint32_t zoom_out_key = rdram_u32(rdram, mode_keys_va + 0x20u);
            if (held_keys & zoom_in_key)       zoom_delta += 0.14f * std::max(0.5f, dt);
            else if (held_keys & zoom_out_key) zoom_delta -= 0.14f * std::max(0.5f, dt);
        }
        if (mi.zoom_delta != 0) {
            zoom_delta += static_cast<float>(mi.zoom_delta) * 0.45f;
        }
        zoom_factor = std::clamp(zoom_factor + zoom_delta, 1.0f, 5.0f);
        rdram_wf32(rdram, ctrl + kCtrlZoomFactor, zoom_factor);
        rdram_wf32(rdram, ctrl + kCtrlZoomVel, 0.0f);
    } else {
        rdram_wf32(rdram, ctrl + kCtrlZoomVel, 0.0f);
    }

    float yaw_rad = 0.0f;
    float pitch_rad = 0.0f;
    compute_look_deltas(cfg, prof, mi, true, zoom_factor, dt_scale, g_stick_state, &yaw_rad, &pitch_rad);

    /* JFG aim signs: RIGHT -> facing_yaw DECREASES; UP -> aim_pitch INCREASES */
    int16_t facing_yaw = rdram_s16(rdram, ctrl + kCtrlFacingYaw);
    facing_yaw = static_cast<int16_t>(facing_yaw - static_cast<int32_t>(std::lround(yaw_rad * kRadToS16)));
    rdram_ws16(rdram, ctrl + kCtrlFacingYaw, facing_yaw);

    int32_t aim_pitch = static_cast<int32_t>(rdram_s16(rdram, ctrl + kCtrlAimPitch)) +
                        static_cast<int32_t>(std::lround(pitch_rad * kRadToS16));
    aim_pitch = std::clamp(aim_pitch, min_pitch, max_pitch);
    rdram_ws16(rdram, ctrl + kCtrlAimPitch, static_cast<int16_t>(aim_pitch));

    /* Keep crosshair centered with zero box-edge lag */
    rdram_wf32(rdram, ctrl + kCtrlAimTurnVx, 0.0f);
    rdram_wf32(rdram, ctrl + kCtrlAimTurnVy, 0.0f);
    if (is_valid_va(out_dx_va, 2u)) rdram_ws16(rdram, out_dx_va, 0);
    if (is_valid_va(out_dy_va, 2u)) rdram_ws16(rdram, out_dy_va, 0);

    /* Decoupled WASD / Left Stick movement while standing R-aiming or in Boss Arena */
    if (move_state == 0x0Bu) {
        const float target_fwd = -mi.move_y * kAimWalkSpeed;
        const float target_side = mi.move_x * kAimStrafeSpeed;
        const float cur_fwd = rdram_f32(rdram, ctrl + kCtrlForwardVel);
        const float cur_side = rdram_f32(rdram, ctrl + kCtrlSideVel);
        rdram_wf32(rdram, ctrl + kCtrlForwardVel, cur_fwd + (target_fwd - cur_fwd) * 0.40f);
        rdram_wf32(rdram, ctrl + kCtrlSideVel,    cur_side + (target_side - cur_side) * 0.40f);
    } else if (is_boss) {
        const float target_side = mi.move_x * kBossStrafeSpeed;
        const float cur_side = rdram_f32(rdram, ctrl + kCtrlSideVel);
        rdram_wf32(rdram, ctrl + kCtrlSideVel, cur_side + (target_side - cur_side) * 0.45f);
    }

    /* Keep orbit angles synced for seamless exit back to 3rd-person free roam */
    g_orbit_valid = true;
    g_orbit_yaw = static_cast<int16_t>(0x8000 - static_cast<int32_t>(facing_yaw));
    g_orbit_pitch = std::clamp(-static_cast<float>(aim_pitch) * kS16ToRad, kPitchMinRad, kPitchMaxRad);

    ctx->r2 = static_cast<gpr>(can_zoom);
    return 1;
}

void jfg_hook_modern_aim_camera_post(uint8_t *rdram, recomp_context *ctx) {
    if (!rdram || !ctx) return;
    const JfgControlConfig cfg = snapshot_config();
    if (!is_modern_or_mkb(JfgControls_GetEffectiveProfile(&cfg))) return;
    if (g_overlay_open.load(std::memory_order_acquire) || JfgControls_IsMenuMode()) return;

    const uint32_t ctrl = static_cast<uint32_t>(ctx->r16);
    if (!is_valid_va(ctrl, 0x5D0u)) return;
    if (rdram_s8(rdram, ctrl + kCtrlPlayerId) != 0) return;

    const uint8_t move_state = rdram_u8(rdram, ctrl + kCtrlMoveState);
    const bool is_aiming = (move_state == 0x0Bu) || (move_state == 5u) || ((move_state & 0x20u) != 0u);
    if (!is_aiming) return;

    const uint32_t cam = rdram_u32(rdram, kAddrControlCam);
    if (!is_valid_va(cam, 0x4Cu)) return;

    /* Snap camera yaw & pitch directly to player's manual aim for crisp zero-lag 1:1 mouse response */
    const int16_t facing_yaw = rdram_s16(rdram, ctrl + kCtrlFacingYaw);
    const int16_t aim_pitch = rdram_s16(rdram, ctrl + kCtrlAimPitch);
    const int16_t cam_yaw = static_cast<int16_t>(0x8000 - static_cast<int32_t>(facing_yaw));
    const int16_t cam_pitch = static_cast<int16_t>(-static_cast<int32_t>(aim_pitch));
    rdram_ws16(rdram, cam + kCamRotX, cam_yaw);
    rdram_ws16(rdram, cam + kCamRotY, cam_pitch);
    rdram_ws16(rdram, cam + kCamRotZ, 0);

    /* First-person override during R-aim / Swim-aim / Boss Arena */
    const uint32_t obj = rdram_u32(rdram, static_cast<uint32_t>(ctx->r29) + 0x20u);
    if (jfg_should_allow_fp(rdram, obj, ctrl)) {
        const float zoom = rdram_f32(rdram, ctrl + kCtrlZoomFactor);
        bool is_sniper_scoped = false;
        if (std::isfinite(zoom) && zoom > 1.35f && is_valid_va(static_cast<uint32_t>(ctx->r29) - 0x60u, 0x60u)) {
            const recomp_context saved_ctx = *ctx;
            recomp_context sub = saved_ctx;
            sub.r29 = static_cast<int32_t>((static_cast<uint32_t>(saved_ctx.r29) - 0x40u) & ~0xFu);
            sub.r4 = static_cast<int32_t>(rdram_s8(rdram, ctrl + kCtrlPlayerId));
            sub.r5 = static_cast<int32_t>(rdram_s8(rdram, ctrl + kCtrlCharSlot));
            mainGetGameCharacter(rdram, &sub);
            const uint32_t cs = static_cast<uint32_t>(sub.r2);
            if (is_valid_va(cs, 0x80u) && rdram_u8(rdram, cs + 0x70u) == kWeaponSniper) {
                is_sniper_scoped = true;
            }
            *ctx = saved_ctx;
        }
        g_fp_active.store(true, std::memory_order_release);
        g_fp_is_aiming = true;
        g_fp_is_sniper_scoped = is_sniper_scoped;
        jfg_sync_fov_cache(rdram, true);

        const float eye_y = jfg_compute_fp_eye_y(rdram, obj, ctrl);
        const float yaw_r = static_cast<float>(cam_yaw) * kS16ToRad;
        const float obj_x = rdram_f32(rdram, obj + kObjPosX);
        const float obj_z = rdram_f32(rdram, obj + kObjPosZ);
        const float eye_x = obj_x - std::sin(yaw_r) * 2.5f;
        const float eye_z = obj_z + std::cos(yaw_r) * 2.5f;
        if (std::isfinite(eye_x) && std::isfinite(eye_y) && std::isfinite(eye_z)) {
            rdram_wf32(rdram, cam + kCamPosX, eye_x);
            rdram_wf32(rdram, cam + kCamPosY, eye_y);
            rdram_wf32(rdram, cam + kCamPosZ, eye_z);
            rdram_wf32(rdram, cam + kCamPrevX, eye_x);
            rdram_wf32(rdram, cam + kCamPrevY, eye_y);
            rdram_wf32(rdram, cam + kCamPrevZ, eye_z);
        }
    }
}

int jfg_hook_modern_player_alpha(uint8_t *rdram, recomp_context *ctx) {
    if (!rdram || !ctx || !g_fp_active.load(std::memory_order_acquire)) return 0;
    const uint32_t obj = static_cast<uint32_t>(ctx->r4);
    if (!is_valid_va(obj, 0x70u)) return 0;
    if (rdram_s16(rdram, obj + kObjType) != 1) return 0;
    const uint32_t ctrl = rdram_u32(rdram, obj + kObjCtrlPtr);
    if (!is_valid_va(ctrl, 0x5D0u) || rdram_s8(rdram, ctrl + kCtrlPlayerId) != 0) return 0;
    if (g_fp_is_sniper_scoped) return 0; /* Let Sniper scope hide gun cleanly */
    ctx->r2 = 0xFF;
    return 1;
}

void jfg_hook_modern_body_mask_pre(uint8_t *rdram, recomp_context *ctx) {
    g_body_mask_emitted = false;
    if (!rdram || !ctx || !g_fp_active.load(std::memory_order_acquire)) return;
    const uint32_t obj = static_cast<uint32_t>(ctx->r17);
    if (!is_valid_va(obj, 0x70u) || rdram_s16(rdram, obj + kObjType) != 1) return;
    const uint32_t ctrl = rdram_u32(rdram, obj + kObjCtrlPtr);
    if (!is_valid_va(ctrl, 0x5D0u) || rdram_s8(rdram, ctrl + kCtrlPlayerId) != 0) return;

    uint32_t mask = 0x00000000u; /* Free-roam: hide body + hip arms; camera-space viewmodel shows hand+weapon */
    if (g_fp_is_aiming) {
        const int8_t raw_slot = rdram_s8(rdram, ctrl + kCtrlCharSlot);
        const int slot = raw_slot & 3;
        if (slot == 2) {
            mask = (raw_slot == 6) ? 0x000000C0u : 0x00018000u; /* Lupus Hover [6,7] / Base [15,16] */
        } else {
            mask = 0x000003F0u; /* Juno & Vela arms+hands [4..9] */
        }
    }
    jfg_emit_dl_mask(rdram, static_cast<uint32_t>(ctx->r16), mask);
    g_body_mask_emitted = true;
}

void jfg_hook_modern_body_mask_post(uint8_t *rdram, recomp_context *ctx) {
    if (!g_body_mask_emitted) return;
    g_body_mask_emitted = false;
    if (!rdram || !ctx) return;
    jfg_emit_dl_mask(rdram, static_cast<uint32_t>(ctx->r16), 0xFFFFFFFFu);
}

void jfg_hook_modern_viewmodel_pre(uint8_t *rdram, recomp_context *ctx) {
    g_viewmodel_swapped = false;
    if (!rdram || !ctx || !g_fp_active.load(std::memory_order_acquire)) return;
    if (g_fp_is_aiming || g_fp_is_sniper_scoped) return;

    const uint32_t obj = static_cast<uint32_t>(ctx->r17);
    const uint32_t ctrl = static_cast<uint32_t>(ctx->r24);
    if (!is_valid_va(obj, 0x70u) || !is_valid_va(ctrl, 0x5D0u)) return;
    if (rdram_s16(rdram, obj + kObjType) != 1 || rdram_s8(rdram, ctrl + kCtrlPlayerId) != 0) return;

    const uint32_t cam = rdram_u32(rdram, kAddrControlCam);
    if (!is_valid_va(cam, 0x4Cu)) return;

    const uint32_t mtx_va = ctrl + kCtrlGunMtx;
    if (!is_valid_va(mtx_va, 64u)) return;

    for (int i = 0; i < 16; i++) {
        g_saved_gun_mtx[i] = rdram_f32(rdram, mtx_va + static_cast<uint32_t>(i * 4));
    }
    g_viewmodel_ctrl_va = ctrl;
    g_viewmodel_swapped = true;

    const float s = std::clamp(
        std::sqrt(g_saved_gun_mtx[0] * g_saved_gun_mtx[0] +
                  g_saved_gun_mtx[1] * g_saved_gun_mtx[1] +
                  g_saved_gun_mtx[2] * g_saved_gun_mtx[2]),
        0.15f, 0.45f);

    const float yaw_r = static_cast<float>(rdram_s16(rdram, cam + kCamRotX)) * kS16ToRad;
    const float pitch_r = static_cast<float>(rdram_s16(rdram, cam + kCamRotY)) * kS16ToRad;
    const float cos_y = std::cos(yaw_r);
    const float sin_y = std::sin(yaw_r);
    const float cos_p = std::cos(pitch_r);
    const float sin_p = std::sin(pitch_r);

    const float fwd_x = -sin_y * cos_p;
    const float fwd_y = -sin_p;
    const float fwd_z =  cos_y * cos_p;

    const float right_x = -cos_y;
    const float right_y =  0.0f;
    const float right_z = -sin_y;

    const float up_x = -sin_y * sin_p;
    const float up_y =  cos_p;
    const float up_z =  cos_y * sin_p;

    const float cam_x = rdram_f32(rdram, cam + kCamPosX);
    const float cam_y = rdram_f32(rdram, cam + kCamPosY);
    const float cam_z = rdram_f32(rdram, cam + kCamPosZ);

    const int slot = rdram_s8(rdram, ctrl + kCtrlCharSlot) & 3;
    const float base_r = (slot == 2) ? 3.4f : 5.0f;
    const float base_d = (slot == 2) ? 4.4f : 5.8f;
    const float base_f = (slot == 2) ? 12.5f : 13.5f;

    const float bob_x = std::cos(g_fp_bob_phase * 0.5f) * 0.35f * g_fp_bob_amp;
    const float bob_y = std::fabs(std::sin(g_fp_bob_phase)) * 0.45f * g_fp_bob_amp;
    const int16_t recoil_t = rdram_s16(rdram, ctrl + kCtrlRecoilTimer);
    const float recoil_back = (recoil_t > 0) ? std::min(1.6f, static_cast<float>(recoil_t) * 0.30f) : 0.0f;

    const float tx = cam_x + right_x * (base_r + bob_x) - up_x * (base_d + bob_y) + fwd_x * (base_f - recoil_back);
    const float ty = cam_y + right_y * (base_r + bob_x) - up_y * (base_d + bob_y) + fwd_y * (base_f - recoil_back);
    const float tz = cam_z + right_z * (base_r + bob_x) - up_z * (base_d + bob_y) + fwd_z * (base_f - recoil_back);

    const float vm[16] = {
        right_x * s, right_y * s, right_z * s, 0.0f,
        up_x    * s, up_y    * s, up_z    * s, 0.0f,
       -fwd_x   * s,-fwd_y   * s,-fwd_z   * s, 0.0f,
        tx,          ty,          tz,          1.0f,
    };
    for (int i = 0; i < 16; i++) {
        rdram_wf32(rdram, mtx_va + static_cast<uint32_t>(i * 4), vm[i]);
    }
}

void jfg_hook_modern_viewmodel_post(uint8_t *rdram, recomp_context *ctx) {
    (void)ctx;
    if (!g_viewmodel_swapped) return;
    g_viewmodel_swapped = false;
    if (!rdram || !is_valid_va(g_viewmodel_ctrl_va + kCtrlGunMtx, 64u)) return;
    const uint32_t mtx_va = g_viewmodel_ctrl_va + kCtrlGunMtx;
    for (int i = 0; i < 16; i++) {
        rdram_wf32(rdram, mtx_va + static_cast<uint32_t>(i * 4), g_saved_gun_mtx[i]);
    }
}

void jfg_hook_modern_sidekick_input(uint8_t *rdram, recomp_context *ctx) {
    if (!rdram || !ctx) return;
    const JfgControlConfig cfg = snapshot_config();
    const JfgControlProfile prof = JfgControls_GetEffectiveProfile(&cfg);
    if (!is_modern_or_mkb(prof)) return;
    if (g_overlay_open.load(std::memory_order_acquire) || JfgControls_IsMenuMode()) return;

    const uint32_t ctrl = static_cast<uint32_t>(ctx->r5);
    if (!is_valid_va(ctrl, 0x5D0u)) return;
    if ((rdram_u8(rdram, ctrl + kCtrlSidekickMode) & 0x01u) == 0u) return;

    const float dt_scale = compute_dt_scale();
    JfgModernInputState mi{};
    JfgControls_ConsumeModernInput(&mi);

    if (prof == JFG_PROFILE_MKB) {
        if (g_relative_mouse_active.load(std::memory_order_acquire)) {
            const float sens = std::clamp(cfg.mouse_sensitivity, 0.20f, 3.00f);
            const float x_sign = cfg.invert_look_x ? -1.0f : 1.0f;
            const float y_sign = cfg.invert_look_y ? -1.0f : 1.0f;
            const int32_t sx = std::clamp(static_cast<int32_t>(std::lround(mi.mouse_dx * 3.5f * sens * x_sign)), -65, 65);
            const int32_t sy = std::clamp(static_cast<int32_t>(std::lround(-mi.mouse_dy * 3.5f * sens * y_sign)), -65, 65);
            if (sx != 0 || sy != 0) {
                rdram_ws32(rdram, kAddrRawStickX, sx);
                rdram_ws32(rdram, kAddrRawStickY, sy);
            }
        }
    } else {
        float yaw_rad = 0.0f, pitch_rad = 0.0f;
        JfgControls_StepTwinStickCameraVel(
            mi.right_stick_x, mi.right_stick_y,
            cfg.twin_stick_sensitivity,
            false, 1.0f,
            cfg.invert_look_x, cfg.invert_look_y,
            dt_scale,
            &g_sidekick_stick_state,
            &yaw_rad, &pitch_rad);
        if (std::fabs(mi.right_stick_x) > 0.01f || std::fabs(mi.right_stick_y) > 0.01f) {
            const float x_sign = cfg.invert_look_x ? -1.0f : 1.0f;
            const float y_sign = cfg.invert_look_y ? -1.0f : 1.0f;
            const int32_t sx = std::clamp(static_cast<int32_t>(std::lround(mi.right_stick_x * 65.0f * x_sign)), -65, 65);
            const int32_t sy = std::clamp(static_cast<int32_t>(std::lround(mi.right_stick_y * 65.0f * y_sign)), -65, 65);
            rdram_ws32(rdram, kAddrRawStickX, sx);
            rdram_ws32(rdram, kAddrRawStickY, sy);
        }
    }
}

void jfg_hook_front_draw_obj_pre(uint8_t *rdram, recomp_context *ctx) {
    g_pause_border_marked = false;
    if (!rdram || !ctx) return;
    if (rdram_u8(rdram, kAddrPauseMode) == 0u) return;

    const uint32_t slot_idx = static_cast<uint32_t>(ctx->r4);
    if (slot_idx > 255u) return;
    const uint32_t obj_va = kAddrFrontObjs + (slot_idx << 5u);
    if (!is_valid_va(obj_va, 0x20u)) return;
    const uint16_t def_idx = static_cast<uint16_t>(rdram_s16(rdram, obj_va + 0x06u));

    if (slot_idx == 0x1Fu || def_idx == 0x65u) {
        const uint32_t dl_va = rdram_u32(rdram, kAddrFrontDlPtr);
        if (is_valid_va(dl_va, 8u)) {
            const uint32_t w1 = 1u | (static_cast<uint32_t>(def_idx) << 8u) | ((slot_idx & 0x7Fu) << 24u);
            rdram_w32(rdram, dl_va + 0u, kGbiNoOpPauseBorderTag);
            rdram_w32(rdram, dl_va + 4u, w1);
            rdram_w32(rdram, kAddrFrontDlPtr, dl_va + 8u);
            g_pause_border_marked = true;
        }
    }
}

void jfg_hook_front_draw_obj_post(uint8_t *rdram, recomp_context *ctx) {
    (void)ctx;
    if (!g_pause_border_marked) return;
    g_pause_border_marked = false;
    if (!rdram) return;
    const uint32_t dl_va = rdram_u32(rdram, kAddrFrontDlPtr);
    if (is_valid_va(dl_va, 8u)) {
        rdram_w32(rdram, dl_va + 0u, kGbiNoOpPauseBorderTag);
        rdram_w32(rdram, dl_va + 4u, 0u);
        rdram_w32(rdram, kAddrFrontDlPtr, dl_va + 8u);
    }
}

void jfg_hook_front_instruments_pre(uint8_t *rdram, recomp_context *ctx) {
    (void)ctx;
    g_hud_marked = false;
    if (!rdram) return;
    if (rdram_u8(rdram, kAddrPauseMode) != 0u) return;
    if (rdram_u8(rdram, kAddrPlayerCount) > 1u) return;
    if (!g_in_gameplay.load(std::memory_order_acquire)) return;
    const uint32_t dl_va = rdram_u32(rdram, kAddrFrontDlPtr);
    if (is_valid_va(dl_va, 8u)) {
        rdram_w32(rdram, dl_va + 0u, kGbiNoOpHudTag);
        rdram_w32(rdram, dl_va + 4u, 1u);
        rdram_w32(rdram, kAddrFrontDlPtr, dl_va + 8u);
        g_hud_marked = true;
    }
}

void jfg_hook_front_instruments_post(uint8_t *rdram, recomp_context *ctx) {
    (void)ctx;
    if (!g_hud_marked) return;
    g_hud_marked = false;
    if (!rdram) return;
    const uint32_t dl_va = rdram_u32(rdram, kAddrFrontDlPtr);
    if (is_valid_va(dl_va, 8u)) {
        rdram_w32(rdram, dl_va + 0u, kGbiNoOpHudTag);
        rdram_w32(rdram, dl_va + 4u, 0u);
        rdram_w32(rdram, kAddrFrontDlPtr, dl_va + 8u);
    }
}

} /* extern "C" */
