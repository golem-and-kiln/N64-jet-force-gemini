/* Jet Force Gemini modules/bosses module (mod_bosses_9): implements SmoothValue angular easing. */

#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b16.h"

f32 SmoothValue(s16 start_angle, s16 target_angle, u16 progress) {
    s16 angle_diff = (s16)mathDiffAngle((s32)start_angle, (s32)target_angle);
    f32 ease = (Sinf((u32)(((s32)progress >> 1) + JFG_SMOOTH_PHASE_OFFSET)) + 1.0f) * 0.5f;

    return (ease * (f32)angle_diff) + (f32)start_angle;
}
