#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B16_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B16_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/ai/mod_ai_4_ops.c and
 * src/game/modules/ai/mod_ai_5.c (batch wave7_mods_ai_b16).
 */

/* Squaddie lighting, attachment, event sensing, and wander constants. */
#define JFG_B16_BLACK_ANT_MODEL_ID          0x8D
#define JFG_B16_SQUAD_BADDY_TYPE_GLOW       0x70U
#define JFG_B16_ACTOR_RENDER_SKIP_MODE      4
#define JFG_B16_ATTACH_OBJ_TYPE             0x76
#define JFG_B16_ATTACH_OBJ_PARAM_02         0x0E
#define JFG_B16_ATTACH_OBJ_PARAM_0A         0x28
#define JFG_B16_ATTACH_OBJ_PARAM_0B         8

#define JFG_B16_SQUADDIE_FLAG00_LIGHT_A     0x40U
#define JFG_B16_SQUADDIE_FLAG02_HAS_DEST    0x20U
#define JFG_B16_SQUADDIE_FLAG03_HIGH_EVENT  0x08U
#define JFG_B16_SQUADDIE_FLAG06_LIGHT_KEEP  0x04U
#define JFG_B16_SQUADDIE_FLAG06_LIGHT_KILL  0x08U
#define JFG_B16_SQUADDIE_FLAG08_LIGHT_B_ON  0x03U
#define JFG_B16_SQUADDIE_FLAG08_LIGHT_B_REQ 0x04U

#define JFG_B16_MISSION_FLAG91_TARGET_PLR   0x01U

#define JFG_B16_EVENT_COUNT                 16
#define JFG_B16_EVENT_SENSE_SOUND           0x01U
#define JFG_B16_EVENT_SENSE_NEAR_SIGHT      0x02U
#define JFG_B16_EVENT_SENSE_FAR_SIGHT       0x04U
#define JFG_B16_EVENT_TYPE_ONE              1U
#define JFG_B16_EVENT_TYPE_TWO              2U
#define JFG_B16_EVENT_TYPE_EIGHT            8U
#define JFG_B16_EVENT_TYPE_NINE             9U
#define JFG_B16_EVENT_DEFAULT_SOUND_VOL     0x40
#define JFG_B16_EVENT_FOV_UNIT_SCALE        0x5B
#define JFG_B16_EVENT_FAR_RANGE_SHIFT       6U
#define JFG_B16_EVENT_NEAR_RANGE_SHIFT      4U
#define JFG_B16_EVENT_PRIORITY_DIST_SHIFT   2U
#define JFG_B16_SQUAD_SUBSTATE_SKIP_NINE    4U
#define JFG_B16_SQUAD_BEHAVIOR_SKIP_ONE     0x11U

#define JFG_B16_OBJ_LIGHT_TYPE              1U
#define JFG_B16_OBJ_LIGHT_FALLOFF           3U
#define JFG_B16_OBJ_LIGHT_FLAGS             0x71U
#define JFG_B16_OBJ_LIGHT_RADIUS            0xA0

#define JFG_B16_WANDER_PROBE_STEPS          6
#define JFG_B16_WANDER_PROBE_CENTER         3
#define JFG_B16_WANDER_PROBE_ANGLE_SHIFT    12
#define JFG_B16_WANDER_STOP_DIST_SQ         600.0f
#define JFG_B16_WANDER_DEST_RETRIES         4
#define JFG_B16_WANDER_AWAY_JITTER          0x1770
#define JFG_B16_WANDER_DIST_MIN             0xC8
#define JFG_B16_WANDER_DIST_MAX             0x3E8

/* 44-byte AI region entry stored in gMod003_squadstidyeventlist_data_6[]. */
typedef struct JfgRegion {
    u32 vertices_addr;              /* 0x00 */
    s32 vertex_count;               /* 0x04 */
    s16 pad_08;                   /* 0x08 */
    s16 pad_0A;                   /* 0x0A */
    s32 pad_0C;                   /* 0x0C */
    s32 pad_10;                   /* 0x10 */
    s32 pad_14;                   /* 0x14 */
    s32 active_flag;                /* 0x18 */
    s32 pad_1C;                   /* 0x1C */
    u8 reserved_20[0x0C];           /* 0x20..0x2B */
} JfgRegion;

STATIC_ASSERT(sizeof(JfgRegion) == 0x2C, "JfgRegion must be 44 bytes");
STATIC_ASSERT(offsetof(JfgRegion, vertex_count) == 0x04, "JfgRegion.vertex_count mismatch");
STATIC_ASSERT(offsetof(JfgRegion, active_flag) == 0x18, "JfgRegion.active_flag mismatch");

/* 16-byte AI sensory event entry in gMod003_squadstidyeventlist_bss_28[16]. */
typedef struct JfgSquadEventEntry {
    s16 pos_x;                      /* 0x00 */
    s16 pos_y;                      /* 0x02 */
    s16 pos_z;                      /* 0x04 */
    u8 sense_flags;                 /* 0x06 */
    u8 event_type;                  /* 0x07 */
    u8 active;                      /* 0x08 */
    u8 sfx_id;                      /* 0x09 */
    u8 reserved_0A[2];              /* 0x0A..0x0B */
    u32 source_word;                /* 0x0C (pointer with tag in low 2 bits) */
} JfgSquadEventEntry;

STATIC_ASSERT(sizeof(JfgSquadEventEntry) == 0x10, "JfgSquadEventEntry must be 16 bytes");
STATIC_ASSERT(offsetof(JfgSquadEventEntry, sense_flags) == 0x06, "JfgSquadEventEntry.sense_flags mismatch");
STATIC_ASSERT(offsetof(JfgSquadEventEntry, event_type) == 0x07, "JfgSquadEventEntry.event_type mismatch");
STATIC_ASSERT(offsetof(JfgSquadEventEntry, active) == 0x08, "JfgSquadEventEntry.active mismatch");
STATIC_ASSERT(offsetof(JfgSquadEventEntry, sfx_id) == 0x09, "JfgSquadEventEntry.sfx_id mismatch");
STATIC_ASSERT(offsetof(JfgSquadEventEntry, source_word) == 0x0C, "JfgSquadEventEntry.source_word mismatch");

/* Spawn descriptor passed to objSetupObject for attached glow objects. */
typedef struct JfgSquaddieAttachSetup {
    s16 type_id;                    /* 0x00 */
    s8 param_02;                    /* 0x02 */
    s8 param_03;                    /* 0x03 */
    s16 pos_x;                      /* 0x04 */
    s16 pos_y;                      /* 0x06 */
    s16 pos_z;                      /* 0x08 */
    s8 param_0A;                    /* 0x0A */
    s8 param_0B;                    /* 0x0B */
    s8 param_0C;                    /* 0x0C */
    s8 reserved_0D;                 /* 0x0D */
} JfgSquaddieAttachSetup;

STATIC_ASSERT(offsetof(JfgSquaddieAttachSetup, pos_x) == 0x04, "JfgSquaddieAttachSetup.pos_x mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieAttachSetup, param_0A) == 0x0A, "JfgSquaddieAttachSetup.param_0A mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieAttachSetup, param_0C) == 0x0C, "JfgSquaddieAttachSetup.param_0C mismatch");

/* 24-byte object-attached dynamic light descriptor passed to addObjectLight. */
typedef struct JfgB16ObjectLightDesc {
    u8 type;                        /* 0x00 */
    u8 falloff_mode;                /* 0x01 */
    u8 flags;                       /* 0x02 */
    u8 joint_idx;                   /* 0x03 */
    s16 id;                         /* 0x04 */
    s16 offset_x;                   /* 0x06 */
    s16 offset_y;                   /* 0x08 */
    s16 offset_z;                   /* 0x0A */
    s16 radius;                     /* 0x0C */
    s16 cylinder_height;            /* 0x0E */
    u8 r;                           /* 0x10 */
    u8 g;                           /* 0x11 */
    u8 b;                           /* 0x12 */
    u8 intensity;                   /* 0x13 */
    s16 colour_cycle_id;            /* 0x14 */
    u8 rot_x_hi;                    /* 0x16 */
    u8 rot_y_hi;                    /* 0x17 */
} JfgB16ObjectLightDesc;

STATIC_ASSERT(sizeof(JfgB16ObjectLightDesc) == 0x18, "JfgB16ObjectLightDesc must be 24 bytes");

/* Actor hitbox slice at actor->hitbox (+0x4C). */
typedef struct Wave7ModsAiJfgAiHitboxV2 {
    u8 reserved_00[0x0C];           /* 0x00..0x0B */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x0C];           /* 0x18..0x23 */
    f32 radius_xz;                  /* 0x24 */
} Wave7ModsAiJfgAiHitboxV2;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiHitboxV2, pos) == 0x0C, "JfgAiHitbox.pos mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiHitboxV2, radius_xz) == 0x24, "JfgAiHitbox.radius_xz mismatch");

/* Actor type definition slice at actor->def_40 (+0x40). */
typedef struct JfgAiActorDef {
    u8 reserved_00[0x1E];           /* 0x00..0x1D */
    s8 render_mode_1E;              /* 0x1E */
} JfgAiActorDef;

STATIC_ASSERT(offsetof(JfgAiActorDef, render_mode_1E) == 0x1E, "JfgAiActorDef.render_mode_1E mismatch");

/* Model definition slice at inst->model_00 (+0x00). */
typedef struct JfgAiModelDef {
    u8 reserved_00[0x11];           /* 0x00..0x10 */
    u8 tex_anim_flag_11;            /* 0x11 */
    u8 reserved_12[0x1B];           /* 0x12..0x2C */
    u8 joint_count_2D;              /* 0x2D */
    u8 reserved_2E[0x20];           /* 0x2E..0x4D */
    s8 has_bones_4E;                /* 0x4E */
} JfgAiModelDef;

STATIC_ASSERT(offsetof(JfgAiModelDef, tex_anim_flag_11) == 0x11, "JfgAiModelDef.tex_anim_flag_11 mismatch");
STATIC_ASSERT(offsetof(JfgAiModelDef, joint_count_2D) == 0x2D, "JfgAiModelDef.joint_count_2D mismatch");
STATIC_ASSERT(offsetof(JfgAiModelDef, has_bones_4E) == 0x4E, "JfgAiModelDef.has_bones_4E mismatch");

/* Model instance slot referenced by actor->inst_list_6C[idx]. */
typedef struct Wave7ModsAiJfgAiModelInst {
    JfgAiModelDef *model_00;        /* 0x00 */
    u8 reserved_04[0x06];           /* 0x04..0x09 */
    s8 dirty_0A;                    /* 0x0A */
    s8 mtx_buf_idx_0B;              /* 0x0B */
    u8 reserved_0C[0x04];           /* 0x0C..0x0F */
    s32 *mtx_bufs_10[2];            /* 0x10..0x17 */
    u8 reserved_18[0x50];           /* 0x18..0x67 */
    Vec3f *joint_positions_68;      /* 0x68 */
} Wave7ModsAiJfgAiModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiModelInst, dirty_0A) == 0x0A, "JfgAiModelInst.dirty_0A mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiModelInst, mtx_buf_idx_0B) == 0x0B, "JfgAiModelInst.mtx_buf_idx_0B mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiModelInst, mtx_bufs_10) == 0x10, "JfgAiModelInst.mtx_bufs_10 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiModelInst, joint_positions_68) == 0x68, "JfgAiModelInst.joint_positions_68 mismatch");
#endif

typedef struct JfgAiActor JfgAiActor;

/* Player state slice at player->state (+0x68). */
typedef struct Wave7ModsAiJfgAiPlayerState {
    u8 reserved_00[0x10D];          /* 0x00..0x10C */
    u8 has_partner;                 /* 0x10D */
    u8 reserved_10E[0x3FE];         /* 0x10E..0x50B */
    JfgAiActor *partner_obj;        /* 0x50C */
} Wave7ModsAiJfgAiPlayerState;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiPlayerState, has_partner) == 0x10D, "JfgAiPlayerState.has_partner mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiPlayerState, partner_obj) == 0x50C, "JfgAiPlayerState.partner_obj mismatch");
#endif

/* Squadron controller state slice at squadron->state (+0x68). */
typedef struct Wave7ModsAiJfgSquadronState {
    u8 reserved_00[0x1F];           /* 0x00..0x1E */
    u8 sight_range_1F;              /* 0x1F */
    u8 fov_angle_20;                /* 0x20 */
    u8 hearing_thresh_21;           /* 0x21 */
    u8 near_range_22;               /* 0x22 */
    u8 near_fov_23;                 /* 0x23 */
    u8 reserved_24[0x08];           /* 0x24..0x2B */
    u16 baddy_type_2C;              /* 0x2C */
    u8 reserved_2E[0x02];           /* 0x2E..0x2F */
    u8 substate_30;                 /* 0x30 */
    u8 reserved_31;                 /* 0x31 */
    u8 behavior_32;                 /* 0x32 */
    u8 reserved_33[0x25];           /* 0x33..0x57 */
    JfgAiActor *member_head;        /* 0x58 */
    u8 reserved_5C[0x1C];           /* 0x5C..0x77 */
    s8 squad_id_78;                 /* 0x78 */
    u8 reserved_79;                 /* 0x79 */
    s8 region_idx_7A;               /* 0x7A */
    u8 reserved_7B[0x16];           /* 0x7B..0x90 */
    u8 flags_91;                    /* 0x91 */
} Wave7ModsAiJfgSquadronState;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronState, sight_range_1F) == 0x1F, "JfgSquadronState.sight_range_1F mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronState, hearing_thresh_21) == 0x21, "JfgSquadronState.hearing_thresh_21 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronState, baddy_type_2C) == 0x2C, "JfgSquadronState.baddy_type_2C mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronState, substate_30) == 0x30, "JfgSquadronState.substate_30 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronState, behavior_32) == 0x32, "JfgSquadronState.behavior_32 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronState, member_head) == 0x58, "JfgSquadronState.member_head mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronState, squad_id_78) == 0x78, "JfgSquadronState.squad_id_78 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronState, region_idx_7A) == 0x7A, "JfgSquadronState.region_idx_7A mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquadronState, flags_91) == 0x91, "JfgSquadronState.flags_91 mismatch");
#endif

/* Squaddie state slice at squaddie->state (+0x68). */
typedef struct Wave7ModsAiJfgSquaddieStateV2 {
    u8 flags_00;                    /* 0x00 */
    u8 flags_01;                    /* 0x01 */
    u8 flags_02;                    /* 0x02 */
    u8 flags_03;                    /* 0x03 */
    u8 flags_04;                    /* 0x04 */
    u8 flags_05;                    /* 0x05 */
    u8 flags_06;                    /* 0x06 */
    s8 flags_07;                    /* 0x07 */
    u8 flags_08;                    /* 0x08 */
    u8 reserved_09[0x1B];           /* 0x09..0x23 */
    JfgAiActor *owner_obj;          /* 0x24 */
    JfgAiActor *next_member;        /* 0x28 */
    u8 reserved_2C[0x0C];           /* 0x2C..0x37 */
    Vec3f target_pos;               /* 0x38..0x43 */
    u8 reserved_44[0x20];           /* 0x44..0x63 */
    OpaquePtr target_obj;           /* 0x64 */
    Vec3f anchor_pos;               /* 0x68..0x73 */
    u8 reserved_74[0x28];           /* 0x74..0x9B */
    s16 yaw_9C;                     /* 0x9C */
    u8 reserved_9E[0x0A];           /* 0x9E..0xA7 */
    JfgAiActor *attached_obj_A8;    /* 0xA8 */
    u8 reserved_AC[0x14];           /* 0xAC..0xBF */
    OpaquePtr track_light_C0;       /* 0xC0 */
    OpaquePtr obj_light_C4;         /* 0xC4 */
} Wave7ModsAiJfgSquaddieStateV2;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieStateV2, flags_07) == 0x07, "JfgSquaddieState.flags_07 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieStateV2, flags_08) == 0x08, "JfgSquaddieState.flags_08 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieStateV2, owner_obj) == 0x24, "JfgSquaddieState.owner_obj mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieStateV2, next_member) == 0x28, "JfgSquaddieState.next_member mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieStateV2, target_pos) == 0x38, "JfgSquaddieState.target_pos mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieStateV2, target_obj) == 0x64, "JfgSquaddieState.target_obj mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieStateV2, anchor_pos) == 0x68, "JfgSquaddieState.anchor_pos mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieStateV2, yaw_9C) == 0x9C, "JfgSquaddieState.yaw_9C mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieStateV2, attached_obj_A8) == 0xA8, "JfgSquaddieState.attached_obj_A8 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieStateV2, track_light_C0) == 0xC0, "JfgSquaddieState.track_light_C0 mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieStateV2, obj_light_C4) == 0xC4, "JfgSquaddieState.obj_light_C4 mismatch");
#endif

/* Shared world actor object layout (player, partner, squaddie, squadron). */
struct JfgAiActor {
    Vec3s rot;                      /* 0x00..0x05 */
    s16 flags_06;                   /* 0x06 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 reserved_18[0x22];           /* 0x18..0x39 */
    s8 active_lod_3A;               /* 0x3A */
    u8 reserved_3B;                 /* 0x3B */
    OpaquePtr setup_ptr_3C;         /* 0x3C */
    JfgAiActorDef *def_40;          /* 0x40 */
    u8 reserved_44[0x06];           /* 0x44..0x49 */
    s16 model_id;                   /* 0x4A */
    Wave7ModsAiJfgAiHitboxV2 *hitbox;            /* 0x4C */
    u8 reserved_50[0x04];           /* 0x50..0x53 */
    OpaquePtr light_54;             /* 0x54 */
    u8 reserved_58[0x10];           /* 0x58..0x67 */
    OpaquePtr state;                /* 0x68 */
    Wave7ModsAiJfgAiModelInst **inst_list_6C;  /* 0x6C */
    u8 reserved_70[0x30];           /* 0x70..0x9F */
    u8 queued_for_removal_A0;       /* 0xA0 */
};

STATIC_ASSERT(offsetof(JfgAiActor, pos) == 0x0C, "JfgAiActor.pos mismatch");
STATIC_ASSERT(offsetof(JfgAiActor, active_lod_3A) == 0x3A, "JfgAiActor.active_lod_3A mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAiActor, setup_ptr_3C) == 0x3C, "JfgAiActor.setup_ptr_3C mismatch");
STATIC_ASSERT(offsetof(JfgAiActor, def_40) == 0x40, "JfgAiActor.def_40 mismatch");
STATIC_ASSERT(offsetof(JfgAiActor, model_id) == 0x4A, "JfgAiActor.model_id mismatch");
STATIC_ASSERT(offsetof(JfgAiActor, hitbox) == 0x4C, "JfgAiActor.hitbox mismatch");
STATIC_ASSERT(offsetof(JfgAiActor, light_54) == 0x54, "JfgAiActor.light_54 mismatch");
STATIC_ASSERT(offsetof(JfgAiActor, state) == 0x68, "JfgAiActor.state mismatch");
STATIC_ASSERT(offsetof(JfgAiActor, inst_list_6C) == 0x6C, "JfgAiActor.inst_list_6C mismatch");
STATIC_ASSERT(offsetof(JfgAiActor, queued_for_removal_A0) == 0xA0, "JfgAiActor.queued_for_removal_A0 mismatch");
#endif

/* Zero-cast ABI adapters for mod_ai_4_ops.c and mod_ai_5.c. */
static inline s32 jfgB16OpaqueToWord(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline JfgAiActor **jfgB16GetPlayerList(s32 *out_count) {
    return (JfgAiActor **)(uintptr_t)(u32)objGetPlayerlist(out_count);
}

static inline JfgAiActor **jfgB16GetSquadronList(s32 *out_count) {
    OpaquePtr raw = squadsGetSquadronList(out_count);
    return raw;
}

static inline JfgRegion *jfgB16GetRegionsBase(void) {
    return (JfgRegion *)(uintptr_t)(u32)gMod003_squadstidyeventlist_data_6;
}

static inline JfgRegion *jfgB16RegionFromWord(s32 region_addr) {
    return (JfgRegion *)(uintptr_t)(u32)region_addr;
}

static inline JfgSquadEventEntry *jfgB16GetEventList(void) {
    OpaquePtr raw = &gMod003_squadstidyeventlist_bss_28;
    return raw;
}

static inline JfgAiActor *jfgB16MaskedActorPtr(u32 raw_word) {
    return (JfgAiActor *)(uintptr_t)(raw_word & ~3U);
}

static inline BytePtr jfgB16ModelInstAsBytes(Wave7ModsAiJfgAiModelInst *inst) {
    OpaquePtr raw = inst;
    return raw;
}

static inline JfgAiActor *jfgB16SetupAttachObj(JfgSquaddieAttachSetup *setup, s32 add_to_list) {
    OpaquePtr setup_raw = setup;
    OpaquePtr obj_raw = objSetupObject(setup_raw, add_to_list);
    return obj_raw;
}

static inline OpaquePtr jfgB16AddObjectLight(JfgAiActor *owner, JfgB16ObjectLightDesc *desc) {
    return addObjectLight((s32)(intptr_t)(OpaquePtr)owner, desc);
}

static inline u32 jfgB16F32ToSaturatedU32(f32 val) {
    if ((val < 0.0f) || (val >= 4294967296.0f)) {
        return 0xFFFFFFFFU;
    }
    return (u32)val;
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B16_H */
