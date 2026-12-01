/* Jet Force Gemini HUD instrument health meter rendering, initialization, and screen coordinate helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b00.h"

static void jfgInstEmitHealthVtxLoad(u32 byte_offset) {
    u32 vtx_seg = jfgInstMeterVtxSegAddr(byte_offset);
    u32 vtx_cmd0 = ((((vtx_seg & JFG_INST_DL_VTX_MODE_MASK) | JFG_INST_DL_VTX_BASE_FLAGS) & 0xFFU) << 16)
        | JFG_INST_DL_OP_VTX_BASE;

    jfgInstEmitGfxCmd(vtx_cmd0, vtx_seg);
}

static void jfgInstEmitHealthSegment(s32 cur_offset, s32 *tri_block_idx, s32 *vtx_rem, s32 can_reload) {
    u32 env_byte;
    u32 env_color;

    texDPTextureX(jfgInstGfxCursor(), jfgInstGetMeterTexture(), JFG_INST_HEALTH_TEX_ID, cur_offset);
    jfgInstEmitGfxCmd(JFG_INST_DL_OP_RDPPIPESYNC, 0U);

    env_byte = (u32)((cur_offset >> 8) & 0xFF);
    env_color = (env_byte << 24) | (env_byte << 16) | (env_byte << 8) | env_byte;
    jfgInstEmitGfxCmd(JFG_INST_DL_OP_SETENVCOLOR, env_color);

    jfgInstEmitGfxCmd(JFG_INST_DL_OP_TRI_SEGMENT, jfgInstTriBlockSegAddr(*tri_block_idx));
    *vtx_rem -= 2;
    *tri_block_idx += 1;

    if ((*vtx_rem == 0) && (can_reload != 0)) {
        jfgInstEmitHealthVtxLoad(JFG_INST_HEALTH_VTX_HALF_BYTES);
        *tri_block_idx = 0;
        *vtx_rem = JFG_INST_HEALTH_VTX_BATCH_COUNT;
    }
}

void instDrawHealth(OpaquePtr obj_raw, s32 hp, s32 max_hp, s32 delta_ticks) {
    JfgInstActorObj *actor = obj_raw;
    s32 player_id;
    s16 *prev_hp = jfgInstHealthPrevHp();
    s16 *timers = jfgInstHealthTimers();
    u8 *alphas = jfgInstHealthAlphas();
    s32 (*seg_offsets)[JFG_INST_HEALTH_MAX_SEGMENTS] = jfgInstHealthSegOffsets();
    s32 timer;
    s32 step_idx;
    JfgMtx44Cols ortho_mtx;
    s32 screen_w = 0;
    s32 screen_h = 0;
    s32 tri_block_idx = 0;
    s32 vtx_rem = JFG_INST_HEALTH_VTX_BATCH_COUNT;

    if (hp < 0) {
        hp = 0;
    }

    player_id = actor->ctrl->player_id;
    if (hp != (s32)prev_hp[player_id]) {
        prev_hp[player_id] = (s16)hp;
        timers[player_id] = (s16)objTvTimes(JFG_INST_HEALTH_SHOW_TICKS);
    }

    timer = (s32)timers[player_id];
    if (delta_ticks >= timer) {
        return;
    }

    timer -= delta_ticks;
    timers[player_id] = (s16)timer;

    if (timer >= JFG_INST_HEALTH_FADEIN_THRESH) {
        for (step_idx = 0; step_idx < delta_ticks; step_idx++) {
            u8 cur_alpha = alphas[player_id];
            alphas[player_id] = (u8)(cur_alpha + ((0xFF - (s32)cur_alpha) / 8));
        }
    } else if (timer < JFG_INST_HEALTH_FADEOUT_THRESH) {
        for (step_idx = 0; step_idx < delta_ticks; step_idx++) {
            u8 cur_alpha = alphas[player_id];
            alphas[player_id] = (u8)(cur_alpha - ((s32)cur_alpha / 8));
        }
    }

    texDPInit(jfgInstGfxCursor());
    camCopyOrthoMatrix(&ortho_mtx);
    viGetCurrentSize(&screen_w, &screen_h);

    if (numberOfPlayers == 1U) {
        matrixTranslate(gMainExtData_230 + 1.0f, gMainExtData_231 - 2.0f, 0.0f, &ortho_mtx);
    } else {
        s32 pos_x = 0;
        s32 pos_y = 0;

        instGetPos(0, player_id, &pos_x, &pos_y);
        matrixTranslate((f32)pos_x, (f32)pos_y, 0.0f, &ortho_mtx);
        matrixScale(gMod006_instlockmsg_data_20, gMod006_instlockmsg_data_20, 1.0f, &ortho_mtx);
    }

    mathMtxF2L(&ortho_mtx, jfgInstFrontMtxOpaque());
    jfgInstEmitGfxCmd(JFG_INST_DL_OP_MTX, frontmtx + JFG_INST_KSEG0_WRAP_BASE);
    frontmtx += (u32)sizeof(JfgMtxFixed44);
    jfgInstEmitHealthVtxLoad(0U);

    if (numberOfPlayers != 1U) {
        s32 seg_count = ((max_hp * JFG_INST_HEALTH_SEG_HP) + 4) / JFG_INST_HEALTH_SEG_HP;
        s32 rem_hp = hp;
        s32 seg;

        for (seg = 0; seg < seg_count; seg++) {
            s32 target_offset = seg << 17;
            s32 cur_offset;

            if (rem_hp < JFG_INST_HEALTH_SEG_HP) {
                s32 alpha_scale = ((rem_hp * 92) / JFG_INST_HEALTH_SEG_HP) + 100;
                s32 prim_alpha = ((s32)alphas[player_id] * alpha_scale) >> 8;

                jfgInstEmitGfxCmd(JFG_INST_DL_OP_SETPRIMCOLOR, ((u32)prim_alpha & 0xFFU) | JFG_INST_PRIM_RGB_WHITE);
                seg_offsets[player_id][seg] = ((((JFG_INST_HEALTH_SEG_HP - rem_hp) << 16) / JFG_INST_HEALTH_SEG_HP) + target_offset);
            } else {
                s32 prim_alpha = ((s32)alphas[player_id] * 0xC0) >> 8;

                jfgInstEmitGfxCmd(JFG_INST_DL_OP_SETPRIMCOLOR, ((u32)prim_alpha & 0xFFU) | JFG_INST_PRIM_RGB_WHITE);
            }

            cur_offset = seg_offsets[player_id][seg];
            cur_offset += (target_offset - cur_offset) / 8;
            seg_offsets[player_id][seg] = cur_offset;

            rem_hp = (rem_hp >= (JFG_INST_HEALTH_SEG_HP + 1)) ? (rem_hp - JFG_INST_HEALTH_SEG_HP) : 0;
            jfgInstEmitHealthSegment(cur_offset, &tri_block_idx, &vtx_rem, seg_count != (seg + 1));
        }
    } else {
        s32 prim_alpha = ((s32)alphas[player_id] * 0xC0) >> 8;
        s32 seg_divisor = max_hp + 1;
        s32 rem_bars = hp % seg_divisor;
        s32 seg;

        jfgInstEmitGfxCmd(JFG_INST_DL_OP_SETPRIMCOLOR, ((u32)prim_alpha & 0xFFU) | JFG_INST_PRIM_RGB_WHITE);

        for (seg = 0; seg < max_hp; seg++) {
            s32 target_offset = seg << 17;
            s32 cur_offset;

            if (rem_bars <= 0) {
                s32 dim_alpha = ((s32)alphas[player_id] << 7) >> 8;

                jfgInstEmitGfxCmd(JFG_INST_DL_OP_SETPRIMCOLOR, ((u32)dim_alpha & 0xFFU) | JFG_INST_PRIM_RGB_WHITE);
                target_offset += 0x10000;
            }

            cur_offset = seg_offsets[player_id][seg];
            cur_offset += (target_offset - cur_offset) >> 2;
            seg_offsets[player_id][seg] = cur_offset;

            jfgInstEmitHealthSegment(cur_offset, &tri_block_idx, &vtx_rem, seg != 11);
            rem_bars--;
        }

        camStandardOrtho(jfgInstGfxCursor(), jfgInstMtxCursor());

        if (gMainExtData_232 == JFG_INST_HEALTH_BAR_SCALE_SENT) {
            gMainExtData_232 = (f32)(hp / seg_divisor);
        } else if (delta_ticks > 0) {
            f32 target_fill = (f32)(hp / seg_divisor);
            f32 cur_fill = gMainExtData_232;

            for (step_idx = 0; step_idx < delta_ticks; step_idx++) {
                cur_fill += (target_fill - cur_fill) * JFG_INST_HEALTH_BAR_LERP;
            }
            gMainExtData_232 = cur_fill;
        }

        objtrans = ((s32)alphas[player_id] * 0xA4) >> 8;
        frontDrawObj(JFG_INST_HEALTH_OBJ_SLOT);
        objtrans = 0xFF;
    }
}

void instInitHealthMeter(void) {
    JfgInstHealthVtx *vtx_buf = mmAlloc(JFG_INST_HEALTH_VTX_BUF_BYTES, -1);
    f32 inner_radius;
    s16 angle = 0;
    s32 step;
    s32 player_idx;
    s32 (*seg_offsets)[JFG_INST_HEALTH_MAX_SEGMENTS] = jfgInstHealthSegOffsets();
    s16 *timers = jfgInstHealthTimers();
    s16 *prev_hp = jfgInstHealthPrevHp();
    u8 *alphas = jfgInstHealthAlphas();

    gMod006_instlockmsg_data_2 = vtx_buf;
    if (vtx_buf == NULL) {
        return;
    }

    inner_radius = (numberOfPlayers == 1U) ? JFG_INST_HEALTH_INNER_RADIUS_1P : JFG_INST_HEALTH_INNER_RADIUS_MP;

    for (step = 0; step < JFG_INST_HEALTH_RING_STEPS; step++) {
        JfgInstHealthVtx *outer = &vtx_buf[step * 2];
        JfgInstHealthVtx *inner = &vtx_buf[(step * 2) + 1];

        outer->x = (s16)(s32)(Sinf((u32)(s32)angle) * JFG_INST_HEALTH_OUTER_RADIUS);
        outer->y = (s16)(s32)(Cosf((s32)angle) * JFG_INST_HEALTH_OUTER_RADIUS);
        outer->z = 0;
        outer->r = 0xFFU;
        outer->g = 0xFFU;
        outer->b = 0xFFU;
        outer->a = 0xFFU;

        inner->x = (s16)(s32)(Sinf((u32)(s32)angle) * inner_radius);
        inner->y = (s16)(s32)(Cosf((s32)angle) * inner_radius);
        inner->z = 0;
        inner->r = 0xFFU;
        inner->g = 0xFFU;
        inner->b = 0xFFU;
        inner->a = 0xFFU;

        if (step != JFG_INST_HEALTH_ANGLE_HOLD_IDX) {
            angle = (s16)(angle - JFG_INST_HEALTH_ANGLE_STEP);
        }
    }

    for (player_idx = 0; player_idx < JFG_INST_HEALTH_MAX_PLAYERS; player_idx++) {
        s32 seg;
        s32 seg_val = 0x10000;

        for (seg = 0; seg < JFG_INST_HEALTH_MAX_SEGMENTS; seg++) {
            seg_offsets[player_idx][seg] = seg_val;
            seg_val += 0x20000;
        }
        alphas[player_idx] = 0xFFU;
        timers[player_idx] = (s16)objTvTimes(JFG_INST_HEALTH_SHOW_TICKS);
        prev_hp[player_idx] = JFG_INST_HEALTH_INIT_HP;
    }
}

void instFreeHealthMeter(void) {
    if (gMod006_instlockmsg_data_2 != NULL) {
        /* TODO: binary passes gMod006_instlockmsg_data_2 in $a0; game_api.h types mmFree(void). */
        mmFree();
        gMod006_instlockmsg_data_2 = NULL;
    }
}

void instGetPos(s32 instrument_idx, s32 player_idx, s32 *out_x, s32 *out_y) {
    s32 video_mode = viGetVideoMode();
    const JfgInstCoordPair *base_table = jfgInstBasePosTable();
    const JfgInstCoordPair *offset_table;
    s32 base_x = 0;
    s32 base_y = 0;
    s32 off_x = 0;
    s32 off_y = 0;

    if (numberOfPlayers == 2U) {
        if (((video_mode & 1) != 0) || (frontGet2PlayerSplit() != 0U)) {
            base_x = (s32)base_table[2 + player_idx].x;
            base_y = (s32)base_table[2 + player_idx].y;
            offset_table = jfgInstOffsetTable(2);
        } else {
            base_x = (s32)base_table[player_idx].x;
            base_y = (s32)base_table[player_idx].y;
            offset_table = jfgInstOffsetTable(1);
        }
    } else {
        base_x = (s32)base_table[4 + player_idx].x;
        base_y = (s32)base_table[4 + player_idx].y;
        offset_table = jfgInstOffsetTable(0);
    }

    viConvertXY(&base_x, &base_y);

    off_x = (s32)offset_table[instrument_idx * 2].x;
    off_y = (s32)offset_table[instrument_idx * 2].y;
    viConvertXY(&off_x, &off_y);

    *out_x = off_x + base_x;
    *out_y = off_y + base_y;
}

void instSpriteToScreenCoord(s32 *x, s32 *y) {
    s32 screen_w = 0;
    s32 screen_h = 0;

    viGetCurrentSize(&screen_w, &screen_h);
    *x += (s32)((u32)screen_w >> 1);
    *y = (s32)((u32)screen_h >> 1) - *y;
}
