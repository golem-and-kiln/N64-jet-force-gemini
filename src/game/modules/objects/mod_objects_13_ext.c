/* Ambient butterfly search, Doppler point audio, vertex position lookup, electrocution, and firework init. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b05.h"

OpaquePtr butterflyinit_step_1(f32 x, f32 y, f32 z, f32 max_dist, s32 ignore_y) {
    s32 idx = 0;
    s32 count = 0;
    BytePtr *obj_list = objGetObjList(&idx, &count);

    while (idx < count) {
        JfgB05Object *obj = jfgB05ObjFromBytes(obj_list[idx]);
        idx++;

        if (obj->obj_type == JFG_BUTTERFLY_TARGET_OBJ_TYPE) {
            f32 dx = obj->pos.x - x;
            f32 dz = obj->pos.z - z;
            f32 dist;

            if (ignore_y == 0) {
                f32 dy = obj->pos.y - y;
                dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
            } else {
                dist = sqrtf((dx * dx) + (dz * dz));
            }

            if (dist < max_dist) {
                return obj;
            }
        }
    }

    return NULL;
}

void dopplerPointInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB05Object *obj = obj_raw;
    const JfgB05DopplerSetup *setup = setup_raw;
    JfgB05DopplerState *state = obj->state.doppler;

    state->sfx_id = setup->sfx_id;
    state->pitch_offset = 1.0f;
    state->prev_dist = 0.0f;
}

void dopplerPointControl(OpaquePtr obj_raw, s32 delta_time) {
    JfgB05Object *obj = obj_raw;
    JfgB05DopplerState *state = obj->state.doppler;
    const JfgB05Camera *cam = camGetPtr();
    f32 dx = obj->pos.x - cam->pos.x;
    f32 dy = obj->pos.y - cam->pos.y;
    f32 dz = obj->pos.z - cam->pos.z;
    f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);
    f32 dist;
    f32 radial_speed;
    s32 cents;
    f32 target_ratio;
    f32 pitch_offset;
    f32 pitch_pct;
    u32 pitch_u32 = 0xFFFFFFFFU;

    if (gMod088_dopplerpointinit_data_1 < dist_sq) {
        if (state->snd_handle != 0) {
            amSndStopXYZ(state->snd_handle);
        }
        return;
    }

    if (state->snd_handle == 0) {
        jfgB05SndPlayXYZ(state->sfx_id, obj->pos, JFG_DOPPLER_SFX_PRIORITY, &state->snd_handle);
    }

    dist = sqrtf(dist_sq);
    radial_speed = ((state->prev_dist - dist) / (f32)delta_time) * JFG_DOPPLER_SPEED_SCALE;
    if (radial_speed > JFG_DOPPLER_SPEED_CLAMP) {
        radial_speed = JFG_DOPPLER_SPEED_CLAMP;
    } else if (radial_speed < -JFG_DOPPLER_SPEED_CLAMP) {
        radial_speed = -JFG_DOPPLER_SPEED_CLAMP;
    }

    cents = (s32)(((JFG_DOPPLER_SOUND_SPEED + radial_speed) / (JFG_DOPPLER_SOUND_SPEED - radial_speed)) *
                  gMod088_dopplerpointinit_data_2);
    target_ratio = jfgB05AlCents2Ratio(cents);

    pitch_offset = state->pitch_offset;
    pitch_offset += ((target_ratio - gMod088_dopplerpointinit_data_4) - pitch_offset) * JFG_DOPPLER_SMOOTH_FACTOR;
    state->pitch_offset = pitch_offset;

    if (pitch_offset > gMod088_dopplerpointinit_data_3) {
        state->pitch_offset = gMod088_dopplerpointinit_data_3;
    } else if (pitch_offset < JFG_DOPPLER_MIN_PITCH_OFFSET) {
        state->pitch_offset = JFG_DOPPLER_MIN_PITCH_OFFSET;
    }

    pitch_pct = (state->pitch_offset + JFG_DOPPLER_PITCH_PCT_OFFSET) * JFG_DOPPLER_PITCH_PCT_SCALE;
    state->prev_dist = dist;

    if ((pitch_pct >= 0.0f) && (pitch_pct < 4294967296.0f)) {
        pitch_u32 = (u32)pitch_pct;
    }
    amSndSetPitchXYZ(
        jfgB05SndHandleToOpaque(state->snd_handle),
        (s32)(pitch_u32 & JFG_DOPPLER_PITCH_BYTE_MASK)
    );
}

s32 GetVtxPosition(OpaquePtr obj_raw, s32 target_vtx_idx, f32 *out_x, f32 *out_y, f32 *out_z) {
    JfgB05Object *obj = obj_raw;
    JfgB05ModelPart *part = obj->parts[(s32)obj->part_idx];
    const JfgB05ModelData *model = part->model;
    s32 num_batches = (s32)model->num_batches;
    const JfgB05ModelBatch *batches = model->batches;

    if (obj->flags_A0 != 0U) {
        *out_x = obj->pos.x;
        *out_y = obj->pos.y;
        *out_z = obj->pos.z;
        return 0;
    }

    for (s32 batch_idx = 0; batch_idx < num_batches; batch_idx++) {
        const JfgB05ModelBatch *batch = &batches[batch_idx];
        s32 tri_start;
        s32 tri_count;
        const JfgB05ModelTri *tris;

        if ((batch->flags & JFG_VTX_BATCH_FLAG_SKIP) != 0) {
            continue;
        }

        tri_start = (s32)batch->tri_start;
        tri_count = (s32)batches[batch_idx + 1].tri_start - tri_start;
        if (tri_count <= 0) {
            continue;
        }

        tris = &model->tris[tri_start];
        for (s32 tri_idx = 0; tri_idx < tri_count; tri_idx++) {
            const JfgB05ModelTri *tri = &tris[tri_idx];

            for (s32 corner = 0; corner < JFG_VTX_TRI_CORNERS; corner++) {
                u8 local_vtx = tri->vtx_indices[corner];
                s32 vtx_idx = (s32)local_vtx + (s32)batch->base_vtx_idx;

                if (vtx_idx == target_vtx_idx) {
                    const JfgB05ModelVtx *vtx = &part->verts[vtx_idx];
                    JfgMtx44Cols *mtx_list = part->mtx_bufs[(s32)part->mtx_buf_idx];
                    s8 bone_idx;

                    if ((s32)local_vtx < (s32)batch->vtx_thresh0) {
                        bone_idx = batch->bone_idx[0];
                    } else if ((s32)local_vtx < (s32)batch->vtx_thresh1) {
                        bone_idx = batch->bone_idx[1];
                    } else {
                        bone_idx = batch->bone_idx[2];
                    }

                    mathMtxXFMF(
                        &mtx_list[(s32)bone_idx],
                        (f32)vtx->x,
                        (f32)vtx->y,
                        (f32)vtx->z,
                        out_x,
                        out_y,
                        out_z
                    );
                    return 1;
                }
            }
        }
    }

    return 0;
}

void electrocutionInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB05Object *obj = obj_raw;
    const JfgB05ElectrocutionSetup *setup = setup_raw;
    JfgB05ElectrocutionState *state = obj->state.electrocution;
    OpaquePtr target_obj = setup->target_obj;

    state->timer = 0U;
    state->target_obj = target_obj;
    objRegisterDependancy(jfgB05ObjAsBytePtrArr(obj_raw), target_obj);
}

s32 electrocutionControl(BytePtr obj_raw, s32 unused_delta) {
    JfgB05Object *obj = jfgB05ObjFromBytes(obj_raw);
    JfgB05ElectrocutionState *state = obj->state.electrocution;
    JfgB05Object *target = NULL;
    JfgB05ModelPart *part = NULL;
    JfgB05ModelData *model = NULL;

    (void)unused_delta;

    runlinkSetDestructTimer(
        gMod089_getvtxposition_data_1,
        JFG_ELECTRO_DESTRUCT_TICKS,
        JFG_ELECTRO_DESTRUCT_TICKS
    );

    if (state->done_flag != 0U) {
        return objFreeObject(obj);
    }

    target = state->target_obj;
    part = target->parts[(s32)target->part_idx];
    model = part->model;

    if ((target->obj_type != JFG_ELECTRO_SKIP_OBJ_TYPE) && (part->anim_dirty != 0)) {
        if (model->has_bones != 0) {
            modGenAnimMatrices(jfgB05PartAsBytes(part), model, obj, 1.0f, 0.0f);
            lightObject(obj, part, obj->light_data, jfgB05MtxAsS32Ptr(part->mtx_bufs[(s32)part->mtx_buf_idx]));
        } else {
            if (model->num_tex_anims != 0U) {
                part->mtx_buf_idx = (s8)(1 - part->mtx_buf_idx);
            }
            lightObject(obj, part, obj->light_data, jfgB05MtxAsS32Ptr(part->mtx_bufs[(s32)part->mtx_buf_idx]));
        }

        if (model->num_tex_anims > 0U) {
            objAnimTextures(obj, model, part, (s32)part->anim_dirty);
        }
        part->anim_dirty = 0;
    }

    if (state->timer == 0U) {
        state->timer = (u8)mathRnd(JFG_ELECTRO_REFRESH_MIN_TICKS, JFG_ELECTRO_REFRESH_MAX_TICKS);
        for (s32 arc_idx = JFG_ELECTRO_ARC_COUNT - 1; arc_idx >= 0; arc_idx--) {
            state->vtx_indices[arc_idx] = (s16)mathRnd(0, (s32)model->num_verts - 1);
            state->vtx_dirs[arc_idx] = (mathRnd(0, 1) != 0) ? 1 : -1;
        }
    }

    for (s32 arc_idx = JFG_ELECTRO_ARC_COUNT - 1; arc_idx >= 0; arc_idx--) {
        state->vtx_indices[arc_idx] = (s16)(state->vtx_indices[arc_idx] + state->vtx_dirs[arc_idx]);
        if (state->vtx_indices[arc_idx] > model->num_verts) {
            state->vtx_indices[arc_idx] = 0;
        }
        if (state->vtx_indices[arc_idx] < 0) {
            state->vtx_indices[arc_idx] = (s16)(model->num_verts - 1);
        }
    }

    state->timer--;
    return 0;
}

void fireworkinit_step_1(OpaquePtr obj_raw, OpaquePtr state_raw) {
    JfgB05Object *obj = obj_raw;
    JfgB05FireworkState *state = state_raw;

    obj->vel.z = (f32)(-state->launch_speed_z) * gMod090_fireworkinit_data_1;
    mathOneFloatPY(&obj->rot_x, &obj->vel);

    obj->pos = state->origin;
    obj->block_id = trackGetBlock(obj->pos.x, obj->pos.y, obj->pos.z);

    state->phase = JFG_FIREWORK_PHASE_ASCENT;
    obj->launch_delay = obj->reset_timer;
}

void fireworkInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB05Object *obj = obj_raw;
    const JfgB05FireworkSetup *setup = setup_raw;
    JfgB05FireworkState *state = obj->state.firework;
    u32 preset_idx = (u32)setup->preset_idx & JFG_FIREWORK_PRESET_MASK;

    obj->rot_x = setup->rot_x;
    obj->rot_y = setup->rot_y;
    obj->vel.z = (f32)(-setup->launch_speed_z) * gMod090_fireworkinit_data_2;
    mathOneFloatPY(&obj->rot_x, &obj->vel);

    state->phase = JFG_FIREWORK_PHASE_ASCENT;
    state->r = setup->r;
    state->g = setup->g;
    state->b = setup->b;
    state->spark_count = (u8)sFireworkSparkCounts[preset_idx];
    state->spark_life_min = (u8)sFireworkSparkLifeMin[preset_idx];
    state->spark_life_max = (u8)sFireworkSparkLifeMax[preset_idx];
    state->spark_speed_min = (s16)sFireworkSparkSpeedMin[preset_idx];
    state->spark_speed_max = (s16)sFireworkSparkSpeedMax[preset_idx];
    state->burst_scale = sFireworkBurstScales[preset_idx];

    state->origin = obj->pos;
    state->launch_speed_z = setup->launch_speed_z;
    state->period_ticks = (s16)(((s32)setup->period_pct * JFG_FIREWORK_TIME_NUMERATOR) / JFG_FIREWORK_TIME_DENOMINATOR);

    if ((obj->lights != NULL) && (obj->lights[0] != NULL)) {
        changeLightColour(obj->lights[0], (s8)state->r, (s8)state->g, (s8)state->b);
    }

    obj->launch_delay = ((s32)setup->delay_pct * JFG_FIREWORK_TIME_NUMERATOR) / JFG_FIREWORK_TIME_DENOMINATOR;
    obj->reset_timer = (s32)state->period_ticks;
}
