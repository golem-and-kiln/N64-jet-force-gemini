#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B11_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B11_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/ai/mod_ai_17.c and
 * src/game/modules/ai/mod_ai_17_helpers.c (batch wave7_mods_ai_b11).
 */

/* Smart squadron navigation & pathfinding constants. */
#define JFG_SMART_PATH_POOL_BYTES          0x1080
#define JFG_SMART_VISITED_CACHE_BYTES      0x200
#define JFG_SMART_SEARCH_GEN_INIT          0x3F
#define JFG_SMART_SLOT_COUNT               4
#define JFG_SMART_SLOT_TTL_INIT            0x1E
#define JFG_SMART_RECORDS_ALLOC_BYTES      0x500
#define JFG_SMART_FALLBACK_TIMER_TICKS     0x32U
#define JFG_SMART_RND_TIMER_MIN            0x0A
#define JFG_SMART_RND_TIMER_MAX            0x19

#define JFG_SMART_CLEARANCE_PAD            10.0f
#define JFG_SMART_MIN_EDGE_DIFF_ANGLE      (-0x200)
#define JFG_SMART_COMBAT_ANGLE_LIMIT       0x2000
#define JFG_SMART_RETREAT_ANGLE_POS        0x4E20
#define JFG_SMART_RETREAT_ANGLE_NEG        (-0x4E1F)
#define JFG_SMART_LOS_SNAP_DIST_THRESHOLD  0x11U

#define JFG_SMART_OBJ_TYPE_PLAYER          1
#define JFG_SMART_OBJ_TYPE_ACTOR           0x18
#define JFG_SMART_OBJ_TYPE_SPECIAL         0x5B
#define JFG_SMART_SQUAD_TYPE_ESCORT        0x8D

#define JFG_SMART_REGION_FLAG_ACTIVE       0x01
#define JFG_SMART_REGION_FLAG_DISABLED     0x04
#define JFG_SMART_REGION_FLAG_OBJECT       0x08

#define JFG_SMART_MEMBER_FLAG0_DEAD_OR_OFF 0x08
#define JFG_SMART_MEMBER_FLAG4_ENGAGED     0x01U
#define JFG_SMART_BADDY_FLAG24_AGGRO       0x10
#define JFG_SMART_SQUAD_FLAG28_ALT_WING    0x100U

#define JFG_SMART_NAV_FLAG3_ACTIVE         0x02U
#define JFG_SMART_NAV_FLAG3_IDLE           0x04U

#define JFG_SMART_MODE_WING_FOLLOW         2U
#define JFG_SMART_MODE_WING_ATTACK         3U
#define JFG_SMART_MODE_COMBAT_ALT          4U
#define JFG_SMART_MODE_ENGAGE              5U
#define JFG_SMART_MODE_IDLE                8U

/* Object model bounding box slice accessed via obj->model (+0x5C). */
typedef struct JfgSmartObjModel {
    u8 pad_00[0x100];                /* 0x00..0xFF */
    f32 bounds_x_max;                /* 0x100 */
    u8 pad_104[0x04];                /* 0x104..0x107 */
    f32 bounds_z_max;                /* 0x108 */
    f32 bounds_x_min;                /* 0x10C */
    u8 pad_110[0x04];                /* 0x110..0x113 */
    f32 bounds_z_min;                /* 0x114 */
} JfgSmartObjModel;

STATIC_ASSERT(offsetof(JfgSmartObjModel, bounds_x_max) == 0x100, "JfgSmartObjModel.bounds_x_max mismatch");
STATIC_ASSERT(offsetof(JfgSmartObjModel, bounds_z_max) == 0x108, "JfgSmartObjModel.bounds_z_max mismatch");
STATIC_ASSERT(offsetof(JfgSmartObjModel, bounds_x_min) == 0x10C, "JfgSmartObjModel.bounds_x_min mismatch");
STATIC_ASSERT(offsetof(JfgSmartObjModel, bounds_z_min) == 0x114, "JfgSmartObjModel.bounds_z_min mismatch");

/* Object hitbox slice accessed via obj->hitbox (+0x4C). */
typedef struct JfgSmartHitbox {
    u8 pad_00[0x24];                 /* 0x00..0x23 */
    f32 radius_xz;                   /* 0x24 */
} JfgSmartHitbox;

STATIC_ASSERT(offsetof(JfgSmartHitbox, radius_xz) == 0x24, "JfgSmartHitbox.radius_xz mismatch");

/* 32-byte per-squaddie smart navigation sub-state at member_state->nav_state (+0xB0). */
typedef struct JfgSmartNavState {
    u8 flags_00;                     /* 0x00 */
    s8 timer_01;                     /* 0x01 */
    u8 flags_02;                     /* 0x02 */
    u8 flags_03;                     /* 0x03 */
    s32 record_id;                   /* 0x04 */
    s16 pt0_x;                       /* 0x08 */
    s16 pt0_z;                       /* 0x0A */
    s16 pt1_x;                       /* 0x0C */
    s16 pt1_z;                       /* 0x0E */
    s16 pt2_x;                       /* 0x10 */
    s16 pt2_z;                       /* 0x12 */
    s16 dest_x;                      /* 0x14 */
    s16 dest_z;                      /* 0x16 */
    s32 reserved_18;                 /* 0x18 */
    s32 reserved_1C;                 /* 0x1C */
} JfgSmartNavState;

STATIC_ASSERT(sizeof(JfgSmartNavState) == 0x20, "JfgSmartNavState must be 32 bytes");
STATIC_ASSERT(offsetof(JfgSmartNavState, flags_03) == 0x03, "JfgSmartNavState.flags_03 mismatch");
STATIC_ASSERT(offsetof(JfgSmartNavState, record_id) == 0x04, "JfgSmartNavState.record_id mismatch");
STATIC_ASSERT(offsetof(JfgSmartNavState, dest_x) == 0x14, "JfgSmartNavState.dest_x mismatch");
STATIC_ASSERT(offsetof(JfgSmartNavState, dest_z) == 0x16, "JfgSmartNavState.dest_z mismatch");

/* Baddy definition entry returned by GetBaddyData(). */
typedef struct JfgSmartBaddyData {
    u8 pad_00[0x24];                 /* 0x00..0x23 */
    s32 flags_24;                    /* 0x24 */
    u8 pad_28[0x06];                 /* 0x28..0x2D */
    u8 update_timer_2E;              /* 0x2E */
} JfgSmartBaddyData;

STATIC_ASSERT(offsetof(JfgSmartBaddyData, flags_24) == 0x24, "JfgSmartBaddyData.flags_24 mismatch");
STATIC_ASSERT(offsetof(JfgSmartBaddyData, update_timer_2E) == 0x2E, "JfgSmartBaddyData.update_timer_2E mismatch");

typedef struct JfgSmartObject JfgSmartObject;

/* Squadron controller state attached at squad_obj->state_ptr (+0x68). */
typedef struct JfgSmartSquadState {
    u8 pad_00[0x28];                 /* 0x00..0x27 */
    u16 flags_28;                    /* 0x28 */
    u8 pad_2A[0x02];                 /* 0x2A..0x2B */
    u16 squad_type;                  /* 0x2C */
    u8 pad_2E[0x09];                 /* 0x2E..0x36 */
    u8 update_timer;                 /* 0x37 */
    u8 squad_mode_a;                 /* 0x38 */
    u8 squad_mode_b;                 /* 0x39 */
    u8 pad_3A[0x1E];                 /* 0x3A..0x57 */
    JfgSmartObject *member_head;     /* 0x58 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 pad_5C[0x08];                 /* 0x5C..0x63 */
#else
    u8 pad_60[0x04];                 /* 0x60..0x63 */
#endif
    u8 squad_id;                     /* 0x64 */
    u8 pad_65[0x15];                 /* 0x65..0x79 */
    s8 region_idx;                   /* 0x7A */
} JfgSmartSquadState;

STATIC_ASSERT(offsetof(JfgSmartSquadState, flags_28) == 0x28, "JfgSmartSquadState.flags_28 mismatch");
STATIC_ASSERT(offsetof(JfgSmartSquadState, squad_type) == 0x2C, "JfgSmartSquadState.squad_type mismatch");
STATIC_ASSERT(offsetof(JfgSmartSquadState, update_timer) == 0x37, "JfgSmartSquadState.update_timer mismatch");
STATIC_ASSERT(offsetof(JfgSmartSquadState, squad_mode_a) == 0x38, "JfgSmartSquadState.squad_mode_a mismatch");
STATIC_ASSERT(offsetof(JfgSmartSquadState, member_head) == 0x58, "JfgSmartSquadState.member_head mismatch");
#if UINTPTR_MAX <= 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSmartSquadState, squad_id) == 0x64, "JfgSmartSquadState.squad_id mismatch");
STATIC_ASSERT(offsetof(JfgSmartSquadState, region_idx) == 0x7A, "JfgSmartSquadState.region_idx mismatch");
#endif

/* Individual squaddie / actor state attached at member->state_ptr (+0x68). */
typedef struct JfgSmartMemberState {
    s32 flags_00;                    /* 0x00 */
    u16 flags_04;                    /* 0x04 */
    u8 pad_06[0x0F];                 /* 0x06..0x14 */
    u8 member_idx;                   /* 0x15 */
    u8 pad_16[0x04];                 /* 0x16..0x19 */
    u8 mission_id;                   /* 0x1A */
    u8 pad_1B[0x09];                 /* 0x1B..0x23 */
    JfgSmartObject *owner_obj;       /* 0x24 */
    JfgSmartObject *next_member;     /* 0x28 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 pad_2C[0x0C];                 /* 0x2C..0x37 */
#else
    u8 pad_30[0x04];                 /* 0x30..0x33 */
#endif
    Vec3f dest_pos;                  /* 0x38..0x43 */
    u8 pad_44[0x20];                 /* 0x44..0x63 */
    JfgSmartObject *target_obj;      /* 0x64 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 pad_68[0x48];                 /* 0x68..0xAF */
#else
    u8 pad_6C[0x40];                 /* 0x6C..0xAB */
#endif
    JfgSmartNavState *nav_state;     /* 0xB0 */
} JfgSmartMemberState;

STATIC_ASSERT(offsetof(JfgSmartMemberState, flags_04) == 0x04, "JfgSmartMemberState.flags_04 mismatch");
STATIC_ASSERT(offsetof(JfgSmartMemberState, member_idx) == 0x15, "JfgSmartMemberState.member_idx mismatch");
STATIC_ASSERT(offsetof(JfgSmartMemberState, mission_id) == 0x1A, "JfgSmartMemberState.mission_id mismatch");
#if UINTPTR_MAX <= 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSmartMemberState, owner_obj) == 0x24, "JfgSmartMemberState.owner_obj mismatch");
STATIC_ASSERT(offsetof(JfgSmartMemberState, next_member) == 0x28, "JfgSmartMemberState.next_member mismatch");
STATIC_ASSERT(offsetof(JfgSmartMemberState, dest_pos) == 0x38, "JfgSmartMemberState.dest_pos mismatch");
STATIC_ASSERT(offsetof(JfgSmartMemberState, target_obj) == 0x64, "JfgSmartMemberState.target_obj mismatch");
STATIC_ASSERT(offsetof(JfgSmartMemberState, nav_state) == 0xB0, "JfgSmartMemberState.nav_state mismatch");
#endif

/* Generic game object layout used by SquadronControlSmart and helpers. */
struct JfgSmartObject {
    u8 pad_00[0x0C];                 /* 0x00..0x0B */
    Vec3f pos;                       /* 0x0C..0x17 */
    u8 pad_18[0x22];                 /* 0x18..0x39 */
    s8 flags_3A;                     /* 0x3A */
    u8 pad_3B[0x0D];                 /* 0x3B..0x47 */
    s16 obj_type;                    /* 0x48 */
    u8 pad_4A[0x02];                 /* 0x4A..0x4B */
    JfgSmartHitbox *hitbox;          /* 0x4C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 pad_50[0x0C];                 /* 0x50..0x5B */
#else
    u8 pad_54[0x08];                 /* 0x54..0x5B */
#endif
    JfgSmartObjModel *model;         /* 0x5C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 pad_60[0x08];                 /* 0x60..0x67 */
#else
    u8 pad_64[0x04];                 /* 0x64..0x67 */
#endif
    OpaquePtr state_ptr;             /* 0x68 */
    u8 pad_6C[0x34];                 /* 0x6C..0x9F */
    u8 queued_for_removal;           /* 0xA0 */
};

STATIC_ASSERT(offsetof(JfgSmartObject, pos) == 0x0C, "JfgSmartObject.pos mismatch");
STATIC_ASSERT(offsetof(JfgSmartObject, flags_3A) == 0x3A, "JfgSmartObject.flags_3A mismatch");
STATIC_ASSERT(offsetof(JfgSmartObject, obj_type) == 0x48, "JfgSmartObject.obj_type mismatch");
#if UINTPTR_MAX <= 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSmartObject, hitbox) == 0x4C, "JfgSmartObject.hitbox mismatch");
STATIC_ASSERT(offsetof(JfgSmartObject, model) == 0x5C, "JfgSmartObject.model mismatch");
STATIC_ASSERT(offsetof(JfgSmartObject, state_ptr) == 0x68, "JfgSmartObject.state_ptr mismatch");
STATIC_ASSERT(offsetof(JfgSmartObject, queued_for_removal) == 0xA0, "JfgSmartObject.queued_for_removal mismatch");
#endif

/* 2D polygon vertex used by AI navigation regions. */
typedef struct Wave7ModsAiJfgRegionVertex {
    s16 x;                           /* 0x00 */
    s16 z;                           /* 0x02 */
} Wave7ModsAiJfgRegionVertex;

STATIC_ASSERT(sizeof(Wave7ModsAiJfgRegionVertex) == 4, "JfgRegionVertex must be 4 bytes");

/* AI navigation region polygon node. */
typedef struct JfgSmartRegion {
    Wave7ModsAiJfgRegionVertex *vertices;       /* 0x00 */
    s32 vertex_count;                /* 0x04 */
    u8 pad_08[0x08];                 /* 0x08..0x0F */
    struct JfgSmartRegion *next;     /* 0x10 */
    s32 flags;                       /* 0x14 */
    u8 pad_18[0x08];                 /* 0x18..0x1F */
    JfgSmartObject *attached_obj;    /* 0x20 */
} JfgSmartRegion;

#if UINTPTR_MAX <= 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSmartRegion, vertex_count) == 0x04, "JfgSmartRegion.vertex_count mismatch");
STATIC_ASSERT(offsetof(JfgSmartRegion, next) == 0x10, "JfgSmartRegion.next mismatch");
STATIC_ASSERT(offsetof(JfgSmartRegion, flags) == 0x14, "JfgSmartRegion.flags mismatch");
STATIC_ASSERT(offsetof(JfgSmartRegion, attached_obj) == 0x20, "JfgSmartRegion.attached_obj mismatch");
#endif

/* 20-byte smart squadron navigation record at gMod155_squadroncontrolsmart_bss_2. */
typedef struct Wave7ModsAiJfgSquadSmartRecord {
    s16 x0;                          /* 0x00 */
    s16 z0;                          /* 0x02 */
    s16 x1;                          /* 0x04 */
    s16 z1;                          /* 0x06 */
    u32 timestamp;                   /* 0x08 */
    s32 param4;                      /* 0x0C */
    s32 flags_10;                    /* 0x10 */
} Wave7ModsAiJfgSquadSmartRecord;

STATIC_ASSERT(sizeof(Wave7ModsAiJfgSquadSmartRecord) == 0x14, "JfgSquadSmartRecord must be 20 bytes");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadSmartRecord, timestamp) == 0x08, "JfgSquadSmartRecord.timestamp mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadSmartRecord, param4) == 0x0C, "JfgSquadSmartRecord.param4 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadSmartRecord, flags_10) == 0x10, "JfgSquadSmartRecord.flags_10 mismatch");

/* 16-byte cached target slot at gMod155_squadroncontrolsmart_bss_24. */
typedef struct JfgSquadSmartSlot {
    JfgSmartObject *target_obj;      /* 0x00 */
    s16 target_x;                    /* 0x04 */
    s16 target_z;                    /* 0x06 */
    OpaquePtr records_buf;           /* 0x08 */
    u8 ttl_timer;                    /* 0x0C */
    u8 combat_flag;                  /* 0x0D */
    u8 record_count;                 /* 0x0E */
    u8 pad_0F;                       /* 0x0F */
} JfgSquadSmartSlot;

#if UINTPTR_MAX <= 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgSquadSmartSlot) == 0x10, "JfgSquadSmartSlot must be 16 bytes");
STATIC_ASSERT(offsetof(JfgSquadSmartSlot, target_x) == 0x04, "JfgSquadSmartSlot.target_x mismatch");
STATIC_ASSERT(offsetof(JfgSquadSmartSlot, records_buf) == 0x08, "JfgSquadSmartSlot.records_buf mismatch");
STATIC_ASSERT(offsetof(JfgSquadSmartSlot, ttl_timer) == 0x0C, "JfgSquadSmartSlot.ttl_timer mismatch");
#endif

/* 132-byte candidate path entry in gMod155_squadroncontrolsmart_bss_1. */
typedef struct JfgSmartPathNode {
    s16 x[20];                       /* 0x00..0x27 */
    s16 z[20];                       /* 0x28..0x4F */
    u8 edge_ids[20];                 /* 0x50..0x63 */
    u8 region_ids[20];               /* 0x64..0x77 */
    u8 step_count;                   /* 0x78 */
    u8 flags_79;                     /* 0x79 */
    u8 pad_7A[2];                    /* 0x7A..0x7B */
    f32 path_len;                    /* 0x7C */
    s32 heuristic_dist_sq;           /* 0x80 */
} JfgSmartPathNode;

STATIC_ASSERT(sizeof(JfgSmartPathNode) == 0x84, "JfgSmartPathNode must be 132 bytes");
STATIC_ASSERT(offsetof(JfgSmartPathNode, z) == 0x28, "JfgSmartPathNode.z mismatch");
STATIC_ASSERT(offsetof(JfgSmartPathNode, edge_ids) == 0x50, "JfgSmartPathNode.edge_ids mismatch");
STATIC_ASSERT(offsetof(JfgSmartPathNode, region_ids) == 0x64, "JfgSmartPathNode.region_ids mismatch");
STATIC_ASSERT(offsetof(JfgSmartPathNode, step_count) == 0x78, "JfgSmartPathNode.step_count mismatch");
STATIC_ASSERT(offsetof(JfgSmartPathNode, path_len) == 0x7C, "JfgSmartPathNode.path_len mismatch");
STATIC_ASSERT(offsetof(JfgSmartPathNode, heuristic_dist_sq) == 0x80, "JfgSmartPathNode.heuristic_dist_sq mismatch");

/* Zero-cast ABI helpers. */

static inline JfgSmartObject *jfgSmartObjFromBytePtrPtr(BytePtr *raw) {
    OpaquePtr ptr = raw;
    return ptr;
}

static inline JfgSmartRegion *jfgSmartRegionFromBytePtrPtr(BytePtr *raw) {
    OpaquePtr ptr = raw;
    return ptr;
}

static inline BytePtr *jfgSmartRegionAsBytePtrPtr(JfgSmartRegion *region) {
    OpaquePtr ptr = region;
    return ptr;
}

static inline JfgSmartRegion *jfgSmartRegionFromWord(s32 word_addr) {
    return (JfgSmartRegion *)(uintptr_t)(u32)word_addr;
}

static inline JfgSmartRegion *jfgGetCurrentSmartRegion(void) {
    return jfgSmartRegionFromWord(gMod155_squadroncontrolsmart_bss_18);
}

static inline s32 jfgGetRegionIndex(JfgSmartRegion *region) {
    return GetRegionIndex((s32)(intptr_t)(void *)region);
}

static inline JfgSmartObject *jfgGetSmartSquaddieObj(void) {
    return gMod155_squadroncontrolsmart_bss_13;
}

static inline JfgSmartMemberState *jfgGetSmartMemberState(void) {
    return gMod155_squadroncontrolsmart_bss_14;
}

static inline JfgSmartSquadState *jfgGetSmartSquadState(void) {
    return gMod155_squadroncontrolsmart_bss_16;
}

static inline JfgSmartNavState *jfgGetSmartNavState(void) {
    return gMod155_squadroncontrolsmart_bss_17;
}

static inline Wave7ModsAiJfgSquadSmartRecord *jfgGetCurrentSmartRecord(void) {
    return gMod155_squadroncontrolsmart_bss_19;
}

static inline Wave7ModsAiJfgSquadSmartRecord *jfgGetSquadSmartRecords(void) {
    return gMod155_squadroncontrolsmart_bss_2;
}

static inline JfgSquadSmartSlot *jfgGetSquadSmartSlots(void) {
    OpaquePtr ptr = &gMod155_squadroncontrolsmart_bss_24;
    return ptr;
}

static inline JfgSmartSquadState *jfgGetObjSquadState(JfgSmartObject *obj) {
    return obj->state_ptr;
}

static inline JfgSmartMemberState *jfgGetObjMemberState(JfgSmartObject *obj) {
    return obj->state_ptr;
}

static inline JfgSmartObject **jfgGetSmartSquadronList(s32 *out_count) {
    OpaquePtr ptr = squadsGetSquadronList(out_count);
    return ptr;
}

static inline JfgSmartBaddyData *jfgGetSmartBaddyData(JfgSmartObject *obj) {
    OpaquePtr obj_raw = obj;
    return (JfgSmartBaddyData *)(uintptr_t)(u32)GetBaddyData(obj_raw);
}

static inline OpaquePtr jfgGetSmartPathPoolBuf(void) {
    return &gMod155_squadroncontrolsmart_bss_1;
}

static inline s32 jfgGetSmartPathPoolWordAddr(void) {
    return (s32)(intptr_t)(void *)&gMod155_squadroncontrolsmart_bss_1;
}

static inline OpaquePtr jfgGetSmartVisitedCacheBuf(void) {
    return &gMod155_squadroncontrolsmart_bss_7;
}

static inline JfgSmartPathNode *jfgSmartPathFromS32Ptr(s32 *raw) {
    OpaquePtr ptr = raw;
    return ptr;
}

static inline s32 jfgClampDistSqToS32(f32 dist_sq) {
    if ((dist_sq >= 0.0f) && (dist_sq < 4294967296.0f)) {
        return (s32)(u32)dist_sq;
    }
    return -1;
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B11_H */
