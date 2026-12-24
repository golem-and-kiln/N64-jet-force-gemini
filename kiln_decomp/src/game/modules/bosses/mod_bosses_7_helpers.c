/* Jet Force Gemini modules/bosses module (mod_bosses_7_helpers): Mizar electro/death beam rendering, animation, and impact ring setup. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b13.h"

void mizarElectroDraw(BytePtr *dl_cursor, BytePtr *mtx_cursor, s32 vtx_cursor, BytePtr *obj_raw) {
    JfgMizarCommonObj *obj = jfgMizarObjFromBytePtrPtr(obj_raw);
    JfgMizarBeamState *state = obj->state;
    f32 beam_scale = state->mode_data.electro.beam_scale;
    u32 glow_vtx_addr;
    u32 glow_vtx_cmd;
    const u8 *col_override;

    if (beam_scale == 0.0f) {
        return;
    }

    obj->scale = beam_scale;
    camPushModelMtx(dl_cursor, jfgMizarMtxPtrFromBytePtrPtr(mtx_cursor), jfgMizarObjWord(obj), 1.0f, 0.0f);
    texDPTextureX(dl_cursor, obj->obj_def->extra_assets[1], 0x16, 0);

    glow_vtx_addr = jfgMizarRawAddrU32(&gMod068_mizarinit_data_55);
    glow_vtx_cmd = ((((glow_vtx_addr & 6U) | 0x38U) & 0xFFU) << 16) | JFG_MIZAR_GFX_VTX_BASE | 0x4EU;
    jfgMizarEmitGfxCmd(dl_cursor, glow_vtx_cmd, glow_vtx_addr);
    jfgMizarEmitGfxCmd(dl_cursor, JFG_MIZAR_GFX_TRI2_GLOW, jfgMizarRawAddrU32(&gMod068_mizarinit_data_56));
    jfgMizarEmitGfxCmd(dl_cursor, JFG_MIZAR_GFX_RDPPIPESYNC, 0U);
    camPopModelMtx(dl_cursor);

    obj->scale = 1.0f;
    camPushModelMtx(dl_cursor, jfgMizarMtxPtrFromBytePtrPtr(mtx_cursor), jfgMizarObjWord(obj), 1.0f, 0.0f);
    texDPTextureX(dl_cursor, obj->obj_def->extra_assets[0], 0x206, 0);

    jfgMizarEmitBeamStrips(dl_cursor, state, &state->vtx_buffers[state->electro_buf_idx][0]);

    col_override = jfgMizarElectroColorOverride();
    sprSetIA2ColOverride(0xFFU, 0xFFU, 0xFFU, col_override[0], col_override[1], col_override[2]);
    camDoSpriteDirect(
        dl_cursor,
        jfgMizarMtxPtrFromBytePtrPtr(mtx_cursor),
        jfgMizarVtxPtrFromWord(vtx_cursor),
        jfgMizarObjWord(obj->obj_def->extra_assets[2]),
        (s16)(s32)state->electro_sprite_pos.x,
        (s16)(s32)state->electro_sprite_pos.y,
        (s16)(s32)state->electro_sprite_pos.z,
        0,
        state->mode_data.electro.beam_scale * 3.0f,
        0,
        JFG_MIZAR_ELECTRO_SPR_FLAGS,
        0xFFU
    );
    sprClearIA2ColOverride();

    jfgMizarEmitGfxCmd(dl_cursor, JFG_MIZAR_GFX_SETPRIMCOLOR, JFG_MIZAR_BEAM_COLOR_WHITE);
    jfgMizarEmitGfxCmd(dl_cursor, JFG_MIZAR_GFX_SETENVCOLOR, JFG_MIZAR_BEAM_COLOR_WHITE);
    camPopModelMtx(dl_cursor);
    texDPInit(dl_cursor);
}

void mizarDeathInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgMizarCommonObj *obj = jfgMizarObjFromOpaque(obj_raw);
    JfgMizarBeamState *state = obj->state;
    const JfgMizarDeathSetup *setup = setup_raw;
    s32 buf_idx;
    s32 vtx_idx;
    s32 pair_idx;
    s16 prev_t = 0;
    s8 vtx_base = 0;
    s32 tex_y = 0x40;
    s32 i;

    state->part_idx = (s16)setup->part_idx;
    state->target_obj = setup->target_obj;

    for (buf_idx = 0; buf_idx < JFG_MIZAR_BEAM_STRIP_COUNT; buf_idx++) {
        for (vtx_idx = 0; vtx_idx < JFG_MIZAR_BEAM_VTX_COUNT; vtx_idx++) {
            JfgMizarBeamVtx *vtx = &state->vtx_buffers[buf_idx][vtx_idx];

            vtx->x = 0;
            vtx->y = 0;
            vtx->z = 0;
            vtx->r = -1;
            vtx->g = -1;
            vtx->b = -1;
            vtx->a = -1;
        }
    }

    for (pair_idx = 0; pair_idx < JFG_MIZAR_BEAM_TRI_PAIR_COUNT; pair_idx++) {
        JfgMizarBeamTriPair *pair = &state->tri_data.tri_pairs[pair_idx];
        s16 next_t = (s16)(((tex_y / 8) - 1) << 5);
        s8 vtx_a1 = (s8)(vtx_base + 1);
        s8 vtx_a2 = (s8)(vtx_base + 2);
        s8 vtx_a3 = (s8)(vtx_base + 3);

        pair->tri_a.cmd = 0x40;
        pair->tri_a.v0 = vtx_base;
        pair->tri_a.v1 = vtx_a1;
        pair->tri_a.v2 = vtx_a2;
        pair->tri_a.s0 = 0x1E0;
        pair->tri_a.t0 = prev_t;
        pair->tri_a.s1 = 0;
        pair->tri_a.t1 = prev_t;
        pair->tri_a.s2 = 0x1E0;
        pair->tri_a.t2 = next_t;

        pair->tri_b.cmd = 0x40;
        pair->tri_b.v0 = vtx_a1;
        pair->tri_b.v1 = vtx_a3;
        pair->tri_b.v2 = vtx_a2;
        pair->tri_b.s0 = 0;
        pair->tri_b.t0 = prev_t;
        pair->tri_b.s1 = 0;
        pair->tri_b.t1 = next_t;
        pair->tri_b.s2 = 0x1E0;
        pair->tri_b.t2 = next_t;

        tex_y += 0x40;
        prev_t = next_t;
        vtx_base = vtx_a2;
    }

    for (i = 0; i < 2; i++) {
        state->spin_angles[i] = setup->init_angles[i];
        state->spin_speeds[i] = setup->spin_speeds[i];
        state->twist_steps[i] = setup->twist_steps[i];
    }
}

void mizarDeathControl(OpaquePtr obj_raw, s32 ticks) {
    JfgMizarCommonObj *obj = jfgMizarObjFromOpaque(obj_raw);
    JfgMizarBeamState *state = obj->state;
    const JfgMizarPartDef7 *part_defs = jfgMizarPartDefs();
    const Vec3f *waypoints = jfgMizarWaypoints();
    const f32 *profile = jfgMizarDeathProfile();
    const JfgMizarPartDef7 *part_cfg = &part_defs[state->part_idx];
    const JfgMizarCommonObj *target_obj = jfgMizarObjFromOpaque(state->target_obj);
    const Vec3f *end_pos = &waypoints[part_defs[JFG_MIZAR_DEATH_PART_TABLE_IDX].waypoint_idx];
    s32 vtx_idx = mathRnd(part_cfg->mesh_start, part_cfg->mesh_end);
    Vec2f spiral_offsets[JFG_MIZAR_BEAM_STEP_COUNT] = {{0}};
    Vec3f delta;
    f32 horiz_dist;
    f32 total_dist;
    s16 z_step;
    s16 uv_step;
    s32 strip_idx;
    s32 cmd_idx;

    obj->pos = target_obj->child_list_6C[0]->vertices[vtx_idx];
    state->mode_data.end_pos = *end_pos;
    state->death_buf_idx ^= 1U;

    delta.x = state->mode_data.end_pos.x - obj->pos.x;
    delta.y = state->mode_data.end_pos.y - obj->pos.y;
    delta.z = state->mode_data.end_pos.z - obj->pos.z;

    horiz_dist = sqrtf((delta.x * delta.x) + (delta.z * delta.z));
    obj->rot_x = (s16)(Arctanf(delta.x, delta.z) + 0x8000);
    obj->rot_y = (s16)Arctanf(delta.y, horiz_dist);
    state->active_flag = 1U;

    total_dist = sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z));
    z_step = (s16)(s32)(-(total_dist / 8.0f));

    for (strip_idx = 0; strip_idx < JFG_MIZAR_BEAM_STRIP_COUNT; strip_idx++) {
        s16 spin_angle = state->spin_angles[strip_idx];
        s16 ring_phase = 0;
        s16 z_coord = 0;
        s32 step;
        JfgMizarBeamVtx *horiz_vtx = &state->vtx_buffers[state->death_buf_idx][strip_idx * (JFG_MIZAR_BEAM_HALF_VTX * 2)];
        JfgMizarBeamVtx *vert_vtx = horiz_vtx + JFG_MIZAR_BEAM_HALF_VTX;

        state->spin_angles[strip_idx] = (s16)(spin_angle + (ticks * state->spin_speeds[strip_idx]));

        for (step = 0; step < JFG_MIZAR_BEAM_STEP_COUNT; step++) {
            f32 ring_radius = Sinf((u32)(s32)ring_phase) * JFG_MIZAR_DEATH_RADIUS_AMP;
            f32 ring_x = Sinf((u32)(s32)spin_angle) * ring_radius;
            f32 ring_y = Cosf((s32)spin_angle) * ring_radius;
            f32 half_width = profile[step] * JFG_MIZAR_DEATH_WIDTH_SCALE;
            f32 center_x;
            f32 center_y;

            ring_phase = (s16)(ring_phase + 0x1000);

            if (strip_idx == 0) {
                spiral_offsets[step].x = ring_x;
                spiral_offsets[step].y = ring_y;
                ring_x = 0.0f;
                ring_y = 0.0f;
            }

            center_x = spiral_offsets[step].x;
            center_y = spiral_offsets[step].y;

            horiz_vtx[0].x = (s16)(s32)((ring_x - half_width) + center_x);
            horiz_vtx[0].y = (s16)(s32)(ring_y + center_y);
            horiz_vtx[0].z = z_coord;
            horiz_vtx[1].x = (s16)(s32)(ring_x + half_width + center_x);
            horiz_vtx[1].y = (s16)(s32)(ring_y + center_y);
            horiz_vtx[1].z = z_coord;

            vert_vtx[0].x = (s16)(s32)(ring_x + center_x);
            vert_vtx[0].y = (s16)(s32)((ring_y - half_width) + center_y);
            vert_vtx[0].z = z_coord;
            vert_vtx[1].x = (s16)(s32)(ring_x + center_x);
            vert_vtx[1].y = (s16)(s32)(ring_y + half_width + center_y);
            vert_vtx[1].z = z_coord;

            horiz_vtx += 2;
            vert_vtx += 2;
            z_coord = (s16)(z_coord + z_step);
            spin_angle = (s16)(spin_angle + state->twist_steps[strip_idx]);
        }
    }

    uv_step = (s16)(ticks << 5);
    for (cmd_idx = 0; cmd_idx < JFG_MIZAR_BEAM_TRI_CMD_COUNT; cmd_idx++) {
        JfgMizarBeamTriCmd *cmd = &state->tri_data.tri_cmds[cmd_idx];

        cmd->t0 = (s16)(cmd->t0 - uv_step);
        cmd->t1 = (s16)(cmd->t1 - uv_step);
        cmd->t2 = (s16)(cmd->t2 - uv_step);

        if ((cmd_idx + 1) < JFG_MIZAR_BEAM_TRI_CMD_COUNT) {
            JfgMizarBeamTriCmd *next_cmd = &state->tri_data.tri_cmds[cmd_idx + 1];

            if (next_cmd->t0 < JFG_MIZAR_BEAM_UV_WRAP_MIN) {
                next_cmd->t0 = (s16)(next_cmd->t0 + JFG_MIZAR_BEAM_UV_WRAP_ADD);
                next_cmd->t1 = (s16)(next_cmd->t1 + JFG_MIZAR_BEAM_UV_WRAP_ADD);
                next_cmd->t2 = (s16)(next_cmd->t2 + JFG_MIZAR_BEAM_UV_WRAP_ADD);
            }
        }
    }

    obj->draw_dist = total_dist;
}

void mizarDeathDraw(BytePtr *dl_cursor, s32 mtx_cursor, BytePtr *obj_raw) {
    JfgMizarCommonObj *obj = jfgMizarObjFromBytePtrPtr(obj_raw);
    JfgMizarBeamState *state = obj->state;

    if (state->active_flag == 0U) {
        return;
    }

    obj->scale = 1.0f;
    camPushModelMtx(dl_cursor, jfgMizarMtxPtrFromWord(mtx_cursor), jfgMizarObjWord(obj), 1.0f, 0.0f);
    texDPTextureX(dl_cursor, obj->obj_def->extra_assets[0], 0x206, 0);

    jfgMizarEmitBeamStrips(dl_cursor, state, &state->vtx_buffers[state->death_buf_idx][0]);

    jfgMizarEmitGfxCmd(dl_cursor, JFG_MIZAR_GFX_SETPRIMCOLOR, JFG_MIZAR_BEAM_COLOR_WHITE);
    jfgMizarEmitGfxCmd(dl_cursor, JFG_MIZAR_GFX_SETENVCOLOR, JFG_MIZAR_BEAM_COLOR_WHITE);
    camPopModelMtx(dl_cursor);
    texDPInit(dl_cursor);
}

void mizarImpactInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgMizarCommonObj *obj = jfgMizarObjFromOpaque(obj_raw);
    Wave6aModsBossesJfgMizarImpactState *state = obj->state;
    const Wave6aModsBossesJfgMizarImpactSetup *setup = setup_raw;

    state->scale = gMod068_mizarinit_data_137;
    state->damage = (s32)setup->damage;
    state->start_time = setup->start_time;
    state->end_time = setup->end_time;
    state->expand_speed = gMod068_mizarinit_data_138;
}
