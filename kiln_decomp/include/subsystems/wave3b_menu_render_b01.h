#ifndef SUBSYSTEMS_WAVE3B_MENU_RENDER_B01_H
#define SUBSYSTEMS_WAVE3B_MENU_RENDER_B01_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for animation path
 * decoding and object/ray hitbox collision helpers:
 *   - src/game/menu/options_menu.c
 *   - src/game/menu/options_menu_ext.c
 */

#define JFG_MM_TAG_HIT_ALLOC         0xFFFF
#define JFG_MM_TAG_ANIMPATH          0x4080F0FF

#define JFG_HIT_ALLOC_2D_BYTES       0x140
#define JFG_HIT_ALLOC_LIST_BYTES     0x400
#define JFG_HIT_VECTOR_MAX_RESULTS   0x28

#define JFG_ANIM_SND_SLOT_COUNT      16
#define JFG_ANIM_PATH_LOOP_FLAG      0x80U
#define JFG_ANIM_PATH_PARAM_MASK     0x7FU
#define JFG_ANIM_NODE_SCALE_BASE     0x3F000000
#define JFG_ANIM_NODE_POS_SCALE      0.125f
#define JFG_ANIM_NODE_SPEED_DAMP     0.390625f
#define JFG_ANIM_NODE_DUR_SCALE      0.5f

#define JFG_HIT_MODEL_SKIP_ID        0xE6
#define JFG_HIT_OBJ_TYPE_PLAYER      1
#define JFG_HIT_OBJ_TYPE_ALT         2
#define JFG_HIT_OBJ_TYPE_ACTOR       0x18
#define JFG_HIT_OBJ_TYPE_PROP        0x5A

#define JFG_HIT_SHAPE_SPHERE         1
#define JFG_HIT_SHAPE_CYLINDER       2
#define JFG_HIT_SUB_FLAG_DISABLED    0x40U
#define JFG_HIT_SUB_FLAG_DIRTY       0x80U

#define JFG_HIT_FLAG_08_ACTIVE       0x80U
#define JFG_HIT_FLAG_08_MASK         0xBFU
#define JFG_HIT_FLAG_0A_SUB_HIT      0x20U
#define JFG_HIT_FLAG_0A_HIT          0x40U
#define JFG_HIT_DEFAULT_HEALTH       0x64
#define JFG_HIT_ACTOR_STATE_PUSH_BIT 0x80U

/* Decoded animation path node (44 bytes on 32-bit N64). */
typedef struct Wave3bMenuRenderJfgAnimPathNode {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s8 param_06;                    /* 0x06 */
    s8 path_mode_07;                     /* 0x07 */
    f32 speed;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C */
    s16 ang_vel_x;                  /* 0x18 */
    s16 ang_vel_y;                  /* 0x1A */
    s16 ang_vel_z;                  /* 0x1C */
    u8 link_tag;                    /* 0x1E */
    u8 reserved_1F;                 /* 0x1F */
    f32 duration;                   /* 0x20 */
    struct Wave3bMenuRenderJfgAnimPathNode *prev;   /* 0x24 */
    struct Wave3bMenuRenderJfgAnimPathNode *next;   /* 0x28 */
} Wave3bMenuRenderJfgAnimPathNode;

STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgAnimPathNode, speed) == 0x08, "JfgAnimPathNode.speed offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgAnimPathNode, pos) == 0x0C, "JfgAnimPathNode.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgAnimPathNode, ang_vel_x) == 0x18, "JfgAnimPathNode.ang_vel_x offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgAnimPathNode, link_tag) == 0x1E, "JfgAnimPathNode.link_tag offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgAnimPathNode, duration) == 0x20, "JfgAnimPathNode.duration offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(Wave3bMenuRenderJfgAnimPathNode) == 0x2C, "JfgAnimPathNode must be 44 bytes");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgAnimPathNode, prev) == 0x24, "JfgAnimPathNode.prev offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgAnimPathNode, next) == 0x28, "JfgAnimPathNode.next offset mismatch");
#endif

/* Animation path header block stored in animpath[id] (52 bytes on 32-bit N64). */
typedef struct Wave3bMenuRenderJfgAnimPathEntry {
    u8 param_00;                    /* 0x00 */
    u8 remaining_nodes;             /* 0x01 */
    s16 param_02;                   /* 0x02 */
    s16 param_04;                   /* 0x04 */
    u8 param_06;                    /* 0x06 */
    u8 param_07;                    /* 0x07 */
    OpaquePtr obj;                  /* 0x08 */
    f32 rate_0C;                    /* 0x0C */
    f32 progress_10;                /* 0x10 */
    u8 cur_06;                      /* 0x14 */
    u8 cur_07;                      /* 0x15 */
    u8 flags_16;                    /* 0x16 */
    u8 node_count;                  /* 0x17 */
    Wave3bMenuRenderJfgAnimPathNode *cur_node;      /* 0x18 */
    f32 timer_1C;                   /* 0x1C */
    Wave3bMenuRenderJfgAnimPathNode *nodes;         /* 0x20 */
    u8 reserved_24[0x10];           /* 0x24..0x33 */
} Wave3bMenuRenderJfgAnimPathEntry;

STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgAnimPathEntry, param_04) == 0x04, "JfgAnimPathEntry.param_04 offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgAnimPathEntry, obj) == 0x08, "JfgAnimPathEntry.obj offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(Wave3bMenuRenderJfgAnimPathEntry) == 0x34, "JfgAnimPathEntry must be 52 bytes");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgAnimPathEntry, flags_16) == 0x16, "JfgAnimPathEntry.flags_16 offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgAnimPathEntry, node_count) == 0x17, "JfgAnimPathEntry.node_count offset mismatch");
STATIC_ASSERT(offsetof(Wave3bMenuRenderJfgAnimPathEntry, nodes) == 0x20, "JfgAnimPathEntry.nodes offset mismatch");
#endif

/* ROM animation path descriptor header preceding the packed node bitstream. */
typedef struct JfgAnimPathRomHeader {
    u8 node_count;                  /* 0x00 */
    u8 param_01;                    /* 0x01 */
    s16 param_02;                   /* 0x02 */
    s16 param_04;                   /* 0x04 */
    u8 param_06;                    /* 0x06 */
    u8 param_07;                    /* 0x07 */
} JfgAnimPathRomHeader;

STATIC_ASSERT(sizeof(JfgAnimPathRomHeader) == 0x08, "JfgAnimPathRomHeader must be 8 bytes");

/* Level header slice used by hitReset to size hit allocation pools. */
typedef struct JfgHitLevelHeader {
    u8 reserved_00[0xEE];           /* 0x00..0xED */
    s16 hit_entry_count;            /* 0xEE */
    s16 hit_block_count;            /* 0xF0 */
} JfgHitLevelHeader;

STATIC_ASSERT(offsetof(JfgHitLevelHeader, hit_entry_count) == 0xEE, "JfgHitLevelHeader.hit_entry_count offset mismatch");
STATIC_ASSERT(offsetof(JfgHitLevelHeader, hit_block_count) == 0xF0, "JfgHitLevelHeader.hit_block_count offset mismatch");

/* Model vertex record (10 bytes). */
typedef struct JfgHitModelVtx {
    s16 x;                          /* 0x00 */
    s16 y;                          /* 0x02 */
    s16 z;                          /* 0x04 */
    u8 r;                           /* 0x06 */
    u8 g;                           /* 0x07 */
    u8 b;                           /* 0x08 */
    u8 a;                           /* 0x09 */
} JfgHitModelVtx;

STATIC_ASSERT(sizeof(JfgHitModelVtx) == 0x0A, "JfgHitModelVtx must be 10 bytes");

/* Model hitbox sphere attachment record (12 bytes). */
typedef struct JfgHitAttachEntry {
    u16 vtx_idx;                    /* 0x00 */
    u8 reserved_02[0x06];           /* 0x02..0x07 */
    f32 radius;                     /* 0x08 */
} JfgHitAttachEntry;

STATIC_ASSERT(sizeof(JfgHitAttachEntry) == 0x0C, "JfgHitAttachEntry must be 12 bytes");
STATIC_ASSERT(offsetof(JfgHitAttachEntry, radius) == 0x08, "JfgHitAttachEntry.radius offset mismatch");

/* Model definition slice referenced by JfgHitModelInst->model_def. */
typedef struct JfgHitModelDef {
    u8 reserved_00[0x38];           /* 0x00..0x37 */
    JfgHitAttachEntry *attach_list; /* 0x38 */
    u8 reserved_3C[0x12];           /* 0x3C..0x4D */
    s8 anim_count;                  /* 0x4E */
} JfgHitModelDef;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitModelDef, attach_list) == 0x38, "JfgHitModelDef.attach_list offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelDef, anim_count) == 0x4E, "JfgHitModelDef.anim_count offset mismatch");
#endif

/* Model instance slice referenced via obj->model_slots[slot]. */
typedef struct JfgHitModelInst {
    JfgHitModelDef *model_def;      /* 0x00 */
    JfgHitModelVtx *vertices;       /* 0x04 */
    u8 reserved_08[0x68];           /* 0x08..0x6F */
    Vec3f *world_pts;               /* 0x70 */
} JfgHitModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitModelInst, vertices) == 0x04, "JfgHitModelInst.vertices offset mismatch");
STATIC_ASSERT(offsetof(JfgHitModelInst, world_pts) == 0x70, "JfgHitModelInst.world_pts offset mismatch");
#endif

/* Sub-sphere hitbox entry in JfgHitbox->sub_hits (52 bytes). */
typedef struct JfgHitSubSphere {
    s16 off_x;                      /* 0x00 */
    s16 off_y;                      /* 0x02 */
    s16 off_z;                      /* 0x04 */
    s16 health_06;                  /* 0x06 */
    u8 flags_08;                    /* 0x08 */
    s8 param_09;                    /* 0x09 */
    u16 flags_0A;                   /* 0x0A */
    Vec3f pos;                      /* 0x0C */
    Vec3f prev_pos;                 /* 0x18 */
    f32 radius_xz;                  /* 0x24 */
    f32 radius_y;                   /* 0x28 */
    s16 hit_cooldown_2C;                   /* 0x2C */
    s8 hit_hp_2E;                    /* 0x2E */
    s8 max_hp_2F;                    /* 0x2F */
    u8 shape_flags;                 /* 0x30 */
    s8 hit_state_31;                    /* 0x31 */
    s16 reserved_32;                /* 0x32 */
} JfgHitSubSphere;

STATIC_ASSERT(sizeof(JfgHitSubSphere) == 0x34, "JfgHitSubSphere must be 52 bytes");
STATIC_ASSERT(offsetof(JfgHitSubSphere, flags_0A) == 0x0A, "JfgHitSubSphere.flags_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgHitSubSphere, pos) == 0x0C, "JfgHitSubSphere.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgHitSubSphere, prev_pos) == 0x18, "JfgHitSubSphere.prev_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgHitSubSphere, radius_xz) == 0x24, "JfgHitSubSphere.radius_xz offset mismatch");
STATIC_ASSERT(offsetof(JfgHitSubSphere, radius_y) == 0x28, "JfgHitSubSphere.radius_y offset mismatch");
STATIC_ASSERT(offsetof(JfgHitSubSphere, shape_flags) == 0x30, "JfgHitSubSphere.shape_flags offset mismatch");

struct JfgHitActorObj;

/* Primary object hitbox descriptor pointed to by obj->hitbox (0x4C) and ray query. */
typedef struct JfgHitbox {
    s16 off_x;                      /* 0x00 */
    s16 off_y;                      /* 0x02 */
    s16 off_z;                      /* 0x04 */
    s16 health_06;                  /* 0x06 */
    u8 flags_08;                    /* 0x08 */
    s8 hit_group;                   /* 0x09 */
    u16 flags_0A;                   /* 0x0A */
    Vec3f pos;                      /* 0x0C */
    Vec3f prev_pos;                 /* 0x18 */
    f32 radius_xz;                  /* 0x24 */
    f32 radius_y;                   /* 0x28 */
    s16 hit_cooldown_2C;                   /* 0x2C */
    s8 hit_hp_2E;                    /* 0x2E */
    s8 max_hp_2F;                    /* 0x2F */
    u8 shape_flags;                 /* 0x30 */
    s8 hit_state_31;                    /* 0x31 */
    s16 sub_count;                  /* 0x32 */
    f32 mass;                       /* 0x34 */
    f32 impulse_scale;              /* 0x38 */
    struct JfgHitActorObj *hit_by;  /* 0x3C */
    JfgHitSubSphere *sub_hits;      /* 0x40 */
} JfgHitbox;

STATIC_ASSERT(offsetof(JfgHitbox, pos) == 0x0C, "JfgHitbox.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgHitbox, prev_pos) == 0x18, "JfgHitbox.prev_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgHitbox, radius_xz) == 0x24, "JfgHitbox.radius_xz offset mismatch");
STATIC_ASSERT(offsetof(JfgHitbox, shape_flags) == 0x30, "JfgHitbox.shape_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgHitbox, sub_count) == 0x32, "JfgHitbox.sub_count offset mismatch");
STATIC_ASSERT(offsetof(JfgHitbox, mass) == 0x34, "JfgHitbox.mass offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitbox, hit_by) == 0x3C, "JfgHitbox.hit_by offset mismatch");
STATIC_ASSERT(offsetof(JfgHitbox, sub_hits) == 0x40, "JfgHitbox.sub_hits offset mismatch");
#endif

/* Actor state block referenced via obj->state_ptr (0x68) in menu_helper_17. */
typedef struct JfgHitActorState {
    u8 reserved_00[0x190];          /* 0x000..0x18F */
    u8 hit_flags_190;               /* 0x190 */
    u8 reserved_191[0x68];          /* 0x191..0x1F8 */
    u8 interact_flag_1F9;                    /* 0x1F9 */
    u8 reserved_1FA[0x15A];         /* 0x1FA..0x353 */
    f32 push_x;                     /* 0x354 */
    f32 reserved_358;               /* 0x358 */
    f32 push_z;                     /* 0x35C */
} JfgHitActorState;

STATIC_ASSERT(offsetof(JfgHitActorState, hit_flags_190) == 0x190, "JfgHitActorState.hit_flags_190 offset mismatch");
STATIC_ASSERT(offsetof(JfgHitActorState, interact_flag_1F9) == 0x1F9, "JfgHitActorState.interact_flag_1F9 offset mismatch");
STATIC_ASSERT(offsetof(JfgHitActorState, push_x) == 0x354, "JfgHitActorState.push_x offset mismatch");
STATIC_ASSERT(offsetof(JfgHitActorState, push_z) == 0x35C, "JfgHitActorState.push_z offset mismatch");

/* Object instance slice used by hitbox initialization and raycast helpers. */
typedef struct JfgHitActorObj {
    s16 rot_x;                      /* 0x00 */
    s16 rot_y;                      /* 0x02 */
    s16 rot_z;                      /* 0x04 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C */
    u8 reserved_18[0x22];           /* 0x18..0x39 */
    s8 active_model_slot;           /* 0x3A */
    u8 reserved_3B[0x0D];           /* 0x3B..0x47 */
    s16 obj_type;                   /* 0x48 */
    s16 model_id;                   /* 0x4A */
    JfgHitbox *hitbox;              /* 0x4C */
    u8 reserved_50[0x18];           /* 0x50..0x67 */
    OpaquePtr state_ptr;            /* 0x68 */
    JfgHitModelInst **model_slots;  /* 0x6C */
} JfgHitActorObj;

STATIC_ASSERT(offsetof(JfgHitActorObj, scale) == 0x08, "JfgHitActorObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgHitActorObj, pos) == 0x0C, "JfgHitActorObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgHitActorObj, active_model_slot) == 0x3A, "JfgHitActorObj.active_model_slot offset mismatch");
STATIC_ASSERT(offsetof(JfgHitActorObj, obj_type) == 0x48, "JfgHitActorObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgHitActorObj, model_id) == 0x4A, "JfgHitActorObj.model_id offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgHitActorObj, hitbox) == 0x4C, "JfgHitActorObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgHitActorObj, state_ptr) == 0x68, "JfgHitActorObj.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgHitActorObj, model_slots) == 0x6C, "JfgHitActorObj.model_slots offset mismatch");
#endif

/* Hit result entry populated by hitVectorCheck in gEngineStateVar_591 (28 bytes on 32-bit N64). */
typedef struct JfgHitVectorEntry {
    JfgHitActorObj *hit_obj;        /* 0x00 */
    JfgHitbox *hitbox;              /* 0x04 */
    OpaquePtr hit_part;             /* 0x08 */
    f32 dist_sq;                    /* 0x0C */
    Vec3f hit_pos;                  /* 0x10 */
} JfgHitVectorEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgHitVectorEntry) == 0x1C, "JfgHitVectorEntry must be 28 bytes");
STATIC_ASSERT(offsetof(JfgHitVectorEntry, dist_sq) == 0x0C, "JfgHitVectorEntry.dist_sq offset mismatch");
STATIC_ASSERT(offsetof(JfgHitVectorEntry, hit_pos) == 0x10, "JfgHitVectorEntry.hit_pos offset mismatch");
#endif

/* Inline ABI adapters bridging game_api.h types without casts in .c files. */
static inline Wave3bMenuRenderJfgAnimPathEntry **jfgGetAnimPathTable(void) {
    OpaquePtr raw = animpath;
    return raw;
}

static inline BytePtr jfgAnimPathNodeAsBytes(Wave3bMenuRenderJfgAnimPathNode *node) {
    OpaquePtr raw = node;
    return raw;
}

static inline Wave3bMenuRenderJfgAnimPathNode *jfgAnimPathTrailNodes(Wave3bMenuRenderJfgAnimPathEntry *entry) {
    OpaquePtr raw = entry + 1;
    return raw;
}

static inline s32 *jfgGetAnimSndSlots(void) {
    OpaquePtr raw = &gEngineStateVar_577;
    return raw;
}

static inline const u32 *jfgGetAnimPathDataTable(void) {
    OpaquePtr raw = gEngineDataVar_498;
    return raw;
}

static inline const JfgAnimPathRomHeader *jfgGetAnimPathRomHeader(const u32 *table, u32 byte_offset) {
    const u8 *base = (const u8 *)table;
    OpaquePtr raw = (OpaquePtr)(uintptr_t)(base + byte_offset);
    return raw;
}

static inline OpaquePtr jfgGetAnimPathRomStream(const JfgAnimPathRomHeader *hdr) {
    return (OpaquePtr)(uintptr_t)(hdr + 1);
}

static inline const JfgHitLevelHeader *jfgGetHitLevelHeader(void) {
    OpaquePtr raw = levelGetLevel();
    return raw;
}

static inline JfgHitVectorEntry *jfgGetHitVectorBuffer(void) {
    OpaquePtr raw = &gEngineStateVar_591;
    return raw;
}

static inline BytePtr jfgGetHitVectorBufferBytes(void) {
    OpaquePtr raw = &gEngineStateVar_591;
    return raw;
}

#endif /* SUBSYSTEMS_WAVE3B_MENU_RENDER_B01_H */
