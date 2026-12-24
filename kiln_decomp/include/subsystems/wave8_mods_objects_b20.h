#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B20_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B20_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/objects/mod_objects_3_helpers.c (batch wave8_mods_objects_b20).
 */

/* Player movement / weapon / animation state constants. */
#define JFG_GIRL_MOVE_STATE_IDLE        0U
#define JFG_GIRL_MOVE_STATE_HOVER       3U
#define JFG_GIRL_MOVE_STATE_SWIM        5U
#define JFG_GIRL_MOVE_STATE_FLY         0x0AU
#define JFG_GIRL_MOVE_STATE_JETPACK     0x0BU
#define JFG_GIRL_MOVE_STATE_AIM_BIT     0x20U

#define JFG_GIRL_ANIM_BLOCK_FIRE        8
#define JFG_GIRL_ANIM_BURST_A           0x16
#define JFG_GIRL_ANIM_BURST_B           0x31
#define JFG_GIRL_ANIM_ALT_A             0x0E
#define JFG_GIRL_ANIM_ALT_B             0x22

/* Texture animation constants. */
#define JFG_GIRL_TEX_LIMIT_MIN          0x101
#define JFG_GIRL_TEX_BLINK_BIT          0x20000
#define JFG_GIRL_BLINK_MODE_CLOSED      3U

/* Water splash / droplet constants. */
#define JFG_GIRL_SPLASH_SURFACE_OFFSET  1.0f
#define JFG_GIRL_SPLASH_TIMER_INIT      0x14
#define JFG_GIRL_SPLASH_TIMER_SFX_THRES 0x0F
#define JFG_GIRL_SPLASH_PART_FLAG       0x100
#define JFG_GIRL_SPLASH_VOL_SCALE       15.0f
#define JFG_GIRL_SPLASH_VOL_CAP         0x80
#define JFG_GIRL_SPLASH_VOL_MAX         0x7F
#define JFG_GIRL_SPLASH_MIN_VEL_Y       (-5.0f)
#define JFG_GIRL_SPLASH_INTENSITY_MAX   10.0f
#define JFG_GIRL_SPLASH_RIPPLE_FLAGS    0x40
#define JFG_GIRL_SPLASH_OBJ_TYPE        0xC0
#define JFG_GIRL_SPLASH_OBJ_SIZE_FLAGS  0x10
#define JFG_GIRL_SPLASH_OBJ_PARAM_0A    0x100

#define JFG_GIRL_WADE_MIN_SPEED         (-1.0f)
#define JFG_GIRL_WADE_STEP_FWD_OFF      16.0f
#define JFG_GIRL_WADE_STEP_SIDE_OFF     4.0f
#define JFG_GIRL_WADE_DROPLET_VEL_SCALE 0.25f

#define JFG_GIRL_SFX_WATER_ENTER        0xF7U
#define JFG_GIRL_SFX_WATER_SPLASH       0xF8U
#define JFG_GIRL_SFX_SPLASH_PRIO        4U
#define JFG_GIRL_SND_DIVE               0x0D
#define JFG_GIRL_SPEAK_SPLASH           0x0BU
#define JFG_GIRL_SPEAK_HURT             3U

/* Hitbox damage, rumble, and screen flash constants. */
#define JFG_GIRL_PART_HIT_BIT           0x40U
#define JFG_GIRL_RUMBLE_TIMER_INIT      0x0F
#define JFG_GIRL_RUMBLE_HI_SHIFT        5
#define JFG_GIRL_RUMBLE_MID_SHIFT       4
#define JFG_GIRL_RUMBLE_LO_SHIFT        3
#define JFG_GIRL_RUMBLE_HI_TAG          8
#define JFG_GIRL_RUMBLE_HI_DUR          0x14
#define JFG_GIRL_RUMBLE_LO_TAG          6
#define JFG_GIRL_RUMBLE_LO_DUR          0x3C

#define JFG_GIRL_HP_ALIVE_MIN           0x100
#define JFG_GIRL_DMG_HEAVY_200          0x200
#define JFG_GIRL_DMG_STATE_LIGHT        0x80U
#define JFG_GIRL_DMG_STATE_HEAVY        0xC0U
#define JFG_GIRL_DMG_FLASH_TIMER        0x3CU
#define JFG_GIRL_DMG_FLASH_MASK         0x3FU
#define JFG_GIRL_HURT_FLASH_FRAMES      8
#define JFG_GIRL_DAMAGE_FLASH_RGBA      ((s32)0xFF0000FFU)

/* Model texture descriptor referenced by model_data->tex_entries[idx].tex. */
typedef struct JfgGirlTexDesc {
    u8 reserved_00[0x12];       /* 0x00..0x11 */
    u16 anim_limit;             /* 0x12 */
    u16 anim_speed;             /* 0x14 */
    s16 frame_stride;           /* 0x16 */
} JfgGirlTexDesc;

STATIC_ASSERT(offsetof(JfgGirlTexDesc, anim_limit) == 0x12, "JfgGirlTexDesc.anim_limit mismatch");
STATIC_ASSERT(offsetof(JfgGirlTexDesc, anim_speed) == 0x14, "JfgGirlTexDesc.anim_speed mismatch");
STATIC_ASSERT(offsetof(JfgGirlTexDesc, frame_stride) == 0x16, "JfgGirlTexDesc.frame_stride mismatch");

/* 8-byte texture table entry in model_data->tex_entries (+0x18). */
typedef struct JfgGirlTexEntry {
    JfgGirlTexDesc *tex;        /* 0x00 */
    u32 reserved_04;            /* 0x04 */
} JfgGirlTexEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgGirlTexEntry) == 8, "JfgGirlTexEntry must be 8 bytes");
#endif

/* Model definition header passed to girlcontrol_step_1. */
typedef struct JfgGirlModelData {
    u8 reserved_00[0x18];       /* 0x00..0x17 */
    JfgGirlTexEntry *tex_entries; /* 0x18 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_1C[0x10];       /* 0x1C..0x2B */
#else
    u8 reserved_1C[0x0C];
#endif
    u8 tex_anim_count;          /* 0x2C */
} JfgGirlModelData;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGirlModelData, tex_entries) == 0x18, "JfgGirlModelData.tex_entries mismatch");
STATIC_ASSERT(offsetof(JfgGirlModelData, tex_anim_count) == 0x2C, "JfgGirlModelData.tex_anim_count mismatch");
#endif

/* 8-byte runtime texture animation slot in model_inst->tex_slots (+0x74). */
typedef struct JfgGirlTexAnimSlot {
    s16 frame_a;                /* 0x00 */
    s16 frame_b;                /* 0x02 */
    s32 flags_and_tex_idx;      /* 0x04 */
} JfgGirlTexAnimSlot;

STATIC_ASSERT(sizeof(JfgGirlTexAnimSlot) == 8, "JfgGirlTexAnimSlot must be 8 bytes");
STATIC_ASSERT(offsetof(JfgGirlTexAnimSlot, frame_b) == 0x02, "JfgGirlTexAnimSlot.frame_b mismatch");
STATIC_ASSERT(offsetof(JfgGirlTexAnimSlot, flags_and_tex_idx) == 0x04, "JfgGirlTexAnimSlot.flags_and_tex_idx mismatch");

/* Model instance slice referenced by player_obj->model_insts[lod]. */
typedef struct JfgGirlModelInst {
    u8 reserved_00[0x0B];       /* 0x00..0x0A */
    s8 active_buf_idx;          /* 0x0B */
    u8 reserved_0C[0x52];       /* 0x0C..0x5D */
    s16 anim_state_5e;          /* 0x5E */
    u8 reserved_60[0x08];       /* 0x60..0x67 */
    Vec3f *joint_positions;     /* 0x68 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_6C[0x08];       /* 0x6C..0x73 */
#else
    u8 reserved_6C[0x04];
#endif
    JfgGirlTexAnimSlot *tex_slots; /* 0x74 */
    s16 *tex_frame_ptrs[2];     /* 0x78 */
} JfgGirlModelInst;

STATIC_ASSERT(offsetof(JfgGirlModelInst, active_buf_idx) == 0x0B, "JfgGirlModelInst.active_buf_idx mismatch");
STATIC_ASSERT(offsetof(JfgGirlModelInst, anim_state_5e) == 0x5E, "JfgGirlModelInst.anim_state_5e mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGirlModelInst, joint_positions) == 0x68, "JfgGirlModelInst.joint_positions mismatch");
STATIC_ASSERT(offsetof(JfgGirlModelInst, tex_slots) == 0x74, "JfgGirlModelInst.tex_slots mismatch");
STATIC_ASSERT(offsetof(JfgGirlModelInst, tex_frame_ptrs) == 0x78, "JfgGirlModelInst.tex_frame_ptrs mismatch");
#endif

/* 52-byte hitbox sub-part entry in hitbox->parts (+0x40). */
typedef struct JfgGirlHitPart {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u16 hit_flags_0a;           /* 0x0A */
    u8 reserved_0C[0x28];       /* 0x0C..0x33 */
} JfgGirlHitPart;

STATIC_ASSERT(sizeof(JfgGirlHitPart) == 0x34, "JfgGirlHitPart must be 52 bytes");
STATIC_ASSERT(offsetof(JfgGirlHitPart, hit_flags_0a) == 0x0A, "JfgGirlHitPart.hit_flags_0a mismatch");

/* Player hitbox block pointed to by player_obj->hitbox (+0x4C). */
typedef struct JfgGirlHitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 hp;                     /* 0x06 */
    u8 reserved_08[0x2A];       /* 0x08..0x31 */
    s16 part_count;             /* 0x32 */
    u8 reserved_34[0x0C];       /* 0x34..0x3F */
    JfgGirlHitPart *parts;      /* 0x40 */
} JfgGirlHitbox;

STATIC_ASSERT(offsetof(JfgGirlHitbox, hp) == 0x06, "JfgGirlHitbox.hp mismatch");
STATIC_ASSERT(offsetof(JfgGirlHitbox, part_count) == 0x32, "JfgGirlHitbox.part_count mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgGirlHitbox, parts) == 0x40, "JfgGirlHitbox.parts mismatch");
#endif

/* Player actor object instance passed as arg0 to girlCanFire and girlcontrol_step_*. */
typedef struct Wave8ModsObjectsJfgGirlActorObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x10];       /* 0x18..0x27 */
    f32 anim_time;              /* 0x28 */
    u8 reserved_2C[0x0E];       /* 0x2C..0x39 */
    s8 lod_idx;                 /* 0x3A */
    s8 anim_id;                 /* 0x3B */
    OpaquePtr parent_def;       /* 0x3C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_40[0x0C];       /* 0x40..0x4B */
#else
    u8 reserved_40[0x08];
#endif
    JfgGirlHitbox *hitbox;      /* 0x4C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_50[0x1C];       /* 0x50..0x6B */
#else
    u8 reserved_50[0x18];
#endif
    JfgGirlModelInst **model_insts; /* 0x6C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_70[0x14];       /* 0x70..0x83 */
#else
    u8 reserved_70[0x0C];
#endif
    s32 runtime_flags;          /* 0x84 */
} Wave8ModsObjectsJfgGirlActorObj;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlActorObj, pos) == 0x0C, "JfgGirlActorObj.pos mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlActorObj, anim_time) == 0x28, "JfgGirlActorObj.anim_time mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlActorObj, lod_idx) == 0x3A, "JfgGirlActorObj.lod_idx mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlActorObj, anim_id) == 0x3B, "JfgGirlActorObj.anim_id mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlActorObj, parent_def) == 0x3C, "JfgGirlActorObj.parent_def mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlActorObj, hitbox) == 0x4C, "JfgGirlActorObj.hitbox mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlActorObj, model_insts) == 0x6C, "JfgGirlActorObj.model_insts mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlActorObj, runtime_flags) == 0x84, "JfgGirlActorObj.runtime_flags mismatch");
#endif

/* Player controller state block passed to girlCanFire and girlcontrol_step_*. */
typedef struct Wave8ModsObjectsJfgGirlPlayerControl {
    s8 player_id;               /* 0x00 */
    u8 reserved_01[0x03];       /* 0x01..0x03 */
    f32 forward_vel;            /* 0x04 */
    u8 reserved_08[0x54];       /* 0x08..0x5B */
    f32 water_level_5c;         /* 0x5C */
    f32 water_depth_60;         /* 0x60 */
    u8 reserved_64[0x10];       /* 0x64..0x73 */
    f32 vel_y_74;               /* 0x74 */
    u8 reserved_78[0x5C];       /* 0x78..0xD3 */
    s32 snd_handle_d4;          /* 0xD4 */
    u8 reserved_D8[0x10];       /* 0xD8..0xE7 */
    s32 snd_handle_e8;          /* 0xE8 */
    s32 snd_handle_ec;          /* 0xEC */
    u8 reserved_F0[0x1D];       /* 0xF0..0x10C */
    u8 invis_or_blink_10d;      /* 0x10D */
    u8 reserved_10E[0x30];      /* 0x10E..0x13D */
    u8 half_turn_active;        /* 0x13E */
    u8 reserved_13F[0x09];      /* 0x13F..0x147 */
    s8 hurt_flash_timer_148;    /* 0x148 */
    u8 reserved_149;            /* 0x149 */
    s8 jet_active_mask;         /* 0x14A */
    u8 reserved_14B[0x45];      /* 0x14B..0x18F */
    u8 damage_flash_190;        /* 0x190 */
    u8 reserved_191[0x0E];      /* 0x191..0x19E */
    u8 blink_flag_19f;          /* 0x19F */
    u8 reserved_1A0[0x1A0];     /* 0x1A0..0x33F */
    s8 rumble_lo_timer_340;     /* 0x340 */
    u8 rumble_lo_shift_341;     /* 0x341 */
    s8 rumble_hi_timer_342;     /* 0x342 */
    u8 rumble_hi_shift_343;     /* 0x343 */
    u8 reserved_344[0x1F9];     /* 0x344..0x53C */
    s8 burst_delay_53d;         /* 0x53D */
    u8 reserved_53E[0x2A];      /* 0x53E..0x567 */
    u8 move_state;              /* 0x568 */
    u8 reserved_569[0x06];      /* 0x569..0x56E */
    s8 hazard_hit_56f;          /* 0x56F */
    u8 reserved_570[0x06];      /* 0x570..0x575 */
    s8 turn_anim_state;         /* 0x576 */
    u8 reserved_577[0x4D];      /* 0x577..0x5C3 */
    f32 prev_head_y_5c4;        /* 0x5C4 */
    s16 invuln_flag_5c8;        /* 0x5C8 */
    s16 splash_timer_5ca;       /* 0x5CA */
} Wave8ModsObjectsJfgGirlPlayerControl;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, forward_vel) == 0x04, "JfgGirlPlayerControl.forward_vel mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, water_level_5c) == 0x5C, "JfgGirlPlayerControl.water_level_5c mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, water_depth_60) == 0x60, "JfgGirlPlayerControl.water_depth_60 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, vel_y_74) == 0x74, "JfgGirlPlayerControl.vel_y_74 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, snd_handle_d4) == 0xD4, "JfgGirlPlayerControl.snd_handle_d4 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, snd_handle_e8) == 0xE8, "JfgGirlPlayerControl.snd_handle_e8 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, snd_handle_ec) == 0xEC, "JfgGirlPlayerControl.snd_handle_ec mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, invis_or_blink_10d) == 0x10D, "JfgGirlPlayerControl.invis_or_blink_10d mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, half_turn_active) == 0x13E, "JfgGirlPlayerControl.half_turn_active mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, hurt_flash_timer_148) == 0x148, "JfgGirlPlayerControl.hurt_flash_timer_148 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, jet_active_mask) == 0x14A, "JfgGirlPlayerControl.jet_active_mask mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, damage_flash_190) == 0x190, "JfgGirlPlayerControl.damage_flash_190 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, blink_flag_19f) == 0x19F, "JfgGirlPlayerControl.blink_flag_19f mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, rumble_lo_timer_340) == 0x340, "JfgGirlPlayerControl.rumble_lo_timer_340 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, rumble_lo_shift_341) == 0x341, "JfgGirlPlayerControl.rumble_lo_shift_341 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, rumble_hi_timer_342) == 0x342, "JfgGirlPlayerControl.rumble_hi_timer_342 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, rumble_hi_shift_343) == 0x343, "JfgGirlPlayerControl.rumble_hi_shift_343 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, burst_delay_53d) == 0x53D, "JfgGirlPlayerControl.burst_delay_53d mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, move_state) == 0x568, "JfgGirlPlayerControl.move_state mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, hazard_hit_56f) == 0x56F, "JfgGirlPlayerControl.hazard_hit_56f mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, turn_anim_state) == 0x576, "JfgGirlPlayerControl.turn_anim_state mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, prev_head_y_5c4) == 0x5C4, "JfgGirlPlayerControl.prev_head_y_5c4 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, invuln_flag_5c8) == 0x5C8, "JfgGirlPlayerControl.invuln_flag_5c8 mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgGirlPlayerControl, splash_timer_5ca) == 0x5CA, "JfgGirlPlayerControl.splash_timer_5ca mismatch");

/* Water dive splash object setup descriptor passed to objSetupObject. */
typedef struct JfgGirlSplashSetup {
    s16 type_id;                /* 0x00 */
    s8 size_flags;              /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 param_0a;               /* 0x0A */
    f32 intensity_0c;           /* 0x0C */
} JfgGirlSplashSetup;

STATIC_ASSERT(sizeof(JfgGirlSplashSetup) == 0x10, "JfgGirlSplashSetup must be 16 bytes");
STATIC_ASSERT(offsetof(JfgGirlSplashSetup, size_flags) == 0x02, "JfgGirlSplashSetup.size_flags mismatch");
STATIC_ASSERT(offsetof(JfgGirlSplashSetup, pos_x) == 0x04, "JfgGirlSplashSetup.pos_x mismatch");
STATIC_ASSERT(offsetof(JfgGirlSplashSetup, param_0a) == 0x0A, "JfgGirlSplashSetup.param_0a mismatch");
STATIC_ASSERT(offsetof(JfgGirlSplashSetup, intensity_0c) == 0x0C, "JfgGirlSplashSetup.intensity_0c mismatch");

/* Zero-cast ABI helpers. */
static inline s32 jfgGirlFloatBits(f32 val) {
    s32 bits = 0;

    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline void jfgGirlPlaySndXYZ(u16 sfx_id, Vec3f pos, u8 priority, s32 *handle_out) {
    /* TODO: game_api.h types amSndPlayXYZ args 1 and 3 as s32 bit patterns instead of f32 x/z. */
    amSndPlayXYZ(sfx_id, jfgGirlFloatBits(pos.x), pos.y, jfgGirlFloatBits(pos.z), priority, handle_out);
}

static inline OpaquePtr jfgGirlTicksToOpaque(s32 ticks) {
    return (OpaquePtr)(intptr_t)ticks;
}

static inline Wave8ModsObjectsJfgGirlActorObj *jfgGirlObjFromSetup(s32 *setup_res) {
    void *raw = setup_res;
    return raw;
}

static inline f32 jfgGirlGetWadeThresholdRight(void) {
    /* TODO: gMod015_girlcontrol_data_18 is followed at +4 bytes by the second f32 footstep threshold. */
    const f32 *thresholds = &gMod015_girlcontrol_data_18;
    return thresholds[1];
}

static inline void jfgGirlPushRumbleWord(s16 val) {
    s16 *cursor = gMod015_girlcontrol_bss_3;
    *cursor = val;
    gMod015_girlcontrol_bss_3 = cursor + 1;
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B20_H */
