#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B27_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B27_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/ai/mod_ai_patrol_init.c (batch wave7_mods_ai_b27).
 */

/* AI patrol region, collision, and event constants. */
#define JFG_B27_MM_TAG_AI_ARRAYS            ((s32)0xFFFF00FFU)
#define JFG_B27_ROMDEF_REGION_VERTEX        5
#define JFG_B27_ROMDEF_PATROL_NODE          0x61
#define JFG_B27_ROMDEF_REGION_DEF           0x69

#define JFG_B27_REGION_FLAG_BSP_FORCE       0x12
#define JFG_B27_REGION_FLAG_ATTACHED        0x20
#define JFG_B27_SQUAD_FLAG28_NO_SELF_COLL   0x2000U

#define JFG_B27_PATH_LIST_COUNT             16
#define JFG_B27_EVENT_COUNT                 16
#define JFG_B27_EVENT_REFRESH_TIMER         10U
#define JFG_B27_EVENT_TIMER_RND_MIN         0x1E
#define JFG_B27_EVENT_TIMER_RND_MAX         0x28

/* Attachable object model IDs scanned by GetAttachObject. */
#define JFG_B27_MODEL_ATTACH_004A           0x004A
#define JFG_B27_MODEL_ATTACH_0085           0x0085
#define JFG_B27_MODEL_ATTACH_0086           0x0086
#define JFG_B27_MODEL_ATTACH_0087           0x0087
#define JFG_B27_MODEL_ATTACH_00A8           0x00A8
#define JFG_B27_MODEL_ATTACH_00AE           0x00AE
#define JFG_B27_MODEL_ATTACH_0135           0x0135
#define JFG_B27_MODEL_ATTACH_0168           0x0168
#define JFG_B27_MODEL_ATTACH_016F           0x016F
#define JFG_B27_MODEL_ATTACH_0171           0x0171
#define JFG_B27_MODEL_ATTACH_01A8           0x01A8
#define JFG_B27_MODEL_ATTACH_01E3           0x01E3
#define JFG_B27_MODEL_ATTACH_01E4           0x01E4
#define JFG_B27_MODEL_ATTACH_023A           0x023A
#define JFG_B27_MODEL_ATTACH_02C3           0x02C3

/* 2D polygon vertex stored in gMod003_squadstidyeventlist_data_5[]. */
typedef struct JfgB27RegionVertex {
    s16 x;                              /* 0x00 */
    s16 z;                              /* 0x02 */
} JfgB27RegionVertex;

STATIC_ASSERT(sizeof(JfgB27RegionVertex) == 4, "JfgB27RegionVertex must be 4 bytes");

/* 44-byte AI region entry stored in gMod003_squadstidyeventlist_data_6[]. */
typedef struct JfgB27Region {
    u32 vertices_word;                  /* 0x00 (JfgB27RegionVertex *) */
    s32 vertex_count;                   /* 0x04 */
    s16 min_y;                          /* 0x08 */
    s16 max_y;                          /* 0x0A */
    u32 prev_word;                      /* 0x0C (JfgB27Region *) */
    u32 next_word;                      /* 0x10 (JfgB27Region *) */
    s32 flags;                          /* 0x14 */
    u32 bsp_tree_word;                  /* 0x18 */
    s32 field_1C;                       /* 0x1C */
    union {
        u32 attached_obj_word;          /* 0x20 (after BindRegionsToObjects) */
        struct {
            s16 attach_x;               /* 0x20 */
            s16 attach_y;               /* 0x22 */
            s16 attach_z;               /* 0x24 */
            s16 pad_26;                 /* 0x26 */
        } attach_pos;
    } attach;                           /* 0x20..0x27 */
    u8 param_28;                        /* 0x28 */
    u8 param_29;                        /* 0x29 */
    u8 param_2A;                        /* 0x2A */
    u8 pad_2B;                          /* 0x2B */
} JfgB27Region;

STATIC_ASSERT(sizeof(JfgB27Region) == 0x2C, "JfgB27Region must be 44 bytes");
STATIC_ASSERT(offsetof(JfgB27Region, vertex_count) == 0x04, "JfgB27Region.vertex_count mismatch");
STATIC_ASSERT(offsetof(JfgB27Region, min_y) == 0x08, "JfgB27Region.min_y mismatch");
STATIC_ASSERT(offsetof(JfgB27Region, max_y) == 0x0A, "JfgB27Region.max_y mismatch");
STATIC_ASSERT(offsetof(JfgB27Region, prev_word) == 0x0C, "JfgB27Region.prev_word mismatch");
STATIC_ASSERT(offsetof(JfgB27Region, next_word) == 0x10, "JfgB27Region.next_word mismatch");
STATIC_ASSERT(offsetof(JfgB27Region, flags) == 0x14, "JfgB27Region.flags mismatch");
STATIC_ASSERT(offsetof(JfgB27Region, bsp_tree_word) == 0x18, "JfgB27Region.bsp_tree_word mismatch");
STATIC_ASSERT(offsetof(JfgB27Region, field_1C) == 0x1C, "JfgB27Region.field_1C mismatch");
STATIC_ASSERT(offsetof(JfgB27Region, attach) == 0x20, "JfgB27Region.attach mismatch");
STATIC_ASSERT(offsetof(JfgB27Region, param_28) == 0x28, "JfgB27Region.param_28 mismatch");
STATIC_ASSERT(offsetof(JfgB27Region, param_29) == 0x29, "JfgB27Region.param_29 mismatch");
STATIC_ASSERT(offsetof(JfgB27Region, param_2A) == 0x2A, "JfgB27Region.param_2A mismatch");

/* 16-byte AI sensory event entry in gMod003_squadstidyeventlist_bss_28[16]. */
typedef struct JfgB27SquadEventEntry {
    s16 pos_x;                          /* 0x00 */
    s16 pos_y;                          /* 0x02 */
    s16 pos_z;                          /* 0x04 */
    u8 sense_flags;                     /* 0x06 */
    u8 event_type;                      /* 0x07 */
    u8 active;                          /* 0x08 */
    u8 sfx_id;                          /* 0x09 */
    u8 pad_0A[2];                       /* 0x0A..0x0B */
    u32 source_word;                    /* 0x0C */
} JfgB27SquadEventEntry;

STATIC_ASSERT(sizeof(JfgB27SquadEventEntry) == 0x10, "JfgB27SquadEventEntry must be 16 bytes");
STATIC_ASSERT(offsetof(JfgB27SquadEventEntry, sense_flags) == 0x06, "JfgB27SquadEventEntry.sense_flags mismatch");
STATIC_ASSERT(offsetof(JfgB27SquadEventEntry, event_type) == 0x07, "JfgB27SquadEventEntry.event_type mismatch");
STATIC_ASSERT(offsetof(JfgB27SquadEventEntry, active) == 0x08, "JfgB27SquadEventEntry.active mismatch");
STATIC_ASSERT(offsetof(JfgB27SquadEventEntry, sfx_id) == 0x09, "JfgB27SquadEventEntry.sfx_id mismatch");
STATIC_ASSERT(offsetof(JfgB27SquadEventEntry, source_word) == 0x0C, "JfgB27SquadEventEntry.source_word mismatch");

/* Level item stream record headers parsed by squadsInitAIArrays. */
typedef struct JfgB27RomdefItemHeader {
    s16 type;                           /* 0x00 */
    u8 size;                            /* 0x02 */
} JfgB27RomdefItemHeader;

typedef struct JfgB27RomdefRegionVertex {
    s16 type;                           /* 0x00 (5) */
    u8 size;                            /* 0x02 */
    u8 pad_03;                          /* 0x03 */
    s16 pos_x;                          /* 0x04 */
    s16 pos_y;                          /* 0x06 */
    s16 pos_z;                          /* 0x08 */
    u8 region_idx;                      /* 0x0A */
    u8 vertex_idx;                      /* 0x0B */
} JfgB27RomdefRegionVertex;

STATIC_ASSERT(offsetof(JfgB27RomdefRegionVertex, pos_x) == 0x04, "JfgB27RomdefRegionVertex.pos_x mismatch");
STATIC_ASSERT(offsetof(JfgB27RomdefRegionVertex, region_idx) == 0x0A, "JfgB27RomdefRegionVertex.region_idx mismatch");
STATIC_ASSERT(offsetof(JfgB27RomdefRegionVertex, vertex_idx) == 0x0B, "JfgB27RomdefRegionVertex.vertex_idx mismatch");

typedef struct JfgB27RomdefRegionDef {
    s16 type;                           /* 0x00 (0x69) */
    u8 size;                            /* 0x02 */
    u8 pad_03;                          /* 0x03 */
    s16 attach_x;                       /* 0x04 */
    s16 attach_y;                       /* 0x06 */
    s16 attach_z;                       /* 0x08 */
    u8 region_idx;                      /* 0x0A */
    u8 flags;                           /* 0x0B */
    u8 parent_region_idx;               /* 0x0C */
    u8 has_attach;                      /* 0x0D */
    u8 param_0E;                        /* 0x0E */
    u8 param_0F;                        /* 0x0F */
    u8 param_10;                        /* 0x10 */
} JfgB27RomdefRegionDef;

STATIC_ASSERT(offsetof(JfgB27RomdefRegionDef, attach_x) == 0x04, "JfgB27RomdefRegionDef.attach_x mismatch");
STATIC_ASSERT(offsetof(JfgB27RomdefRegionDef, region_idx) == 0x0A, "JfgB27RomdefRegionDef.region_idx mismatch");
STATIC_ASSERT(offsetof(JfgB27RomdefRegionDef, parent_region_idx) == 0x0C, "JfgB27RomdefRegionDef.parent_region_idx mismatch");
STATIC_ASSERT(offsetof(JfgB27RomdefRegionDef, has_attach) == 0x0D, "JfgB27RomdefRegionDef.has_attach mismatch");
STATIC_ASSERT(offsetof(JfgB27RomdefRegionDef, param_10) == 0x10, "JfgB27RomdefRegionDef.param_10 mismatch");

typedef struct JfgB27Actor JfgB27Actor;

/* Squaddie runtime state slice at squaddie->state (+0x68). */
typedef struct JfgB27SquaddieState {
    u8 pad_00[0x24];                    /* 0x00..0x23 */
    JfgB27Actor *owner_obj;             /* 0x24 */
} JfgB27SquaddieState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB27SquaddieState, owner_obj) == 0x24, "JfgB27SquaddieState.owner_obj mismatch");
#endif

/* Squadron controller state slice at squadron->state (+0x68). */
typedef struct JfgB27SquadronState {
    u8 pad_00[0x28];                    /* 0x00..0x27 */
    u16 flags_28;                       /* 0x28 */
#if UINTPTR_MAX == 0xFFFFFFFFU
    u8 pad_2A[0x2A];                    /* 0x2A..0x53 */
#else
    u8 pad_2A[0x2E];                    /* 0x2A..0x57 */
#endif
    JfgB27Actor *leader_obj;            /* 0x54 */
} JfgB27SquadronState;

STATIC_ASSERT(offsetof(JfgB27SquadronState, flags_28) == 0x28, "JfgB27SquadronState.flags_28 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB27SquadronState, leader_obj) == 0x54, "JfgB27SquadronState.leader_obj mismatch");
#endif

/* Shared world actor object slice used by GetAttachObject / DoSquaddiesCollide. */
struct JfgB27Actor {
    u8 pad_00[0x0C];                    /* 0x00..0x0B */
    Vec3f pos;                          /* 0x0C..0x17 */
    u8 pad_18[0x32];                    /* 0x18..0x49 */
    s16 model_id;                       /* 0x4A */
#if UINTPTR_MAX == 0xFFFFFFFFU
    u8 pad_4C[0x1C];                    /* 0x4C..0x67 */
#else
    u8 pad_4C[0x20];                    /* 0x4C..0x6B */
#endif
    OpaquePtr state;                    /* 0x68 */
#if UINTPTR_MAX == 0xFFFFFFFFU
    u8 pad_6C[0x34];                    /* 0x6C..0x9F */
#else
    u8 pad_70[0x30];                    /* 0x70..0x9F */
#endif
    u8 queued_for_removal_A0;           /* 0xA0 */
};

STATIC_ASSERT(offsetof(JfgB27Actor, pos) == 0x0C, "JfgB27Actor.pos mismatch");
STATIC_ASSERT(offsetof(JfgB27Actor, model_id) == 0x4A, "JfgB27Actor.model_id mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB27Actor, state) == 0x68, "JfgB27Actor.state mismatch");
STATIC_ASSERT(offsetof(JfgB27Actor, queued_for_removal_A0) == 0xA0, "JfgB27Actor.queued_for_removal_A0 mismatch");
#endif

/* Zero-cast ABI helpers for mod_ai_patrol_init.c. */
static inline JfgB27Actor **jfgB27GetObjList(s32 *out_start, s32 *out_end) {
    OpaquePtr raw = objGetObjList(out_start, out_end);
    return raw;
}

static inline JfgB27Actor **jfgB27GetSquadronList(s32 *out_count) {
    OpaquePtr raw = squadsGetSquadronList(out_count);
    return raw;
}

static inline u32 jfgB27F32ToSaturatedU32(f32 val) {
    if ((val < 0.0f) || (val >= 4294967296.0f)) {
        return 0xFFFFFFFFU;
    }
    return (u32)val;
}

static inline JfgB27Region *jfgB27GetRegionsBase(void) {
    return (JfgB27Region *)(uintptr_t)(u32)gMod003_squadstidyeventlist_data_6;
}

static inline void jfgB27SetRegionsBase(OpaquePtr mem) {
    gMod003_squadstidyeventlist_data_6 = (s32)(uintptr_t)mem;
}

static inline JfgB27RegionVertex *jfgB27GetVerticesPool(void) {
    return (JfgB27RegionVertex *)(uintptr_t)(u32)gMod003_squadstidyeventlist_data_5;
}

static inline void jfgB27SetVerticesPool(OpaquePtr mem) {
    gMod003_squadstidyeventlist_data_5 = (s32)(uintptr_t)mem;
}

static inline JfgB27RegionVertex *jfgB27GetRegionVertices(const JfgB27Region *region) {
    return (JfgB27RegionVertex *)(uintptr_t)region->vertices_word;
}

static inline void jfgB27SetRegionVertices(JfgB27Region *region, const JfgB27RegionVertex *verts) {
    region->vertices_word = (u32)(uintptr_t)verts;
}

static inline JfgB27Region *jfgB27GetRegionPrev(const JfgB27Region *region) {
    return (JfgB27Region *)(uintptr_t)region->prev_word;
}

static inline void jfgB27SetRegionPrev(JfgB27Region *region, const JfgB27Region *prev) {
    region->prev_word = (u32)(uintptr_t)prev;
}

static inline JfgB27Region *jfgB27GetRegionNext(const JfgB27Region *region) {
    return (JfgB27Region *)(uintptr_t)region->next_word;
}

static inline void jfgB27SetRegionNext(JfgB27Region *region, const JfgB27Region *next) {
    region->next_word = (u32)(uintptr_t)next;
}

static inline void jfgB27SetRegionAttachedObj(JfgB27Region *region, OpaquePtr obj) {
    region->attach.attached_obj_word = (u32)(uintptr_t)obj;
}

static inline s32 jfgB27RegionToWord(const JfgB27Region *region) {
    return (s32)(uintptr_t)region;
}

static inline void jfgB27ClearBss6Byte(void) {
    /* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_6 as s32 instead of s8. */
    u8 *flag_byte = (u8 *)(void *)&gMod003_squadstidyeventlist_bss_6;
    *flag_byte = 0U;
}

static inline void jfgB27FreeHandle(OpaquePtr ptr) {
    (void)ptr;
    /* TODO: binary passes ptr in $a0; game_api.h types mmFree(void). */
    mmFree();
}

static inline void jfgB27FreeWordHandle(s32 word) {
    (void)word;
    /* TODO: binary passes word in $a0; game_api.h types mmFree(void). */
    mmFree();
}

static inline void jfgB27CreateBSPFromRegion(JfgB27Region *region) {
    (void)region;
    /* TODO: binary passes region in $a0; game_api.h types CreateBSPFromRegion(void). */
    CreateBSPFromRegion();
}

static inline JfgB27SquadEventEntry *jfgB27GetEventList(void) {
    OpaquePtr raw = &gMod003_squadstidyeventlist_bss_28;
    return raw;
}

static inline u32 jfgB27OpaqueToWord(OpaquePtr ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline JfgB27RomdefItemHeader *jfgB27RomdefItemAt(OpaquePtr base_raw, s32 offset) {
    u8 *base = base_raw;
    OpaquePtr item_raw = &base[offset];
    return item_raw;
}

static inline JfgB27RomdefRegionVertex *jfgB27RomdefAsVertex(JfgB27RomdefItemHeader *item) {
    OpaquePtr raw = item;
    return raw;
}

static inline JfgB27RomdefRegionDef *jfgB27RomdefAsRegionDef(JfgB27RomdefItemHeader *item) {
    OpaquePtr raw = item;
    return raw;
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B27_H */
