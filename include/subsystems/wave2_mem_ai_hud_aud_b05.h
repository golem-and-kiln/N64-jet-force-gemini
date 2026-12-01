#ifndef SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B05_H
#define SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B05_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/render.h"

#define JFG_NIGHT_VISION_MAX_STEPS      0x21
#define JFG_NIGHT_VISION_INIT_STEPS     0x20
#define JFG_NIGHT_VISION_TEXT_X         0x28
#define JFG_NIGHT_VISION_TEXT_START_Y   0xC8
#define JFG_NIGHT_VISION_TEXT_STEP_Y    6
#define JFG_NIGHT_VISION_TEXT_ROWS      3
#define JFG_NIGHT_VISION_TEXT_BITS      8

#define JFG_MAX_SCREEN_EFFECTS          4
#define JFG_CPU_TEX_SLOTS               4

#define JFG_GFX_DL_CALL                 0x06000000U
#define JFG_GFX_DL_PHYS_7_CMDS          0x07060030U
#define JFG_GFX_SETCOMBINE              0xFC000000U
#define JFG_GFX_SETPRIMCOLOR            0xFA000000U
#define JFG_GFX_SETENVCOLOR             0xFB000000U
#define JFG_GFX_FILLRECT                0xF6000000U
#define JFG_GFX_TEXRECT                 0xE4000000U
#define JFG_GFX_TEXRECT_COORD           0xB3000000U
#define JFG_GFX_TEXRECT_DELTA           0xB2000000U
#define JFG_GFX_TEXRECT_DELTA_1X        0x04000400U
#define JFG_GFX_RIPPLE_COMBINE_W0       0xFCFFFFFFU
#define JFG_GFX_RIPPLE_COMBINE_W1       0xFFFDF6FBU

#define JFG_VI_MODE_HI_RES_A            2
#define JFG_VI_MODE_HI_RES_B            3

/* Level descriptor prefix exposing the water/ripple intensity byte at 0xF6. */
typedef struct JfgLevelRippleHeader {
    u8 pad_00[0xF6];
    u8 ripple_intensity;
} JfgLevelRippleHeader;

STATIC_ASSERT(offsetof(JfgLevelRippleHeader, ripple_intensity) == 0xF6,
              "JfgLevelRippleHeader.ripple_intensity offset mismatch");

/* Queued screen-space framebuffer effect entry (20 bytes per slot at gEngineStateVar_519). */
typedef struct JfgScreenEffectEntry {
    s32 src_fb;
    s16 src_w;
    s16 src_h;
    s16 dst_x0;
    s16 dst_y0;
    s16 dst_x1;
    s16 dst_y1;
    s32 prim_color;
} JfgScreenEffectEntry;

STATIC_ASSERT(sizeof(JfgScreenEffectEntry) == 0x14,
              "JfgScreenEffectEntry must be 20 bytes");
STATIC_ASSERT(offsetof(JfgScreenEffectEntry, prim_color) == 0x10,
              "JfgScreenEffectEntry.prim_color offset mismatch");

/* CPU-generated texture descriptor header passed to fxCpuTextureRequired. */
typedef struct JfgCpuTextureDesc {
    u8 width;
    u8 height;
} JfgCpuTextureDesc;

STATIC_ASSERT(sizeof(JfgCpuTextureDesc) == 2,
              "JfgCpuTextureDesc must be 2 bytes");

typedef void (*JfgCpuTexCallback)(s32 slot, OpaquePtr tex_desc, s32 is_init);

static inline void jfgGfxEmitCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr cmd_raw = *dl_cursor;
    JfgGfxCommand *cmd = cmd_raw;

    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline void jfgGfxEmitDlCall(BytePtr *dl_cursor, const void *target_dl) {
    jfgGfxEmitCmd(dl_cursor, JFG_GFX_DL_CALL, (u32)(uintptr_t)target_dl);
}

static inline u32 jfgGfxPhysAddr(const void *ptr) {
    u32 virt_addr = (u32)(uintptr_t)ptr;
    return virt_addr + 0x80000000U;
}

static inline s32 jfgOpaqueToWord(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline u32 jfgColorArgToWord(const s32 *color_arg) {
    return (u32)(uintptr_t)color_arg;
}

static inline s32 *jfgWordToColorArg(s32 color_word) {
    return (s32 *)(uintptr_t)(u32)color_word;
}

static inline s32 *jfgCpuTexSlotsA(void) {
    return &CpuTexSpaceA;
}

static inline s32 *jfgCpuTexSlotsB(void) {
    return &CpuTexSpaceB;
}

static inline s32 *jfgCpuTexSlotDescs(void) {
    return &gEngineStateVar_521;
}

static inline s32 *jfgCpuTexSlotCallbacks(void) {
    return &gEngineDataVar_465;
}

static inline u8 *jfgCpuTexTrapFlagAtEnd(s32 slot_idx) {
    u8 *tail_flag = &gEngineStateVar_533;
    return &tail_flag[slot_idx - (JFG_CPU_TEX_SLOTS - 1)];
}

static inline s32 jfgIsTrapDanglingJumpSlot(s32 fn_word) {
    uintptr_t trap_addr = 0;
    s32 (*fn)(OpaquePtr, s32 *, f32) = TrapDanglingJump;

    STATIC_ASSERT(sizeof(trap_addr) == sizeof(fn),
                  "uintptr_t and function pointer must match size");
    memcpy(&trap_addr, &fn, sizeof(trap_addr));
    return (uintptr_t)(u32)fn_word == trap_addr;
}

static inline s32 jfgTrapDanglingJumpSlotWord(void) {
    uintptr_t trap_addr = 0;
    s32 (*fn)(OpaquePtr, s32 *, f32) = TrapDanglingJump;

    STATIC_ASSERT(sizeof(trap_addr) == sizeof(fn),
                  "uintptr_t and function pointer must match size");
    memcpy(&trap_addr, &fn, sizeof(trap_addr));
    return (s32)(u32)trap_addr;
}

static inline void jfgInvokeCpuTexCallback(s32 fn_word, s32 slot, s32 desc_word, s32 is_init) {
    uintptr_t fn_addr = (uintptr_t)(u32)fn_word;
    JfgCpuTexCallback fn = NULL;
    OpaquePtr desc_ptr = (OpaquePtr)(uintptr_t)(u32)desc_word;

    STATIC_ASSERT(sizeof(fn_addr) == sizeof(fn),
                  "uintptr_t and function pointer must match size");
    memcpy(&fn, &fn_addr, sizeof(fn));
    fn(slot, desc_ptr, is_init);
}

#endif /* SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B05_H */
