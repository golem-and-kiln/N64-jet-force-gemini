/* Jet Force Gemini modules/bosses module (mod_bosses_7_ops): implements mizarEyeBeamDraw, mizarElectroInit, mizarElectroControl. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b14.h"

void mizarEyeBeamDraw(BytePtr *dl_cursor, BytePtr *mtx_cursor_raw, s32 vtx_cursor_raw, OpaquePtr obj_raw) {
    Wave6aModsBossesJfgBossActorObj *obj = obj_raw;
    JfgElectroBeamState *beam = obj->state;
    JfgElectroTarget *target = obj->mesh_ptr;
    JfgBossSpriteObjDef *def = obj->def_40;
    s32 *mtx_cursor = jfgBossBytePtrToS32Ptr(mtx_cursor_raw);
    BytePtr *vtx_cursor = jfgBossWordToBytePtrPtr(vtx_cursor_raw);
    JfgBossSpriteDef *col_spr;
    JfgBossSpriteDef *draw_spr;
    s32 param_bits;
    u8 alpha;

    if (beam->tris[0].t0 == 0) {
        s32 tex_word = jfgBossOpaqueWord(obj->child_list_6C[obj->owner_id]);

        objDrawTracer(
            dl_cursor,
            vtx_cursor,
            tex_word,
            &gMod068_mizarinit_data_52,
            jfgBossPosAsBytePtrPtr(&obj->pos),
            jfgBossPosAsBytePtrPtr(&target->end_pos),
            8.0f,
            JFG_ELECTRO_TRACER_PRIM,
            JFG_ELECTRO_TRACER_ENV,
            JFG_ELECTRO_TRACER_FLAGS
        );
        col_spr = def->sprites_AC[0];
        draw_spr = col_spr;
        param_bits = 0;
        alpha = 0xFFU;
    } else {
        col_spr = def->sprites_AC[0];
        draw_spr = def->sprites_AC[1];
        param_bits = jfgBossFloatBits(obj->param_28);
        alpha = 0x64U;
    }

    sprSetIA2ColOverride(
        col_spr->col_08[0],
        col_spr->col_08[1],
        col_spr->col_08[2],
        col_spr->col_08[3],
        col_spr->col_08[4],
        col_spr->col_08[5]
    );
    camDoSpriteDirect(
        dl_cursor,
        mtx_cursor,
        vtx_cursor,
        jfgBossSpriteWord(draw_spr),
        (s16)(s32)obj->pos.x,
        (s16)(s32)obj->pos.y,
        (s16)(s32)obj->pos.z,
        0,
        JFG_ELECTRO_SPRITE_SCALE,
        param_bits,
        JFG_ELECTRO_SPRITE_FLAGS,
        alpha
    );
    sprClearIA2ColOverride();
}

void mizarElectroInit(OpaquePtr obj_raw, OpaquePtr params_raw) {
    Wave6aModsBossesJfgBossActorObj *obj = obj_raw;
    JfgElectroBeamState *beam = obj->state;
    const JfgElectroInitParams *params = params_raw;
    s32 buf_idx;
    s32 vtx_idx;
    s32 quad_idx;
    s32 i;
    s16 prev_v = 0;
    s8 vtx_base = 0;

    beam->source_pos = params->source_pos;
    beam->param_6C4 = params->param_28;

    for (buf_idx = 0; buf_idx < JFG_ELECTRO_VTX_BUF_COUNT; buf_idx++) {
        for (vtx_idx = 0; vtx_idx < JFG_ELECTRO_VTX_PER_BUF; vtx_idx++) {
            JfgElectroVtx *vtx = &beam->vtx_bufs[buf_idx][vtx_idx];
            vtx->x = 0;
            vtx->y = 0;
            vtx->z = 0;
            vtx->r = 0xFFU;
            vtx->g = 0xFFU;
            vtx->b = 0xFFU;
            vtx->a = 0xFFU;
        }
    }

    for (quad_idx = 0; quad_idx < JFG_ELECTRO_QUAD_COUNT; quad_idx++) {
        s32 step_units = (quad_idx + 1) * 8;
        s16 cur_v = (s16)((step_units - 1) << 5);
        JfgElectroTri *tri_a = &beam->tris[quad_idx * 2];
        JfgElectroTri *tri_b = &beam->tris[(quad_idx * 2) + 1];

        tri_a->cmd = 0x40;
        tri_a->v0 = vtx_base;
        tri_a->v1 = (s8)(vtx_base + 1);
        tri_a->v2 = (s8)(vtx_base + 2);
        tri_a->s0 = 0x1E0;
        tri_a->t0 = prev_v;
        tri_a->s1 = 0;
        tri_a->t1 = prev_v;
        tri_a->s2 = 0x1E0;
        tri_a->t2 = cur_v;

        tri_b->cmd = 0x40;
        tri_b->v0 = (s8)(vtx_base + 1);
        tri_b->v1 = (s8)(vtx_base + 3);
        tri_b->v2 = (s8)(vtx_base + 2);
        tri_b->s0 = 0;
        tri_b->t0 = prev_v;
        tri_b->s1 = 0;
        tri_b->t1 = cur_v;
        tri_b->s2 = 0x1E0;
        tri_b->t2 = cur_v;

        prev_v = cur_v;
        vtx_base = (s8)(vtx_base + 2);
    }

    for (i = 0; i < 2; i++) {
        beam->rot_phase[i] = params->rot_phase[i];
        beam->rot_speed[i] = params->rot_speed[i];
        beam->rot_step[i] = params->rot_step[i];
    }

    beam->grow_time = params->grow_time;
    beam->hold_time = params->hold_time;
    beam->total_time = params->total_time;

    hitInitObjectHit(
        jfgBossObjAsF32(obj),
        JFG_ELECTRO_HIT_HEALTH,
        1,
        4,
        0,
        0,
        0,
        5.0f,
        5.0f,
        -1.0f,
        1.0f,
        0x11U
    );
}

void mizarElectroControl(OpaquePtr obj_raw, s32 dt) {
    Wave6aModsBossesJfgBossActorObj *obj = obj_raw;
    JfgElectroBeamState *beam = obj->state;
    JfgElectroTarget *target = obj->mesh_ptr;
    const Vec3f *global_target = jfgBossTargetVec3(&gMod068_mizarinit_bss_86);
    const f32 *width_profile = jfgBossF32Table(&gMod068_mizarinit_data_53);
    Vec2f path_offsets[JFG_ELECTRO_SEG_COUNT];
    f32 dx;
    f32 dy;
    f32 dz;
    f32 horiz_sq;
    f32 total_dist;
    f32 beam_len;
    f32 elapsed;
    f32 grow_time;
    f32 hold_time;
    f32 progress;
    s16 z_step;
    s32 pass;
    s32 tri_idx;
    s16 uv_shift;

    obj->pos = *beam->source_pos;
    beam->active_vtx_buf ^= 1;

    if (target->timer_06 <= 0) {
        target->timer_06 = 0x100;
        dx = beam->beam_end_pos.x - obj->pos.x;
        dy = beam->beam_end_pos.y - obj->pos.y;
        dz = beam->beam_end_pos.z - obj->pos.z;
    } else {
        dx = global_target->x - obj->pos.x;
        dy = global_target->y - obj->pos.y;
        dz = global_target->z - obj->pos.z;
    }

    horiz_sq = (dx * dx) + (dz * dz);
    obj->rot_x = (s16)(Arctanf(dx, dz) + 0x8000);
    obj->rot_y = (s16)Arctanf(dy, sqrtf(horiz_sq));

    if (beam->progress == 0.0f) {
        JfgElectroSparkDesc spark;
        s16 yaw = (s16)(obj->rot_x - 0x4000);
        s32 spark_idx;

        spark.pitch = obj->rot_y;
        spark.pos = obj->pos;
        spark.tex_id = 0x14;
        spark.param_1A = 0x14;
        spark.param_1B = (s8)0xBE;
        spark.param_1C = -1;
        spark.color_20 = JFG_ELECTRO_SPARK_COLOR;

        for (spark_idx = 0; spark_idx < JFG_ELECTRO_SPARK_COUNT; spark_idx++) {
            spark.yaw = yaw;
            spark.speed = (f32)mathRnd(0x50, 0x64) * gMod068_mizarinit_data_136;
            spark.scale = (f32)mathRnd(0x50, 0x64) * gMod068_mizarinit_data_136;
            sparkAdd(&spark);
            yaw = (s16)(yaw + 0x1554);
        }
    }

    grow_time = beam->grow_time;
    beam->elapsed_time += (f32)dt / 60.0f;
    elapsed = beam->elapsed_time;

    if (elapsed < grow_time) {
        beam->progress = elapsed / grow_time;
    } else if (elapsed <= beam->hold_time) {
        beam->progress = 1.0f;
    } else {
        hold_time = beam->hold_time;
        if (hold_time < elapsed) {
            beam->progress = 1.0f - ((elapsed - hold_time) / (beam->total_time - hold_time));
        }
    }

    if (beam->progress > 1.0f) {
        beam->progress = 1.0f;
    } else if (beam->progress < 0.0f) {
        beam->progress = 0.0f;
    }

    progress = beam->progress;
    total_dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
    beam_len = total_dist * progress;
    z_step = (s16)(s32)(-(beam_len / 8.0f));

    for (pass = 0; pass < 2; pass++) {
        s16 rot_angle = beam->rot_phase[pass];
        s16 wave_angle = 0;
        s16 cur_z = 0;
        JfgElectroVtx *vtx_a = &beam->vtx_bufs[beam->active_vtx_buf][pass * 36];
        JfgElectroVtx *vtx_b = &beam->vtx_bufs[beam->active_vtx_buf][(pass * 36) + JFG_ELECTRO_RING_VTX_OFFSET];
        s32 seg_idx;

        beam->rot_phase[pass] = (s16)(rot_angle + (s16)(dt * beam->rot_speed[pass]));

        for (seg_idx = 0; seg_idx < JFG_ELECTRO_SEG_COUNT; seg_idx++) {
            f32 wave_rad = Sinf((u32)(s32)wave_angle) * 20.0f * progress;
            f32 off_x = Sinf((u32)(s32)rot_angle) * wave_rad;
            f32 off_y = Cosf((s32)rot_angle) * wave_rad;
            f32 half_width = 18.0f * (width_profile[seg_idx] * progress);
            f32 base_x;
            f32 base_y;

            wave_angle = (s16)(wave_angle + 0x1000);
            if (pass == 0) {
                path_offsets[seg_idx].x = off_x;
                path_offsets[seg_idx].y = off_y;
                off_x = 0.0f;
                off_y = 0.0f;
            }

            base_x = path_offsets[seg_idx].x;
            base_y = path_offsets[seg_idx].y;

            vtx_a[0].x = (s16)(s32)((off_x - half_width) + base_x);
            vtx_a[0].y = (s16)(s32)(off_y + base_y);
            vtx_a[0].z = cur_z;
            vtx_a[1].x = (s16)(s32)((off_x + half_width) + base_x);
            vtx_a[1].y = (s16)(s32)(off_y + base_y);
            vtx_a[1].z = cur_z;

            vtx_b[0].x = (s16)(s32)(off_x + base_x);
            vtx_b[0].y = (s16)(s32)((off_y - half_width) + base_y);
            vtx_b[0].z = cur_z;
            vtx_b[1].x = (s16)(s32)(off_x + base_x);
            vtx_b[1].y = (s16)(s32)((off_y + half_width) + base_y);
            vtx_b[1].z = cur_z;

            vtx_a += 2;
            vtx_b += 2;

            if (seg_idx == (JFG_ELECTRO_SEG_COUNT - 1)) {
                beam->mid_offset.x = off_x + base_x;
                beam->mid_offset.y = off_y + base_y;
                beam->mid_offset.z = (f32)cur_z;
            }

            cur_z = (s16)(cur_z + z_step);
            rot_angle = (s16)(rot_angle + beam->rot_step[pass]);
        }
    }

    uv_shift = (s16)(dt << 5);
    for (tri_idx = 0; tri_idx < JFG_ELECTRO_TRI_COUNT; tri_idx++) {
        JfgElectroTri *tri = &beam->tris[tri_idx];
        tri->t0 = (s16)(tri->t0 - uv_shift);
        tri->t1 = (s16)(tri->t1 - uv_shift);
        tri->t2 = (s16)(tri->t2 - uv_shift);
        if ((tri_idx + 1) < JFG_ELECTRO_TRI_COUNT) {
            JfgElectroTri *next_tri = &beam->tris[tri_idx + 1];
            if (next_tri->t0 < JFG_ELECTRO_UV_SCROLL_WRAP) {
                next_tri->t0 = (s16)(next_tri->t0 + JFG_ELECTRO_UV_SCROLL_PERIOD);
                next_tri->t1 = (s16)(next_tri->t1 + JFG_ELECTRO_UV_SCROLL_PERIOD);
                next_tri->t2 = (s16)(next_tri->t2 + JFG_ELECTRO_UV_SCROLL_PERIOD);
            }
        }
    }

    if (obj->trail_74 != NULL) {
        JfgElectroTrailLink *link = obj->trail_74;
        JfgElectroTrailSub *sub = link->sub_04;
        u8 *rgb_out = jfgBossByteArray(&gMod068_mizarinit_bss_92);

        sub->offset_08.x = 0.0f;
        sub->offset_08.y = 0.0f;
        sub->offset_08.z = -beam_len;
        rgb_out[0] = sub->rgb_40[0];
        rgb_out[1] = sub->rgb_40[1];
        rgb_out[2] = sub->rgb_40[2];
    }

    beam->beam_end_pos.x = obj->pos.x + ((global_target->x - obj->pos.x) * progress);
    beam->beam_end_pos.y = obj->pos.y + ((global_target->y - obj->pos.y) * progress);
    beam->beam_end_pos.z = obj->pos.z + ((global_target->z - obj->pos.z) * progress);

    if (progress == 1.0f) {
        Vec3f saved_pos = obj->pos;
        Vec3f rot_offset = beam->mid_offset;

        mathOneFloatRPY(jfgBossObjAngles(obj), &rot_offset);
        obj->pos.x += rot_offset.x;
        obj->pos.y += rot_offset.y;
        obj->pos.z += rot_offset.z;
        obj->runtime_flags = 1;
        partUpdateTriggers(obj, dt);
        obj->pos = saved_pos;
    }

    obj->radius_34 = beam_len;
    if (beam->total_time <= beam->elapsed_time) {
        objFreeObject(obj);
    }
}
