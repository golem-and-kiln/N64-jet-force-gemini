#ifndef SUBSYSTEMS_WAVE4A_PLAYER_B05_H
#define SUBSYSTEMS_WAVE4A_PLAYER_B05_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for:
 *   - src/game/player/player_control.c
 *   - src/game/player/floyd_companion_ops.c
 */

#define JFG_TRACK_POLY_OBJ_FLAG        0x80000000U
#define JFG_HIT_FLAG_INVULNERABLE      0x40000000U
#define JFG_SUBPART_FLAG_SKIP_MASK     0x60000000U
#define JFG_ARMOR_PCT_FULL             100U
#define JFG_ARMOR_FIXED_RECIP_MUL      0xA4U
#define JFG_ARMOR_FIXED_RECIP_SHIFT    14

#define JFG_VOICE_FLAG_INTERRUPT       0x01U
#define JFG_VOICE_SLOT_MASK            0x03
#define JFG_VOICE_NO_PREV_SFX          0x7FFFU
#define JFG_SND_PLAY_PRIORITY_DEFAULT  4U
#define JFG_SQUAD_EVENT_TYPE_VOICE     1U
#define JFG_SQUAD_EVENT_FLAG_DEFAULT   1U

#define JFG_ANIM_CUE_SPEAK             0U
#define JFG_ANIM_CUE_SFX               1U
#define JFG_ANIM_CUE_TABLE_END         (-1)

#define JFG_CAM_WEAPON_SPECIAL_7       7U
#define JFG_CAM_WEAPON_MODE_TURRET     0x20U
#define JFG_CAM_WEAPON_MODE_SNIPER     5U
#define JFG_CAM_WEAPON_MODE_AIM_B      0x0BU
#define JFG_CAM_FLAG_10D_COCKPIT       0x01U
#define JFG_CAM_FLAG_10D_ALT           0x02U

#define JFG_CAM_SMOOTH_DAMP_FACTOR     0.875f
#define JFG_CAM_FLOOR_CLEARANCE        100.0f
#define JFG_CAM_FOLLOW_FOV             60.0f
#define JFG_CAM_FOLLOW_BASE_DIST       150.0f
#define JFG_CAM_FOLLOW_PITCH_PULL      (-105.0f)
#define JFG_CAM_FOLLOW_HEIGHT          60.0f
#define JFG_CAM_ORBIT_TARGET_DIST      120.0f
#define JFG_CAM_ORBIT_TARGET_HEIGHT    50.0f
#define JFG_CAM_ORBIT_LOOK_Y           45.0f
#define JFG_CAM_ORBIT_LOOK_Z           (-80.0f)

/* 10-byte compressed track vertex. */
typedef struct JfgTrackVertex {
    s16 x;
    s16 y;
    s16 z;
    u8 rgba[4]; /* TODO: verify vertex color/metadata bytes 0x06..0x09 */
} JfgTrackVertex;
STATIC_ASSERT(sizeof(JfgTrackVertex) == 0x0A, "JfgTrackVertex must be 10 bytes");

/* 16-byte track triangle descriptor. */
typedef struct JfgTrackTri {
    u8 flags;             /* 0x00: bit (0x04 << edge_idx) sets edge flag */
    u8 vtx_idx[3];        /* 0x01..0x03: vertex indices within group */
    u8 reserved_04[0x0C]; /* TODO: verify triangle plane/material fields 0x04..0x0F */
} JfgTrackTri;
STATIC_ASSERT(sizeof(JfgTrackTri) == 0x10, "JfgTrackTri must be 16 bytes");

/* 16-byte track geometry group header. */
typedef struct JfgTrackGroup {
    u8 reserved_00[6]; /* TODO: verify group header bytes 0x00..0x05 */
    s16 base_vtx;      /* 0x06: base index into block->vertices */
    u8 reserved_08[8]; /* TODO: verify group trailer bytes 0x08..0x0F */
} JfgTrackGroup;
STATIC_ASSERT(sizeof(JfgTrackGroup) == 0x10, "JfgTrackGroup must be 16 bytes");
STATIC_ASSERT(offsetof(JfgTrackGroup, base_vtx) == 0x06, "JfgTrackGroup.base_vtx offset mismatch");

/* Track collision block header referenced by PLlist entries. */
typedef struct JfgTrackBlock {
    JfgTrackVertex *vertices; /* 0x00 */
    JfgTrackTri *tris;        /* 0x04 */
    u8 reserved_08[4];        /* TODO: verify block fields 0x08..0x0B */
    JfgTrackGroup *groups;    /* 0x0C */
    u8 reserved_10[0x10];     /* TODO: verify block fields 0x10..0x1F */
    const u8 *poly_edge_mask; /* 0x20 */
} JfgTrackBlock;
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgTrackBlock, tris) == 0x04, "JfgTrackBlock.tris offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgTrackBlock, groups) == 0x0C, "JfgTrackBlock.groups offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgTrackBlock, poly_edge_mask) == 0x20, "JfgTrackBlock.poly_edge_mask offset mismatch");

/* 48-byte buffered track polygon edge entry in trackEdges. */
typedef struct JfgTrackEdge {
    Vec3f p0;             /* 0x00 */
    Vec3f p1;             /* 0x0C */
    Vec3f dir;            /* 0x18 */
    f32 length;           /* 0x24 */
    JfgTrackBlock *block; /* 0x28 */
    s16 group_idx;        /* 0x2C */
    s16 edge_flag;        /* 0x2E */
} JfgTrackEdge;
STATIC_ASSERT(offsetof(JfgTrackEdge, p1) == 0x0C, "JfgTrackEdge.p1 offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackEdge, dir) == 0x18, "JfgTrackEdge.dir offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackEdge, length) == 0x24, "JfgTrackEdge.length offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgTrackEdge, block) == 0x28, "JfgTrackEdge.block offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgTrackEdge, group_idx) == 0x2C, "JfgTrackEdge.group_idx offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgTrackEdge, edge_flag) == 0x2E, "JfgTrackEdge.edge_flag offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || sizeof(JfgTrackEdge) == 0x30, "JfgTrackEdge must be 48 bytes");

/* Level descriptor slice used by track edge buffering and camera updates. */
typedef struct JfgTrackLevelHeader {
    u8 reserved_00[0xDF];  /* TODO: verify level header bytes 0x00..0xDE */
    u8 skip_cam_offset;    /* 0xDF */
    u8 reserved_E0[0x0C];  /* TODO: verify level header bytes 0xE0..0xEB */
    s16 max_track_edges;   /* 0xEC */
    u8 reserved_EE[0x20];  /* TODO: verify level header bytes 0xEE..0x10D */
    s16 exempt_block_10E;  /* 0x10E */
    s16 exempt_block_110;  /* 0x110 */
} JfgTrackLevelHeader;
STATIC_ASSERT(offsetof(JfgTrackLevelHeader, skip_cam_offset) == 0xDF, "JfgTrackLevelHeader.skip_cam_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackLevelHeader, max_track_edges) == 0xEC, "JfgTrackLevelHeader.max_track_edges offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackLevelHeader, exempt_block_10E) == 0x10E, "JfgTrackLevelHeader.exempt_block_10E offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackLevelHeader, exempt_block_110) == 0x110, "JfgTrackLevelHeader.exempt_block_110 offset mismatch");

/* 52-byte damageable subpart entry referenced by JfgDamageHitState.subparts. */
typedef struct JfgDamageSubpart {
    u8 reserved_00[0x2C]; /* TODO: verify subpart fields 0x00..0x2B */
    s16 damage_accum;     /* 0x2C */
    u8 reserved_2E;       /* 0x2E */
    u8 armor_pct;         /* 0x2F */
    s32 flags;            /* 0x30 */
} JfgDamageSubpart;
STATIC_ASSERT(sizeof(JfgDamageSubpart) == 0x34, "JfgDamageSubpart must be 52 bytes");
STATIC_ASSERT(offsetof(JfgDamageSubpart, damage_accum) == 0x2C, "JfgDamageSubpart.damage_accum offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageSubpart, armor_pct) == 0x2F, "JfgDamageSubpart.armor_pct offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageSubpart, flags) == 0x30, "JfgDamageSubpart.flags offset mismatch");

/* Hit/damage state passed to player_helper_25. */
typedef struct JfgDamageHitState {
    u8 reserved_00[6];          /* TODO: verify hit state fields 0x00..0x05 */
    s16 health;                 /* 0x06 */
    s32 flags_08;               /* 0x08 */
    u8 reserved_0C[0x20];       /* TODO: verify hit state fields 0x0C..0x2B */
    s16 damage_accum;           /* 0x2C */
    u8 reserved_2E;             /* 0x2E */
    u8 armor_pct;               /* 0x2F */
    u8 reserved_30;             /* 0x30 */
    s8 last_hit_part;           /* 0x31 */
    s16 subpart_count;          /* 0x32 */
    u8 reserved_34[0x0C];       /* TODO: verify hit state fields 0x34..0x3F */
    JfgDamageSubpart *subparts; /* 0x40 */
} JfgDamageHitState;
STATIC_ASSERT(offsetof(JfgDamageHitState, health) == 0x06, "JfgDamageHitState.health offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageHitState, flags_08) == 0x08, "JfgDamageHitState.flags_08 offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageHitState, damage_accum) == 0x2C, "JfgDamageHitState.damage_accum offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageHitState, armor_pct) == 0x2F, "JfgDamageHitState.armor_pct offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageHitState, last_hit_part) == 0x31, "JfgDamageHitState.last_hit_part offset mismatch");
STATIC_ASSERT(offsetof(JfgDamageHitState, subpart_count) == 0x32, "JfgDamageHitState.subpart_count offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgDamageHitState, subparts) == 0x40, "JfgDamageHitState.subparts offset mismatch");

/* Model instance slice holding local-space AABB bounds at +0x8C. */
typedef struct JfgObbModelInst {
    u8 reserved_00[0x8C]; /* TODO: verify model instance header 0x00..0x8B */
    Vec3s min_bounds;     /* 0x8C */
    Vec3s max_bounds;     /* 0x92 */
} JfgObbModelInst;
STATIC_ASSERT(offsetof(JfgObbModelInst, min_bounds) == 0x8C, "JfgObbModelInst.min_bounds offset mismatch");
STATIC_ASSERT(offsetof(JfgObbModelInst, max_bounds) == 0x92, "JfgObbModelInst.max_bounds offset mismatch");

/* Blast sphere descriptor passed to player_helper_26. */
typedef struct JfgBlastSphere {
    Vec3f pos;  /* 0x00 */
    f32 radius; /* 0x0C */
} JfgBlastSphere;
STATIC_ASSERT(offsetof(JfgBlastSphere, radius) == 0x0C, "JfgBlastSphere.radius offset mismatch");

/* Character sound/voice state pointed to by actor->char_state (+0x68). */
typedef struct JfgCharSpeakState {
    u8 reserved_00;       /* 0x00 */
    s8 char_slot;         /* 0x01 */
    u8 reserved_02[0x5E]; /* TODO: verify character state fields 0x02..0x5F */
    f32 surface_depth;    /* 0x60 */
    u8 reserved_64[0x54]; /* TODO: verify character state fields 0x64..0xB7 */
    u16 last_speak_sfx;   /* 0xB8 */
    u8 reserved_BA[2];    /* 0xBA..0xBB */
    s32 speak_snd_handle; /* 0xBC */
} JfgCharSpeakState;
STATIC_ASSERT(offsetof(JfgCharSpeakState, char_slot) == 0x01, "JfgCharSpeakState.char_slot offset mismatch");
STATIC_ASSERT(offsetof(JfgCharSpeakState, surface_depth) == 0x60, "JfgCharSpeakState.surface_depth offset mismatch");
STATIC_ASSERT(offsetof(JfgCharSpeakState, last_speak_sfx) == 0xB8, "JfgCharSpeakState.last_speak_sfx offset mismatch");
STATIC_ASSERT(offsetof(JfgCharSpeakState, speak_snd_handle) == 0xBC, "JfgCharSpeakState.speak_snd_handle offset mismatch");

/* 8-byte voice/SFX table entry starting at gEngineDataVar_127. */
typedef struct JfgCharVoiceEntry {
    u8 count;             /* 0x00 */
    u8 flags;             /* 0x01 */
    u8 pad_02[2];         /* 0x02..0x03 */
    const s16 *sfx_table; /* 0x04 */
} JfgCharVoiceEntry;
STATIC_ASSERT(offsetof(JfgCharVoiceEntry, flags) == 0x01, "JfgCharVoiceEntry.flags offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgCharVoiceEntry, sfx_table) == 0x04, "JfgCharVoiceEntry.sfx_table offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || sizeof(JfgCharVoiceEntry) == 0x08, "JfgCharVoiceEntry must be 8 bytes");

/* 8-byte animation phase sound cue entry. */
typedef struct JfgCharAnimCue {
    f32 phase;       /* 0x00 */
    u8 action;       /* 0x04 */
    u8 sfx_category; /* 0x05 */
    u8 pad_06[2];    /* 0x06..0x07 */
} JfgCharAnimCue;
STATIC_ASSERT(sizeof(JfgCharAnimCue) == 0x08, "JfgCharAnimCue must be 8 bytes");

/* 12-byte animation cue group entry (terminated by anim_id == -1). */
typedef struct JfgCharAnimCueGroup {
    s8 anim_id;                 /* 0x00 */
    u8 pad_01[3];               /* 0x01..0x03 */
    const JfgCharAnimCue *cues; /* 0x04 */
    u8 cue_count;               /* 0x08 */
    u8 pad_09[3];               /* 0x09..0x0B */
} JfgCharAnimCueGroup;
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgCharAnimCueGroup, cues) == 0x04, "JfgCharAnimCueGroup.cues offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgCharAnimCueGroup, cue_count) == 0x08, "JfgCharAnimCueGroup.cue_count offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || sizeof(JfgCharAnimCueGroup) == 0x0C, "JfgCharAnimCueGroup must be 12 bytes");

/* Attachment sub-object storing relative camera offset at +0x10. */
typedef struct JfgCamRelativeAttachment {
    u8 reserved_00[0x10]; /* TODO: verify attachment fields 0x00..0x0F */
    Vec3f rel_pos;        /* 0x10 */
} JfgCamRelativeAttachment;
STATIC_ASSERT(offsetof(JfgCamRelativeAttachment, rel_pos) == 0x10, "JfgCamRelativeAttachment.rel_pos offset mismatch");

/* Actor object slice shared across companion sound, OBB blast, and camera routines. */
typedef struct JfgPlayerCamActor {
    s16 rot_x;                              /* 0x00 */
    s16 rot_y;                              /* 0x02 */
    s16 rot_z;                              /* 0x04 */
    s16 flags_06;                           /* 0x06 */
    f32 scale;                              /* 0x08 */
    Vec3f pos;                              /* 0x0C */
    u8 reserved_18[4];                      /* 0x18..0x1B */
    f32 vel_x;                              /* 0x1C */
    f32 vel_y;                              /* 0x20 */
    f32 vel_z;                              /* 0x24 */
    f32 anim_phase;                         /* 0x28 */
    u8 reserved_2C[0x0E];                   /* TODO: verify actor fields 0x2C..0x39 */
    s8 model_lod_idx;                       /* 0x3A */
    s8 anim_id;                             /* 0x3B */
    u8 reserved_3C[0x18];                   /* TODO: verify actor fields 0x3C..0x53 */
    JfgCamRelativeAttachment *attached_obj; /* 0x54 */
    u8 reserved_58[0x10];                   /* TODO: verify actor fields 0x58..0x67 */
    JfgCharSpeakState *char_state;          /* 0x68 */
    JfgObbModelInst **model_insts;          /* 0x6C */
} JfgPlayerCamActor;
STATIC_ASSERT(offsetof(JfgPlayerCamActor, scale) == 0x08, "JfgPlayerCamActor.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamActor, pos) == 0x0C, "JfgPlayerCamActor.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamActor, vel_x) == 0x1C, "JfgPlayerCamActor.vel_x offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamActor, vel_z) == 0x24, "JfgPlayerCamActor.vel_z offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamActor, anim_phase) == 0x28, "JfgPlayerCamActor.anim_phase offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamActor, model_lod_idx) == 0x3A, "JfgPlayerCamActor.model_lod_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamActor, anim_id) == 0x3B, "JfgPlayerCamActor.anim_id offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgPlayerCamActor, attached_obj) == 0x54, "JfgPlayerCamActor.attached_obj offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgPlayerCamActor, char_state) == 0x68, "JfgPlayerCamActor.char_state offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgPlayerCamActor, model_insts) == 0x6C, "JfgPlayerCamActor.model_insts offset mismatch");

/* Player camera/weapon control block passed to player_helper_27..29. */
typedef struct JfgPlayerCamControl {
    s8 player_id;          /* 0x00 */
    s8 char_slot;          /* 0x01 */
    u8 reserved_02[0x102]; /* TODO: verify player control fields 0x02..0x103 */
    s16 orbit_yaw_104;     /* 0x104 */
    u8 reserved_106[4];    /* 0x106..0x109 */
    s16 state_10A;         /* 0x10A */
    u8 reserved_10C;       /* 0x10C */
    u8 cam_flags_10D;      /* 0x10D */
    u8 reserved_10E[0x80]; /* TODO: verify player control fields 0x10E..0x18D */
    u8 flag_18E;           /* 0x18E */
    u8 reserved_18F[9];    /* 0x18F..0x197 */
    u8 flag_198;           /* 0x198 */
    u8 reserved_199[4];    /* 0x199..0x19C */
    u8 flag_19D;           /* 0x19D */
    u8 reserved_19E;       /* 0x19E */
    u8 flag_19F;           /* 0x19F */
    u8 reserved_1A0[0x42]; /* TODO: verify player control fields 0x1A0..0x1E1 */
    s16 cam_pitch_1E2;     /* 0x1E2 */
    u8 reserved_1E4[0x15]; /* 0x1E4..0x1F8 */
    u8 flag_1F9;           /* 0x1F9 */
    u8 flag_1FA;           /* 0x1FA */
    u8 reserved_1FB;       /* 0x1FB */
    s16 cam_spring_1FC;    /* 0x1FC */
    u8 reserved_1FE[0x36A];/* TODO: verify player control fields 0x1FE..0x567 */
    u8 weapon_mode_568;    /* 0x568 */
    u8 reserved_569[0x0B]; /* 0x569..0x573 */
    u8 smooth_cam;         /* 0x574 */
    u8 reserved_575[0x4B]; /* TODO: verify player control fields 0x575..0x5BF */
    s32 cam_override_5C0;  /* 0x5C0 */
} JfgPlayerCamControl;
STATIC_ASSERT(offsetof(JfgPlayerCamControl, orbit_yaw_104) == 0x104, "JfgPlayerCamControl.orbit_yaw_104 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamControl, state_10A) == 0x10A, "JfgPlayerCamControl.state_10A offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamControl, cam_flags_10D) == 0x10D, "JfgPlayerCamControl.cam_flags_10D offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamControl, flag_18E) == 0x18E, "JfgPlayerCamControl.flag_18E offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamControl, flag_198) == 0x198, "JfgPlayerCamControl.flag_198 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamControl, flag_19D) == 0x19D, "JfgPlayerCamControl.flag_19D offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamControl, flag_19F) == 0x19F, "JfgPlayerCamControl.flag_19F offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamControl, cam_pitch_1E2) == 0x1E2, "JfgPlayerCamControl.cam_pitch_1E2 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamControl, flag_1F9) == 0x1F9, "JfgPlayerCamControl.flag_1F9 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamControl, flag_1FA) == 0x1FA, "JfgPlayerCamControl.flag_1FA offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamControl, cam_spring_1FC) == 0x1FC, "JfgPlayerCamControl.cam_spring_1FC offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamControl, weapon_mode_568) == 0x568, "JfgPlayerCamControl.weapon_mode_568 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamControl, smooth_cam) == 0x574, "JfgPlayerCamControl.smooth_cam offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerCamControl, cam_override_5C0) == 0x5C0, "JfgPlayerCamControl.cam_override_5C0 offset mismatch");

/* Character runtime info slice returned by mainGetGameCharacter(). */
typedef struct JfgCharWeaponInfo {
    u8 reserved_00[0x70]; /* TODO: verify character runtime fields 0x00..0x6F */
    u8 weapon_id;         /* 0x70 */
} JfgCharWeaponInfo;
STATIC_ASSERT(offsetof(JfgCharWeaponInfo, weapon_id) == 0x70, "JfgCharWeaponInfo.weapon_id offset mismatch");

/* Active camera object pointed to by controlcam. */
typedef struct JfgCamControlObj {
    s16 rot_x;         /* 0x00 */
    s16 rot_y;         /* 0x02 */
    s16 rot_z;         /* 0x04 */
    u8 reserved_06[6]; /* 0x06..0x0B */
    Vec3f pos;         /* 0x0C */
    u8 reserved_18[0x26];
    s16 block_3E;      /* 0x3E */
} JfgCamControlObj;
STATIC_ASSERT(offsetof(JfgCamControlObj, pos) == 0x0C, "JfgCamControlObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgCamControlObj, block_3E) == 0x3E, "JfgCamControlObj.block_3E offset mismatch");

/* Camera properties slice returned by camGetPtr(). */
typedef struct JfgCamPtrInfo {
    u8 reserved_00[0x2C]; /* TODO: verify camera ptr fields 0x00..0x2B */
    f32 fov;              /* 0x2C */
} JfgCamPtrInfo;
STATIC_ASSERT(offsetof(JfgCamPtrInfo, fov) == 0x2C, "JfgCamPtrInfo.fov offset mismatch");

/* Track header slice returned by trackGetTrack(). */
typedef struct JfgTrackHeaderInfo {
    u8 reserved_00[0x24]; /* TODO: verify track header fields 0x00..0x23 */
    s16 min_y;            /* 0x24 */
} JfgTrackHeaderInfo;
STATIC_ASSERT(offsetof(JfgTrackHeaderInfo, min_y) == 0x24, "JfgTrackHeaderInfo.min_y offset mismatch");

/* Zero-cast inline adapters for engine globals and ABI mismatches. */
static inline JfgTrackEdge *jfgGetTrackEdges(void) {
    OpaquePtr raw = trackEdges;
    return raw;
}

static inline const s32 *jfgGetPLlist(void) {
    OpaquePtr raw = PLlist;
    return raw;
}

static inline const s16 *jfgGetPLgrps(void) {
    return (const s16 *)(uintptr_t)PLgrps;
}

static inline const s16 *jfgGetPLpolys(void) {
    OpaquePtr raw = PLpolys;
    return raw;
}

static inline JfgTrackBlock *jfgDecodeTrackBlock(s32 encoded_entry) {
    return (JfgTrackBlock *)(uintptr_t)((u32)encoded_entry | JFG_TRACK_POLY_OBJ_FLAG);
}

static inline const JfgTrackLevelHeader *jfgGetGlobalLevel(void) {
    return (const JfgTrackLevelHeader *)(uintptr_t)level;
}

static inline const JfgTrackLevelHeader *jfgGetActiveLevel(void) {
    OpaquePtr raw = levelGetLevel();
    return raw;
}

static inline JfgCamControlObj *jfgGetControlCamObj(void) {
    return (JfgCamControlObj *)(uintptr_t)controlcam;
}

static inline OpaquePtr jfgGetControlCamOpaque(void) {
    return (OpaquePtr)(uintptr_t)controlcam;
}

static inline JfgTrackHeaderInfo *jfgGetTrackHeader(void) {
    OpaquePtr raw = trackGetTrack();
    return raw;
}

static inline JfgCharVoiceEntry *jfgGetCharVoiceTable(void) {
    OpaquePtr raw = &gEngineDataVar_127;
    return raw;
}

static inline const s16 *jfgGetVoiceSfxArray(s32 *sym_addr) {
    OpaquePtr raw = sym_addr;
    return raw;
}

static inline const JfgCharAnimCueGroup *const *jfgGetCharAnimCueTable(void) {
    OpaquePtr raw = &gEngineDataVar_129;
    return raw;
}

static inline s32 jfgF32ToS32Bits(f32 val) {
    s32 bits = 0;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline s32 jfgOpaqueToS32Addr(OpaquePtr ptr) {
    return (s32)(uintptr_t)ptr;
}

static inline s32 jfgEncodeEventObj(OpaquePtr obj) {
    return (s32)(uintptr_t)obj + 1;
}

static inline void jfgInvokeCamTrapTwoArg(OpaquePtr arg0, s32 dt_ticks) {
    TrapDanglingJump(arg0, (s32 *)(intptr_t)dt_ticks, 0.0f);
}

static inline void jfgInvokeCamTrapThreeArg(OpaquePtr arg0, OpaquePtr arg1, s32 dt_ticks) {
    TrapDanglingJump(arg0, (s32 *)arg1, (f32)dt_ticks);
}

static inline void jfgInvokeCamTrapOverride(OpaquePtr cam_obj, s32 override_val, s32 dt_ticks) {
    TrapDanglingJump(cam_obj, (s32 *)(intptr_t)override_val, (f32)dt_ticks);
}

/*
 * pointListRPY in the binary takes 4 args (count, rpy, src, dst) to rotate
 * `count` Vec3f entries by Euler angles `rpy[0..2]`; game_api.h omits src/dst.
 */
static inline void jfgPointListRPY(s32 count, const s16 *rpy, const Vec3f *src, Vec3f *dst) {
    f32 sx;
    f32 cx;
    f32 sy;
    f32 cy;
    f32 sz;
    f32 cz;
    s32 i;

    if (count <= 0) {
        return;
    }

    sx = Sinf((u32)(s32)rpy[0]);
    cx = Cosf((s32)rpy[0]);
    sy = Sinf((u32)(s32)rpy[1]);
    cy = Cosf((s32)rpy[1]);
    sz = Sinf((u32)(s32)rpy[2]);
    cz = Cosf((s32)rpy[2]);

    for (i = 0; i < count; i++) {
        f32 x = src[i].x;
        f32 y = src[i].y;
        f32 z = src[i].z;

        f32 x1 = (x * cz) - (y * sz);
        f32 y1 = (y * cz) + (x * sz);

        f32 y2 = (y1 * cy) - (z * sy);
        f32 z2 = (z * cy) + (y1 * sy);

        dst[i].x = (x1 * cx) + (z2 * sx);
        dst[i].y = y2;
        dst[i].z = (z2 * cx) - (x1 * sx);
    }
}

#endif /* SUBSYSTEMS_WAVE4A_PLAYER_B05_H */
