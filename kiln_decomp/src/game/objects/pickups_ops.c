/* Jet Force Gemini objects module (pickups_ops): ambient waterfall audio, track draw pipeline, and underwater ripple overlay. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b09.h"

void objects_helper_27(void) {
    f32 best_dist_sq = gEngineDataVar_595;
    JfgAmbientSfxObj *closest_obj = NULL;
    OpaquePtr cam_list_raw = camGetListPtr();
    const JfgTrackCam *cams = cam_list_raw;
    s32 cam_count = (s32)mainGetNumberOfCameras();
    s32 start_idx = 0;
    s32 end_idx = 0;
    BytePtr *obj_list = objGetObjList(&start_idx, &end_idx);
    s32 obj_idx;

    for (obj_idx = start_idx; obj_idx < end_idx; obj_idx++) {
        OpaquePtr obj_raw = obj_list[obj_idx];
        JfgAmbientSfxObj *obj = obj_raw;

        if ((obj->obj_type == JFG_OBJ_TYPE_AMBIENT_SFX) && (obj->state->active_flag != 0U)) {
            s32 cam_idx;

            for (cam_idx = 0; cam_idx < cam_count; cam_idx++) {
                f32 dx = obj->pos.x - cams[cam_idx].pos.x;
                f32 dy = obj->pos.y - cams[cam_idx].pos.y;
                f32 dz = obj->pos.z - cams[cam_idx].pos.z;
                f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

                if ((dist_sq < best_dist_sq) || (closest_obj == NULL)) {
                    closest_obj = obj;
                    best_dist_sq = dist_sq;
                }
            }
        }
    }

    if (closest_obj != NULL) {
        if (gEngineDataVar_40 == 0) {
            jfgPlaySfxXYZ(JFG_SFX_WATERFALL_LOOP, &closest_obj->pos, 1U, &gEngineDataVar_40);
        } else {
            jfgSetSfxXYZ(gEngineDataVar_40, &closest_obj->pos);
        }
    } else if (gEngineDataVar_40 != 0) {
        amSndStopXYZ(gEngineDataVar_40);
    }
}

void trackUpdateFX(BytePtr *gdl_ptr) {
    if (runlinkIsModuleLoaded(JFG_RUNLINK_MOD_FX_1) != 0) {
        TrapDanglingJump(gdl_ptr, NULL, 0.0f);
    }
    if (runlinkIsModuleLoaded(JFG_RUNLINK_MOD_FX_8) != 0) {
        TrapDanglingJump(gdl_ptr, NULL, 0.0f);
    }
    if (runlinkIsModuleLoaded(JFG_RUNLINK_MOD_FX_A) != 0) {
        TrapDanglingJump(gdl_ptr, NULL, 0.0f);
    }
}

void trackDraw(BytePtr *gdl_ptr, s32 *mtx_ptr, s32 *vtx_ptr, s32 *pol_ptr, s32 tick_delta) {
    s32 cam_count = (s32)mainGetNumberOfCameras();
    JfgLevelState *lvl;
    Wave4bObjectsJfgTrackData *trk;
    JfgTrackTexHeader *water_tex;
    s32 step;
    s32 cam_idx;

    if (TrapDanglingJump(NULL, NULL, 0.0f) == 0) {
        return;
    }

    gEngineStateVar_109 = jfgGdlWordFromBytes(*gdl_ptr);
    gEngineStateVar_110 = (u32)*mtx_ptr;
    gEngineStateVar_111 = (u32)*vtx_ptr;
    gEngineStateVar_112 = (u32)*pol_ptr;

    jfgDiRcpTrace(gEngineStateVar_109, &gEngineDataVar_596, 0x1F8);
    camSetNo(0);
    gEngineStateVar_118 = 1;
    gEngineStateVar_116 = 0;

    step = (mainGetPauseMode() != 0) ? 0 : tick_delta;

    water_tex = watereffecttexture;
    if (water_tex != NULL) {
        s32 frame = watereffectframe + ((s32)water_tex->frame_step * step);
        s32 limit = (s32)water_tex->frame_count;

        while (frame >= limit) {
            frame -= limit;
        }
        watereffectframe = frame;
    }

    shadowGenerate(1, tick_delta);
    levelUpdateColourCycling(step);

    lvl = jfgLevelState();
    if (lvl->mix_cycle != -1) {
        updateMixCycle(jfgS32ToOpaque(lvl->mix_cycle), step);
    }

    gEngineDataVar_63 = (lvl->level_type == JFG_LEVEL_TYPE_2) ? 0 : 1;
    if ((lvl->level_type == JFG_LEVEL_TYPE_1) ||
        (lvl->level_type == JFG_LEVEL_TYPE_2) ||
        (lvl->glob_flag_trigger != 0)) {
        globflags = 1;
    }

    if (lvl->sky_mode == -1) {
        JfgTrackTexHeader *sky_tex = lvl->sky_tex;

        lvl->sky_offset_u = (s16)((lvl->sky_offset_u + (lvl->sky_scroll_u * step)) & (((s32)sky_tex->width << 9) - 1));
        lvl->sky_offset_v = (s16)((lvl->sky_offset_v + (lvl->sky_scroll_v * step)) & (((s32)sky_tex->height << 9) - 1));
        texAnimateTexture(sky_tex, &skyflags, &skyframe, step);
    }

    texDPInit(jfgGdlCursor());
    jfgEmitGfxCmd(JFG_GFX_CMD_MOVEWORD_02, 0U);
    jfgEmitGfxCmd(JFG_GFX_CMD_CLEARGEOMETRYMODE, JFG_GFX_GEOM_ZBUFFER);
    jfgEmitGfxCmd(JFG_GFX_CMD_SETFILLCOLOR, JFG_GFX_TRACK_FILL_COLOR);
    jfgEmitGfxCmd(JFG_GFX_CMD_SETPRIMCOLOR, JFG_GFX_COLOR_WHITE);
    jfgEmitGfxCmd(JFG_GFX_CMD_SETENVCOLOR, JFG_GFX_COLOR_YELLOW_ENV);

    rainSetFog();
    player_helper_5(cam_count, step);

    trk = jfgTrackHeader();
    if (trk->tex_anim_count > 0) {
        objects_helper_29(step);
    }
    if (beamScrollFlag != 0U) {
        jfgTrapBeamScroll(step);
    }

    fxUpdateLevelEffects(step);
    if ((gameInWindow != 0U) && (cam_count == 1)) {
        camEnableUserView(0, 1);
        camUserViewTick();
    }

    for (cam_idx = 0; cam_idx < cam_count; cam_idx++) {
        gEngineStateVar_114 = cam_idx;
        player_helper_6();
        jfgEmitGfxCmd(JFG_GFX_CMD_RDP_PIPESYNC, 0U);
        camSetNo(cam_idx);
        camSetView(jfgGdlCursor(), jfgMtxCursor());
        objects_helper_40();
        objClearFlashes(1U);
        fxSetClipWindow(cam_idx);

        if (cam_count < 2) {
            if (lvl->sky_mode == -1) {
                objects_helper_30();
            } else {
                objects_helper_32(tick_delta);
            }
        } else {
            objects_helper_31();
        }

        jfgDiRcpTrace(gEngineStateVar_109, &gEngineDataVar_597, 0x27D);
        jfgEmitGfxCmd(JFG_GFX_CMD_RDP_PIPESYNC, 0U);
        objects_helper_33(cam_count, tick_delta);
        setWeatherLimits((s16)JFG_WEATHER_LIMIT_MIN, (s16)JFG_WEATHER_LIMIT_MAX);

        if ((lvl->weather_count > 0) && (cam_count < 2)) {
            doWeather(jfgGdlS32Ptr(), jfgMtxS32Ptr(), jfgVtxS32Ptr(), jfgPolS32Ptr(), step);
        }

        if (cam_count < 2) {
            camlightUpdateAll();
            camlightVisibilityCheck();
            camlightDraw(jfgGdlCursor(), jfgMtxS32Ptr(), jfgVtxS32Ptr());
            objects_helper_28(step);
            fxDrawNightVision(jfgGdlCursor());
        }
    }
    gEngineStateVar_114 = cam_count;

    if (numanimlockons > 0) {
        TrapDanglingJump(jfgGdlCursor(), NULL, 0.0f);
    }
    TrapDanglingJump(jfgGdlCursor(), NULL, 0.0f);
    if (fadeA != 0) {
        TrapDanglingJump(jfgGdlCursor(), NULL, 0.0f);
    }

    camDisableUserView(0, 1);
    camResetView(jfgGdlCursor());
    jfgEmitGfxCmd(JFG_GFX_CMD_RDP_PIPESYNC, 0U);
    jfgEmitGfxCmd(JFG_GFX_CMD_MOVEWORD_02, 0U);
    shadowChangeBuffer();

    *gdl_ptr = jfgGdlBytesFromWord(gEngineStateVar_109);
    *mtx_ptr = (s32)gEngineStateVar_110;
    *vtx_ptr = (s32)gEngineStateVar_111;
    *pol_ptr = (s32)gEngineStateVar_112;
}

void objects_helper_28(s32 tick_delta) {
    OpaquePtr cam_raw = camGetPtr();
    const JfgTrackCam *cam = cam_raw;
    f32 water_y = 0.0f;
    f32 probe_x;
    f32 probe_z;

    if (camGetWaterLine(camGetNo()) == 0U) {
        return;
    }

    probe_x = cam->pos.x - (Sinf((u32)((s32)cam->rot_x + JFG_CAM_HALF_ROT)) * JFG_WATER_PROBE_DIST);
    probe_z = cam->pos.z - (Cosf((s32)cam->rot_x + JFG_CAM_HALF_ROT) * JFG_WATER_PROBE_DIST);

    if ((trackPolyHeight(probe_x, probe_z, &water_y, JFG_WATER_POLY_FLAG) & JFG_WATER_POLY_FLAG) == 0) {
        return;
    }

    if ((cam->pos.y - JFG_WATER_SUBMERGE_MARGIN) < water_y) {
        s32 screen_w = 0;
        s32 screen_h = 0;
        f32 sin_pitch;
        f32 cos_pitch;
        f32 water_depth;

        viGetCurrentSize(&screen_w, &screen_h);
        sin_pitch = Sinf((u32)(s32)cam->rot_y);
        cos_pitch = Cosf((s32)cam->rot_y);
        water_depth = water_y - cam->pos.y;

        if (water_depth >= JFG_WATER_PROBE_DIST) {
            fxSPDPRipple(jfgGdlCursor(), 0, 0, screen_w, screen_h, tick_delta);
            gEngineStateVar_462 = 0;
        } else {
            f32 proj_z = (water_depth * sin_pitch) - (JFG_WATER_PROBE_DIST * cos_pitch);
            f32 proj_y = (water_depth * cos_pitch) + (JFG_WATER_PROBE_DIST * sin_pitch);
            f32 screen_x = 0.0f;
            f32 screen_y = 0.0f;

            if (proj_z > 0.0f) {
                proj_z = -proj_z;
            }
            if (camProjectPoint(0.0f, proj_y, proj_z, &screen_x, &screen_y, 0U) != 0) {
                s32 ripple_y = (s32)screen_y;

                if (ripple_y < screen_h) {
                    if (ripple_y < 0) {
                        ripple_y = 0;
                    }
                    fxSPDPRipple(jfgGdlCursor(), 0, ripple_y, screen_w, screen_h, tick_delta);
                    gEngineStateVar_462 = ripple_y;
                }
            }
        }
    }
}
