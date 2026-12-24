#ifndef SUBSYSTEMS_WAVE4A_PLAYER_B08_H
#define SUBSYSTEMS_WAVE4A_PLAYER_B08_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "types/render.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/player/player_inventory.c and src/game/player/player_inventory_ops.c
 * (batch wave4a_player_b08).
 */

/* Rain projection and lens-flare constants. */
#define JFG_RAIN_TRAIL_STEP_MUL        (-2.0f)
#define JFG_RAIN_MIN_DEPTH_Z           (-1.0f)

#define JFG_CAM_VIS_STEP               5
#define JFG_CAM_VIS_MAX                0x10
#define JFG_CAM_VIS_RAY_FLAGS          0x2404

#define JFG_FLARE_DL_OP_SETPRIMCOLOR   0xFA000000U
#define JFG_FLARE_SPRITE_DRAW_MODE     4

/* Effect box, exit trigger, range trigger, and auto-aim constants. */
#define JFG_EFFECTBOX_SCALE_MUL        3U
#define JFG_EFFECTBOX_FADE_TYPE        1U

#define JFG_EXIT_FLAG_TABLE_LEN        0x19
#define JFG_EXIT_FLAG_NONE             0xFFU
#define JFG_EXIT_TRIGGER_TIMER         (-0x78)

#define JFG_AUTOAIM_SLOT_COUNT         6
#define JFG_AUTOAIM_MAX_DEPTH          0x7FFFFFFF

#define JFG_HITANIM_HEALTH_INIT        (-1)
#define JFG_HITANIM_SHAPE_INIT         0
#define JFG_HITANIM_GROUP_INIT         8
#define JFG_HITANIM_SIZE_INIT          20.0f
#define JFG_HITANIM_MASS_INIT          (-1.0f)
#define JFG_HITANIM_IMPULSE_INIT       1.0f
#define JFG_HITANIM_FLAGS_INIT         0x11U

/* Severed limb, droplet, splash, and water bubble constants. */
#define JFG_LIMB_ALLOC_TAG             ((s32)0xFF0000FFU)
#define JFG_LIMB_VTX_STRIDE_BYTES      0x1E
#define JFG_LIMB_TRI_STRIDE_BYTES      0x10
#define JFG_LIMB_BATCH_SKIP_FLAG       0x400
#define JFG_LIMB_LIFETIME_INIT         0x3B6
#define JFG_LIMB_HITBOX_CLEAR_MASK     ((u8)0xFDU)
#define JFG_LIMB_HITBOX_LOCK_BIT       0x02U
#define JFG_LIMB_VEL_RND_RANGE         5
#define JFG_LIMB_SPIN_RND_RANGE        0x1388
#define JFG_LIMB_PICKUP_RADIUS         40.0f

#define JFG_LIMB_PICKUP_HEAD           2U
#define JFG_LIMB_PICKUP_AMMO           3U
#define JFG_LIMB_PICKUP_SPECIAL        4U
#define JFG_LIMB_MAX_HEAD_COUNT        0x2710U
#define JFG_LIMB_HEAD_MILESTONE_1      0x64U
#define JFG_LIMB_HEAD_MILESTONE_2      0xC8U
#define JFG_LIMB_HEAD_MILESTONE_3      0x12CU
#define JFG_LIMB_DITTY_HEAD_PICKUP     0xD
#define JFG_LIMB_HUD_NOTIFY_OFFSET     0x48
#define JFG_LIMB_SFX_AMMO_PICKUP       0x1E9

#define JFG_DROPLET_SURFACE_WATER      0x8000U
#define JFG_DROPLET_SURFACE_LAVA       0x2000U
#define JFG_DROPLET_FLAG_WATER         1
#define JFG_DROPLET_FLAG_DEFAULT       4
#define JFG_DROPLET_FLAG_LAVA          6
#define JFG_DROPLET_TRIGGER_DT         2

#define JFG_SPLASH_LIFETIME_INIT       0x23
#define JFG_SPLASH_DROPLET_BURST       3
#define JFG_SPLASH_BASE_SPEED          15.0f
#define JFG_SPLASH_VEL_Y_SCALE         0.25f
#define JFG_SPLASH_VEL_Y_BIAS          2.5f
#define JFG_SPLASH_SCALE_RND_MIN       0x4B
#define JFG_SPLASH_SCALE_RND_MAX       0x7D
#define JFG_SPLASH_YAW_RND_MIN         (-0x8000)
#define JFG_SPLASH_YAW_RND_MAX         0x7FFF
#define JFG_SPLASH_PITCH_RND_MIN       0x2400
#define JFG_SPLASH_PITCH_RND_MAX       0x3C00
#define JFG_SPLASH_SPEED_RND_MIN       0x19
#define JFG_SPLASH_SPEED_RND_MAX       0x32

typedef enum JfgExitMode {
    JFG_EXIT_MODE_FLAG_3  = 3,
    JFG_EXIT_MODE_FLAG_4  = 4,
    JFG_EXIT_MODE_STATE_5 = 5
} JfgExitMode;

/* Camera light visibility slot updated by player_helper_20. */
typedef struct JfgCamVisLight {
    u8 pad_00[0x07];
    s8 visibility;
    u32 pad_08;
    Vec3f pos;
} JfgCamVisLight;

STATIC_ASSERT(offsetof(JfgCamVisLight, visibility) == 0x07, "JfgCamVisLight.visibility offset mismatch");
STATIC_ASSERT(offsetof(JfgCamVisLight, pos) == 0x0C, "JfgCamVisLight.pos offset mismatch");

/* Camera state slice read by player_helper_20. */
typedef struct JfgCamVisSource {
    u8 pad_00[0x0C];
    Vec3f pos;
} JfgCamVisSource;

STATIC_ASSERT(offsetof(JfgCamVisSource, pos) == 0x0C, "JfgCamVisSource.pos offset mismatch");

/* 16-byte lens flare element descriptor processed by player_helper_22. */
typedef struct JfgLensFlareElem {
    f32 dist_scale;
    f32 size;
    u8 pad_08;
    u8 r;
    u8 g;
    u8 b;
    f32 alpha_scale;
} JfgLensFlareElem;

STATIC_ASSERT(sizeof(JfgLensFlareElem) == 0x10, "JfgLensFlareElem must be 16 bytes");
STATIC_ASSERT(offsetof(JfgLensFlareElem, size) == 0x04, "JfgLensFlareElem.size offset mismatch");
STATIC_ASSERT(offsetof(JfgLensFlareElem, r) == 0x09, "JfgLensFlareElem.r offset mismatch");
STATIC_ASSERT(offsetof(JfgLensFlareElem, alpha_scale) == 0x0C, "JfgLensFlareElem.alpha_scale offset mismatch");

/* Stack sprite descriptor passed to camDoSprite inside player_helper_22. */
typedef struct JfgFlareSpriteObj {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 pad_18[0x10];
    f32 sprite_param;
} JfgFlareSpriteObj;

STATIC_ASSERT(offsetof(JfgFlareSpriteObj, scale) == 0x08, "JfgFlareSpriteObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgFlareSpriteObj, pos) == 0x0C, "JfgFlareSpriteObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgFlareSpriteObj, sprite_param) == 0x28, "JfgFlareSpriteObj.sprite_param offset mismatch");

/* Effect box object definition referenced via obj->def_ptr. */
typedef struct JfgEffectBoxDef {
    u8 pad_00[0x0A];
    u8 half_x_third;
    u8 half_y_third;
    u8 half_z_third;
    u8 yaw_byte;
    u8 effect_type;
    u8 effect_intensity;
} JfgEffectBoxDef;

STATIC_ASSERT(offsetof(JfgEffectBoxDef, half_x_third) == 0x0A, "JfgEffectBoxDef.half_x_third offset mismatch");
STATIC_ASSERT(offsetof(JfgEffectBoxDef, yaw_byte) == 0x0D, "JfgEffectBoxDef.yaw_byte offset mismatch");
STATIC_ASSERT(offsetof(JfgEffectBoxDef, effect_type) == 0x0E, "JfgEffectBoxDef.effect_type offset mismatch");
STATIC_ASSERT(offsetof(JfgEffectBoxDef, effect_intensity) == 0x0F, "JfgEffectBoxDef.effect_intensity offset mismatch");

/* Range trigger object definition referenced via obj->def_ptr. */
typedef struct JfgRangeTriggerDef {
    u8 pad_00[0x0A];
    u16 radius;
    u16 trigger_value;
} JfgRangeTriggerDef;

STATIC_ASSERT(offsetof(JfgRangeTriggerDef, radius) == 0x0A, "JfgRangeTriggerDef.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgRangeTriggerDef, trigger_value) == 0x0C, "JfgRangeTriggerDef.trigger_value offset mismatch");

/* 4-byte exit flag condition table entry at gEngineDataVar_105. */
typedef struct JfgExitFlagCond {
    u8 flag0;
    u8 expected0;
    u8 flag1;
    u8 expected1;
} JfgExitFlagCond;

STATIC_ASSERT(sizeof(JfgExitFlagCond) == 4, "JfgExitFlagCond must be 4 bytes");

/* Exit object state referenced via obj->state_ptr. */
typedef struct JfgExitState {
    Vec3f plane_normal;
    f32 plane_d;
    s32 radius;
    s16 mode;
    s16 check_plane;
} JfgExitState;

STATIC_ASSERT(offsetof(JfgExitState, plane_d) == 0x0C, "JfgExitState.plane_d offset mismatch");
STATIC_ASSERT(offsetof(JfgExitState, radius) == 0x10, "JfgExitState.radius offset mismatch");
STATIC_ASSERT(offsetof(JfgExitState, mode) == 0x14, "JfgExitState.mode offset mismatch");
STATIC_ASSERT(offsetof(JfgExitState, check_plane) == 0x16, "JfgExitState.check_plane offset mismatch");

/* Auto-aim target node inspected by GetAutoAimTarget. */
typedef struct JfgAutoAimTargetObj {
    u8 pad_00[0xA0];
    u8 inactive;
    u8 pad_A1[0x07];
    struct JfgAutoAimTargetObj *parent;
} JfgAutoAimTargetObj;

STATIC_ASSERT(offsetof(JfgAutoAimTargetObj, inactive) == 0xA0, "JfgAutoAimTargetObj.inactive offset mismatch");
STATIC_ASSERT(offsetof(JfgAutoAimTargetObj, parent) == 0xA8, "JfgAutoAimTargetObj.parent offset mismatch");

/* Player state block referenced via player->state_ptr. */
typedef struct JfgPlayerStateBlock {
    s8 char_id;
    s8 slot_id;
    u8 pad_02[0xF2];
    OpaquePtr exit_obj;
    u8 pad_F8[0x91];
    s8 state_189;
    u8 pad_18A[0x0A];
    u8 effect_type_194;
    u8 effect_intensity_195;
    s8 exit_timer_196;
    u8 pad_197[0x11];
    JfgAutoAimTargetObj *autoaim_targets[JFG_AUTOAIM_SLOT_COUNT];
    u8 autoaim_slots[JFG_AUTOAIM_SLOT_COUNT];
} JfgPlayerStateBlock;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPlayerStateBlock, exit_obj) == 0xF4, "JfgPlayerStateBlock.exit_obj offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerStateBlock, state_189) == 0x189, "JfgPlayerStateBlock.state_189 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerStateBlock, effect_type_194) == 0x194, "JfgPlayerStateBlock.effect_type_194 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerStateBlock, effect_intensity_195) == 0x195, "JfgPlayerStateBlock.effect_intensity_195 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerStateBlock, exit_timer_196) == 0x196, "JfgPlayerStateBlock.exit_timer_196 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerStateBlock, autoaim_targets) == 0x1A8, "JfgPlayerStateBlock.autoaim_targets offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerStateBlock, autoaim_slots) == 0x1C0, "JfgPlayerStateBlock.autoaim_slots offset mismatch");
#endif

/* 16-byte limb batch entry in model definition. */
typedef struct JfgPlayerLimbBatch {
    u8 tex_idx;
    s8 joint_idx;
    s8 limb_indices[2];
    s8 split_0;
    s8 split_1;
    s16 vtx_base;
    s16 tri_start;
    u8 pad_0A;
    u8 tile_shift;
    s32 flags;
} JfgPlayerLimbBatch;

STATIC_ASSERT(sizeof(JfgPlayerLimbBatch) == 0x10, "JfgPlayerLimbBatch must be 16 bytes");
STATIC_ASSERT(offsetof(JfgPlayerLimbBatch, joint_idx) == 0x01, "JfgPlayerLimbBatch.joint_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerLimbBatch, tri_start) == 0x08, "JfgPlayerLimbBatch.tri_start offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerLimbBatch, flags) == 0x0C, "JfgPlayerLimbBatch.flags offset mismatch");

/* Model definition header referenced by severedLimbInit. */
typedef struct JfgPlayerModelDef {
    u8 pad_00[0x16];
    s16 num_batches;
    u8 pad_18[0x0C];
    JfgPlayerLimbBatch *batches;
} JfgPlayerModelDef;

STATIC_ASSERT(offsetof(JfgPlayerModelDef, num_batches) == 0x16, "JfgPlayerModelDef.num_batches offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPlayerModelDef, batches) == 0x24, "JfgPlayerModelDef.batches offset mismatch");
#endif

/* Per-slot model instance wrapper referenced via owner->model_slots[idx]. */
typedef struct JfgPlayerModelSlot {
    JfgPlayerModelDef *def;
} JfgPlayerModelSlot;

/* Limb hitbox descriptor referenced via limb_obj->hitbox. */
typedef struct JfgLimbHitbox {
    u8 flags_00;
    u8 pad_01;
    u16 flags_02;
    u8 pad_04[0x10];
    f32 speed_14;
} JfgLimbHitbox;

STATIC_ASSERT(offsetof(JfgLimbHitbox, flags_02) == 0x02, "JfgLimbHitbox.flags_02 offset mismatch");
STATIC_ASSERT(offsetof(JfgLimbHitbox, speed_14) == 0x14, "JfgLimbHitbox.speed_14 offset mismatch");

/* Generic Rareware object layout used by player inventory/particle/trigger routines. */
typedef struct JfgPlayerObj {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 status_18;
    u8 flags_19;
    u8 flags_1A;
    u8 state_1B;
    Vec3f vel;
    u8 pad_28[0x06];
    s16 block_id;
    u8 pad_30[0x09];
    u8 alpha_39;
    s8 model_slot_idx;
    u8 pad_3B;
    OpaquePtr def_ptr;
    u8 pad_40[0x08];
    s16 obj_type;
    s16 model_id;
    u8 pad_4C[0x1C];
    OpaquePtr state_ptr;
    JfgPlayerModelSlot **model_slots;
    u8 pad_70[0x0C];
    JfgLimbHitbox *hitbox;
    u8 pad_80[0x04];
    s32 runtime_flags;
    s32 burst_count;
    s32 timer;
} JfgPlayerObj;

STATIC_ASSERT(offsetof(JfgPlayerObj, scale) == 0x08, "JfgPlayerObj.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerObj, pos) == 0x0C, "JfgPlayerObj.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerObj, vel) == 0x1C, "JfgPlayerObj.vel offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerObj, block_id) == 0x2E, "JfgPlayerObj.block_id offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerObj, alpha_39) == 0x39, "JfgPlayerObj.alpha_39 offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerObj, model_slot_idx) == 0x3A, "JfgPlayerObj.model_slot_idx offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgPlayerObj, def_ptr) == 0x3C, "JfgPlayerObj.def_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerObj, model_id) == 0x4A, "JfgPlayerObj.model_id offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerObj, state_ptr) == 0x68, "JfgPlayerObj.state_ptr offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerObj, model_slots) == 0x6C, "JfgPlayerObj.model_slots offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerObj, hitbox) == 0x7C, "JfgPlayerObj.hitbox offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerObj, runtime_flags) == 0x84, "JfgPlayerObj.runtime_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerObj, burst_count) == 0x88, "JfgPlayerObj.burst_count offset mismatch");
STATIC_ASSERT(offsetof(JfgPlayerObj, timer) == 0x8C, "JfgPlayerObj.timer offset mismatch");
#endif

/* Spawn descriptor passed to severedLimbInit. */
typedef struct JfgSeveredLimbSpawnDesc {
    u8 pad_00[0x0C];
    JfgPlayerObj *owner;
    u8 limb_start;
    u8 limb_end;
    u8 pickup_type;
} JfgSeveredLimbSpawnDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSeveredLimbSpawnDesc, owner) == 0x0C, "JfgSeveredLimbSpawnDesc.owner offset mismatch");
STATIC_ASSERT(offsetof(JfgSeveredLimbSpawnDesc, limb_start) == 0x10, "JfgSeveredLimbSpawnDesc.limb_start offset mismatch");
STATIC_ASSERT(offsetof(JfgSeveredLimbSpawnDesc, limb_end) == 0x11, "JfgSeveredLimbSpawnDesc.limb_end offset mismatch");
STATIC_ASSERT(offsetof(JfgSeveredLimbSpawnDesc, pickup_type) == 0x12, "JfgSeveredLimbSpawnDesc.pickup_type offset mismatch");
#endif

/* Runtime state stored in severed limb object's state_ptr. */
typedef struct JfgSeveredLimbState {
    JfgPlayerObj *owner;
    OpaquePtr vtx_buf;
    OpaquePtr tri_buf;
    BytePtr dl_buf_a;
    BytePtr dl_buf_b;
    s16 lifetime;
    u8 pad_16;
    u8 pickup_type;
    s16 ang_vel_x;
    s16 ang_vel_y;
    s16 ang_vel_z;
    s8 is_not_tribal;
} JfgSeveredLimbState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgSeveredLimbState, dl_buf_a) == 0x0C, "JfgSeveredLimbState.dl_buf_a offset mismatch");
STATIC_ASSERT(offsetof(JfgSeveredLimbState, dl_buf_b) == 0x10, "JfgSeveredLimbState.dl_buf_b offset mismatch");
STATIC_ASSERT(offsetof(JfgSeveredLimbState, lifetime) == 0x14, "JfgSeveredLimbState.lifetime offset mismatch");
STATIC_ASSERT(offsetof(JfgSeveredLimbState, pickup_type) == 0x17, "JfgSeveredLimbState.pickup_type offset mismatch");
STATIC_ASSERT(offsetof(JfgSeveredLimbState, ang_vel_x) == 0x18, "JfgSeveredLimbState.ang_vel_x offset mismatch");
STATIC_ASSERT(offsetof(JfgSeveredLimbState, is_not_tribal) == 0x1E, "JfgSeveredLimbState.is_not_tribal offset mismatch");
#endif

/* Character inventory and kill counters returned by mainGetGameCharacter. */
typedef struct JfgGameCharData {
    u8 pad_00[0x06];
    u16 ant_heads;
    u16 drone_heads;
    u16 owned_weapons;
    u8 pad_0C[0x08];
    u16 ammo[16];
    u16 max_ammo[16];
    u8 pad_54[0x1C];
    u8 held_weapon;
} JfgGameCharData;

STATIC_ASSERT(offsetof(JfgGameCharData, ant_heads) == 0x06, "JfgGameCharData.ant_heads offset mismatch");
STATIC_ASSERT(offsetof(JfgGameCharData, drone_heads) == 0x08, "JfgGameCharData.drone_heads offset mismatch");
STATIC_ASSERT(offsetof(JfgGameCharData, owned_weapons) == 0x0A, "JfgGameCharData.owned_weapons offset mismatch");
STATIC_ASSERT(offsetof(JfgGameCharData, ammo) == 0x14, "JfgGameCharData.ammo offset mismatch");
STATIC_ASSERT(offsetof(JfgGameCharData, max_ammo) == 0x34, "JfgGameCharData.max_ammo offset mismatch");
STATIC_ASSERT(offsetof(JfgGameCharData, held_weapon) == 0x70, "JfgGameCharData.held_weapon offset mismatch");

/* Weapon definition descriptor returned by controlGetWeaponDef. */
typedef struct Wave4aPlayerJfgWeaponDef {
    u8 pad_00[0x2A];
    s16 pickup_ammo;
} Wave4aPlayerJfgWeaponDef;

STATIC_ASSERT(offsetof(Wave4aPlayerJfgWeaponDef, pickup_ammo) == 0x2A, "JfgWeaponDef.pickup_ammo offset mismatch");

/* Global flags block at &globalflags. */
typedef struct JfgGlobalFlagsData {
    u8 pad_00[0x7A];
    u8 head_unlocks_7A;
} JfgGlobalFlagsData;

STATIC_ASSERT(offsetof(JfgGlobalFlagsData, head_unlocks_7A) == 0x7A, "JfgGlobalFlagsData.head_unlocks_7A offset mismatch");

/* Droplet spawn descriptor passed to dropletInit. */
typedef struct JfgDropletSpawnDesc {
    u8 pad_00[0x0A];
    s16 angles[2];
    u8 check_interval;
    u8 pad_0F;
    f32 speed;
} JfgDropletSpawnDesc;

STATIC_ASSERT(offsetof(JfgDropletSpawnDesc, angles) == 0x0A, "JfgDropletSpawnDesc.angles offset mismatch");
STATIC_ASSERT(offsetof(JfgDropletSpawnDesc, check_interval) == 0x0E, "JfgDropletSpawnDesc.check_interval offset mismatch");
STATIC_ASSERT(offsetof(JfgDropletSpawnDesc, speed) == 0x10, "JfgDropletSpawnDesc.speed offset mismatch");

/* Droplet runtime state in obj->state_ptr. */
typedef struct JfgDropletState {
    Vec3f prev_pos;
    s16 tick_count;
    s16 check_interval;
} JfgDropletState;

STATIC_ASSERT(sizeof(JfgDropletState) == 0x10, "JfgDropletState must be 16 bytes");
STATIC_ASSERT(offsetof(JfgDropletState, tick_count) == 0x0C, "JfgDropletState.tick_count offset mismatch");
STATIC_ASSERT(offsetof(JfgDropletState, check_interval) == 0x0E, "JfgDropletState.check_interval offset mismatch");

/* Track intersection output passed to trackNearestIntersection. */
typedef struct JfgTrackIntersectResult {
    s32 hit_flag;
    Vec3f pos;
    u8 pad_10[0x14];
    u32 surface_flags;
} JfgTrackIntersectResult;

STATIC_ASSERT(offsetof(JfgTrackIntersectResult, pos) == 0x04, "JfgTrackIntersectResult.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgTrackIntersectResult, surface_flags) == 0x24, "JfgTrackIntersectResult.surface_flags offset mismatch");

/* Splash spawn descriptor passed to splashInit. */
typedef struct JfgSplashSpawnDesc {
    u8 pad_00[0x0C];
    f32 impact_vel;
} JfgSplashSpawnDesc;

STATIC_ASSERT(offsetof(JfgSplashSpawnDesc, impact_vel) == 0x0C, "JfgSplashSpawnDesc.impact_vel offset mismatch");

/* Water bubble spawn descriptor passed to waterbubbleInit. */
typedef struct JfgWaterBubbleSpawnDesc {
    u8 pad_00[0x0A];
    s16 yaw;
    f32 speed;
    f32 param_10;
} JfgWaterBubbleSpawnDesc;

STATIC_ASSERT(offsetof(JfgWaterBubbleSpawnDesc, yaw) == 0x0A, "JfgWaterBubbleSpawnDesc.yaw offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBubbleSpawnDesc, speed) == 0x0C, "JfgWaterBubbleSpawnDesc.speed offset mismatch");
STATIC_ASSERT(offsetof(JfgWaterBubbleSpawnDesc, param_10) == 0x10, "JfgWaterBubbleSpawnDesc.param_10 offset mismatch");

/* Water bubble runtime state in obj->state_ptr. */
typedef struct Wave4aPlayerJfgWaterBubbleState {
    f32 base_scale;
    f32 scale_mul;
    f32 rnd_scale;
    f32 param_0C;
} Wave4aPlayerJfgWaterBubbleState;

STATIC_ASSERT(sizeof(Wave4aPlayerJfgWaterBubbleState) == 0x10, "JfgWaterBubbleState must be 16 bytes");

/* Zero-cast ABI adapters for game_api.h signatures. */
static inline JfgCamVisSource *jfgPlayerCamSliceFromWord(s32 addr_word) {
    return (JfgCamVisSource *)(intptr_t)addr_word;
}

static inline BytePtr jfgPlayerU32AsBytes(u32 addr_word) {
    return (BytePtr)(uintptr_t)addr_word;
}

static inline u32 jfgPlayerBytesAsU32(BytePtr cursor) {
    return (u32)(uintptr_t)cursor;
}

static inline BytePtr jfgPlayerWordAsBytes(s32 addr_word) {
    return (BytePtr)(intptr_t)addr_word;
}

static inline s32 jfgPlayerBytesAsWord(BytePtr cursor) {
    return (s32)(intptr_t)cursor;
}

static inline void jfgPlayerEmitGfxCmd(BytePtr *dl_cursor, u32 word0, u32 word1) {
    OpaquePtr cmd_raw = *dl_cursor;
    JfgGfxCommand *cmd = cmd_raw;

    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = word0;
    cmd->word1 = word1;
}

static inline JfgPlayerObj **jfgPlayerListFromWord(s32 list_word) {
    return (JfgPlayerObj **)(intptr_t)list_word;
}

static inline s32 jfgPlayerHitListWord(JfgPlayerObj **hit_players) {
    return (s32)(intptr_t)hit_players;
}

static inline const JfgExitFlagCond *jfgGetExitFlagTable(void) {
    const void *raw = &gEngineDataVar_105;
    return raw;
}

static inline JfgGlobalFlagsData *jfgGetGlobalFlagsData(void) {
    void *raw = &globalflags;
    return raw;
}

static inline void jfgNotifyLimbPickup(JfgPlayerStateBlock *pstate, s32 notify_id) {
    /* TODO: overlay runlink callback takes (player_state, notify_id); game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    TrapDanglingJump(pstate, (s32 *)(intptr_t)notify_id, 0.0f);
}

static inline void jfgSpawnSplashDroplet(f32 droplet_scale, f32 x, f32 y, f32 z, const Vec3f *vel) {
    /* TODO: overlay runlink callback takes (scale, x, y, z, y, vel.x, vel.y, vel.z); game_api.h types TrapDanglingJump(OpaquePtr, s32 *, f32). */
    (void)x;
    (void)z;
    (void)vel;
    TrapDanglingJump(NULL, NULL, droplet_scale);
    (void)y;
}

#endif /* SUBSYSTEMS_WAVE4A_PLAYER_B08_H */
