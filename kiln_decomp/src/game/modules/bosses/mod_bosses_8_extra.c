/* Water boss tentacle simulation and depth-sorted sprite rendering. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b15.h"

void BTSBWaterBoss(OpaquePtr boss_obj_raw) {
    JfgWaterBossObj *boss_obj = boss_obj_raw;
    Wave6aModsBossesJfgWaterBossState *boss_state = boss_obj->state;
    JfgWaterBossWorkspace *ws = jfgWaterBossWorkspace();
    JfgWaterBossMeshPart *part = boss_obj->mesh->parts;
    JfgWaterBossObj *player_obj;
    Vec3f wave_pos;
    Vec3f push_pos;
    f32 dx;
    f32 dz;
    f32 player_dist;
    f32 blend_t;
    f32 wave_val;
    s32 smooth_param;
    s32 smooth_delta;
    s32 seg_phase;
    s32 arm_idx;
    s32 seg_idx;
    s32 rev_idx;

    if (boss_state->ws == NULL) {
        s16 init_yaw;
        f32 scale_param = (f32)boss_state->parent->state->scale_param_02;

        boss_state->ws = ws;
        gMod152_waterbossdrawsprites_bss_14 = scale_param / JFG_WATER_BOSS_SCALE_DIVISOR;
        player_obj = jfgWaterBossObjFromWord(objGetPlayerNo(0));
        gMod152_waterbossdrawsprites_bss_16 = player_obj;

        init_yaw = (s16)Arctanf(
            player_obj->pos.x - boss_obj->pos.x,
            player_obj->pos.z - boss_obj->pos.z
        );

        ws->wave_phase = 0;
        ws->smooth_timer = 0;
        ws->smooth_speed = JFG_WATER_BOSS_SMOOTH_SPEED;
        ws->cur_yaw = init_yaw;
        ws->start_yaw = init_yaw;
        ws->target_yaw = init_yaw;
        ws->state = JFG_WATER_BOSS_STATE_IDLE;
        ws->blend_progress = 0;
        ws->blend_step = 0;

        for (arm_idx = 0; arm_idx < JFG_WATER_BOSS_ARM_COUNT; arm_idx += 1) {
            JfgWaterBossTentacle *tentacle = &ws->tentacles[arm_idx];

            tentacle->reserved_80 = 0;
            tentacle->wave_angle = (s16)mathRnd(0, 0xFFFF);
            tentacle->wave_speed = (s16)mathRnd(JFG_WATER_BOSS_SEG_SPEED_MIN, JFG_WATER_BOSS_SEG_SPEED_MAX);
            tentacle->yaw_cur = init_yaw;
            tentacle->yaw_start = init_yaw;
            tentacle->yaw_target = init_yaw;
        }
    }

    player_obj = gMod152_waterbossdrawsprites_bss_16;
    dx = player_obj->pos.x - boss_obj->pos.x;
    dz = player_obj->pos.z - boss_obj->pos.z;
    player_dist = sqrtf((dx * dx) + (dz * dz));
    jfgWaterBossSetPlayerDist(player_dist);

    switch ((s32)ws->state) {
    case JFG_WATER_BOSS_STATE_IDLE:
        if (player_dist < (gMod152_waterbossdrawsprites_data_2 * gMod152_waterbossdrawsprites_bss_14)) {
            ws->state = JFG_WATER_BOSS_STATE_TRANSITION;
            ws->blend_progress = 0;
            ws->blend_step = JFG_WATER_BOSS_BLEND_STEP_OUT;
        }
        break;
    case JFG_WATER_BOSS_STATE_PUSH:
        if ((JFG_WATER_BOSS_PUSH_MAX_DIST * gMod152_waterbossdrawsprites_bss_14) < player_dist) {
            ws->state = JFG_WATER_BOSS_STATE_TRANSITION;
            ws->blend_progress = JFG_WATER_BOSS_BLEND_MAX;
            ws->blend_step = JFG_WATER_BOSS_BLEND_STEP_IN;
        }
        break;
    default:
        break;
    }

    ws->wave_phase = (s16)(ws->wave_phase - (iDeltaTime * JFG_WATER_BOSS_WAVE_PHASE_STEP));
    smooth_param = (ws->smooth_timer < JFG_WATER_BOSS_SMOOTH_LIMIT)
        ? ws->smooth_timer
        : JFG_WATER_BOSS_SMOOTH_LIMIT;
    ws->cur_yaw = (s16)(s32)SmoothValue(
        ws->start_yaw,
        ws->target_yaw,
        (u16)(smooth_param & 0xFFFF)
    );

    smooth_delta = (s32)ws->smooth_speed * iDeltaTime;
    ws->smooth_timer += smooth_delta;
    if ((smooth_delta + ws->smooth_timer) >= JFG_WATER_BOSS_SMOOTH_RESET) {
        ws->start_yaw = ws->cur_yaw;
        ws->target_yaw = (s16)mathRnd(0, 0xFFFF);
        ws->smooth_timer = 0;
    }

    ws->blend_progress = (s16)(ws->blend_progress + (ws->blend_step * iDeltaTime));
    if (ws->blend_progress >= JFG_WATER_BOSS_BLEND_MAX) {
        ws->state = JFG_WATER_BOSS_STATE_PUSH;
    } else if (ws->blend_progress <= 0) {
        ws->state = JFG_WATER_BOSS_STATE_IDLE;
    }

    for (arm_idx = 0; arm_idx < JFG_WATER_BOSS_ARM_COUNT; arm_idx += 1) {
        JfgWaterBossTentacle *tentacle = &ws->tentacles[arm_idx];
        f32 *tentacle_f32 = jfgWaterBossTentacleAsF32(tentacle);

        tentacle->wave_angle = (s16)(tentacle->wave_angle + (tentacle->wave_speed * iDeltaTime));

        switch ((s32)ws->state) {
        case JFG_WATER_BOSS_STATE_IDLE:
            for (seg_idx = 0; seg_idx < JFG_WATER_BOSS_SEG_COUNT; seg_idx += 1) {
                GetWaveAboutPosition(
                    boss_obj,
                    tentacle_f32,
                    seg_idx + 1,
                    &wave_pos.x,
                    &wave_pos.y,
                    &wave_pos.z
                );
                tentacle->segments[seg_idx].pos = wave_pos;
            }
            break;
        case JFG_WATER_BOSS_STATE_TRANSITION:
            for (seg_idx = 0; seg_idx < JFG_WATER_BOSS_SEG_COUNT; seg_idx += 1) {
                blend_t = (Cosf(((s32)ws->blend_progress << 8) + 0x8000) + 1.0f) * 0.5f;
                GetWaveAboutPosition(
                    boss_obj,
                    tentacle_f32,
                    seg_idx + 1,
                    &wave_pos.x,
                    &wave_pos.y,
                    &wave_pos.z
                );
                GetPushPosition(
                    boss_obj,
                    tentacle_f32,
                    seg_idx + 1,
                    &push_pos.x,
                    &push_pos.y,
                    &push_pos.z
                );
                tentacle->segments[seg_idx].pos.x = ((push_pos.x - wave_pos.x) * blend_t) + wave_pos.x;
                tentacle->segments[seg_idx].pos.y = ((push_pos.y - wave_pos.y) * blend_t) + wave_pos.y;
                tentacle->segments[seg_idx].pos.z = ((push_pos.z - wave_pos.z) * blend_t) + wave_pos.z;
            }
            break;
        case JFG_WATER_BOSS_STATE_PUSH:
            for (seg_idx = 0; seg_idx < JFG_WATER_BOSS_SEG_COUNT; seg_idx += 1) {
                GetPushPosition(
                    boss_obj,
                    tentacle_f32,
                    seg_idx + 1,
                    &wave_pos.x,
                    &wave_pos.y,
                    &wave_pos.z
                );
                tentacle->segments[seg_idx].pos = wave_pos;
            }
            break;
        default:
            break;
        }

        seg_phase = JFG_WATER_BOSS_SEG_PHASE_INIT;
        for (rev_idx = JFG_WATER_BOSS_SEG_COUNT - 1; rev_idx >= 0; rev_idx -= 1) {
            JfgWaterBossSegment *seg = &tentacle->segments[rev_idx];

            wave_val = Sinf((u32)((s32)ws->wave_phase - seg_phase + 8)) / gMod152_waterbossdrawsprites_data_4;
            seg_phase += JFG_WATER_BOSS_SEG_PHASE_STEP;
            seg->scale = (wave_val + gMod152_waterbossdrawsprites_data_3) * gMod152_waterbossdrawsprites_bss_14;

            part->prev_pos = part->pos;
            part->pos = seg->pos;
            part->radius_24 = seg->scale * JFG_WATER_BOSS_SEG_RADIUS_SCALE;
            part->scale_28 = seg->scale * JFG_WATER_BOSS_SEG_RADIUS_SCALE;
            part += 1;
        }
    }
}

s32 WaterBossDrawSprites(
    OpaquePtr boss_obj_raw,
    s32 dl_ptr_word,
    s32 mtx_idx_word,
    s32 vtx_ptr_word,
    s32 sprite_tex,
    s32 sprite_flags,
    u8 sprite_alpha,
    s32 pass_mode
) {
    JfgWaterBossObj *boss_obj = boss_obj_raw;
    Wave6aModsBossesJfgWaterBossState *boss_state = boss_obj->state;
    JfgWaterBossWorkspace *ws = jfgWaterBossWorkspace();
    JfgWaterBossSpriteSortEntry *sort_buf = jfgWaterBossSortBuffer();
    s32 sprite_count = 0;
    s32 arm_idx;
    s32 seg_idx;
    s32 idx;

    if (boss_state->ws == NULL) {
        return 0;
    }

    for (arm_idx = 0; arm_idx < JFG_WATER_BOSS_ARM_COUNT; arm_idx += 1) {
        s32 is_masked = (boss_state->part_mask & (1U << arm_idx)) != 0;

        for (seg_idx = 0; seg_idx < JFG_WATER_BOSS_SEG_COUNT; seg_idx += 1) {
            if (is_masked == (pass_mode != 0)) {
                JfgWaterBossSegment *seg = &ws->tentacles[arm_idx].segments[seg_idx];
                f32 proj_z = camGetProjZ(seg->pos.x, seg->pos.y, seg->pos.z);

                sort_buf[sprite_count].neg_proj_z = -proj_z;
                sort_buf[sprite_count].arm_idx = (u8)arm_idx;
                sort_buf[sprite_count].seg_idx = (u8)seg_idx;
                sprite_count += 1;
            }
        }
    }

    if (sprite_count == 0) {
        return 0;
    }

    if (sprite_count > 1) {
        s32 swapped;

        do {
            swapped = 0;
            for (idx = 0; idx < (sprite_count - 1); idx += 1) {
                if (sort_buf[idx].neg_proj_z < sort_buf[idx + 1].neg_proj_z) {
                    JfgWaterBossSpriteSortEntry swap_entry = sort_buf[idx];

                    sort_buf[idx] = sort_buf[idx + 1];
                    sort_buf[idx + 1] = swap_entry;
                    swapped = 1;
                }
            }
        } while (swapped != 0);
    }

    for (idx = 0; idx < sprite_count; idx += 1) {
        JfgWaterBossSpriteSortEntry *entry = &sort_buf[idx];
        JfgWaterBossSegment *seg = &ws->tentacles[entry->arm_idx].segments[entry->seg_idx];

        jfgWaterBossCallDoSpriteDirect(
            dl_ptr_word,
            mtx_idx_word,
            vtx_ptr_word,
            sprite_tex,
            (s16)(s32)seg->pos.x,
            (s16)(s32)seg->pos.y,
            (s16)(s32)seg->pos.z,
            seg->scale,
            sprite_flags,
            sprite_alpha
        );
    }

    return 0;
}
