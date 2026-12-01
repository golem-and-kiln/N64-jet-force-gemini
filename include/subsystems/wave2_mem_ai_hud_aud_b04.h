#ifndef SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B04_H
#define SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B04_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/render.h"
#include "types/jfg_engine_structs.h"

/* Display list command opcodes and constants for wake/ripple rendering and FX buffers. */
#define JFG_GFX_CMD_VTX                 0x04000000U
#define JFG_GFX_CMD_TRI                 0x05000000U
#define JFG_GFX_SETPRIMCOLOR            0xFA000000U
#define JFG_GFX_SETENVCOLOR             0xFB000000U
#define JFG_GFX_WAKE_RIPPLE_DL_CMD      0x07020010U
#define JFG_GFX_WAKE_RIPPLE_TRI_CMD     0x05110020U
#define JFG_WAKE_RIPPLE_DL_SEG_ADDR     0x000A6958U

#define JFG_WAKE_TRAIL_FLAG_SPAWNING    0x02U
#define JFG_WAKE_NODE_FLAG_SEG_START    0x80U
#define JFG_WAKE_NODE_ALPHA_MASK        0x7FU
#define JFG_WAKE_TEX_FLAG_ALPHA_FRAME   0x40
#define JFG_WAKE_MAX_VTX_CHUNK_TRIS     16
#define JFG_WAKE_MAX_CACHE_VERTS        17

#define JFG_FX_ALLOC_SIZE               0x580
#define JFG_FX_ALLOC_TAG                0xFFFF00FFU
#define JFG_FX_STRIDE_TRAIL_A           0x100
#define JFG_FX_STRIDE_TRAIL_B           0xA0
#define JFG_FX_STRIDE_PARTICLE          0xC0

/* Digital HUD number queue and RGBA5551 framebuffer overlay constants. */
#define JFG_DIGITAL_QUEUE_CAP           0x94
#define JFG_DIGITAL_QUEUE_STRIDE_BYTES  0x4A0
#define JFG_DIGITAL_BITMAP_ROWS         17
#define JFG_DIGITAL_GLYPH_COLS          9
#define JFG_DIGITAL_GLYPH_ADVANCE_X     10
#define JFG_DIGITAL_GLYPH_MINUS_IDX     10
#define JFG_DIGITAL_GLYPH_SPACE_IDX     11

#define JFG_DIGITAL_CMD_NUMBER          0x0E
#define JFG_DIGITAL_CMD_RED_FLAG        0x10

#define JFG_RGBA5551_GREEN_MASK         0x07C0U
#define JFG_RGBA5551_GREEN_SHIFT        6
#define JFG_RGBA5551_RED_MASK           0xF800U
#define JFG_RGBA5551_RED_SHIFT          11
#define JFG_LINE_GREEN_BOOST            0x0200U
#define JFG_GLYPH_BRIGHT_BOOST          0x10U
#define JFG_GLYPH_DIM_BOOST             0x04U

/* Texture metadata referenced by wake trails and water ripples. */
typedef struct JfgWakeTexture {
    u8 width;
    u8 height;
    u8 reserved_02[4];
    s16 flags;
    u8 reserved_08[10];
    u16 frame_limit;
} JfgWakeTexture;

STATIC_ASSERT(sizeof(JfgWakeTexture) == 0x14, "JfgWakeTexture must be 20 bytes");
STATIC_ASSERT(offsetof(JfgWakeTexture, flags) == 0x06, "JfgWakeTexture.flags offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeTexture, frame_limit) == 0x12, "JfgWakeTexture.frame_limit offset mismatch");

/* Rareware 10-byte compressed vertex used by wake trails and ripples. */
typedef struct JfgWakeVertex {
    s16 x;
    s16 y;
    s16 z;
    u8 reserved_06[3];
    s8 alpha;
} JfgWakeVertex;

STATIC_ASSERT(sizeof(JfgWakeVertex) == 0x0A, "JfgWakeVertex must be 10 bytes");
STATIC_ASSERT(offsetof(JfgWakeVertex, y) == 0x02, "JfgWakeVertex.y offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeVertex, z) == 0x04, "JfgWakeVertex.z offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeVertex, alpha) == 0x09, "JfgWakeVertex.alpha offset mismatch");

/* Rareware 16-byte triangle descriptor with S10.5 texture coordinates. */
typedef struct JfgWakeTri {
    u8 flags;
    s8 v0;
    s8 v1;
    s8 v2;
    s16 s0;
    s16 t0;
    s16 s1;
    s16 t1;
    s16 s2;
    s16 t2;
} JfgWakeTri;

STATIC_ASSERT(sizeof(JfgWakeTri) == 0x10, "JfgWakeTri must be 16 bytes");
STATIC_ASSERT(offsetof(JfgWakeTri, v0) == 0x01, "JfgWakeTri.v0 offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeTri, s0) == 0x04, "JfgWakeTri.s0 offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeTri, s1) == 0x08, "JfgWakeTri.s1 offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeTri, s2) == 0x0C, "JfgWakeTri.s2 offset mismatch");

/* Ring-buffer sample node for an active wake ribbon trail (20 bytes). */
typedef struct JfgWakeNode {
    u8 lifetime;
    u8 alpha_flags;
    s16 angle;
    s16 t_coord;
    s16 pos_y;
    f32 pos_x;
    f32 pos_z;
    f32 width;
} JfgWakeNode;

STATIC_ASSERT(sizeof(JfgWakeNode) == 0x14, "JfgWakeNode must be 20 bytes");
STATIC_ASSERT(offsetof(JfgWakeNode, alpha_flags) == 0x01, "JfgWakeNode.alpha_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeNode, t_coord) == 0x04, "JfgWakeNode.t_coord offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeNode, pos_x) == 0x08, "JfgWakeNode.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeNode, width) == 0x10, "JfgWakeNode.width offset mismatch");

/* Contiguous draw batch describing one unbroken ribbon segment (16 bytes). */
typedef struct JfgWakeSegment {
    JfgWakeVertex *vtx_main;
    JfgWakeVertex *vtx_center;
    JfgWakeTri *tris;
    s16 vtx_count;
    s16 tri_count;
} JfgWakeSegment;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgWakeSegment) == 0x10, "JfgWakeSegment must be 16 bytes");
STATIC_ASSERT(offsetof(JfgWakeSegment, vtx_center) == 0x04, "JfgWakeSegment.vtx_center offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeSegment, tris) == 0x08, "JfgWakeSegment.tris offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeSegment, vtx_count) == 0x0C, "JfgWakeSegment.vtx_count offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeSegment, tri_count) == 0x0E, "JfgWakeSegment.tri_count offset mismatch");
#endif

/* Double-buffered wake ribbon trail state (60 bytes). */
typedef struct JfgWakeTrail {
    u8 flags;
    u8 max_nodes;
    u8 buf_idx;
    u8 node_lifetime;
    f32 initial_width;
    s16 intensity;
    s16 t_scroll_speed;
    f32 width_growth;
    JfgWakeSegment *segments;
    JfgWakeNode *nodes;
    JfgWakeVertex *vtx_main_bufs[2];
    JfgWakeVertex *vtx_center_bufs[2];
    JfgWakeTri *tri_bufs[2];
    JfgWakeTexture *texture;
    s16 anim_timer;
    s16 anim_speed;
    u8 segment_count;
    u8 head_idx;
    u8 tail_idx;
    u8 node_count;
} JfgWakeTrail;

STATIC_ASSERT(offsetof(JfgWakeTrail, initial_width) == 0x04, "JfgWakeTrail.initial_width offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeTrail, intensity) == 0x08, "JfgWakeTrail.intensity offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeTrail, segments) == 0x10, "JfgWakeTrail.segments offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgWakeTrail) == 0x3C, "JfgWakeTrail must be 60 bytes");
STATIC_ASSERT(offsetof(JfgWakeTrail, vtx_main_bufs) == 0x18, "JfgWakeTrail.vtx_main_bufs offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeTrail, vtx_center_bufs) == 0x20, "JfgWakeTrail.vtx_center_bufs offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeTrail, tri_bufs) == 0x28, "JfgWakeTrail.tri_bufs offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeTrail, texture) == 0x30, "JfgWakeTrail.texture offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeTrail, segment_count) == 0x38, "JfgWakeTrail.segment_count offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeTrail, node_count) == 0x3B, "JfgWakeTrail.node_count offset mismatch");
#endif

/* Water ripple quad + optional trailing wake descriptor attached to JfgObject::state_ptr (136 bytes). */
typedef struct JfgWakeRipple {
    JfgWakeTri quad_tris[2];
    JfgWakeVertex quad_verts[2][4];
    JfgWakeTexture *texture;
    u8 buf_idx;
    u8 active;
    s16 intensity;
    s16 anim_timer;
    s16 anim_speed;
    f32 radius;
    f32 height_y;
    JfgWakeTrail *trail;
} JfgWakeRipple;

STATIC_ASSERT(offsetof(JfgWakeRipple, quad_verts) == 0x20, "JfgWakeRipple.quad_verts offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeRipple, texture) == 0x70, "JfgWakeRipple.texture offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgWakeRipple) == 0x88, "JfgWakeRipple must be 136 bytes");
STATIC_ASSERT(offsetof(JfgWakeRipple, buf_idx) == 0x74, "JfgWakeRipple.buf_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeRipple, intensity) == 0x76, "JfgWakeRipple.intensity offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeRipple, radius) == 0x7C, "JfgWakeRipple.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeRipple, height_y) == 0x80, "JfgWakeRipple.height_y offset mismatch");
STATIC_ASSERT(offsetof(JfgWakeRipple, trail) == 0x84, "JfgWakeRipple.trail offset mismatch");
#endif

/* Queued HUD digital number / overlay primitive entry stored in gEngineStateVar_542 (8 bytes). */
typedef struct JfgDigitalDrawEntry {
    s16 pos_x;
    s16 value;
    union {
        u32 packed;
        struct {
            s16 y_packed;
            s8 reserved_06;
            s8 op_flags;
        } parts;
    } info;
} JfgDigitalDrawEntry;

STATIC_ASSERT(sizeof(JfgDigitalDrawEntry) == 8, "JfgDigitalDrawEntry must be 8 bytes");
STATIC_ASSERT(offsetof(JfgDigitalDrawEntry, value) == 0x02, "JfgDigitalDrawEntry.value offset mismatch");
STATIC_ASSERT(offsetof(JfgDigitalDrawEntry, info) == 0x04, "JfgDigitalDrawEntry.info offset mismatch");

/* Inline adapters keeping .c files cast-free while matching game_api.h ABI types. */
static inline u32 gfxSeg0Addr(const void *ptr) {
    return (u32)(uintptr_t)ptr + 0x80000000U;
}

static inline void fxEmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr cmd_raw = *dl_cursor;
    JfgGfxCommand *cmd = cmd_raw;

    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline s32 fxOpaqueToAddr(OpaquePtr ptr) {
    return (s32)(uintptr_t)ptr;
}

static inline u16 *fxFramebufferU16(u32 framebuffer_addr) {
    return (u16 *)(uintptr_t)framebuffer_addr;
}

static inline u32 fxScreenToAddr(s32 *screen_ptr) {
    return (u32)(uintptr_t)screen_ptr;
}

static inline const s32 *fxDigitalBitmapRows(void) {
    return &gEngineDataVar_450;
}

static inline const u8 *fxDigitalGlyphTable(void) {
    return (const u8 *)&gEngineDataVar_451;
}

static inline const char *fxDigitalFormatStr(void) {
    return (const char *)&gEngineDataVar_979;
}

static inline JfgDigitalDrawEntry *fxDigitalQueueSlot(s32 slot_idx) {
    u8 *base = (u8 *)&gEngineStateVar_542;
    OpaquePtr slot_raw = base + (slot_idx * JFG_DIGITAL_QUEUE_STRIDE_BYTES);
    return (JfgDigitalDrawEntry *)slot_raw;
}

static inline s32 *fxDigitalQueueCounts(void) {
    return &gEngineStateVar_544;
}

static inline u16 fxBoostRgba5551Channel(u16 pixel, u32 channel_mask, u32 boost_amount) {
    u32 chan = (u32)pixel & channel_mask;
    u32 boosted = chan + boost_amount;

    if ((~channel_mask & boosted) != 0U) {
        boosted = channel_mask;
    }
    return (u16)(((u32)pixel ^ chan) | boosted);
}

#endif /* SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B04_H */
