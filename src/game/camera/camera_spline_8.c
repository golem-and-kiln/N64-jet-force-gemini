/* Table-driven sine and two-argument arctangent math utilities. */

#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b04.h"

f32 Sinf(u32 angle) {
    const f32 *sin_table = camGetSinTable();
    u32 idx = (angle >> 4) & 0x3FFU;
    f32 val;

    if ((angle & (u32)JFG_ANGLE_QUARTER) != 0U) {
        if ((angle & 0xFU) != 0U) {
            idx += 1U;
        }
        idx = (u32)JFG_TRIG_TABLE_LEN - idx;
    }

    val = sin_table[idx];
    if ((angle & (u32)JFG_ANGLE_HALF) != 0U) {
        val = -val;
    }
    return val;
}

s32 Arctanf(f32 x, f32 y) {
    const s16 *atan_table = camGetAtanTable();
    s32 base_angle = 0;
    s32 idx;

    if ((x == 0.0f) && (y == 0.0f)) {
        return 0;
    }

    if (x >= 0.0f) {
        if (y < 0.0f) {
            f32 tmp = x;
            x = -y;
            y = tmp;
            base_angle = JFG_ANGLE_QUARTER;
        }
    } else {
        x = -x;
        if (y < 0.0f) {
            y = -y;
            base_angle = JFG_ANGLE_HALF;
        } else {
            f32 tmp = x;
            x = y;
            y = tmp;
            base_angle = JFG_ANGLE_3QUARTER;
        }
    }

    if (x < y) {
        idx = (s32)(((u32)(s32)((x / y) * 2048.0f) & 0xFFEU) >> 1);
        return (base_angle + (s32)atan_table[idx]) & JFG_ANGLE_MASK;
    }

    idx = (s32)(((u32)(s32)((y / x) * 2048.0f) & 0xFFEU) >> 1);
    return ((base_angle + JFG_ANGLE_QUARTER) - (s32)atan_table[idx]) & JFG_ANGLE_MASK;
}

s16 ArctanfQuadrantSwap(f32 value) {
    return (s16)Arctanf(value, 1.0f);
}
