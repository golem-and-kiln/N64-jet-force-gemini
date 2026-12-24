#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B15_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B15_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_overlay_globals.h"
#include "types/jfg_engine_structs.h"
#include "game_api.h"

/*
 * Typed structures, enums, constants, and zero-cast ABI helpers for
 * src/game/modules/minigames/mod_minigames_2_ops.c,
 * src/game/modules/minigames/mod_minigames_3.c, and
 * src/game/modules/minigames/mod_minigames_3_helpers.c
 * (batch wave5_mods_small_b15).
 */

/* Racing / Sprint / Duckshoot constants. */
#define JFG_RACE_MAX_PLAYERS              4
#define JFG_RACE_CHAR_COUNT               4
#define JFG_RACE_CHAR_MASK                0x1FU
#define JFG_RACE_CHAR_PRESERVE_MASK       0xE0U
#define JFG_RACE_DEFAULT_CHAR_TYPE        3U
#define JFG_RACE_DEFAULT_LAPS             3
#define JFG_RACE_DEFAULT_PICKUPS          7
#define JFG_RACE_DEFAULT_START_BOOST      3
#define JFG_RACE_DEFAULT_AI_COUNT         3
#define JFG_RACE_TIME_SHIFT               18U
#define JFG_RACE_TIME_MASK                0xFFFC0000U
#define JFG_RACE_RECORD_COUNT             5
#define JFG_RACE_INITIALS_VELA_BITS       ((0x15U << 12) | (0x04U << 6) | 0x0BU)
#define JFG_RACE_INITIALS_JUNO_BITS       ((0x09U << 12) | (0x14U << 6) | 0x0DU)
#define JFG_SPRINT_SHIP_RUMBLE_STRENGTH   0x32
#define JFG_SPRINT_SHIP_RUMBLE_DUR        0.2f
#define JFG_SPRINT_COLLISION_DIST_THRESH  5.0f
#define JFG_DUCKSHOOT_TARGET_OBJ_TYPE     0x23E
#define JFG_DUCKSHOOT_TARGET_FLAGS        0x12

/* Arcade cabinet and race pickup constants. */
#define JFG_ARCADE_LEVEL_SPRINT           0x102
#define JFG_ARCADE_LEVEL_MIZAR_RACE       0x18D
#define JFG_ARCADE_JOY_A_MASK             0x8000U
#define JFG_ARCADE_JOY_B_MASK             0x4000U
#define JFG_ARCADE_JOY_START_MASK         0x1000U
#define JFG_ARCADE_JOY_CONFIRM_MASK       0x9000U
#define JFG_ARCADE_JOY_CANCEL_MASK        0xC000U
#define JFG_ARCADE_PLAYER_READY_FLAGS     0x100
#define JFG_ARCADE_YAW_DIFF_MIN           (-0x1FFF)
#define JFG_ARCADE_YAW_DIFF_LIMIT         0x2000
#define JFG_ARCADE_MODE_ENTER             1
#define JFG_ARCADE_MODE_EXIT              2
#define JFG_ARCADE_PAUSE_DISABLE_TICKS    0x0A
#define JFG_ARCADE_FADE_VISIBLE_MIN       0x41U
#define JFG_ARCADE_FADE_ACTIVE_MIN        0x81U
#define JFG_ARCADE_FADE_MAX               0xC0U
#define JFG_ARCADE_FADE_BASE              0x40
#define JFG_ARCADE_TEXT_FADE_BASE         0x80
#define JFG_ARCADE_SCREEN_CENTER_X        0xA0
#define JFG_ARCADE_SCREEN_CENTER_Y        0x78
#define JFG_ARCADE_INNER_HALF_W           0x78
#define JFG_ARCADE_INNER_HALF_H           0x5A
#define JFG_ARCADE_BG_COLOR               0xE0U
#define JFG_ARCADE_OUT_ORDER_BG_COLOR     0x808080A0U
#define JFG_ARCADE_ALPHA_MAX              0xFF
#define JFG_ARCADE_RECT_COUNT             20
#define JFG_ARCADE_FONT_ID                2
#define JFG_ARCADE_SND_NO_TOKEN           0x16E
#define JFG_ARCADE_SND_START_GAME         0x171
#define JFG_ARCADE_DITTY_TOKEN            0x0D
#define JFG_ARCADE_DL_SETPRIMCOLOR        0xFA000000U
#define JFG_ARCADE_DL_SETENVCOLOR         0xFB000000U
#define JFG_ARCADE_DL_DISPLAYLIST         0x06000000U
#define JFG_ARCADE_DL_FILLRECT            0xF6000000U
#define JFG_ARCADE_TABLE_TIMER_MASK       0x200
#define JFG_ARCADE_PROMPT_BLINK_MASK      0x20
#define JFG_RACE_PICKUP_FRAMES_PER_SEC    0x3C
#define JFG_RACE_PICKUP_ALPHA_ACTIVE      0xFF
#define JFG_RACE_PICKUP_ALPHA_INIT        0x1FF

/* FlopsyDog AI constants. */
#define JFG_FLOPSY_ENEMY_OBJ_TYPE         5
#define JFG_FLOPSY_FOOD_SEARCH_RADIUS     0x7D0
#define JFG_FLOPSY_RETURN_DIST_SQ         600.0f
#define JFG_FLOPSY_CLOSE_DIST_SQ          2000.0f
#define JFG_FLOPSY_FACER_TURN_DELTA       0x7724
#define JFG_FLOPSY_PROBE_STEPS            6
#define JFG_FLOPSY_PROBE_CENTER_STEP      3
#define JFG_FLOPSY_PROBE_ANGLE_SHIFT      12
#define JFG_FLOPSY_ACTION_COUNT           40
#define JFG_FLOPSY_PRIORITY_COUNT         18

typedef enum JfgFlopsyStateId {
    JFG_FLOPSY_STATE_IDLE          = 0,
    JFG_FLOPSY_STATE_WANDER        = 1,
    JFG_FLOPSY_STATE_RETURN_REGION = 2,
    JFG_FLOPSY_STATE_SCRATCH_PREP  = 3,
    JFG_FLOPSY_STATE_SCRATCH       = 4,
    JFG_FLOPSY_STATE_SPOT_REACT    = 5,
    JFG_FLOPSY_STATE_CHASE_PLAYER  = 6,
    JFG_FLOPSY_STATE_APPROACH_FOOD = 7,
    JFG_FLOPSY_STATE_EAT_FOOD      = 8,
    JFG_FLOPSY_STATE_FLEE_ENEMY    = 9,
    JFG_FLOPSY_STATE_LISTEN        = 10,
    JFG_FLOPSY_STATE_BARK          = 11,
    JFG_FLOPSY_STATE_CARRIED       = 12,
    JFG_FLOPSY_STATE_FACER_HOLD    = 17
} JfgFlopsyStateId;

/* Multiplayer scoreboard/character slot (160-byte stride starting at &multiPlayer). */
typedef struct JfgRacePlayerSlot {
    u8 reserved_00[0x12];       /* 0x00..0x11 */
    u8 character_type;          /* 0x12 */
    u8 reserved_13[0x08];       /* 0x13..0x1A */
    u8 char_bits_1B;            /* 0x1B (low 5 bits = character selection) */
    u8 reserved_1C[0x84];       /* 0x1C..0x9F */
} JfgRacePlayerSlot;

STATIC_ASSERT(sizeof(JfgRacePlayerSlot) == 0xA0, "JfgRacePlayerSlot must be 160 bytes");
STATIC_ASSERT(offsetof(JfgRacePlayerSlot, character_type) == 0x12, "JfgRacePlayerSlot.character_type offset mismatch");
STATIC_ASSERT(offsetof(JfgRacePlayerSlot, char_bits_1B) == 0x1B, "JfgRacePlayerSlot.char_bits_1B offset mismatch");

/* 52-byte hovercraft collision sphere record. */
typedef struct JfgSprintColSphere {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f offset;               /* 0x0C..0x17 */
    u8 reserved_18[0x0C];       /* 0x18..0x23 */
    f32 radius;                 /* 0x24 */
    u8 reserved_28[0x0C];       /* 0x28..0x33 */
} JfgSprintColSphere;

STATIC_ASSERT(sizeof(JfgSprintColSphere) == 0x34, "JfgSprintColSphere must be 52 bytes");
STATIC_ASSERT(offsetof(JfgSprintColSphere, offset) == 0x0C, "JfgSprintColSphere.offset offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintColSphere, radius) == 0x24, "JfgSprintColSphere.radius offset mismatch");

/* Hovercraft mesh header referencing collision spheres. */
typedef struct JfgSprintMesh {
    u8 reserved_00[0x32];       /* 0x00..0x31 */
    s16 sphere_count;           /* 0x32 */
    u8 reserved_34[0x0C];       /* 0x34..0x3F */
    JfgSprintColSphere *spheres; /* 0x40 */
} JfgSprintMesh;

STATIC_ASSERT(offsetof(JfgSprintMesh, sphere_count) == 0x32, "JfgSprintMesh.sphere_count offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintMesh, spheres) == 0x40, "JfgSprintMesh.spheres offset mismatch");

/* Hovercraft per-ship runtime state at obj->state (0x68). */
typedef struct Wave5ModsSmallJfgSprintShipState {
    s8 player_idx;              /* 0x00 */
    u8 reserved_01[0x353];      /* 0x01..0x353 */
    f32 pos_x;                  /* 0x354 */
    u32 reserved_358;           /* 0x358 */
    f32 pos_z;                  /* 0x35C */
} Wave5ModsSmallJfgSprintShipState;

STATIC_ASSERT(offsetof(Wave5ModsSmallJfgSprintShipState, pos_x) == 0x354, "JfgSprintShipState.pos_x offset mismatch");
STATIC_ASSERT(offsetof(Wave5ModsSmallJfgSprintShipState, pos_z) == 0x35C, "JfgSprintShipState.pos_z offset mismatch");

/* Hovercraft object prefix accessed by sprintShipCollision. */
typedef struct JfgSprintShipObj {
    u8 reserved_00[0x4C];       /* 0x00..0x4B */
    JfgSprintMesh *mesh;        /* 0x4C */
    u8 reserved_50[0x18];       /* 0x50..0x67 */
    Wave5ModsSmallJfgSprintShipState *state;  /* 0x68 */
} JfgSprintShipObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSprintShipObj, mesh) == 0x4C, "JfgSprintShipObj.mesh offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintShipObj, state) == 0x68, "JfgSprintShipObj.state offset mismatch");
#endif

/* 18-byte setup descriptor passed to objSetupObject in duckshootInit. */
typedef struct JfgDuckshootTargetSetup {
    s16 obj_type;               /* 0x00 */
    s8 flags_02;                /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 rot_x;                  /* 0x0A */
    s16 rot_y;                  /* 0x0C */
    s16 rot_z;                  /* 0x0E */
    s8 slot_idx;                /* 0x10 */
    s8 reserved_11;             /* 0x11 */
} JfgDuckshootTargetSetup;

STATIC_ASSERT(sizeof(JfgDuckshootTargetSetup) == 0x12, "JfgDuckshootTargetSetup must be 18 bytes");
STATIC_ASSERT(offsetof(JfgDuckshootTargetSetup, flags_02) == 0x02, "JfgDuckshootTargetSetup.flags_02 offset mismatch");
STATIC_ASSERT(offsetof(JfgDuckshootTargetSetup, slot_idx) == 0x10, "JfgDuckshootTargetSetup.slot_idx offset mismatch");

/* Arcade cabinet level-placement setup block. */
typedef struct JfgArcadeSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u8 radius;                  /* 0x0A */
    s8 min_y_off;               /* 0x0B */
    s8 max_y_off;               /* 0x0C */
    u8 param_0D;                /* 0x0D */
    s8 param_0E;                /* 0x0E */
    s8 param_0F;                /* 0x0F */
    s8 cam_off_x;               /* 0x10 */
    s8 cam_off_y;               /* 0x11 */
    s8 cam_off_z;               /* 0x12 */
    u8 reserved_13;             /* 0x13 */
    s16 target_level;           /* 0x14 */
    u8 rot_x_hi;                /* 0x16 */
    u8 return_setup;            /* 0x17 */
} JfgArcadeSetup;

STATIC_ASSERT(offsetof(JfgArcadeSetup, radius) == 0x0A, "JfgArcadeSetup.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadeSetup, target_level) == 0x14, "JfgArcadeSetup.target_level offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadeSetup, rot_x_hi) == 0x16, "JfgArcadeSetup.rot_x_hi offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadeSetup, return_setup) == 0x17, "JfgArcadeSetup.return_setup offset mismatch");

/* Save-character token count slice returned by mainGetGameCharacter. */
typedef struct JfgArcadeSaveChar {
    u8 reserved_00[0x12];       /* 0x00..0x11 */
    s16 tokens;                 /* 0x12 */
} JfgArcadeSaveChar;

STATIC_ASSERT(offsetof(JfgArcadeSaveChar, tokens) == 0x12, "JfgArcadeSaveChar.tokens offset mismatch");

/* Player mesh flags slice checked by arcadeControl. */
typedef struct JfgArcadePlayerMesh {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 flags_06;               /* 0x06 */
} JfgArcadePlayerMesh;

STATIC_ASSERT(offsetof(JfgArcadePlayerMesh, flags_06) == 0x06, "JfgArcadePlayerMesh.flags_06 offset mismatch");

/* Player state slice checked/updated by arcadeControl. */
typedef struct JfgArcadePlayerState {
    s8 player_idx;              /* 0x00 */
    s8 character_id;            /* 0x01 */
    u8 reserved_02[0x196];      /* 0x02..0x197 */
    s8 arcade_mode;             /* 0x198 */
    u8 reserved_199[0x3CF];     /* 0x199..0x567 */
    u8 busy_flag_568;           /* 0x568 */
    u8 reserved_569[0x5F];      /* 0x569..0x5C7 */
    s16 pause_timer_5C8;        /* 0x5C8 */
} JfgArcadePlayerState;

STATIC_ASSERT(offsetof(JfgArcadePlayerState, arcade_mode) == 0x198, "JfgArcadePlayerState.arcade_mode offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadePlayerState, busy_flag_568) == 0x568, "JfgArcadePlayerState.busy_flag_568 offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadePlayerState, pause_timer_5C8) == 0x5C8, "JfgArcadePlayerState.pause_timer_5C8 offset mismatch");

/* Player object slice used by arcadeControl. */
typedef struct JfgArcadePlayerObj {
    s16 rot_x;                  /* 0x00 */
    u8 reserved_02[0x0A];       /* 0x02..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x34];       /* 0x18..0x4B */
    JfgArcadePlayerMesh *mesh;  /* 0x4C */
    u8 reserved_50[0x18];       /* 0x50..0x67 */
    JfgArcadePlayerState *state; /* 0x68 */
} JfgArcadePlayerObj;

STATIC_ASSERT(offsetof(JfgArcadePlayerObj, pos) == 0x0C, "JfgArcadePlayerObj.pos offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgArcadePlayerObj, mesh) == 0x4C, "JfgArcadePlayerObj.mesh offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadePlayerObj, state) == 0x68, "JfgArcadePlayerObj.state offset mismatch");
#endif

/* Arcade cabinet runtime state at obj->state (0x68). */
typedef struct JfgArcadeState {
    f32 activate_range_sq;      /* 0x00 */
    f32 min_y;                  /* 0x04 */
    f32 max_y;                  /* 0x08 */
    f32 range_x_0C;               /* 0x0C */
    f32 range_z_10;               /* 0x10 */
    s32 speed_q8_14;               /* 0x14 */
    Vec3f cam_pos;              /* 0x18..0x23 */
    s16 target_level;           /* 0x24 */
    s16 timer;                  /* 0x26 */
    u8 token_inserted;          /* 0x28 */
    u8 return_setup;            /* 0x29 */
    u8 screen_fade;             /* 0x2A */
    u8 launching;               /* 0x2B */
    JfgArcadePlayerObj *active_player; /* 0x2C */
} JfgArcadeState;

STATIC_ASSERT(offsetof(JfgArcadeState, cam_pos) == 0x18, "JfgArcadeState.cam_pos offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadeState, target_level) == 0x24, "JfgArcadeState.target_level offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadeState, token_inserted) == 0x28, "JfgArcadeState.token_inserted offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadeState, screen_fade) == 0x2A, "JfgArcadeState.screen_fade offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgArcadeState, active_player) == 0x2C, "JfgArcadeState.active_player offset mismatch");
#endif

/* Arcade cabinet object definition slice holding sprite table at +0xAC. */
typedef struct JfgArcadeObjDef {
    u8 reserved_00[0xAC];       /* 0x00..0xAB */
    s32 *sprite_table;          /* 0xAC */
} JfgArcadeObjDef;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgArcadeObjDef, sprite_table) == 0xAC, "JfgArcadeObjDef.sprite_table offset mismatch");
#endif

/* Arcade cabinet object prefix. */
typedef struct JfgArcadeCabinetObj {
    s16 rot_x;                  /* 0x00 */
    u8 reserved_02[0x0A];       /* 0x02..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x28];       /* 0x18..0x3F */
    JfgArcadeObjDef *def;       /* 0x40 */
    u8 reserved_44[0x24];       /* 0x44..0x67 */
    JfgArcadeState *state;      /* 0x68 */
} JfgArcadeCabinetObj;

STATIC_ASSERT(offsetof(JfgArcadeCabinetObj, pos) == 0x0C, "JfgArcadeCabinetObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadeCabinetObj, def) == 0x40, "JfgArcadeCabinetObj.def offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgArcadeCabinetObj, state) == 0x68, "JfgArcadeCabinetObj.state offset mismatch");
#endif

/* 12-byte 2D rectangle descriptor passed to frontDrawRectangles. */
typedef struct JfgArcadeRect {
    s16 x0;                     /* 0x00 */
    s16 y0;                     /* 0x02 */
    s16 x1;                     /* 0x04 */
    s16 y1;                     /* 0x06 */
    u32 color;                  /* 0x08 */
} JfgArcadeRect;

STATIC_ASSERT(sizeof(JfgArcadeRect) == 0x0C, "JfgArcadeRect must be 12 bytes");
STATIC_ASSERT(offsetof(JfgArcadeRect, color) == 0x08, "JfgArcadeRect.color offset mismatch");

/* 44-byte 2D sprite transform block passed to camDo2DSprite. */
typedef struct JfgArcadeSpriteObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x10];       /* 0x18..0x27 */
    f32 sprite_param;           /* 0x28 */
} JfgArcadeSpriteObj;

STATIC_ASSERT(offsetof(JfgArcadeSpriteObj, scale) == 0x08, "JfgArcadeSpriteObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadeSpriteObj, pos) == 0x0C, "JfgArcadeSpriteObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgArcadeSpriteObj, sprite_param) == 0x28, "JfgArcadeSpriteObj.sprite_param offset mismatch");

/* Race pickup setup and object state slices. */
typedef struct JfgRacePickupSetup {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    s16 respawn_seconds;        /* 0x0A */
} JfgRacePickupSetup;

STATIC_ASSERT(offsetof(JfgRacePickupSetup, respawn_seconds) == 0x0A, "JfgRacePickupSetup.respawn_seconds offset mismatch");

typedef struct JfgRacePickupObj {
    u8 reserved_00[0x88];       /* 0x00..0x87 */
    s32 respawn_timer;          /* 0x88 */
    s32 alpha;                  /* 0x8C */
} JfgRacePickupObj;

STATIC_ASSERT(offsetof(JfgRacePickupObj, respawn_timer) == 0x88, "JfgRacePickupObj.respawn_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgRacePickupObj, alpha) == 0x8C, "JfgRacePickupObj.alpha offset mismatch");

/* FlopsyDog mesh, owner, state, and object structures. */
typedef struct JfgFlopsyMesh {
    u8 reserved_00[0x24];       /* 0x00..0x23 */
    f32 radius;                 /* 0x24 */
} JfgFlopsyMesh;

STATIC_ASSERT(offsetof(JfgFlopsyMesh, radius) == 0x24, "JfgFlopsyMesh.radius offset mismatch");

typedef struct JfgFlopsyOwnerState {
    u8 reserved_00[0x7A];       /* 0x00..0x79 */
    s8 region_idx;              /* 0x7A */
} JfgFlopsyOwnerState;

STATIC_ASSERT(offsetof(JfgFlopsyOwnerState, region_idx) == 0x7A, "JfgFlopsyOwnerState.region_idx offset mismatch");

typedef struct JfgFlopsyOwnerObj {
    u8 reserved_00[0x68];       /* 0x00..0x67 */
    JfgFlopsyOwnerState *state; /* 0x68 */
} JfgFlopsyOwnerObj;

STATIC_ASSERT(offsetof(JfgFlopsyOwnerObj, state) == 0x68, "JfgFlopsyOwnerObj.state offset mismatch");

struct JfgFlopsyObj;

typedef struct JfgFlopsyState {
    u8 flags_00;                /* 0x00 */
    u8 reserved_01[0x05];       /* 0x01..0x05 */
    u8 flags_06;                /* 0x06 */
    u8 reserved_07[0x09];       /* 0x07..0x0F */
    s16 turn_offset;            /* 0x10 */
    u8 reserved_12[0x08];       /* 0x12..0x19 */
    u8 carried_flag;            /* 0x1A */
    u8 reserved_1B[0x05];       /* 0x1B..0x1F */
    f32 anim_speed;             /* 0x20 */
    JfgFlopsyOwnerObj *owner_obj; /* 0x24 */
    u8 reserved_28[0x10];       /* 0x28..0x37 */
    f32 target_x;               /* 0x38 */
    f32 reserved_3C;            /* 0x3C */
    f32 target_z;               /* 0x40 */
    u8 reserved_44[0x0C];       /* 0x44..0x4F */
    u8 timer_50;                /* 0x50 */
    u8 turn_dir;                /* 0x51 */
    u8 wander_dist;             /* 0x52 */
    s8 wander_angle_step;       /* 0x53 */
    u8 reserved_54[0x10];       /* 0x54..0x63 */
    struct JfgFlopsyObj *target_food; /* 0x64 */
} JfgFlopsyState;

STATIC_ASSERT(offsetof(JfgFlopsyState, flags_06) == 0x06, "JfgFlopsyState.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgFlopsyState, turn_offset) == 0x10, "JfgFlopsyState.turn_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgFlopsyState, carried_flag) == 0x1A, "JfgFlopsyState.carried_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgFlopsyState, anim_speed) == 0x20, "JfgFlopsyState.anim_speed offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFlopsyState, owner_obj) == 0x24, "JfgFlopsyState.owner_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgFlopsyState, target_x) == 0x38, "JfgFlopsyState.target_x offset mismatch");
STATIC_ASSERT(offsetof(JfgFlopsyState, target_z) == 0x40, "JfgFlopsyState.target_z offset mismatch");
STATIC_ASSERT(offsetof(JfgFlopsyState, timer_50) == 0x50, "JfgFlopsyState.timer_50 offset mismatch");
STATIC_ASSERT(offsetof(JfgFlopsyState, target_food) == 0x64, "JfgFlopsyState.target_food offset mismatch");
#endif

typedef struct JfgFlopsyObj {
    s16 rot_x;                  /* 0x00 */
    u8 reserved_02[0x0A];       /* 0x02..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x04];       /* 0x18..0x1B */
    f32 vel_x;                  /* 0x1C */
    f32 reserved_20;            /* 0x20 */
    f32 vel_z;                  /* 0x24 */
    u8 reserved_28[0x20];       /* 0x28..0x47 */
    s16 obj_type;               /* 0x48 */
    s16 model_id;               /* 0x4A */
    JfgFlopsyMesh *mesh;        /* 0x4C */
    u8 reserved_50[0x18];       /* 0x50..0x67 */
    JfgFlopsyState *state;      /* 0x68 */
} JfgFlopsyObj;

STATIC_ASSERT(offsetof(JfgFlopsyObj, pos) == 0x0C, "JfgFlopsyObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgFlopsyObj, vel_x) == 0x1C, "JfgFlopsyObj.vel_x offset mismatch");
STATIC_ASSERT(offsetof(JfgFlopsyObj, vel_z) == 0x24, "JfgFlopsyObj.vel_z offset mismatch");
STATIC_ASSERT(offsetof(JfgFlopsyObj, obj_type) == 0x48, "JfgFlopsyObj.obj_type offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgFlopsyObj, mesh) == 0x4C, "JfgFlopsyObj.mesh offset mismatch");
STATIC_ASSERT(offsetof(JfgFlopsyObj, state) == 0x68, "JfgFlopsyObj.state offset mismatch");
#endif

/* Zero-cast ABI adapters and overlay global accessors. */
static inline JfgRacePlayerSlot *jfgRacePlayers(void) {
    return (JfgRacePlayerSlot *)(void *)&multiPlayer;
}

static inline s16 *jfgRaceScores(void) {
    return (s16 *)(void *)&gameoverFade;
}

static inline u32 *jfgRaceTimeTableU32(s32 race_id) {
    switch (race_id) {
        case 0:
            return (u32 *)(void *)&globalflags;
        case 1:
            return (u32 *)(void *)&gMainExtData_182;
        case 2:
            return (u32 *)(void *)&gMainExtData_183;
        case 3:
            return (u32 *)(void *)&gMainExtData_184;
        default:
            return (u32 *)(void *)&gMainExtData_185;
    }
}

static inline s32 *jfgRaceTimeTableAsS32Ptr(u32 *table) {
    return (s32 *)(void *)table;
}

static inline u32 *jfgArcadeTimeTableU32(s16 level_id) {
    if (level_id == JFG_ARCADE_LEVEL_SPRINT) {
        return (u32 *)(void *)&gMainExtData_182;
    }
    if (level_id == JFG_ARCADE_LEVEL_MIZAR_RACE) {
        return (u32 *)(void *)&gMainExtData_183;
    }
    return (u32 *)(void *)&gMainExtData_185;
}

static inline s16 *jfgDuckshootSetupAsS16(JfgDuckshootTargetSetup *setup) {
    return (s16 *)(void *)setup;
}

static inline OpaquePtr *jfgDuckshootTargets(void) {
    return &gMod069_duckshootinit_bss_1;
}

static inline JfgArcadePlayerObj *jfgArcadeGetPlayer(s32 idx) {
    return (JfgArcadePlayerObj *)(uintptr_t)(u32)objGetPlayerNo(idx);
}

static inline JfgArcadeRect *jfgArcadeRects(void) {
    return (JfgArcadeRect *)(void *)&gMod075_arcadeinit_data_1;
}

static inline s16 *jfgArcadeCountAsS16Ptr(s32 count) {
    return (s16 *)(intptr_t)count;
}

static inline BytePtr *jfgArcadeS32AsBytePtrPtr(s32 addr_word) {
    return (BytePtr *)(uintptr_t)(u32)addr_word;
}

static inline s32 *jfgArcadeS32AsS32Ptr(s32 addr_word) {
    return (s32 *)(uintptr_t)(u32)addr_word;
}

static inline const char *jfgArcadeStr(const s32 *sym) {
    return (const char *)(const void *)sym;
}

static inline u32 jfgArcadeGfxTableAddr(const s32 *sym) {
    return (u32)(uintptr_t)(const void *)sym;
}

static inline void jfgArcadeEmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    JfgGfxCommand *cmd = (JfgGfxCommand *)(void *)(*dl_cursor);
    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline void jfgArcadePrintXY(BytePtr *dl_cursor, s32 x, s32 y, const char *text, s32 align) {
    /* TODO: binary passes (BytePtr *dl_cursor, s32 x, s32 y, const char *text, s32 align);
     * game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    fontPrintXY((s16)(intptr_t)dl_cursor, x, y, (s32)(intptr_t)text);
}

static inline JfgFlopsyObj *jfgFlopsyObjFromBytes(BytePtr raw) {
    return (JfgFlopsyObj *)(void *)raw;
}

static inline JfgFlopsyObj *jfgFlopsyObjFromWord(s32 raw_word) {
    return (JfgFlopsyObj *)(uintptr_t)(u32)raw_word;
}

static inline BytePtr *jfgFlopsyObjAsBytePtrPtr(OpaquePtr obj_raw) {
    return (BytePtr *)obj_raw;
}

static inline f32 jfgFlopsySinf(s16 angle) {
    return Sinf((u32)(s32)angle);
}

static inline s32 jfgFlopsyPointInRegion(f32 x, f32 z, s8 region_idx) {
    /* TODO: binary passes (f32 x, f32 z, s8 region_idx) in ($f12, $f14, $a2);
     * game_api.h types IsPointInRegionIdx(s32). */
    (void)x;
    (void)z;
    return IsPointInRegionIdx((s32)region_idx);
}

/*
 * TODO: mod_146_flopsydogfoodgone .data tables at 0x8110A738 (40-byte action->priority map)
 * and 0x8110A6F0 (18-entry u32 state bitmask table) are un-named in symbol_addrs.txt and
 * jfg_overlay_globals.h; expose their exact read-only overlay ROM contents safely here.
 */
static inline const u8 *jfgFlopsyActionPriorityIdxTable(void) {
    static const u8 kActionPriorityIdx[JFG_FLOPSY_ACTION_COUNT] = {
        0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0DU,
        0x00U, 0x00U, 0x00U, 0x0EU, 0x0FU, 0x00U, 0x00U, 0x10U,
        0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,
        0x00U, 0x11U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,
        0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U
    };
    return kActionPriorityIdx;
}

static inline const u32 *jfgFlopsyPriorityMaskTable(void) {
    static const u32 kPriorityMasks[JFG_FLOPSY_PRIORITY_COUNT] = {
        0x00001001U, 0x00001FFFU, 0x00001BE3U, 0x00001003U,
        0x00001009U, 0x00001003U, 0x00001021U, 0x0000107BU,
        0x00001081U, 0x000011FBU, 0x00001003U, 0x00001401U,
        0x00001401U, 0x00011BFFU, 0x00033FFFU, 0x00037FFFU,
        0x00001BE7U, 0x00013FFFU
    };
    return kPriorityMasks;
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B15_H */
