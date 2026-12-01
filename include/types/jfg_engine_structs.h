#ifndef TYPES_JFG_ENGINE_STRUCTS_H
#define TYPES_JFG_ENGINE_STRUCTS_H

#include <stddef.h>
#include "common.h"
#include "types/math.h"

/* Core Rareware object instance layout (shared across objects/, player/, ai/, weapons/, modules/). */
typedef struct JfgObject {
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
    f32 vel_x;
    f32 vel_y;
    struct JfgObject *parent_obj;
    f32 vel_z;
    Vec3f prev_pos;
    u8 body_38[0x10];
    s16 obj_type;
    s16 model_id;
    OpaquePtr mesh_ptr;
    u8 def_index;
    s8 owner_id;
    u8 body_52[0x16];
    OpaquePtr state_ptr;
    s32 link_6C;
    u8 body_70[0x14];
    s32 runtime_flags;
} JfgObject;

STATIC_ASSERT(offsetof(JfgObject, scale) == 0x08, "JfgObject.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgObject, pos) == 0x0C, "JfgObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgObject, state_1B) == 0x1B, "JfgObject.state_1B offset mismatch");
STATIC_ASSERT(offsetof(JfgObject, vel_y) == 0x20, "JfgObject.vel_y offset mismatch");

/* Level/explosion setup descriptor passed to objSetupObject. */
typedef struct JfgObjectSetup {
    u16 type_id;
    u16 size_flags;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u8 reserved_0A[0x46];
    s8 param_50;
    u8 reserved_51[0x03];
    s32 owner_arg;
} JfgObjectSetup;

STATIC_ASSERT(offsetof(JfgObjectSetup, pos_x) == 0x04, "JfgObjectSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgObjectSetup, param_50) == 0x50, "JfgObjectSetup.param_50 offset mismatch");
STATIC_ASSERT(offsetof(JfgObjectSetup, owner_arg) == 0x54, "JfgObjectSetup.owner_arg offset mismatch");

/* Matrix columns helper matching Rare's column-major 4x4 layout in math/. */
typedef struct JfgMtx44Cols {
    Vec4f col0;
    Vec4f col1;
    Vec4f col2;
    Vec4f col3;
} JfgMtx44Cols;
STATIC_ASSERT(sizeof(JfgMtx44Cols) == 64, "JfgMtx44Cols must be 64 bytes");

typedef struct JfgMtxFixed44 {
    s16 int_part[4][4];
    u16 frac_part[4][4];
} JfgMtxFixed44;
STATIC_ASSERT(sizeof(JfgMtxFixed44) == 64, "JfgMtxFixed44 must be 64 bytes");

#endif /* TYPES_JFG_ENGINE_STRUCTS_H */
