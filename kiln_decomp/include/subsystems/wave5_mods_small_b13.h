#ifndef SUBSYSTEMS_WAVE5_MODS_SMALL_B13_H
#define SUBSYSTEMS_WAVE5_MODS_SMALL_B13_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/minigames/mod_minigames_1_ops.c and mod_minigames_2.c
 * (batch wave5_mods_small_b13).
 */

/* Sprint racing constants. */
#define JFG_SPRINT_MAX_PLAYERS          4
#define JFG_SPRINT_FRAMES_PER_SEC       60
#define JFG_SPRINT_FRAMES_PER_MIN       3600
#define JFG_SPRINT_COUNTDOWN_START      120
#define JFG_SPRINT_COUNTDOWN_SFX_1      180
#define JFG_SPRINT_COUNTDOWN_SFX_2      240
#define JFG_SPRINT_COUNTDOWN_SFX_3      300
#define JFG_SPRINT_COUNTDOWN_DRAW_MAX   361
#define JFG_SPRINT_AI_HOLD_FRAMES       360
#define JFG_SPRINT_BOMB_STUN_FRAMES     60
#define JFG_SPRINT_SPEEDBAR_COUNT       20
#define JFG_SPRINT_FADE_MAX             0x100
#define JFG_SPRINT_INPUT_ADVANCE_MASK   0x9000U

/* Sound effect and tune IDs used by sprint racing. */
#define JFG_SPRINT_SFX_COUNTDOWN_GO     0xDA
#define JFG_SPRINT_SFX_COUNTDOWN_1      0x160
#define JFG_SPRINT_SFX_COUNTDOWN_2      0x162
#define JFG_SPRINT_SFX_COUNTDOWN_3      0x164
#define JFG_SPRINT_SFX_BOMB_HIT         0x21C
#define JFG_SPRINT_SFX_VOICE_AI_MIN     0xA0
#define JFG_SPRINT_SFX_VOICE_AI_MAX     0xA9
#define JFG_SPRINT_DITTY_FINISH         0x4E
#define JFG_SPRINT_TUNE_WIN             0x57
#define JFG_SPRINT_TUNE_LOSE            0x58

/* Game flags and level IDs referenced on sprint completion. */
#define JFG_SPRINT_FLAG_RACE_0          0x42
#define JFG_SPRINT_FLAG_RACE_1          0x43
#define JFG_SPRINT_FLAG_RACE_2          0x44
#define JFG_SPRINT_FLAG_RECORD_TIME     0x46
#define JFG_SPRINT_FLAG_STORY_GATE      0x25
#define JFG_SPRINT_LEVEL_STORY_UNLOCK   0x18A
#define JFG_SPRINT_LEVEL_STORY_DEFAULT  0x11D
#define JFG_SPRINT_FRONT_MENU_MODE      0x15

/* Generic object slice used for racers, checkpoints, and spawned pickups. */
typedef struct JfgSprintObj {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x24];       /* 0x18..0x3B */
    s32 param_3C;               /* 0x3C */
    u8 reserved_40[0x28];       /* 0x40..0x67 */
    OpaquePtr state;            /* 0x68 */
} JfgSprintObj;

STATIC_ASSERT(offsetof(JfgSprintObj, pos) == 0x0C, "JfgSprintObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintObj, param_3C) == 0x3C, "JfgSprintObj.param_3C offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintObj, state) == 0x68, "JfgSprintObj.state offset mismatch");

/* Checkpoint object state slice at checkpoint_obj->state (0x68). */
typedef struct JfgSprintCheckpointState {
    u8 checkpoint_id;           /* 0x00 */
    u8 reserved_01;             /* 0x01 */
    u8 ai_boost_zone;           /* 0x02 */
} JfgSprintCheckpointState;

STATIC_ASSERT(offsetof(JfgSprintCheckpointState, checkpoint_id) == 0x00, "JfgSprintCheckpointState.checkpoint_id offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintCheckpointState, ai_boost_zone) == 0x02, "JfgSprintCheckpointState.ai_boost_zone offset mismatch");

/* Player ship runtime state slice at player_obj->state (0x68). */
typedef struct JfgSprintShipState {
    s8 player_index;            /* 0x00 */
    u8 reserved_01[0x03];       /* 0x01..0x03 */
    f32 speed;                  /* 0x04 */
    u8 reserved_08[0x114];      /* 0x08..0x11B */
    s16 hit_rot_source;         /* 0x11C */
    u8 reserved_11E[0x1E];      /* 0x11E..0x13B */
    s16 hit_rot_target;         /* 0x13C */
    s8 hit_state;               /* 0x13E */
    u8 reserved_13F[0x437];     /* 0x13F..0x575 */
    s8 bomb_stun_timer;         /* 0x576 */
    u8 reserved_577[0x69];      /* 0x577..0x5DF */
    s32 sfx_handle_hit;         /* 0x5E0 */
    s32 reserved_5E4;           /* 0x5E4 */
    s32 sfx_handle_voice;       /* 0x5E8 */
} JfgSprintShipState;

STATIC_ASSERT(offsetof(JfgSprintShipState, speed) == 0x04, "JfgSprintShipState.speed offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintShipState, hit_rot_source) == 0x11C, "JfgSprintShipState.hit_rot_source offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintShipState, hit_rot_target) == 0x13C, "JfgSprintShipState.hit_rot_target offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintShipState, hit_state) == 0x13E, "JfgSprintShipState.hit_state offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintShipState, bomb_stun_timer) == 0x576, "JfgSprintShipState.bomb_stun_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintShipState, sfx_handle_hit) == 0x5E0, "JfgSprintShipState.sfx_handle_hit offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintShipState, sfx_handle_voice) == 0x5E8, "JfgSprintShipState.sfx_handle_voice offset mismatch");

/* Per-racer race progress record (40 bytes on N64 at gMod031_sprintinit_bss_10). */
typedef struct JfgSprintRacer {
    OpaquePtr prev_cp;          /* 0x00 */
    OpaquePtr next_cp;          /* 0x04 */
    s32 lap;                    /* 0x08 */
    s32 checkpoint_idx;         /* 0x0C */
    f32 next_cp_dist;           /* 0x10 */
    u8 wrong_way_wrap;          /* 0x14 */
    u8 is_ai;                   /* 0x15 */
    u8 ai_index;                /* 0x16 */
    s8 ai_mode;                 /* 0x17 */
    u8 rank;                    /* 0x18 */
    u8 ammo_count;              /* 0x19 */
    u8 pickup_type;             /* 0x1A */
    s8 timer_1B;                /* 0x1B */
    s16 rank_hold_frames;       /* 0x1C */
    u8 finish_place;            /* 0x1E */
    u8 new_record_flag;         /* 0x1F */
    OpaquePtr record_ptr;       /* 0x20 */
    s32 wrong_way_frames;       /* 0x24 */
} JfgSprintRacer;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgSprintRacer) == 0x28, "JfgSprintRacer must be 40 bytes");
STATIC_ASSERT(offsetof(JfgSprintRacer, finish_place) == 0x1E, "JfgSprintRacer.finish_place offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintRacer, wrong_way_frames) == 0x24, "JfgSprintRacer.wrong_way_frames offset mismatch");
#endif

/* Multiplayer scoreboard slot (0xA0 bytes per player at &multiPlayer). */
typedef struct JfgSprintMultiPlayer {
    u8 reserved_00[0x14];       /* 0x00..0x13 */
    s8 final_rank_score;        /* 0x14 */
    u8 reserved_15[0x7B];       /* 0x15..0x8F */
    u32 race_time_frames;       /* 0x90 */
    u8 reserved_94[0x0C];       /* 0x94..0x9F */
} JfgSprintMultiPlayer;

STATIC_ASSERT(sizeof(JfgSprintMultiPlayer) == 0xA0, "JfgSprintMultiPlayer must be 160 bytes");
STATIC_ASSERT(offsetof(JfgSprintMultiPlayer, final_rank_score) == 0x14, "JfgSprintMultiPlayer.final_rank_score offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintMultiPlayer, race_time_frames) == 0x90, "JfgSprintMultiPlayer.race_time_frames offset mismatch");

/* Pickup object setup record passed to objSetupObject (12 bytes). */
typedef struct JfgSprintPickupSetup {
    s16 type_id;                /* 0x00 */
    s16 size_flags;             /* 0x02 */
    s16 pos_x;                  /* 0x04 */
    s16 pos_y;                  /* 0x06 */
    s16 pos_z;                  /* 0x08 */
    s16 param_0A;               /* 0x0A */
} JfgSprintPickupSetup;

STATIC_ASSERT(sizeof(JfgSprintPickupSetup) == 0x0C, "JfgSprintPickupSetup must be 12 bytes");
STATIC_ASSERT(offsetof(JfgSprintPickupSetup, pos_x) == 0x04, "JfgSprintPickupSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgSprintPickupSetup, param_0A) == 0x0A, "JfgSprintPickupSetup.param_0A offset mismatch");

/* Per-character hit voice SFX range entry at gMod031_sprintinit_data_23 (4 bytes). */
typedef struct JfgSprintSfxRange {
    s16 min_sfx;                /* 0x00 */
    s16 max_sfx;                /* 0x02 */
} JfgSprintSfxRange;

STATIC_ASSERT(sizeof(JfgSprintSfxRange) == 0x04, "JfgSprintSfxRange must be 4 bytes");

/* 12-byte rectangle descriptor for speedometer bars passed to frontDrawRectangles. */
typedef struct JfgSprintHudRect {
    s16 x0;                     /* 0x00 */
    s16 y0;                     /* 0x02 */
    s16 x1;                     /* 0x04 */
    s16 y1;                     /* 0x06 */
    u32 color;                  /* 0x08 */
} JfgSprintHudRect;

STATIC_ASSERT(sizeof(JfgSprintHudRect) == 0x0C, "JfgSprintHudRect must be 12 bytes");
STATIC_ASSERT(offsetof(JfgSprintHudRect, color) == 0x08, "JfgSprintHudRect.color offset mismatch");

/* 4-byte RGB color entry for multiplayer HUD slots at gMod031_sprintinit_data_1. */
typedef struct JfgSprintHudColor {
    u8 r;                       /* 0x00 */
    u8 g;                       /* 0x01 */
    u8 b;                       /* 0x02 */
    u8 a;                       /* 0x03 */
} JfgSprintHudColor;

STATIC_ASSERT(sizeof(JfgSprintHudColor) == 0x04, "JfgSprintHudColor must be 4 bytes");

/* 20-byte HUD coordinate layout for 3P/4P and single-screen modes at gMod031_sprintinit_data_2. */
typedef struct JfgSprintMultiHudLayout {
    s16 rank_x;                 /* 0x00 */
    s16 rank_y;                 /* 0x02 */
    s16 lap_x;                  /* 0x04 */
    s16 lap_y;                  /* 0x06 */
    s16 icon_x;                 /* 0x08 */
    s16 icon_y;                 /* 0x0A */
    s16 ammo_x;                 /* 0x0C */
    s16 ammo_y;                 /* 0x0E */
    s16 pickup_x;               /* 0x10 */
    s16 pickup_y;               /* 0x12 */
} JfgSprintMultiHudLayout;

STATIC_ASSERT(sizeof(JfgSprintMultiHudLayout) == 0x14, "JfgSprintMultiHudLayout must be 20 bytes");

/* 16-byte HUD coordinate layout for 2-player split-screen mode. */
typedef struct JfgSprintSplitHudLayout {
    s16 lap_x;                  /* 0x00 */
    s16 lap_y;                  /* 0x02 */
    s16 ammo_x;                 /* 0x04 */
    s16 ammo_y;                 /* 0x06 */
    s16 rank_x;                 /* 0x08 */
    s16 rank_y;                 /* 0x0A */
    s16 pickup_x;               /* 0x0C */
    s16 pickup_y;               /* 0x0E */
} JfgSprintSplitHudLayout;

STATIC_ASSERT(sizeof(JfgSprintSplitHudLayout) == 0x10, "JfgSprintSplitHudLayout must be 16 bytes");

/* Zero-cast ABI and overlay data adapters. */

static inline JfgSprintRacer *jfgSprintGetRacers(void) {
    OpaquePtr raw = &gMod031_sprintinit_bss_10;
    return raw;
}

static inline JfgSprintMultiPlayer *jfgSprintGetMultiPlayers(void) {
    OpaquePtr raw = &multiPlayer;
    return raw;
}

static inline JfgSprintObj **jfgSprintGetPlayerList(s32 *out_count) {
    return (JfgSprintObj **)(intptr_t)objGetPlayerlist(out_count);
}

static inline OpaquePtr jfgSprintGetPlayerObj(s32 player_idx) {
    return (OpaquePtr)(intptr_t)objGetPlayerNo(player_idx);
}

static inline JfgSprintObj *jfgSprintSetupObject(JfgSprintPickupSetup *setup, s32 flag) {
    return (JfgSprintObj *)(void *)objSetupObject(&setup->type_id, flag);
}

static inline JfgSprintObj **jfgSprintGetPickupMarkers(void) {
    OpaquePtr raw = &gMod031_sprintinit_bss_5;
    return raw;
}

static inline const s16 *jfgSprintGetPickupIdTable(s32 pickup_mode) {
    /* TODO: 0x8107AF28 lies 0x20 bytes before gMod031_sprintinit_data_1 (unlabeled overlay pointer table). */
    const u8 *base = (const u8 *)(const void *)&gMod031_sprintinit_data_1;
    const s16 * const *tables = (const s16 * const *)(const void *)(base - 0x20);
    return tables[pickup_mode];
}

static inline const JfgSprintSfxRange *jfgSprintGetCharHitSfxRanges(void) {
    const void *raw = &gMod031_sprintinit_data_23;
    return raw;
}

static inline s32 *jfgSprintGetFinishLineAlphas(void) {
    return &gMod031_sprintinit_bss_6;
}

static inline JfgSprintHudRect *jfgSprintGetSpeedBarBg(void) {
    OpaquePtr raw = &gMod031_sprintinit_data_25;
    return raw;
}

static inline JfgSprintHudRect *jfgSprintGetSpeedBarFg(void) {
    OpaquePtr raw = &gMod031_sprintinit_data_26;
    return raw;
}

static inline const s32 *jfgSprintGetSpeedBarWeights(void) {
    return &gMod031_sprintinit_data_24;
}

static inline const JfgSprintHudColor *jfgSprintGetHudColors(void) {
    const void *raw = &gMod031_sprintinit_data_1;
    return raw;
}

static inline const JfgSprintMultiHudLayout *jfgSprintGetMultiHudLayouts(void) {
    const void *raw = &gMod031_sprintinit_data_2;
    return raw;
}

static inline const JfgSprintSplitHudLayout *jfgSprintGetSplitHudWide(s32 player_idx) {
    /* Table at gMod031_sprintinit_data_2 + 0x70 (0x8107B078). */
    const u8 *base = (const u8 *)(const void *)&gMod031_sprintinit_data_2;
    const JfgSprintSplitHudLayout * const *table = (const JfgSprintSplitHudLayout * const *)(const void *)(base + 0x70);
    return table[player_idx];
}

static inline const JfgSprintSplitHudLayout *jfgSprintGetSplitHudNormal(s32 player_idx) {
    /* Table at gMod031_sprintinit_data_2 + 0x98 (0x8107B0A0). */
    const u8 *base = (const u8 *)(const void *)&gMod031_sprintinit_data_2;
    const JfgSprintSplitHudLayout * const *table = (const JfgSprintSplitHudLayout * const *)(const void *)(base + 0x98);
    return table[player_idx];
}

static inline BytePtr *jfgSprintGetTileDesc(s32 *slot) {
    OpaquePtr raw = slot;
    return raw;
}

static inline BytePtr *jfgSprintGetPickupTile(u8 pickup_type) {
    /* Table at gMod031_sprintinit_data_11 + 0x18 (0x8107B18C). */
    const u8 *base = (const u8 *)(const void *)&gMod031_sprintinit_data_11;
    BytePtr * const *table = (BytePtr * const *)(const void *)(base + 0x18);
    return table[pickup_type];
}

static inline BytePtr *jfgSprintGetRankTile(u8 rank) {
    BytePtr * const *table = (BytePtr * const *)(const void *)&gMod031_sprintinit_data_12;
    return table[rank];
}

static inline BytePtr *jfgSprintGetCountdownTile(s32 index) {
    BytePtr * const *table = (BytePtr * const *)(const void *)&gMod031_sprintinit_data_14;
    return table[index];
}

static inline const char *jfgSprintGetPlaceName(u8 place_idx) {
    const char * const *table = (const char * const *)(const void *)&gMod031_sprintinit_data_13;
    return table[place_idx];
}

static inline const char *jfgSprintGetPlaceNameRev(u8 finish_place) {
    /* Reverse-ordered 4-entry place name table at gMod031_sprintinit_data_13 + 0x10 (0x8107B1B8..0x8107B1C4). */
    const u8 *base = (const u8 *)(const void *)&gMod031_sprintinit_data_13;
    const char * const *table = (const char * const *)(const void *)(base + 0x10);
    return table[4 - (s32)finish_place];
}

static inline const char *jfgSprintGetStr(const s32 *sym) {
    return (const char *)(const void *)sym;
}

static inline const char *jfgSprintGetStrOffset(const s32 *sym, s32 byte_offset) {
    return ((const char *)(const void *)sym) + byte_offset;
}

static inline const char *jfgSprintGetFrontTextEntry(s32 byte_offset) {
    return (const char *)(intptr_t)front_text[byte_offset / 4];
}

static inline void jfgSprintLoadInstrumentTex(s32 *slot, s32 tex_id) {
    *slot = (s32)(intptr_t)texLoadTexture(tex_id);
}

static inline void jfgSprintFreeInstrumentTex(s32 *slot) {
    texFreeTexture((OpaquePtr)(intptr_t)*slot);
    *slot = 0;
}

static inline s32 jfgSprintF32AsS32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline void jfgSprintTuneFadeScaled(f32 fade_seconds, s32 target_volume) {
    /* TODO: binary passes (f32 fade_seconds, s32 target_volume) in $f12/$a1; game_api.h types amTuneSetFadeScaled(s32). */
    (void)fade_seconds;
    amTuneSetFadeScaled(target_volume);
}

static inline void jfgSprintDrawRect(BytePtr *dl, s16 x0, s16 y0, s32 x1, s32 y1) {
    /* TODO: binary passes BytePtr *dl in $a0 and 6th arg 0xA0; game_api.h types frontDrawRectangle(s16, s16, s16, s32, s32). */
    frontDrawRectangle((s16)(intptr_t)dl, x0, y0, x1, y1);
}

static inline void jfgSprintDrawRectangles(BytePtr *dl, s32 count, JfgSprintHudRect *rects, s32 flags) {
    /* TODO: binary passes s32 count in $a1; game_api.h types frontDrawRectangles(..., s16 *, ...). */
    frontDrawRectangles(dl, (s16 *)(intptr_t)count, rects, flags);
}

static inline void jfgSprintDrawGlowingText(
    BytePtr *dl, s32 x, s32 y, const char *text, s32 align, s32 r, s32 g, s32 b, s32 a, s32 alpha
) {
    drawGlowingText((s32)(intptr_t)dl, x, y, (s32)(intptr_t)text, align, r, g, b, a, alpha);
}

static inline void jfgSprintPrintXY(BytePtr *dl, s32 x, s32 y, const char *text, s32 align) {
    /* TODO: binary passes BytePtr *dl and 5th arg align to fontPrintXY; game_api.h types fontPrintXY(s16, s32, s32, s32). */
    (void)align;
    fontPrintXY((s16)(intptr_t)dl, x, y, (s32)(intptr_t)text);
}

static inline void jfgSprintScreenEffect(BytePtr *dl, s32 *screen, s32 w, s32 h, u32 rgba_color) {
    fxScreenEffect(dl, (s32)(intptr_t)screen, w, h, 0, 0, w, h, (s32 *)(uintptr_t)rgba_color);
}

#endif /* SUBSYSTEMS_WAVE5_MODS_SMALL_B13_H */
