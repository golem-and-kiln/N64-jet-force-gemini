#ifndef SUBSYSTEMS_WAVE3A_CAM_LVL_B00_H
#define SUBSYSTEMS_WAVE3A_CAM_LVL_B00_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "types/jfg_engine_structs.h"
#include "game_api.h"

/* Camera lens-flare / camlight pool and visibility constants. */
#define JFG_CAMLIGHT_MAX_LIGHTS          50
#define JFG_CAMLIGHT_MAX_VISIBILITY      0x10
#define JFG_CAMLIGHT_SKY_VIS_STEP        8
#define JFG_CAMLIGHT_RAY_VIS_STEP        5
#define JFG_CAMLIGHT_RAY_BUDGET          4
#define JFG_CAMLIGHT_ZB_SIZE             3
#define JFG_CAMLIGHT_SKY_PROJ_DIST       256.0f
#define JFG_CAMLIGHT_VIS_SCALE_INV       0.0625f
#define JFG_CAMLIGHT_DEFAULT_SPRITE_ID   0x49
#define JFG_CAMLIGHT_SPRITE_DRAW_MODE    0x204

/* CamLight slot flag bits. */
#define JFG_CAMLIGHT_FLAG_FLARE_A        0x02U
#define JFG_CAMLIGHT_FLAG_FLARE_B        0x04U
#define JFG_CAMLIGHT_FLAG_SKY            0x20U
#define JFG_CAMLIGHT_FLAG_RAYCAST        0x40U
#define JFG_CAMLIGHT_FLAG_ORIENTED       0x80U

/* CamLight dirty update bits. */
#define JFG_CAMLIGHT_DIRTY_POS           0x01U
#define JFG_CAMLIGHT_DIRTY_DIR           0x02U
#define JFG_CAMLIGHT_DIRTY_ALL           0x03U

/* Limb model and animation event table constants. */
#define JFG_MOD_LIMB_VTX_BATCH_MAX       24
#define JFG_MOD_LIMB_BATCH_SKIP_FLAG     0x400
#define JFG_MOD_LIMB_TEX_NONE            0xFFU
#define JFG_MOD_LIMB_TEX_ANIM_FLAG       0x40
#define JFG_MOD_LIMB_TEX_ANIM_STEP       0x100
#define JFG_MOD_LIMB_TRI_FLAG_DEFAULT    0x40U
#define JFG_MOD_ANIM_EVENTS_MAX_SLOTS    32
#define JFG_MOD_ANIM_EVENTS_ROM_IDX_SEC  0x43U
#define JFG_MOD_ANIM_EVENTS_ROM_DAT_SEC  0x44U
#define JFG_MOD_MAKE_BUFFER_WORDS        0x400
#define JFG_MOD_ALLOC_TAG_DL             ((s32)0xFF0000FFU)
#define JFG_MOD_ALLOC_TAG_ANIM           0x00FF00FF

/* Fast3D / F3DJFG display-list opcodes and address masks. */
#define JFG_CAM_DL_OP_VTX                0x04000000U
#define JFG_CAM_DL_OP_TRI                0x05000000U
#define JFG_CAM_DL_OP_DL                 0x06000000U
#define JFG_CAM_DL_OP_ENDDL              0xB8000000U
#define JFG_CAM_DL_OP_RDPPIPESYNC        0xE7000000U
#define JFG_CAM_DL_OP_FILLRECT           0xF6000000U
#define JFG_CAM_DL_OP_SETPRIMCOLOR       0xFA000000U
#define JFG_CAM_KSEG0_PHYS_MASK          0x0FFFFFFFU

/* Camera state slice returned by camGetPtr() (pos at +0x0C). */
typedef struct JfgCamStateSlice {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
} JfgCamStateSlice;

STATIC_ASSERT(offsetof(JfgCamStateSlice, pos) == 0x0C, "JfgCamStateSlice.pos offset mismatch");

/* 44-byte camera blend slot stored in array at gEngineStateVar_175. */
typedef struct JfgCamBlendSlot {
    f32 blend;
    u8 reserved_04[0x28];
} JfgCamBlendSlot;

STATIC_ASSERT(sizeof(JfgCamBlendSlot) == 0x2C, "JfgCamBlendSlot must be 44 bytes");

/* 32-byte camlight spawn descriptor passed to camlightAdd. */
typedef struct JfgCamLightSpawnDesc {
    u8 flags;
    u8 size_byte;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    Vec3f offset;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    s16 sprite_id;
    s16 vis_dist;
    s16 flash_dist;
    s8 joint_idx;
    u8 init_visible;
} JfgCamLightSpawnDesc;

STATIC_ASSERT(sizeof(JfgCamLightSpawnDesc) == 0x20, "JfgCamLightSpawnDesc must be 32 bytes");
STATIC_ASSERT(offsetof(JfgCamLightSpawnDesc, rot_x) == 0x02, "JfgCamLightSpawnDesc.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSpawnDesc, offset) == 0x08, "JfgCamLightSpawnDesc.offset offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSpawnDesc, r) == 0x14, "JfgCamLightSpawnDesc.r offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSpawnDesc, sprite_id) == 0x18, "JfgCamLightSpawnDesc.sprite_id offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSpawnDesc, vis_dist) == 0x1A, "JfgCamLightSpawnDesc.vis_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSpawnDesc, flash_dist) == 0x1C, "JfgCamLightSpawnDesc.flash_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSpawnDesc, joint_idx) == 0x1E, "JfgCamLightSpawnDesc.joint_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSpawnDesc, init_visible) == 0x1F, "JfgCamLightSpawnDesc.init_visible offset mismatch");

/* 80-byte camlight entry stored in the 50-entry pool at gEngineStateVar_156. */
typedef struct JfgCamLightSlot {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 flags;
    s8 visibility;
    f32 size;
    Vec3f pos;
    OpaquePtr owner_obj;
    Vec3f offset;
    Vec3f dir;
    s8 joint_idx;
    s8 has_offset;
    u8 dirty_flags;
    s8 zb_check_id;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    OpaquePtr sprite;
    f32 vis_dist;
    f32 inv_vis_dist;
    f32 flash_dist;
    f32 inv_flash_dist;
} JfgCamLightSlot;

STATIC_ASSERT(offsetof(JfgCamLightSlot, flags) == 0x06, "JfgCamLightSlot.flags offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSlot, visibility) == 0x07, "JfgCamLightSlot.visibility offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSlot, size) == 0x08, "JfgCamLightSlot.size offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSlot, pos) == 0x0C, "JfgCamLightSlot.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSlot, owner_obj) == 0x18, "JfgCamLightSlot.owner_obj offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgCamLightSlot) == 0x50, "JfgCamLightSlot must be 80 bytes on 32-bit targets");
STATIC_ASSERT(offsetof(JfgCamLightSlot, offset) == 0x1C, "JfgCamLightSlot.offset offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSlot, dir) == 0x28, "JfgCamLightSlot.dir offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSlot, joint_idx) == 0x34, "JfgCamLightSlot.joint_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSlot, dirty_flags) == 0x36, "JfgCamLightSlot.dirty_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSlot, zb_check_id) == 0x37, "JfgCamLightSlot.zb_check_id offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSlot, r) == 0x38, "JfgCamLightSlot.r offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSlot, sprite) == 0x3C, "JfgCamLightSlot.sprite offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSlot, vis_dist) == 0x40, "JfgCamLightSlot.vis_dist offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSlot, flash_dist) == 0x48, "JfgCamLightSlot.flash_dist offset mismatch");
#endif

/* 4-byte screen flash entry collected during camlightDraw. */
typedef struct JfgCamLightFlashColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} JfgCamLightFlashColor;

STATIC_ASSERT(sizeof(JfgCamLightFlashColor) == 4, "JfgCamLightFlashColor must be 4 bytes");

/* Sprite placement object passed to camDoSprite inside camlightDraw. */
typedef struct JfgCamLightSpriteObj {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 reserved_18[0x10];
    f32 anim_frame;
} JfgCamLightSpriteObj;

STATIC_ASSERT(offsetof(JfgCamLightSpriteObj, scale) == 0x08, "JfgCamLightSpriteObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSpriteObj, pos) == 0x0C, "JfgCamLightSpriteObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgCamLightSpriteObj, anim_frame) == 0x28, "JfgCamLightSpriteObj.anim_frame offset mismatch");

/* 10-byte transformed/source model vertex. */
typedef struct JfgLimbVertex {
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} JfgLimbVertex;

STATIC_ASSERT(sizeof(JfgLimbVertex) == 10, "JfgLimbVertex must be 10 bytes");

/* 16-byte triangle descriptor in model definition and runtime mesh buffer. */
typedef struct JfgLimbTri {
    u8 flags;
    u8 v_indices[3];
    s16 tex_coords[6];
} JfgLimbTri;

STATIC_ASSERT(sizeof(JfgLimbTri) == 16, "JfgLimbTri must be 16 bytes");

/* 16-byte limb batch descriptor in JfgLimbModelDef->batches. */
typedef struct JfgLimbBatch {
    u8 tex_idx;
    s8 limb_indices[3];
    s8 split_0;
    s8 split_1;
    s16 vtx_base;
    s16 tri_start;
    u8 reserved_0A;
    u8 tile_shift;
    s32 flags;
} JfgLimbBatch;

STATIC_ASSERT(sizeof(JfgLimbBatch) == 0x10, "JfgLimbBatch must be 16 bytes");
STATIC_ASSERT(offsetof(JfgLimbBatch, tri_start) == 0x08, "JfgLimbBatch.tri_start offset mismatch");
STATIC_ASSERT(offsetof(JfgLimbBatch, flags) == 0x0C, "JfgLimbBatch.flags offset mismatch");

/* Texture descriptor referenced by JfgLimbTexSlot. */
typedef struct JfgLimbTexture {
    u8 reserved_00[0x06];
    s16 flags;
    u8 reserved_08[0x0A];
    u16 frame_count_256;
    u8 reserved_14[0x04];
    u8 wrap;
} JfgLimbTexture;

STATIC_ASSERT(offsetof(JfgLimbTexture, flags) == 0x06, "JfgLimbTexture.flags offset mismatch");
STATIC_ASSERT(offsetof(JfgLimbTexture, frame_count_256) == 0x12, "JfgLimbTexture.frame_count_256 offset mismatch");
STATIC_ASSERT(offsetof(JfgLimbTexture, wrap) == 0x18, "JfgLimbTexture.wrap offset mismatch");

/* 8-byte texture slot entry in JfgLimbModelDef->textures. */
typedef struct JfgLimbTexSlot {
    JfgLimbTexture *tex;
    u32 reserved_04;
} JfgLimbTexSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgLimbTexSlot) == 8, "JfgLimbTexSlot must be 8 bytes on 32-bit targets");
#endif

/* 8-byte texture animation entry written to JfgLimbModelDef->tex_anim_entries. */
typedef struct JfgLimbTexAnimEntry {
    s16 frame_0;
    s16 frame_1;
    s32 flags_and_tex;
} JfgLimbTexAnimEntry;

STATIC_ASSERT(sizeof(JfgLimbTexAnimEntry) == 8, "JfgLimbTexAnimEntry must be 8 bytes");

/* Model definition referenced by JfgLimbSlotData->def. */
typedef struct JfgLimbModelDef {
    u8 reserved_00[0x11];
    u8 has_tex_anim;
    u8 reserved_12[0x04];
    s16 num_batches;
    JfgLimbTexSlot *textures;
    u32 reserved_1C;
    JfgLimbTri *tris;
    JfgLimbBatch *batches;
    JfgLimbTexAnimEntry *tex_anim_entries;
    u8 reserved_2C;
    u8 num_joints;
} JfgLimbModelDef;

STATIC_ASSERT(offsetof(JfgLimbModelDef, has_tex_anim) == 0x11, "JfgLimbModelDef.has_tex_anim offset mismatch");
STATIC_ASSERT(offsetof(JfgLimbModelDef, num_batches) == 0x16, "JfgLimbModelDef.num_batches offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgLimbModelDef, textures) == 0x18, "JfgLimbModelDef.textures offset mismatch");
STATIC_ASSERT(offsetof(JfgLimbModelDef, tris) == 0x20, "JfgLimbModelDef.tris offset mismatch");
STATIC_ASSERT(offsetof(JfgLimbModelDef, batches) == 0x24, "JfgLimbModelDef.batches offset mismatch");
STATIC_ASSERT(offsetof(JfgLimbModelDef, tex_anim_entries) == 0x28, "JfgLimbModelDef.tex_anim_entries offset mismatch");
STATIC_ASSERT(offsetof(JfgLimbModelDef, num_joints) == 0x2D, "JfgLimbModelDef.num_joints offset mismatch");
#endif

/* Per-slot model instance data attached to owner->model_slots[slot_idx]. */
typedef struct JfgLimbSlotData {
    JfgLimbModelDef *def;
    JfgLimbVertex *src_verts;
    u8 reserved_08[0x03];
    s8 mtx_buf_idx;
    u32 reserved_0C;
    Mtx44 *mtx_bufs[22];
    Vec3f *joint_positions;
} JfgLimbSlotData;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgLimbSlotData, mtx_buf_idx) == 0x0B, "JfgLimbSlotData.mtx_buf_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgLimbSlotData, mtx_bufs) == 0x10, "JfgLimbSlotData.mtx_bufs offset mismatch");
STATIC_ASSERT(offsetof(JfgLimbSlotData, joint_positions) == 0x68, "JfgLimbSlotData.joint_positions offset mismatch");
#endif

/* Owner object layout accessed by camlightUpdate and modMakeLimbModel. */
typedef struct JfgCamOwnerObj {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 reserved_18[0x22];
    s8 model_slot_idx;
    u8 reserved_3B[0x31];
    JfgLimbSlotData **model_slots;
} JfgCamOwnerObj;

STATIC_ASSERT(offsetof(JfgCamOwnerObj, pos) == 0x0C, "JfgCamOwnerObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgCamOwnerObj, model_slot_idx) == 0x3A, "JfgCamOwnerObj.model_slot_idx offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgCamOwnerObj, model_slots) == 0x6C, "JfgCamOwnerObj.model_slots offset mismatch");
#endif

/* Mesh output buffers referenced by JfgLimbModelInst->mesh_buf. */
typedef struct JfgLimbMeshBuf {
    u32 reserved_00;
    JfgLimbVertex *vtx_buf;
    JfgLimbTri *tri_buf;
} JfgLimbMeshBuf;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgLimbMeshBuf, vtx_buf) == 0x04, "JfgLimbMeshBuf.vtx_buf offset mismatch");
STATIC_ASSERT(offsetof(JfgLimbMeshBuf, tri_buf) == 0x08, "JfgLimbMeshBuf.tri_buf offset mismatch");
#endif

/* Limb model instance passed to modMakeLimbModel. */
typedef struct JfgLimbModelInst {
    u8 reserved_00[0x0C];
    Vec3f center;
    u8 reserved_18[0x50];
    JfgLimbMeshBuf *mesh_buf;
} JfgLimbModelInst;

STATIC_ASSERT(offsetof(JfgLimbModelInst, center) == 0x0C, "JfgLimbModelInst.center offset mismatch");
STATIC_ASSERT(offsetof(JfgLimbModelInst, mesh_buf) == 0x68, "JfgLimbModelInst.mesh_buf offset mismatch");

/* 8-byte animation event cache entry stored in gEngineStateVar_187. */
typedef struct JfgAnimEventSlot {
    s32 event_id;
    s16 *data;
} JfgAnimEventSlot;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgAnimEventSlot) == 8, "JfgAnimEventSlot must be 8 bytes on 32-bit targets");
#endif

/* Typed ABI adapters for game_api.h placeholder signatures without casts in .c files. */
static inline u32 camPhysAddr(const void *ptr) {
    return (u32)(uintptr_t)ptr & JFG_CAM_KSEG0_PHYS_MASK;
}

static inline u32 camDataWordAddr(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline void camEmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr cmd_raw = *dl_cursor;
    JfgGfxCommand *cmd = cmd_raw;

    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline OpaquePtr camAddrAsOpaque(s32 addr) {
    return (OpaquePtr)(intptr_t)addr;
}

static inline s32 camOpaqueAsWord(OpaquePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline BytePtr camWordAsBytes(s32 word) {
    return (BytePtr)(intptr_t)word;
}

static inline BytePtr camU32AsBytes(u32 word) {
    return (BytePtr)(uintptr_t)word;
}

static inline u32 camBytesAsU32(BytePtr ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline s32 camBytesAsWord(BytePtr ptr) {
    return (s32)(intptr_t)ptr;
}

static inline void camLightRaycastVis(OpaquePtr cam_raw, JfgCamLightSlot *light) {
    player_helper_20((s32)(uintptr_t)cam_raw, light);
}

static inline void camAnimEventRomLoad(u32 section_id, OpaquePtr dst_buf, u32 rom_offset) {
    /* TODO: game_api.h omits 4th arg (size) on piRomLoadSection. */
    piRomLoadSection(section_id, (s32)(intptr_t)dst_buf, (u32 *)(uintptr_t)rom_offset);
}

static inline void camAnimEventClearSlot(JfgAnimEventSlot *slot) {
    slot->event_id = -1;
    slot->data = (s16 *)(intptr_t)-1;
}

static inline void camSyncGlobalDrawCursors(BytePtr dl_cursor, s32 mtx_cursor, BytePtr vtx_cursor) {
    gEngineStateVar_153 = (u32)(uintptr_t)dl_cursor;
    gEngineStateVar_154 = mtx_cursor;
    gEngineStateVar_155 = (s32)(intptr_t)vtx_cursor;
}

#endif /* SUBSYSTEMS_WAVE3A_CAM_LVL_B00_H */
