/* FMV display-list renderer, deathmatch object table getter, and light-show spark/trail ops. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b04.h"

void fmvDraw(OpaquePtr stream_raw, BytePtr *dl_cursor, f32 scale) {
    JfgFmvStream *stream = stream_raw;
    JfgFmvTableEntry *entry = NULL;
    BytePtr cur_buf = NULL;
    BytePtr next_buf = NULL;
    s16 width = 0;
    s16 rows_rem = 0;
    u32 blend_frac = 0U;
    u32 alpha_byte = 0U;
    s32 x0_q2 = 0;
    s32 x1_q2 = 0;
    s32 y_cur_q16 = 0;
    f32 y_step_q16 = 0.0f;
    s32 row_bytes = 0;
    s32 inv_scale_q10 = 0;
    u32 dsdx_dtdy = 0U;

    if ((stream == NULL) || (stream->fmv_id == -1)) {
        return;
    }

    entry = &jfgGetFmvTable()[stream->fmv_id];
    cur_buf = stream->buffers[stream->cur_slot];
    next_buf = stream->buffers[stream->next_slot];
    width = entry->width;
    rows_rem = entry->height;
    blend_frac = (u32)stream->frame_pos & 0xFFU;

    if (scale == 1.0f) {
        jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_DL, jfgGfxAddrWord(&gMod055_fmvstart_data_1));
    } else {
        jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_DL, jfgGfxAddrWord(&gMod055_fmvstart_data_2));
    }

    alpha_byte = stream->alpha;
    jfgEmitGfxCmd(
        dl_cursor,
        JFG_GBI_CMD_SETPRIMCOLOR,
        (alpha_byte << 24) | (alpha_byte << 16) | (alpha_byte << 8) | 0xFFU
    );
    jfgEmitGfxCmd(
        dl_cursor,
        JFG_GBI_CMD_SETENVCOLOR,
        (blend_frac << 24) | (blend_frac << 16) | (blend_frac << 8) | blend_frac
    );

    x0_q2 = (s32)stream->screen_x * 4;
    x1_q2 = (s32)((f32)width * scale * 4.0f) + x0_q2;
    y_cur_q16 = (s32)stream->screen_y << 16;
    row_bytes = (s32)width * 2;
    inv_scale_q10 = (s32)(1024.0f / scale) & 0xFFFF;
    dsdx_dtdy = ((u32)inv_scale_q10 << 16) | (u32)inv_scale_q10;
    y_step_q16 = scale * 65536.0f;

    if (rows_rem != 0) {
        s32 max_strip_rows = (JFG_FMV_TEX_TMEM_STRIP_BYTES / row_bytes) & ~1;
        u32 tile_line = (u32)(((row_bytes + 7) >> 3) & 0x1FF);
        u32 settile_tile0_cmd0 = JFG_GBI_CMD_SETTILE_RGBA16 | (tile_line << 9);
        u32 settile_tile1_cmd0 = settile_tile0_cmd0 | JFG_FMV_TILE1_TMEM_WORD;
        u32 width_m1_q2 = (((u32)((s32)width - 1) * 4U) & 0xFFFU) << 12;
        u32 settilesize_tile1_cmd1 = width_m1_q2 | JFG_FMV_SETTILESIZE_TILE1;
        u32 texrect_cmd0_base = JFG_GBI_CMD_TEXRECT | (((u32)x1_q2 & 0xFFFU) << 12);
        u32 texrect_cmd1_base = ((u32)x0_q2 & 0xFFFU) << 12;

        do {
            s16 strip_rows = rows_rem;
            s32 y_next_q16 = 0;
            s32 texels_m1 = 0;
            s32 load_dx_cnt = 0;
            u32 loadblock_cmd1 = 0U;
            u32 strip_h_q2 = 0U;
            s32 strip_bytes = 0;

            if (max_strip_rows < (s32)rows_rem) {
                strip_rows = (s16)max_strip_rows;
                rows_rem = (s16)((s32)rows_rem - max_strip_rows);
            } else {
                rows_rem = 0;
            }

            y_next_q16 = y_cur_q16 + (s32)((f32)strip_rows * y_step_q16);
            texels_m1 = ((s32)width * (s32)strip_rows) - 1;
            load_dx_cnt = (texels_m1 < JFG_FMV_MAX_LOAD_TEXELS_M1) ? texels_m1 : JFG_FMV_MAX_LOAD_TEXELS_M1;
            loadblock_cmd1 = JFG_FMV_LOADBLOCK_TILE7 | (((u32)load_dx_cnt & 0xFFFU) << 12);
            strip_h_q2 = ((u32)((s32)strip_rows - 1) * 4U) & 0xFFFU;

            jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_SETTIMG_RGBA16, jfgGfxAddrWord(next_buf));
            jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_SETTILE_RGBA16 | JFG_FMV_TILE1_TMEM_WORD, JFG_FMV_LOAD_TILE_WORD1);
            jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_RDPLOADSYNC, 0U);
            jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_LOADBLOCK, loadblock_cmd1);
            jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_RDPPIPESYNC, 0U);
            jfgEmitGfxCmd(dl_cursor, settile_tile1_cmd0, JFG_FMV_TILE1_DESC_WORD1);
            jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_SETTILESIZE, settilesize_tile1_cmd1 | strip_h_q2);

            jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_SETTIMG_RGBA16, jfgGfxAddrWord(cur_buf));
            jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_SETTILE_RGBA16, JFG_FMV_LOAD_TILE_WORD1);
            jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_RDPLOADSYNC, 0U);
            jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_LOADBLOCK, loadblock_cmd1);
            jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_RDPPIPESYNC, 0U);
            jfgEmitGfxCmd(dl_cursor, settile_tile0_cmd0, JFG_FMV_TILE0_DESC_WORD1);
            jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_SETTILESIZE, width_m1_q2 | strip_h_q2);

            jfgEmitGfxCmd(
                dl_cursor,
                texrect_cmd0_base | (((u32)y_next_q16 >> 14) & 0xFFFU),
                texrect_cmd1_base | (((u32)y_cur_q16 >> 14) & 0xFFFU)
            );
            jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_RDPHALF_1, 0U);
            jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_RDPHALF_2, dsdx_dtdy);

            y_cur_q16 = y_next_q16;
            strip_bytes = (s32)strip_rows * row_bytes;
            cur_buf += strip_bytes;
            next_buf += strip_bytes;
        } while (rows_rem != 0);
    }

    texDPInit(dl_cursor);
    jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_SETPRIMCOLOR, 0xFFFFFFFFU);
    jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_SETENVCOLOR, 0xFFFFFFFFU);
}

s32 getDeathMatchObjectTable(void) {
    return jfgGetDeathMatchObjectTableWord();
}

void lightshowdraw_step_1(BytePtr *vtx_cursor, OpaquePtr node_raw, s32 alpha) {
    JfgLightShowNode *node = node_raw;
    Vec3f pts[2];
    JfgLightShowTrailVtx *out = NULL;

    pts[0].x = -node->half_width;
    pts[0].y = 0.0f;
    pts[0].z = 0.0f;
    pts[1].x = node->half_width;
    pts[1].y = 0.0f;
    pts[1].z = 0.0f;

    pointListRPYTransform(2, &node->rot, pts, pts);

    pts[0].x += node->pos.x;
    pts[0].y += node->pos.y;
    pts[0].z += node->pos.z;
    pts[1].x += node->pos.x;
    pts[1].y += node->pos.y;
    pts[1].z += node->pos.z;

    out = jfgAllocLightShowTrailVerts(vtx_cursor);
    out[0].x = (s16)(s32)pts[0].x;
    out[0].y = (s16)(s32)pts[0].y;
    out[0].z = (s16)(s32)pts[0].z;
    out[0].r = 0xFFU;
    out[0].g = 0xFFU;
    out[0].b = 0xFFU;
    out[0].a = (u8)alpha;

    out[1].x = (s16)(s32)pts[1].x;
    out[1].y = (s16)(s32)pts[1].y;
    out[1].z = (s16)(s32)pts[1].z;
    out[1].r = 0xFFU;
    out[1].g = 0xFFU;
    out[1].b = 0xFFU;
    out[1].a = (u8)alpha;
}

void lightshowdraw_step_2(OpaquePtr spark_raw) {
    JfgLightShowSpark *spark = spark_raw;
    BytePtr vtx_cursor = NULL;
    f32 saved_half_width = 0.0f;
    s32 idx = 0;

    if (spark->trail_count == 0U) {
        return;
    }

    spark->vtx_buf_idx ^= 1U;
    vtx_cursor = spark->vtx_bufs[spark->vtx_buf_idx];

    saved_half_width = spark->head.half_width;
    spark->head.half_width = (f32)spark->head_half_width;
    lightshowdraw_step_1(&vtx_cursor, &spark->head, (s32)spark->alpha);
    spark->head.half_width = saved_half_width;

    idx = (s32)spark->trail_head - 1;
    for (;;) {
        if (idx < 0) {
            idx = JFG_LIGHTSHOW_TRAIL_LEN - 1;
        }
        lightshowdraw_step_1(&vtx_cursor, &spark->trail[idx], (s32)spark->trail[idx].u.trail.alpha);
        if (idx == (s32)spark->trail_tail) {
            break;
        }
        idx -= 1;
    }
}

void lightshowdraw_step_3(OpaquePtr obj_raw, f32 *spark_raw, s32 tick_rate) {
    JfgLightShowObj *obj = obj_raw;
    OpaquePtr spark_opaq = spark_raw;
    JfgLightShowSpark *spark = spark_opaq;
    u8 trail_count = spark->trail_count;
    s16 intensity = 0;

    if (trail_count != 0U) {
        u8 idx = spark->trail_tail;

        do {
            JfgLightShowNode *node = &spark->trail[idx];

            idx += 1U;
            if ((s32)idx >= JFG_LIGHTSHOW_TRAIL_LEN) {
                idx = 0U;
            }

            node->u.trail.life -= 1;
            if (node->u.trail.life < 0) {
                spark->trail_tail = idx;
                spark->trail_count -= 1U;
            } else {
                node->u.trail.alpha = (u8)(((s32)node->u.trail.life * JFG_LIGHTSHOW_ALPHA_DECAY_SCALE * (s32)spark->alpha) >> 8);
            }
        } while (idx != spark->trail_head);

        trail_count = spark->trail_count;
    }

    intensity = obj->state_68->intensity;
    spark->alpha = (u8)intensity;

    if (((s32)trail_count < JFG_LIGHTSHOW_TRAIL_LEN) && ((intensity & 0xFF) != 0)) {
        u8 head_idx = spark->trail_head;
        JfgLightShowNode *new_node = &spark->trail[head_idx];

        spark->trail_count = (u8)(trail_count + 1U);
        head_idx += 1U;
        if ((s32)head_idx >= JFG_LIGHTSHOW_TRAIL_LEN) {
            head_idx = 0U;
        }
        spark->trail_head = head_idx;

        new_node->rot = spark->head.rot;
        new_node->u.trail.life = JFG_LIGHTSHOW_TRAIL_MAX_LIFE;
        new_node->u.trail.alpha = (u8)((JFG_LIGHTSHOW_TRAIL_MAX_LIFE * JFG_LIGHTSHOW_ALPHA_DECAY_SCALE * (s32)spark->alpha) >> 8);
        new_node->half_width = (f32)spark->head_half_width;
        new_node->pos = spark->head.pos;
    }

    spark->head.rot.x = (s16)(spark->head.rot.x + (spark->rot_vel_x * tick_rate));
    spark->head.rot.y = (s16)(spark->head.rot.y + (spark->rot_vel_y * tick_rate));
    spark->head.rot.z = (s16)(spark->head.rot.z + (spark->rot_vel_z * tick_rate));
    spark->head.pos.x = 0.0f;
    spark->head.pos.y = (f32)spark->head.u.orbit_dist;
    spark->head.pos.z = 0.0f;

    pointListRPYTransform(1, &spark->head.rot, &spark->head.pos, &spark->head.pos);

    spark->head.pos.x += obj->pos.x;
    spark->head.pos.y += obj->pos.y;
    spark->head.pos.z += obj->pos.z;

    if (spark->light_ptr != NULL) {
        spark->light_ptr->pos = spark->head.pos;
        changeLightIntensity(spark->light_ptr, (s32)spark->alpha);
    }
}

void lightshowdraw_step_4(OpaquePtr spark_raw) {
    /* TODO: game_api.h omits (obj, tick_rate) args on lightshowdraw_step_4; lightShowControl calls jfgLightShowStep4Full. */
    lightshowdraw_step_3(NULL, spark_raw, 0);
    lightshowdraw_step_2(spark_raw);
}

u8 lightShowInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgLightShowObj *obj = obj_raw;
    JfgLightShowSetup *setup = setup_raw;
    JfgLightShowState *state = obj->state_68;
    JfgLightShowSpark *sparks = NULL;
    u8 spark_count = setup->spark_count;
    s32 i = 0;

    sparks = mmAlloc((s32)((u32)spark_count * sizeof(JfgLightShowSpark)), (s32)JFG_LIGHTSHOW_ALLOC_TAG);
    state->sparks = sparks;
    if (sparks == NULL) {
        state->spark_count = 0U;
        obj->timer_3C = 0;
        return 0U;
    }

    state->spark_count = spark_count;
    state->intensity = (s16)setup->intensity;

    for (i = 0; i < (s32)spark_count; i++) {
        JfgLightShowSpark *spark = &sparks[i];
        JfgLightShowSparkSetup *src = &setup->sparks[i];

        spark->head.rot.x = (s16)((s32)src->rot_x_hi << 8);
        spark->head.rot.y = (s16)((s32)src->rot_y_hi << 8);
        spark->head.rot.z = (s16)((s32)src->rot_z_hi << 8);
        spark->head.u.orbit_dist = (s16)((u32)src->orbit_dist_q2 << 2);
        spark->head.half_width = (f32)src->width_scale * gMod064_lightshowdraw_data_2;
        spark->head.pos.x = 0.0f;
        spark->head.pos.y = (f32)spark->head.u.orbit_dist;
        spark->head.pos.z = 0.0f;

        pointListRPYTransform(1, &spark->head.rot, &spark->head.pos, &spark->head.pos);

        spark->head.pos.x += obj->pos.x;
        spark->head.pos.y += obj->pos.y;
        spark->head.pos.z += obj->pos.z;

        spark->head_half_width = (s16)src->head_half_width;
        spark->rot_vel_x = (s16)((s32)src->rot_vel_x_hi * 16);
        spark->rot_vel_y = (s16)((s32)src->rot_vel_y_hi * 16);
        spark->rot_vel_z = (s16)((s32)src->rot_vel_z_hi * 16);
        spark->r = src->r;
        spark->g = src->g;
        spark->b = src->b;
        spark->reserved_24 = 0.0f;
        spark->alpha = setup->intensity;

        if ((src->light_flags & 1U) != 0U) {
            JfgLightShowLightDesc light_desc = {0};

            light_desc.type = 1U;
            light_desc.falloff_mode = 3U;
            light_desc.flags = (u8)src->light_flags;
            light_desc.joint_idx = 0xFFU;
            light_desc.radius = JFG_LIGHTSHOW_LIGHT_RADIUS;
            light_desc.cylinder_height = JFG_LIGHTSHOW_LIGHT_RADIUS;
            light_desc.r = spark->r;
            light_desc.g = spark->g;
            light_desc.b = spark->b;
            light_desc.intensity = spark->alpha;
            light_desc.colour_cycle_id = -1;
            spark->light_ptr = jfgLightShowAddLight(&light_desc);
        } else {
            spark->light_ptr = NULL;
        }

        spark->trail_tail = 0U;
        spark->trail_head = 0U;
        spark->trail_count = 0U;
        spark->vtx_buf_idx = 1U;
    }

    obj->timer_3C = 0;
    return 0U;
}

u8 lightShowControl(OpaquePtr obj_raw, s32 tick_rate) {
    JfgLightShowObj *obj = obj_raw;
    JfgLightShowState *state = obj->state_68;
    s32 i = 0;

    for (i = 0; i < (s32)state->spark_count; i++) {
        jfgLightShowStep4Full(obj, &state->sparks[i], tick_rate);
    }

    return 0U;
}

void lightshowdraw_step_5(BytePtr *dl_cursor, OpaquePtr spark_raw) {
    JfgLightShowSpark *spark = spark_raw;
    u8 trail_count = spark->trail_count;
    u32 seg_count = 0U;
    u32 vtx_count = 0U;
    u32 vtx_seg_addr = 0U;

    if (trail_count == 0U) {
        return;
    }

    jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_SETPRIMCOLOR, 0xFFFFFFFFU);
    jfgEmitGfxCmd(
        dl_cursor,
        JFG_GBI_CMD_SETENVCOLOR,
        ((u32)spark->r << 24) | ((u32)spark->g << 16) | ((u32)spark->b << 8) | 0xFFU
    );

    seg_count = (u32)trail_count * 2U;
    vtx_count = seg_count + 2U;
    vtx_seg_addr = jfgLightShowVtxSegAddr(spark);

    jfgEmitGfxCmd(
        dl_cursor,
        ((((vtx_count * 8U) | (vtx_seg_addr & 6U)) & 0xFFU) << 16) |
            JFG_GBI_CMD_VTX |
            (((vtx_count * 10U) + 8U) & 0xFFFFU),
        vtx_seg_addr
    );
    jfgEmitGfxCmd(
        dl_cursor,
        (((((seg_count - 1U) * 16U) | 1U) & 0xFFU) << 16) |
            JFG_GBI_CMD_TRI |
            ((seg_count * 16U) & 0xFFFFU),
        jfgGfxAddrWord(&gMod064_lightshowdraw_data_1)
    );
}

void lightshowdraw_step_6(BytePtr *dl_cursor, s32 mtx_cursor, s32 vtx_cursor, OpaquePtr spark_raw, s32 sprite_id) {
    JfgLightShowSpark *spark = spark_raw;

    if (spark->alpha != 0U) {
        sprSetIA2ColOverride(0xFFU, 0xFFU, 0xFFU, spark->r, spark->g, spark->b);
        jfgLightShowCamDoSprite(dl_cursor, mtx_cursor, vtx_cursor, spark_raw, sprite_id, spark->alpha);
        sprClearIA2ColOverride();
    }
}
