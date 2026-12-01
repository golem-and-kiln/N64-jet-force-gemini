/* 4x4 floating/fixed matrix operations, PRNG, triangle XZ containment, and interpolated sine/cosine math. */

#include "game_api.h"
#include "subsystems/wave1_pilot_b00.h"

f32 mathMtxXFMF(OpaquePtr mtx_raw, f32 x, f32 y, f32 z, f32 *out_x, f32 *out_y, f32 *out_z) {
    const Mtx44 *mtx = mtx_raw;

    *out_x = mtx->m[3][0] + ((mtx->m[0][0] * x) + (mtx->m[1][0] * y) + (mtx->m[2][0] * z));
    *out_y = mtx->m[3][1] + ((mtx->m[0][1] * x) + (mtx->m[1][1] * y) + (mtx->m[2][1] * z));
    *out_z = mtx->m[3][2] + ((mtx->m[0][2] * x) + (mtx->m[1][2] * y) + (mtx->m[2][2] * z));
    return 0.0f;
}

void mathMtxFastXFMF(OpaquePtr mtx_raw, OpaquePtr in_vec_raw, OpaquePtr out_vec_raw) {
    const Mtx44 *mtx = mtx_raw;
    const Vec3f *in_vec = in_vec_raw;
    Vec3f *out_vec = out_vec_raw;
    f32 x = in_vec->x;
    f32 y = in_vec->y;
    f32 z = in_vec->z;

    out_vec->x = ((x * mtx->m[0][0]) + (y * mtx->m[1][0])) + (z * mtx->m[2][0]);
    out_vec->y = ((x * mtx->m[0][1]) + (y * mtx->m[1][1])) + (z * mtx->m[2][1]);
    out_vec->z = ((x * mtx->m[0][2]) + (y * mtx->m[1][2])) + (z * mtx->m[2][2]);
}

void mathMtxCatF(OpaquePtr lhs_raw, OpaquePtr rhs_raw, OpaquePtr out_raw) {
    const Mtx44 *lhs = lhs_raw;
    const Mtx44 *rhs = rhs_raw;
    Mtx44 *out = out_raw;
    s32 row;
    s32 col;

    for (row = 0; row < 4; row++) {
        f32 r0 = lhs->m[row][0];
        f32 r1 = lhs->m[row][1];
        f32 r2 = lhs->m[row][2];
        f32 r3 = lhs->m[row][3];

        for (col = 0; col < 4; col++) {
            out->m[row][col] =
                ((r1 * rhs->m[1][col]) + (r2 * rhs->m[2][col])) +
                ((r0 * rhs->m[0][col]) + (r3 * rhs->m[3][col]));
        }
    }
}

void mathMtxF2L(OpaquePtr src_raw, OpaquePtr dst_raw) {
    const Mtx44 *src = src_raw;
    JfgMtxFixed44 *dst = dst_raw;
    s32 row;
    s32 col;

    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            s32 fixed_val = (s32)(src->m[row][col] * 65536.0f);
            dst->int_part[row][col] = (s16)((u32)fixed_val >> 16);
            dst->frac_part[row][col] = (u16)fixed_val;
        }
    }
}

void mathSeed(s32 seed) {
    gEngineDataVar_258 = seed;
}

s32 mathRnd(s32 min_val, s32 max_val) {
    u64 state = (u64)(s64)gEngineDataVar_258;
    u64 mixed = ((state << 63) >> 31) | ((state << 31) >> 32);
    u64 shifted;
    s32 next_state;
    u32 span;

    mixed ^= (state << 44) >> 32;
    shifted = (mixed >> 20) & 0xFFFU;
    next_state = (s32)(shifted ^ mixed);
    gEngineDataVar_258 = next_state;

    span = (u32)((max_val - min_val) + 1);
    if (span == 0U) {
        return min_val;
    }
    return (s32)((u32)(next_state - min_val) % span) + min_val;
}

void mathSquashY(OpaquePtr mtx_raw, f32 scale_y) {
    Mtx44 *mtx = mtx_raw;

    mtx->m[1][0] *= scale_y;
    mtx->m[1][1] *= scale_y;
    mtx->m[1][2] *= scale_y;
}

void mathTransY(OpaquePtr mtx_raw, f32 offset_y) {
    Mtx44 *mtx = mtx_raw;

    mtx->m[3][0] += mtx->m[1][0] * offset_y;
    mtx->m[3][1] += mtx->m[1][1] * offset_y;
    mtx->m[3][2] += mtx->m[1][2] * offset_y;
}

void mathRpyXyzMtxBuild(Mtx44 *out_mtx, const JfgTransform *src) {
    f32 sin_r = (f32)mathSinInterp((u32)(s32)src->rot_x) * JFG_Q16_INV_SCALE;
    f32 cos_r = (f32)mathCosInterp(src->rot_x) * JFG_Q16_INV_SCALE;
    f32 sin_p = (f32)mathSinInterp((u32)(s32)src->rot_y) * JFG_Q16_INV_SCALE;
    f32 cos_p = (f32)mathCosInterp(src->rot_y) * JFG_Q16_INV_SCALE;
    f32 sin_y = (f32)mathSinInterp((u32)(s32)src->rot_z) * JFG_Q16_INV_SCALE;
    f32 cos_y = (f32)mathCosInterp(src->rot_z) * JFG_Q16_INV_SCALE;

    out_mtx->m[0][0] = (cos_r * cos_y) - ((sin_p * sin_y) * sin_r);
    out_mtx->m[0][1] = ((sin_p * cos_y) * sin_r) + (cos_r * sin_y);
    out_mtx->m[0][2] = -(sin_r * cos_p);
    out_mtx->m[0][3] = 0.0f;

    out_mtx->m[1][0] = -(cos_p * sin_y);
    out_mtx->m[1][1] = cos_p * cos_y;
    out_mtx->m[1][2] = sin_p;
    out_mtx->m[1][3] = 0.0f;

    out_mtx->m[2][0] = ((sin_p * sin_y) * cos_r) + (sin_r * cos_y);
    out_mtx->m[2][1] = (sin_r * sin_y) - ((sin_p * cos_y) * cos_r);
    out_mtx->m[2][2] = cos_r * cos_p;
    out_mtx->m[2][3] = 0.0f;

    out_mtx->m[3][0] =
        ((out_mtx->m[1][0] * src->pos.y) + (out_mtx->m[0][0] * src->pos.x)) +
        (out_mtx->m[2][0] * src->pos.z);
    out_mtx->m[3][1] =
        ((out_mtx->m[1][1] * src->pos.y) + (out_mtx->m[0][1] * src->pos.x)) +
        (out_mtx->m[2][1] * src->pos.z);
    out_mtx->m[3][2] =
        ((out_mtx->m[1][2] * src->pos.y) + (out_mtx->m[0][2] * src->pos.x)) +
        (out_mtx->m[2][2] * src->pos.z);
    out_mtx->m[3][3] = 1.0f;
}

void mathRpyXyzMtx(s32 out_mtx_addr, s16 *src_raw) {
    /* TODO: game_api.h declares arg0 as s32 instead of OpaquePtr; use mathRpyXyzMtxBuild once updated. */
    (void)out_mtx_addr;
    (void)src_raw;
}

void mathRSMtxBuild(s32 angle, f32 scale_xz, f32 scale_y, Mtx44 *out_mtx) {
    f32 sin_val = Sinf((u32)angle);
    f32 cos_val = Cosf(angle);
    f32 sin_scaled = sin_val * scale_xz;
    f32 cos_scaled = cos_val * scale_xz;

    out_mtx->m[0][0] = cos_scaled;
    out_mtx->m[0][1] = sin_scaled * scale_y;
    out_mtx->m[0][2] = 0.0f;
    out_mtx->m[0][3] = 0.0f;

    out_mtx->m[1][0] = -sin_scaled;
    out_mtx->m[1][1] = cos_scaled * scale_y;
    out_mtx->m[1][2] = 0.0f;
    out_mtx->m[1][3] = 0.0f;

    out_mtx->m[2][0] = 0.0f;
    out_mtx->m[2][1] = 0.0f;
    out_mtx->m[2][2] = scale_xz;
    out_mtx->m[2][3] = 0.0f;

    out_mtx->m[3][0] = 0.0f;
    out_mtx->m[3][1] = 0.0f;
    out_mtx->m[3][2] = 0.0f;
    out_mtx->m[3][3] = 1.0f;
}

void mathRSMtx(void) {
    /* TODO: game_api.h omits (s32 angle, f32 scale_xz, f32 scale_y, OpaquePtr out_mtx); use mathRSMtxBuild. */
}

void mathOneFloatRPY(s16 *angles, OpaquePtr vec_raw) {
    Vec3f *vec = vec_raw;
    f32 x = vec->x;
    f32 y = vec->y;
    f32 z = vec->z;
    f32 sin_val;
    f32 cos_val;
    f32 next_a;
    f32 next_b;

    sin_val = Sinf((u32)(s32)angles[2]);
    cos_val = Cosf((s32)angles[2]);
    next_a = (x * cos_val) - (y * sin_val);
    next_b = (y * cos_val) + (x * sin_val);
    x = next_a;
    y = next_b;

    sin_val = Sinf((u32)(s32)angles[1]);
    cos_val = Cosf((s32)angles[1]);
    next_a = (y * cos_val) - (z * sin_val);
    next_b = (z * cos_val) + (y * sin_val);
    y = next_a;
    z = next_b;

    sin_val = Sinf((u32)(s32)angles[0]);
    cos_val = Cosf((s32)angles[0]);
    next_a = (x * cos_val) + (z * sin_val);
    next_b = (z * cos_val) - (x * sin_val);
    x = next_a;
    z = next_b;

    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void mathOneFloatYPR(s16 *angles, OpaquePtr vec_raw) {
    Vec3f *vec = vec_raw;
    f32 x = vec->x;
    f32 y = vec->y;
    f32 z = vec->z;
    f32 sin_val;
    f32 cos_val;
    f32 next_a;
    f32 next_b;

    sin_val = Sinf((u32)(s32)angles[0]);
    cos_val = Cosf((s32)angles[0]);
    next_a = (x * cos_val) + (z * sin_val);
    next_b = (z * cos_val) - (x * sin_val);
    x = next_a;
    z = next_b;

    sin_val = Sinf((u32)(s32)angles[1]);
    cos_val = Cosf((s32)angles[1]);
    next_a = (y * cos_val) - (z * sin_val);
    next_b = (z * cos_val) + (y * sin_val);
    y = next_a;
    z = next_b;

    sin_val = Sinf((u32)(s32)angles[2]);
    cos_val = Cosf((s32)angles[2]);
    next_a = (x * cos_val) - (y * sin_val);
    next_b = (y * cos_val) + (x * sin_val);
    x = next_a;
    y = next_b;

    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void mathOneFloatPY(s16 *angles, OpaquePtr vec_raw) {
    Vec3f *vec = vec_raw;
    f32 z = vec->z;
    f32 sin_p = Sinf((u32)(s32)angles[1]);
    f32 cos_p = Cosf((s32)angles[1]);
    f32 sin_y = Sinf((u32)(s32)angles[0]);
    f32 cos_y = Cosf((s32)angles[0]);
    f32 out_y = -(z * sin_p);
    f32 z_pitched = z * cos_p;

    vec->x = z_pitched * sin_y;
    vec->y = out_y;
    vec->z = z_pitched * cos_y;
}

s32 mathXZInTri(s32 x, s32 z, OpaquePtr v0_raw, OpaquePtr v1_raw, OpaquePtr v2_raw) {
    const Vec3s *v0 = v0_raw;
    const Vec3s *v1 = v1_raw;
    const Vec3s *v2 = v2_raw;
    s32 side0;
    s32 side1;
    s32 side2;

    side0 = ((((v1->z - v0->z) * (x - v0->x)) - ((v1->x - v0->x) * (z - v0->z))) >= 0) ? 1 : 0;
    side1 = ((((v2->z - v1->z) * (x - v1->x)) - ((v2->x - v1->x) * (z - v1->z))) >= 0) ? 1 : 0;
    if (side0 != side1) {
        return 0;
    }

    side2 = ((((v0->z - v2->z) * (x - v2->x)) - ((v0->x - v2->x) * (z - v2->z))) >= 0) ? 1 : 0;
    return (side1 == side2) ? 1 : 0;
}

void mathTranslateMtx(OpaquePtr mtx_raw, s32 tx_bits, s32 ty_bits, s32 tz_bits) {
    Mtx44 *mtx = mtx_raw;

    memset(mtx, 0, sizeof(*mtx));
    mtx->m[0][0] = 1.0f;
    mtx->m[1][1] = 1.0f;
    mtx->m[2][2] = 1.0f;
    mtx->m[3][0] = mathBitsToFloat((u32)tx_bits);
    mtx->m[3][1] = mathBitsToFloat((u32)ty_bits);
    mtx->m[3][2] = mathBitsToFloat((u32)tz_bits);
    mtx->m[3][3] = 1.0f;
}

void mathScaleMtx(OpaquePtr mtx_raw, s32 sx_bits, s32 sy_bits, s32 sz_bits) {
    Mtx44 *mtx = mtx_raw;

    memset(mtx, 0, sizeof(*mtx));
    mtx->m[0][0] = mathBitsToFloat((u32)sx_bits);
    mtx->m[1][1] = mathBitsToFloat((u32)sy_bits);
    mtx->m[2][2] = mathBitsToFloat((u32)sz_bits);
    mtx->m[3][3] = 1.0f;
}

s32 mathCosInterp(s16 angle) {
    return mathSinInterp((u32)((s32)angle + 0x4000));
}

s32 mathSinInterp(u32 angle) {
    /* TODO: gEngineDataVar_513 is typed as s32 in game_api.h; it is actually a u16[1026] sine LUT. */
    const void *table_raw = &gEngineDataVar_513;
    const u16 *sin_table = table_raw;
    u32 folded_angle = angle;
    u32 table_idx;
    u32 base_val;
    u32 next_val;
    u32 interp;
    s32 result;

    if ((folded_angle & 0x4000U) != 0U) {
        folded_angle ^= 0x7FFFU;
    }
    table_idx = (folded_angle >> 4) & 0x3FFU;
    base_val = sin_table[table_idx];
    next_val = sin_table[table_idx + 1U];
    interp = ((next_val - base_val) * (folded_angle & 0xFU)) >> 3;
    result = (s32)((base_val << 1) + interp);
    if ((angle & 0x8000U) != 0U) {
        result = -result;
    }
    return result;
}
