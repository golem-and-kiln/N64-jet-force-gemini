#ifndef SUBSYSTEMS_WAVE3B_MENU_RENDER_B15_H
#define SUBSYSTEMS_WAVE3B_MENU_RENDER_B15_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed particle, line-trail, point-stream, trigger, and collision-bounce
 * structures for shadows_extra.c, shadows_helpers.c, and shadows_ops.c.
 */

#define JFG_PART_LIST_UPDATE_COUNT      4
#define JFG_PART_LIST_TOTAL_COUNT       5
#define JFG_PART_COLLISION_SLOT_COUNT   5
#define JFG_PART_LINE_MAX_SEGS          9
#define JFG_PART_STREAM_MAX_PARTS       15

#define JFG_PART_LIST_TYPE_FREE         0x80
#define JFG_PART_LIST_TYPE_INACTIVE     5

#define JFG_PART_MOTION_ORBIT           2U
#define JFG_PART_MOTION_CIRCLE          3U
#define JFG_PART_MOTION_GRAVITY         4U
#define JFG_PART_MOTION_THRUST          5U

#define JFG_PART_STATE_FREE             0U
#define JFG_PART_STATE_DYING            1U
#define JFG_PART_STATE_ACTIVE           2U

#define JFG_PART_FLAG_SPRITE_ANIM       0x00000001
#define JFG_PART_FLAG_COLOR_CYCLE       0x00000400
#define JFG_PART_FLAG_COLLIDE           0x00010000
#define JFG_PART_FLAG_AT_REST           0x00020000
#define JFG_PART_FLAG_SKIP_INIT         0x00080000
#define JFG_PART_FLAG_SKIP_UPDATE       0x00200000

#define JFG_PART_TYPE_FLAG_COLOR_CYCLE  0x00000400
#define JFG_PART_TYPE_FLAG_VEL_ALIGNED  0x00004000
#define JFG_PART_TYPE_MODE_LINE         5U
#define JFG_PART_TYPE_AXIS_MASK         0x0FU

#define JFG_PART_TRIG_FLAG_RND_FRAME    0x00000800
#define JFG_PART_TRIG_FLAG_VEL_SCALE    0x00001000

#define JFG_PART_POLYLIST_FLAGS         ((s32)0xCE002000U)
#define JFG_PART_COLLIDE_RADIUS         5.0f
#define JFG_PART_FLOOR_NORMAL_Y         0.75f
#define JFG_PART_INDEX_NONE             0xFFU

/* Texture header slice inspected for sprite-sheet frame count at +0x12. */
typedef struct JfgPartTexHeader {
    u8 pad_00[0x12];
    u16 anim_info;
} JfgPartTexHeader;

STATIC_ASSERT(offsetof(JfgPartTexHeader, anim_info) == 0x12, "JfgPartTexHeader.anim_info offset mismatch");

/* Trigger definition header referenced by JfgPartTrigger.trig_def (+0x00). */
typedef struct JfgPartTrigDef {
    s32 flags;
    u8 pad_04[0x4C];
    f32 scale;
} JfgPartTrigDef;

STATIC_ASSERT(offsetof(JfgPartTrigDef, flags) == 0x00, "JfgPartTrigDef.flags offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTrigDef, scale) == 0x50, "JfgPartTrigDef.scale offset mismatch");

/* Particle type template entry stored in PartTab[part_type_idx]. */
typedef struct JfgPartType {
    s32 flags;
    u32 mode_word;
    u8 pad_08[2];
    s16 life;
    u8 pad_0C[2];
    u8 alpha_start;
    u8 alpha_end;
    s16 alpha_delay;
    s16 color_delay;
    f32 width_scale;
    u8 pad_18;
    u8 r;
    u8 g;
    u8 b;
    u8 pad_1C[3];
    u8 color_count;
    ColorRGBA8 *color_table;
} JfgPartType;

STATIC_ASSERT(offsetof(JfgPartType, flags) == 0x00, "JfgPartType.flags offset mismatch");
STATIC_ASSERT(offsetof(JfgPartType, mode_word) == 0x04, "JfgPartType.mode_word offset mismatch");
STATIC_ASSERT(offsetof(JfgPartType, life) == 0x0A, "JfgPartType.life offset mismatch");
STATIC_ASSERT(offsetof(JfgPartType, alpha_start) == 0x0E, "JfgPartType.alpha_start offset mismatch");
STATIC_ASSERT(offsetof(JfgPartType, alpha_end) == 0x0F, "JfgPartType.alpha_end offset mismatch");
STATIC_ASSERT(offsetof(JfgPartType, alpha_delay) == 0x10, "JfgPartType.alpha_delay offset mismatch");
STATIC_ASSERT(offsetof(JfgPartType, color_delay) == 0x12, "JfgPartType.color_delay offset mismatch");
STATIC_ASSERT(offsetof(JfgPartType, width_scale) == 0x14, "JfgPartType.width_scale offset mismatch");
STATIC_ASSERT(offsetof(JfgPartType, r) == 0x19, "JfgPartType.r offset mismatch");
STATIC_ASSERT(offsetof(JfgPartType, color_count) == 0x1F, "JfgPartType.color_count offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPartType, color_table) == 0x20, "JfgPartType.color_table offset mismatch");
#endif

/* Active trigger emitter slot (36 bytes in object table, 40 bytes in trigdatbuffers). */
typedef struct JfgPartTrigger {
    JfgPartTrigDef *trig_def;
    s32 flags;
    u8 color_timer;
    u8 alpha_timer;
    s16 part_type_idx;
    s16 timer;
    u8 pad_0E[0x0C];
    s16 offset_x;
    s16 offset_y;
    s16 offset_z;
    s16 pad_20;
    u8 line_or_stream_idx;
    s8 sp_slot;
    u8 active;
    u8 pad_25[3];
} JfgPartTrigger;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgPartTrigger) == 0x28, "JfgPartTrigger must be 40 bytes on 32-bit targets");
STATIC_ASSERT(offsetof(JfgPartTrigger, part_type_idx) == 0x0A, "JfgPartTrigger.part_type_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTrigger, timer) == 0x0C, "JfgPartTrigger.timer offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTrigger, offset_x) == 0x1A, "JfgPartTrigger.offset_x offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTrigger, line_or_stream_idx) == 0x22, "JfgPartTrigger.line_or_stream_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgPartTrigger, active) == 0x24, "JfgPartTrigger.active offset mismatch");
#endif

/* 120-byte active particle instance. */
typedef struct Wave3bMenuRenderJfgParticleV2 {
    Vec3s rot;
    u8 pad_06[2];
    f32 scale;
    Vec3f pos;
    f32 scale_vel;
    Vec3f vel;
    f32 anim_frame;
    s16 list_type;
    u8 motion_mode;
    u8 bounce_count;
    Vec3f local_pos;
    f32 thrust;
    f32 gravity;
    ColorRGBA8 *color_table;
    OpaquePtr parent;
    OpaquePtr graphic;
    s32 flags;
    u8 pad_54[4];
    JfgPartTrigger *child_trigger;
    s16 life;
    s16 rot_vel_x;
    s16 rot_vel_y;
    s16 rot_vel_z;
    s16 alpha_fixed;
    s16 alpha_vel;
    s16 alpha_delay;
    s16 color_idx;
    s16 color_delay;
    u8 color_count;
    u8 pad_6F;
    u8 pad_70;
    u8 r;
    u8 g;
    u8 b;
    u8 pad_74[3];
    u8 anim_speed;
} Wave3bMenuRenderJfgParticleV2;

STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleV2, scale) == 0x08, "JfgParticle.scale offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleV2, pos) == 0x0C, "JfgParticle.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleV2, vel) == 0x1C, "JfgParticle.vel offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleV2, anim_frame) == 0x28, "JfgParticle.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleV2, list_type) == 0x2C, "JfgParticle.list_type offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleV2, motion_mode) == 0x2E, "JfgParticle.motion_mode offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleV2, bounce_count) == 0x2F, "JfgParticle.bounce_count offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleV2, local_pos) == 0x30, "JfgParticle.local_pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(Wave3bMenuRenderJfgParticleV2) == 0x78, "JfgParticle must be 120 bytes on 32-bit targets");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleV2, color_table) == 0x44, "JfgParticle.color_table offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleV2, parent) == 0x48, "JfgParticle.parent offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleV2, graphic) == 0x4C, "JfgParticle.graphic offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleV2, flags) == 0x50, "JfgParticle.flags offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleV2, child_trigger) == 0x58, "JfgParticle.child_trigger offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleV2, life) == 0x5C, "JfgParticle.life offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleV2, alpha_fixed) == 0x64, "JfgParticle.alpha_fixed offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleV2, color_idx) == 0x6A, "JfgParticle.color_idx offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleV2, r) == 0x71, "JfgParticle.r offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgParticleV2, anim_speed) == 0x77, "JfgParticle.anim_speed offset mismatch");
#endif

/* Particle list header stored in partlists[0..4]. */
typedef struct JfgPartList {
    u8 pad_00[0x14];
    Wave3bMenuRenderJfgParticleV2 *particles;
    s32 capacity;
    s32 active_count;
    u32 *free_mask;
} JfgPartList;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPartList, particles) == 0x14, "JfgPartList.particles offset mismatch");
STATIC_ASSERT(offsetof(JfgPartList, capacity) == 0x18, "JfgPartList.capacity offset mismatch");
STATIC_ASSERT(offsetof(JfgPartList, active_count) == 0x1C, "JfgPartList.active_count offset mismatch");
STATIC_ASSERT(offsetof(JfgPartList, free_mask) == 0x20, "JfgPartList.free_mask offset mismatch");
#endif

/* 28-byte ribbon/line trail cross-section segment. */
typedef struct JfgPartLineSeg {
    s16 x0;
    s16 y0;
    s16 z0;
    s16 x1;
    s16 y1;
    s16 z1;
    s16 alpha_delay;
    s16 alpha_fixed;
    s16 color_delay;
    s16 color_idx;
    s16 life;
    s16 alpha_vel;
    u8 r;
    u8 g;
    u8 b;
    u8 pad_1B;
} JfgPartLineSeg;

STATIC_ASSERT(sizeof(JfgPartLineSeg) == 0x1C, "JfgPartLineSeg must be 28 bytes");
STATIC_ASSERT(offsetof(JfgPartLineSeg, alpha_delay) == 0x0C, "JfgPartLineSeg.alpha_delay offset mismatch");
STATIC_ASSERT(offsetof(JfgPartLineSeg, alpha_fixed) == 0x0E, "JfgPartLineSeg.alpha_fixed offset mismatch");
STATIC_ASSERT(offsetof(JfgPartLineSeg, color_delay) == 0x10, "JfgPartLineSeg.color_delay offset mismatch");
STATIC_ASSERT(offsetof(JfgPartLineSeg, color_idx) == 0x12, "JfgPartLineSeg.color_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgPartLineSeg, life) == 0x14, "JfgPartLineSeg.life offset mismatch");
STATIC_ASSERT(offsetof(JfgPartLineSeg, alpha_vel) == 0x16, "JfgPartLineSeg.alpha_vel offset mismatch");
STATIC_ASSERT(offsetof(JfgPartLineSeg, r) == 0x18, "JfgPartLineSeg.r offset mismatch");

/* 328-byte ribbon/line trail emitter entry in lines[]. */
typedef struct JfgPartLine {
    s32 count;
    JfgPartLineSeg *segments[JFG_PART_LINE_MAX_SEGS];
    JfgPartLineSeg seg_pool[JFG_PART_LINE_MAX_SEGS];
    u8 active;
    u8 pad_125[3];
    OpaquePtr tex;
    OpaquePtr part_type;
    ColorRGBA8 *color_table;
    s16 color_count;
    u8 pad_136[2];
    s32 type_flags;
    s32 trigger_flags;
    f32 anim_frame;
    s16 anim_speed;
    u8 pad_146[2];
} JfgPartLine;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgPartLine) == 0x148, "JfgPartLine must be 328 bytes on 32-bit targets");
STATIC_ASSERT(offsetof(JfgPartLine, segments) == 0x04, "JfgPartLine.segments offset mismatch");
STATIC_ASSERT(offsetof(JfgPartLine, seg_pool) == 0x28, "JfgPartLine.seg_pool offset mismatch");
STATIC_ASSERT(offsetof(JfgPartLine, active) == 0x124, "JfgPartLine.active offset mismatch");
STATIC_ASSERT(offsetof(JfgPartLine, tex) == 0x128, "JfgPartLine.tex offset mismatch");
STATIC_ASSERT(offsetof(JfgPartLine, color_table) == 0x130, "JfgPartLine.color_table offset mismatch");
STATIC_ASSERT(offsetof(JfgPartLine, color_count) == 0x134, "JfgPartLine.color_count offset mismatch");
STATIC_ASSERT(offsetof(JfgPartLine, type_flags) == 0x138, "JfgPartLine.type_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgPartLine, trigger_flags) == 0x13C, "JfgPartLine.trigger_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgPartLine, anim_frame) == 0x140, "JfgPartLine.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(JfgPartLine, anim_speed) == 0x144, "JfgPartLine.anim_speed offset mismatch");
#endif

/* 192-byte point-stream particle emitter entry in pointstreams[]. */
typedef struct Wave3bMenuRenderJfgPartPointStream {
    Wave3bMenuRenderJfgParticleV2 *particles[JFG_PART_STREAM_MAX_PARTS];
    s32 count;
    u32 poly_type;
    u8 profile_data[0x60];
    u8 active;
    u8 pad_A5[3];
    s32 type_flags;
    s32 trigger_flags;
    f32 anim_frame;
    s16 anim_speed;
    u8 pad_B6[2];
    OpaquePtr tex;
    OpaquePtr owner_trigger;
} Wave3bMenuRenderJfgPartPointStream;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(Wave3bMenuRenderJfgPartPointStream) == 0xC0, "JfgPartPointStream must be 192 bytes on 32-bit targets");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgPartPointStream, count) == 0x3C, "JfgPartPointStream.count offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgPartPointStream, active) == 0xA4, "JfgPartPointStream.active offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgPartPointStream, type_flags) == 0xA8, "JfgPartPointStream.type_flags offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgPartPointStream, trigger_flags) == 0xAC, "JfgPartPointStream.trigger_flags offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgPartPointStream, anim_frame) == 0xB0, "JfgPartPointStream.anim_frame offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgPartPointStream, tex) == 0xB8, "JfgPartPointStream.tex offset mismatch");
#endif

/* 16-byte deferred terrain-collision slot in gEngineStateVar_478[5]. */
typedef struct JfgPartCollisionEntry {
    Wave3bMenuRenderJfgParticleV2 *particle;
    Vec3f prev_pos;
} JfgPartCollisionEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgPartCollisionEntry) == 0x10, "JfgPartCollisionEntry must be 16 bytes on 32-bit targets");
STATIC_ASSERT(offsetof(JfgPartCollisionEntry, prev_pos) == 0x04, "JfgPartCollisionEntry.prev_pos offset mismatch");
#endif

/* 40-byte track intersection output struct populated by trackGetIntersect. */
typedef struct JfgPartTrackHit {
    s32 flags;
    Vec3f normal;
    Vec3f point;
    f32 dist;
    s32 surface;
    u8 pad_24[4];
} JfgPartTrackHit;

STATIC_ASSERT(sizeof(JfgPartTrackHit) == 0x28, "JfgPartTrackHit must be 40 bytes");
STATIC_ASSERT(offsetof(JfgPartTrackHit, normal) == 0x04, "JfgPartTrackHit.normal offset mismatch");

/* Parent object header slice read by partNullifyCircularParticleParents (+0x0C pos). */
typedef struct JfgPartParentObj {
    u8 pad_00[0x0C];
    Vec3f pos;
} JfgPartParentObj;

STATIC_ASSERT(offsetof(JfgPartParentObj, pos) == 0x0C, "JfgPartParentObj.pos offset mismatch");

/* Zero-cast ABI adapters for particle globals and game_api.h signatures. */
static inline JfgPartList *partGetList(s32 list_idx) {
    switch (list_idx) {
        case 0:
            return (JfgPartList *)(uintptr_t)partlists;
        case 1:
            return gEngineStateVar_470;
        case 2:
            return (JfgPartList *)(uintptr_t)(u32)gEngineStateVar_471;
        case 3:
            return (JfgPartList *)(uintptr_t)(u32)gEngineStateVar_472;
        case 4:
            return (JfgPartList *)(uintptr_t)gEngineStateVar_473;
        default:
            return NULL;
    }
}

static inline JfgPartLine *partGetLines(void) {
    OpaquePtr raw = lines;
    return raw;
}

static inline Wave3bMenuRenderJfgPartPointStream *partGetPointStreams(void) {
    OpaquePtr raw = pointstreams;
    return raw;
}

static inline JfgPartType *partGetPartType(s32 part_type_idx) {
    OpaquePtr raw = PartTab;
    JfgPartType *const *table = raw;
    return table[part_type_idx];
}

static inline JfgPartCollisionEntry *partGetCollisionEntries(void) {
    OpaquePtr raw = &gEngineStateVar_478;
    return raw;
}

/* TODO: 0x800A5D90 (gMainExtData_1) is partvertices[1]; game_api.h types partvertices as scalar u32. */
static inline BytePtr partGetVertexBuffer(s32 buf_idx) {
    OpaquePtr raw = &partvertices;
    const u32 *buf_words = raw;
    return (BytePtr)(uintptr_t)buf_words[buf_idx];
}

static inline s32 *partLineAsWords(JfgPartLine *line) {
    OpaquePtr raw = line;
    return raw;
}

static inline BytePtr *partStreamAsBytesPtr(Wave3bMenuRenderJfgPartPointStream *stream) {
    OpaquePtr raw = stream;
    return raw;
}

static inline void partEmitRdpPipeSync(BytePtr *dl_cursor) {
    OpaquePtr cmd_raw = *dl_cursor;
    JfgGfxCommand *cmd = cmd_raw;

    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = JFG_GFX_RDPPIPESYNC;
    cmd->word1 = 0U;
}

/* TODO: game_api.h types trackMakePolylist arg0 as f32 instead of s32 count and appends 6 unused args. */
static inline s32 partTrackMakePolylist(
    s32 count,
    Vec3f *start_pos,
    Vec3f *end_pos,
    f32 *radius,
    s32 flags
) {
    return trackMakePolylist(
        (f32)count,
        start_pos,
        end_pos,
        radius,
        flags,
        0,
        NULL,
        0,
        0,
        0,
        0,
        0,
        0
    );
}

static inline void partDrawScene(BytePtr *dl_cursor, s32 cam_ctx, BytePtr *vtx_cursor) {
    BytePtr *cam_ptr = (BytePtr *)(uintptr_t)(u32)cam_ctx;
    s32 vtx_cursor_word = (s32)(intptr_t)vtx_cursor;

    camSetView(dl_cursor, cam_ptr);
    render_helper_27(dl_cursor, vtx_cursor, partGetList(0));
    render_helper_27(dl_cursor, vtx_cursor, partGetList(1));
    render_helper_45(dl_cursor, vtx_cursor);
    render_helper_44(dl_cursor, vtx_cursor);
    render_helper_25(dl_cursor, cam_ctx, vtx_cursor_word, partGetList(2));
    render_helper_26(dl_cursor, cam_ctx, vtx_cursor_word, partGetList(3));
}

/* TODO: game_api.h types pointListRPY as (s32, s16 *), omitting (const Vec3f *src, Vec3f *dst) in $a2/$a3. */
static inline void partPointListRPY(s32 count, const Vec3s *angles, const Vec3f *src, Vec3f *dst) {
    f32 sin_r;
    f32 cos_r;
    f32 sin_p;
    f32 cos_p;
    f32 sin_y;
    f32 cos_y;
    s32 i;

    if (count <= 0) {
        return;
    }

    sin_r = Sinf((u32)(s32)angles->x);
    cos_r = Cosf((s32)angles->x);
    sin_p = Sinf((u32)(s32)angles->y);
    cos_p = Cosf((s32)angles->y);
    sin_y = Sinf((u32)(s32)angles->z);
    cos_y = Cosf((s32)angles->z);

    for (i = 0; i < count; i++) {
        f32 x = src[i].x;
        f32 y = src[i].y;
        f32 z = src[i].z;
        f32 x1 = (x * cos_y) - (y * sin_y);
        f32 y1 = (y * cos_y) + (x * sin_y);
        f32 y2 = (y1 * cos_p) - (z * sin_p);
        f32 z2 = (z * cos_p) + (y1 * sin_p);

        dst[i].x = (x1 * cos_r) + (z2 * sin_r);
        dst[i].y = y2;
        dst[i].z = (z2 * cos_r) - (x1 * sin_r);
    }
}

#endif /* SUBSYSTEMS_WAVE3B_MENU_RENDER_B15_H */
