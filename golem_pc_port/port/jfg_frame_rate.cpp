#include "recomp.h"
#include "librecomp_funcs.h"
#include "rt64_context.hpp"
#include <ultramodern/ultramodern.hpp>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <thread>

extern "C" {
void osViBlack_recomp(uint8_t *rdram, recomp_context *ctx);
void osRecvMesg_recomp(uint8_t *rdram, recomp_context *ctx);
void osViSwapBuffer_recomp(uint8_t *rdram, recomp_context *ctx);
void render_helper_3(uint8_t *rdram, recomp_context *ctx);
}

namespace {

std::atomic<int> g_target_fps{60};

std::atomic<uint32_t> g_retraces{0};
std::atomic<uint32_t> g_swap_retrace{0};
std::atomic<uint32_t> g_swap_screens{0};
std::atomic<uint32_t> g_swap_draw_fb{0};
std::atomic<bool> g_swap_pending{false};

uint32_t g_squad_frames = 0;
bool g_squad_runs = true;

inline bool is_60fps(void) {
    const int fps = g_target_fps.load(std::memory_order_acquire);
    return (fps == 0 || fps >= 60);
}

inline bool valid_ptr(uint32_t p) {
    return (p >= 0x80000000u && p < 0x80800000u && (p & 3u) == 0u);
}

inline uint32_t rd32(uint8_t *rdram, uint32_t addr) {
    return static_cast<uint32_t>(MEM_W(0, static_cast<int32_t>(addr)));
}

inline uint8_t rd8(uint8_t *rdram, uint32_t addr) {
    return rdram[(addr - 0x80000000u) ^ 3u];
}

inline void wr8(uint8_t *rdram, uint32_t addr, uint8_t val) {
    rdram[(addr - 0x80000000u) ^ 3u] = val;
}

inline int16_t rd16_s(uint8_t *rdram, uint32_t addr) {
    return static_cast<int16_t>(MEM_H(0, static_cast<int32_t>(addr)));
}

uint32_t call_game(uint8_t *rdram,
                   void (*func)(uint8_t *, recomp_context *),
                   recomp_context *ctx,
                   std::initializer_list<uint32_t> args) {
    recomp_context saved = *ctx;
    ctx->r29 = static_cast<gpr>(static_cast<int32_t>((static_cast<uint32_t>(ctx->r29) - 0x100u) & ~0xFu));
    gpr *reg[4] = { &ctx->r4, &ctx->r5, &ctx->r6, &ctx->r7 };
    int i = 0;
    for (uint32_t a : args) {
        if (i < 4) {
            *reg[i] = static_cast<gpr>(static_cast<int32_t>(a));
        } else {
            MEM_W(i * 4, ctx->r29) = static_cast<int32_t>(a);
        }
        i++;
    }
    func(rdram, ctx);
    const uint32_t ret = static_cast<uint32_t>(ctx->r2);
    *ctx = saved;
    return ret;
}

void squad_cadence_next_tick(uint32_t frames) {
    const uint32_t tick_frames = std::max<uint32_t>(frames, 1u);
    if (g_squad_runs) {
        g_squad_frames = 0;
    }
    g_squad_frames += tick_frames;
    g_squad_runs = (!is_60fps()) || (g_squad_frames >= 2u);
}

} // namespace

extern "C" {

void JfgShims_SetTargetFps(int fps) {
    g_target_fps.store(fps, std::memory_order_release);
}

void JfgFrameRate_Tick30FpsRecovery(uint8_t *rdram) {
    if (!rdram || is_60fps()) {
        return;
    }
    constexpr uint32_t ADDR_currentLevel = 0x800A323Cu;
    constexpr uint32_t ADDR_gVideoDeltaTime = 0x800FECACu;
    constexpr uint32_t ADDR_gVideoDeltaCounter = 0x800FECABu;
    constexpr uint32_t ADDR_runInOneFrame = 0x800FECCCu;

    static int ticks_at_20 = 0;
    static int wait_ticks = 45;
    static int held_ticks = 0;
    static bool trying = false;
    static int level_seen = -1;

    const int level_now = static_cast<int>(rd16_s(rdram, ADDR_currentLevel));
    if (level_now != level_seen) {
        level_seen = level_now;
        wait_ticks = 45;
    }

    const uint8_t delta = rd8(rdram, ADDR_gVideoDeltaTime);
    if (rd32(rdram, ADDR_runInOneFrame) != 0u || (delta != 2u && delta != 3u)) {
        ticks_at_20 = 0;
        trying = false;
        return;
    }

    if (delta == 3u) {
        if (trying) {
            trying = false;
            wait_ticks = std::min(wait_ticks * 2, 600);
        }
        if (++ticks_at_20 >= wait_ticks && rd8(rdram, ADDR_gVideoDeltaCounter) == 0u) {
            ticks_at_20 = 0;
            trying = true;
            held_ticks = 0;
            wr8(rdram, ADDR_gVideoDeltaTime, 2u);
            wr8(rdram, ADDR_gVideoDeltaCounter, 0u);
        }
    } else {
        ticks_at_20 = 0;
        if (trying && ++held_ticks >= 30) {
            trying = false;
            wait_ticks = 45;
        }
    }
}

void jfg_hook_sc_retrace(uint8_t *rdram, recomp_context *ctx) {
    g_retraces.fetch_add(1, std::memory_order_acq_rel);
    if (!rdram || !ctx || !is_60fps()) {
        return;
    }
    const uint32_t sc = static_cast<uint32_t>(ctx->r4);
    if (valid_ptr(sc)) {
        MEM_W(0x300, static_cast<int32_t>(sc)) = MEM_W(0x300, static_cast<int32_t>(sc)) + 1;
    }
}

int jfg_hook_sc_task_ready(uint8_t *rdram, recomp_context *ctx) {
    (void)rdram;
    if (!ctx) {
        return 0;
    }
    if (!is_60fps()) {
        g_swap_pending.store(false, std::memory_order_release);
        return 0;
    }
    if (ctx->r4 == 0) {
        ctx->r2 = 0;
        return 1;
    }
    if (!g_swap_pending.load(std::memory_order_acquire) || ultramodern::get_speed_multiplier() > 1u) {
        g_swap_pending.store(false, std::memory_order_release);
        ctx->r2 = ctx->r4;
        return 1;
    }
    if (g_retraces.load(std::memory_order_acquire) == g_swap_retrace.load(std::memory_order_acquire)) {
        ctx->r2 = 0;
        return 1;
    }
    const uint32_t screens = g_swap_screens.load(std::memory_order_acquire);
    const uint32_t fb = g_swap_draw_fb.load(std::memory_order_acquire);
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(4);
    while (!(JfgRenderer_GetScreenUpdates() != screens && JfgRenderer_GetScreenFb() == fb)) {
        if (std::chrono::steady_clock::now() > deadline) {
            break;
        }
        std::this_thread::yield();
    }
    g_swap_pending.store(false, std::memory_order_release);
    ctx->r2 = ctx->r4;
    return 1;
}

int jfg_hook_vi_frame_sync(uint8_t *rdram, recomp_context *ctx) {
    if (!rdram || !ctx) {
        return 0;
    }
    if (!is_60fps()) {
        g_squad_runs = true;
        g_squad_frames = 0;
        return 0;
    }

    constexpr uint32_t ADDR_gVideoMesgQueue = 0x800FEB80u;
    constexpr uint32_t ADDR_sBlackScreenTimer = 0x800FECA9u;
    constexpr uint32_t ADDR_gSkipVideoDeltaAdjust = 0x800FECADu;
    constexpr uint32_t ADDR_currentScreen = 0x800FECB0u;
    constexpr uint32_t ADDR_otherScreen = 0x800FECB8u;

    const int32_t mesg_arg = static_cast<int32_t>(ctx->r4);
    const uint8_t black = rd8(rdram, ADDR_sBlackScreenTimer);
    if (black != 0u) {
        wr8(rdram, ADDR_sBlackScreenTimer, static_cast<uint8_t>(black - 1u));
        if (black == 1u) {
            call_game(rdram, osViBlack_recomp, ctx, { 0u });
        }
    }
    if (mesg_arg != 8) {
        call_game(rdram, render_helper_3, ctx, {});
    }

    uint32_t frames = 0;
    while (static_cast<int32_t>(call_game(rdram, osRecvMesg_recomp, ctx, { ADDR_gVideoMesgQueue, 0u, 0u })) != -1) {
        frames++;
    }
    if (frames == 0u) {
        call_game(rdram, osRecvMesg_recomp, ctx, { ADDR_gVideoMesgQueue, 0u, 1u });
        frames = 1u;
    }

    call_game(rdram, osViSwapBuffer_recomp, ctx, { rd32(rdram, ADDR_otherScreen) });

    g_swap_retrace.store(g_retraces.load(std::memory_order_acquire), std::memory_order_release);
    g_swap_screens.store(JfgRenderer_GetScreenUpdates(), std::memory_order_release);
    g_swap_draw_fb.store(rd32(rdram, ADDR_currentScreen) & 0x1FFFFFFFu, std::memory_order_release);
    g_swap_pending.store(true, std::memory_order_release);

    wr8(rdram, ADDR_gSkipVideoDeltaAdjust, 0u);
    squad_cadence_next_tick(frames);
    ctx->r2 = static_cast<gpr>(static_cast<int32_t>(frames));
    return 1;
}

void jfg_hook_obj_do_frees(uint8_t *rdram, recomp_context *ctx) {
    (void)ctx;
    if (!rdram || !is_60fps()) {
        return;
    }
    const int count = static_cast<int32_t>(rd32(rdram, 0x800FE9F0u));
    const uint32_t list = rd32(rdram, 0x800A38E4u);
    if (count <= 0 || count > 256 || !valid_ptr(list)) {
        return;
    }
    for (int i = 0; i < count; i++) {
        const uint32_t squadron = rd32(rdram, list + 4u * static_cast<uint32_t>(i));
        if (!valid_ptr(squadron)) {
            continue;
        }
        const uint32_t data = rd32(rdram, squadron + 0x68u);
        if (!valid_ptr(data)) {
            continue;
        }
        int length = 0;
        bool whole = true;
        for (uint32_t member = rd32(rdram, data + 0x58u); member != 0u; length++) {
            if (length >= 255 || !valid_ptr(member)) {
                whole = false;
                break;
            }
            const uint32_t mdata = rd32(rdram, member + 0x68u);
            if (!valid_ptr(mdata)) {
                whole = false;
                break;
            }
            member = rd32(rdram, mdata + 0x28u);
        }
        if (whole && length > static_cast<int>(rd8(rdram, data))) {
            wr8(rdram, data, static_cast<uint8_t>(length));
        }
    }
}

int jfg_hook_dAngle(uint8_t *rdram, recomp_context *ctx) {
    (void)rdram;
    if (!ctx || !is_60fps()) {
        return 0;
    }
    const int16_t angle = static_cast<int16_t>(static_cast<uint32_t>(ctx->r4));
    const int32_t target = static_cast<int32_t>(ctx->r5);
    const uint32_t t_bits = static_cast<uint32_t>(ctx->r6);
    float t = 0.0f;
    std::memcpy(&t, &t_bits, sizeof(t));

    int32_t diff = (target - static_cast<int32_t>(angle)) & 0xFFFF;
    const int32_t back = (static_cast<int32_t>(angle) - target) & 0xFFFF;
    if (back < diff) {
        diff = -back;
    }
    int32_t step = static_cast<int32_t>(static_cast<float>(diff) * t);
    if (step == 0 && diff != 0 && t > 0.0f) {
        step = (diff > 0) ? 1 : -1;
    }
    ctx->r2 = static_cast<gpr>(static_cast<int32_t>(static_cast<int16_t>(angle + step)));
    return 1;
}

int jfg_hook_squad_cadence_a1(uint8_t *rdram, recomp_context *ctx) {
    (void)rdram;
    if (!ctx || !is_60fps()) {
        return 0;
    }
    if (!g_squad_runs) {
        return 1;
    }
    ctx->r5 = static_cast<gpr>(static_cast<int32_t>(g_squad_frames));
    return 0;
}

int jfg_hook_squad_cadence_a0(uint8_t *rdram, recomp_context *ctx) {
    (void)rdram;
    if (!ctx || !is_60fps()) {
        return 0;
    }
    if (!g_squad_runs) {
        ctx->r2 = 0;
        return 1;
    }
    ctx->r4 = static_cast<gpr>(static_cast<int32_t>(g_squad_frames));
    return 0;
}

void jfg_hook_menu_frame_tick_entry(uint8_t *rdram, recomp_context *ctx) {
    (void)rdram;
    if (!ctx) return;
    const int32_t dt = static_cast<int32_t>(ctx->r4);
    /* On N64 (20fps) frontMenuFrameTick runs with dt=3; at 60fps (dt=1) its quadratic height step
     * (height_dir * dt^2) stalls 3x slower and the full multi-stage border transition takes ~3s.
     * Stepping with dt=3 (the exact N64-tested delta) at 60Hz keeps open/close crisp (~0.6s) and smooth. */
    if (dt > 0 && dt < 3) {
        ctx->r4 = static_cast<gpr>(3);
    }
}

} /* extern "C" */
