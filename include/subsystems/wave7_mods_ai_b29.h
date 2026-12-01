#ifndef SUBSYSTEMS_WAVE7_MODS_AI_B29_H
#define SUBSYSTEMS_WAVE7_MODS_AI_B29_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI helpers for
 * src/game/modules/ai/mod_ai_9.c and
 * src/game/modules/ai/mod_ai_9_ext.c (batch wave7_mods_ai_b29).
 */

/* N64 KSEG0 address offset for RDP/RSP command encoding. */
#define JFG_N64_KSEG0_BASE              0x80000000U
#define JFG_GFX_SEG_ADDR_MASK           0x00FFFFFFU

/* Squad module / AI target / region constants (mod_ai_9.c). */
#define JFG_SQUAD_TARGET_OBJ_TYPE       0x9B
#define JFG_SQUAD_TARGET_MAX_COUNT      0x20
#define JFG_SQUAD_EVENT_COUNT           16
#define JFG_SQUAD_PANIC_COOLDOWN_MAX    10U
#define JFG_SQUAD_DISGUISE_ALERT_MODE   3U
#define JFG_SQUAD_DISGUISE_ALERT_TICKS  0x0AU
#define JFG_SQUAD_MODULE_FLAG_FOOD      0x04
#define JFG_SQUAD_MODULE_FLAG_TARGETS   0x10
#define JFG_SQUAD_CHANGE_LVL_FLAGS      0x10

#define JFG_SQUAD_SAVE_MISSION_TYPE     0x0C
#define JFG_SQUAD_SAVE_MISSION_ID       0x0E
#define JFG_SQUAD_SAVE_FLAG_MASK        0x10U

#define JFG_SQUAD_LOW_MEM_MIN_STATUS    2U
#define JFG_SQUAD_LOW_MEM_MAX_STATUS    5U
#define JFG_SQUAD_LOW_MEM_NEW_STATUS    9U
#define JFG_SQUAD_LOW_MEM_NEW_TIMER     10
#define JFG_SQUAD_LOW_MEM_STATE_MASK    0x03U
#define JFG_SQUAD_LOW_MEM_STATE_BUSY    0x08U

#define JFG_JUNCTION_SLOT_COUNT         4
#define JFG_JUNCTION_FLAG_INIT          1U

#define JFG_REGION_MIN_VERTICES         3U

/* Clone shadow display list constants (mod_ai_9_ext.c). */
#define JFG_CLONE_TASK_LIMIT            0x0F
#define JFG_CLONE_OWNER_MODE_EXTRA      0x33
#define JFG_CLONE_TRACE_LINE_START      0x25D
#define JFG_CLONE_TRACE_LINE_END        0x2A7
#define JFG_CLONE_MTX_STRIDE            0x40

#define JFG_CLONE_CMD_OTHERMODE_H       0xBA001402U
#define JFG_CLONE_ARG_OTHERMODE_H       0x00300000U
#define JFG_CLONE_CMD_SETCIMG_I8_64     0xFF88003FU
#define JFG_CLONE_CMD_SETFILLCOLOR      0xF7000000U
#define JFG_CLONE_CMD_SETSCISSOR        0xED000000U
#define JFG_CLONE_ARG_SCISSOR_64X64     0x00100100U
#define JFG_CLONE_CMD_FILLRECT_64X64    0xF60FC0FCU
#define JFG_CLONE_CMD_CLEARGEOMMODE     0xB6000000U
#define JFG_CLONE_ARG_CLEARGEOMMODE     0x001F3204U
#define JFG_CLONE_CMD_TEXTURE_OFF       0xBB000000U
#define JFG_CLONE_CMD_MOVEWORD_NUMLIGHT 0xBC000002U
#define JFG_CLONE_CMD_MOVEMEM_VIEWPORT  0x03800010U
#define JFG_CLONE_CMD_MOVEWORD_CLIP_04  0xBC000404U
#define JFG_CLONE_CMD_MOVEWORD_CLIP_0C  0xBC000C04U
#define JFG_CLONE_CMD_MOVEWORD_CLIP_14  0xBC001404U
#define JFG_CLONE_CMD_MOVEWORD_CLIP_1C  0xBC001C04U
#define JFG_CLONE_ARG_CLIP_POS          2U
#define JFG_CLONE_ARG_CLIP_NEG          0x0000FFFEU
#define JFG_CLONE_CMD_SETSCISSOR_INNER  0xED004004U
#define JFG_CLONE_ARG_SCISSOR_INNER     0x000FC0FCU
#define JFG_CLONE_CMD_SETPRIMCOLOR      0xFA000000U
#define JFG_CLONE_CMD_SETENVCOLOR       0xFB000000U
#define JFG_CLONE_CMD_MTX_MAIN          0x01000040U
#define JFG_CLONE_CMD_MTX_EXTRA         0x01010040U
#define JFG_CLONE_CMD_VTX_OR_LINK       0xBF000000U
#define JFG_CLONE_CMD_TEX_OFFSETS       0x02000050U
#define JFG_CLONE_CMD_DL                0x06000000U
#define JFG_CLONE_CMD_RDPFULLSYNC       0xE9000000U
#define JFG_CLONE_CMD_ENDDL             0xB8000000U
#define JFG_CLONE_ANGLE_QUARTER_TURN    0x4000

/* 52-byte patrol node entry in PatrolNodes. */
typedef struct JfgPatrolNodeB29 {
    Vec3f pos;                  /* 0x00..0x0B */
    u8 reserved_0C[0x04];       /* 0x0C..0x0F */
    u32 attach_obj_word;        /* 0x10 */
    u8 reserved_14[0x20];       /* 0x14..0x33 */
} JfgPatrolNodeB29;

STATIC_ASSERT(sizeof(JfgPatrolNodeB29) == 0x34, "JfgPatrolNodeB29 must be 52 bytes");
STATIC_ASSERT(offsetof(JfgPatrolNodeB29, attach_obj_word) == 0x10, "JfgPatrolNodeB29.attach_obj_word mismatch");

/* 16-byte AI event entry in gMod003_squadstidyeventlist_bss_28[16]. */
typedef struct JfgSquadEventEntryB29 {
    u8 reserved_00[0x08];       /* 0x00..0x07 */
    u8 active;                  /* 0x08 */
    u8 reserved_09[0x07];       /* 0x09..0x0F */
} JfgSquadEventEntryB29;

STATIC_ASSERT(sizeof(JfgSquadEventEntryB29) == 0x10, "JfgSquadEventEntryB29 must be 16 bytes");
STATIC_ASSERT(offsetof(JfgSquadEventEntryB29, active) == 0x08, "JfgSquadEventEntryB29.active mismatch");

/* Player state slice used in squadsModuleTick. */
typedef struct JfgSquadPlayerStateB29 {
    u8 reserved_00;             /* 0x00 */
    s8 level_entry_01;          /* 0x01 */
    u8 reserved_02[0x187];      /* 0x02..0x188 */
    s8 disguise_189;            /* 0x189 */
} JfgSquadPlayerStateB29;

STATIC_ASSERT(offsetof(JfgSquadPlayerStateB29, level_entry_01) == 0x01, "JfgSquadPlayerStateB29.level_entry_01 mismatch");
STATIC_ASSERT(offsetof(JfgSquadPlayerStateB29, disguise_189) == 0x189, "JfgSquadPlayerStateB29.disguise_189 mismatch");

/* Junction setup descriptor attached at obj->setup_ptr (+0x3C). */
typedef struct JfgJunctionSetup {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    u8 junction_ids[JFG_JUNCTION_SLOT_COUNT]; /* 0x0C..0x0F */
} JfgJunctionSetup;

STATIC_ASSERT(offsetof(JfgJunctionSetup, junction_ids) == 0x0C, "JfgJunctionSetup.junction_ids mismatch");

/* Junction state block attached at obj->state_ptr (+0x68). */
typedef struct JfgJunctionState {
    s16 path_ids[JFG_JUNCTION_SLOT_COUNT];    /* 0x00..0x07 */
    u8 junction_ids[JFG_JUNCTION_SLOT_COUNT]; /* 0x08..0x0B */
    u8 path_nodes[JFG_JUNCTION_SLOT_COUNT];   /* 0x0C..0x0F */
    u8 flags_10;                              /* 0x10 */
} JfgJunctionState;

STATIC_ASSERT(offsetof(JfgJunctionState, junction_ids) == 0x08, "JfgJunctionState.junction_ids mismatch");
STATIC_ASSERT(offsetof(JfgJunctionState, path_nodes) == 0x0C, "JfgJunctionState.path_nodes mismatch");
STATIC_ASSERT(offsetof(JfgJunctionState, flags_10) == 0x10, "JfgJunctionState.flags_10 mismatch");

typedef struct JfgSquadActorB29 JfgSquadActorB29;

/* Squaddie member state slice attached at member->state_ptr (+0x68). */
typedef struct JfgSquadMemberStateB29 {
    union {
        u32 word;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } bytes;
    } flags_00;                             /* 0x00..0x03 */
    u8 reserved_04[0x16];                   /* 0x04..0x19 */
    u8 mission_id_1A;                       /* 0x1A */
    u8 reserved_1B[0x0D];                   /* 0x1B..0x27 */
    JfgSquadActorB29 *next_member_28;       /* 0x28 */
} JfgSquadMemberStateB29;

STATIC_ASSERT(offsetof(JfgSquadMemberStateB29, mission_id_1A) == 0x1A, "JfgSquadMemberStateB29.mission_id_1A mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquadMemberStateB29, next_member_28) == 0x28, "JfgSquadMemberStateB29.next_member_28 mismatch");
#endif

/* Squadron controller state slice attached at squad_obj->state_ptr (+0x68). */
typedef struct JfgSquadronStateB29 {
    u8 reserved_00[0x2E];                   /* 0x00..0x2D */
    s16 timer_2E;                           /* 0x2E */
    u8 status_30;                           /* 0x30 */
    u8 reserved_31[0x27];                   /* 0x31..0x57 */
    JfgSquadActorB29 *member_head_58;       /* 0x58 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_5C[0x19];                   /* 0x5C..0x74 */
#else
    u8 reserved_60[0x15];                   /* 0x60..0x74 */
#endif
    u8 door_id_75;                          /* 0x75 */
} JfgSquadronStateB29;

STATIC_ASSERT(offsetof(JfgSquadronStateB29, timer_2E) == 0x2E, "JfgSquadronStateB29.timer_2E mismatch");
STATIC_ASSERT(offsetof(JfgSquadronStateB29, status_30) == 0x30, "JfgSquadronStateB29.status_30 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquadronStateB29, member_head_58) == 0x58, "JfgSquadronStateB29.member_head_58 mismatch");
STATIC_ASSERT(offsetof(JfgSquadronStateB29, door_id_75) == 0x75, "JfgSquadronStateB29.door_id_75 mismatch");
#endif

/* Shared actor object instance slice used across mod_ai_9.c. */
struct JfgSquadActorB29 {
    u8 reserved_00[0x0C];       /* 0x00..0x0B */
    Vec3f pos;                  /* 0x0C..0x17 */
    u8 reserved_18[0x16];       /* 0x18..0x2D */
    s16 block_id_2E;            /* 0x2E..0x2F */
    u8 reserved_30[0x0C];       /* 0x30..0x3B */
    OpaquePtr setup_3C;         /* 0x3C */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_40[0x08];       /* 0x40..0x47 */
#else
    u8 reserved_48[0x00];       /* 0x48 on 64-bit after alignment */
#endif
    s16 obj_type;               /* 0x48 */
    u8 reserved_4A[0x1E];       /* 0x4A..0x67 */
    OpaquePtr state_ptr;        /* 0x68 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u8 reserved_6C[0x34];       /* 0x6C..0x9F */
#else
    u8 reserved_70[0x30];       /* 0x70..0x9F */
#endif
    u8 queued_for_removal;      /* 0xA0 */
};

STATIC_ASSERT(offsetof(JfgSquadActorB29, pos) == 0x0C, "JfgSquadActorB29.pos mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorB29, block_id_2E) == 0x2E, "JfgSquadActorB29.block_id_2E mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSquadActorB29, setup_3C) == 0x3C, "JfgSquadActorB29.setup_3C mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorB29, obj_type) == 0x48, "JfgSquadActorB29.obj_type mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorB29, state_ptr) == 0x68, "JfgSquadActorB29.state_ptr mismatch");
STATIC_ASSERT(offsetof(JfgSquadActorB29, queued_for_removal) == 0xA0, "JfgSquadActorB29.queued_for_removal mismatch");
#endif

/* 20-byte region polygon edge descriptor. */
typedef struct JfgRegionEdgeB29 {
    f32 x0;                     /* 0x00 */
    f32 z0;                     /* 0x04 */
    f32 x1;                     /* 0x08 */
    f32 z1;                     /* 0x0C */
    u8 edge_idx;                /* 0x10 */
    u8 region_idx;              /* 0x11 */
    u8 reserved_12[2];          /* 0x12..0x13 */
} JfgRegionEdgeB29;

STATIC_ASSERT(sizeof(JfgRegionEdgeB29) == 0x14, "JfgRegionEdgeB29 must be 20 bytes");
STATIC_ASSERT(offsetof(JfgRegionEdgeB29, edge_idx) == 0x10, "JfgRegionEdgeB29.edge_idx mismatch");
STATIC_ASSERT(offsetof(JfgRegionEdgeB29, region_idx) == 0x11, "JfgRegionEdgeB29.region_idx mismatch");

/* Region BSP tree node (branch when is_leaf == 0, leaf when is_leaf != 0). */
typedef struct JfgRegionBspNode {
    union {
        struct {
            struct JfgRegionBspNode *left;  /* 0x00 */
            struct JfgRegionBspNode *right; /* 0x04 */
        } branch;
        struct {
            u16 start_edge;                 /* 0x00 */
            u16 edge_count;                 /* 0x02 */
            u32 reserved_04;                /* 0x04 */
        } leaf;
    } data;
    f32 slope;                              /* 0x08 */
    f32 intercept;                          /* 0x0C */
    u8 is_leaf;                             /* 0x10 */
    u8 reserved_11[3];                      /* 0x11..0x13 */
} JfgRegionBspNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgRegionBspNode) == 0x14, "JfgRegionBspNode must be 20 bytes");
STATIC_ASSERT(offsetof(JfgRegionBspNode, slope) == 0x08, "JfgRegionBspNode.slope mismatch");
STATIC_ASSERT(offsetof(JfgRegionBspNode, intercept) == 0x0C, "JfgRegionBspNode.intercept mismatch");
STATIC_ASSERT(offsetof(JfgRegionBspNode, is_leaf) == 0x10, "JfgRegionBspNode.is_leaf mismatch");
#endif

/* 44-byte AI region descriptor in gMod003_squadstidyeventlist_data_6[]. */
typedef struct JfgRegionB29 {
    u32 vertices_word;          /* 0x00 */
    s32 vertex_count;           /* 0x04 */
    u8 reserved_08[0x10];       /* 0x08..0x17 */
    u32 bsp_root_word;          /* 0x18 */
    u32 edges_word;             /* 0x1C */
    u8 reserved_20[0x0C];       /* 0x20..0x2B */
} JfgRegionB29;

STATIC_ASSERT(sizeof(JfgRegionB29) == 0x2C, "JfgRegionB29 must be 44 bytes");
STATIC_ASSERT(offsetof(JfgRegionB29, vertex_count) == 0x04, "JfgRegionB29.vertex_count mismatch");
STATIC_ASSERT(offsetof(JfgRegionB29, bsp_root_word) == 0x18, "JfgRegionB29.bsp_root_word mismatch");
STATIC_ASSERT(offsetof(JfgRegionB29, edges_word) == 0x1C, "JfgRegionB29.edges_word mismatch");

/* Clone shadow matrix & alpha entry (mod_ai_9_ext.c). */
typedef struct JfgCloneShadowMtxEntry {
    f32 mtx[16];                /* 0x00..0x3F */
    s32 reserved_40;            /* 0x40..0x43 */
    s32 alpha_44;               /* 0x44..0x47 */
} JfgCloneShadowMtxEntry;

STATIC_ASSERT(offsetof(JfgCloneShadowMtxEntry, alpha_44) == 0x44, "JfgCloneShadowMtxEntry.alpha_44 mismatch");

/* Clone shadow model mesh header slice. */
typedef struct JfgCloneShadowModelInfo {
    u8 reserved_00[0x04];       /* 0x00..0x03 */
    u32 vtx_base_04;            /* 0x04..0x07 */
    u8 reserved_08[0x03];       /* 0x08..0x0A */
    s8 lod_idx_0B;              /* 0x0B */
    u8 reserved_0C[0x04];       /* 0x0C..0x0F */
    u32 gfx_offsets_10[1];      /* 0x10.. */
} JfgCloneShadowModelInfo;

STATIC_ASSERT(offsetof(JfgCloneShadowModelInfo, vtx_base_04) == 0x04, "JfgCloneShadowModelInfo.vtx_base_04 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadowModelInfo, lod_idx_0B) == 0x0B, "JfgCloneShadowModelInfo.lod_idx_0B mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadowModelInfo, gfx_offsets_10) == 0x10, "JfgCloneShadowModelInfo.gfx_offsets_10 mismatch");

/* Clone shadow runtime state attached at owner->link_50->shadow_state_1C. */
typedef struct JfgCloneShadowStateB29 {
    u8 reserved_00[0x20];                   /* 0x00..0x1F */
    OpaquePtr tex_buf_aligned_20;           /* 0x20 */
    OpaquePtr tex_alloc_24;                 /* 0x24 */
    OpaquePtr dl_buf_28;                    /* 0x28 */
    OpaquePtr mtx_buf_2C;                   /* 0x2C */
    OpaquePtr dl_end_30;                    /* 0x30 */
    u32 main_gfx_34;                        /* 0x34 */
    u32 extra_gfx_38[10];                   /* 0x38..0x5F */
    JfgCloneShadowModelInfo *model_info_60; /* 0x60 */
    JfgCloneShadowModelInfo *model_alt_64;  /* 0x64 */
#if UINTPTR_MAX <= 0xFFFFFFFFU
    u32 reserved_68;                        /* 0x68..0x6B */
#endif
    f32 base_mtx_6C[16];                    /* 0x6C..0xAB */
    u8 reserved_AC[0x0D];                   /* 0xAC..0xB8 */
    s8 dl_ready_B9;                         /* 0xB9 */
} JfgCloneShadowStateB29;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCloneShadowStateB29, tex_buf_aligned_20) == 0x20, "JfgCloneShadowStateB29.tex_buf_aligned_20 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadowStateB29, dl_buf_28) == 0x28, "JfgCloneShadowStateB29.dl_buf_28 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadowStateB29, mtx_buf_2C) == 0x2C, "JfgCloneShadowStateB29.mtx_buf_2C mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadowStateB29, dl_end_30) == 0x30, "JfgCloneShadowStateB29.dl_end_30 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadowStateB29, main_gfx_34) == 0x34, "JfgCloneShadowStateB29.main_gfx_34 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadowStateB29, extra_gfx_38) == 0x38, "JfgCloneShadowStateB29.extra_gfx_38 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadowStateB29, model_info_60) == 0x60, "JfgCloneShadowStateB29.model_info_60 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadowStateB29, model_alt_64) == 0x64, "JfgCloneShadowStateB29.model_alt_64 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadowStateB29, base_mtx_6C) == 0x6C, "JfgCloneShadowStateB29.base_mtx_6C mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadowStateB29, dl_ready_B9) == 0xB9, "JfgCloneShadowStateB29.dl_ready_B9 mismatch");
#endif

typedef struct JfgCloneShadowOwnerLink {
    u8 reserved_00[0x1C];                   /* 0x00..0x1B */
    JfgCloneShadowStateB29 *shadow_state_1C;/* 0x1C */
} JfgCloneShadowOwnerLink;

typedef struct JfgCloneShadowSubObjB29 {
    u8 reserved_00[0x6C];                   /* 0x00..0x6B */
    JfgCloneShadowModelInfo **model_parts_6C;/* 0x6C */
} JfgCloneShadowSubObjB29;

typedef struct JfgCloneShadowChildListB29 {
    u8 reserved_00[0x04];                   /* 0x00..0x03 */
    JfgCloneShadowSubObjB29 *sub_obj_04;    /* 0x04 */
} JfgCloneShadowChildListB29;

typedef struct JfgCloneShadowOwnerB29 {
    u8 reserved_00[0x48];                   /* 0x00..0x47 */
    s16 mode_48;                            /* 0x48 */
    u8 reserved_4A[0x06];                   /* 0x4A..0x4F */
    JfgCloneShadowOwnerLink *link_50;       /* 0x50 */
    u8 reserved_54[0x0C];                   /* 0x54..0x5F */
    JfgCloneShadowChildListB29 *child_list_60;/* 0x60 */
    u8 reserved_64[0x04];                   /* 0x64..0x67 */
    f32 *extra_mtx_68;                      /* 0x68 */
    u8 reserved_6C[0x20];                   /* 0x6C..0x8B */
    s32 extra_part_idx_8C;                  /* 0x8C */
} JfgCloneShadowOwnerB29;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCloneShadowOwnerB29, mode_48) == 0x48, "JfgCloneShadowOwnerB29.mode_48 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadowOwnerB29, link_50) == 0x50, "JfgCloneShadowOwnerB29.link_50 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadowOwnerB29, child_list_60) == 0x60, "JfgCloneShadowOwnerB29.child_list_60 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadowOwnerB29, extra_mtx_68) == 0x68, "JfgCloneShadowOwnerB29.extra_mtx_68 mismatch");
STATIC_ASSERT(offsetof(JfgCloneShadowOwnerB29, extra_part_idx_8C) == 0x8C, "JfgCloneShadowOwnerB29.extra_part_idx_8C mismatch");
#endif

/* Zero-cast ABI helpers for mod_ai_9.c. */
static inline JfgSquadActorB29 **jfgSquadTargetList(void) {
    OpaquePtr raw = &gMod003_squadstidyeventlist_bss_32;
    return raw;
}

static inline JfgSquadActorB29 **jfgSquadObjList(s32 *start_out, s32 *end_out) {
    OpaquePtr raw = objGetObjList(start_out, end_out);
    return raw;
}

static inline JfgSquadActorB29 **jfgSquadGetSquadronList(s32 *count_out) {
    OpaquePtr raw = squadsGetSquadronList(count_out);
    return raw;
}

static inline JfgSquadActorB29 *jfgSquadGetPlayer(s32 player_idx) {
    return (JfgSquadActorB29 *)(uintptr_t)(u32)objGetPlayerNo(player_idx);
}

static inline JfgPatrolNodeB29 *jfgSquadGetPatrolNodes(void) {
    return PatrolNodes;
}

static inline JfgSquadActorB29 *jfgSquadActorFromWord(u32 word) {
    return (JfgSquadActorB29 *)(uintptr_t)word;
}

static inline JfgSquadEventEntryB29 *jfgSquadGetEventList(void) {
    OpaquePtr raw = &gMod003_squadstidyeventlist_bss_28;
    return raw;
}

static inline u8 *jfgSquadGetTickZeroBytes(void) {
    OpaquePtr raw = &gMod003_squadstidyeventlist_data_10;
    return raw;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_5, _bss_6, _data_7, _bss_52 as s32 instead of u8. */
static inline u8 *jfgSquadLowMemCooldownPtr(void) {
    OpaquePtr raw = &gMod003_squadstidyeventlist_bss_5;
    return raw;
}

static inline u8 *jfgSquadDisguiseTimerPtr(void) {
    OpaquePtr raw = &gMod003_squadstidyeventlist_bss_6;
    return raw;
}

static inline u8 *jfgSquadAlertTimerPtr(void) {
    OpaquePtr raw = &gMod003_squadstidyeventlist_data_7;
    return raw;
}

static inline u8 *jfgSquadHitRegionIdxPtr(void) {
    OpaquePtr raw = &gMod003_squadstidyeventlist_bss_52;
    return raw;
}

/* TODO: trackVisibleBlocks is byte 0 of a 128-byte visibility array in .data. */
static inline u8 *jfgSquadTrackVisibleArray(void) {
    OpaquePtr raw = &trackVisibleBlocks;
    return raw;
}

/* TODO: jfg_overlay_globals.h types gMod003_squadstidyeventlist_bss_43 and _bss_44 as s32 instead of f32. */
static inline f32 *jfgSquadBspSplitXPtr(void) {
    OpaquePtr raw = &gMod003_squadstidyeventlist_bss_43;
    return raw;
}

static inline f32 *jfgSquadBspSplitZPtr(void) {
    OpaquePtr raw = &gMod003_squadstidyeventlist_bss_44;
    return raw;
}

static inline JfgRegionEdgeB29 *jfgSquadCrossRegionEdges(void) {
    return (JfgRegionEdgeB29 *)(uintptr_t)(u32)gMod003_squadstidyeventlist_bss_36;
}

static inline s32 jfgSquadIsValidRegion(const JfgRegionB29 *region) {
    uintptr_t base_addr = (uintptr_t)(u32)gMod003_squadstidyeventlist_data_6;
    uintptr_t reg_addr = (uintptr_t)region;
    s32 region_idx;

    if (reg_addr < base_addr) {
        return 0;
    }
    region_idx = (s32)((u32)(reg_addr - base_addr)) / (s32)sizeof(JfgRegionB29);
    if (region_idx > gMod003_squadstidyeventlist_bss_2) {
        return 0;
    }
    if ((u32)region->vertex_count < JFG_REGION_MIN_VERTICES) {
        return 0;
    }
    return 1;
}

static inline JfgRegionBspNode *jfgSquadRegionBspRoot(const JfgRegionB29 *region) {
    return (JfgRegionBspNode *)(uintptr_t)region->bsp_root_word;
}

static inline JfgRegionEdgeB29 *jfgSquadRegionEdges(const JfgRegionB29 *region) {
    return (JfgRegionEdgeB29 *)(uintptr_t)region->edges_word;
}

/* Zero-cast ABI helpers for mod_ai_9_ext.c. */
/* TODO: jfg_overlay_globals.h types gMod004_clonesetupshadow_data_5 as s32 instead of s8. */
static inline s8 *jfgCloneTaskCountPtr(void) {
    OpaquePtr raw = &gMod004_clonesetupshadow_data_5;
    return raw;
}

static inline OpaquePtr *jfgCloneTaskQueue(void) {
    OpaquePtr raw = &gMod004_clonesetupshadow_bss_4;
    return raw;
}

static inline JfgCloneShadowMtxEntry *jfgCloneGetMtxEntry(BytePtr *mtx_list, s32 idx) {
    OpaquePtr raw = mtx_list[idx];
    return raw;
}

static inline JfgCloneShadowMtxEntry *jfgCloneMtxEntryFromF32(f32 *raw_mtx) {
    OpaquePtr raw = raw_mtx;
    return raw;
}

static inline void jfgCloneRcpTrace(OpaquePtr dl_ptr, const void *label_sym, s32 line_no) {
    diRcpTrace((s32)(intptr_t)dl_ptr, (s32)(intptr_t)label_sym, line_no);
}

static inline s32 jfgCloneOpaqueToWord(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline u32 jfgClonePtrToKseg0Word(OpaquePtr ptr) {
    return (u32)(uintptr_t)ptr + JFG_N64_KSEG0_BASE;
}

static inline u32 jfgCloneWordToKseg0(u32 word) {
    return word + JFG_N64_KSEG0_BASE;
}

static inline u32 jfgCloneData4Addr(void) {
    return (u32)(uintptr_t)&gMod004_clonesetupshadow_data_4;
}

static inline u32 jfgCloneNullTexOffsetsAddr(void) {
    return (u32)(uintptr_t)&NullTextureOffsets;
}

static inline void jfgCloneEmitGfx(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr raw = *dl_cursor;
    JfgGfxCommand *cmd = raw;

    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline OpaquePtr jfgCloneAdvanceBytes(OpaquePtr base, s32 byte_offset) {
    BytePtr ptr = base;
    return ptr + byte_offset;
}

#endif /* SUBSYSTEMS_WAVE7_MODS_AI_B29_H */
