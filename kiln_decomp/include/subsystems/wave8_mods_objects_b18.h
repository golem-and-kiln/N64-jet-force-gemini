#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B18_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B18_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for:
 *   - src/game/modules/objects/mod_objects_2_helpers.c
 *   - src/game/modules/objects/mod_objects_2_ops.c
 *   - src/game/modules/objects/mod_objects_3.c
 * (batch wave8_mods_objects_b18).
 */

/* Hint text viewport & stream command constants (mod_007_hinttextupdate). */
#define JFG_HINT_FONT_ID                2
#define JFG_HINT_VIEWPORT_HEIGHT        0x58
#define JFG_HINT_VIEWPORT_TOP_Y         0x14
#define JFG_HINT_DEFAULT_X              0x60
#define JFG_HINT_CENTER_X               0xC4
#define JFG_HINT_RIGHT_X                0x127
#define JFG_HINT_DEFAULT_WRAP_W         0xC8
#define JFG_HINT_INDENT_X               8

#define JFG_HINT_CMD_NEWLINE            1U
#define JFG_HINT_CMD_TEXT_CENTER        2U
#define JFG_HINT_CMD_TEXT               3U
#define JFG_HINT_CMD_TEXT_RIGHT         4U
#define JFG_HINT_CMD_TEXT_INDENT        5U
#define JFG_HINT_CMD_SET_COLOUR         6U
#define JFG_HINT_CMD_SET_BG             7U
#define JFG_HINT_SHADOW_CENTER          4
#define JFG_HINT_SHADOW_RIGHT           1

/* Blood spurt & hit sprite pool constants (mod_008_bloodspurtupdateall). */
#define JFG_BLOOD_SPURT_POOL_SIZE       0x40
#define JFG_BLOOD_HIT_SPRITE_POOL_SIZE  5
#define JFG_BLOOD_TEX_COUNT             5
#define JFG_BLOOD_TEX_BASE_ID           0x170
#define JFG_BLOOD_SPRITE_ID             0x43

#define JFG_BLOOD_STATE_FREE            0U
#define JFG_BLOOD_STATE_FLYING          1U
#define JFG_BLOOD_STATE_SPLASH          2U
#define JFG_BLOOD_STATE_DECAL           3U

#define JFG_BLOOD_DECAL_LIFETIME        0x12C
#define JFG_BLOOD_DECAL_FADE_START      120
#define JFG_BLOOD_ALPHA_SHIFT           5
#define JFG_BLOOD_FALL_KILL_OFFSET      1000.0f
#define JFG_BLOOD_TRACK_FLAGS           0x2000
#define JFG_BLOOD_WATER_SURFACE_TYPE    3
#define JFG_BLOOD_SFX_SPLAT_BASE        0xAA
#define JFG_BLOOD_SFX_PRIORITY          4U
#define JFG_BLOOD_SPLAT_HALF_EXTENT     10.0f
#define JFG_BLOOD_SPLAT_LIFT_BASE       2.0f
#define JFG_BLOOD_SPLAT_DIST_MIN        250.0f
#define JFG_BLOOD_SPLAT_DIST_MAX        1024.0f
#define JFG_BLOOD_TRACER_LEN            40.0f
#define JFG_BLOOD_TRACER_WIDTH_SCALE    8.0f
#define JFG_BLOOD_TRACER_FLAGS          0x200
#define JFG_BLOOD_TEX_DP_MODE           0x203
#define JFG_BLOOD_SPRITE_STYLE          0x0E
#define JFG_BLOOD_SPRITE_FLAGS          0xFFU
#define JFG_BLOOD_SPLASH_ANIM_RATE      0x0C
#define JFG_BLOOD_HIT_ANIM_RATE         0x0F
#define JFG_BLOOD_HIT_SPRITE_SCALE      4.0f
#define JFG_BLOOD_RAINBOW_MAX_COLOR     7
#define JFG_BLOOD_SPLAT_TEX_MAX_IDX     2
#define JFG_BLOOD_ANGLE_QUARTER_TURN    0x4000

/* Blood decal display list commands. */
#define JFG_BLOOD_GFX_RDPPIPESYNC       0xE7000000U
#define JFG_BLOOD_GFX_SETPRIMCOLOR      0xFA000000U
#define JFG_BLOOD_GFX_SETENVCOLOR       0xFB000000U
#define JFG_BLOOD_GFX_VTX_BASE          0x04000000U
#define JFG_BLOOD_GFX_QUAD_TRI_CMD      0x05110020U
#define JFG_BLOOD_GFX_VTX_BYTES         0x30U
#define JFG_BLOOD_GFX_COLOR_WHITE       0xFFFFFFFFU

/* Spark pool constants (mod_010_sparkupdate). */
#define JFG_SPARK_MAX_SINGLEPLAYER      0x50
#define JFG_SPARK_MAX_MULTIPLAYER       0x28
#define JFG_SPARK_ALLOC_TAG             ((s32)0xFF7F7FFFU)
#define JFG_SPARK_FADE_THRESHOLD        0x20
#define JFG_SPARK_LIFE_SCALE            6
#define JFG_SPARK_TRACER_FLAGS          0x200

/* Setup descriptor passed to objSetupObject() by hinttextLoadObject(). */
typedef struct JfgHintObjectSetup {
    s16 type_id;        /* 0x00 */
    s8 flags_02;        /* 0x02 */
    s8 flags_03;        /* 0x03 */
    s16 pos_x;          /* 0x04 */
    s16 pos_y;          /* 0x06 */
    s16 pos_z;          /* 0x08 */
    s8 rot_y;           /* 0x0A */
    s8 flags_0B;        /* 0x0B */
    f32 scale;          /* 0x0C */
} JfgHintObjectSetup;

STATIC_ASSERT(sizeof(JfgHintObjectSetup) == 0x10, "JfgHintObjectSetup must be 16 bytes");
STATIC_ASSERT(offsetof(JfgHintObjectSetup, pos_x) == 0x04, "JfgHintObjectSetup.pos_x mismatch");
STATIC_ASSERT(offsetof(JfgHintObjectSetup, rot_y) == 0x0A, "JfgHintObjectSetup.rot_y mismatch");
STATIC_ASSERT(offsetof(JfgHintObjectSetup, scale) == 0x0C, "JfgHintObjectSetup.scale mismatch");

/* Active hint speaker NPC object referenced by gMod007_hinttextupdate_data_20. */
typedef struct JfgHintNpcObj {
    u8 reserved_00[0x3C];   /* 0x00..0x3B */
    s32 state_3C;           /* 0x3C */
    u8 reserved_40[0x48];   /* 0x40..0x87 */
    s32 remove_flag;        /* 0x88 */
} JfgHintNpcObj;

STATIC_ASSERT(offsetof(JfgHintNpcObj, state_3C) == 0x3C, "JfgHintNpcObj.state_3C mismatch");
STATIC_ASSERT(offsetof(JfgHintNpcObj, remove_flag) == 0x88, "JfgHintNpcObj.remove_flag mismatch");

/* Player object transform slice read by hinttextStartLevel(). */
typedef struct Wave8ModsObjectsJfgHintPlayerObjV2 {
    s16 rot_x;              /* 0x00 */
    u8 reserved_02[0x0A];   /* 0x02..0x0B */
    Vec3f pos;              /* 0x0C..0x17 */
} Wave8ModsObjectsJfgHintPlayerObjV2;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgHintPlayerObjV2, pos) == 0x0C, "JfgHintPlayerObj.pos mismatch");

/* Track header world-bounds slice returned by trackGetTrack(). */
typedef struct JfgBloodTrackHeader {
    u8 reserved_00[0x24];   /* 0x00..0x23 */
    s16 min_y;              /* 0x24 */
} JfgBloodTrackHeader;

STATIC_ASSERT(offsetof(JfgBloodTrackHeader, min_y) == 0x24, "JfgBloodTrackHeader.min_y mismatch");

/* Raycast result populated by trackNearestIntersection() (44 bytes). */
typedef struct JfgBloodTrackHit {
    s32 hit_obj;            /* 0x00 */
    Vec3f hit_pos;          /* 0x04..0x0F */
    Vec3f normal;           /* 0x10..0x1B */
    f32 plane_dist;         /* 0x1C */
    f32 hit_dist;           /* 0x20 */
    u32 surface_flags;      /* 0x24 */
    s32 surface_type;       /* 0x28 */
} JfgBloodTrackHit;

STATIC_ASSERT(sizeof(JfgBloodTrackHit) == 0x2C, "JfgBloodTrackHit must be 44 bytes");
STATIC_ASSERT(offsetof(JfgBloodTrackHit, hit_pos) == 0x04, "JfgBloodTrackHit.hit_pos mismatch");
STATIC_ASSERT(offsetof(JfgBloodTrackHit, normal) == 0x10, "JfgBloodTrackHit.normal mismatch");
STATIC_ASSERT(offsetof(JfgBloodTrackHit, plane_dist) == 0x1C, "JfgBloodTrackHit.plane_dist mismatch");
STATIC_ASSERT(offsetof(JfgBloodTrackHit, surface_flags) == 0x24, "JfgBloodTrackHit.surface_flags mismatch");
STATIC_ASSERT(offsetof(JfgBloodTrackHit, surface_type) == 0x28, "JfgBloodTrackHit.surface_type mismatch");

/* RGB palette entry in gMod008_bloodspurtupdateall_data_5 / _data_6 (12 bytes). */
typedef struct JfgBloodColor {
    s32 r;                  /* 0x00 */
    s32 g;                  /* 0x04 */
    s32 b;                  /* 0x08 */
} JfgBloodColor;

STATIC_ASSERT(sizeof(JfgBloodColor) == 0x0C, "JfgBloodColor must be 12 bytes");

/* 10-byte vertex emitted by bloodSpurtsDraw() for surface splat quads. */
typedef struct JfgBloodVtx {
    s16 x;                  /* 0x00 */
    s16 y;                  /* 0x02 */
    s16 z;                  /* 0x04 */
    u8 r;                   /* 0x06 */
    u8 g;                   /* 0x07 */
    u8 b;                   /* 0x08 */
    u8 a;                   /* 0x09 */
} JfgBloodVtx;

STATIC_ASSERT(sizeof(JfgBloodVtx) == 0x0A, "JfgBloodVtx must be 10 bytes");

/* Blood spurt particle & surface splat entry in gMod008_bloodspurtupdateall_bss_9[64] (84 bytes). */
typedef struct JfgBloodSpurt {
    Vec3f pos;              /* 0x00..0x0B */
    Vec3f prev_pos;         /* 0x0C..0x17 */
    Vec3f vel;              /* 0x18..0x23 */
    f32 sprite_frame;       /* 0x24 */
    f32 scale;              /* 0x28 */
    Vec3f splat_normal;     /* 0x2C..0x37 */
    f32 splat_dist;         /* 0x38 */
    s16 lifetime;           /* 0x3C */
    Vec3s splat_vtx_a;      /* 0x3E..0x43 */
    Vec3s splat_vtx_b;      /* 0x44..0x49 */
    u8 state;               /* 0x4A */
    u8 tracer_tex_idx;      /* 0x4B */
    s16 alpha_cur;          /* 0x4C */
    s16 alpha_target;       /* 0x4E */
    u8 color_idx;           /* 0x50 */
    u8 splat_tex_idx;       /* 0x51 */
    u8 has_splat;           /* 0x52 */
    u8 reserved_53;         /* 0x53 */
} JfgBloodSpurt;

STATIC_ASSERT(sizeof(JfgBloodSpurt) == 0x54, "JfgBloodSpurt must be 84 bytes");
STATIC_ASSERT(offsetof(JfgBloodSpurt, prev_pos) == 0x0C, "JfgBloodSpurt.prev_pos mismatch");
STATIC_ASSERT(offsetof(JfgBloodSpurt, vel) == 0x18, "JfgBloodSpurt.vel mismatch");
STATIC_ASSERT(offsetof(JfgBloodSpurt, sprite_frame) == 0x24, "JfgBloodSpurt.sprite_frame mismatch");
STATIC_ASSERT(offsetof(JfgBloodSpurt, splat_normal) == 0x2C, "JfgBloodSpurt.splat_normal mismatch");
STATIC_ASSERT(offsetof(JfgBloodSpurt, lifetime) == 0x3C, "JfgBloodSpurt.lifetime mismatch");
STATIC_ASSERT(offsetof(JfgBloodSpurt, splat_vtx_a) == 0x3E, "JfgBloodSpurt.splat_vtx_a mismatch");
STATIC_ASSERT(offsetof(JfgBloodSpurt, splat_vtx_b) == 0x44, "JfgBloodSpurt.splat_vtx_b mismatch");
STATIC_ASSERT(offsetof(JfgBloodSpurt, state) == 0x4A, "JfgBloodSpurt.state mismatch");
STATIC_ASSERT(offsetof(JfgBloodSpurt, alpha_cur) == 0x4C, "JfgBloodSpurt.alpha_cur mismatch");
STATIC_ASSERT(offsetof(JfgBloodSpurt, color_idx) == 0x50, "JfgBloodSpurt.color_idx mismatch");
STATIC_ASSERT(offsetof(JfgBloodSpurt, has_splat) == 0x52, "JfgBloodSpurt.has_splat mismatch");

/* Blood hit sprite entry in gMod008_bloodspurtupdateall_bss_10[5] (24 bytes). */
typedef struct JfgBloodHitSprite {
    Vec3f pos;              /* 0x00..0x0B */
    f32 sprite_frame;       /* 0x0C */
    u8 reserved_10[4];      /* 0x10..0x13 */
    u8 alpha;               /* 0x14 */
    u8 color_idx;           /* 0x15 */
    u8 active;              /* 0x16 */
    u8 reserved_17;         /* 0x17 */
} JfgBloodHitSprite;

STATIC_ASSERT(sizeof(JfgBloodHitSprite) == 0x18, "JfgBloodHitSprite must be 24 bytes");
STATIC_ASSERT(offsetof(JfgBloodHitSprite, sprite_frame) == 0x0C, "JfgBloodHitSprite.sprite_frame mismatch");
STATIC_ASSERT(offsetof(JfgBloodHitSprite, alpha) == 0x14, "JfgBloodHitSprite.alpha mismatch");
STATIC_ASSERT(offsetof(JfgBloodHitSprite, active) == 0x16, "JfgBloodHitSprite.active mismatch");

/* Spark spawn descriptor passed to sparkAdd() (36 bytes). */
typedef struct Wave8ModsObjectsJfgSparkSpawnDesc {
    s16 yaw;                /* 0x00 */
    s16 pitch;              /* 0x02 */
    f32 speed;              /* 0x04 */
    Vec3f pos;              /* 0x08..0x13 */
    f32 scale;              /* 0x14 */
    s16 tex_id;             /* 0x18 */
    u8 lifetime;            /* 0x1A */
    u8 alpha;               /* 0x1B */
    s32 color_a;            /* 0x1C */
    u32 color_b;            /* 0x20 */
} Wave8ModsObjectsJfgSparkSpawnDesc;

STATIC_ASSERT(sizeof(Wave8ModsObjectsJfgSparkSpawnDesc) == 0x24, "JfgSparkSpawnDesc must be 36 bytes");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgSparkSpawnDesc, pos) == 0x08, "JfgSparkSpawnDesc.pos mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgSparkSpawnDesc, tex_id) == 0x18, "JfgSparkSpawnDesc.tex_id mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgSparkSpawnDesc, color_b) == 0x20, "JfgSparkSpawnDesc.color_b mismatch");

/* Texture header dimension prefix returned by texLoadTexture(). */
typedef struct JfgSparkTexHeader {
    u8 width;               /* 0x00 */
    u8 height;              /* 0x01 */
} JfgSparkTexHeader;

/* 16-byte triangle record stored at the front of JfgSpark for objDrawTracer(). */
typedef struct JfgSparkTri {
    u8 flags;               /* 0x00 */
    u8 v0;                  /* 0x01 */
    u8 v1;                  /* 0x02 */
    u8 v2;                  /* 0x03 */
    s16 s0;                 /* 0x04 */
    s16 t0;                 /* 0x06 */
    s16 s1;                 /* 0x08 */
    s16 t1;                 /* 0x0A */
    s16 s2;                 /* 0x0C */
    s16 t2;                 /* 0x0E */
} JfgSparkTri;

STATIC_ASSERT(sizeof(JfgSparkTri) == 0x10, "JfgSparkTri must be 16 bytes");

/* Active spark instance allocated by sparkAdd() (88 bytes on 32-bit N64). */
typedef struct JfgSpark {
    JfgSparkTri tris[2];    /* 0x00..0x1F */
    OpaquePtr tex;          /* 0x20 */
    u32 prim_color;         /* 0x24 */
    u32 env_color;          /* 0x28 */
    Vec3f pos;              /* 0x2C..0x37 */
    Vec3f prev_pos;         /* 0x38..0x43 */
    Vec3f vel;              /* 0x44..0x4F */
    f32 scale;              /* 0x50 */
    s16 life;               /* 0x54 */
    s16 max_alpha;          /* 0x56 */
} JfgSpark;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgSpark) == 0x58, "JfgSpark must be 88 bytes");
STATIC_ASSERT(offsetof(JfgSpark, tex) == 0x20, "JfgSpark.tex mismatch");
STATIC_ASSERT(offsetof(JfgSpark, prim_color) == 0x24, "JfgSpark.prim_color mismatch");
STATIC_ASSERT(offsetof(JfgSpark, pos) == 0x2C, "JfgSpark.pos mismatch");
STATIC_ASSERT(offsetof(JfgSpark, vel) == 0x44, "JfgSpark.vel mismatch");
STATIC_ASSERT(offsetof(JfgSpark, life) == 0x54, "JfgSpark.life mismatch");
#endif

/* Zero-cast ABI adapters for hinttext*, blood*, and spark* functions. */

static inline BytePtr jfgHintUnpackStreamStr(BytePtr cursor) {
    u32 raw_word = 0U;
    memcpy(&raw_word, cursor, sizeof(raw_word));
    return (BytePtr)(uintptr_t)((raw_word & 0x00FFFFFFU) | 0x80000000U);
}

static inline void jfgHintFontPrintXY(s32 dl_handle, s32 x, s32 y, BytePtr text, s32 shadow_mode) {
    /* TODO: binary passes shadow_mode as 5th arg; game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)shadow_mode;
    fontPrintXY((s16)dl_handle, x, y, (s32)(intptr_t)text);
}

static inline JfgHintNpcObj *jfgHintSetupObject(JfgHintObjectSetup *setup) {
    OpaquePtr raw = objSetupObject(&setup->type_id, 1);
    return raw;
}

static inline Wave8ModsObjectsJfgHintPlayerObjV2 *jfgHintGetPlayerObj(s32 player_idx) {
    /* TODO: game_api.h types objGetPlayerNo return as s32 instead of OpaquePtr. */
    return (Wave8ModsObjectsJfgHintPlayerObjV2 *)(uintptr_t)(u32)objGetPlayerNo(player_idx);
}

static inline JfgBloodSpurt *jfgBloodGetSpurts(void) {
    OpaquePtr raw = &gMod008_bloodspurtupdateall_bss_9;
    return raw;
}

static inline JfgBloodHitSprite *jfgBloodGetHitSprites(void) {
    OpaquePtr raw = &gMod008_bloodspurtupdateall_bss_10;
    return raw;
}

static inline const JfgBloodColor *jfgBloodGetSpurtColors(void) {
    const void *raw = &gMod008_bloodspurtupdateall_data_5;
    return raw;
}

static inline const JfgBloodColor *jfgBloodGetHitColors(void) {
    const void *raw = &gMod008_bloodspurtupdateall_data_6;
    return raw;
}

static inline s32 *jfgBloodGetTracerTemplate(u8 tex_idx) {
    return (tex_idx == 0U)
        ? &gMod008_bloodspurtupdateall_data_1
        : &gMod008_bloodspurtupdateall_data_2;
}

static inline u32 jfgBloodQuadTriAddr(void) {
    return (u32)(uintptr_t)&gMod008_bloodspurtupdateall_data_3;
}

static inline OpaquePtr jfgBloodGetTexture(s32 idx) {
    switch (idx) {
    case 0:
        return gMod008_bloodspurtupdateall_bss_3;
    case 1:
        return gMod008_bloodspurtupdateall_bss_4;
    case 2:
        return gMod008_bloodspurtupdateall_bss_5;
    case 3:
        return gMod008_bloodspurtupdateall_bss_6;
    case 4:
        return gMod008_bloodspurtupdateall_bss_7;
    default:
        return NULL;
    }
}

static inline void jfgBloodSetTexture(s32 idx, OpaquePtr tex) {
    switch (idx) {
    case 0:
        gMod008_bloodspurtupdateall_bss_3 = tex;
        break;
    case 1:
        gMod008_bloodspurtupdateall_bss_4 = tex;
        break;
    case 2:
        gMod008_bloodspurtupdateall_bss_5 = tex;
        break;
    case 3:
        gMod008_bloodspurtupdateall_bss_6 = tex;
        break;
    case 4:
        gMod008_bloodspurtupdateall_bss_7 = tex;
        break;
    default:
        break;
    }
}

static inline OpaquePtr jfgBloodGetSprite(void) {
    /* TODO: jfg_overlay_globals.h types gMod008_bloodspurtupdateall_bss_8 as s32 instead of OpaquePtr. */
    return (OpaquePtr)(uintptr_t)(u32)gMod008_bloodspurtupdateall_bss_8;
}

static inline void jfgBloodSetSprite(OpaquePtr sprite) {
    gMod008_bloodspurtupdateall_bss_8 = (s32)(uintptr_t)sprite;
}

static inline JfgBloodTrackHeader *jfgBloodGetTrackHeader(void) {
    OpaquePtr raw = trackGetTrack();
    return raw;
}

static inline void jfgBloodPlaySndXYZ(u16 sfx_id, Vec3f pos, u8 priority) {
    s32 x_bits = 0;
    s32 z_bits = 0;
    memcpy(&x_bits, &pos.x, sizeof(x_bits));
    memcpy(&z_bits, &pos.z, sizeof(z_bits));
    amSndPlayXYZ(sfx_id, x_bits, pos.y, z_bits, priority, NULL);
}

static inline s32 jfgFloatToBitsS32(f32 val) {
    s32 out = 0;
    memcpy(&out, &val, sizeof(out));
    return out;
}

static inline u32 jfgBloodVtxToRspAddr(const void *vtx_ptr) {
    return (u32)(uintptr_t)vtx_ptr + 0x80000000U;
}

static inline void jfgBloodEmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr raw = *dl_cursor;
    JfgGfxCommand *cmd = raw;
    cmd->word0 = word0;
    cmd->word1 = word1;
    *dl_cursor += sizeof(JfgGfxCommand);
}

static inline JfgBloodVtx *jfgBloodVtxFromBytePtr(BytePtr vtx_cursor) {
    OpaquePtr raw = vtx_cursor;
    return raw;
}

static inline void jfgBloodDrawTracer(
    BytePtr *dl_cursor,
    BytePtr *vtx_cursor,
    OpaquePtr tex,
    s32 *model_template,
    Vec3f *start_pos,
    Vec3f *end_pos,
    f32 width,
    u32 prim_color,
    u32 env_color
) {
    OpaquePtr start_raw = start_pos;
    OpaquePtr end_raw = end_pos;
    (void)objDrawTracer(
        dl_cursor,
        vtx_cursor,
        (s32)(intptr_t)tex,
        model_template,
        start_raw,
        end_raw,
        width,
        (s32)prim_color,
        (s32)env_color,
        JFG_BLOOD_TRACER_FLAGS
    );
}

static inline f32 jfgSparkGetGravity(void) {
    /* TODO: jfg_overlay_globals.h types gMod009_frontcleanupmap_bss_3 as s32 instead of f32. */
    f32 out = 0.0f;
    memcpy(&out, &gMod009_frontcleanupmap_bss_3, sizeof(out));
    return out;
}

static inline void jfgSparkSetGravity(f32 gravity) {
    memcpy(&gMod009_frontcleanupmap_bss_3, &gravity, sizeof(gravity));
}

static inline JfgSpark **jfgSparkGetPool(void) {
    /* TODO: jfg_overlay_globals.h types gMod009_frontcleanupmap_bss_4 as OpaquePtr scalar instead of JfgSpark *[80]. */
    OpaquePtr raw = &gMod009_frontcleanupmap_bss_4;
    return raw;
}

static inline void jfgSparkMmFree(OpaquePtr ptr) {
    /* TODO: binary passes ptr in $a0; game_api.h types mmFree(void). */
    (void)ptr;
    mmFree();
}

static inline s32 jfgSparkDrawTracer(
    s32 dl_ptr_word,
    s32 vtx_ptr_word,
    JfgSpark *spark
) {
    BytePtr *dl_ptr = (BytePtr *)(uintptr_t)(u32)dl_ptr_word;
    BytePtr *vtx_ptr = (BytePtr *)(uintptr_t)(u32)vtx_ptr_word;
    OpaquePtr tris_raw = spark->tris;
    OpaquePtr pos_raw = &spark->pos;
    OpaquePtr prev_raw = &spark->prev_pos;
    OpaquePtr res = objDrawTracer(
        dl_ptr,
        vtx_ptr,
        (s32)(intptr_t)spark->tex,
        tris_raw,
        pos_raw,
        prev_raw,
        spark->scale,
        (s32)spark->prim_color,
        (s32)spark->env_color,
        JFG_SPARK_TRACER_FLAGS
    );
    return (s32)(intptr_t)res;
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B18_H */
