#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B28_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B28_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_state_ctx.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/ai/mod_ai_squaddie_control.c (batch wave7_mods_ai_b28).
 */

/* Flow-control entry states passed in JfgSquaddieControlState::flow_block from mod_ai_8_ops.c. */
#define JFG_B28_FLOW_MATCH_HIT_PART        67
#define JFG_B28_FLOW_DEATH_STEP            68
#define JFG_B28_FLOW_ACTIVE_STEP           70
#define JFG_B28_FLOW_RETURN_TO_PART66      66
#define JFG_B28_FLOW_EXIT_CONTROL          (-1)

/* Death / damage / AI mode constants. */
#define JFG_B28_DEATH_MODE_KILL            0
#define JFG_B28_DEATH_MODE_LAUNCH          1
#define JFG_B28_DEATH_MODE_DISSOLVE        4
#define JFG_B28_DEATH_MODE_ELECTROCUTE     5

#define JFG_B28_DEATH_POLY_EXCLUDE_MASK    0xCE000000U
#define JFG_B28_BLAST_NORMAL_OBJ_HIGH      0x10B
#define JFG_B28_BLAST_NORMAL_OBJ_LOW       0x17F
#define JFG_B28_DEATH_BLAST_SFX_ID         0x22U
#define JFG_B28_DISSOLVE_ANIM_ID           0x35U
#define JFG_B28_ELECTROCUTE_KILL_HP        (-1000)

/* Squadron status, mode, and baddy type IDs. */
#define JFG_B28_SQUAD_STATUS_ALERT         3U
#define JFG_B28_SQUAD_STATUS_ENGAGE        4U
#define JFG_B28_SQUAD_STATUS_STOP          8U
#define JFG_B28_SQUAD_STATUS_PATROL        1U

#define JFG_B28_SQUAD_MODE_REGION_LOCK     6U
#define JFG_B28_SQUAD_MODE_WAIT_A          0x0AU
#define JFG_B28_SQUAD_MODE_NO_CALLBACK     0x0BU
#define JFG_B28_SQUAD_MODE_WAIT_E          0x0EU
#define JFG_B28_SQUAD_MODE_WAIT_F          0x0FU
#define JFG_B28_SQUAD_MODE_TRACK_LOS       0x11U

#define JFG_B28_SQUAD_BEHAVIOUR_HOLD       0x19U
#define JFG_B28_SQUAD_BEHAVIOUR_STUCK_CHK  8

#define JFG_B28_BADDY_TYPE_23              0x17
#define JFG_B28_BADDY_TYPE_38              0x26
#define JFG_B28_BADDY_TYPE_50              0x32
#define JFG_B28_BADDY_TYPE_53              0x35
#define JFG_B28_BADDY_TYPE_NO_DROP_70      0x70U
#define JFG_B28_BADDY_TYPE_IDLE_B_97       0x97U
#define JFG_B28_BADDY_TYPE_CHILD_POLY_BD   0xBDU
#define JFG_B28_BADDY_TYPE_IDLE_B_121      0x121U

/* Mission IDs and state flags. */
#define JFG_B28_MISSION_RND_ANIM           5U
#define JFG_B28_MISSION_ZERO_TURN          0x0CU
#define JFG_B28_MISSION_SKIP_SPECIAL       0x0DU
#define JFG_B28_MISSION_ANIM_3             0x0FU
#define JFG_B28_MISSION_FIXED_YAW          0x13U

#define JFG_B28_FLAG00_STOP_B2_MASK        0x00000004U
#define JFG_B28_FLAG00_SIGHT_ENGAGE        0x00000008U
#define JFG_B28_FLAG00_NO_TILT_RESTORE     0x00000010U
#define JFG_B28_FLAG00_KEEP_ROT_Z          0x00000020U
#define JFG_B28_FLAG00_TILT_SKIP           0x00000200U
#define JFG_B28_FLAG00_POST_ANIM_STEP65    0x00000400U
#define JFG_B28_FLAG00_AIR_STOP            0x00000800U
#define JFG_B28_FLAG00_ANIM_11             0x00001000U
#define JFG_B28_FLAG00_NO_DISSOLVE_MOVE    0x02000000U
#define JFG_B28_FLAG00_KNOCKDOWN           0x04000000U
#define JFG_B28_FLAG00_STUCK_ACTIVE        0x10000000U
#define JFG_B28_FLAG00_DEAD_OR_FROZEN      0x40000000U

#define JFG_B28_FLAG04_FACE_GOAL           0x00000001U
#define JFG_B28_FLAG04_TURN_BIT2           0x00000004U
#define JFG_B28_FLAG04_TURN_BIT3           0x00000008U
#define JFG_B28_FLAG04_TURN_BIT4           0x00000010U
#define JFG_B28_FLAG04_SKIP_STEER          0x00004000U

#define JFG_B28_FLAG08_HOLD_TURN           0x04000000U
#define JFG_B28_FLAG08_TURN_ANIM           0x08000000U

#define JFG_B28_BADDY_FLAG24_CLEAR_MISS    0x00000020U
#define JFG_B28_BADDY_FLAG24_KEEP_ALIVE    0x00000200U
#define JFG_B28_BADDY_FLAG24_TURN_FLAGS    0x00000800U

#define JFG_B28_SQUAD_FLAG28_RUN_ALT       0x0040U
#define JFG_B28_SQUAD_FLAG28_NO_TURN       0x4000U

#define JFG_B28_ANIM_FLAG04_ALLOW_TURN     0x02000000U
#define JFG_B28_ANIM_NONE_U8               0xFFU

#define JFG_B28_TURN_CLAMP_MAX             0x6978
#define JFG_B28_TURN_CLAMP_MIN             (-0x6978)
#define JFG_B28_GOAL_RANGE_SQ_MIN          50.0f
#define JFG_B28_STUCK_LIMIT                0x32U

/* Sub-object definition slice accessed via actor->def_40->sub_50. */
typedef struct JfgB28ObjDefSub50 {
    u8 reserved_00[0x0C];               /* 0x00..0x0B */
    f32 radius_0C;                      /* 0x0C */
    u8 poly_mask_10;                    /* 0x10 */
} JfgB28ObjDefSub50;

STATIC_ASSERT(offsetof(JfgB28ObjDefSub50, radius_0C) == 0x0C, "JfgB28ObjDefSub50.radius_0C mismatch");
STATIC_ASSERT(offsetof(JfgB28ObjDefSub50, poly_mask_10) == 0x10, "JfgB28ObjDefSub50.poly_mask_10 mismatch");

typedef struct JfgB28ObjDef40 {
    u8 reserved_00[0x50];               /* 0x00..0x4F */
    JfgB28ObjDefSub50 *sub_50;          /* 0x50 */
} JfgB28ObjDef40;

STATIC_ASSERT(offsetof(JfgB28ObjDef40, sub_50) == 0x50, "JfgB28ObjDef40.sub_50 mismatch");

/* Hitbox slice attached at actor->hitbox (+0x4C). */
typedef struct JfgB28Hitbox {
    u8 reserved_00[0x06];               /* 0x00..0x05 */
    s16 health_06;                      /* 0x06 */
    u8 reserved_08[0x29];               /* 0x08..0x30 */
    u8 part_id_31;                      /* 0x31 */
} JfgB28Hitbox;

STATIC_ASSERT(offsetof(JfgB28Hitbox, health_06) == 0x06, "JfgB28Hitbox.health_06 mismatch");
STATIC_ASSERT(offsetof(JfgB28Hitbox, part_id_31) == 0x31, "JfgB28Hitbox.part_id_31 mismatch");

/* World object layout for squaddie, target, player, and spawned blast objects. */
typedef struct JfgB28SquaddieObj {
    s16 rot_x;                          /* 0x00 */
    s16 rot_y;                          /* 0x02 */
    s16 rot_z;                          /* 0x04 */
    u8 reserved_06[0x06];               /* 0x06..0x0B */
    Vec3f pos;                          /* 0x0C..0x17 */
    u8 reserved_18[0x04];               /* 0x18..0x1B */
    Vec3f vel;                          /* 0x1C..0x27 */
    u8 reserved_28[0x14];               /* 0x28..0x3B */
    s32 link_3C;                        /* 0x3C */
    JfgB28ObjDef40 *def_40;             /* 0x40 */
    u8 reserved_44[0x08];               /* 0x44..0x4B (32-bit) */
    JfgB28Hitbox *hitbox;               /* 0x4C */
    u8 reserved_50[0x34];               /* 0x50..0x83 (32-bit) */
    s32 runtime_flags_84;               /* 0x84 */
} JfgB28SquaddieObj;

STATIC_ASSERT(offsetof(JfgB28SquaddieObj, pos) == 0x0C, "JfgB28SquaddieObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgB28SquaddieObj, vel) == 0x1C, "JfgB28SquaddieObj.vel mismatch");
STATIC_ASSERT(offsetof(JfgB28SquaddieObj, link_3C) == 0x3C, "JfgB28SquaddieObj.link_3C mismatch");
STATIC_ASSERT(offsetof(JfgB28SquaddieObj, def_40) == 0x40, "JfgB28SquaddieObj.def_40 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB28SquaddieObj, hitbox) == 0x4C, "JfgB28SquaddieObj.hitbox mismatch");
STATIC_ASSERT(offsetof(JfgB28SquaddieObj, runtime_flags_84) == 0x84, "JfgB28SquaddieObj.runtime_flags_84 mismatch");
#endif

/* Per-squaddie runtime state cached in gMod003_squadstidyeventlist_bss_17. */
typedef struct JfgB28SquaddieState {
    union {
        u32 word;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } bytes;
    } flags_00;                         /* 0x00..0x03 */
    union {
        u32 word;
        struct {
            u16 low_half_04;
            u8 b6;
            u8 b7;
        } parts;
        struct {
            u8 b4;
            u8 b5;
            u8 b6;
            u8 b7;
        } bytes;
    } flags_04;                         /* 0x04..0x07 */
    union {
        u32 word;
        struct {
            u8 b8;
            u8 turn_shift_09;
            u8 mode_0A;
            u8 bB;
        } bytes;
    } flags_08;                         /* 0x08..0x0B */
    s16 turn_curr_0C;                   /* 0x0C */
    s16 turn_accel_0E;                  /* 0x0E */
    s16 turn_target_10;                 /* 0x10 */
    u8 reserved_12;                     /* 0x12 */
    u8 anim_counter_13;                 /* 0x13 */
    u8 reserved_14;                     /* 0x14 */
    u8 formation_slot_15;               /* 0x15 */
    u8 reserved_16;                     /* 0x16 */
    u8 stuck_timer_17;                  /* 0x17 */
    u8 reserved_18[0x02];               /* 0x18..0x19 */
    u8 mission_id_1A;                   /* 0x1A */
    u8 reserved_1B;                     /* 0x1B */
    s16 mission_yaw_1C;                 /* 0x1C */
    u8 reserved_1E[0x02];               /* 0x1E..0x1F */
    f32 speed_20;                       /* 0x20 */
    u8 reserved_24[0x08];               /* 0x24..0x2B */
    Vec3f prev_pos_2C;                  /* 0x2C..0x37 */
    u8 reserved_38[0x0C];               /* 0x38..0x43 */
    s16 spin_vel_x_44;                  /* 0x44 */
    s16 spin_vel_y_46;                  /* 0x46 */
    s16 spin_vel_z_48;                  /* 0x48 */
    u8 reserved_4A;                     /* 0x4A */
    u8 anim_slot_4B;                    /* 0x4B */
    s16 turn_vel_4C;                    /* 0x4C */
    u8 reserved_4E[0x04];               /* 0x4E..0x51 */
    u8 electro_timer_52;                /* 0x52 */
    u8 reserved_53[0x02];               /* 0x53..0x54 */
    u8 dissolve_timer_55;               /* 0x55 */
    u8 reserved_56[0x0E];               /* 0x56..0x63 */
    JfgB28SquaddieObj *target_obj_64;   /* 0x64 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_68[0x3E];               /* 0x68..0xA5 */
#else
    u8 reserved_6C[0x3A];               /* 0x6C..0xA5 */
#endif
    s16 health_A6;                      /* 0xA6 */
    JfgB28SquaddieObj *child_obj_A8;    /* 0xA8 */
} JfgB28SquaddieState;

STATIC_ASSERT(offsetof(JfgB28SquaddieState, turn_curr_0C) == 0x0C, "JfgB28SquaddieState.turn_curr_0C mismatch");
STATIC_ASSERT(offsetof(JfgB28SquaddieState, anim_counter_13) == 0x13, "JfgB28SquaddieState.anim_counter_13 mismatch");
STATIC_ASSERT(offsetof(JfgB28SquaddieState, formation_slot_15) == 0x15, "JfgB28SquaddieState.formation_slot_15 mismatch");
STATIC_ASSERT(offsetof(JfgB28SquaddieState, stuck_timer_17) == 0x17, "JfgB28SquaddieState.stuck_timer_17 mismatch");
STATIC_ASSERT(offsetof(JfgB28SquaddieState, mission_id_1A) == 0x1A, "JfgB28SquaddieState.mission_id_1A mismatch");
STATIC_ASSERT(offsetof(JfgB28SquaddieState, mission_yaw_1C) == 0x1C, "JfgB28SquaddieState.mission_yaw_1C mismatch");
STATIC_ASSERT(offsetof(JfgB28SquaddieState, speed_20) == 0x20, "JfgB28SquaddieState.speed_20 mismatch");
STATIC_ASSERT(offsetof(JfgB28SquaddieState, prev_pos_2C) == 0x2C, "JfgB28SquaddieState.prev_pos_2C mismatch");
STATIC_ASSERT(offsetof(JfgB28SquaddieState, spin_vel_x_44) == 0x44, "JfgB28SquaddieState.spin_vel_x_44 mismatch");
STATIC_ASSERT(offsetof(JfgB28SquaddieState, anim_slot_4B) == 0x4B, "JfgB28SquaddieState.anim_slot_4B mismatch");
STATIC_ASSERT(offsetof(JfgB28SquaddieState, turn_vel_4C) == 0x4C, "JfgB28SquaddieState.turn_vel_4C mismatch");
STATIC_ASSERT(offsetof(JfgB28SquaddieState, electro_timer_52) == 0x52, "JfgB28SquaddieState.electro_timer_52 mismatch");
STATIC_ASSERT(offsetof(JfgB28SquaddieState, dissolve_timer_55) == 0x55, "JfgB28SquaddieState.dissolve_timer_55 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB28SquaddieState, target_obj_64) == 0x64, "JfgB28SquaddieState.target_obj_64 mismatch");
STATIC_ASSERT(offsetof(JfgB28SquaddieState, health_A6) == 0xA6, "JfgB28SquaddieState.health_A6 mismatch");
STATIC_ASSERT(offsetof(JfgB28SquaddieState, child_obj_A8) == 0xA8, "JfgB28SquaddieState.child_obj_A8 mismatch");
#endif

/* Squadron controller state cached in gMod003_squadstidyeventlist_bss_19. */
typedef struct JfgB28SquadronState {
    u8 reserved_00[0x28];               /* 0x00..0x27 */
    u16 flags_28;                       /* 0x28 */
    u8 reserved_2A[0x02];               /* 0x2A..0x2B */
    u16 baddy_type_2C;                  /* 0x2C */
    u8 reserved_2E[0x02];               /* 0x2E..0x2F */
    u8 status_30;                       /* 0x30 */
    u8 reserved_31;                     /* 0x31 */
    u8 mode_32;                         /* 0x32 */
    u8 behaviour_33;                    /* 0x33 */
    u8 hit_flags_34;                    /* 0x34 */
    u8 reserved_35[0x2B];               /* 0x35..0x5F */
    u8 rnd_anim_min_60;                 /* 0x60 */
    u8 rnd_anim_max_61;                 /* 0x61 */
    u8 reserved_62[0x18];               /* 0x62..0x79 */
    s8 region_idx_7A;                   /* 0x7A */
    u8 reserved_7B[0x16];               /* 0x7B..0x90 */
    u8 sight_flags_91;                  /* 0x91 */
    u16 max_range_92;                   /* 0x92 */
} JfgB28SquadronState;

STATIC_ASSERT(offsetof(JfgB28SquadronState, flags_28) == 0x28, "JfgB28SquadronState.flags_28 mismatch");
STATIC_ASSERT(offsetof(JfgB28SquadronState, baddy_type_2C) == 0x2C, "JfgB28SquadronState.baddy_type_2C mismatch");
STATIC_ASSERT(offsetof(JfgB28SquadronState, status_30) == 0x30, "JfgB28SquadronState.status_30 mismatch");
STATIC_ASSERT(offsetof(JfgB28SquadronState, mode_32) == 0x32, "JfgB28SquadronState.mode_32 mismatch");
STATIC_ASSERT(offsetof(JfgB28SquadronState, behaviour_33) == 0x33, "JfgB28SquadronState.behaviour_33 mismatch");
STATIC_ASSERT(offsetof(JfgB28SquadronState, hit_flags_34) == 0x34, "JfgB28SquadronState.hit_flags_34 mismatch");
STATIC_ASSERT(offsetof(JfgB28SquadronState, rnd_anim_min_60) == 0x60, "JfgB28SquadronState.rnd_anim_min_60 mismatch");
STATIC_ASSERT(offsetof(JfgB28SquadronState, region_idx_7A) == 0x7A, "JfgB28SquadronState.region_idx_7A mismatch");
STATIC_ASSERT(offsetof(JfgB28SquadronState, sight_flags_91) == 0x91, "JfgB28SquadronState.sight_flags_91 mismatch");
STATIC_ASSERT(offsetof(JfgB28SquadronState, max_range_92) == 0x92, "JfgB28SquadronState.max_range_92 mismatch");

/* 8-byte baddy hit-part entry at baddy_data->parts_40. */
typedef struct JfgB28BaddyPartDesc {
    u8 reserved_00;                     /* 0x00 */
    u8 part_id_01;                      /* 0x01 */
    u8 reserved_02[0x06];               /* 0x02..0x07 */
} JfgB28BaddyPartDesc;

STATIC_ASSERT(sizeof(JfgB28BaddyPartDesc) == 8, "JfgB28BaddyPartDesc must be 8 bytes");

/* Baddy config record cached in gMod003_squadstidyeventlist_bss_21. */
typedef struct JfgB28BaddyData {
    u8 reserved_00[0x18];               /* 0x00..0x17 */
    f32 accel_scale_18;                 /* 0x18 */
    f32 accel_clamp_1C;                 /* 0x1C */
    f32 tilt_scale_20;                  /* 0x20 */
    u32 flags_24;                       /* 0x24 */
    u8 turn_accel_28;                   /* 0x28 */
    u8 part_count_29;                   /* 0x29 */
    u8 death_mode_2A;                   /* 0x2A */
    u8 control_mode_2B;                 /* 0x2B */
    u8 tilt_mode_2C;                    /* 0x2C */
    u8 reserved_2D[0x13];               /* 0x2D..0x3F */
    JfgB28BaddyPartDesc parts_40[1];    /* 0x40.. */
} JfgB28BaddyData;

STATIC_ASSERT(offsetof(JfgB28BaddyData, accel_scale_18) == 0x18, "JfgB28BaddyData.accel_scale_18 mismatch");
STATIC_ASSERT(offsetof(JfgB28BaddyData, accel_clamp_1C) == 0x1C, "JfgB28BaddyData.accel_clamp_1C mismatch");
STATIC_ASSERT(offsetof(JfgB28BaddyData, tilt_scale_20) == 0x20, "JfgB28BaddyData.tilt_scale_20 mismatch");
STATIC_ASSERT(offsetof(JfgB28BaddyData, flags_24) == 0x24, "JfgB28BaddyData.flags_24 mismatch");
STATIC_ASSERT(offsetof(JfgB28BaddyData, turn_accel_28) == 0x28, "JfgB28BaddyData.turn_accel_28 mismatch");
STATIC_ASSERT(offsetof(JfgB28BaddyData, part_count_29) == 0x29, "JfgB28BaddyData.part_count_29 mismatch");
STATIC_ASSERT(offsetof(JfgB28BaddyData, death_mode_2A) == 0x2A, "JfgB28BaddyData.death_mode_2A mismatch");
STATIC_ASSERT(offsetof(JfgB28BaddyData, control_mode_2B) == 0x2B, "JfgB28BaddyData.control_mode_2B mismatch");
STATIC_ASSERT(offsetof(JfgB28BaddyData, tilt_mode_2C) == 0x2C, "JfgB28BaddyData.tilt_mode_2C mismatch");
STATIC_ASSERT(offsetof(JfgB28BaddyData, parts_40) == 0x40, "JfgB28BaddyData.parts_40 mismatch");

/* Animation metadata record returned by GetAnimData. */
typedef struct JfgB28AnimData {
    u8 reserved_00[0x02];               /* 0x00..0x01 */
    u8 anim_kind_02;                         /* 0x02 */
    u8 reserved_03;                     /* 0x03 */
    u32 flags_04;                       /* 0x04 */
} JfgB28AnimData;

STATIC_ASSERT(offsetof(JfgB28AnimData, anim_kind_02) == 0x02, "JfgB28AnimData.anim_kind_02 mismatch");
STATIC_ASSERT(offsetof(JfgB28AnimData, flags_04) == 0x04, "JfgB28AnimData.flags_04 mismatch");

/* 40-byte track intersection output struct populated by trackGetIntersect. */
typedef struct JfgB28TrackHit {
    OpaquePtr hit_obj;                  /* 0x00 */
    Vec3f normal;                       /* 0x04..0x0F */
    u8 reserved_10[0x18];               /* 0x10..0x27 */
} JfgB28TrackHit;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgB28TrackHit) == 0x28, "JfgB28TrackHit must be 40 bytes");
STATIC_ASSERT(offsetof(JfgB28TrackHit, normal) == 0x04, "JfgB28TrackHit.normal mismatch");
#endif

/* Stack setup descriptor passed to objSetupObject on death impact blast. */
typedef struct JfgB28BlastObjSetup {
    s16 type_id;                        /* 0x00 */
    s8 size_flags;                      /* 0x02 */
    s8 flags_03;                        /* 0x03 */
    s16 pos_x;                          /* 0x04 */
    s16 pos_y;                          /* 0x06 */
    s16 pos_z;                          /* 0x08 */
    s8 param_0A;                        /* 0x0A */
    s8 param_0B;                        /* 0x0B */
    s8 param_0C;                        /* 0x0C */
    u8 reserved_0D[0x03];               /* 0x0D..0x0F */
} JfgB28BlastObjSetup;

STATIC_ASSERT(sizeof(JfgB28BlastObjSetup) == 0x10, "JfgB28BlastObjSetup must be 16 bytes");
STATIC_ASSERT(offsetof(JfgB28BlastObjSetup, pos_x) == 0x04, "JfgB28BlastObjSetup.pos_x mismatch");
STATIC_ASSERT(offsetof(JfgB28BlastObjSetup, param_0A) == 0x0A, "JfgB28BlastObjSetup.param_0A mismatch");
STATIC_ASSERT(offsetof(JfgB28BlastObjSetup, param_0C) == 0x0C, "JfgB28BlastObjSetup.param_0C mismatch");

/* Function pointer types for mission movement and per-baddy control callbacks. */
typedef void (*JfgB28MissionMoveFn)(
    OpaquePtr squaddie,
    f32 *dest_x,
    f32 *dest_y,
    f32 *dest_z
);

typedef void (*JfgB28BaddyCtrlCallbackFn)(OpaquePtr squaddie);

/* Mission movement handler table stored inside gMod003_squadstidyeventlist_data_12 + 0x1B0. */
typedef struct JfgB28SquadData12Block {
    u8 reserved_000[0x1B0];                         /* 0x000..0x1AF */
    JfgB28MissionMoveFn mission_move_handlers[1];   /* 0x1B0.. */
} JfgB28SquadData12Block;

STATIC_ASSERT(offsetof(JfgB28SquadData12Block, mission_move_handlers) == 0x1B0,
              "JfgB28SquadData12Block.mission_move_handlers mismatch");

/* Zero-cast ABI and overlay-global adapters. */

static inline s32 jfgB28F32Bits(f32 val) {
    s32 bits = 0;

    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline JfgB28SquaddieObj *jfgB28SquaddieObj(void) {
    return gMod003_squadstidyeventlist_bss_16;
}

static inline JfgB28SquaddieState *jfgB28SquaddieState(void) {
    return gMod003_squadstidyeventlist_bss_17;
}

static inline OpaquePtr jfgB28SquadronObj(void) {
    return gMod003_squadstidyeventlist_bss_18;
}

static inline JfgB28SquadronState *jfgB28SquadronState(void) {
    return gMod003_squadstidyeventlist_bss_19;
}

static inline const JfgB28BaddyData *jfgB28BaddyData(void) {
    return gMod003_squadstidyeventlist_bss_21;
}

static inline const JfgB28BaddyData *jfgB28BaddyDataFromBytes(BytePtr raw_bytes) {
    const void *raw = raw_bytes;
    return raw;
}

static inline JfgB28SquaddieObj *jfgB28TargetObj(void) {
    return gMod003_squadstidyeventlist_bss_22;
}

static inline JfgB28SquaddieObj *jfgB28ClosestPlayerObj(void) {
    return gMod003_squadstidyeventlist_bss_23;
}

static inline BytePtr jfgB28ObjToBytes(JfgB28SquaddieObj *obj) {
    OpaquePtr raw = obj;
    return raw;
}

static inline s32 jfgB28ObjToWord(JfgB28SquaddieObj *obj) {
    return (s32)(intptr_t)(void *)obj;
}

static inline JfgB28SquaddieObj *jfgB28ObjFromWordPtr(s32 *word_ptr) {
    OpaquePtr raw = word_ptr;
    return raw;
}

static inline s16 *jfgB28BlastSetupAsS16(JfgB28BlastObjSetup *setup) {
    OpaquePtr raw = setup;
    return raw;
}

static inline const JfgB28SquadData12Block *jfgB28SquadData12(void) {
    const void *raw = &gMod003_squadstidyeventlist_data_12;
    return raw;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_20 as s32 instead of s16[2]. */
static inline s16 jfgB28GetBaddyTypeIdx(void) {
    const void *raw = &gMod003_squadstidyeventlist_bss_20;
    const s16 *slot = raw;
    return *slot;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_15 as s32 instead of f32. */
static inline f32 jfgB28GetDeltaTimeF32(void) {
    f32 dt_f = 0.0f;

    memcpy(&dt_f, &gMod003_squadstidyeventlist_bss_15, sizeof(dt_f));
    return dt_f;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_9..11 as s32 instead of f32. */
static inline f32 *jfgB28GoalPosXPtr(void) {
    void *raw = &gMod003_squadstidyeventlist_bss_9;
    return raw;
}

static inline f32 *jfgB28GoalPosYPtr(void) {
    void *raw = &gMod003_squadstidyeventlist_bss_10;
    return raw;
}

static inline f32 *jfgB28GoalPosZPtr(void) {
    void *raw = &gMod003_squadstidyeventlist_bss_11;
    return raw;
}

static inline f32 jfgB28GetGoalPosX(void) {
    f32 val = 0.0f;

    memcpy(&val, &gMod003_squadstidyeventlist_bss_9, sizeof(val));
    return val;
}

static inline f32 jfgB28GetGoalPosZ(void) {
    f32 val = 0.0f;

    memcpy(&val, &gMod003_squadstidyeventlist_bss_11, sizeof(val));
    return val;
}

static inline void jfgB28SetGoalPos(f32 x, f32 y, f32 z) {
    memcpy(&gMod003_squadstidyeventlist_bss_9, &x, sizeof(x));
    memcpy(&gMod003_squadstidyeventlist_bss_10, &y, sizeof(y));
    memcpy(&gMod003_squadstidyeventlist_bss_11, &z, sizeof(z));
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_26/27 as s32 instead of s16. */
static inline void jfgB28SetDesiredYaw(s16 yaw) {
    gMod003_squadstidyeventlist_bss_26 = (s32)yaw;
}

static inline s16 jfgB28GetTargetYaw(void) {
    return (s16)gMod003_squadstidyeventlist_bss_27;
}

static inline void jfgB28SetTargetYaw(s16 yaw) {
    gMod003_squadstidyeventlist_bss_27 = (s32)yaw;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_3/4 as s32 instead of u8. */
static inline void jfgB28GetFormationInfo(OpaquePtr squadron_obj) {
    void *out_fmt = &gMod003_squadstidyeventlist_bss_3;
    void *out_sub = &gMod003_squadstidyeventlist_bss_4;
    void *out_behav = &squadsBehaviour;

    GetFormationInfo(squadron_obj, out_fmt, out_sub, out_behav);
}

static inline void jfgB28RunBaddyCallback(s16 baddy_type_idx, u8 squad_mode, OpaquePtr squaddie) {
    s32 *callbacks = &gMod003_squadstidyeventlist_data_4;

    runlinkEnsureJumpIsValid(&callbacks[baddy_type_idx]);
    if ((squad_mode != JFG_B28_SQUAD_MODE_NO_CALLBACK) && (callbacks[baddy_type_idx] != 0)) {
        uintptr_t fn_addr = (uintptr_t)(u32)callbacks[baddy_type_idx];
        JfgB28BaddyCtrlCallbackFn fn = NULL;

        STATIC_ASSERT(sizeof(fn_addr) == sizeof(fn), "uintptr_t and function pointer size mismatch");
        memcpy(&fn, &fn_addr, sizeof(fn));
        fn(squaddie);
    }
}

/* TODO: game_api.h types GetAnimData return value as s32 instead of pointer. */
static inline const JfgB28AnimData *jfgB28GetAnimData(OpaquePtr obj) {
    return (const JfgB28AnimData *)(uintptr_t)(u32)GetAnimData(obj);
}

/* TODO: game_api.h types amSndPlayXYZ args 1 and 3 as s32 instead of f32 x / z. */
static inline s32 jfgB28PlaySfxXYZ(u16 sfx_id, f32 x, f32 y, f32 z, u8 priority, s32 *handle_out) {
    return amSndPlayXYZ(sfx_id, jfgB28F32Bits(x), y, jfgB28F32Bits(z), priority, handle_out);
}

/* TODO: binary passes (x, z, region_idx) in ($f12, $f14, $a2); game_api.h types IsPointInRegionIdx(s32). */
static inline s32 jfgB28IsPointInRegionIdx(f32 x, f32 z, s32 region_idx) {
    (void)x;
    (void)z;
    return IsPointInRegionIdx(region_idx);
}

/* State-context handoff adapters between mod_ai_8_ops.c and SquaddieControlStepTail. */
static inline s32 jfgB28GetFlowStep(const JfgSquaddieControlState *st) {
    return st->flow_block;
}

static inline void jfgB28SetFlowStep(JfgSquaddieControlState *st, s32 step) {
    st->flow_block = step;
}

static inline s32 jfgB28GetPartLoopIndex(const JfgSquaddieControlState *st) {
    return st->loc_v0_2;
}

static inline s32 jfgB28GetPartCount(const JfgSquaddieControlState *st) {
    return (s32)st->tmp_a0_7;
}

static inline const JfgB28BaddyData *jfgB28GetBaddyDataCursor(const JfgSquaddieControlState *st) {
    return jfgB28BaddyDataFromBytes(st->loc_v1_3);
}

static inline s16 jfgB28GetInitialYaw(const JfgSquaddieControlState *st) {
    return st->stk_15E;
}

static inline f32 jfgB28GetInitialVelX(const JfgSquaddieControlState *st) {
    return st->stk_144;
}

static inline f32 jfgB28GetInitialVelZ(const JfgSquaddieControlState *st) {
    return st->stk_140;
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B28_H */
