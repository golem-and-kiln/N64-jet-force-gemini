#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B08_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B08_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/ai/mod_ai_15_ops.c (batch wave7_mods_ai_b08).
 */

/* Squadron module flags and food list limits. */
#define JFG_SQUADS_FLAG_FOOD_LIST_READY  0x04
#define JFG_FOOD_LIST_MAX_COUNT          0x20

/* Object types inspected by food-list and spider AI. */
#define JFG_AI_OBJ_TYPE_ACTOR            0x18
#define JFG_AI_OBJ_TYPE_CRATE            0x40
#define JFG_AI_OBJ_TYPE_FOOD             0x4D

/* Crate sub-types considered edible by spiders. */
#define JFG_AI_CRATE_SUBTYPE_EDIBLE_A    0U
#define JFG_AI_CRATE_SUBTYPE_EDIBLE_B    2U

/* AntShip AI movement and combat constants. */
#define JFG_ANT_SHIP_ARRIVE_DIST_SQ      0x57E40U
#define JFG_ANT_SHIP_FIRE_DIST_SQ        0x57E400U
#define JFG_ANT_SHIP_HOVER_ALT_HIGH      400.0f
#define JFG_ANT_SHIP_HOVER_ALT_LOW       200.0f
#define JFG_ANT_SHIP_ORBIT_RADIUS        1000.0f
#define JFG_ANT_SHIP_FIRE_COOLDOWN       0x0C
#define JFG_ANT_SHIP_PASS_MIN            7
#define JFG_ANT_SHIP_PASS_MAX            0x0C
#define JFG_ANT_SHIP_ORBIT_JITTER        0x1D4C
#define JFG_ANT_SHIP_ORBIT_BASE_ANGLE    0x8000
#define JFG_ANT_SHIP_ORBIT_TIME_MIN      0x19
#define JFG_ANT_SHIP_ORBIT_TIME_MAX      0x28

/* BlackAnt AI sight constants. */
#define JFG_BLACK_ANT_BEHAVIOR_REGION    0x11U
#define JFG_BLACK_ANT_FOV_UNIT_SCALE     0x5B
#define JFG_BLACK_ANT_SIGHT_SHIFT        12U

/* Spider AI mission, movement, eating, and spit constants. */
#define JFG_SPIDER_MISSION_GROUP         4
#define JFG_SPIDER_MISSION_FIRE          5
#define JFG_SPIDER_MISSION_EAT           0x14
#define JFG_SPIDER_FOOD_SEARCH_RADIUS    0x320
#define JFG_SPIDER_FIRE_CHECK_DIST       400.0f
#define JFG_SPIDER_FIRE_CHECK_ANGLE      ((s16)0x17F0)
#define JFG_SPIDER_FIRE_ANIM_ID          6
#define JFG_SPIDER_FIRE_ANIM_PRIORITY    5
#define JFG_SPIDER_PROBE_STEPS           6
#define JFG_SPIDER_PROBE_CENTER          3
#define JFG_SPIDER_PROBE_ANGLE_SHIFT     12
#define JFG_SPIDER_STOP_DIST_SQ          600.0f
#define JFG_SPIDER_DEST_RETRIES          4
#define JFG_SPIDER_CHASE_JITTER          0x1770
#define JFG_SPIDER_RAND_DIST_MIN         0xC8
#define JFG_SPIDER_RAND_DIST_MAX         0x190
#define JFG_SPIDER_EAT_ANIM_GROUP        3
#define JFG_SPIDER_EAT_ANIM_ID           0x36
#define JFG_SPIDER_EAT_SFX_ID            0x105U
#define JFG_SPIDER_EAT_SFX_PRIORITY      4U
#define JFG_SPIDER_EAT_STATE_APPROACH    1U
#define JFG_SPIDER_EAT_STATE_CHEW        4U
#define JFG_SPIDER_EAT_STATE_FINISH      5U
#define JFG_SPIDER_EAT_STATE_CLEANUP     9U
#define JFG_SPIDER_SPIT_HIT_RADIUS       16.0f
#define JFG_SPIDER_SPIT_HIT_HEIGHT       16.0f
#define JFG_SPIDER_SPIT_HIT_WEIGHT       1.0f
#define JFG_SPIDER_SPIT_HIT_SCALE        0.75f
#define JFG_SPIDER_SPIT_HIT_FLAGS        0x11U

/* State flags bitmasks (stored in byte fields for endian-neutral access). */
#define JFG_SQUADDIE_FLAG02_EDIBLE       0x01U
#define JFG_SQUADDIE_FLAG02_HAS_DEST     0x20U
#define JFG_SQUADDIE_FLAG03_WING_BIT     0x40U
#define JFG_SQUADDIE_FLAG05_SPOTTED      0x01U
#define JFG_SPIT_FLAG7C_COLLIDE_BIT      0x02U

/* Hitbox subset accessed through obj->hitbox (+0x4C). */
typedef struct Wave7ModsAiJfgAiHitbox {
    u8 reserved_00[0x0C];            /* 0x00..0x0B */
    Vec3f pos;                       /* 0x0C..0x17 */
    u8 reserved_18[0x0C];            /* 0x18..0x23 */
    f32 radius_xz;                   /* 0x24 */
} Wave7ModsAiJfgAiHitbox;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiHitbox, pos) == 0x0C, "JfgAiHitbox.pos offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgAiHitbox, radius_xz) == 0x24, "JfgAiHitbox.radius_xz offset mismatch");

/* AntShip orbit/attack sub-block at +0xA8 inside JfgSquaddieState. */
typedef struct JfgAntShipOrbit {
    u16 orbit_timer;                 /* 0x00 */
    u16 pass_count;                  /* 0x02 */
    u16 attack_mode;                 /* 0x04 */
    s16 angle_offset;                /* 0x06 */
} JfgAntShipOrbit;

STATIC_ASSERT(sizeof(JfgAntShipOrbit) == 0x08, "JfgAntShipOrbit must be 8 bytes");
STATIC_ASSERT(offsetof(JfgAntShipOrbit, angle_offset) == 0x06, "JfgAntShipOrbit.angle_offset offset mismatch");

typedef struct JfgAiObject JfgAiObject;

/* Squaddie / AI object state block at obj->state (+0x68). */
typedef struct Wave7ModsAiJfgSquaddieState {
    u8 flags_00;                     /* 0x00 */
    u8 flags_01;                     /* 0x01 */
    u8 flags_02;                     /* 0x02 */
    u8 flags_03;                     /* 0x03 */
    u8 flags_04;                     /* 0x04 */
    u8 flags_05;                     /* 0x05 */
    u8 reserved_06[0x11];            /* 0x06..0x16 */
    u8 crate_subtype;                /* 0x17 */
    u8 reserved_18[0x02];            /* 0x18..0x19 */
    u8 mission_id;                   /* 0x1A */
    u8 eat_state;                    /* 0x1B */
    u8 reserved_1C[0x03];            /* 0x1C..0x1E */
    u8 sight_range;                  /* 0x1F */
    u8 fov_angle;                    /* 0x20 */
    u8 reserved_21[0x03];            /* 0x21..0x23 */
    JfgAiObject *owner_obj;          /* 0x24 */
    JfgAiObject *next_member;        /* 0x28 */
    u16 squad_id;                    /* 0x2C */
    u8 reserved_2E[0x04];            /* 0x2E..0x31 */
    u8 behavior_id;                  /* 0x32 */
    u8 reserved_33[0x05];            /* 0x33..0x37 */
    Vec3f target_pos;                /* 0x38..0x43 */
    u8 reserved_44[0x07];            /* 0x44..0x4A */
    u8 anim_slot;                    /* 0x4B */
    u8 reserved_4C[0x05];            /* 0x4C..0x50 */
    u8 action_timer;                 /* 0x51 */
    u8 reserved_52[0x06];            /* 0x52..0x57 */
    JfgAiObject *member_head;        /* 0x58 */
    u8 reserved_5C[0x08];            /* 0x5C..0x63 */
    JfgAiObject *target_obj;         /* 0x64 */
    Vec3f anchor_pos;                /* 0x68..0x73 */
    u8 reserved_74[0x06];            /* 0x74..0x79 */
    s8 region_idx;                   /* 0x7A */
    u8 reserved_7B[0x2B];            /* 0x7B..0xA5 */
    s16 health;                      /* 0xA6 */
    JfgAntShipOrbit orbit;           /* 0xA8..0xAF */
} Wave7ModsAiJfgSquaddieState;

STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieState, crate_subtype) == 0x17, "JfgSquaddieState.crate_subtype offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieState, mission_id) == 0x1A, "JfgSquaddieState.mission_id offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieState, eat_state) == 0x1B, "JfgSquaddieState.eat_state offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieState, sight_range) == 0x1F, "JfgSquaddieState.sight_range offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieState, fov_angle) == 0x20, "JfgSquaddieState.fov_angle offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieState, owner_obj) == 0x24, "JfgSquaddieState.owner_obj offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieState, next_member) == 0x28, "JfgSquaddieState.next_member offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieState, squad_id) == 0x2C, "JfgSquaddieState.squad_id offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieState, behavior_id) == 0x32, "JfgSquaddieState.behavior_id offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieState, target_pos) == 0x38, "JfgSquaddieState.target_pos offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieState, anim_slot) == 0x4B, "JfgSquaddieState.anim_slot offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieState, action_timer) == 0x51, "JfgSquaddieState.action_timer offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieState, member_head) == 0x58, "JfgSquaddieState.member_head offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieState, target_obj) == 0x64, "JfgSquaddieState.target_obj offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieState, anchor_pos) == 0x68, "JfgSquaddieState.anchor_pos offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieState, region_idx) == 0x7A, "JfgSquaddieState.region_idx offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieState, health) == 0xA6, "JfgSquaddieState.health offset mismatch");
STATIC_ASSERT(offsetof(Wave7ModsAiJfgSquaddieState, orbit) == 0xA8, "JfgSquaddieState.orbit offset mismatch");
#endif

/* Generic AI/squad object layout. */
struct JfgAiObject {
    s16 rot_x;                       /* 0x00 */
    s16 rot_y;                       /* 0x02 */
    u8 reserved_04[0x08];            /* 0x04..0x0B */
    Vec3f pos;                       /* 0x0C..0x17 */
    u8 reserved_18[0x04];            /* 0x18..0x1B */
    Vec3f vel;                       /* 0x1C..0x27 */
    u8 reserved_28[0x20];            /* 0x28..0x47 */
    s16 obj_type;                    /* 0x48 */
    s16 model_id;                    /* 0x4A */
    Wave7ModsAiJfgAiHitbox *hitbox;             /* 0x4C */
    u8 reserved_50[0x04];            /* 0x50..0x53 */
    f32 *blood_color_ptr;            /* 0x54 */
    u8 reserved_58[0x10];            /* 0x58..0x67 */
    Wave7ModsAiJfgSquaddieState *state;         /* 0x68 */
    u8 reserved_6C[0x10];            /* 0x6C..0x7B */
    u8 *flags_7C;                    /* 0x7C */
    u8 reserved_80[0x20];            /* 0x80..0x9F */
    u8 queued_for_removal;           /* 0xA0 */
    u8 reserved_A1[0x03];            /* 0xA1..0xA3 */
};

STATIC_ASSERT(offsetof(JfgAiObject, pos) == 0x0C, "JfgAiObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgAiObject, vel) == 0x1C, "JfgAiObject.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgAiObject, obj_type) == 0x48, "JfgAiObject.obj_type offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAiObject, hitbox) == 0x4C, "JfgAiObject.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgAiObject, blood_color_ptr) == 0x54, "JfgAiObject.blood_color_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgAiObject, state) == 0x68, "JfgAiObject.state offset mismatch");
STATIC_ASSERT(offsetof(JfgAiObject, flags_7C) == 0x7C, "JfgAiObject.flags_7C offset mismatch");
STATIC_ASSERT(offsetof(JfgAiObject, queued_for_removal) == 0xA0, "JfgAiObject.queued_for_removal offset mismatch");
#endif

/* Spider spit projectile setup parameters passed to SpiderSpitInit. */
typedef struct JfgSpiderSpitSetup {
    u8 reserved_00[0x0A];            /* 0x00..0x09 */
    u8 damage_level;                 /* 0x0A */
    u8 duration;                     /* 0x0B */
    s16 pitch_yaw[2];                /* 0x0C..0x0F */
    f32 speed;                       /* 0x10 */
    OpaquePtr owner_obj;             /* 0x14 */
} JfgSpiderSpitSetup;

STATIC_ASSERT(offsetof(JfgSpiderSpitSetup, damage_level) == 0x0A, "JfgSpiderSpitSetup.damage_level offset mismatch");
STATIC_ASSERT(offsetof(JfgSpiderSpitSetup, duration) == 0x0B, "JfgSpiderSpitSetup.duration offset mismatch");
STATIC_ASSERT(offsetof(JfgSpiderSpitSetup, pitch_yaw) == 0x0C, "JfgSpiderSpitSetup.pitch_yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgSpiderSpitSetup, speed) == 0x10, "JfgSpiderSpitSetup.speed offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSpiderSpitSetup, owner_obj) == 0x14, "JfgSpiderSpitSetup.owner_obj offset mismatch");
#endif

/* Spider spit projectile runtime state at spit->state (+0x68). */
typedef struct JfgSpiderSpitState {
    OpaquePtr owner_obj;             /* 0x00 */
    s16 life_timer;                  /* 0x04 */
    u8 damage_level;                 /* 0x06 */
    u8 reserved_07;                  /* 0x07 */
} JfgSpiderSpitState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSpiderSpitState, life_timer) == 0x04, "JfgSpiderSpitState.life_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgSpiderSpitState, damage_level) == 0x06, "JfgSpiderSpitState.damage_level offset mismatch");
#endif

/* Spider spit projectile object layout. */
typedef struct JfgSpiderSpitObj {
    u8 reserved_00[0x1C];            /* 0x00..0x1B */
    Vec3f vel;                       /* 0x1C..0x27 */
    u8 reserved_28[0x40];            /* 0x28..0x67 */
    JfgSpiderSpitState *state;       /* 0x68 */
    u8 reserved_6C[0x10];            /* 0x6C..0x7B */
    u8 *flags_7C;                    /* 0x7C */
} JfgSpiderSpitObj;

STATIC_ASSERT(offsetof(JfgSpiderSpitObj, vel) == 0x1C, "JfgSpiderSpitObj.vel offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSpiderSpitObj, state) == 0x68, "JfgSpiderSpitObj.state offset mismatch");
STATIC_ASSERT(offsetof(JfgSpiderSpitObj, flags_7C) == 0x7C, "JfgSpiderSpitObj.flags_7C offset mismatch");
#endif

/* Zero-cast ABI adapters bridging game_api.h signatures. */

static inline s32 jfgAiF32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline JfgAiObject *jfgAiObjFromBytes(BytePtr raw) {
    return (JfgAiObject *)(void *)raw;
}

static inline JfgAiObject *jfgAiObjFromWord(s32 raw_addr) {
    return (JfgAiObject *)(uintptr_t)(u32)raw_addr;
}

static inline JfgAiObject **jfgAiFoodList(void) {
    return (JfgAiObject **)(void *)&gMod139_squadsisfoodavailable_bss_1;
}

static inline f32 *jfgAiObjAsF32(JfgAiObject *obj) {
    return (f32 *)(void *)obj;
}

static inline s32 jfgAiObjAsS32(JfgAiObject *obj) {
    return (s32)(intptr_t)(void *)obj;
}

static inline BytePtr *jfgAiObjAsBytePtrPtr(OpaquePtr raw) {
    return (BytePtr *)raw;
}

static inline f32 *jfgAiSpitAsF32(JfgSpiderSpitObj *spit) {
    return (f32 *)(void *)spit;
}

static inline s32 jfgAiIsPointInRegionIdx(f32 x, f32 z, s32 region_idx) {
    /* TODO: binary passes (x, z, region_idx) in ($f12, $f14, $a2); game_api.h types IsPointInRegionIdx(s32). */
    (void)x;
    (void)z;
    return IsPointInRegionIdx(region_idx);
}

static inline s32 jfgAiDoesLineCrossRegionIdx(f32 x0, f32 z0, f32 x1, f32 z1, s32 region_idx, u8 flags) {
    /* TODO: binary passes (x0, z0, x1, z1, region_idx, 0, -1, 0xFF); game_api.h types DoesLineCrossRegionIdx(s32, s32, s32, f32, f32, u8). */
    return DoesLineCrossRegionIdx(
        jfgAiF32Bits(x0),
        jfgAiF32Bits(z0),
        jfgAiF32Bits(x1),
        z1,
        (f32)region_idx,
        flags
    );
}

static inline s32 jfgAiPlaySfxXYZ(u16 sfx_id, Vec3f pos, u8 priority, s32 *handle_out) {
    /* TODO: game_api.h types amSndPlayXYZ args 1 and 3 as s32 instead of f32 pos.x / pos.z. */
    return amSndPlayXYZ(sfx_id, jfgAiF32Bits(pos.x), pos.y, jfgAiF32Bits(pos.z), priority, handle_out);
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B08_H */
