/* Refraction task display-list builder, underwater vertex lighting, and shrink-beam initialization. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b08.h"

void CreateRefractTask(void) {
    s32 obj_start = 0;
    s32 obj_end = 0;
    s32 vi_width = 0;
    s32 vi_height = 0;
    s16 fog_near = 0;
    s16 fog_far = 0;
    s16 fog_max_near = 0;
    u8 fog_r = 0U;
    u8 fog_g = 0U;
    u8 fog_b = 0U;
    u8 fog_wave_speed = 0U;
    BytePtr *obj_list = objGetObjList(&obj_start, &obj_end);
    s32 buf_idx = refractWhichBuffer;
    BytePtr dl_cursor = jfgRefractGetDlBuffer(buf_idx);
    BytePtr mtx_cursor = jfgRefractGetMtxBuffer(buf_idx);
    BytePtr vtx_cursor = jfgRefractGetVtxBuffer(buf_idx);
    s32 fb_word = jfgRefractGetFramebufferWord(buf_idx);
    s32 fog_range;
    s32 fog_mul;
    s32 fog_offset;
    s32 obj_idx;

    viGetCurrentSize(&vi_width, &vi_height);

    segSetBase(&dl_cursor, 0, 0);
    segSetBase(&dl_cursor, 1, fb_word);
    segSetBase(&dl_cursor, 2, jfgRefractGetOtherZbufWord());

    rcpInitSp(&dl_cursor);
    rcpInitDpNoSize(&dl_cursor);

    jfgRefractEmitCmd(&dl_cursor, JFG_REFRACT_CMD_CLEAR_GEOM, JFG_REFRACT_GEOM_ZBUFFER);
    jfgRefractEmitCmd(
        &dl_cursor,
        JFG_REFRACT_CMD_SETCIMG_RGBA16 | (((u32)(vi_width - 1)) & 0xFFFU),
        (u32)fb_word + JFG_REFRACT_KSEG0_WRAP_OFFSET
    );
    jfgRefractEmitCmd(
        &dl_cursor,
        JFG_REFRACT_CMD_SETSCISSOR,
        (((u32)(s32)((f32)(u32)vi_width * 4.0f) & 0xFFFU) << 12) |
        ((u32)(s32)((f32)(u32)vi_height * 4.0f) & 0xFFFU)
    );
    jfgRefractEmitCmd(&dl_cursor, JFG_REFRACT_CMD_MOVEWORD_CLIP, 0U);
    jfgRefractEmitCmd(&dl_cursor, JFG_REFRACT_CMD_SETFILLCOLOR, 0U);
    jfgRefractEmitCmd(&dl_cursor, JFG_REFRACT_CMD_SETOTHERMODE_H, JFG_REFRACT_CYCLE_FILL);
    jfgRefractEmitCmd(
        &dl_cursor,
        JFG_REFRACT_CMD_FILLRECT |
        ((((u32)(vi_width - 1)) & 0x3FFU) << 14) |
        ((((u32)(vi_height - 1)) & 0x3FFU) << 2),
        0U
    );
    jfgRefractEmitCmd(&dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);

    texDPInit(&dl_cursor);

    jfgRefractEmitCmd(&dl_cursor, JFG_REFRACT_CMD_MOVEWORD_CLIP, 0U);
    jfgRefractEmitCmd(&dl_cursor, JFG_REFRACT_CMD_CLEAR_GEOM, JFG_REFRACT_GEOM_CULL_OR_FOG);
    jfgRefractEmitCmd(&dl_cursor, JFG_REFRACT_CMD_SETBLENDCOLOR, JFG_REFRACT_BLEND_ALPHA_64);
    jfgRefractEmitCmd(&dl_cursor, JFG_REFRACT_CMD_SETPRIMCOLOR, JFG_REFRACT_COLOR_WHITE);
    jfgRefractEmitCmd(&dl_cursor, JFG_REFRACT_CMD_SETENVCOLOR, JFG_REFRACT_COLOR_ENV_MASK);
    jfgRefractEmitCmd(&dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);

    camSetNo(0);
    camSetView(&dl_cursor, &mtx_cursor);

    jfgRefractEmitCmd(&dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);

    jfgRefractTrackGetFog(0, &fog_near, &fog_far, &fog_max_near, &fog_r, &fog_g, &fog_b, &fog_wave_speed);
    jfgRefractEmitCmd(
        &dl_cursor,
        JFG_REFRACT_CMD_SETFOGCOLOR,
        ((u32)fog_r << 24) | ((u32)fog_g << 16) | ((u32)fog_b << 8) | 0xFFU
    );

    fog_range = (s32)fog_far - (s32)fog_near;
    fog_mul = JFG_REFRACT_FOG_SCALE_NUM / fog_range;
    fog_offset = (JFG_REFRACT_FOG_SCALE_NUM - ((s32)fog_near * 256)) / fog_range;
    jfgRefractEmitCmd(
        &dl_cursor,
        JFG_REFRACT_CMD_MOVEWORD_FOG,
        ((u32)fog_mul << 16) | ((u32)fog_offset & 0xFFFFU)
    );

    sprSetTextureFilter(0);

    for (obj_idx = obj_start; obj_idx < obj_end; obj_idx++) {
        JfgRefractObject *obj = jfgRefractGetObject(obj_list[obj_idx]);

        if (obj->obj_type == JFG_REFRACT_ACTOR_OBJ_TYPE) {
            JfgRefractActorState *actor = obj->state_ptr;
            JfgRefractObject *target = actor->target_obj;

            if (target != NULL) {
                JfgRefractTargetState *target_state = target->state_ptr;

                if (target_state->tribal_id == JFG_REFRACT_TRIBAL_ID) {
                    refractThisObject = 1;
                    objPrintObject(&dl_cursor, &mtx_cursor, &vtx_cursor, obj);
                    refractThisObject = 0;
                }
            }
        }
    }

    jfgRefractEmitCmd(&dl_cursor, JFG_REFRACT_CMD_MOVEWORD_LIGHT, 0U);
    jfgRefractEmitCmd(&dl_cursor, JFG_REFRACT_CMD_RDPFULLSYNC, 0U);
    jfgRefractEmitCmd(&dl_cursor, JFG_REFRACT_CMD_ENDDL, 0U);

    jfgRefractStoreDlEnd(buf_idx, dl_cursor);
    sprSetTextureFilter(1);
}

void refractTick(void) {
    s32 next_buf;

    CreateRefractTask();
    jfgRefractSubmitFast3d(refractWhichBuffer);

    next_buf = refractWhichBuffer ^ 1;
    refractWhichBuffer = next_buf;
    refractCurrentBuffer = jfgRefractGetFramebufferWord(next_buf);
    refractTaskActive = 1;
}

void refractOutput(void) {
    refractOutputAssembler(0);
}

s32 underwaterlightsupdate_step_1(OpaquePtr dst_raw, u8 r0, u8 g0, u8 b0, s32 r1, s32 g1, s32 b1) {
    JfgColorRGB8 *dst = dst_raw;
    s32 r_acc = (s32)r0 << 6;
    s32 g_acc = (s32)g0 << 6;
    s32 b_acc = (s32)b0 << 6;
    s32 r_delta = r1 - (s32)r0;
    s32 g_delta = g1 - (s32)g0;
    s32 b_delta = b1 - (s32)b0;
    s32 step;

    for (step = JFG_UW_LIGHT_RAMP_ENTRIES - 1; step >= 0; step--) {
        dst->r = (u8)(r_acc >> 6);
        dst->g = (u8)(g_acc >> 6);
        dst->b = (u8)(b_acc >> 6);
        r_acc += r_delta;
        g_acc += g_delta;
        b_acc += b_delta;
        dst++;
    }
    return 0;
}

void underWaterLightsInit(OpaquePtr level_raw) {
    JfgUwLightLevelDesc *level = level_raw;
    JfgColorRGB8 *lut = mmAlloc(JFG_UW_LIGHT_ALLOC_BYTES, -1);

    jfgSetUwLightLut(lut);
    if (lut != NULL) {
        underwaterlightsupdate_step_1(
            &lut[0 * JFG_UW_LIGHT_RAMP_ENTRIES],
            level->color_c.r,
            level->color_c.g,
            level->color_c.b,
            (s32)level->color_b.r,
            (s32)level->color_b.g,
            (s32)level->color_b.b
        );
        underwaterlightsupdate_step_1(
            &lut[1 * JFG_UW_LIGHT_RAMP_ENTRIES],
            level->color_b.r,
            level->color_b.g,
            level->color_b.b,
            (s32)level->color_a.r,
            (s32)level->color_a.g,
            (s32)level->color_a.b
        );
        underwaterlightsupdate_step_1(
            &lut[2 * JFG_UW_LIGHT_RAMP_ENTRIES],
            level->color_a.r,
            level->color_a.g,
            level->color_a.b,
            (s32)level->color_b.r,
            (s32)level->color_b.g,
            (s32)level->color_b.b
        );
        underwaterlightsupdate_step_1(
            &lut[3 * JFG_UW_LIGHT_RAMP_ENTRIES],
            level->color_b.r,
            level->color_b.g,
            level->color_b.b,
            (s32)level->color_c.r,
            (s32)level->color_c.g,
            (s32)level->color_c.b
        );
        gMod027_underwaterlightsupdate_data_3 = 0;
        gMod027_underwaterlightsupdate_data_2 = (s32)level->uw_light_mode;
    }
}

void _AutoExit00027(void) {
    if (jfgGetUwLightLut() != NULL) {
        jfgFreeUwLightLut();
        jfgSetUwLightLut(NULL);
    }
}

void underWaterLightsUpdate(BytePtr active_blocks, OpaquePtr track_raw, s32 step) {
    JfgUwTrackHeader *track = track_raw;
    const JfgColorRGB8 *lut = jfgGetUwLightLut();
    s32 phase;
    s32 block_idx;

    if (lut == NULL) {
        return;
    }

    phase = (gMod027_underwaterlightsupdate_data_3 + step) & (s32)JFG_UW_LIGHT_LUT_MASK;
    gMod027_underwaterlightsupdate_data_3 = phase;

    for (block_idx = 0; block_idx < (s32)track->num_blocks; block_idx++) {
        JfgUwTrackBlock *block = &track->blocks[block_idx];

        if (active_blocks[block_idx] != 0U) {
            JfgUwTrackLightCache *cache = block->light_cache;

            if (cache != NULL) {
                s32 num_verts = (s32)block->num_vertices;
                s32 flag_count = (num_verts + 15) >> 4;
                const JfgColorRGB8 *base_rgb = cache->base_rgb;
                JfgUwTrackVertex *verts = block->vertices;
                s32 i;

                for (i = 0; i < flag_count; i++) {
                    cache->chunk_flags[i] = 0;
                }

                if (gMod027_underwaterlightsupdate_data_2 == JFG_UW_LIGHT_MODE_MULTIPLY) {
                    for (i = 0; i < num_verts; i++) {
                        u32 lut_idx = (u32)((s32)verts[i].x + (s32)verts[i].y + (s32)verts[i].z + phase) &
                                      JFG_UW_LIGHT_LUT_MASK;

                        verts[i].r = (u8)(((u32)lut[lut_idx].r * (u32)base_rgb[i].r) >> 8);
                        verts[i].g = (u8)(((u32)lut[lut_idx].g * (u32)base_rgb[i].g) >> 8);
                        verts[i].b = (u8)(((u32)lut[lut_idx].b * (u32)base_rgb[i].b) >> 8);
                    }
                } else {
                    for (i = 0; i < num_verts; i++) {
                        u32 lut_idx = (u32)((s32)verts[i].x + (s32)verts[i].y + (s32)verts[i].z + phase) &
                                      JFG_UW_LIGHT_LUT_MASK;

                        verts[i].r = (lut[lut_idx].r < base_rgb[i].r) ? base_rgb[i].r : lut[lut_idx].r;
                        verts[i].g = (lut[lut_idx].g < base_rgb[i].g) ? base_rgb[i].g : lut[lut_idx].g;
                        verts[i].b = (lut[lut_idx].b < base_rgb[i].b) ? base_rgb[i].b : lut[lut_idx].b;
                    }
                }
            }
            block->dirty_flag = 0U;
        }
    }
}

void shrinkbeamInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgShrinkBeamObj *obj = obj_raw;
    JfgShrinkBeamSetup *setup = setup_raw;
    JfgShrinkBeamObj *owner = setup->owner;
    JfgShrinkBeamState *state = obj->state;
    JfgBeamDynamicLight *light;
    JfgBeamColorCycle *cycle;
    JfgBeamTri *tri;
    s32 i;
    s32 layer;
    s32 half;
    s32 seg;

    if (owner != NULL) {
        obj->pos = owner->pos;
        obj->rot_x = owner->rot_x;
        obj->rot_y = owner->rot_y;
        obj->rot_z = owner->rot_z;
    }

    obj->vel.x = 0.0f;
    obj->vel.y = 0.0f;
    obj->vel.z = 0.0f;

    for (i = 0; i < JFG_BEAM_LAYER_COUNT; i++) {
        state->ring_angles[i] = setup->init_angles[i];
        state->ring_speeds[i] = setup->angle_speeds[i];
        state->ring_step_angles[i] = setup->step_angles[i];
        state->reserved_A3C[i] = 0;
    }

    state->length = 0;
    state->owner = owner;
    state->damage = setup->damage;
    state->firing = 0U;
    state->flicker_timer = 0U;
    state->width_scale = gMod028_shrinkbeamsoundupdate_data_3;
    state->max_length = setup->max_length;
    state->alpha = 0xFFU;
    state->active = 0U;
    state->pulse_vel = gMod028_shrinkbeamsoundupdate_data_3;
    state->pulse_scale = gMod028_shrinkbeamsoundupdate_data_4;
    state->mode_flag = setup->mode_flag;
    state->color_idx = setup->color_idx;

    for (i = 0; i < JFG_BEAM_VTX_TOTAL; i++) {
        state->verts.all[i].r = 0xFFU;
        state->verts.all[i].g = 0xFFU;
        state->verts.all[i].b = 0xFFU;
        state->verts.all[i].a = 0xFFU;
    }

    tri = state->tris;
    for (layer = 0; layer < JFG_BEAM_LAYER_COUNT; layer++) {
        for (half = 0; half < JFG_BEAM_HALF_COUNT; half++) {
            s16 prev_t = 0;
            u8 vtx_idx = 0U;

            for (seg = 0; seg < JFG_BEAM_QUAD_COUNT_PER_HALF; seg++) {
                s16 cur_t = (s16)((((seg + 1) * 8) - 1) << 5);

                tri[0].cmd = JFG_BEAM_TRI_CMD_BYTE;
                tri[0].v0 = vtx_idx;
                tri[0].v1 = (u8)(vtx_idx + 1U);
                tri[0].v2 = (u8)(vtx_idx + 2U);
                tri[0].s0 = JFG_BEAM_TEX_S_MAX;
                tri[0].t0 = prev_t;
                tri[0].s1 = 0;
                tri[0].t1 = prev_t;
                tri[0].s2 = JFG_BEAM_TEX_S_MAX;
                tri[0].t2 = cur_t;

                tri[1].cmd = JFG_BEAM_TRI_CMD_BYTE;
                tri[1].v0 = (u8)(vtx_idx + 1U);
                tri[1].v1 = (u8)(vtx_idx + 3U);
                tri[1].v2 = (u8)(vtx_idx + 2U);
                tri[1].s0 = 0;
                tri[1].t0 = prev_t;
                tri[1].s1 = 0;
                tri[1].t1 = cur_t;
                tri[1].s2 = JFG_BEAM_TEX_S_MAX;
                tri[1].t2 = cur_t;

                tri += 2;
                prev_t = cur_t;
                vtx_idx = (u8)(vtx_idx + 2U);
            }
        }
    }

    jfgShrinkbeamInitHitBox(obj, state->damage);

    cycle = (obj->color_cycle_slot != NULL) ? *obj->color_cycle_slot : NULL;
    if (cycle != NULL) {
        cycle->alpha = 0U;
    }

    light = (obj->light_slot != NULL) ? *obj->light_slot : NULL;
    if (light != NULL) {
        jfgShrinkbeamChangeLightColourCycle(light, jfgGetShrinkbeamLightColorCycleId(state->color_idx));
        turnLightOff(*obj->light_slot);
    }
}
