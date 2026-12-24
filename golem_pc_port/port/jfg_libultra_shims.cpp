#include "recomp.h"
#include "librecomp_funcs.h"
#include "port/savestate.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>

extern "C" {

static std::atomic<bool> g_jfg_widescreen{true};
static std::atomic<float> g_jfg_user_fov{60.0f};

void jfg_host_set_fov(float fov_y) {
    g_jfg_user_fov.store(std::clamp(fov_y, 45.0f, 90.0f), std::memory_order_relaxed);
}

extern "C" bool JfgModernCamera_IsFirstPersonActive(void);

void jfg_hook_gu_perspective_fov(uint8_t *rdram, recomp_context *ctx) {
    if (!ctx) return;
    const float user_fov = g_jfg_user_fov.load(std::memory_order_relaxed);
    if (std::fabs(user_fov - 60.0f) >= 0.05f) {
        const uint32_t raw_bits = static_cast<uint32_t>(ctx->r6);
        float orig_fov = 0.0f;
        std::memcpy(&orig_fov, &raw_bits, sizeof(orig_fov));
        if (std::isfinite(orig_fov) && orig_fov >= 15.0f && orig_fov <= 110.0f) {
            const float eff_fov = std::clamp(orig_fov * (user_fov / 60.0f), 15.0f, 115.0f);
            uint32_t out_bits = 0u;
            std::memcpy(&out_bits, &eff_fov, sizeof(out_bits));
            ctx->r6 = static_cast<int32_t>(out_bits);
        }
    }
    if (rdram && JfgModernCamera_IsFirstPersonActive()) {
        const uint32_t near_bits = static_cast<uint32_t>(MEM_W(0x10, ctx->r29));
        float near_val = 0.0f;
        std::memcpy(&near_val, &near_bits, sizeof(near_val));
        if (std::isfinite(near_val) && near_val > 2.5f) {
            const float fp_near = 2.5f;
            uint32_t fp_bits = 0u;
            std::memcpy(&fp_bits, &fp_near, sizeof(fp_bits));
            MEM_W(0x10, ctx->r29) = static_cast<int32_t>(fp_bits);
        }
    }
}

void JfgShims_SetWidescreen(bool widescreen) {
    g_jfg_widescreen.store(widescreen);
}

void JfgFrameRate_Tick30FpsRecovery(uint8_t *rdram);
void osSendMesg_recomp(uint8_t *rdram, recomp_context *ctx);

void jfg_hook_poll_savestate(uint8_t *rdram, recomp_context *ctx) {
    if (rdram != nullptr) {
        JfgFrameRate_Tick30FpsRecovery(rdram);

        /* Normalize JFG's CRT anamorphic/letterbox bit (gEngineStateVar_361 & 1) unconditionally
         * because RT64 always uses {0,0,1,1} VI viewRectangle ignoring VI_Y_SCALE = 240/180. */
        if ((rdram[0x000FECA8u ^ 3u] & 1u) != 0u) {
            rdram[0x000FECA8u ^ 3u] &= static_cast<uint8_t>(~1u);
            MEM_W(0, static_cast<int32_t>(0x800FB078u)) = 0; /* invalidate cached gEngineStateVar_224 */
        }
    }
    JfgSaveState_PollPending(rdram, ctx ? static_cast<uint32_t>(ctx->r29) : 0u);
}

namespace {
static uint8_t g_cic6105_response[16] = {0};

static void compute_cic6105_response(const uint8_t challenge[16], uint8_t out[16]) {
    static const uint8_t lut0[16] = {
        0x4, 0x7, 0xA, 0x7, 0xE, 0x5, 0xE, 0x1,
        0xC, 0xF, 0x8, 0xF, 0x6, 0x3, 0x6, 0x9
    };
    static const uint8_t lut1[16] = {
        0x4, 0x1, 0xA, 0x7, 0xE, 0x5, 0xE, 0x1,
        0xC, 0x9, 0x8, 0x5, 0x6, 0x3, 0xC, 0x9
    };

    uint8_t nib_in[30] = {0};
    for (int i = 0; i < 15; i++) {
        nib_in[2 * i] = static_cast<uint8_t>((challenge[i] >> 4) & 0xFu);
        nib_in[2 * i + 1] = static_cast<uint8_t>(challenge[i] & 0xFu);
    }

    uint8_t key = 0xB;
    const uint8_t *lut = lut0;
    uint8_t nib_out[30] = {0};

    for (int i = 0; i < 30; i++) {
        const uint8_t c = static_cast<uint8_t>((key + 5u * nib_in[i]) & 0xFu);
        nib_out[i] = c;
        key = lut[c];
        const int sgn = (c >> 3) & 1;
        const int mag = (sgn ? (~c) : c) & 7;
        int mod = (mag % 3 == 1) ? sgn : (1 - sgn);
        if (lut == lut1 && (c == 1 || c == 9)) {
            mod = 1;
        }
        if (lut == lut1 && (c == 11 || c == 14)) {
            mod = 0;
        }
        lut = mod ? lut1 : lut0;
    }

    for (int i = 0; i < 15; i++) {
        out[i] = static_cast<uint8_t>((nib_out[2 * i] << 4) | nib_out[2 * i + 1]);
    }
    out[15] = 0;
}
} // namespace

/* CIC-6105 anti-tamper / RAM & Cart hardware verification shims -> pass cleanly */
void osBootRamTest1_6105(uint8_t *rdram, recomp_context *ctx)   { (void)rdram; ctx->r2 = 1; }
void osBootRamTest2_6105(uint8_t *rdram, recomp_context *ctx)   { (void)rdram; ctx->r2 = 1; }
void osCartDmaTest3_6105(uint8_t *rdram, recomp_context *ctx)   { (void)rdram; ctx->r2 = 1; }
void osCartDmaTest4_6105(uint8_t *rdram, recomp_context *ctx)   { (void)rdram; ctx->r2 = 1; }
void osCartTest3_6105(uint8_t *rdram, recomp_context *ctx)      { (void)rdram; ctx->r2 = 1; }
void osCartTest4_6105(uint8_t *rdram, recomp_context *ctx)      { (void)rdram; ctx->r2 = 1; }
void osRamTest3_6105(uint8_t *rdram, recomp_context *ctx)       { (void)rdram; ctx->r2 = 1; }
void osRamTest4_6105(uint8_t *rdram, recomp_context *ctx)       { (void)rdram; ctx->r2 = 1; }

void osCic6105SendData(uint8_t *rdram, recomp_context *ctx) {
    const gpr challenge_ptr = (gpr)(int32_t)ctx->r4;
    const gpr mq = (gpr)(int32_t)ctx->r5;
    if (challenge_ptr != 0) {
        uint8_t challenge[16] = {0};
        for (int i = 0; i < 16; i++) {
            challenge[i] = MEM_BU(i, challenge_ptr);
        }
        compute_cic6105_response(challenge, g_cic6105_response);
    }
    if (mq != 0) {
        ctx->r4 = mq;
        ctx->r5 = 0;
        ctx->r6 = 0;
        osSendMesg_recomp(rdram, ctx);
    }
    ctx->r2 = 0;
}

void osCic6105StartGetData(uint8_t *rdram, recomp_context *ctx) {
    const gpr mq = (gpr)(int32_t)ctx->r4;
    if (mq != 0) {
        ctx->r4 = mq;
        ctx->r5 = 0;
        ctx->r6 = 0;
        osSendMesg_recomp(rdram, ctx);
    }
    ctx->r2 = 0;
}

void osCic6105GetReadData(uint8_t *rdram, recomp_context *ctx) {
    const gpr dst = (gpr)(int32_t)ctx->r4;
    if (dst != 0) {
        for (int i = 0; i < 16; i++) {
            MEM_B(i, dst) = static_cast<int8_t>(g_cic6105_response[i]);
        }
    }
    ctx->r2 = 0;
}

/* Additional internal libultra routines referenced by ROM helpers and mapped by N64Recomp */
void __osSpSetStatus_recomp(uint8_t *rdram, recomp_context *ctx)          { (void)rdram; ctx->r2 = 0; }
void __osSiGetAccess_recomp(uint8_t *rdram, recomp_context *ctx)          { (void)rdram; ctx->r2 = 0; }
void __osSiRelAccess_recomp(uint8_t *rdram, recomp_context *ctx)          { (void)rdram; ctx->r2 = 0; }
void __osViGetCurrentContext_recomp(uint8_t *rdram, recomp_context *ctx)  { (void)rdram; ctx->r2 = 0; }
void __osViSwapContext_recomp(uint8_t *rdram, recomp_context *ctx)        { (void)rdram; ctx->r2 = 0; }
void __osTimerInterrupt_recomp(uint8_t *rdram, recomp_context *ctx)       { (void)rdram; ctx->r2 = 0; }

void __osContAddressCrc_recomp(uint8_t *rdram, recomp_context *ctx) {
    (void)rdram;
    uint32_t temp = 0;
    uint32_t addr = static_cast<uint32_t>(ctx->r4);
    for (int i = 0; i < 11; i++) {
        temp = (temp << 1) ^ (((temp & 0x10u) ? 0x15u : 0u) ^ ((addr & 0x400u) ? 0x15u : 0u));
        addr <<= 1;
    }
    ctx->r2 = temp & 0x1Fu;
}

void __osPfsGetStatus_recomp(uint8_t *rdram, recomp_context *ctx)         { (void)rdram; ctx->r2 = 1; }
void __osGetId_recomp(uint8_t *rdram, recomp_context *ctx)                { (void)rdram; ctx->r2 = 1; }
void __osPfsSelectBank_recomp(uint8_t *rdram, recomp_context *ctx)        { (void)rdram; ctx->r2 = 1; }
void __osPfsRWInode_recomp(uint8_t *rdram, recomp_context *ctx)           { (void)rdram; ctx->r2 = 1; }
void __osContRamRead_recomp(uint8_t *rdram, recomp_context *ctx)          { (void)rdram; ctx->r2 = 1; }
void __osContRamWrite_recomp(uint8_t *rdram, recomp_context *ctx)         { (void)rdram; ctx->r2 = 1; }

} /* extern "C" */
