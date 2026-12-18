#ifndef SUBSYSTEMS_WAVE4B_OBJECTS_B15_H
#define SUBSYSTEMS_WAVE4B_OBJECTS_B15_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_state_ctx.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/objects/props_9.c and src/game/objects/props_9_helpers.c
 * (batch wave4b_objects_b15).
 */

/* Animation sequence pool capacities, ROM file IDs, and bitmasks. */
#define JFG_ANIMSEQ_PATH_COUNT         256
#define JFG_ANIMSEQ_CAMERA_SLOTS       4
#define JFG_ANIMSEQ_SND_SLOTS          16
#define JFG_ANIMSEQ_SCROLL_SLOTS       8
#define JFG_ANIMSEQ_LOCKON_SLOTS       8
#define JFG_ANIMSEQ_LIGHT_SLOTS        3
#define JFG_ANIMSEQ_MM_TAG             0x4080F0FFU
#define JFG_ANIMSEQ_ROM_TABLE_FILE     0x41U
#define JFG_ANIMSEQ_ROM_DATA_FILE      0x42U
#define JFG_ANIMSEQ_GROUP_END          0xFFU
#define JFG_ANIMSEQ_GROUP_INVALID_OFF  0xFFFFFFU

/* Path flags (JfgAnimseqPath.flags_16). */
#define JFG_ANIM_PATH_FLAG_ACTIVE       0x01U
#define JFG_ANIM_PATH_FLAG_CAMERA       0x02U
#define JFG_ANIM_PATH_FLAG_HOLD         0x04U
#define JFG_ANIM_PATH_FLAG_PLAYING_MASK 0x05U
#define JFG_ANIM_PATH_FLAG_LOCKED       0x08U
#define JFG_ANIM_PATH_FLAG_LOOP         0x80U

/* Object / hitbox / texture flags used by animation sequences. */
#define JFG_ANIM_OBJ_FLAG_VISIBLE_BIT2 0x0004
#define JFG_ANIM_OBJ_FLAG_HIDDEN       0x0400
#define JFG_ANIM_HITBOX_FLAG_ACTIVE    0x0001U
#define JFG_ANIM_OBJ_TYPE_TURRET_5F    0x5F
#define JFG_ANIM_OBJ_TYPE_TURRET_96    0x96
#define JFG_ANIM_TEX_MODE_MASK         0xFFF1FFFFU
#define JFG_ANIM_TEX_MODE_1_BIT        0x00080000U
#define JFG_ANIM_TEX_MODE_2_BIT        0x00040000U

/* Command stream constants for animseqUpdate and animseqProcessCommandListStepTail. */
#define JFG_ANIMSEQ_CMD_RETURN_LOOP    10
#define JFG_ANIMSEQ_SYNC_OPCODE        0x7B
#define JFG_ANIMSEQ_PITCH_DEFAULT      0x64U
#define JFG_ANIMSEQ_LEVEL_CURRENT      0xFFFU
#define JFG_ANIMSEQ_LEVEL_SPECIAL_168  0x168U
#define JFG_ANIMSEQ_FRONT_MODE_SPECIAL 0x17
#define JFG_ANIMSEQ_END_LEVEL_TARGET   0xD4
#define JFG_ANIMSEQ_FLAG_END_A         0x5A
#define JFG_ANIMSEQ_FLAG_END_B         0x5B
#define JFG_ANIMSEQ_FLAG_END_C         0x5C

/* Doubly-linked animation path node (44 bytes on 32-bit N64). */
typedef struct JfgAnimseqNode {
    u8 data_00[0x24];              /* 0x00..0x23 */
    struct JfgAnimseqNode *prev;   /* 0x24 */
    struct JfgAnimseqNode *next;   /* 0x28 */
} JfgAnimseqNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgAnimseqNode) == 0x2C, "JfgAnimseqNode must be 44 bytes");
STATIC_ASSERT(offsetof(JfgAnimseqNode, prev) == 0x24, "JfgAnimseqNode.prev offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqNode, next) == 0x28, "JfgAnimseqNode.next offset mismatch");
#endif

/* Hitbox slice toggled by animseq path start/stop/hold/reset. */
typedef struct JfgAnimseqHitbox {
    u8 reserved_00[0x0A];          /* 0x00..0x09 */
    u16 flags_0A;                  /* 0x0A */
} JfgAnimseqHitbox;

STATIC_ASSERT(offsetof(JfgAnimseqHitbox, flags_0A) == 0x0A, "JfgAnimseqHitbox.flags_0A offset mismatch");

/* Object definition slice referenced by JfgAnimseqObj.def (offset 0x40). */
typedef struct JfgAnimseqObjDef {
    u8 reserved_00[0x1F];          /* 0x00..0x1E */
    s8 model_slot_count;           /* 0x1F */
    u8 reserved_20[0x05];          /* 0x20..0x24 */
    s8 attach_count_74;            /* 0x25 */
    u8 attach_count_78;            /* 0x26 */
    u8 reserved_27[0x35];          /* 0x27..0x5B */
    f32 param_5C;                  /* 0x5C */
} JfgAnimseqObjDef;

STATIC_ASSERT(offsetof(JfgAnimseqObjDef, model_slot_count) == 0x1F, "JfgAnimseqObjDef.model_slot_count offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqObjDef, attach_count_74) == 0x25, "JfgAnimseqObjDef.attach_count_74 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqObjDef, attach_count_78) == 0x26, "JfgAnimseqObjDef.attach_count_78 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqObjDef, param_5C) == 0x5C, "JfgAnimseqObjDef.param_5C offset mismatch");

/* Nested state block referenced via JfgAnimseqObjExtra50.sub_1C. */
typedef struct JfgAnimseqSub1C {
    f32 val_00;                    /* 0x00 */
    u8 reserved_04[0x08];          /* 0x04..0x0B */
    u8 flags_0C;                   /* 0x0C */
    s8 sub_0D;                     /* 0x0D */
    u8 reserved_0E[0x9E];          /* 0x0E..0xAB */
    f32 val_AC;                    /* 0xAC */
    u8 reserved_B0[0x0A];          /* 0xB0..0xB9 */
    s8 param_BA;                   /* 0xBA */
} JfgAnimseqSub1C;

STATIC_ASSERT(offsetof(JfgAnimseqSub1C, flags_0C) == 0x0C, "JfgAnimseqSub1C.flags_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqSub1C, sub_0D) == 0x0D, "JfgAnimseqSub1C.sub_0D offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqSub1C, val_AC) == 0xAC, "JfgAnimseqSub1C.val_AC offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqSub1C, param_BA) == 0xBA, "JfgAnimseqSub1C.param_BA offset mismatch");

/* Secondary object controller slice referenced via JfgAnimseqObj.extra_50 (offset 0x50). */
typedef struct JfgAnimseqObjExtra50 {
    f32 val_00;                    /* 0x00 */
    u8 reserved_04[0x08];          /* 0x04..0x0B */
    s8 mode_0C;                    /* 0x0C */
    s8 sub_mode_0D;                /* 0x0D */
    u8 reserved_0E[0x0E];          /* 0x0E..0x1B */
    JfgAnimseqSub1C *sub_1C;       /* 0x1C */
} JfgAnimseqObjExtra50;

STATIC_ASSERT(offsetof(JfgAnimseqObjExtra50, mode_0C) == 0x0C, "JfgAnimseqObjExtra50.mode_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqObjExtra50, sub_mode_0D) == 0x0D, "JfgAnimseqObjExtra50.sub_mode_0D offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimseqObjExtra50, sub_1C) == 0x1C, "JfgAnimseqObjExtra50.sub_1C offset mismatch");
#endif

/* Sub-object animation slot (12 bytes) in JfgAnimseqObj.state_ptr for types 0x5F and 0x96. */
typedef struct JfgAnimseqSubObjEntry {
    OpaquePtr sub_obj_00;              /* 0x00 */
    u8 cur_anim_id;                   /* 0x04 */
    u8 prev_anim_id;                   /* 0x05 */
    s8 target_anim_id;                   /* 0x06 */
    s8 blend_timer;                   /* 0x07 */
    s8 blend_duration;                   /* 0x08 */
    u8 reserved_09[0x03];          /* 0x09..0x0B */
} JfgAnimseqSubObjEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgAnimseqSubObjEntry) == 0x0C, "JfgAnimseqSubObjEntry must be 12 bytes");
#endif

/* Animated texture header slice updated by command 111. */
typedef struct JfgAnimseqTexEntry {
    u8 reserved_00[0x06];          /* 0x00..0x05 */
    s16 flags_06;                  /* 0x06 */
    u8 reserved_08[0x0C];          /* 0x08..0x13 */
    s16 rate_14;                   /* 0x14 */
} JfgAnimseqTexEntry;

STATIC_ASSERT(offsetof(JfgAnimseqTexEntry, flags_06) == 0x06, "JfgAnimseqTexEntry.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqTexEntry, rate_14) == 0x14, "JfgAnimseqTexEntry.rate_14 offset mismatch");

/* 8-byte texture reference slot in JfgAnimseqModelDef.textures_18. */
typedef struct JfgAnimseqTexSlot {
    JfgAnimseqTexEntry *tex;       /* 0x00 */
    u32 reserved_04;               /* 0x04 */
} JfgAnimseqTexSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgAnimseqTexSlot) == 0x08, "JfgAnimseqTexSlot must be 8 bytes");
#endif

/* Model definition slice referenced by JfgAnimseqModelInst.model_def. */
typedef struct JfgAnimseqModelDef {
    u8 reserved_00[0x10];          /* 0x00..0x0F */
    u8 bone_count_10;              /* 0x10 */
    u8 reserved_11[0x07];          /* 0x11..0x17 */
    JfgAnimseqTexSlot *textures_18;/* 0x18 */
} JfgAnimseqModelDef;

STATIC_ASSERT(offsetof(JfgAnimseqModelDef, bone_count_10) == 0x10, "JfgAnimseqModelDef.bone_count_10 offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimseqModelDef, textures_18) == 0x18, "JfgAnimseqModelDef.textures_18 offset mismatch");
#endif

/* 8-byte per-instance bone/material record in JfgAnimseqModelInst.bones_74. */
typedef struct JfgAnimseqBoneInst {
    u32 reserved_00;               /* 0x00 */
    u32 flags_04;                  /* 0x04 */
} JfgAnimseqBoneInst;

STATIC_ASSERT(sizeof(JfgAnimseqBoneInst) == 0x08, "JfgAnimseqBoneInst must be 8 bytes");

/* Model instance slice referenced via JfgAnimseqObj.model_slots[slot]. */
typedef struct JfgAnimseqModelInst {
    JfgAnimseqModelDef *model_def; /* 0x00 */
    u8 reserved_04[0x70];          /* 0x04..0x73 */
    JfgAnimseqBoneInst *bones_74;  /* 0x74 */
} JfgAnimseqModelInst;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimseqModelInst, bones_74) == 0x74, "JfgAnimseqModelInst.bones_74 offset mismatch");
#endif

/* Object instance slice controlled by animation sequences. */
typedef struct JfgAnimseqObj {
    s16 rot_x;                     /* 0x00 */
    s16 rot_y;                     /* 0x02 */
    s16 rot_z;                     /* 0x04 */
    s16 flags_06;                  /* 0x06 */
    f32 scale;                     /* 0x08 */
    Vec3f pos;                     /* 0x0C */
    u8 reserved_18[0x04];          /* 0x18..0x1B */
    Vec3f vel;                     /* 0x1C */
    u8 reserved_28[0x11];          /* 0x28..0x38 */
    s8 prev_anim_id;                   /* 0x39 */
    s8 active_model_slot;          /* 0x3A */
    u8 reserved_3B[0x05];          /* 0x3B..0x3F */
    JfgAnimseqObjDef *def;         /* 0x40 */
    u8 reserved_44[0x04];          /* 0x44..0x47 */
    s16 obj_type;                  /* 0x48 */
    s16 model_id;                  /* 0x4A */
    JfgAnimseqHitbox *hitbox;      /* 0x4C */
    JfgAnimseqObjExtra50 *extra_50;/* 0x50 */
    u8 reserved_54[0x08];          /* 0x54..0x5B */
    s32 has_hitbox;                /* 0x5C */
    u8 reserved_60[0x08];          /* 0x60..0x67 */
    OpaquePtr state_ptr;           /* 0x68 */
    JfgAnimseqModelInst **model_slots; /* 0x6C */
    u8 reserved_70[0x04];          /* 0x70..0x73 */
    OpaquePtr *attach_pts_74;      /* 0x74 */
    OpaquePtr *attach_pts_78;      /* 0x78 */
    u8 reserved_7C[0x08];          /* 0x7C..0x83 */
    u32 flags_84;                  /* 0x84 */
    s32 snd_handle;                /* 0x88 */
    s32 param_8C;                  /* 0x8C */
    u8 reserved_90[0x0F];          /* 0x90..0x9E */
    u8 anim_flags_9F;                   /* 0x9F */
} JfgAnimseqObj;

STATIC_ASSERT(offsetof(JfgAnimseqObj, flags_06) == 0x06, "JfgAnimseqObj.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqObj, pos) == 0x0C, "JfgAnimseqObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqObj, vel) == 0x1C, "JfgAnimseqObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqObj, prev_anim_id) == 0x39, "JfgAnimseqObj.prev_anim_id offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqObj, active_model_slot) == 0x3A, "JfgAnimseqObj.active_model_slot offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAnimseqObj, def) == 0x40, "JfgAnimseqObj.def offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqObj, obj_type) == 0x48, "JfgAnimseqObj.obj_type offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqObj, hitbox) == 0x4C, "JfgAnimseqObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqObj, extra_50) == 0x50, "JfgAnimseqObj.extra_50 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqObj, has_hitbox) == 0x5C, "JfgAnimseqObj.has_hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqObj, state_ptr) == 0x68, "JfgAnimseqObj.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqObj, model_slots) == 0x6C, "JfgAnimseqObj.model_slots offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqObj, attach_pts_74) == 0x74, "JfgAnimseqObj.attach_pts_74 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqObj, attach_pts_78) == 0x78, "JfgAnimseqObj.attach_pts_78 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqObj, flags_84) == 0x84, "JfgAnimseqObj.flags_84 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqObj, snd_handle) == 0x88, "JfgAnimseqObj.snd_handle offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqObj, param_8C) == 0x8C, "JfgAnimseqObj.param_8C offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqObj, anim_flags_9F) == 0x9F, "JfgAnimseqObj.anim_flags_9F offset mismatch");
#endif

/* Animation path header block stored in animpath[id] (52 bytes on 32-bit N64). */
typedef struct JfgAnimseqPath {
    u8 param_00;                   /* 0x00 */
    u8 remaining_nodes;            /* 0x01 */
    s16 param_02;                  /* 0x02 */
    s16 param_04;                  /* 0x04 */
    u8 param_06;                   /* 0x06 */
    u8 param_07;                   /* 0x07 */
    JfgAnimseqObj *obj;            /* 0x08 */
    f32 rate_0C;                   /* 0x0C */
    f32 progress_10;               /* 0x10 */
    u8 cur_06;                     /* 0x14 */
    u8 cur_07;                     /* 0x15 */
    u8 flags_16;                   /* 0x16 */
    u8 node_count;                 /* 0x17 */
    JfgAnimseqNode *cur_node;      /* 0x18 */
    f32 timer_1C;                  /* 0x1C */
    JfgAnimseqNode *nodes;         /* 0x20 */
    u8 prev_anim_id;                   /* 0x24 */
    u8 cur_anim_id;                   /* 0x25 */
    u8 blend_duration;                   /* 0x26 */
    u8 blend_timer;                   /* 0x27 */
    u8 pitch_base;                 /* 0x28 */
    u8 pitch_vel_scale;            /* 0x29 */
    s16 path_state_2A;                  /* 0x2A */
    f32 anim_speed;                  /* 0x2C */
    f32 anim_frame;                  /* 0x30 */
} JfgAnimseqPath;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgAnimseqPath) == 0x34, "JfgAnimseqPath must be 52 bytes");
STATIC_ASSERT(offsetof(JfgAnimseqPath, obj) == 0x08, "JfgAnimseqPath.obj offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqPath, rate_0C) == 0x0C, "JfgAnimseqPath.rate_0C offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqPath, flags_16) == 0x16, "JfgAnimseqPath.flags_16 offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqPath, node_count) == 0x17, "JfgAnimseqPath.node_count offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqPath, nodes) == 0x20, "JfgAnimseqPath.nodes offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqPath, pitch_base) == 0x28, "JfgAnimseqPath.pitch_base offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqPath, pitch_vel_scale) == 0x29, "JfgAnimseqPath.pitch_vel_scale offset mismatch");
STATIC_ASSERT(offsetof(JfgAnimseqPath, anim_frame) == 0x30, "JfgAnimseqPath.anim_frame offset mismatch");
#endif

/* Texture scroller entry in animscroll (20 bytes). */
typedef struct JfgAnimseqScrollSlot {
    s8 tex_idx;                    /* 0x00 */
    u8 reserved_01;                /* 0x01 */
    s16 timer;                     /* 0x02 */
    s32 u_cur;                     /* 0x04 */
    s32 u_step;                    /* 0x08 */
    s32 v_cur;                     /* 0x0C */
    s32 v_step;                    /* 0x10 */
} JfgAnimseqScrollSlot;

STATIC_ASSERT(sizeof(JfgAnimseqScrollSlot) == 0x14, "JfgAnimseqScrollSlot must be 20 bytes");

/* Lock-on slot entry in animlockon (8 bytes). */
typedef struct JfgAnimseqLockonSlot {
    s8 state_00;                   /* 0x00 */
    u8 reserved_01[0x07];          /* 0x01..0x07 */
} JfgAnimseqLockonSlot;

STATIC_ASSERT(sizeof(JfgAnimseqLockonSlot) == 0x08, "JfgAnimseqLockonSlot must be 8 bytes");

/* Light changer slot entry in animlight (64 bytes). */
typedef struct JfgAnimseqLightSlot {
    s32 slot_word_00;                   /* 0x00 */
    u8 reserved_04[0x0C];          /* 0x04..0x0F */
    s32 slot_word_10;                   /* 0x10 */
    u8 reserved_14[0x0C];          /* 0x14..0x1F */
    s32 slot_word_20;                   /* 0x20 */
    u8 reserved_24[0x0C];          /* 0x24..0x2F */
    s32 slot_word_30;                   /* 0x30 */
    u8 reserved_34[0x0C];          /* 0x34..0x3F */
} JfgAnimseqLightSlot;

STATIC_ASSERT(sizeof(JfgAnimseqLightSlot) == 0x40, "JfgAnimseqLightSlot must be 64 bytes");

/* Level header slice read by animseqSetupGroup. */
typedef struct JfgAnimseqLevelHeader {
    u8 reserved_00[0xAC];          /* 0x00..0xAB */
    s8 env_param_AC;               /* 0xAC */
} JfgAnimseqLevelHeader;

STATIC_ASSERT(offsetof(JfgAnimseqLevelHeader, env_param_AC) == 0xAC, "JfgAnimseqLevelHeader.env_param_AC offset mismatch");

/* Zero-cast ABI adapters for game_api.h signatures and BSS arrays. */

static inline JfgAnimseqPath *jfgAnimseqGetPath(s32 path_id) {
    return (JfgAnimseqPath *)(uintptr_t)animpath[path_id & 0xFF];
}

static inline void jfgAnimseqClearPathTable(void) {
    s32 i;
    for (i = 0; i < JFG_ANIMSEQ_PATH_COUNT; i++) {
        animpath[i] = 0U;
    }
}

static inline void jfgAnimseqSetRomTable(u32 *table) {
    gEngineStateVar_576 = (s32)(intptr_t)table;
}

static inline const u32 *jfgAnimseqGetRomTable(void) {
    return (const u32 *)(uintptr_t)(u32)gEngineStateVar_576;
}

static inline void jfgAnimseqClearCameras(void) {
    OpaquePtr raw = &animcamera;
    u32 *slots = raw;
    s32 i;
    for (i = 0; i < JFG_ANIMSEQ_CAMERA_SLOTS; i++) {
        slots[i] = 0U;
    }
}

static inline void jfgAnimseqClearSndSlots(void) {
    OpaquePtr raw = &gEngineStateVar_577;
    s32 *slots = raw;
    s32 i;
    for (i = 0; i < JFG_ANIMSEQ_SND_SLOTS; i++) {
        slots[i] = 0;
    }
}

static inline JfgAnimseqScrollSlot *jfgAnimseqGetScrollSlots(void) {
    OpaquePtr raw = &animscroll;
    return raw;
}

static inline JfgAnimseqLockonSlot *jfgAnimseqGetLockonSlots(void) {
    OpaquePtr raw = &animlockon;
    return raw;
}

static inline JfgAnimseqLightSlot *jfgAnimseqGetLightSlots(void) {
    OpaquePtr raw = &animlight;
    return raw;
}

static inline void jfgAnimseqMmFree(OpaquePtr ptr) {
    /* TODO: binary passes ptr in $a0; game_api.h types mmFree(void). */
    (void)ptr;
    mmFree();
}

static inline void jfgAnimseqPiRomLoadSection(u32 file_id, OpaquePtr dst_buf, u32 rom_offset, s32 size) {
    /* TODO: binary passes (file_id, dst_buf, rom_offset, size); game_api.h types piRomLoadSection(u32, s32, u32 *). */
    (void)size;
    piRomLoadSection(file_id, (s32)(intptr_t)dst_buf, (u32 *)(uintptr_t)rom_offset);
}

static inline s32 *jfgAnimseqGroupAtByteOffset(u32 *base, u32 byte_offset) {
    const u8 *base_bytes = (const u8 *)base;
    OpaquePtr raw = (OpaquePtr)(uintptr_t)(base_bytes + byte_offset);
    return raw;
}

static inline u16 *jfgAnimseqCmdPtrFromU32(u32 ptr_val) {
    return (u16 *)(uintptr_t)ptr_val;
}

static inline const JfgAnimseqLevelHeader *jfgAnimseqGetLevelHeader(void) {
    OpaquePtr raw = levelGetLevel();
    return raw;
}

static inline s32 jfgAnimseqDecodeFrameDelta(const s32 *val_as_ptr) {
    return (s32)(intptr_t)val_as_ptr;
}

static inline OpaquePtr jfgAnimseqS32ToOpaque(s32 handle) {
    return (OpaquePtr)(intptr_t)handle;
}

static inline s32 jfgAnimseqSndPlayXYZ(u16 snd_id, Vec3f pos, u8 unk_flag, s32 *handle_out) {
    /* TODO: binary passes (snd_id, x, y, z, unk_flag, handle_out) as f32 coords; game_api.h types x,z as s32. */
    s32 x_bits = 0;
    s32 z_bits = 0;
    memcpy(&x_bits, &pos.x, sizeof(x_bits));
    memcpy(&z_bits, &pos.z, sizeof(z_bits));
    return amSndPlayXYZ(snd_id, x_bits, pos.y, z_bits, unk_flag, handle_out);
}

static inline void jfgAnimseqTrapUpdatePath(JfgAnimseqPath *path, f32 dt_sec, s32 delta_frames, s32 prev_frames) {
    /* TODO: runlink overlay animseqUpdatePath takes (path, dt_sec, delta_frames, prev_frames);
     * game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    u32 dt_bits = 0U;
    (void)delta_frames;
    (void)prev_frames;
    memcpy(&dt_bits, &dt_sec, sizeof(dt_bits));
    TrapDanglingJump(path, (s32 *)(uintptr_t)dt_bits, 0.0f);
}

static inline void jfgAnimseqTrapInitCaptions(void) {
    /* TODO: runlink overlay animseqInitCaptions takes (void). */
    TrapDanglingJump(NULL, NULL, 0.0f);
}

static inline void jfgAnimseqTrapLockOnUpdate(s32 delta_frames) {
    /* TODO: runlink overlay animseqLockOnUpdate takes (delta_frames). */
    TrapDanglingJump((OpaquePtr)(intptr_t)delta_frames, NULL, 0.0f);
}

static inline void jfgAnimseqTrapUpdateNoisyFade(s32 delta_frames) {
    /* TODO: runlink overlay animseqUpdateNoisyFade takes (delta_frames). */
    TrapDanglingJump((OpaquePtr)(intptr_t)delta_frames, NULL, 0.0f);
}

static inline void jfgAnimseqTrapUpdateLightChangers(s32 delta_frames) {
    /* TODO: runlink overlay animseqUpdateLightChangers takes (delta_frames). */
    TrapDanglingJump((OpaquePtr)(intptr_t)delta_frames, NULL, 0.0f);
}

static inline void jfgAnimseqTrapUpdateCaptions(s32 delta_frames) {
    /* TODO: runlink overlay animseqUpdateCaptions takes (delta_frames). */
    TrapDanglingJump((OpaquePtr)(intptr_t)delta_frames, NULL, 0.0f);
}

static inline void jfgAnimseqTrapReleaseBits(
    u32 arg0, s32 arg1, u32 arg2, u32 arg3,
    u32 arg4, u32 arg5, u32 arg6, u16 arg7, u16 arg8
) {
    /* TODO: runlink overlay animseqReleaseBits takes 9 args; game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)arg5;
    (void)arg6;
    (void)arg7;
    (void)arg8;
    TrapDanglingJump((OpaquePtr)(uintptr_t)arg0, (s32 *)(intptr_t)arg1, 0.0f);
}

static inline void jfgAnimseqTrapStartCaption(
    u16 arg0, s32 arg1, u16 arg2, u16 arg3,
    s32 arg4, u32 arg5, u32 arg6
) {
    /* TODO: runlink overlay animseqStartCaption takes 7 args; game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)arg5;
    (void)arg6;
    TrapDanglingJump((OpaquePtr)(uintptr_t)arg0, (s32 *)(intptr_t)arg1, 0.0f);
}

static inline void jfgAnimseqTrapFireBullet(
    OpaquePtr attach_pt, u32 arg1, s32 arg2, u32 arg3,
    u16 arg4, f32 arg5, s32 flag
) {
    /* TODO: runlink overlay animseqFireBullet takes 7 args; game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    (void)arg3;
    (void)arg4;
    (void)flag;
    TrapDanglingJump(attach_pt, (s32 *)(uintptr_t)arg1, (f32)arg2 + (arg5 * 0.0f));
}

static inline void jfgAnimseqTrapAddChangeLight(
    JfgAnimseqObj *obj, s32 arg1, u32 arg2, u16 arg3,
    u16 arg4, u16 arg5, s32 dur_frames
) {
    /* TODO: runlink overlay animseqAddChangeLight takes 7 args; game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)arg5;
    (void)dur_frames;
    TrapDanglingJump(obj, (s32 *)(intptr_t)arg1, 0.0f);
}

static inline void jfgAnimseqTrapSubtitlesToggle(s32 enable) {
    /* TODO: runlink overlay takes (enable); game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    TrapDanglingJump((OpaquePtr)(intptr_t)enable, NULL, 0.0f);
}

static inline const u8 *jfgAnimseqU16AsBytes(const u16 *words) {
    OpaquePtr raw = (OpaquePtr)(uintptr_t)words;
    return raw;
}

static inline u8 jfgAnimseqGetGameCurrentLevelId(void) {
    const u8 *game_bytes = mainGetGame();
    return game_bytes[1];
}

static inline s32 jfgAnimseqCmdGetStep(const JfgAnimseqProcessCommandListState *st) {
    return st->flow_block;
}

static inline void jfgAnimseqCmdSetStep(JfgAnimseqProcessCommandListState *st, s32 next_step) {
    st->flow_block = next_step;
}

#endif /* SUBSYSTEMS_WAVE4B_OBJECTS_B15_H */
