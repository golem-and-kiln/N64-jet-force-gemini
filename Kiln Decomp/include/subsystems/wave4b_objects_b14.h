#ifndef SUBSYSTEMS_WAVE4B_OBJECTS_B14_H
#define SUBSYSTEMS_WAVE4B_OBJECTS_B14_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed door, door-switch, animated prop/player/droid, anim-trigger, and
 * explosion-trigger structures, constants, and zero-cast ABI adapters for:
 *   - src/game/objects/props_8_helpers.c
 *   - src/game/objects/props_8_ops.c
 */

/* Object type IDs used by door and animation prop controllers. */
#define JFG_B14_OBJ_TYPE_PLAYER           1
#define JFG_B14_OBJ_TYPE_DOOR             7
#define JFG_B14_OBJ_TYPE_ANIM_PLAYER      0x33

/* Door flags in JfgB14DoorState::flags_3E. */
#define JFG_DOOR_FLAG_OPEN                0x0001U
#define JFG_DOOR_FLAG_MOVING              0x0002U
#define JFG_DOOR_FLAG_OPENING             0x0004U
#define JFG_DOOR_FLAG_LOCKED              0x0008U
#define JFG_DOOR_FLAG_SWITCH_ARMED        0x0010U
#define JFG_DOOR_FLAG_LOCK_MSG_20         0x0020U
#define JFG_DOOR_FLAG_LOCK_MSG_40         0x0040U
#define JFG_DOOR_FLAG_PROMPT_SHOWN        0x0080U
#define JFG_DOOR_FLAG_OPEN_OR_OPENING     (JFG_DOOR_FLAG_OPEN | JFG_DOOR_FLAG_OPENING)
#define JFG_DOOR_FLAG_ACTIVE_MASK         (JFG_DOOR_FLAG_OPEN | JFG_DOOR_FLAG_MOVING)
#define JFG_DOOR_FLAG_MOVE_OPEN_MASK      (JFG_DOOR_FLAG_MOVING | JFG_DOOR_FLAG_OPENING)

/* Door mode IDs in JfgB14DoorState::door_mode_42. */
#define JFG_DOOR_MODE_SLIDE_Y             1U
#define JFG_DOOR_MODE_ROTATE_X            2U
#define JFG_DOOR_MODE_DOUBLE_SLIDE        3U
#define JFG_DOOR_MODE_ROTATE_Y_ONEWAY     4U
#define JFG_DOOR_MODE_ANIMATED            5U

/* Door char_lock_mask_4B high-bit special locks and message IDs. */
#define JFG_DOOR_LOCK_FLOYD_BIT           0x80U
#define JFG_DOOR_LOCK_GAMEFLAG0_BIT       0x40U
#define JFG_DOOR_MSG_CHAR_BASE            0x129
#define JFG_DOOR_MSG_LOCKED_20            0x96
#define JFG_DOOR_MSG_LOCKED_40            0x128
#define JFG_DOOR_MSG_GAMEFLAG0            0x206
#define JFG_DOOR_PROMPT_DIST_SQ           8000.0f
#define JFG_DOOR_CLOSE_HYSTERESIS_SQ      100.0f
#define JFG_DOOR_ANIM_NONE                0xFFU
#define JFG_DOOR_KEY_LEVEL_MIN            2

/* Door switch constants. */
#define JFG_SWITCH_DELAY_UNINIT           0xFFU
#define JFG_SWITCH_DELAY_FRAMES           0x1E
#define JFG_SWITCH_DITTY_UNLOCK           0x0F
#define JFG_TEX_SLOT_DOOR_SWITCH_BIT      0x10000U

/* Auto-aim tracking constants. */
#define JFG_B14_AUTOAIM_SLOT_COUNT        6
#define JFG_B14_AUTOAIM_SLOT_EMPTY        0xFFU

/* Animated prop / droid / trigger constants. */
#define JFG_ANIM_PLAYER_CMD_END           0x1000
#define JFG_ANIM_PLAYER_CMD_LOOP_A        0x405A
#define JFG_ANIM_PLAYER_CMD_LOOP_B        0x405C
#define JFG_ANIM_PLAYER_CMD_LOOP_C        0x405E
#define JFG_ANIM_PLAYER_CMD_DUR           0x20
#define JFG_ANIM_DROID_CMD_SPIN           0x2008
#define JFG_ANIM_DROID_PHASE_STEP         0x4800

#define JFG_ANIM_SFX_STEP_LEFT            0x00DDU
#define JFG_ANIM_SFX_STEP_RIGHT           0x00DEU
#define JFG_ANIM_SFX_DOOR_FLAG_4          4U
#define JFG_ANIM_SFX_DOOR_FLAG_1          1U

#define JFG_ANIM_TRIG_FLAG_PLAY           0x01U
#define JFG_ANIM_TRIG_FLAG_SKIP_GROUP     0x20U
#define JFG_ANIM_TRIG_FLAG_EXPLOSION      0x40U
#define JFG_ANIM_TRIG_FLAG_PATH           0x80U

#define JFG_EXPLOSION_TRIG_STRIDE         0x24

/* Collision / hit state slice referenced via obj->hit_state_4C (+0x4C). */
typedef struct JfgB14CollisionState {
    u8 reserved_00[0x0A];             /* 0x00..0x09 */
    u16 flags_0A;                     /* 0x0A */
} JfgB14CollisionState;

STATIC_ASSERT(offsetof(JfgB14CollisionState, flags_0A) == 0x0A, "JfgB14CollisionState.flags_0A offset mismatch");

/* Model header slice giving animated texture slot count at +0x10. */
typedef struct JfgB14ModelHeader {
    u8 reserved_00[0x10];             /* 0x00..0x0F */
    u8 num_textures_10;               /* 0x10 */
} JfgB14ModelHeader;

STATIC_ASSERT(offsetof(JfgB14ModelHeader, num_textures_10) == 0x10, "JfgB14ModelHeader.num_textures_10 offset mismatch");

/* 8-byte per-instance texture animation slot at model_inst->tex_slots_74. */
typedef struct JfgB14TexSlot {
    s16 frame_a_00;                   /* 0x00 */
    s16 frame_b_02;                   /* 0x02 */
    u32 flags_04;                     /* 0x04 */
} JfgB14TexSlot;

STATIC_ASSERT(sizeof(JfgB14TexSlot) == 8, "JfgB14TexSlot must be 8 bytes");
STATIC_ASSERT(offsetof(JfgB14TexSlot, flags_04) == 0x04, "JfgB14TexSlot.flags_04 offset mismatch");

/* Model instance slice referenced via obj->model_insts[idx]. */
typedef struct JfgB14ModelInst {
    JfgB14ModelHeader *model_data_00; /* 0x00 */
    u8 reserved_04[0x70];             /* 0x04..0x73 */
    JfgB14TexSlot *tex_slots_74;      /* 0x74 */
} JfgB14ModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB14ModelInst, tex_slots_74) == 0x74, "JfgB14ModelInst.tex_slots_74 offset mismatch");
#endif

/* Door runtime state referenced via obj->state_ptr (+0x68) for obj_type == 7. */
typedef struct JfgB14DoorState {
    f32 base_y_00;                    /* 0x00 */
    f32 scale_override_04;            /* 0x04 */
    s32 sfx_handle_08;                /* 0x08 */
    s32 move_sfx_handle_0C;           /* 0x0C */
    s32 rot_offset_10;                /* 0x10 */
    f32 open_anim_speed_14;           /* 0x14 */
    f32 close_anim_speed_18;          /* 0x18 */
    f32 idle_open_speed_1C;           /* 0x1C */
    f32 idle_close_speed_20;          /* 0x20 */
    f32 cur_anim_speed_24;            /* 0x24 */
    u8 reserved_28[4];                /* 0x28..0x2B */
    s16 rot_limit_2C;                 /* 0x2C */
    s16 base_rot_x_2E;                /* 0x2E */
    s16 base_rot_y_30;                /* 0x30 */
    s16 rot_speed_32;                 /* 0x32 */
    s16 open_offset_34;               /* 0x34 */
    s16 slide_limit_36;               /* 0x36 */
    s16 open_sfx_38;                  /* 0x38 */
    s16 move_sfx_3A;                  /* 0x3A */
    s16 stop_sfx_3C;                  /* 0x3C */
    u16 flags_3E;                     /* 0x3E */
    u16 open_dist_40;                 /* 0x40 */
    u8 door_mode_42;                  /* 0x42 */
    u8 key_level_43;                  /* 0x43 */
    u8 door_id_44;                    /* 0x44 */
    u8 slide_speed_45;                /* 0x45 */
    u8 open_anim_idx_46;              /* 0x46 */
    u8 close_anim_idx_47;             /* 0x47 */
    u8 idle_open_anim_48;             /* 0x48 */
    u8 idle_close_anim_49;            /* 0x49 */
    u8 lock_count_4A;                 /* 0x4A */
    u8 char_lock_mask_4B;             /* 0x4B */
} JfgB14DoorState;

STATIC_ASSERT(offsetof(JfgB14DoorState, sfx_handle_08) == 0x08, "JfgB14DoorState.sfx_handle_08 offset mismatch");
STATIC_ASSERT(offsetof(JfgB14DoorState, move_sfx_handle_0C) == 0x0C, "JfgB14DoorState.move_sfx_handle_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgB14DoorState, rot_offset_10) == 0x10, "JfgB14DoorState.rot_offset_10 offset mismatch");
STATIC_ASSERT(offsetof(JfgB14DoorState, cur_anim_speed_24) == 0x24, "JfgB14DoorState.cur_anim_speed_24 offset mismatch");
STATIC_ASSERT(offsetof(JfgB14DoorState, rot_limit_2C) == 0x2C, "JfgB14DoorState.rot_limit_2C offset mismatch");
STATIC_ASSERT(offsetof(JfgB14DoorState, open_offset_34) == 0x34, "JfgB14DoorState.open_offset_34 offset mismatch");
STATIC_ASSERT(offsetof(JfgB14DoorState, flags_3E) == 0x3E, "JfgB14DoorState.flags_3E offset mismatch");
STATIC_ASSERT(offsetof(JfgB14DoorState, door_mode_42) == 0x42, "JfgB14DoorState.door_mode_42 offset mismatch");
STATIC_ASSERT(offsetof(JfgB14DoorState, door_id_44) == 0x44, "JfgB14DoorState.door_id_44 offset mismatch");
STATIC_ASSERT(offsetof(JfgB14DoorState, lock_count_4A) == 0x4A, "JfgB14DoorState.lock_count_4A offset mismatch");
STATIC_ASSERT(offsetof(JfgB14DoorState, char_lock_mask_4B) == 0x4B, "JfgB14DoorState.char_lock_mask_4B offset mismatch");

/* Forward declaration for JfgB14DoorSwitchState::linked_door_04. */
typedef struct JfgB14Obj JfgB14Obj;

/* Door switch runtime state referenced via obj->state_ptr (+0x68). */
typedef struct JfgB14DoorSwitchState {
    f32 anim_rate_00;                 /* 0x00 */
    JfgB14Obj *linked_door_04;        /* 0x04 */
    u8 frame_state_08;                /* 0x08 */
    u8 pending_flag_09;               /* 0x09 */
    u8 delay_timer_0A;                /* 0x0A */
    u8 ditty_pending_0B;              /* 0x0B */
    u8 switch_active_0C;                       /* 0x0C */
} JfgB14DoorSwitchState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB14DoorSwitchState, linked_door_04) == 0x04, "JfgB14DoorSwitchState.linked_door_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgB14DoorSwitchState, frame_state_08) == 0x08, "JfgB14DoorSwitchState.frame_state_08 offset mismatch");
STATIC_ASSERT(offsetof(JfgB14DoorSwitchState, pending_flag_09) == 0x09, "JfgB14DoorSwitchState.pending_flag_09 offset mismatch");
STATIC_ASSERT(offsetof(JfgB14DoorSwitchState, delay_timer_0A) == 0x0A, "JfgB14DoorSwitchState.delay_timer_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgB14DoorSwitchState, ditty_pending_0B) == 0x0B, "JfgB14DoorSwitchState.ditty_pending_0B offset mismatch");
STATIC_ASSERT(offsetof(JfgB14DoorSwitchState, switch_active_0C) == 0x0C, "JfgB14DoorSwitchState.switch_active_0C offset mismatch");
#endif

/* Player control state slice referenced via player_obj->state_ptr (+0x68). */
typedef struct JfgB14PlayerState {
    s8 player_idx_00;                 /* 0x00 */
    s8 char_id_01;                    /* 0x01 */
    u8 reserved_02[0x1A6];            /* 0x02..0x1A7 */
    JfgB14Obj *autoaim_targets_1A8[JFG_B14_AUTOAIM_SLOT_COUNT]; /* 0x1A8..0x1BF */
    u8 autoaim_slots_1C0[JFG_B14_AUTOAIM_SLOT_COUNT];           /* 0x1C0..0x1C5 */
    u8 reserved_1C6[0x346];           /* 0x1C6..0x50B */
    OpaquePtr floyd_obj_50C;          /* 0x50C */
} JfgB14PlayerState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB14PlayerState, autoaim_targets_1A8) == 0x1A8, "JfgB14PlayerState.autoaim_targets_1A8 offset mismatch");
STATIC_ASSERT(offsetof(JfgB14PlayerState, autoaim_slots_1C0) == 0x1C0, "JfgB14PlayerState.autoaim_slots_1C0 offset mismatch");
STATIC_ASSERT(offsetof(JfgB14PlayerState, floyd_obj_50C) == 0x50C, "JfgB14PlayerState.floyd_obj_50C offset mismatch");
#endif

/* Animated cutscene player state referenced via obj->state_ptr (+0x68). */
typedef struct JfgB14AnimPlayerState {
    u8 reserved_00[0x4C];             /* 0x00..0x4B */
    s16 action_id_4C;                 /* 0x4C */
    s16 script_4E[8];                 /* 0x4E..0x5D */
} JfgB14AnimPlayerState;

STATIC_ASSERT(offsetof(JfgB14AnimPlayerState, action_id_4C) == 0x4C, "JfgB14AnimPlayerState.action_id_4C offset mismatch");
STATIC_ASSERT(offsetof(JfgB14AnimPlayerState, script_4E) == 0x4E, "JfgB14AnimPlayerState.script_4E offset mismatch");

/* Animated droid state referenced via obj->state_ptr (+0x68). */
typedef struct JfgB14AnimDroidState {
    s32 phase_00;                     /* 0x00 */
    s16 cmd_04;                       /* 0x04 */
    s16 angle_06;                     /* 0x06 */
    s16 end_08;                       /* 0x08 */
} JfgB14AnimDroidState;

STATIC_ASSERT(offsetof(JfgB14AnimDroidState, phase_00) == 0x00, "JfgB14AnimDroidState.phase_00 offset mismatch");
STATIC_ASSERT(offsetof(JfgB14AnimDroidState, cmd_04) == 0x04, "JfgB14AnimDroidState.cmd_04 offset mismatch");
STATIC_ASSERT(offsetof(JfgB14AnimDroidState, angle_06) == 0x06, "JfgB14AnimDroidState.angle_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgB14AnimDroidState, end_08) == 0x08, "JfgB14AnimDroidState.end_08 offset mismatch");

/* Animation trigger ROM descriptor referenced via obj->rom_def_3C (+0x3C). */
typedef struct JfgB14AnimTriggerDef {
    u8 reserved_00[0x0A];             /* 0x00..0x09 */
    u16 start_radius_0A;              /* 0x0A */
    u16 stop_radius_0C;               /* 0x0C */
    u8 player_mask_0E;                /* 0x0E */
    u8 seq_id_0F;                     /* 0x0F */
    u8 flags_10;                      /* 0x10 */
    u8 stop_on_exit_11;               /* 0x11 */
    s16 seq_sfx_12;                   /* 0x12 */
    s16 trigger_sfx_14;               /* 0x14 */
} JfgB14AnimTriggerDef;

STATIC_ASSERT(offsetof(JfgB14AnimTriggerDef, start_radius_0A) == 0x0A, "JfgB14AnimTriggerDef.start_radius_0A offset mismatch");
STATIC_ASSERT(offsetof(JfgB14AnimTriggerDef, stop_radius_0C) == 0x0C, "JfgB14AnimTriggerDef.stop_radius_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgB14AnimTriggerDef, player_mask_0E) == 0x0E, "JfgB14AnimTriggerDef.player_mask_0E offset mismatch");
STATIC_ASSERT(offsetof(JfgB14AnimTriggerDef, seq_id_0F) == 0x0F, "JfgB14AnimTriggerDef.seq_id_0F offset mismatch");
STATIC_ASSERT(offsetof(JfgB14AnimTriggerDef, flags_10) == 0x10, "JfgB14AnimTriggerDef.flags_10 offset mismatch");
STATIC_ASSERT(offsetof(JfgB14AnimTriggerDef, stop_on_exit_11) == 0x11, "JfgB14AnimTriggerDef.stop_on_exit_11 offset mismatch");
STATIC_ASSERT(offsetof(JfgB14AnimTriggerDef, seq_sfx_12) == 0x12, "JfgB14AnimTriggerDef.seq_sfx_12 offset mismatch");
STATIC_ASSERT(offsetof(JfgB14AnimTriggerDef, trigger_sfx_14) == 0x14, "JfgB14AnimTriggerDef.trigger_sfx_14 offset mismatch");

/* Explosion definition header passed to objExplosionSetupTriggers. */
typedef struct JfgB14ExplosionDef {
    u8 reserved_00[0x0C];             /* 0x00..0x0B */
    s16 *trigger_descs_0C;            /* 0x0C */
    u8 reserved_10[0x20];             /* 0x10..0x2F */
    u8 trigger_count_30;              /* 0x30 */
} JfgB14ExplosionDef;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB14ExplosionDef, trigger_descs_0C) == 0x0C, "JfgB14ExplosionDef.trigger_descs_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgB14ExplosionDef, trigger_count_30) == 0x30, "JfgB14ExplosionDef.trigger_count_30 offset mismatch");
#endif

/* Object instance layout shared across props_8_helpers.c and props_8_ops.c. */
struct JfgB14Obj {
    s16 rot_x;                        /* 0x00 */
    s16 rot_y;                        /* 0x02 */
    s16 rot_z;                        /* 0x04 */
    s16 flags_06;                     /* 0x06 */
    f32 scale;                        /* 0x08 */
    Vec3f pos;                        /* 0x0C */
    u8 reserved_18[0x10];             /* 0x18..0x27 */
    f32 anim_frame_28;                /* 0x28 */
    u8 reserved_2C[0x0E];             /* 0x2C..0x39 */
    s8 subpart_idx_3A;                /* 0x3A */
    s8 anim_move_3B;                  /* 0x3B */
    OpaquePtr rom_def_3C;             /* 0x3C */
    u8 reserved_40[0x08];             /* 0x40..0x47 */
    s16 obj_type;                     /* 0x48 */
    s16 model_id;                     /* 0x4A */
    JfgB14CollisionState *hit_state_4C; /* 0x4C */
    u8 reserved_50[0x18];             /* 0x50..0x67 */
    OpaquePtr state_ptr;              /* 0x68 */
    JfgB14ModelInst **model_insts;    /* 0x6C */
    s32 trigger_buf_word_70;          /* 0x70 */
    u8 reserved_74[0x14];             /* 0x74..0x87 */
    s32 trigger_active_88;            /* 0x88 */
    s32 runtime_flags;                /* 0x8C */
    u8 reserved_90[0x03];             /* 0x90..0x92 */
    u8 targetted_by_player_93[4];     /* 0x93..0x96 */
};

STATIC_ASSERT(offsetof(JfgB14Obj, pos) == 0x0C, "JfgB14Obj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgB14Obj, anim_frame_28) == 0x28, "JfgB14Obj.anim_frame_28 offset mismatch");
STATIC_ASSERT(offsetof(JfgB14Obj, subpart_idx_3A) == 0x3A, "JfgB14Obj.subpart_idx_3A offset mismatch");
STATIC_ASSERT(offsetof(JfgB14Obj, anim_move_3B) == 0x3B, "JfgB14Obj.anim_move_3B offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB14Obj, rom_def_3C) == 0x3C, "JfgB14Obj.rom_def_3C offset mismatch");
STATIC_ASSERT(offsetof(JfgB14Obj, obj_type) == 0x48, "JfgB14Obj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgB14Obj, hit_state_4C) == 0x4C, "JfgB14Obj.hit_state_4C offset mismatch");
STATIC_ASSERT(offsetof(JfgB14Obj, state_ptr) == 0x68, "JfgB14Obj.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgB14Obj, model_insts) == 0x6C, "JfgB14Obj.model_insts offset mismatch");
STATIC_ASSERT(offsetof(JfgB14Obj, trigger_buf_word_70) == 0x70, "JfgB14Obj.trigger_buf_word_70 offset mismatch");
STATIC_ASSERT(offsetof(JfgB14Obj, trigger_active_88) == 0x88, "JfgB14Obj.trigger_active_88 offset mismatch");
STATIC_ASSERT(offsetof(JfgB14Obj, runtime_flags) == 0x8C, "JfgB14Obj.runtime_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgB14Obj, targetted_by_player_93) == 0x93, "JfgB14Obj.targetted_by_player_93 offset mismatch");
#endif

/* Zero-cast ABI adapters for game_api.h signatures and engine globals. */
static inline JfgB14Obj *jfgB14ObjFromBytePtr(BytePtr raw) {
    return (JfgB14Obj *)(void *)raw;
}

static inline JfgB14Obj *jfgB14ObjFromS32Ptr(s32 *raw) {
    return (JfgB14Obj *)(void *)raw;
}

static inline JfgB14Obj *jfgB14ObjFromWord(s32 obj_word) {
    return (JfgB14Obj *)(intptr_t)obj_word;
}

static inline JfgB14Obj **jfgGetPlayerObjList(s32 *count_out) {
    return (JfgB14Obj **)(uintptr_t)(u32)objGetPlayerlist(count_out);
}

static inline JfgB14Obj **jfgGetAnimPlayerObjList(s32 *count_out) {
    return (JfgB14Obj **)(uintptr_t)(u32)objGetAnimPlayerlist(count_out);
}

static inline f32 jfgDoorSwitchRateFromU32(u32 bits) {
    /* TODO: game_api.h types gEngineDataVar_650 (0x800ABAE8) as u32 instead of f32. */
    f32 out = 0.0f;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline s16 jfgGetDoorLockTextId(u8 key_level) {
    /* TODO: game_api.h types gEngineDataVar_106 (0x800A1180) as s32 instead of s16[]. */
    const s16 *table = (const s16 *)(const void *)&gEngineDataVar_106;
    return table[key_level];
}

static inline void jfgPlaySoundXYZ(u16 sfx_id, const Vec3f *pos, u8 flags, s32 *handle_out) {
    s32 x_bits = 0;
    s32 z_bits = 0;
    memcpy(&x_bits, &pos->x, sizeof(x_bits));
    memcpy(&z_bits, &pos->z, sizeof(z_bits));
    amSndPlayXYZ(sfx_id, x_bits, pos->y, z_bits, flags, handle_out);
}

static inline s32 jfgPlayerHasKey(s32 player_idx, s8 char_id, s32 key_id) {
    /* TODO: game_api.h omits player_idx ($a0) and char_id ($a1) on mainPlayerHas. */
    (void)player_idx;
    (void)char_id;
    return mainPlayerHas(key_id);
}

static inline void jfgDoorSwitchTriggerOverlay(u8 pending_flag) {
    /* TODO: overlay runlink callback takes (u32 pending_flag); game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    TrapDanglingJump((OpaquePtr)(uintptr_t)pending_flag, NULL, 0.0f);
}

static inline void jfgDoorShowLockPrompt(JfgB14PlayerState *player_state, s32 lock_msg_id) {
    /* TODO: overlay runlink callback takes (player_state, lock_msg_id); game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    TrapDanglingJump(player_state, (s32 *)(intptr_t)lock_msg_id, 0.0f);
}

static inline s32 jfgHitPlayerAtPos(const Vec3f *pos, f32 radius, s32 player_mask, s32 *hit_out) {
    /* TODO: game_api.h types hitPlayer's 6th argument (s32 *hit_out) as s32. */
    return hitPlayer(pos->x, pos->y, pos->z, radius, player_mask, (s32)(intptr_t)hit_out);
}

static inline void jfgInitExplosionTrigger(s32 slot_word, s32 trig_type, s32 part_id) {
    /* TODO: game_api.h omits $a1 (trig_type) and $a2 (part_id) on partInitTrigger. */
    (void)trig_type;
    (void)part_id;
    partInitTrigger(slot_word);
}

#endif /* SUBSYSTEMS_WAVE4B_OBJECTS_B14_H */
