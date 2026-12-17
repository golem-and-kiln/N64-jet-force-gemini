#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B36_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B36_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/objects/mod_objects_9_helpers.c and
 * src/game/modules/objects/mod_objects_9_ops.c (batch wave8_mods_objects_b36).
 */

/* Mr. Hints state machine IDs. */
typedef enum JfgMrHintsMode {
    JFG_MRHINTS_MODE_IDLE           = 0,
    JFG_MRHINTS_MODE_TURN           = 1,
    JFG_MRHINTS_MODE_STATIONARY     = 2,
    JFG_MRHINTS_MODE_TURN_APPROACH  = 3,
    JFG_MRHINTS_MODE_APPROACH       = 4,
    JFG_MRHINTS_MODE_TURN_PLAYER    = 5,
    JFG_MRHINTS_MODE_INTRO_TALK     = 6,
    JFG_MRHINTS_MODE_REPEAT_TALK    = 7,
    JFG_MRHINTS_MODE_TALK_FIRST     = 8,
    JFG_MRHINTS_MODE_TALK_REPEAT    = 9,
    JFG_MRHINTS_MODE_FIDGET_A       = 10,
    JFG_MRHINTS_MODE_FIDGET_B       = 11,
    JFG_MRHINTS_MODE_FIDGET_C       = 12,
    JFG_MRHINTS_MODE_MAGIC_REWARD   = 13,
    JFG_MRHINTS_MODE_START_LEVEL    = 14,
    JFG_MRHINTS_MODE_SLEEP          = 15,
    JFG_MRHINTS_MODE_HIT_A          = 16,
    JFG_MRHINTS_MODE_HIT_B          = 17,
    JFG_MRHINTS_MODE_FIDGET_SPECIAL = 18,
    JFG_MRHINTS_MODE_TALK_ALT_IDLE  = 19
} JfgMrHintsMode;

/* Mr. Hints / floating / object / font constants. */
#define JFG_MRHINTS_HP_ALIVE_MIN        0x100
#define JFG_MRHINTS_HIT_REACT_FLAG      0x20000000U
#define JFG_MRHINTS_PLAYER_JETPACK      0x0BU
#define JFG_MRHINTS_JOY_TALK_BTN        0x8000U
#define JFG_MRHINTS_JOY_ADVANCE_BTN     0x1000U
#define JFG_MRHINTS_OBJ_SPECIAL_304     0x304
#define JFG_MRHINTS_OBJ_SPECIAL_264     0x264
#define JFG_MRHINTS_HINT_ALT_A          0x2B
#define JFG_MRHINTS_HINT_ALT_B          0x2C
#define JFG_MRHINTS_PAUSE_TICKS         0x0A
#define JFG_MRHINTS_HOME_ARRIVE_SQ      144.0f
#define JFG_MRHINTS_APPROACH_OFFSET     80.0f
#define JFG_MRHINTS_APPROACH_REACH_SQ   64.0f
#define JFG_MRHINTS_MAGIC_SPAWN_Y       30.0f
#define JFG_MRHINTS_MAGIC_SPAWN_ROT     8.0f
#define JFG_MRHINTS_MAGIC_SPAWN_SCALE   1.0f
#define JFG_MRHINTS_MAGIC_TUNE          0x46U
#define JFG_MRHINTS_MAGIC_SFX_PRE       0xFA
#define JFG_MRHINTS_MAGIC_SFX_SPAWN     6
#define JFG_MRHINTS_TURN_STEP_MAX       0x16C
#define JFG_MRHINTS_ANGLE_HALF          0x8000
#define JFG_MRHINTS_YAW_TOLERANCE_WIDE  0x3FF
#define JFG_MRHINTS_YAW_TOLERANCE_TIGHT 0xFF
#define JFG_MRHINTS_FOV_APPROACH_MIN    (-0x2AA9)
#define JFG_MRHINTS_FOV_APPROACH_MAX    0x2AAA
#define JFG_MRHINTS_FOV_STATIONARY_MIN  (-0x1554)
#define JFG_MRHINTS_FOV_STATIONARY_MAX  0x1555
#define JFG_MRHINTS_FOV_BACK_MIN        (-0x6AAA)
#define JFG_MRHINTS_FOV_BACK_MAX        0x6AAB
#define JFG_MRHINTS_SPEAK_FIRST_SLOT    5
#define JFG_MRHINTS_SPEAK_REPEAT_SLOT   6
#define JFG_MRHINTS_SFX_PRIORITY        4U

#define JFG_FLOATING_ANIM_RATE          0.1667f
#define JFG_FLOATING_RISE_INIT_PHASE    (-0x3000)
#define JFG_FLOATING_LIGHT_BASE_Z       (-16.0f)
#define JFG_FLOATING_FLAG_FADE          4
#define JFG_FLOATING_ALPHA_INIT         0xFF

#define JFG_OBJ_DEFAULT_LIGHT_R         0xAA
#define JFG_OBJ_DEFAULT_LIGHT_G         0x55
#define JFG_OBJ_DEFAULT_LIGHT_B         0
#define JFG_OBJ_DEFAULT_LIGHT_YAW       (-0x2000)
#define JFG_OBJ_REGION_SIZE             0x19000
#define JFG_OBJ_REGION_ALIGN            0x200
#define JFG_OBJ_MM_TAG_PERM             0xFFFF
#define JFG_OBJ_MM_TAG_ALL              (-1)
#define JFG_OBJ_ROM_INDEX_FILE          0x30U
#define JFG_OBJ_ROM_TABLE_FILE          0x2EU
#define JFG_OBJ_ROM_FTABLES_FILE        0x18U
#define JFG_OBJ_ROM_FINDEX_FILE         0x19U
#define JFG_OBJ_FINDEX_START_WORD       5
#define JFG_OBJ_FINDEX_END_WORD         6
#define JFG_OBJ_RUNLINK_INIT_MOD        0x21

#define JFG_FONT_COUNT                  4
#define JFG_FONT_WINDOW_COUNT           8
#define JFG_FONT_STRING_COUNT           32
#define JFG_FONT_CACHE_LINE_COUNT       256
#define JFG_FONT_GLYPH_COUNT            256
#define JFG_FONT_CACHE_ALLOC_SIZE       0x8010
#define JFG_FONT_CACHE_LINE_ALLOC       0x1000
#define JFG_FONT_CACHE_STRIDE           0x80
#define JFG_FONT_CACHE_HEADER_PAD       0x10U
#define JFG_FONT_WORK_BUF_SIZE          0x200
#define JFG_FONT_DX_TABLE_SIZE          0x400
#define JFG_FONT_MM_TAG                 ((s32)0xFF0000FFU)
#define JFG_FONT_ROM_INFO_FILE          0x3AU
#define JFG_FONT_ROM_GLYPH_FILE         0x3BU
#define JFG_FONT_CHAR_FREE              0xFFU

/* 12-byte Mr. Hints animation table entry. */
typedef struct JfgMrHintsAnimEntry {
    s16 flags_00;   /* 0x00 */
    s16 anim_id;    /* 0x02 */
    f32 anim_speed; /* 0x04 */
    f32 move_speed; /* 0x08 */
} JfgMrHintsAnimEntry;

STATIC_ASSERT(sizeof(JfgMrHintsAnimEntry) == 0x0C, "JfgMrHintsAnimEntry must be 12 bytes");
STATIC_ASSERT(offsetof(JfgMrHintsAnimEntry, anim_id) == 0x02, "JfgMrHintsAnimEntry.anim_id mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsAnimEntry, anim_speed) == 0x04, "JfgMrHintsAnimEntry.anim_speed mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsAnimEntry, move_speed) == 0x08, "JfgMrHintsAnimEntry.move_speed mismatch");

/* 4-byte Mr. Hints voice-line entry. */
typedef struct JfgMrHintsSpeakEntry {
    s16 sfx_id;     /* 0x00 */
    u8 reserved_02; /* 0x02 */
    s8 rand_count;  /* 0x03 */
} JfgMrHintsSpeakEntry;

STATIC_ASSERT(sizeof(JfgMrHintsSpeakEntry) == 0x04, "JfgMrHintsSpeakEntry must be 4 bytes");
STATIC_ASSERT(offsetof(JfgMrHintsSpeakEntry, rand_count) == 0x03, "JfgMrHintsSpeakEntry.rand_count mismatch");

/* 56-byte Mr. Hints per-type configuration record in gMod032_mrhintsinit_data_1. */
typedef struct JfgMrHintsConfig {
    s16 obj_type;                     /* 0x00 */
    s16 rot_x_offset;                 /* 0x02 */
    JfgMrHintsAnimEntry *anim_table;  /* 0x04 */
    JfgMrHintsSpeakEntry *speak_table;/* 0x08 */
    s8 *hit_react_modes;              /* 0x0C */
    f32 sfx_frame_10;                 /* 0x10 */
    f32 spawn_frame_14;               /* 0x14 */
    f32 min_frame_18;                 /* 0x18 */
    f32 max_frame_1C;                 /* 0x1C */
    u16 flags_20;                     /* 0x20 */
    s16 spawn_dist_22;                /* 0x22 */
    f32 start_level_frame_24;         /* 0x24 */
    f32 min_frame_28;                 /* 0x28 */
    f32 max_frame_2C;                 /* 0x2C */
    s32 flags_30;                     /* 0x30 */
    s32 default_flags_34;             /* 0x34 */
} JfgMrHintsConfig;

STATIC_ASSERT(offsetof(JfgMrHintsConfig, rot_x_offset) == 0x02, "JfgMrHintsConfig.rot_x_offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgMrHintsConfig) == 0x38, "JfgMrHintsConfig must be 56 bytes on N64");
STATIC_ASSERT(offsetof(JfgMrHintsConfig, anim_table) == 0x04, "JfgMrHintsConfig.anim_table mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsConfig, speak_table) == 0x08, "JfgMrHintsConfig.speak_table mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsConfig, hit_react_modes) == 0x0C, "JfgMrHintsConfig.hit_react_modes mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsConfig, spawn_dist_22) == 0x22, "JfgMrHintsConfig.spawn_dist_22 mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsConfig, default_flags_34) == 0x34, "JfgMrHintsConfig.default_flags_34 mismatch");
#endif

/* 56-byte Mr. Hints runtime object state (obj->state). */
typedef struct JfgMrHintsState {
    u8 mode;               /* 0x00 */
    s8 already_spoken_flag;/* 0x01 */
    s16 target_yaw;        /* 0x02 */
    f32 home_x;            /* 0x04 */
    f32 home_y;            /* 0x08 */
    f32 home_z;            /* 0x0C */
    f32 wander_radius;     /* 0x10 */
    f32 wander_radius_sq;  /* 0x14 */
    f32 talk_radius;       /* 0x18 */
    f32 talk_max_dy;       /* 0x1C */
    f32 talk_min_dy;       /* 0x20 */
    f32 cur_speed;         /* 0x24 */
    f32 target_speed;      /* 0x28 */
    s32 snd_handle;        /* 0x2C */
    s8 timer_30;           /* 0x30 */
    u8 hint_group_id;      /* 0x31 */
    u8 hint_flag_id;       /* 0x32 */
    u8 next_state;         /* 0x33 */
    u8 talked_once;        /* 0x34 */
    u8 trigger_count;      /* 0x35 */
    u8 returning_home;     /* 0x36 */
    u8 return_timer;       /* 0x37 */
} JfgMrHintsState;

STATIC_ASSERT(sizeof(JfgMrHintsState) == 0x38, "JfgMrHintsState must be 56 bytes");
STATIC_ASSERT(offsetof(JfgMrHintsState, target_yaw) == 0x02, "JfgMrHintsState.target_yaw mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsState, cur_speed) == 0x24, "JfgMrHintsState.cur_speed mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsState, snd_handle) == 0x2C, "JfgMrHintsState.snd_handle mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsState, hint_flag_id) == 0x32, "JfgMrHintsState.hint_flag_id mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsState, return_timer) == 0x37, "JfgMrHintsState.return_timer mismatch");

/* Hitbox slice referenced by obj->hitbox (+0x4C). */
typedef struct JfgMrHintsHitbox {
    u8 reserved_00[0x06]; /* 0x00..0x05 */
    s16 health;           /* 0x06 */
    s32 flags_08;         /* 0x08 */
    u8 reserved_0C[0x25]; /* 0x0C..0x30 */
    u8 hint_group_31;     /* 0x31 */
} JfgMrHintsHitbox;

STATIC_ASSERT(offsetof(JfgMrHintsHitbox, health) == 0x06, "JfgMrHintsHitbox.health mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsHitbox, flags_08) == 0x08, "JfgMrHintsHitbox.flags_08 mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsHitbox, hint_group_31) == 0x31, "JfgMrHintsHitbox.hint_group_31 mismatch");

/* Model definition slice referenced by slot->model (+0x00). */
typedef struct JfgMrHintsModelDef {
    u8 reserved_00[0x11]; /* 0x00..0x10 */
    u8 tex_anim_flag_11;  /* 0x11 */
    u8 reserved_12[0x3C]; /* 0x12..0x4D */
    s8 has_bones_4E;      /* 0x4E */
} JfgMrHintsModelDef;

STATIC_ASSERT(offsetof(JfgMrHintsModelDef, tex_anim_flag_11) == 0x11, "JfgMrHintsModelDef.tex_anim_flag_11 mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsModelDef, has_bones_4E) == 0x4E, "JfgMrHintsModelDef.has_bones_4E mismatch");

/* Model slot instance slice referenced by obj->models[i] (+0x6C). */
typedef struct JfgMrHintsModelSlot {
    JfgMrHintsModelDef *model; /* 0x00 */
    u8 reserved_04[0x06];      /* 0x04..0x09 */
    s8 dirty_0A;               /* 0x0A */
    s8 mtx_buf_idx;            /* 0x0B */
    u8 reserved_0C[0x04];      /* 0x0C..0x0F */
    s32 *mtx_bufs[2];          /* 0x10..0x17 */
} JfgMrHintsModelSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMrHintsModelSlot, dirty_0A) == 0x0A, "JfgMrHintsModelSlot.dirty_0A mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsModelSlot, mtx_buf_idx) == 0x0B, "JfgMrHintsModelSlot.mtx_buf_idx mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsModelSlot, mtx_bufs) == 0x10, "JfgMrHintsModelSlot.mtx_bufs mismatch");
#endif

/* Player controller state slice referenced by player->state (+0x68). */
typedef struct JfgMrHintsPlayerState {
    u8 reserved_00[0x1F9];  /* 0x000..0x1F8 */
    u8 fade_block_1F9;      /* 0x1F9 */
    u8 reserved_1FA[0x36E]; /* 0x1FA..0x567 */
    u8 move_state;          /* 0x568 */
    u8 reserved_569[0x5F];  /* 0x569..0x5C7 */
    s16 hint_timer_5C8;     /* 0x5C8 */
} JfgMrHintsPlayerState;

STATIC_ASSERT(offsetof(JfgMrHintsPlayerState, fade_block_1F9) == 0x1F9, "JfgMrHintsPlayerState.fade_block_1F9 mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsPlayerState, move_state) == 0x568, "JfgMrHintsPlayerState.move_state mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsPlayerState, hint_timer_5C8) == 0x5C8, "JfgMrHintsPlayerState.hint_timer_5C8 mismatch");

/* Mr. Hints / player object layout slice. */
typedef struct JfgMrHintsObj {
    s16 rot_x;                    /* 0x00 */
    s16 rot_y;                    /* 0x02 */
    s16 rot_z;                    /* 0x04 */
    s16 flags_06;                 /* 0x06 */
    f32 scale;                    /* 0x08 */
    Vec3f pos;                    /* 0x0C..0x17 */
    u8 reserved_18[0x04];         /* 0x18..0x1B */
    Vec3f vel;                    /* 0x1C..0x27 */
    f32 anim_frame;               /* 0x28 */
    u8 reserved_2C[0x0E];         /* 0x2C..0x39 */
    s8 model_idx;                 /* 0x3A */
    s8 anim_idx;                  /* 0x3B */
    u8 reserved_3C[0x0E];         /* 0x3C..0x49 */
    s16 obj_type;                 /* 0x4A */
    JfgMrHintsHitbox *hitbox;     /* 0x4C */
    u8 reserved_50[0x04];         /* 0x50..0x53 */
    OpaquePtr light_54;           /* 0x54 */
    u8 reserved_58[0x10];         /* 0x58..0x67 */
    OpaquePtr state;              /* 0x68 */
    JfgMrHintsModelSlot **models; /* 0x6C */
    u8 reserved_70[0x14];         /* 0x70..0x83 */
    s32 flags_84;                 /* 0x84 */
    u8 reserved_88[0x04];         /* 0x88..0x8B */
    s32 runtime_flags;            /* 0x8C */
    u8 reserved_90[0x03];         /* 0x90..0x92 */
    u8 active_flag_93;                   /* 0x93 */
} JfgMrHintsObj;

STATIC_ASSERT(offsetof(JfgMrHintsObj, pos) == 0x0C, "JfgMrHintsObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsObj, vel) == 0x1C, "JfgMrHintsObj.vel mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsObj, anim_frame) == 0x28, "JfgMrHintsObj.anim_frame mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsObj, model_idx) == 0x3A, "JfgMrHintsObj.model_idx mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsObj, anim_idx) == 0x3B, "JfgMrHintsObj.anim_idx mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsObj, obj_type) == 0x4A, "JfgMrHintsObj.obj_type mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgMrHintsObj, hitbox) == 0x4C, "JfgMrHintsObj.hitbox mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsObj, state) == 0x68, "JfgMrHintsObj.state mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsObj, models) == 0x6C, "JfgMrHintsObj.models mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsObj, flags_84) == 0x84, "JfgMrHintsObj.flags_84 mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsObj, runtime_flags) == 0x8C, "JfgMrHintsObj.runtime_flags mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsObj, active_flag_93) == 0x93, "JfgMrHintsObj.active_flag_93 mismatch");
#endif

/* Game character state slice returned by mainGetGameCharacter(). */
typedef struct JfgMrHintsGameChar {
    u8 reserved_00[0x0A]; /* 0x00..0x09 */
    u16 flags_0A;         /* 0x0A */
} JfgMrHintsGameChar;

STATIC_ASSERT(offsetof(JfgMrHintsGameChar, flags_0A) == 0x0A, "JfgMrHintsGameChar.flags_0A mismatch");

/* Game save/progress slice returned by mainGetGame(). */
typedef struct JfgMrHintsGameState {
    u8 reserved_00[0x08];       /* 0x00..0x07 */
    u8 hint_seen_bits[0x22E];   /* 0x08..0x235 */
    u16 state_236;              /* 0x236 */
} JfgMrHintsGameState;

STATIC_ASSERT(offsetof(JfgMrHintsGameState, hint_seen_bits) == 0x08, "JfgMrHintsGameState.hint_seen_bits mismatch");
STATIC_ASSERT(offsetof(JfgMrHintsGameState, state_236) == 0x236, "JfgMrHintsGameState.state_236 mismatch");

/* Floating object definition, state, parent, light, and object slices. */
typedef struct JfgFloatingSetup {
    u8 reserved_00[0x0A]; /* 0x00..0x09 */
    u8 amplitude;         /* 0x0A */
    u8 rise_amp;          /* 0x0B */
    f32 scale_mult;       /* 0x0C */
} JfgFloatingSetup;

STATIC_ASSERT(offsetof(JfgFloatingSetup, amplitude) == 0x0A, "JfgFloatingSetup.amplitude mismatch");
STATIC_ASSERT(offsetof(JfgFloatingSetup, rise_amp) == 0x0B, "JfgFloatingSetup.rise_amp mismatch");
STATIC_ASSERT(offsetof(JfgFloatingSetup, scale_mult) == 0x0C, "JfgFloatingSetup.scale_mult mismatch");

typedef struct JfgFloatingModelDef {
    f32 base_scale; /* 0x00 */
} JfgFloatingModelDef;

typedef struct JfgFloatingState {
    f32 base_y;   /* 0x00 */
    f32 bob_amp;  /* 0x04 */
    s16 phase;    /* 0x08 */
    s16 rise_amp; /* 0x0A */
} JfgFloatingState;

STATIC_ASSERT(sizeof(JfgFloatingState) == 0x0C, "JfgFloatingState must be 12 bytes");
STATIC_ASSERT(offsetof(JfgFloatingState, phase) == 0x08, "JfgFloatingState.phase mismatch");
STATIC_ASSERT(offsetof(JfgFloatingState, rise_amp) == 0x0A, "JfgFloatingState.rise_amp mismatch");

typedef struct JfgFloatingParent {
    u8 reserved_00[0x0E]; /* 0x00..0x0D */
    s16 rot_x;            /* 0x0E */
    s16 rot_y;            /* 0x10 */
    u8 reserved_12[0x08]; /* 0x12..0x19 */
    s16 offset_x;         /* 0x1A */
    s16 offset_y;         /* 0x1C */
    s16 offset_z;         /* 0x1E */
} JfgFloatingParent;

STATIC_ASSERT(offsetof(JfgFloatingParent, rot_x) == 0x0E, "JfgFloatingParent.rot_x mismatch");
STATIC_ASSERT(offsetof(JfgFloatingParent, offset_x) == 0x1A, "JfgFloatingParent.offset_x mismatch");
STATIC_ASSERT(offsetof(JfgFloatingParent, offset_y) == 0x1C, "JfgFloatingParent.offset_y mismatch");

typedef struct JfgFloatingLight {
    u8 reserved_00[0x08]; /* 0x00..0x07 */
    Vec3f dir;            /* 0x08..0x13 */
} JfgFloatingLight;

STATIC_ASSERT(offsetof(JfgFloatingLight, dir) == 0x08, "JfgFloatingLight.dir mismatch");

typedef struct JfgFloatingObj {
    s16 rot_x;                     /* 0x00 */
    s16 rot_y;                     /* 0x02 */
    s16 rot_z;                     /* 0x04 */
    s16 flags_06;                  /* 0x06 */
    f32 scale;                     /* 0x08 */
    Vec3f pos;                     /* 0x0C..0x17 */
    u8 reserved_18[0x28];          /* 0x18..0x3F */
    JfgFloatingModelDef *def_40;   /* 0x40 */
    u8 reserved_44[0x24];          /* 0x44..0x67 */
    JfgFloatingState *state;       /* 0x68 */
    JfgMrHintsModelSlot **models;  /* 0x6C */
    JfgFloatingParent *parent;     /* 0x70 */
    JfgFloatingLight **light_slot; /* 0x74 */
    u8 reserved_78[0x0C];          /* 0x78..0x83 */
    s32 flags_84;                  /* 0x84 */
    s32 fade_active;               /* 0x88 */
    s32 alpha;                     /* 0x8C (low byte is light intensity) */
} JfgFloatingObj;

STATIC_ASSERT(offsetof(JfgFloatingObj, flags_06) == 0x06, "JfgFloatingObj.flags_06 mismatch");
STATIC_ASSERT(offsetof(JfgFloatingObj, scale) == 0x08, "JfgFloatingObj.scale mismatch");
STATIC_ASSERT(offsetof(JfgFloatingObj, pos) == 0x0C, "JfgFloatingObj.pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFloatingObj, def_40) == 0x40, "JfgFloatingObj.def_40 mismatch");
STATIC_ASSERT(offsetof(JfgFloatingObj, state) == 0x68, "JfgFloatingObj.state mismatch");
STATIC_ASSERT(offsetof(JfgFloatingObj, parent) == 0x70, "JfgFloatingObj.parent mismatch");
STATIC_ASSERT(offsetof(JfgFloatingObj, light_slot) == 0x74, "JfgFloatingObj.light_slot mismatch");
STATIC_ASSERT(offsetof(JfgFloatingObj, alpha) == 0x8C, "JfgFloatingObj.alpha mismatch");
#endif

/* Font subsystem structures initialized by fontInit. */
typedef struct JfgInitFontWindow {
    s16 cursor_x;     /* 0x00 */
    s16 cursor_y;     /* 0x02 */
    s16 x1;           /* 0x04 */
    s16 y1;           /* 0x06 */
    s16 x2;           /* 0x08 */
    s16 y2;           /* 0x0A */
    s16 width;        /* 0x0C */
    s16 height;       /* 0x0E */
    u8 bg_r;          /* 0x10 */
    u8 bg_g;          /* 0x11 */
    u8 bg_b;          /* 0x12 */
    u8 bg_a;          /* 0x13 */
    u8 fg_r;          /* 0x14 */
    u8 fg_g;          /* 0x15 */
    u8 fg_b;          /* 0x16 */
    u8 fg_a;          /* 0x17 */
    u8 shadow_r;      /* 0x18 */
    u8 shadow_g;      /* 0x19 */
    u8 shadow_b;      /* 0x1A */
    u8 shadow_a;      /* 0x1B */
    u8 flags_1C;      /* 0x1C */
    u8 font_id;       /* 0x1D */
    u16 flags_1E;     /* 0x1E */
    s16 origin_x;     /* 0x20 */
    s16 origin_y;     /* 0x22 */
    OpaquePtr strings;/* 0x24 */
} JfgInitFontWindow;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgInitFontWindow) == 0x28, "JfgInitFontWindow must be 40 bytes on N64");
STATIC_ASSERT(offsetof(JfgInitFontWindow, strings) == 0x24, "JfgInitFontWindow.strings mismatch");
#endif

typedef struct JfgInitFontString {
    u8 reserved_00;  /* 0x00 */
    u8 param;        /* 0x01 */
    u16 reserved_02; /* 0x02 */
    BytePtr text;    /* 0x04 */
    s16 x;           /* 0x08 */
    s16 y;           /* 0x0A */
    s16 offset_x;    /* 0x0C */
    s16 offset_y;    /* 0x0E */
    u8 fg_r;         /* 0x10 */
    u8 fg_g;         /* 0x11 */
    u8 fg_b;         /* 0x12 */
    u8 fg_a;         /* 0x13 */
    u8 shadow_r;     /* 0x14 */
    u8 shadow_g;     /* 0x15 */
    u8 shadow_b;     /* 0x16 */
    u8 shadow_a;     /* 0x17 */
    u8 flags_18;     /* 0x18 */
    u8 font_id;      /* 0x19 */
    u16 flags_1A;    /* 0x1A */
    OpaquePtr next;  /* 0x1C */
} JfgInitFontString;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgInitFontString) == 0x20, "JfgInitFontString must be 32 bytes on N64");
STATIC_ASSERT(offsetof(JfgInitFontString, next) == 0x1C, "JfgInitFontString.next mismatch");
#endif

typedef struct JfgInitFontInfo {
    u8 width;           /* 0x00 */
    u8 height;          /* 0x01 */
    u8 x_spacing;       /* 0x02 */
    u8 y_spacing;       /* 0x03 */
    u32 rom_offset;     /* 0x04 */
    s16 char_data_size; /* 0x08 */
    u16 format;         /* 0x0A */
    OpaquePtr dl_cmds;  /* 0x0C */
} JfgInitFontInfo;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgInitFontInfo) == 0x10, "JfgInitFontInfo must be 16 bytes on N64");
STATIC_ASSERT(offsetof(JfgInitFontInfo, char_data_size) == 0x08, "JfgInitFontInfo.char_data_size mismatch");
#endif

typedef struct JfgInitGlyphCacheLine {
    u8 font_id;       /* 0x00 */
    u8 char_code;     /* 0x01 */
    u16 cache_offset; /* 0x02 */
    u8 lru_ttl;       /* 0x04 */
    u8 span_rem;      /* 0x05 */
    u16 tex_offset;   /* 0x06 */
    u16 pal_offset;   /* 0x08 */
    u8 u0;            /* 0x0A */
    u8 v0;            /* 0x0B */
    u8 u1;            /* 0x0C */
    u8 v1;            /* 0x0D */
    u8 advance_x;     /* 0x0E */
    u8 reserved_0F;   /* 0x0F */
} JfgInitGlyphCacheLine;

STATIC_ASSERT(sizeof(JfgInitGlyphCacheLine) == 0x10, "JfgInitGlyphCacheLine must be 16 bytes");

typedef struct JfgInitGlyphRomHeader {
    u8 reserved_00[0x08]; /* 0x00..0x07 */
    u8 advance_x;         /* 0x08 */
    u8 reserved_09[0x07]; /* 0x09..0x0F */
} JfgInitGlyphRomHeader;

STATIC_ASSERT(sizeof(JfgInitGlyphRomHeader) == 0x10, "JfgInitGlyphRomHeader must be 16 bytes");

/* Zero-cast ABI helpers for Mr. Hints, fontInit, and objInitObjects. */
static inline const JfgMrHintsConfig *jfgMrHintsConfigTable(void) {
    const void *raw = &gMod032_mrhintsinit_data_1;
    return raw;
}

static inline const JfgMrHintsConfig *jfgMrHintsLookupConfig(s16 obj_type) {
    const JfgMrHintsConfig *entry = jfgMrHintsConfigTable();

    if ((obj_type != entry->obj_type) && (entry->obj_type >= 0)) {
        do {
            entry++;
        } while ((obj_type != entry->obj_type) && (entry->obj_type >= 0));
    }
    return entry;
}

static inline JfgMrHintsObj *jfgMrHintsGetPlayerObj(s32 player_idx) {
    return (JfgMrHintsObj *)(uintptr_t)(u32)objGetPlayerNo(player_idx);
}

static inline s16 *jfgMrHintsAnimTableToS16Ptr(const JfgMrHintsAnimEntry *anim_table) {
    return (s16 *)(uintptr_t)anim_table;
}

static inline BytePtr jfgMrHintsModelSlotAsBytes(JfgMrHintsModelSlot *slot) {
    void *raw = slot;
    return raw;
}

static inline BytePtr jfgMrHintsClearConfigPtr(void) {
    void *raw = &gMod032_mrhintsinit_data_28;
    return raw;
}

static inline OpaquePtr jfgMrHintsAudioFromS32(s32 handle) {
    return (OpaquePtr)(uintptr_t)(u32)handle;
}

static inline JfgInitFontWindow *jfgInitFontWindows(void) {
    void *raw = &Window;
    return raw;
}

static inline JfgInitFontString *jfgInitFontStrings(void) {
    void *raw = &String;
    return raw;
}

static inline u32 *jfgInitFontDxTables(void) {
    return &dxTable;
}

static inline u32 jfgInitOpaqueToU32(OpaquePtr ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline s32 jfgInitOpaqueToS32(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline u32 *jfgInitRomOffsetPtr(u32 rom_offset) {
    return (u32 *)(uintptr_t)rom_offset;
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B36_H */
