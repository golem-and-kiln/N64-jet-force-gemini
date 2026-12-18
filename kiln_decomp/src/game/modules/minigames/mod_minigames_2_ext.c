/* Duck Shoot (Clay Pigeon) aiming, raycasting, reticle/HUD rendering, and arcade camera initialization. */

#include <math.h>
#include <stdio.h>
#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b14.h"

static s32 duckshootApplyStickDeadzone(s32 raw_axis) {
    if ((raw_axis >= -JFG_DUCKSHOOT_STICK_DEADZONE) && (raw_axis <= JFG_DUCKSHOOT_STICK_DEADZONE)) {
        return 0;
    }
    if (raw_axis > 0) {
        s32 scaled = raw_axis - JFG_DUCKSHOOT_STICK_DEADZONE;
        return (scaled > JFG_DUCKSHOOT_STICK_CURVE_MAX) ? JFG_DUCKSHOOT_STICK_CURVE_MAX : scaled;
    } else {
        s32 scaled = raw_axis + JFG_DUCKSHOOT_STICK_DEADZONE;
        return (scaled < -JFG_DUCKSHOOT_STICK_CURVE_MAX) ? -JFG_DUCKSHOOT_STICK_CURVE_MAX : scaled;
    }
}

void duckshootinit_step_1(
    OpaquePtr target_obj_raw,
    OpaquePtr player_state_raw,
    s32 stick_x,
    s32 stick_y,
    s32 buttons_pressed,
    s32 delta_frames
) {
    /* TODO: binary passes unused buttons ($sp+0x10) before pressed and delta_frames; game_api.h omits buttons. */
    JfgDuckShootObj *target_obj = target_obj_raw;
    JfgDuckShootPlayerState *pstate = player_state_raw;
    JfgDuckShootObj *cam = jfgDuckShootGetCamObj();
    s32 screen_w = 0;
    s32 screen_h = 0;
    f32 cursor_target_x;
    f32 cursor_target_y;
    f32 cursor_blend;
    f32 proj_bl_x = 0.0f;
    f32 proj_bl_y = 0.0f;
    f32 proj_tr_x = 0.0f;
    f32 proj_tr_y = 0.0f;

    viGetCurrentSize(&screen_w, &screen_h);

    if (clayPigeonCursor == 0) {
        u32 half_w = (u32)screen_w >> 1;
        u32 half_h = (u32)screen_h >> 1;

        if (stick_x > JFG_DUCKSHOOT_STICK_LIMIT_ABS) {
            stick_x = JFG_DUCKSHOOT_STICK_LIMIT_ABS;
        }
        if (stick_x < -JFG_DUCKSHOOT_STICK_LIMIT_ABS) {
            stick_x = -JFG_DUCKSHOOT_STICK_LIMIT_ABS;
        }
        if (stick_y > JFG_DUCKSHOOT_STICK_Y_LIMIT_ABS) {
            stick_y = JFG_DUCKSHOOT_STICK_Y_LIMIT_ABS;
        }
        if (stick_y < -JFG_DUCKSHOOT_STICK_Y_LIMIT_ABS) {
            stick_y = -JFG_DUCKSHOOT_STICK_Y_LIMIT_ABS;
        }

        cursor_target_x = (f32)((stick_x * 2) + (s32)half_w);
        cursor_target_y = (f32)((stick_y * 2) + (s32)half_h);
        cursor_blend = 1.0f - Powerf(gMod069_duckshootinit_data_17, delta_frames);
    } else {
        const f32 *stick_curve = jfgDuckShootStickCurve();
        f32 vel_blend = 1.0f - Powerf(gMod069_duckshootinit_data_18, delta_frames);
        f32 target_vx;
        f32 target_vy;
        s32 step;

        stick_x = duckshootApplyStickDeadzone(stick_x);
        stick_y = duckshootApplyStickDeadzone(stick_y);

        target_vx = (stick_x < 0) ? -stick_curve[-stick_x] : stick_curve[stick_x];
        pstate->vel_x += (target_vx - pstate->vel_x) * vel_blend;
        if ((stick_x == 0) && (pstate->vel_x > gMod069_duckshootinit_data_19) && (pstate->vel_x < gMod069_duckshootinit_data_20)) {
            pstate->vel_x = 0.0f;
        }

        target_vy = (stick_y < 0) ? -stick_curve[-stick_y] : stick_curve[stick_y];
        pstate->vel_y += (target_vy - pstate->vel_y) * vel_blend;
        if ((stick_y == 0) && (pstate->vel_y > gMod069_duckshootinit_data_21) && (pstate->vel_y < gMod069_duckshootinit_data_22)) {
            pstate->vel_y = 0.0f;
        }

        cursor_target_x = pstate->cursor_x;
        cursor_target_y = pstate->cursor_y;
        for (step = 0; step < delta_frames; step++) {
            cursor_target_x += pstate->vel_x;
            if (clayPigeonCursor == 1) {
                cursor_target_y -= pstate->vel_y;
            } else {
                cursor_target_y += pstate->vel_y;
            }
        }

        if (cursor_target_x < JFG_DUCKSHOOT_CURSOR_X_MIN) {
            cursor_target_x = JFG_DUCKSHOOT_CURSOR_X_MIN;
            pstate->vel_x = 0.0f;
        }
        if (cursor_target_x > JFG_DUCKSHOOT_CURSOR_X_MAX) {
            cursor_target_x = JFG_DUCKSHOOT_CURSOR_X_MAX;
            pstate->vel_x = 0.0f;
        }
        if (cursor_target_y < JFG_DUCKSHOOT_CURSOR_Y_MIN) {
            cursor_target_y = JFG_DUCKSHOOT_CURSOR_Y_MIN;
            pstate->vel_y = 0.0f;
        }
        if (cursor_target_y > JFG_DUCKSHOOT_CURSOR_Y_MAX) {
            cursor_target_y = JFG_DUCKSHOOT_CURSOR_Y_MAX;
            pstate->vel_y = 0.0f;
        }
        cursor_blend = 1.0f;
    }

    pstate->cursor_x += (cursor_target_x - pstate->cursor_x) * cursor_blend;
    pstate->cursor_y += (cursor_target_y - pstate->cursor_y) * cursor_blend;

    if ((camProjectPoint(-JFG_DUCKSHOOT_PROJ_HALF_SPAN, JFG_DUCKSHOOT_PROJ_HALF_SPAN, -JFG_DUCKSHOOT_PROJ_HALF_SPAN, &proj_bl_x, &proj_bl_y, 0) != 0) &&
        (camProjectPoint(JFG_DUCKSHOOT_PROJ_HALF_SPAN, -JFG_DUCKSHOOT_PROJ_HALF_SPAN, -JFG_DUCKSHOOT_PROJ_HALF_SPAN, &proj_tr_x, &proj_tr_y, 0) != 0)) {
        Vec3f far_bl = {0.0f, 0.0f, JFG_DUCKSHOOT_RAY_FAR_Z};
        Vec3f far_tr = {0.0f, 0.0f, JFG_DUCKSHOOT_RAY_FAR_Z};
        Vec3f ray_start;
        Vec3f ray_end;
        Vec3f aim_pos;
        Vec3s inv_cam_rot;
        JfgDuckShootTrackHit track_hit = {0};
        f32 obj_hit_dist = 0.0f;
        s32 track_hit_flag;
        s32 obj_hit_count;
        f32 span_x;
        f32 span_y;

        camReversePoint(proj_bl_x, proj_bl_y, &far_bl.x, &far_bl.y, &far_bl.z, 0);
        camReversePoint(proj_tr_x, proj_tr_y, &far_tr.x, &far_tr.y, &far_tr.z, 0);

        span_x = proj_tr_x - proj_bl_x;
        span_y = proj_bl_y - proj_tr_y;

        ray_start.x = -JFG_DUCKSHOOT_PROJ_HALF_SPAN + ((pstate->cursor_x - proj_bl_x) * ((JFG_DUCKSHOOT_PROJ_HALF_SPAN - (-JFG_DUCKSHOOT_PROJ_HALF_SPAN)) / span_x));
        ray_start.y = JFG_DUCKSHOOT_PROJ_HALF_SPAN + ((pstate->cursor_y - proj_bl_y) * ((JFG_DUCKSHOOT_PROJ_HALF_SPAN - (-JFG_DUCKSHOOT_PROJ_HALF_SPAN)) / span_y));
        ray_start.z = -JFG_DUCKSHOOT_PROJ_HALF_SPAN;

        ray_end.x = far_bl.x + ((pstate->cursor_x - proj_bl_x) * ((far_tr.x - far_bl.x) / span_x));
        ray_end.y = far_bl.y + ((pstate->cursor_y - proj_bl_y) * ((far_bl.y - far_tr.y) / span_y));
        ray_end.z = far_bl.z;

        inv_cam_rot.x = (s16)(JFG_DUCKSHOOT_CAM_FLIP_ROT_X - cam->rot_x);
        inv_cam_rot.y = (s16)(-cam->rot_y);
        inv_cam_rot.z = (s16)(-cam->rot_z);

        jfgDuckShootRotatePoint(&inv_cam_rot, &ray_start);
        ray_start.x += cam->pos.x;
        ray_start.y += cam->pos.y;
        ray_start.z += cam->pos.z;

        jfgDuckShootRotatePoint(&inv_cam_rot, &ray_end);
        ray_end.x += cam->pos.x;
        ray_end.y += cam->pos.y;
        ray_end.z += cam->pos.z;

        track_hit_flag = trackNearestIntersection(0, &ray_start, &ray_end, &track_hit, 0, 0);
        obj_hit_count = duckshootinit_step_2(target_obj_raw, &ray_start.x, &ray_end.x, &obj_hit_dist);

        aim_pos = ray_end;
        if ((track_hit_flag | obj_hit_count) != 0) {
            f32 seg_dx = ray_start.x - ray_end.x;
            f32 seg_dy = ray_start.y - ray_end.y;
            f32 seg_dz = ray_start.z - ray_end.z;
            f32 frac = 1.0f - (track_hit.hit_dist / sqrtf((seg_dx * seg_dx) + (seg_dy * seg_dy) + (seg_dz * seg_dz)));

            obj_hit_dist = frac;
            aim_pos.x += seg_dx * frac;
            aim_pos.y += seg_dy * frac;
            aim_pos.z += seg_dz * frac;
        }

        if (((buttons_pressed & JFG_DUCKSHOOT_FIRE_BUTTON_MASK) != 0) && (pstate->ammo != 0)) {
            f32 dx = target_obj->pos.x - aim_pos.x;
            f32 dy = aim_pos.y - target_obj->pos.y;
            f32 dz = target_obj->pos.z - aim_pos.z;
            JfgDuckShootShotSetup setup = {0};
            JfgDuckShootObj *shot_obj;

            setup.type_id = JFG_DUCKSHOOT_SHOT_OBJ_TYPE;
            setup.pos_x = (s16)(s32)target_obj->pos.x;
            setup.pos_y = (s16)(s32)target_obj->pos.y;
            setup.pos_z = (s16)(s32)target_obj->pos.z;
            setup.rot_y = (s16)Arctanf(dx, dz);
            setup.rot_x = (s16)Arctanf(dy, sqrtf((dx * dx) + (dz * dz)));
            setup.param_0A = JFG_DUCKSHOOT_SHOT_PARAM_0A;
            setup.param_0B = JFG_DUCKSHOOT_SHOT_PARAM_0B;
            setup.param_10 = 0;
            setup.param_11 = 0;
            setup.player_id = pstate->player_id;
            setup.speed = JFG_DUCKSHOOT_SHOT_SPEED;
            setup.owner = target_obj_raw;
            setup.data_1 = &gMod069_duckshootinit_data_1;
            setup.data_2 = &gMod069_duckshootinit_data_2;

            shot_obj = jfgDuckShootSetupShot(&setup);
            if (shot_obj != NULL) {
                shot_obj->owner_obj_3C = 0;
            }

            pstate->shots_fired++;
            if (pstate->ammo > 0) {
                pstate->ammo--;
            }
            amSndPlay(JFG_DUCKSHOOT_SHOT_SFX_ID, NULL);
        }
    }
}

s32 duckshootinit_step_2(OpaquePtr target_obj_raw, f32 *ray_start_xyz, f32 *ray_end_xyz, f32 *out_hit_dist) {
    JfgDuckShootObj *ignore_obj = target_obj_raw;
    JfgDuckShootRayQuery query = {0};
    BytePtr candidates[JFG_DUCKSHOOT_MAX_HIT_CANDIDATES];
    JfgDuckShootHitResult *hits = NULL;
    BytePtr *obj_list;
    s32 list_start = 0;
    s32 list_end = 0;
    s32 cand_count = 0;
    s32 hit_count = 0;
    s32 i;

    query.ray_start.x = ray_start_xyz[0];
    query.ray_start.y = ray_start_xyz[1];
    query.ray_start.z = ray_start_xyz[2];
    query.ray_end.x = ray_end_xyz[0];
    query.ray_end.y = ray_end_xyz[1];
    query.ray_end.z = ray_end_xyz[2];
    query.radius_xz = 1.0f;
    query.radius_y = 1.0f;

    obj_list = objGetObjList(&list_start, &list_end);
    for (i = list_start; i < list_end; i++) {
        OpaquePtr cand_raw = obj_list[i];
        JfgDuckShootObj *cand = cand_raw;

        if ((cand->hitbox != NULL) && ((cand->def->flags_14 & JFG_DUCKSHOOT_HIT_FLAG_TARGETABLE) != 0U)) {
            u8 kind = cand->hitbox->kind;

            if (((kind == JFG_DUCKSHOOT_HITBOX_KIND_A) || (kind == JFG_DUCKSHOOT_HITBOX_KIND_B)) &&
                (cand_count < JFG_DUCKSHOOT_MAX_HIT_CANDIDATES)) {
                candidates[cand_count++] = obj_list[i];
            }
        }
    }

    if (cand_count > 0) {
        hit_count = jfgDuckShootHitVectorCheck(&query, cand_count, candidates, &hits, ignore_obj);
    }

    if (hit_count > 0) {
        f32 dx = query.ray_start.x - hits->hit_pos.x;
        f32 dx_sq = dx * dx;

        *out_hit_dist = sqrtf((2.0f * dx_sq) + dx_sq);
    }

    return hit_count;
}

void duckshootinit_step_3(BytePtr *dl_cursor, BytePtr *vtx_cursor, s32 player_idx, s32 cursor_x, s32 cursor_y) {
    const JfgDuckShootLine *lines;
    const JfgDuckShootVtxOffset *vtx_offsets;
    const u32 *crosshair_colors;
    OpaquePtr vtx_raw;
    JfgDuckShootVtx *vtx;
    u32 vtx_seg0;
    s32 base_x;
    s32 base_y;
    s32 i;

    if ((player_idx < 0) || (player_idx >= JFG_DUCKSHOOT_MAX_PLAYERS)) {
        return;
    }

    lines = jfgDuckShootLines();
    for (i = 0; i < JFG_DUCKSHOOT_LINE_COUNT; i++) {
        fxDrawLineInWindow(
            (s16)(lines[i].x0 + cursor_x),
            (s16)(lines[i].y0 + cursor_y),
            (s16)(lines[i].x1 + cursor_x),
            (s16)(lines[i].y1 + cursor_y),
            (u8)lines[i].intensity,
            0
        );
    }

    vtx_raw = *vtx_cursor;
    vtx = vtx_raw;
    vtx_offsets = jfgDuckShootVtxOffsets();
    base_x = cursor_x - JFG_DUCKSHOOT_SCREEN_HALF_W;
    base_y = JFG_DUCKSHOOT_SCREEN_HALF_H - cursor_y;

    for (i = 0; i < JFG_DUCKSHOOT_VTX_COUNT; i++) {
        vtx[i].x = (s16)(vtx_offsets[i].dx + base_x);
        vtx[i].y = (s16)(vtx_offsets[i].dy + base_y);
        vtx[i].z = 1;
        vtx[i].r = 0xFFU;
        vtx[i].g = 0xFFU;
        vtx[i].b = 0xFFU;
        vtx[i].a = 0xFFU;
    }

    texDPTextureX(dl_cursor, NULL, JFG_DUCKSHOOT_TEX_MODE, 0);

    crosshair_colors = jfgDuckShootCrosshairColors();
    jfgDuckShootEmitGfx(dl_cursor, JFG_DUCKSHOOT_DL_SETPRIMCOLOR, crosshair_colors[player_idx]);

    vtx_seg0 = jfgDuckShootToSeg0(*vtx_cursor);
    jfgDuckShootEmitGfx(
        dl_cursor,
        ((((vtx_seg0 & 6U) | 0x60U) & 0xFFU) << 16) | JFG_DUCKSHOOT_DL_VTX_BASE,
        vtx_seg0
    );

    jfgDuckShootEmitGfx(dl_cursor, JFG_DUCKSHOOT_DL_TRIS, jfgDuckShootRawAddrU32(&gMod069_duckshootinit_data_8));
    jfgDuckShootEmitGfx(dl_cursor, JFG_DUCKSHOOT_DL_RDPPIPESYNC, 0U);
    jfgDuckShootEmitGfx(dl_cursor, JFG_DUCKSHOOT_DL_SETPRIMCOLOR, JFG_DUCKSHOOT_COLOR_WHITE);

    vtx_raw = &vtx[JFG_DUCKSHOOT_VTX_COUNT];
    *vtx_cursor = vtx_raw;
}

void duckshootDrawTargets(BytePtr *dl_cursor, BytePtr *vtx_cursor, s32 player_count) {
    JfgDuckShootObj **target_objs = jfgDuckShootTargetObjs();
    const JfgDuckShootColor *player_colors = jfgDuckShootPlayerColors();
    const u32 *player_color_words = jfgDuckShootPlayerColorWords();
    const JfgDuckShootHudSlot *hud_slots;
    char text_buf[32];
    s32 i;

    /* TODO: binary passes (dl_cursor, mtx_cursor) in $a0/$a1; game_api.h omits mtx_cursor on duckshootDrawTargets. */
    camStandardOrtho(dl_cursor, NULL);

    for (i = 0; i < player_count; i++) {
        JfgDuckShootPlayerState *pstate = target_objs[i]->state;

        duckshootinit_step_3(dl_cursor, vtx_cursor, i, (s32)pstate->cursor_x, (s32)pstate->cursor_y);
    }

    if (multiFinished != 0U) {
        s32 screen_w = 0;
        s32 screen_h = 0;
        u32 fade_inv;
        u32 fade_rgb;
        const char *banner_text;
        s32 banner_y;
        s32 winner_idx = gMod069_duckshootinit_bss_2;
        s32 banner_alpha = gMod069_duckshootinit_bss_3;

        fontUseFont(JFG_DUCKSHOOT_FONT_BANNER);
        fontBackground(0, 0, 0, 0);
        viGetCurrentSize(&screen_w, &screen_h);

        fade_inv = (u32)(0xFF - (gameoverFade & 0xFFFF));
        fade_rgb = fade_inv << 8;
        jfgDuckShootScreenEffect(dl_cursor, screen_w, screen_h, (fade_rgb << 8) | fade_rgb | 0xFF000000U);

        if ((winner_idx >= 0) && (winner_idx < JFG_DUCKSHOOT_MAX_PLAYERS)) {
            banner_text = jfgDuckShootFrontText(JFG_DUCKSHOOT_TEXT_IDX_WIN);
            banner_y = JFG_DUCKSHOOT_BANNER_WIN_Y;

            rcpTileWriteX(
                dl_cursor,
                jfgDuckShootWinnerTexSlot(),
                JFG_DUCKSHOOT_TROPHY_X + 1.0f,
                JFG_DUCKSHOOT_TROPHY_Y + 1.0f,
                JFG_DUCKSHOOT_TROPHY_SCALE,
                JFG_DUCKSHOOT_TROPHY_SCALE,
                banner_alpha,
                1
            );
            rcpTileWriteX(
                dl_cursor,
                jfgDuckShootWinnerTexSlot(),
                JFG_DUCKSHOOT_TROPHY_X,
                JFG_DUCKSHOOT_TROPHY_Y,
                JFG_DUCKSHOOT_TROPHY_SCALE,
                JFG_DUCKSHOOT_TROPHY_SCALE,
                (s32)((player_color_words[winner_idx] & ~0xFFU) | (u32)banner_alpha),
                1
            );
        } else {
            banner_text = jfgDuckShootFrontText(JFG_DUCKSHOOT_TEXT_IDX_DRAW);
            banner_y = JFG_DUCKSHOOT_BANNER_DRAW_Y;
        }

        fontColour(0, 0, 0, (s8)0xFF, banner_alpha);
        jfgDuckShootPrintXY(dl_cursor, JFG_DUCKSHOOT_BANNER_SHADOW_X, banner_y + 1, banner_text, JFG_DUCKSHOOT_BANNER_ALIGN);
        fontColour((s8)0xFF, (s8)0xFF, 0, (s8)0xFF, banner_alpha);
        jfgDuckShootPrintXY(dl_cursor, JFG_DUCKSHOOT_BANNER_FG_X, banner_y - 1, banner_text, JFG_DUCKSHOOT_BANNER_ALIGN);
    }

    fontUseFont(JFG_DUCKSHOOT_FONT_HUD);
    fontBackground(0, 0, 0, 0);
    jfgDuckShootDrawRect(
        dl_cursor,
        0,
        JFG_DUCKSHOOT_HUD_BAR_TOP,
        JFG_DUCKSHOOT_SCREEN_W,
        JFG_DUCKSHOOT_SCREEN_H,
        JFG_DUCKSHOOT_HUD_BAR_ALPHA
    );

    hud_slots = jfgDuckShootHudLayout(player_count);
    for (i = 0; i < player_count; i++) {
        JfgDuckShootPlayerState *pstate = target_objs[i]->state;
        const JfgDuckShootHudSlot *slot = &hud_slots[i];

        fontColour(
            (s8)player_colors[i].r,
            (s8)player_colors[i].g,
            (s8)player_colors[i].b,
            (s8)0xFF,
            JFG_DUCKSHOOT_HUD_ALPHA
        );

        jfgDuckShootPrintXY(dl_cursor, slot->shots_x, slot->shots_y, jfgDuckShootLabelShots(), 1);
        sprintf(text_buf, jfgDuckShootFmtShots(), (u32)pstate->shots_fired);
        jfgDuckShootPrintXY(dl_cursor, slot->shots_x, slot->shots_y, text_buf, 0);

        jfgDuckShootPrintXY(dl_cursor, slot->hits_x, slot->hits_y, jfgDuckShootLabelHits(), 1);
        sprintf(text_buf, jfgDuckShootFmtHits(), (u32)pstate->hits);
        jfgDuckShootPrintXY(dl_cursor, slot->hits_x, slot->hits_y, text_buf, 0);

        jfgDuckShootPrintXY(dl_cursor, slot->misses_x, slot->misses_y, jfgDuckShootLabelMisses(), 1);
        sprintf(text_buf, jfgDuckShootFmtMisses(), (u32)pstate->misses);
        jfgDuckShootPrintXY(dl_cursor, slot->misses_x, slot->misses_y, text_buf, 0);

        if (pstate->ammo >= 0) {
            jfgDuckShootPrintXY(
                dl_cursor,
                slot->misses_x,
                slot->misses_y + JFG_DUCKSHOOT_AMMO_Y_OFFSET,
                jfgDuckShootLabelAmmo(),
                1
            );
            sprintf(text_buf, jfgDuckShootFmtAmmo(), (s32)pstate->ammo);
            jfgDuckShootPrintXY(
                dl_cursor,
                slot->misses_x,
                slot->misses_y + JFG_DUCKSHOOT_AMMO_Y_OFFSET,
                text_buf,
                0
            );
        }
    }
}

void arcadecameraInit(OpaquePtr arcade_obj_raw) {
    JfgArcadeObj *arcade_obj = arcade_obj_raw;
    JfgArcadeObjState *state = arcade_obj->state;
    JfgArcadeCamObj *cam = jfgArcadeGetCamObj();
    JfgArcadeCamGlobals *cam_cfg = jfgArcadeCamGlobals();
    f32 dx;
    f32 dy;
    f32 dz;

    cam_cfg->pivot_pos = arcade_obj->pos;
    cam_cfg->look_at_pos = state->look_at_pos;

    dx = cam->pos.x - cam_cfg->pivot_pos.x;
    dy = cam->pos.y - cam_cfg->pivot_pos.y;
    dz = cam->pos.z - cam_cfg->pivot_pos.z;

    cam_cfg->orbit_dist = sqrtf((dx * dx) + (dz * dz));
    cam_cfg->orbit_height = dy;
    cam_cfg->orbit_yaw = (s16)(JFG_ARCADE_YAW_HALF_TURN - Arctanf(dx, dz));

    cam_cfg->target_dist = state->target_dist;
    cam_cfg->target_height = state->target_height;
    cam_cfg->target_yaw = (s16)state->target_yaw;
}
