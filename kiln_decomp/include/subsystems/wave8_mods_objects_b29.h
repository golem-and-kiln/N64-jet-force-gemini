#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B29_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B29_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/objects/mod_objects_6.c (batch wave8_mods_objects_b29).
 */

/* Lupus movement / form / animation state constants. */
#define JFG_DOG_MOVE_STATE_IDLE         0U
#define JFG_DOG_MOVE_STATE_HOVER        3U
#define JFG_DOG_MOVE_STATE_FORM6_FIRE   4U
#define JFG_DOG_MOVE_STATE_SWIM         5U
#define JFG_DOG_MOVE_STATE_FLY          0x0AU
#define JFG_DOG_MOVE_STATE_JETPACK      0x0BU
#define JFG_DOG_MOVE_STATE_AIM_BIT      0x20U

#define JFG_DOG_FORM_ALT                2
#define JFG_DOG_FORM_SPECIAL            6

#define JFG_DOG_ANIM_STRAFE_LEFT        0x19
#define JFG_DOG_ANIM_STRAFE_RIGHT       0x1A

/* Texture animation constants. */
#define JFG_DOG_TEX_CASE_EYES           2
#define JFG_DOG_TEX_CASE_TREAD_A        9
#define JFG_DOG_TEX_CASE_TREAD_B        0x0B
#define JFG_DOG_TEX_BLINK_BIT           0x20000
#define JFG_DOG_BLINK_MODE_CLOSED       3U
#define JFG_DOG_TREAD_SCROLL_SCALE      128.0f

/* Water splash / wade droplet constants. */
#define JFG_DOG_SPLASH_VOL_SCALE        15.0f
#define JFG_DOG_SPLASH_VOL_CAP          0x80
#define JFG_DOG_SPLASH_VOL_MAX          0x7F
#define JFG_DOG_SND_DIVE                0x0D
#define JFG_DOG_SPLASH_MIN_VEL_Y        (-5.0f)
#define JFG_DOG_SPLASH_INTENSITY_MAX    10.0f
#define JFG_DOG_SPLASH_RIPPLE_FLAGS     0x40
#define JFG_DOG_SPLASH_OBJ_TYPE         0xC0
#define JFG_DOG_SPLASH_OBJ_SIZE_FLAGS   0x10
#define JFG_DOG_SPLASH_OBJ_PARAM_0A     0x100

#define JFG_DOG_WADE_MIN_SPEED          (-1.0f)
#define JFG_DOG_WADE_STEP_FWD_OFF       16.0f
#define JFG_DOG_WADE_STEP_SIDE_OFF      4.0f
#define JFG_DOG_WADE_DROPLET_VEL_SCALE  0.25f

/* Strafe speed clamp constants. */
#define JFG_DOG_STRAFE_SPEED_MIN        (-2.25f)
#define JFG_DOG_STRAFE_SPEED_MAX        2.25f

/* Hitbox damage, rumble, and screen flash constants. */
#define JFG_DOG_PART_HIT_BIT            0x40U
#define JFG_DOG_RUMBLE_TIMER_INIT       0x0F
#define JFG_DOG_RUMBLE_HI_SHIFT         5
#define JFG_DOG_RUMBLE_MID_SHIFT        4
#define JFG_DOG_RUMBLE_LO_SHIFT         3
#define JFG_DOG_RUMBLE_HI_TAG_FORM2     0x32
#define JFG_DOG_RUMBLE_HI_TAG_DEFAULT   0x20
#define JFG_DOG_RUMBLE_LO_TAG_FORM2     0x30
#define JFG_DOG_RUMBLE_LO_TAG_DEFAULT   0x1E

#define JFG_DOG_HP_ALIVE_MIN            0x100
#define JFG_DOG_DMG_HEAVY_200           0x200
#define JFG_DOG_DMG_STATE_LIGHT         0x80U
#define JFG_DOG_DMG_STATE_HEAVY         0xC0U
#define JFG_DOG_DMG_FLASH_TIMER         0x3CU
#define JFG_DOG_DMG_FLASH_MASK          0x3FU
#define JFG_DOG_SPEAK_HURT              3U
#define JFG_DOG_HURT_FLASH_FRAMES       8
#define JFG_DOG_DAMAGE_FLASH_RGBA       ((s32)0xFF0000FFU)

/* Control mode key-mask table pointed to by controlModeKeys. */
typedef struct JfgDogControlModeKeys {
    u32 reserved_00[5];         /* 0x00..0x13 */
    u32 strafe_left_mask_14;    /* 0x14 */
    u32 strafe_right_mask_18;   /* 0x18 */
} JfgDogControlModeKeys;

STATIC_ASSERT(offsetof(JfgDogControlModeKeys, strafe_left_mask_14) == 0x14, "JfgDogControlModeKeys.strafe_left_mask_14 mismatch");
STATIC_ASSERT(offsetof(JfgDogControlModeKeys, strafe_right_mask_18) == 0x18, "JfgDogControlModeKeys.strafe_right_mask_18 mismatch");

/* Model texture descriptor referenced by model_data->tex_entries[idx].tex. */
typedef struct JfgDogTexDesc {
    u8 reserved_00[0x12];       /* 0x00..0x11 */
    u16 anim_limit;             /* 0x12 */
    u16 anim_speed;             /* 0x14 */
    s16 frame_stride;           /* 0x16 */
} JfgDogTexDesc;

STATIC_ASSERT(offsetof(JfgDogTexDesc, anim_limit) == 0x12, "JfgDogTexDesc.anim_limit mismatch");
STATIC_ASSERT(offsetof(JfgDogTexDesc, anim_speed) == 0x14, "JfgDogTexDesc.anim_speed mismatch");
STATIC_ASSERT(offsetof(JfgDogTexDesc, frame_stride) == 0x16, "JfgDogTexDesc.frame_stride mismatch");

/* 8-byte texture table entry in model_data->tex_entries (+0x18). */
typedef struct JfgDogTexEntry {
    JfgDogTexDesc *tex;         /* 0x00 */
    u32 reserved_04;            /* 0x04 */
} JfgDogTexEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgDogTexEntry) == 8, "JfgDogTexEntry must be 8 bytes");
#endif

/* Model definition header passed to dogcontrol_step_4. */
typedef struct Wave8ModsObjectsJfgDogModelData {
    u8 reserved_00[0x18];       /* 0x00..0x17 */
    JfgDogTexEntry *tex_entries; /* 0x18 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_1C[0x10];       /* 0x1C..0x2B */
#else
    u8 reserved_1C[0x0C];
#endif
    u8 tex_anim_count;          /* 0x2C */
} Wave8ModsObjectsJfgDogModelData;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogModelData, tex_entries) == 0x18, "JfgDogModelData.tex_entries mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogModelData, tex_anim_count) == 0x2C, "JfgDogModelData.tex_anim_count mismatch");
#endif

/* 8-byte runtime texture animation slot in model_inst->tex_slots (+0x74). */
typedef struct JfgDogTexAnimSlot {
    s16 frame_a;                /* 0x00 */
    s16 frame_b;                /* 0x02 */
    s32 flags_and_tex_idx;      /* 0x04 */
} JfgDogTexAnimSlot;

STATIC_ASSERT(sizeof(JfgDogTexAnimSlot) == 8, "JfgDogTexAnimSlot must be 8 bytes");
STATIC_ASSERT(offsetof(JfgDogTexAnimSlot, frame_b) == 0x02, "JfgDogTexAnimSlot.frame_b mismatch");
STATIC_ASSERT(offsetof(JfgDogTexAnimSlot, flags_and_tex_idx) == 0x04, "JfgDogTexAnimSlot.flags_and_tex_idx mismatch");

/* Model instance slice passed to dogcontrol_step_4. */
typedef struct Wave8ModsObjectsJfgDogModelInst {
    u8 reserved_00[0x0B];       /* 0x00..0x0A */
    s8 active_buf_idx;          /* 0x0B */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_0C[0x68];       /* 0x0C..0x73 */
#else
    u8 reserved_0C[0x64];
#endif
    JfgDogTexAnimSlot *tex_slots; /* 0x74 */
    s16 *tex_frame_ptrs[2];     /* 0x78 */
} Wave8ModsObjectsJfgDogModelInst;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogModelInst, active_buf_idx) == 0x0B, "JfgDogModelInst.active_buf_idx mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogModelInst, tex_slots) == 0x74, "JfgDogModelInst.tex_slots mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogModelInst, tex_frame_ptrs) == 0x78, "JfgDogModelInst.tex_frame_ptrs mismatch");
#endif

/* 52-byte hitbox sub-part entry in hitbox->parts (+0x40). */
typedef struct JfgDogHitPart {
    u8 reserved_00[0x0A];       /* 0x00..0x09 */
    u16 hit_flags_0a;           /* 0x0A */
    u8 reserved_0C[0x28];       /* 0x0C..0x33 */
} JfgDogHitPart;

STATIC_ASSERT(sizeof(JfgDogHitPart) == 0x34, "JfgDogHitPart must be 52 bytes");
STATIC_ASSERT(offsetof(JfgDogHitPart, hit_flags_0a) == 0x0A, "JfgDogHitPart.hit_flags_0a mismatch");

/* Player hitbox block pointed to by actor_obj->hitbox (+0x4C). */
typedef struct Wave8ModsObjectsJfgDogHitbox {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 hp;                     /* 0x06 */
    u8 reserved_08[0x2A];       /* 0x08..0x31 */
    s16 part_count;             /* 0x32 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_34[0x0C];       /* 0x34..0x3F */
#else
    u8 reserved_34[0x08];
#endif
    JfgDogHitPart *parts;       /* 0x40 */
} Wave8ModsObjectsJfgDogHitbox;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogHitbox, hp) == 0x06, "JfgDogHitbox.hp mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogHitbox, part_count) == 0x32, "JfgDogHitbox.part_count mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogHitbox, parts) == 0x40, "JfgDogHitbox.parts mismatch");
#endif

/* Lupus actor object instance passed as arg0 to dogcontrol_step_*. */
typedef struct Wave8ModsObjectsJfgDogActorObj {
    s16 rot_x;                  /* 0x00 */
    s16 rot_y;                  /* 0x02 */
    s16 rot_z;                  /* 0x04 */
    s16 flags_06;               /* 0x06 */
    f32 scale;                  /* 0x08 */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x10];       /* 0x18..0x27 */
    f32 anim_time;              /* 0x28 */
    u8 reserved_2C[0x0F];       /* 0x2C..0x3A */
    s8 anim_id;                 /* 0x3B */
    OpaquePtr parent_def;       /* 0x3C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_40[0x0C];       /* 0x40..0x4B */
#else
    u8 reserved_40[0x04];
#endif
    Wave8ModsObjectsJfgDogHitbox *hitbox;       /* 0x4C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_50[0x34];       /* 0x50..0x83 */
#else
    u8 reserved_50[0x2C];
#endif
    s32 runtime_flags;          /* 0x84 */
} Wave8ModsObjectsJfgDogActorObj;

STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogActorObj, pos) == 0x0C, "JfgDogActorObj.pos mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogActorObj, anim_time) == 0x28, "JfgDogActorObj.anim_time mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogActorObj, anim_id) == 0x3B, "JfgDogActorObj.anim_id mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogActorObj, parent_def) == 0x3C, "JfgDogActorObj.parent_def mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogActorObj, hitbox) == 0x4C, "JfgDogActorObj.hitbox mismatch");
STATIC_ASSERT(offsetof(Wave8ModsObjectsJfgDogActorObj, runtime_flags) == 0x84, "JfgDogActorObj.runtime_flags mismatch");
#endif

/* Lupus player controller state block passed to dogCanFire and dogcontrol_step_*. */
typedef struct JfgDogPlayerControl {
    s8 player_id;               /* 0x00 */
    s8 char_form_01;            /* 0x01 */
    u8 reserved_02[0x02];       /* 0x02..0x03 */
    f32 forward_vel;            /* 0x04 */
    u8 reserved_08[0x08];       /* 0x08..0x0F */
    f32 strafe_speed;           /* 0x10 */
    u8 reserved_14[0x48];       /* 0x14..0x5B */
    f32 water_level_5c;         /* 0x5C */
    f32 water_depth_60;         /* 0x60 */
    u8 reserved_64[0x10];       /* 0x64..0x73 */
    f32 vel_y_74;               /* 0x74 */
    u8 reserved_78[0x5C];       /* 0x78..0xD3 */
    s32 snd_handle_d4;          /* 0xD4 */
    u8 reserved_D8[0x66];       /* 0xD8..0x13D */
    u8 half_turn_active;        /* 0x13E */
    u8 reserved_13F[0x09];      /* 0x13F..0x147 */
    s8 hurt_flash_timer_148;    /* 0x148 */
    u8 reserved_149;            /* 0x149 */
    s8 jet_active_mask;         /* 0x14A */
    u8 reserved_14B[0x45];      /* 0x14B..0x18F */
    u8 damage_flash_190;        /* 0x190 */
    u8 reserved_191[0x1AF];     /* 0x191..0x33F */
    s8 rumble_lo_timer_340;     /* 0x340 */
    u8 rumble_lo_shift_341;     /* 0x341 */
    s8 rumble_hi_timer_342;     /* 0x342 */
    u8 rumble_hi_shift_343;     /* 0x343 */
    u8 reserved_344[0x224];     /* 0x344..0x567 */
    u8 move_state;              /* 0x568 */
    u8 reserved_569[0x03];      /* 0x569..0x56B */
    u8 strafe_active_56c;       /* 0x56C */
    u8 reserved_56D[0x02];      /* 0x56D..0x56E */
    s8 hazard_hit_56f;          /* 0x56F */
    u8 reserved_570[0x06];      /* 0x570..0x575 */
    s8 turn_anim_state;         /* 0x576 */
    u8 reserved_577[0x51];      /* 0x577..0x5C7 */
    s16 invuln_flag_5c8;        /* 0x5C8 */
} JfgDogPlayerControl;

STATIC_ASSERT(offsetof(JfgDogPlayerControl, char_form_01) == 0x01, "JfgDogPlayerControl.char_form_01 mismatch");
STATIC_ASSERT(offsetof(JfgDogPlayerControl, forward_vel) == 0x04, "JfgDogPlayerControl.forward_vel mismatch");
STATIC_ASSERT(offsetof(JfgDogPlayerControl, strafe_speed) == 0x10, "JfgDogPlayerControl.strafe_speed mismatch");
STATIC_ASSERT(offsetof(JfgDogPlayerControl, water_level_5c) == 0x5C, "JfgDogPlayerControl.water_level_5c mismatch");
STATIC_ASSERT(offsetof(JfgDogPlayerControl, water_depth_60) == 0x60, "JfgDogPlayerControl.water_depth_60 mismatch");
STATIC_ASSERT(offsetof(JfgDogPlayerControl, vel_y_74) == 0x74, "JfgDogPlayerControl.vel_y_74 mismatch");
STATIC_ASSERT(offsetof(JfgDogPlayerControl, snd_handle_d4) == 0xD4, "JfgDogPlayerControl.snd_handle_d4 mismatch");
STATIC_ASSERT(offsetof(JfgDogPlayerControl, half_turn_active) == 0x13E, "JfgDogPlayerControl.half_turn_active mismatch");
STATIC_ASSERT(offsetof(JfgDogPlayerControl, hurt_flash_timer_148) == 0x148, "JfgDogPlayerControl.hurt_flash_timer_148 mismatch");
STATIC_ASSERT(offsetof(JfgDogPlayerControl, jet_active_mask) == 0x14A, "JfgDogPlayerControl.jet_active_mask mismatch");
STATIC_ASSERT(offsetof(JfgDogPlayerControl, damage_flash_190) == 0x190, "JfgDogPlayerControl.damage_flash_190 mismatch");
STATIC_ASSERT(offsetof(JfgDogPlayerControl, rumble_lo_timer_340) == 0x340, "JfgDogPlayerControl.rumble_lo_timer_340 mismatch");
STATIC_ASSERT(offsetof(JfgDogPlayerControl, rumble_lo_shift_341) == 0x341, "JfgDogPlayerControl.rumble_lo_shift_341 mismatch");
STATIC_ASSERT(offsetof(JfgDogPlayerControl, rumble_hi_timer_342) == 0x342, "JfgDogPlayerControl.rumble_hi_timer_342 mismatch");
STATIC_ASSERT(offsetof(JfgDogPlayerControl, rumble_hi_shift_343) == 0x343, "JfgDogPlayerControl.rumble_hi_shift_343 mismatch");
STATIC_ASSERT(offsetof(JfgDogPlayerControl, move_state) == 0x568, "JfgDogPlayerControl.move_state mismatch");
STATIC_ASSERT(offsetof(JfgDogPlayerControl, strafe_active_56c) == 0x56C, "JfgDogPlayerControl.strafe_active_56c mismatch");
STATIC_ASSERT(offsetof(JfgDogPlayerControl, hazard_hit_56f) == 0x56F, "JfgDogPlayerControl.hazard_hit_56f mismatch");
STATIC_ASSERT(offsetof(JfgDogPlayerControl, turn_anim_state) == 0x576, "JfgDogPlayerControl.turn_anim_state mismatch");
STATIC_ASSERT(offsetof(JfgDogPlayerControl, invuln_flag_5c8) == 0x5C8, "JfgDogPlayerControl.invuln_flag_5c8 mismatch");

/* Water dive splash object setup descriptor passed to objSetupObject. */
typedef struct JfgDogSplashSetup {
    s16 type_id;                /* 0x00 */
    s8 size_flags;              /* 0x02 */
    u8 reserved_03;             /* 0x03 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 param_0a;               /* 0x0A */
    f32 intensity_0c;           /* 0x0C */
} JfgDogSplashSetup;

STATIC_ASSERT(sizeof(JfgDogSplashSetup) == 0x10, "JfgDogSplashSetup must be 16 bytes");
STATIC_ASSERT(offsetof(JfgDogSplashSetup, size_flags) == 0x02, "JfgDogSplashSetup.size_flags mismatch");
STATIC_ASSERT(offsetof(JfgDogSplashSetup, pos_x) == 0x04, "JfgDogSplashSetup.pos_x mismatch");
STATIC_ASSERT(offsetof(JfgDogSplashSetup, param_0a) == 0x0A, "JfgDogSplashSetup.param_0a mismatch");
STATIC_ASSERT(offsetof(JfgDogSplashSetup, intensity_0c) == 0x0C, "JfgDogSplashSetup.intensity_0c mismatch");

/* Zero-cast ABI adapters. */
static inline Wave8ModsObjectsJfgDogActorObj *jfgDogObjFromSetup(s32 *setup_res) {
    void *raw = setup_res;
    return raw;
}

static inline Wave8ModsObjectsJfgDogActorObj *jfgDogObjFromF32Ptr(f32 *ptr) {
    void *raw = ptr;
    return raw;
}

static inline JfgDogPlayerControl *jfgDogCtrlFromF32Ptr(f32 *ptr) {
    void *raw = ptr;
    return raw;
}

static inline const JfgDogControlModeKeys *jfgDogGetControlModeKeys(void) {
    return (const JfgDogControlModeKeys *)(uintptr_t)controlModeKeys;
}

static inline f32 jfgDogGetWadeThresholdRight(void) {
    /* gMod017_dogcontrol_data_12 is followed at +4 bytes by the second f32 footstep threshold. */
    const f32 *thresholds = &gMod017_dogcontrol_data_12;
    return thresholds[1];
}

static inline void jfgDogPushRumblePair(s16 cmd, s16 amp) {
    s16 *cursor = gMod017_dogcontrol_bss_6;

    cursor[0] = cmd;
    cursor[1] = amp;
    gMod017_dogcontrol_bss_6 = cursor + 2;
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B29_H */
