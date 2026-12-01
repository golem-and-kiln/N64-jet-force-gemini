#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B25_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B25_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/ai/mod_ai_8_helpers.c (batch wave7_mods_ai_b25).
 */

/* Full 4-argument pointListRPY implementation defined in camera_spline_7_ops.c. */
s32 pointListRPYTransform(s32 count, const Vec3s *angles, const Vec3f *src_points, Vec3f *dst_points);

/* Module initialization flags (SquadsModuleFlags). */
#define JFG_SQUADS_FLAG_INIT_DONE           0x01
#define JFG_SQUADS_FLAG_DISABLED            0x08

/* Squaddie state flags_00 bitmasks. */
#define JFG_SQUADDIE_FLAG00_NO_ANIM_EVT     0x00000008U

/* Squadron flags_28 and packed flags_1A masks. */
#define JFG_SQUADRON_FLAG28_TRIGGER_STEP99  0x0040U
#define JFG_SQUADRON_FLAGS1A_MODE_SHIFT     12U
#define JFG_SQUADRON_FLAGS1A_MODE_ALT       2U

/* Squadron status_30 values set when all members are activated. */
#define JFG_SQUADRON_STATUS_ACTIVE_DEFAULT  2
#define JFG_SQUADRON_STATUS_ACTIVE_ALT      8

/* Animation event IDs passed to SquaddieAnimEventHandler. */
#define JFG_SQUAD_ANIM_EVT_STEP_1           1U
#define JFG_SQUAD_ANIM_EVT_STEP_2           2U
#define JFG_SQUAD_ANIM_EVT_STEP_3           3U
#define JFG_SQUAD_ANIM_EVT_STEP_4           4U

/* Squaddie action_state values written by SquaddieAnimEventHandler. */
#define JFG_SQUAD_ACTION_NONE               0
#define JFG_SQUAD_ACTION_EVT_4              4
#define JFG_SQUAD_ACTION_EVT_1              0x10
#define JFG_SQUAD_ACTION_EVT_2              0x20

/* Squadron / baddy type IDs for ambient audio, anim events, and growls. */
#define JFG_SQUAD_TYPE_43                   0x2BU
#define JFG_SQUAD_TYPE_45                   0x2DU
#define JFG_SQUAD_TYPE_84                   0x54U
#define JFG_SQUAD_TYPE_95                   0x5FU
#define JFG_SQUAD_TYPE_102                  0x66U
#define JFG_SQUAD_TYPE_103                  0x67U
#define JFG_SQUAD_TYPE_109                  0x6DU
#define JFG_SQUAD_TYPE_120                  0x78U
#define JFG_SQUAD_TYPE_131                  0x83U
#define JFG_SQUAD_TYPE_140                  0x8CU
#define JFG_SQUAD_TYPE_141                  0x8DU
#define JFG_SQUAD_TYPE_144                  0x90U
#define JFG_SQUAD_TYPE_151                  0x97U
#define JFG_SQUAD_TYPE_153                  0x99U
#define JFG_SQUAD_TYPE_156                  0x9CU
#define JFG_SQUAD_TYPE_165                  0xA5U
#define JFG_SQUAD_TYPE_189                  0xBDU
#define JFG_SQUAD_TYPE_190                  0xBEU
#define JFG_SQUAD_TYPE_225                  0xE1U
#define JFG_SQUAD_TYPE_238                  0xEEU
#define JFG_SQUAD_TYPE_239                  0xEFU
#define JFG_SQUAD_TYPE_243                  0xF3U
#define JFG_SQUAD_TYPE_284                  0x11CU
#define JFG_SQUAD_TYPE_289                  0x121U
#define JFG_SQUAD_TYPE_290                  0x122U
#define JFG_SQUAD_TYPE_303                  0x12FU
#define JFG_SQUAD_TYPE_323                  0x143U
#define JFG_SQUAD_TYPE_324                  0x144U
#define JFG_SQUAD_TYPE_336                  0x150U
#define JFG_SQUAD_TYPE_338                  0x152U
#define JFG_SQUAD_TYPE_617                  0x269U

/* Doppler pitch and audio constants. */
#define JFG_DOPPLER_SPEED_CLAMP             15.0f
#define JFG_DOPPLER_BASE_SPEED              10.0f
#define JFG_DOPPLER_CENTS_SCALE             165.0f
#define JFG_DOPPLER_MAX_PITCH_SCALE         2.0f
#define JFG_DOPPLER_SMOOTH_FACTOR           0.5f
#define JFG_DOPPLER_PITCH_PCT_SCALE         100.0f
#define JFG_DOPPLER_AL_CENTS_REF            15.0f
#define JFG_DOPPLER_PITCH_BYTE_MASK         0xFFU
#define JFG_DOPPLER_PITCH_OVERFLOW_BYTE     0xFF

/* Anim event / growl SFX IDs and bonus item IDs. */
#define JFG_SQUAD_SFX_PRIORITY_AMBIENT      1U
#define JFG_SQUAD_SFX_PRIORITY_EVENT        4U
#define JFG_SQUAD_SFX_STEP_BASE             0x0F
#define JFG_SQUAD_SFX_STEP_RANGE            2
#define JFG_SQUAD_SFX_HEAVY_STEP            0xD2
#define JFG_SQUAD_SFX_SPIDER_BASE           0xFE
#define JFG_SQUAD_SFX_GRUNT_BASE            0x155
#define JFG_SQUAD_SFX_GRUNT_RANGE           9
#define JFG_SQUAD_SFX_GROWL_BASE            0x186
#define JFG_SQUAD_SFX_GROWL_COUNT           8
#define JFG_SQUAD_BONUS_ITEM_TYPE           0x14

/* Growl timer and blood spurt constants. */
#define JFG_GROWL_TIMER_MIN                 0xF0
#define JFG_GROWL_TIMER_MAX                 0x168
#define JFG_GROWL_SKIP_MAX                  5
#define JFG_BLOOD_ALPHA_MAX                 0xFF
#define JFG_BLOOD_ALPHA_SCALE               255.0f
#define JFG_BLOOD_YAW_RANGE                 0xA000
#define JFG_BLOOD_YAW_BIAS                  0x5000
#define JFG_BLOOD_BASE_SPEED                (-2.0f)
#define JFG_BLOOD_OUT_SPEED                 2.0f
#define JFG_BLOOD_SPURT_SCALE               1.0f

/* 8-byte baddy SFX table entry at gMod003_squadstidyeventlist_data_12. */
typedef struct JfgB25BaddySfxEntry {
    u16 hit_sfx_id;                 /* 0x00 */
    u16 death_sfx_id;               /* 0x02 */
    u8 hit_sfx_count;               /* 0x04 */
    u8 death_sfx_count;             /* 0x05 */
    u16 ambient_sfx_id;             /* 0x06 */
} JfgB25BaddySfxEntry;

STATIC_ASSERT(sizeof(JfgB25BaddySfxEntry) == 8, "JfgB25BaddySfxEntry must be 8 bytes");
STATIC_ASSERT(offsetof(JfgB25BaddySfxEntry, ambient_sfx_id) == 0x06,
              "JfgB25BaddySfxEntry.ambient_sfx_id mismatch");

/* Object definition slice at actor->def_40. */
typedef struct JfgB25ObjectDef {
    u8 pad_00[0x2F];                /* 0x00..0x2E */
    u8 blood_type;                  /* 0x2F */
} JfgB25ObjectDef;

STATIC_ASSERT(offsetof(JfgB25ObjectDef, blood_type) == 0x2F, "JfgB25ObjectDef.blood_type mismatch");

/* Part animation descriptor at part_def->anim_info. */
typedef struct JfgB25PartAnimInfo {
    u16 pad_00;                     /* 0x00..0x01 */
    u16 bone_idx;                   /* 0x02 */
} JfgB25PartAnimInfo;

STATIC_ASSERT(offsetof(JfgB25PartAnimInfo, bone_idx) == 0x02, "JfgB25PartAnimInfo.bone_idx mismatch");

/* Part definition at model_part->def. */
typedef struct JfgB25PartDef {
    u8 pad_00[0x2D];                /* 0x00..0x2C */
    u8 mtx_count;                   /* 0x2D */
    u8 pad_2E[0x02];                /* 0x2E..0x2F */
    JfgB25PartAnimInfo *anim_info;  /* 0x30 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 pad_34[0x1A];                /* 0x34..0x4D */
#else
    u8 pad_38[0x16];                /* 0x38..0x4D */
#endif
    s8 local_space_flag;            /* 0x4E */
} JfgB25PartDef;

STATIC_ASSERT(offsetof(JfgB25PartDef, mtx_count) == 0x2D, "JfgB25PartDef.mtx_count mismatch");
STATIC_ASSERT(offsetof(JfgB25PartDef, local_space_flag) == 0x4E, "JfgB25PartDef.local_space_flag mismatch");

/* Model part instance inside actor->parts[part_idx]. */
typedef struct JfgB25ModelPart {
    JfgB25PartDef *def;             /* 0x00 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 pad_04[0x06];                /* 0x04..0x09 */
#else
    u8 pad_08[0x02];                /* 0x08..0x09 */
#endif
    s8 skip_spurt;                  /* 0x0A */
    s8 mtx_slot;                    /* 0x0B */
    u8 pad_0C[0x04];                /* 0x0C..0x0F */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    JfgMtx44Cols *mtx_lists[22];    /* 0x10..0x67 */
#else
    JfgMtx44Cols *mtx_lists[11];    /* 0x10..0x67 */
#endif
    Vec3f *spurt_offset;            /* 0x68 */
} JfgB25ModelPart;

STATIC_ASSERT(offsetof(JfgB25ModelPart, skip_spurt) == 0x0A, "JfgB25ModelPart.skip_spurt mismatch");
STATIC_ASSERT(offsetof(JfgB25ModelPart, mtx_slot) == 0x0B, "JfgB25ModelPart.mtx_slot mismatch");
STATIC_ASSERT(offsetof(JfgB25ModelPart, mtx_lists) == 0x10, "JfgB25ModelPart.mtx_lists mismatch");
STATIC_ASSERT(offsetof(JfgB25ModelPart, spurt_offset) == 0x68, "JfgB25ModelPart.spurt_offset mismatch");

struct JfgB25ActorObj;

/* Individual squaddie runtime state (member->state.squaddie). */
typedef struct JfgB25SquaddieState {
    u32 flags_00;                   /* 0x00 */
    u8 pad_04[0x24];                /* 0x04..0x27 */
    struct JfgB25ActorObj *next_member; /* 0x28 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 pad_2C[0x7A];                /* 0x2C..0xA5 */
#else
    u8 pad_30[0x76];                /* 0x30..0xA5 */
#endif
    s16 health;                     /* 0xA6 */
    u8 pad_A8[0x14];                /* 0xA8..0xBB */
    s32 snd_handle;                 /* 0xBC */
} JfgB25SquaddieState;

STATIC_ASSERT(offsetof(JfgB25SquaddieState, flags_00) == 0x00, "JfgB25SquaddieState.flags_00 mismatch");
STATIC_ASSERT(offsetof(JfgB25SquaddieState, next_member) == 0x28, "JfgB25SquaddieState.next_member mismatch");
STATIC_ASSERT(offsetof(JfgB25SquaddieState, health) == 0xA6, "JfgB25SquaddieState.health mismatch");
STATIC_ASSERT(offsetof(JfgB25SquaddieState, snd_handle) == 0xBC, "JfgB25SquaddieState.snd_handle mismatch");

/* Squadron controller state (squadron->state.squadron / gMod003_squadstidyeventlist_bss_19). */
typedef struct JfgB25SquadronState {
    u8 active_level;                /* 0x00 */
    u8 group_id;                    /* 0x01 */
    u8 pad_02[0x18];                /* 0x02..0x19 */
    u16 flags_1A;                   /* 0x1A */
    u8 pad_1C[0x0C];                /* 0x1C..0x27 */
    u16 flags_28;                   /* 0x28 */
    u8 pad_2A[0x02];                /* 0x2A..0x2B */
    u16 squad_type;                 /* 0x2C */
    u8 pad_2E[0x02];                /* 0x2E..0x2F */
    s8 status_30;                   /* 0x30 */
    u8 pad_31[0x27];                /* 0x31..0x57 */
    struct JfgB25ActorObj *member_head; /* 0x58 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 pad_5C[0x07];                /* 0x5C..0x62 */
#else
    u8 pad_60[0x03];                /* 0x60..0x62 */
#endif
    u8 count_63;                    /* 0x63 */
    u8 squad_id;                    /* 0x64 */
    u8 pad_65[0x17];                /* 0x65..0x7B */
    f32 prev_sound_dist;            /* 0x7C */
    f32 sound_pitch_scale;          /* 0x80 */
    s32 ambient_snd_handle;         /* 0x84 */
    u8 pad_88[0x04];                /* 0x88..0x8B */
    s32 flag_id_8C;                 /* 0x8C */
} JfgB25SquadronState;

STATIC_ASSERT(offsetof(JfgB25SquadronState, flags_1A) == 0x1A, "JfgB25SquadronState.flags_1A mismatch");
STATIC_ASSERT(offsetof(JfgB25SquadronState, flags_28) == 0x28, "JfgB25SquadronState.flags_28 mismatch");
STATIC_ASSERT(offsetof(JfgB25SquadronState, squad_type) == 0x2C, "JfgB25SquadronState.squad_type mismatch");
STATIC_ASSERT(offsetof(JfgB25SquadronState, status_30) == 0x30, "JfgB25SquadronState.status_30 mismatch");
STATIC_ASSERT(offsetof(JfgB25SquadronState, member_head) == 0x58, "JfgB25SquadronState.member_head mismatch");
STATIC_ASSERT(offsetof(JfgB25SquadronState, count_63) == 0x63, "JfgB25SquadronState.count_63 mismatch");
STATIC_ASSERT(offsetof(JfgB25SquadronState, squad_id) == 0x64, "JfgB25SquadronState.squad_id mismatch");
STATIC_ASSERT(offsetof(JfgB25SquadronState, prev_sound_dist) == 0x7C,
              "JfgB25SquadronState.prev_sound_dist mismatch");
STATIC_ASSERT(offsetof(JfgB25SquadronState, sound_pitch_scale) == 0x80,
              "JfgB25SquadronState.sound_pitch_scale mismatch");
STATIC_ASSERT(offsetof(JfgB25SquadronState, ambient_snd_handle) == 0x84,
              "JfgB25SquadronState.ambient_snd_handle mismatch");
STATIC_ASSERT(offsetof(JfgB25SquadronState, flag_id_8C) == 0x8C, "JfgB25SquadronState.flag_id_8C mismatch");

/* AI squaddie / squadron / player object instance. */
typedef struct JfgB25ActorObj {
    Vec3s rot;                      /* 0x00..0x05 */
    u8 pad_06[0x02];                /* 0x06..0x07 */
    f32 scale;                      /* 0x08 */
    Vec3f pos;                      /* 0x0C..0x17 */
    u8 pad_18[0x22];                /* 0x18..0x39 */
    s8 part_idx;                    /* 0x3A */
    u8 pad_3B[0x05];                /* 0x3B..0x3F */
    JfgB25ObjectDef *def_40;        /* 0x40 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 pad_44[0x10];                /* 0x44..0x53 */
#else
    u8 pad_48[0x0C];                /* 0x48..0x53 */
#endif
    f32 *blood_color_ptr;           /* 0x54 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 pad_58[0x10];                /* 0x58..0x67 */
#else
    u8 pad_5C[0x0C];                /* 0x5C..0x67 */
#endif
    union {
        JfgB25SquaddieState *squaddie;
        JfgB25SquadronState *squadron;
        OpaquePtr raw;
    } state;                        /* 0x68 */
    JfgB25ModelPart **parts;        /* 0x6C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 pad_70[0x14];                /* 0x70..0x83 */
#else
    u8 pad_74[0x10];                /* 0x74..0x83 */
#endif
    s32 action_state;               /* 0x84 */
    u8 pad_88[0x18];                /* 0x88..0x9F */
    u8 queued_for_removal;          /* 0xA0 */
} JfgB25ActorObj;

STATIC_ASSERT(offsetof(JfgB25ActorObj, rot) == 0x00, "JfgB25ActorObj.rot mismatch");
STATIC_ASSERT(offsetof(JfgB25ActorObj, scale) == 0x08, "JfgB25ActorObj.scale mismatch");
STATIC_ASSERT(offsetof(JfgB25ActorObj, pos) == 0x0C, "JfgB25ActorObj.pos mismatch");
STATIC_ASSERT(offsetof(JfgB25ActorObj, part_idx) == 0x3A, "JfgB25ActorObj.part_idx mismatch");
STATIC_ASSERT(offsetof(JfgB25ActorObj, def_40) == 0x40, "JfgB25ActorObj.def_40 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB25ActorObj, blood_color_ptr) == 0x54, "JfgB25ActorObj.blood_color_ptr mismatch");
STATIC_ASSERT(offsetof(JfgB25ActorObj, state) == 0x68, "JfgB25ActorObj.state mismatch");
STATIC_ASSERT(offsetof(JfgB25ActorObj, parts) == 0x6C, "JfgB25ActorObj.parts mismatch");
STATIC_ASSERT(offsetof(JfgB25ActorObj, action_state) == 0x84, "JfgB25ActorObj.action_state mismatch");
STATIC_ASSERT(offsetof(JfgB25ActorObj, queued_for_removal) == 0xA0,
              "JfgB25ActorObj.queued_for_removal mismatch");
#endif

/* Squaddie romdef entry passed to objSetupObject / squadsAddToActiveSquaddies. */
typedef struct JfgB25SquaddieRomdef {
    u8 pad_00[0x11];                /* 0x00..0x10 */
    u8 squad_id;                    /* 0x11 */
    u8 pad_12[0x06];                /* 0x12..0x17 */
    u8 flag_id;                     /* 0x18 */
} JfgB25SquaddieRomdef;

STATIC_ASSERT(offsetof(JfgB25SquaddieRomdef, squad_id) == 0x11, "JfgB25SquaddieRomdef.squad_id mismatch");
STATIC_ASSERT(offsetof(JfgB25SquaddieRomdef, flag_id) == 0x18, "JfgB25SquaddieRomdef.flag_id mismatch");

/* Zero-cast ABI helpers. */
static inline s32 jfgB25F32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline OpaquePtr jfgB25OpaqueFromS32(s32 handle) {
    return (OpaquePtr)(intptr_t)handle;
}

static inline f32 jfgB25GetFrameDt(void) {
    /* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_15 as s32 instead of f32. */
    f32 dt = 0.0f;
    memcpy(&dt, &gMod003_squadstidyeventlist_bss_15, sizeof(dt));
    return dt;
}

static inline JfgB25ActorObj *jfgB25ActiveSquaddieObj(void) {
    return gMod003_squadstidyeventlist_bss_16;
}

static inline JfgB25SquaddieState *jfgB25ActiveSquaddieState(void) {
    return gMod003_squadstidyeventlist_bss_17;
}

static inline JfgB25SquadronState *jfgB25ActiveSquadronState(void) {
    return gMod003_squadstidyeventlist_bss_19;
}

static inline JfgB25ActorObj *jfgB25RefPlayerObj(void) {
    return gMod003_squadstidyeventlist_bss_23;
}

static inline const JfgB25BaddySfxEntry *jfgB25BaddySfxTable(void) {
    /* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_data_12 as s32 instead of table. */
    const void *raw = &gMod003_squadstidyeventlist_data_12;
    return raw;
}

static inline f32 jfgB25AlCents2Ratio(s32 cents) {
    /* TODO: game_api.h declares alCents2Ratio as (f32, s32, s32) instead of (s32). */
    return alCents2Ratio(JFG_DOPPLER_AL_CENTS_REF, cents, 0);
}

static inline s32 jfgB25PlaySfxXYZ(u16 sfx_id, f32 x, f32 y, f32 z, u8 priority, s32 *handle_out) {
    /* TODO: game_api.h types amSndPlayXYZ args 1 and 3 as s32 instead of f32 x/z. */
    return amSndPlayXYZ(sfx_id, jfgB25F32Bits(x), y, jfgB25F32Bits(z), priority, handle_out);
}

static inline JfgB25ActorObj *jfgB25GetPlayerObj(s32 player_idx) {
    /* TODO: game_api.h types objGetPlayerNo return as s32 instead of OpaquePtr. */
    return jfgB25OpaqueFromS32(objGetPlayerNo(player_idx));
}

static inline JfgB25ActorObj **jfgB25GetSquadronList(s32 *count_out) {
    OpaquePtr raw = squadsGetSquadronList(count_out);
    return raw;
}

static inline JfgB25SquaddieRomdef *jfgB25GetFirstDisactivatedSquaddie(s32 squaddie_id) {
    OpaquePtr raw = GetFirstDisactivatedSquaddie(squaddie_id);
    return raw;
}

static inline OpaquePtr jfgB25SetupObjectFromRomdef(JfgB25SquaddieRomdef *romdef) {
    OpaquePtr raw = romdef;
    return objSetupObject(raw, 1);
}

static inline JfgB25SquaddieRomdef *jfgB25RomdefFromS16(s16 *romdef_ptr) {
    OpaquePtr raw = romdef_ptr;
    return raw;
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B25_H */
