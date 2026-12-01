#ifndef SUBSYSTEMS_WAVE1_PILOT_B00_H
#define SUBSYSTEMS_WAVE1_PILOT_B00_H

#include <stddef.h>
#include <string.h>
#include "common.h"
#include "types/math.h"
#include "types/jfg_engine_structs.h"

#define JFG_Q16_INV_SCALE (1.0f / 65536.0f)

/* Object/transform header matching offsets 0x00..0x17 of JfgObject used by matrix builders. */
typedef struct JfgTransform {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 flags;
    f32 scale;
    Vec3f pos;
} JfgTransform;

STATIC_ASSERT(sizeof(JfgTransform) == 0x18, "JfgTransform must be 24 bytes");
STATIC_ASSERT(offsetof(JfgTransform, rot_x) == 0x00, "JfgTransform.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgTransform, rot_y) == 0x02, "JfgTransform.rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgTransform, rot_z) == 0x04, "JfgTransform.rot_z offset mismatch");
STATIC_ASSERT(offsetof(JfgTransform, scale) == 0x08, "JfgTransform.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgTransform, pos) == 0x0C, "JfgTransform.pos offset mismatch");

static inline f32 mathBitsToFloat(u32 bits) {
    f32 out = 0.0f;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

/* Full-signature typed builders for functions whose game_api.h prototypes omit/truncate pointer args. */
void mathRpyXyzMtxBuild(Mtx44 *out_mtx, const JfgTransform *src);
void mathRSMtxBuild(s32 angle, f32 scale_xz, f32 scale_y, Mtx44 *out_mtx);

void matrixRollMtx(s32 angle, Mtx44 *mtx);
void matrixPitchMtx(s32 angle, Mtx44 *mtx);
void matrixYawMtx(s32 angle, Mtx44 *mtx);

void matrixScaleRpyXyzBuild(const JfgTransform *src, Mtx44 *out_mtx);
void matrixRpyXyzBuild(const JfgTransform *src, Mtx44 *out_mtx);
void matrixXyzYprSclBuild(const JfgTransform *src, Mtx44 *out_mtx);
void matrixXyzYprBuild(const JfgTransform *src, Mtx44 *out_mtx);

#endif /* SUBSYSTEMS_WAVE1_PILOT_B00_H */
