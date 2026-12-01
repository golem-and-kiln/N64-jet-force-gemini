#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B04_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B04_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for:
 *   - src/game/modules/objects/mod_objects_12.c
 *   - src/game/modules/objects/mod_objects_12_helpers.c
 *   - src/game/modules/objects/mod_objects_12_ops.c
 * (batch wave8_mods_objects_b04).
 */

/* Full 4-argument pointListRPY implementation defined in camera_spline_7_ops.c. */
s32 pointListRPYTransform(s32 count, const Vec3s *angles, const Vec3f *src_points, Vec3f *dst_points);

/* Clone blob shadow scanline rasterizer constants. */
#define JFG_CLONE_BLOB_MAX_SPANS          64
#define JFG_CLONE_BLOB_SPAN_VALID_BIT     0x80U
#define JFG_CLONE_BLOB_PIXEL_ODD_BIT      0x08U
#define JFG_CLONE_BLOB_PIXEL_EVEN_BIT     0x80U
#define JFG_CLONE_BLOB_BLUR_STRIDE        0x20

/* FMV streaming constants and playback flags. */
#define JFG_FMV_MAX_PLAYERS               2
#define JFG_FMV_NUM_BUFFERS               4
#define JFG_FMV_ROM_SECTION               0x46U
#define JFG_FMV_ALLOC_TAG                 (-1)
#define JFG_FMV_FPS_BASE                  60

#define JFG_FMV_FLAG_REVERSE              0x01U
#define JFG_FMV_FLAG_PINGPONG             0x02U
#define JFG_FMV_FLAG_LOOP                 0x04U
#define JFG_FMV_FLAG_FIRST_FRAME          0x80U

#define JFG_FMV_TEX_TMEM_STRIP_BYTES      0x800
#define JFG_FMV_MAX_LOAD_TEXELS_M1        0x7FF

/* GBI / RDP command constants used by FMV and light-show draw routines. */
#define JFG_GBI_CMD_DL                    0x06000000U
#define JFG_GBI_CMD_VTX                   0x04000000U
#define JFG_GBI_CMD_TRI                   0x05000000U
#define JFG_GBI_CMD_RDPHALF_2             0xB2000000U
#define JFG_GBI_CMD_RDPHALF_1             0xB3000000U
#define JFG_GBI_CMD_TEXRECT               0xE4000000U
#define JFG_GBI_CMD_RDPLOADSYNC           0xE6000000U
#define JFG_GBI_CMD_RDPPIPESYNC           0xE7000000U
#define JFG_GBI_CMD_SETTILESIZE           0xF2000000U
#define JFG_GBI_CMD_LOADBLOCK             0xF3000000U
#define JFG_GBI_CMD_SETTILE_RGBA16        0xF5100000U
#define JFG_GBI_CMD_SETPRIMCOLOR          0xFA000000U
#define JFG_GBI_CMD_SETENVCOLOR           0xFB000000U
#define JFG_GBI_CMD_SETTIMG_RGBA16        0xFD100000U

#define JFG_FMV_TILE1_TMEM_WORD           0x0100U
#define JFG_FMV_LOAD_TILE_WORD1           0x07080200U
#define JFG_FMV_TILE0_DESC_WORD1          0x00080200U
#define JFG_FMV_TILE1_DESC_WORD1          0x01080200U
#define JFG_FMV_LOADBLOCK_TILE7           0x07000000U
#define JFG_FMV_SETTILESIZE_TILE1         0x01000000U

/* Light-show constants. */
#define JFG_LIGHTSHOW_TRAIL_LEN           8
#define JFG_LIGHTSHOW_TRAIL_MAX_LIFE      7
#define JFG_LIGHTSHOW_ALPHA_DECAY_SCALE   0x24
#define JFG_LIGHTSHOW_ALLOC_TAG           0xFF0000FFU
#define JFG_LIGHTSHOW_LIGHT_RADIUS        0xC0
#define JFG_LIGHTSHOW_TEX_FLAGS           0x213
#define JFG_LIGHTSHOW_SPRITE_MODE         0x0E
#define JFG_LIGHTSHOW_KSEG0_WRAP_BASE     0x80000000U

/* Per-scanline X-span pair [min_x, max_x] (bit 7 = valid marker) in cloneblobsetup_bss_6. */
typedef struct JfgCloneBlobSpan {
    u8 min_x;   /* 0x00 */
    u8 max_x;   /* 0x01 */
} JfgCloneBlobSpan;

STATIC_ASSERT(sizeof(JfgCloneBlobSpan) == 2, "JfgCloneBlobSpan must be 2 bytes");

/* 16-byte FMV table entry in the array pointed to by Table. */
typedef struct JfgFmvTableEntry {
    s16 width;      /* 0x00 */
    s16 height;     /* 0x02 */
    s16 frame_count;/* 0x04 */
    u8 bpp_mode;    /* 0x06 */
    u8 fps;         /* 0x07 */
    u32 rom_offset; /* 0x08 */
    u32 frame_size; /* 0x0C */
} JfgFmvTableEntry;

STATIC_ASSERT(sizeof(JfgFmvTableEntry) == 0x10, "JfgFmvTableEntry must be 16 bytes");
STATIC_ASSERT(offsetof(JfgFmvTableEntry, frame_count) == 0x04, "JfgFmvTableEntry.frame_count mismatch");
STATIC_ASSERT(offsetof(JfgFmvTableEntry, bpp_mode) == 0x06, "JfgFmvTableEntry.bpp_mode mismatch");
STATIC_ASSERT(offsetof(JfgFmvTableEntry, rom_offset) == 0x08, "JfgFmvTableEntry.rom_offset mismatch");
STATIC_ASSERT(offsetof(JfgFmvTableEntry, frame_size) == 0x0C, "JfgFmvTableEntry.frame_size mismatch");

/* 36-byte FMV playback slot in Player[2]. */
typedef struct JfgFmvStream {
    s8 fmv_id;              /* 0x00: -1 when free */
    s8 tex_fmt;             /* 0x01 */
    u8 flags;               /* 0x02 */
    u8 alpha;               /* 0x03 */
    s32 frame_pos;          /* 0x04: Q8.8 fixed-point frame position */
    s16 screen_x;           /* 0x08 */
    s16 screen_y;           /* 0x0A */
    u8 pad_0C[2];           /* 0x0C..0x0D */
    s8 cur_slot;            /* 0x0E */
    s8 next_slot;           /* 0x0F */
    s8 slot_frames[4];      /* 0x10..0x13 */
    OpaquePtr buffers[4];   /* 0x14..0x23 */
} JfgFmvStream;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgFmvStream) == 0x24, "JfgFmvStream must be 36 bytes");
STATIC_ASSERT(offsetof(JfgFmvStream, cur_slot) == 0x0E, "JfgFmvStream.cur_slot mismatch");
STATIC_ASSERT(offsetof(JfgFmvStream, slot_frames) == 0x10, "JfgFmvStream.slot_frames mismatch");
STATIC_ASSERT(offsetof(JfgFmvStream, buffers) == 0x14, "JfgFmvStream.buffers mismatch");
#endif

/* 10-byte ribbon vertex emitted for light-show trails. */
typedef struct JfgLightShowTrailVtx {
    s16 x;  /* 0x00 */
    s16 y;  /* 0x02 */
    s16 z;  /* 0x04 */
    u8 r;   /* 0x06 */
    u8 g;   /* 0x07 */
    u8 b;   /* 0x08 */
    u8 a;   /* 0x09 */
} JfgLightShowTrailVtx;

STATIC_ASSERT(sizeof(JfgLightShowTrailVtx) == 0x0A, "JfgLightShowTrailVtx must be 10 bytes");

/* 24-byte light-show ribbon node (shared between spark head and 8 trail nodes). */
typedef struct JfgLightShowNode {
    Vec3s rot;              /* 0x00..0x05 */
    union {
        s16 orbit_dist;     /* 0x06..0x07: radial distance on head node */
        struct {
            s8 life;        /* 0x06: countdown ticks on trail node */
            u8 alpha;       /* 0x07: computed trail alpha */
        } trail;
    } u;
    f32 half_width;         /* 0x08 */
    Vec3f pos;              /* 0x0C..0x17 */
} JfgLightShowNode;

STATIC_ASSERT(sizeof(JfgLightShowNode) == 0x18, "JfgLightShowNode must be 24 bytes");
STATIC_ASSERT(offsetof(JfgLightShowNode, half_width) == 0x08, "JfgLightShowNode.half_width mismatch");
STATIC_ASSERT(offsetof(JfgLightShowNode, pos) == 0x0C, "JfgLightShowNode.pos mismatch");

/* Dynamic light instance slice updated by lightshowdraw_step_3. */
typedef struct JfgLightShowLight {
    u8 reserved_00[0x18];   /* 0x00..0x17 */
    Vec3f pos;              /* 0x18..0x23 */
} JfgLightShowLight;

STATIC_ASSERT(offsetof(JfgLightShowLight, pos) == 0x18, "JfgLightShowLight.pos mismatch");

/* 24-byte object-attached dynamic light descriptor passed to addObjectLight. */
typedef struct JfgLightShowLightDesc {
    u8 type;                /* 0x00 */
    u8 falloff_mode;        /* 0x01 */
    u8 flags;               /* 0x02 */
    u8 joint_idx;           /* 0x03 */
    s16 id;                 /* 0x04 */
    s16 offset_x;           /* 0x06 */
    s16 offset_y;           /* 0x08 */
    s16 offset_z;           /* 0x0A */
    s16 radius;             /* 0x0C */
    s16 cylinder_height;    /* 0x0E */
    u8 r;                   /* 0x10 */
    u8 g;                   /* 0x11 */
    u8 b;                   /* 0x12 */
    u8 intensity;           /* 0x13 */
    s16 colour_cycle_id;    /* 0x14 */
    u8 rot_x_hi;            /* 0x16 */
    u8 rot_y_hi;            /* 0x17 */
} JfgLightShowLightDesc;

STATIC_ASSERT(sizeof(JfgLightShowLightDesc) == 0x18, "JfgLightShowLightDesc must be 24 bytes");

/* 600-byte (0x258) per-spark state block for lightShow. */
typedef struct JfgLightShowSpark {
    JfgLightShowNode head;                  /* 0x00..0x17 */
    s16 head_half_width;                    /* 0x18 */
    s16 rot_vel_x;                          /* 0x1A */
    s16 rot_vel_y;                          /* 0x1C */
    s16 rot_vel_z;                          /* 0x1E */
    u8 r;                                   /* 0x20 */
    u8 g;                                   /* 0x21 */
    u8 b;                                   /* 0x22 */
    u8 alpha;                               /* 0x23 */
    f32 reserved_24;                        /* 0x24 */
    JfgLightShowLight *light_ptr;           /* 0x28 */
    u8 trail_tail;                          /* 0x2C */
    u8 trail_head;                          /* 0x2D */
    u8 trail_count;                         /* 0x2E */
    u8 vtx_buf_idx;                         /* 0x2F */
    JfgLightShowNode trail[JFG_LIGHTSHOW_TRAIL_LEN]; /* 0x30..0xEF */
    u8 vtx_bufs[2][0xB4];                   /* 0xF0..0x257 */
} JfgLightShowSpark;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgLightShowSpark) == 0x258, "JfgLightShowSpark must be 600 bytes");
STATIC_ASSERT(offsetof(JfgLightShowSpark, head_half_width) == 0x18, "JfgLightShowSpark.head_half_width mismatch");
STATIC_ASSERT(offsetof(JfgLightShowSpark, r) == 0x20, "JfgLightShowSpark.r mismatch");
STATIC_ASSERT(offsetof(JfgLightShowSpark, light_ptr) == 0x28, "JfgLightShowSpark.light_ptr mismatch");
STATIC_ASSERT(offsetof(JfgLightShowSpark, trail_tail) == 0x2C, "JfgLightShowSpark.trail_tail mismatch");
STATIC_ASSERT(offsetof(JfgLightShowSpark, trail) == 0x30, "JfgLightShowSpark.trail mismatch");
STATIC_ASSERT(offsetof(JfgLightShowSpark, vtx_bufs) == 0xF0, "JfgLightShowSpark.vtx_bufs mismatch");
#endif

/* 14-byte (0x0E) per-spark setup record inside JfgLightShowSetup. */
typedef struct JfgLightShowSparkSetup {
    s8 rot_x_hi;            /* 0x00 */
    s8 rot_y_hi;            /* 0x01 */
    s8 rot_z_hi;            /* 0x02 */
    s8 rot_vel_x_hi;        /* 0x03 */
    s8 rot_vel_y_hi;        /* 0x04 */
    s8 rot_vel_z_hi;        /* 0x05 */
    u8 r;                   /* 0x06 */
    u8 g;                   /* 0x07 */
    u8 b;                   /* 0x08 */
    u8 width_scale;         /* 0x09 */
    u8 head_half_width;     /* 0x0A */
    u8 orbit_dist_q2;       /* 0x0B */
    u16 light_flags;        /* 0x0C */
} JfgLightShowSparkSetup;

STATIC_ASSERT(sizeof(JfgLightShowSparkSetup) == 0x0E, "JfgLightShowSparkSetup must be 14 bytes");

/* Light-show object setup descriptor passed to lightShowInit. */
typedef struct JfgLightShowSetup {
    u8 reserved_00[0x0A];                   /* 0x00..0x09 */
    u8 spark_count;                         /* 0x0A */
    u8 intensity;                           /* 0x0B */
    JfgLightShowSparkSetup sparks[1];       /* 0x0C.. */
} JfgLightShowSetup;

STATIC_ASSERT(offsetof(JfgLightShowSetup, spark_count) == 0x0A, "JfgLightShowSetup.spark_count mismatch");
STATIC_ASSERT(offsetof(JfgLightShowSetup, sparks) == 0x0C, "JfgLightShowSetup.sparks mismatch");

/* State block stored at obj->state_ptr (+0x68). */
typedef struct JfgLightShowState {
    u8 spark_count;             /* 0x00 */
    u8 pad_01;                  /* 0x01 */
    s16 intensity;              /* 0x02 */
    JfgLightShowSpark *sparks;  /* 0x04 */
} JfgLightShowState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgLightShowState) == 0x08, "JfgLightShowState must be 8 bytes");
STATIC_ASSERT(offsetof(JfgLightShowState, intensity) == 0x02, "JfgLightShowState.intensity mismatch");
STATIC_ASSERT(offsetof(JfgLightShowState, sparks) == 0x04, "JfgLightShowState.sparks mismatch");
#endif

/* Object definition slice at obj->def_40 (+0x40). */
typedef struct JfgLightShowObjDef {
    u8 reserved_00[0xAC];   /* 0x00..0xAB */
    s32 *sprite_ids_AC;     /* 0xAC */
} JfgLightShowObjDef;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgLightShowObjDef, sprite_ids_AC) == 0xAC, "JfgLightShowObjDef.sprite_ids_AC mismatch");
#endif

/* Light-show object instance layout. */
typedef struct JfgLightShowObj {
    u8 reserved_00[0x0C];           /* 0x00..0x0B */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x24];           /* 0x18..0x3B */
    s32 timer_3C;                   /* 0x3C */
    JfgLightShowObjDef *def_40;     /* 0x40 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_44[0x24];           /* 0x44..0x67 */
#else
    u8 reserved_48[0x20];
#endif
    JfgLightShowState *state_68;    /* 0x68 */
    OpaquePtr *tex_list_6C;         /* 0x6C */
} JfgLightShowObj;

STATIC_ASSERT(offsetof(JfgLightShowObj, pos) == 0x0C, "JfgLightShowObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgLightShowObj, timer_3C) == 0x3C, "JfgLightShowObj.timer_3C mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgLightShowObj, def_40) == 0x40, "JfgLightShowObj.def_40 mismatch");
STATIC_ASSERT(offsetof(JfgLightShowObj, state_68) == 0x68, "JfgLightShowObj.state_68 mismatch");
STATIC_ASSERT(offsetof(JfgLightShowObj, tex_list_6C) == 0x6C, "JfgLightShowObj.tex_list_6C mismatch");
#endif

/* Zero-cast ABI and global adapters. */

/* TODO: jfg_overlay_globals.h types gMod049_cloneblobsetup_bss_6 as s32 instead of JfgCloneBlobSpan[64]. */
static inline JfgCloneBlobSpan *jfgGetCloneBlobSpans(void) {
    void *raw = &gMod049_cloneblobsetup_bss_6;
    return raw;
}

static inline JfgFmvStream *jfgGetFmvPlayers(void) {
    void *raw = &Player;
    return raw;
}

static inline JfgFmvTableEntry *jfgGetFmvTable(void) {
    return (JfgFmvTableEntry *)(uintptr_t)(u32)Table;
}

static inline BytePtr jfgFmvStreamAsBytes(JfgFmvStream *stream) {
    void *raw = stream;
    return raw;
}

static inline void jfgFmvLoadFrame(OpaquePtr dst_buf, u32 rom_offset, u32 frame_size) {
    /* TODO: game_api.h omits 4th arg (frame_size) on piRomLoadSection and mistypes dst_buf/rom_offset. */
    (void)frame_size;
    piRomLoadSection(JFG_FMV_ROM_SECTION, (s32)(intptr_t)dst_buf, (u32 *)(uintptr_t)rom_offset);
}

static inline void jfgFmvFreeBuffer(OpaquePtr buf) {
    /* TODO: binary passes ptr in $a0; game_api.h types mmFree(void). */
    (void)buf;
    mmFree();
}

static inline u32 jfgGfxAddrWord(OpaquePtr ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline void jfgEmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    void *raw = *dl_cursor;
    JfgGfxCommand *cmd = raw;

    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline s32 jfgGetDeathMatchObjectTableWord(void) {
    return (s32)(intptr_t)&gMod060_getdeathmatchobjecttable_data_1;
}

static inline JfgLightShowTrailVtx *jfgAllocLightShowTrailVerts(BytePtr *vtx_cursor) {
    void *raw = *vtx_cursor;

    *vtx_cursor += 2U * sizeof(JfgLightShowTrailVtx);
    return raw;
}

static inline f32 *jfgLightShowSparkAsF32(JfgLightShowSpark *spark) {
    void *raw = spark;
    return raw;
}

static inline OpaquePtr jfgLightShowAddLight(JfgLightShowLightDesc *desc) {
    return addObjectLight(0, desc);
}

static inline u32 jfgLightShowVtxSegAddr(JfgLightShowSpark *spark) {
    return (u32)(uintptr_t)spark->vtx_bufs[spark->vtx_buf_idx] + JFG_LIGHTSHOW_KSEG0_WRAP_BASE;
}

static inline void jfgLightShowCamDoSprite(
    BytePtr *dl_cursor,
    s32 mtx_cursor,
    s32 vtx_cursor,
    OpaquePtr spark_raw,
    s32 sprite_id,
    u8 alpha
) {
    /* TODO: game_api.h types mtx_cursor and vtx_cursor on lightShowDraw/step_6 as s32 instead of s32 * / BytePtr *. */
    camDoSprite(
        dl_cursor,
        (s32 *)(uintptr_t)(u32)mtx_cursor,
        (BytePtr *)(uintptr_t)(u32)vtx_cursor,
        spark_raw,
        sprite_id,
        JFG_LIGHTSHOW_SPRITE_MODE,
        alpha
    );
}

static inline void jfgLightShowStep4Full(JfgLightShowObj *obj, JfgLightShowSpark *spark, s32 tick_rate) {
    lightshowdraw_step_3(obj, jfgLightShowSparkAsF32(spark), tick_rate);
    lightshowdraw_step_2(spark);
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B04_H */
