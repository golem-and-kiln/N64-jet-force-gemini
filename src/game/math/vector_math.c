/* Vector/angle math and 4x4 matrix construction, rotation, scaling, and transpose-multiply helpers. */

#include "game_api.h"
#include "subsystems/wave1_pilot_b00.h"

f32 mathCos(s32 angle) {
    /* TODO: game_api.h types mathCos return as f32; binary falls through to mathSin returning s32. */
    return (f32)mathSin((u32)(angle + 0x4000));
}

s32 mathSin(u32 angle) {
    /* TODO: gEngineDataVar_513 is typed as s32 in game_api.h; it is actually a u16[1026] sine LUT. */
    const void *table_raw = &gEngineDataVar_513;
    const u16 *sin_table = table_raw;
    u32 folded_angle = angle;
    u32 table_idx;
    s32 result;

    if ((folded_angle & 0x4000U) != 0U) {
        folded_angle ^= 0x7FFFU;
    }
    table_idx = (folded_angle >> 4) & 0x3FFU;
    result = (s32)((u32)sin_table[table_idx] << 1);
    if ((angle & 0x8000U) != 0U) {
        result = -result;
    }
    return result;
}

void mathBreakPoint(void) {
    /* Debug break 7 trap in original ROM. */
}

void matrixScale(f32 sx, f32 sy, f32 sz, OpaquePtr mtx_raw) {
    Mtx44 *mtx = mtx_raw;

    mtx->m[0][0] *= sx;
    mtx->m[0][1] *= sx;
    mtx->m[0][2] *= sx;

    mtx->m[1][0] *= sy;
    mtx->m[1][1] *= sy;
    mtx->m[1][2] *= sy;

    mtx->m[2][0] *= sz;
    mtx->m[2][1] *= sz;
    mtx->m[2][2] *= sz;
}

void matrixTranslate(f32 tx, f32 ty, f32 tz, OpaquePtr mtx_raw) {
    Mtx44 *mtx = mtx_raw;

    mtx->m[3][0] = (((mtx->m[0][0] * tx) + (mtx->m[1][0] * tx)) + (mtx->m[2][0] * tx)) + mtx->m[3][0];
    mtx->m[3][1] = (((mtx->m[0][1] * ty) + (mtx->m[1][1] * ty)) + (mtx->m[2][1] * ty)) + mtx->m[3][1];
    mtx->m[3][2] = (((mtx->m[0][2] * tz) + (mtx->m[1][2] * tz)) + (mtx->m[2][2] * tz)) + mtx->m[3][2];
}

void matrixRollMtx(s32 angle, Mtx44 *mtx) {
    f32 sin_val = Sinf((u32)angle);
    f32 cos_val = Cosf(angle);
    f32 r0_x = mtx->m[0][0];
    f32 r0_y = mtx->m[0][1];
    f32 r0_z = mtx->m[0][2];
    f32 r1_x = mtx->m[1][0];
    f32 r1_y = mtx->m[1][1];
    f32 r1_z = mtx->m[1][2];

    mtx->m[0][0] = (r0_x * cos_val) + (r1_x * sin_val);
    mtx->m[0][1] = (r0_y * cos_val) + (r1_y * sin_val);
    mtx->m[0][2] = (r0_z * cos_val) + (r1_z * sin_val);

    mtx->m[1][0] = (r1_x * cos_val) - (r0_x * sin_val);
    mtx->m[1][1] = (r1_y * cos_val) - (r0_y * sin_val);
    mtx->m[1][2] = (r1_z * cos_val) - (r0_z * sin_val);
}

void matrixRoll(void) {
    /* TODO: game_api.h omits (s32 angle, OpaquePtr mtx); use matrixRollMtx once updated. */
}

void matrixPitchMtx(s32 angle, Mtx44 *mtx) {
    f32 sin_val = Sinf((u32)angle);
    f32 cos_val = Cosf(angle);
    f32 r1_x = mtx->m[1][0];
    f32 r1_y = mtx->m[1][1];
    f32 r1_z = mtx->m[1][2];
    f32 r2_x = mtx->m[2][0];
    f32 r2_y = mtx->m[2][1];
    f32 r2_z = mtx->m[2][2];

    mtx->m[1][0] = (r1_x * cos_val) + (r2_x * sin_val);
    mtx->m[1][1] = (r1_y * cos_val) + (r2_y * sin_val);
    mtx->m[1][2] = (r1_z * cos_val) + (r2_z * sin_val);

    mtx->m[2][0] = (r2_x * cos_val) - (r1_x * sin_val);
    mtx->m[2][1] = (r2_y * cos_val) - (r1_y * sin_val);
    mtx->m[2][2] = (r2_z * cos_val) - (r1_z * sin_val);
}

void matrixPitch(void) {
    /* TODO: game_api.h omits (s32 angle, OpaquePtr mtx); use matrixPitchMtx once updated. */
}

void matrixYawMtx(s32 angle, Mtx44 *mtx) {
    f32 sin_val = Sinf((u32)angle);
    f32 cos_val = Cosf(angle);
    f32 r0_x = mtx->m[0][0];
    f32 r0_y = mtx->m[0][1];
    f32 r0_z = mtx->m[0][2];
    f32 r2_x = mtx->m[2][0];
    f32 r2_y = mtx->m[2][1];
    f32 r2_z = mtx->m[2][2];

    mtx->m[0][0] = (r0_x * cos_val) - (r2_x * sin_val);
    mtx->m[0][1] = (r0_y * cos_val) - (r2_y * sin_val);
    mtx->m[0][2] = (r0_z * cos_val) - (r2_z * sin_val);

    mtx->m[2][0] = (r2_x * cos_val) + (r0_x * sin_val);
    mtx->m[2][1] = (r2_y * cos_val) + (r0_y * sin_val);
    mtx->m[2][2] = (r2_z * cos_val) + (r0_z * sin_val);
}

void matrixYaw(void) {
    /* TODO: game_api.h omits (s32 angle, OpaquePtr mtx); use matrixYawMtx once updated. */
}

void matrixID(OpaquePtr mtx_raw) {
    Mtx44 *mtx = mtx_raw;

    memset(mtx, 0, sizeof(*mtx));
    mtx->m[0][0] = 1.0f;
    mtx->m[1][1] = 1.0f;
    mtx->m[2][2] = 1.0f;
    mtx->m[3][3] = 1.0f;
}

s32 mathDiffAngle(s32 from_angle, s32 to_angle) {
    s32 diff = to_angle - from_angle;

    if (diff >= 0x8000) {
        return diff - 0x10000;
    }
    if (diff < -0x7FFF) {
        return diff + 0x10000;
    }
    return diff;
}

void matrixScaleRpyXyzBuild(const JfgTransform *src, Mtx44 *out_mtx) {
    f32 sin_r = Sinf((u32)(s32)src->rot_x);
    f32 cos_r = Cosf((s32)src->rot_x);
    f32 sin_p = Sinf((u32)(s32)src->rot_y);
    f32 cos_p = Cosf((s32)src->rot_y);
    f32 sin_y = Sinf((u32)(s32)src->rot_z);
    f32 cos_y = Cosf((s32)src->rot_z);
    f32 scale = src->scale;

    out_mtx->m[0][0] = (((sin_y * sin_r) * sin_p) + (cos_y * cos_r)) * scale;
    out_mtx->m[0][1] = (sin_y * cos_p) * scale;
    out_mtx->m[0][2] = (((sin_y * cos_r) * sin_p) - (sin_r * cos_y)) * scale;
    out_mtx->m[0][3] = 0.0f;

    out_mtx->m[1][0] = (((sin_r * cos_y) * sin_p) - (sin_y * cos_r)) * scale;
    out_mtx->m[1][1] = (cos_y * cos_p) * scale;
    out_mtx->m[1][2] = (((cos_y * cos_r) * sin_p) + (sin_y * sin_r)) * scale;
    out_mtx->m[1][3] = 0.0f;

    out_mtx->m[2][0] = (sin_r * cos_p) * scale;
    out_mtx->m[2][1] = (-sin_p) * scale;
    out_mtx->m[2][2] = (cos_p * cos_r) * scale;
    out_mtx->m[2][3] = 0.0f;

    out_mtx->m[3][0] = src->pos.x;
    out_mtx->m[3][1] = src->pos.y;
    out_mtx->m[3][2] = src->pos.z;
    out_mtx->m[3][3] = 1.0f;
}

void matrix_SCL_RPY_XYZ(s16 *transform_angles) {
    /* TODO: game_api.h omits OpaquePtr out_mtx; use matrixScaleRpyXyzBuild once updated. */
    (void)transform_angles;
}

void matrixRpyXyzBuild(const JfgTransform *src, Mtx44 *out_mtx) {
    f32 sin_r = Sinf((u32)(s32)src->rot_x);
    f32 cos_r = Cosf((s32)src->rot_x);
    f32 sin_p = Sinf((u32)(s32)src->rot_y);
    f32 cos_p = Cosf((s32)src->rot_y);
    f32 sin_y = Sinf((u32)(s32)src->rot_z);
    f32 cos_y = Cosf((s32)src->rot_z);

    out_mtx->m[0][0] = ((sin_y * sin_r) * sin_p) + (cos_y * cos_r);
    out_mtx->m[0][1] = sin_y * cos_p;
    out_mtx->m[0][2] = ((sin_y * cos_r) * sin_p) - (sin_r * cos_y);
    out_mtx->m[0][3] = 0.0f;

    out_mtx->m[1][0] = ((sin_r * cos_y) * sin_p) - (sin_y * cos_r);
    out_mtx->m[1][1] = cos_y * cos_p;
    out_mtx->m[1][2] = ((cos_y * cos_r) * sin_p) + (sin_y * sin_r);
    out_mtx->m[1][3] = 0.0f;

    out_mtx->m[2][0] = sin_r * cos_p;
    out_mtx->m[2][1] = -sin_p;
    out_mtx->m[2][2] = cos_p * cos_r;
    out_mtx->m[2][3] = 0.0f;

    out_mtx->m[3][0] = src->pos.x;
    out_mtx->m[3][1] = src->pos.y;
    out_mtx->m[3][2] = src->pos.z;
    out_mtx->m[3][3] = 1.0f;
}

void matrix_RPY_XYZ(s16 *transform_angles) {
    /* TODO: game_api.h omits OpaquePtr out_mtx; use matrixRpyXyzBuild once updated. */
    (void)transform_angles;
}

void matrixXyzYprSclBuild(const JfgTransform *src, Mtx44 *out_mtx) {
    f32 sin_r = Sinf((u32)(s32)src->rot_x);
    f32 cos_r = Cosf((s32)src->rot_x);
    f32 sin_p = Sinf((u32)(s32)src->rot_y);
    f32 cos_p = Cosf((s32)src->rot_y);
    f32 sin_y = Sinf((u32)(s32)src->rot_z);
    f32 cos_y = Cosf((s32)src->rot_z);
    f32 neg_cp = -cos_p;
    f32 scale = src->scale;

    out_mtx->m[0][0] = ((cos_r * cos_y) - ((sin_r * sin_p) * sin_y)) * scale;
    out_mtx->m[0][1] = ((cos_r * sin_y) + ((sin_r * sin_p) * cos_y)) * scale;
    out_mtx->m[0][2] = (sin_r * neg_cp) * scale;
    out_mtx->m[0][3] = 0.0f;

    out_mtx->m[1][0] = (neg_cp * sin_y) * scale;
    out_mtx->m[1][1] = (cos_p * cos_y) * scale;
    out_mtx->m[1][2] = sin_p * scale;
    out_mtx->m[1][3] = 0.0f;

    out_mtx->m[2][0] = ((sin_r * cos_y) + ((cos_r * sin_p) * sin_y)) * scale;
    out_mtx->m[2][1] = ((sin_r * sin_y) - ((cos_r * sin_p) * cos_y)) * scale;
    out_mtx->m[2][2] = (cos_r * cos_p) * scale;
    out_mtx->m[2][3] = 0.0f;

    out_mtx->m[3][0] =
        ((src->pos.x * out_mtx->m[0][0]) + (src->pos.y * out_mtx->m[1][0])) +
        (src->pos.z * out_mtx->m[2][0]);
    out_mtx->m[3][1] =
        ((src->pos.x * out_mtx->m[0][1]) + (src->pos.y * out_mtx->m[1][1])) +
        (src->pos.z * out_mtx->m[2][1]);
    out_mtx->m[3][2] =
        ((src->pos.x * out_mtx->m[0][2]) + (src->pos.y * out_mtx->m[1][2])) +
        (src->pos.z * out_mtx->m[2][2]);
    out_mtx->m[3][3] = 1.0f;
}

void matrix_XYZ_YPR_SCL(s16 *transform_angles) {
    /* TODO: game_api.h omits OpaquePtr out_mtx; use matrixXyzYprSclBuild once updated. */
    (void)transform_angles;
}

void matrixXyzYprBuild(const JfgTransform *src, Mtx44 *out_mtx) {
    f32 sin_r = Sinf((u32)(s32)src->rot_x);
    f32 cos_r = Cosf((s32)src->rot_x);
    f32 sin_p = Sinf((u32)(s32)src->rot_y);
    f32 cos_p = Cosf((s32)src->rot_y);
    f32 sin_y = Sinf((u32)(s32)src->rot_z);
    f32 cos_y = Cosf((s32)src->rot_z);
    f32 neg_cp = -cos_p;

    out_mtx->m[0][0] = (cos_r * cos_y) - ((sin_r * sin_p) * sin_y);
    out_mtx->m[0][1] = (cos_r * sin_y) + ((sin_r * sin_p) * cos_y);
    out_mtx->m[0][2] = sin_r * neg_cp;
    out_mtx->m[0][3] = 0.0f;

    out_mtx->m[1][0] = neg_cp * sin_y;
    out_mtx->m[1][1] = cos_p * cos_y;
    out_mtx->m[1][2] = sin_p;
    out_mtx->m[1][3] = 0.0f;

    out_mtx->m[2][0] = (sin_r * cos_y) + ((cos_r * sin_p) * sin_y);
    out_mtx->m[2][1] = (sin_r * sin_y) - ((cos_r * sin_p) * cos_y);
    out_mtx->m[2][2] = cos_r * cos_p;
    out_mtx->m[2][3] = 0.0f;

    out_mtx->m[3][0] =
        ((src->pos.x * out_mtx->m[0][0]) + (src->pos.y * out_mtx->m[1][0])) +
        (src->pos.z * out_mtx->m[2][0]);
    out_mtx->m[3][1] =
        ((src->pos.x * out_mtx->m[0][1]) + (src->pos.y * out_mtx->m[1][1])) +
        (src->pos.z * out_mtx->m[2][1]);
    out_mtx->m[3][2] =
        ((src->pos.x * out_mtx->m[0][2]) + (src->pos.y * out_mtx->m[1][2])) +
        (src->pos.z * out_mtx->m[2][2]);
    out_mtx->m[3][3] = 1.0f;
}

void matrix_XYZ_YPR(s16 *transform_angles) {
    /* TODO: game_api.h omits OpaquePtr out_mtx; use matrixXyzYprBuild once updated. */
    (void)transform_angles;
}

void matrixTransposeVectorMultiply(OpaquePtr mtx_raw, OpaquePtr in_vec_raw, OpaquePtr out_vec_raw) {
    const Mtx44 *mtx = mtx_raw;
    const Vec4f *in_vec = in_vec_raw;
    Vec4f *out_vec = out_vec_raw;
    f32 vx = in_vec->x;
    f32 vy = in_vec->y;
    f32 vz = in_vec->z;
    f32 vw = in_vec->w;

    out_vec->x = (((vx * mtx->m[0][0]) + (vy * mtx->m[0][1])) + (vz * mtx->m[0][2])) + (vw * mtx->m[0][3]);
    out_vec->y = (((vx * mtx->m[1][0]) + (vy * mtx->m[1][1])) + (vz * mtx->m[1][2])) + (vw * mtx->m[1][3]);
    out_vec->z = (((vx * mtx->m[2][0]) + (vy * mtx->m[2][1])) + (vz * mtx->m[2][2])) + (vw * mtx->m[2][3]);
    out_vec->w = (((vx * mtx->m[3][0]) + (vy * mtx->m[3][1])) + (vz * mtx->m[3][2])) + (vw * mtx->m[3][3]);
}
