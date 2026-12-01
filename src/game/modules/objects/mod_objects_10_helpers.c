/* Animation sequence cubic spline and linear curve sampling helper. */

#include <stddef.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b01.h"

void animseqSampleCurve(OpaquePtr node_raw, f32 t, f32 *out_val, f32 *out_deriv, u32 channel) {
    const JfgAnimCurveNode *node = node_raw;
    const JfgAnimCurveNode *node_prev = node->prev;
    const JfgAnimCurveNode *node_next = node->next;
    const JfgAnimCurveNode *node_next2 = node_next->next;
    f32 samples[4];
    s32 is_angle = 0;
    s32 i;
    s32 j;

    switch (channel) {
    case JFG_CURVE_CHAN_POS_X:
        samples[0] = node_prev->pos.x;
        samples[1] = node->pos.x;
        samples[2] = node_next->pos.x;
        samples[3] = node_next2->pos.x;
        break;
    case JFG_CURVE_CHAN_POS_Y:
        samples[0] = node_prev->pos.y;
        samples[1] = node->pos.y;
        samples[2] = node_next->pos.y;
        samples[3] = node_next2->pos.y;
        break;
    case JFG_CURVE_CHAN_POS_Z:
        samples[0] = node_prev->pos.z;
        samples[1] = node->pos.z;
        samples[2] = node_next->pos.z;
        samples[3] = node_next2->pos.z;
        break;
    case JFG_CURVE_CHAN_ROT_X:
        is_angle = 1;
        samples[0] = (f32)node_prev->rot[0];
        samples[1] = (f32)node->rot[0];
        samples[2] = (f32)node_next->rot[0];
        samples[3] = (f32)node_next2->rot[0];
        break;
    case JFG_CURVE_CHAN_ROT_Y:
        is_angle = 1;
        samples[0] = (f32)node_prev->rot[1];
        samples[1] = (f32)node->rot[1];
        samples[2] = (f32)node_next->rot[1];
        samples[3] = (f32)node_next2->rot[1];
        break;
    case JFG_CURVE_CHAN_ROT_Z:
        is_angle = 1;
        samples[0] = (f32)node_prev->rot[2];
        samples[1] = (f32)node->rot[2];
        samples[2] = (f32)node_next->rot[2];
        samples[3] = (f32)node_next2->rot[2];
        break;
    default:
        samples[0] = node_prev->scale;
        samples[1] = node->scale;
        samples[2] = node_next->scale;
        samples[3] = node_next2->scale;
        break;
    }

    if (is_angle != 0) {
        for (i = 0; i < 3; i++) {
            f32 diff = samples[i + 1] - samples[i];

            if (diff > JFG_CURVE_ANGLE_HALF_TURN) {
                for (j = i + 1; j < 4; j++) {
                    samples[j] -= JFG_CURVE_ANGLE_FULL_TURN;
                }
            } else if (diff < -JFG_CURVE_ANGLE_HALF_TURN) {
                for (j = i + 1; j < 4; j++) {
                    samples[j] += JFG_CURVE_ANGLE_FULL_TURN;
                }
            }
        }
    }

    if (node->is_linear != 0U) {
        if (out_val != NULL) {
            *out_val = ((samples[2] - samples[1]) * t) + samples[1];
        }
        if (out_deriv != NULL) {
            *out_deriv = samples[2] - samples[1];
        }
    } else {
        f32 p0 = samples[0];
        f32 p1 = samples[1];
        f32 p2 = samples[2];
        f32 p3 = samples[3];
        f32 p0_scaled = gMod047_animseqmuzzleflash_data_7 * p0;
        f32 coeff0 = p1;
        f32 coeff1 = (p2 * gMod047_animseqmuzzleflash_data_8) + p0_scaled;
        f32 coeff2 = (p3 * gMod047_animseqmuzzleflash_data_9) +
                     ((gMod047_animseqmuzzleflash_data_10 * p0) +
                      (gMod047_animseqmuzzleflash_data_11 * p1) +
                      (gMod047_animseqmuzzleflash_data_12 * p2));
        f32 coeff3 = (p3 * gMod047_animseqmuzzleflash_data_13) +
                     (p0_scaled +
                      (gMod047_animseqmuzzleflash_data_14 * p1) +
                      (gMod047_animseqmuzzleflash_data_15 * p2));

        if (out_val != NULL) {
            *out_val = (((((coeff3 * t) + coeff2) * t) + coeff1) * t) + coeff0;
        }
        if (out_deriv != NULL) {
            *out_deriv = ((((coeff3 * 3.0f) * t) + (2.0f * coeff2)) * t) + coeff1;
        }
    }
}
