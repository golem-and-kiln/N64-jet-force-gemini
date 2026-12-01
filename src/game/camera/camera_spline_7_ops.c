/* Level transition handler, debug telemetry overlay, interrupt control, and spline/RPY math. */

#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b04.h"

static void camPackSavedLevel(JfgCamSaveCharSlot *char_slot, s16 level_id, s16 entrance_id) {
    char_slot->level_packed_74 = (u16)(((u16)level_id << 5) | (char_slot->level_packed_74 & 0x1FU));
    char_slot->level_packed_74 = (u16)((char_slot->level_packed_74 & 0xFFE0U) | ((u16)entrance_id & 0x1FU));
}

void camera_helper_14(s32 delta_frames) {
    JfgCamSaveGame *save = camGetSaveGame();
    JfgCamSaveCharSlot *char_slot;
    s16 alt_level = 0;
    s16 alt_unused_a = 0;
    s16 alt_entrance = 0;
    s16 alt_unused_b = 0;
    s32 level_type;
    s32 screen_mode;
    s32 update_region = 0;
    u8 cur_seq;

    mainPreNMI();
    if (gEngineDataVar_224 != 0) {
        if (((joyGetPressed(0) & 0x8000U) == 0U) && ((joyGetPressed(0) & 0x1000U) == 0U)) {
            return;
        }
        gEngineDataVar_224 = 0;
        if (fxFadeOn() == 0) {
            OpaquePtr clear_color = &gEngineDataVar_237;
            gEngineDataVar_225 = 1U;
            setupClearScreen(clear_color);
        }
        amTuneSetFade(gEngineDataVar_786, 0);
        gEngineDataVar_222 = 0x1E;
    }

    gEngineDataVar_228 = 0;
    char_slot = &save->chars[(u32)gEngineDataVar_209 & 3U];
    if (gEngineDataVar_222 == 0) {
        return;
    }

    gEngineDataVar_222 = (s8)((s32)gEngineDataVar_222 - delta_frames);
    if (gEngineDataVar_222 > 0) {
        return;
    }

    if ((gEngineDataVar_335 != 0U) && (mainGetGameFlag(3) == 0)) {
        mainSetGameFlag(3, 1);
    }

    level_type = (s32)levelNGetType((s32)gEngineDataVar_205);
    if ((level_type == 1) || (level_type == 2)) {
        mainSetLevelWorld((s32)gEngineDataVar_209, -1, levelGetWorld((s32)gEngineDataVar_205));
    } else {
        mainSetLevelWorld((s32)gEngineDataVar_209, (s8)gEngineDataVar_205, levelGetWorld((s32)gEngineDataVar_205));
    }

    if (camera_helper_13(gEngineDataVar_205, &alt_level, &alt_unused_a, &alt_entrance, &alt_unused_b) != 0) {
        camPackSavedLevel(char_slot, alt_level, alt_entrance);
    } else {
        switch ((s32)gEngineDataVar_211) {
        case JFG_SW_255:
            break;
        case JFG_SW_0:
            if ((level_type != 2) && (level_type != 1)) {
                camPackSavedLevel(char_slot, gEngineDataVar_205, gEngineDataVar_207);
            }
            break;
        default:
            if (racingInGame == 0U) {
                if (gEngineDataVar_211 != gEngineStateVar_265) {
                    camPackSavedLevel(char_slot, gEngineDataVar_205, gEngineDataVar_207);
                } else if ((gEngineDataVar_201 & 3) != (gEngineDataVar_209 & 3)) {
                    camPackSavedLevel(char_slot, gEngineDataVar_205, gEngineDataVar_207);
                    gEngineDataVar_219 = 1;
                }
            }
            break;
        }
    }

    if (mainGetGameFlag(0x62) != 0) {
        save->chars[0].level_packed_74 = (u16)((save->chars[0].level_packed_74 & 0x1FU) | 0x2600U);
        save->chars[0].status_71 = 2;
        save->chars[0].level_packed_74 = (u16)((save->chars[0].level_packed_74 & 0xFFE0U) | 6U);

        save->chars[1].level_packed_74 = (u16)((save->chars[1].level_packed_74 & 0x1FU) | 0x2600U);
        save->chars[1].status_71 = 2;
        save->chars[1].level_packed_74 = (u16)((save->chars[1].level_packed_74 & 0xFFE0U) | 8U);

        save->chars[2].level_packed_74 = (u16)((save->chars[2].level_packed_74 & 0x1FU) | 0x2600U);
        save->chars[2].level_packed_74 = (u16)((save->chars[2].level_packed_74 & 0xFFE0U) | 7U);
        save->chars[2].status_71 = 2;

        mainSetGameFlag(0x62, 0);
    }

    if (mainGetGameFlag(0x60) != 0) {
        save->chars[1].level_packed_74 = (u16)((save->chars[1].level_packed_74 & 0x1FU) | 0x10E0U);
        save->chars[1].status_71 = 5;
        mainSetGameFlag(0x60, 0);
    }

    if (mainGetGameFlag(0x61) != 0) {
        save->chars[0].level_packed_74 = (u16)((save->chars[0].level_packed_74 & 0x1FU) | 0x2660U);
        save->chars[0].status_71 = 2;
        mainSetGameFlag(0x61, 0);
    }

    if (mainGetGameFlag(0x5F) != 0) {
        u16 combined_mask = (u16)(save->chars[0].unlock_mask_64 | save->chars[1].unlock_mask_64 | save->chars[2].unlock_mask_64);

        save->chars[0].unlock_mask_64 = (u16)(combined_mask & 0xFFFDU);
        save->chars[1].unlock_mask_64 = combined_mask;
        save->chars[2].unlock_mask_64 = (u16)(combined_mask & 0xFFFDU);
    }

    if (viDisplayingScreen0() == 0) {
        gEngineDataVar_222 = 1;
        return;
    }

    gEngineDataVar_272 = 1;
    mmFlushFreeStack();
    mmSetDelay(0);
    mainPreNMI();
    frontFreeMode();
    mainPreNMI();

    if (runlinkIsModuleLoaded(0xA) != 0) {
        TrapDanglingJump(NULL, NULL, 0.0f);
    }
    if (runlinkIsModuleLoaded(8) != 0) {
        TrapDanglingJump(NULL, NULL, 0.0f);
    }
    if (runlinkIsModuleLoaded(7) != 0) {
        TrapDanglingJump(NULL, NULL, 0.0f);
    }
    if (robotMission != 0U) {
        TrapDanglingJump(NULL, NULL, 0.0f);
    }

    if (gEngineDataVar_223 != 0) {
        u32 *gfx_bases = camGetGfxBaseTable();
        JfgGfxCommand *cmd;

        mainPreNMI();
        if (racingInGame != 0U) {
            TrapDanglingJump(NULL, NULL, 0.0f);
        }
        levelFreeAll();
        if (runlinkIsModuleLoaded(0xB) != 0) {
            TrapDanglingJump(NULL, NULL, 0.0f);
        }
        mainPreNMI();
        partFreeLib();
        mainPreNMI();
        subtitlesFree();

        gfx = gfx_bases[frame];
        cmd = camGfxCurrentCmd();
        camGfxAdvance();
        cmd->word0 = JFG_GFX_FULLSYNC;
        cmd->word1 = 0U;

        cmd = camGfxCurrentCmd();
        camGfxAdvance();
        cmd->word0 = JFG_GFX_ENDDL;
        cmd->word1 = 0U;

        gEngineDataVar_223 = 0;
    }

    cur_seq = amTuneGetSeqNo();
    if (levelGetTune((s32)gEngineDataVar_205) != cur_seq) {
        amTuneStop();
    }

    if (((gEngineDataVar_201 & 3) != 3) && ((gEngineDataVar_209 & 3) == 3)) {
        racingCharacter = (s8)gEngineDataVar_201;
        save->chars[3].level_packed_04 = (u16)((save->chars[3].level_packed_04 & 0xFFE0U) | ((u16)gEngineDataVar_201 & 0x1FU));
    }

    if (multiPlayerGame == 0U) {
        if (gEngineDataVar_205 == 0x10C) {
            raceGameIDNumber = 0;
            TrapDanglingJump(NULL, NULL, 0.0f);
        } else if (gEngineDataVar_205 == 0x102) {
            racingReturnLevel = gEngineDataVar_200;
            raceGameIDNumber = 1;
            TrapDanglingJump(camIntToOpaque(1), NULL, 0.0f);
        } else if (gEngineDataVar_205 == 0x18D) {
            racingReturnLevel = gEngineDataVar_200;
            raceGameIDNumber = 2;
            TrapDanglingJump(camIntToOpaque(1), NULL, 0.0f);
        } else if (gEngineDataVar_205 == 0x14F) {
            save->chars[1].unlock_mask_64 |= 2U;
        }
    }

    gEngineDataVar_200 = gEngineDataVar_205;
    gEngineDataVar_203 = gEngineDataVar_206;
    gEngineDataVar_202 = gEngineDataVar_207;
    gEngineDataVar_201 = gEngineDataVar_209;
    gEngineDataVar_204 = gEngineDataVar_210;

    if ((gEngineDataVar_200 == 0x7F) && (mainGetGameFlag(0x5F) != 0)) {
        gEngineDataVar_206 = 1;
        gEngineDataVar_203 = 1;
    }

    if (gEngineDataVar_211 != gEngineStateVar_265) {
        if ((racingInGame == 0U) || (gEngineDataVar_219 != 0)) {
            update_region = 1;
        }
    } else if (gEngineDataVar_219 != 0) {
        update_region = 1;
    }

    if (update_region != 0) {
        gEngineStateVar_265 = gEngineDataVar_211;
        save->region_word_514 = 0;
        if ((gEngineDataVar_211 != 0) && (gEngineDataVar_211 != 0xFF)) {
            mainResetRegion();
            gEngineDataVar_213 = gEngineDataVar_200;
            gEngineDataVar_214 = gEngineDataVar_203;
            gEngineDataVar_215 = gEngineDataVar_202;
            gEngineDataVar_216 = gEngineStateVar_265;
            gEngineDataVar_217 = 2;
            gEngineDataVar_218 = 1;
        }
    }

    gEngineDataVar_220 = (gEngineDataVar_218 != 0) ? 0xF0 : 0;
    gEngineDataVar_218 = 0;
    gEngineDataVar_219 = 0;

    if (gEngineDataVar_208 != 0) {
        numberOfCameras = (s8)gEngineDataVar_208;
    }
    gEngineDataVar_208 = 0;
    mainPreNMI();

    /* TODO: game_api.h omits s32 level_id arg (gEngineDataVar_200) on frontGetLevelScreenMode. */
    screen_mode = frontGetLevelScreenMode();
    viSetTrippleBuffer((s32)levelGetBlurEffect((s32)gEngineDataVar_200));

    if ((viGetVideoMode() != screen_mode) || (viChangeBuffers() != 0)) {
        viChangeMode(screen_mode);
    } else {
        s32 width = 0;
        s32 height = 0;
        u32 word_count;
        u32 idx;
        s32 fill_val = (s32)gEngineDataVar_225 - 1;

        viGetCurrentSize(&width, &height);
        word_count = ((u32)width * (u32)height) >> 1;
        for (idx = 0U; idx < word_count; idx++) {
            currentScreen[idx] = fill_val;
        }
    }

    gEngineDataVar_318 = 0;
    mainPreNMI();
    mmFlushFreeStack();
    mmSetDelay(0);
    mainPreNMI();

    TrapDanglingJump(camUintToOpaque(levelGetGfxIndex((s32)gEngineDataVar_200)), NULL, 0.0f);
    runlinkFreeCode(0x24);
    mainPreNMI();
    mmFlushFreeStack();
    mmSetDelay(0);
    camInit(1);

    if (runlinkIsModuleLoaded(0xB) != 0) {
        TrapDanglingJump(NULL, NULL, 0.0f);
    }

    mainPreNMI();
    subtitlesInit();
    mainPreNMI();

    /* TODO: runlink overlay call passes (0x64, 0x64, 0x64, 0xA, 0xA, 0xF, 0xA); game_api.h types (OpaquePtr, s32 *, f32). */
    TrapDanglingJump(camIntToOpaque(0x64), camIntToS32Ptr(0x64), 0.0f);
    mainPreNMI();
    runlinkFreeCode(0x1A);
    mainPreNMI();
    levelInit((s32)gEngineDataVar_200, (s32)gEngineDataVar_202, (s32)gEngineDataVar_201, (s32)gEngineDataVar_203);
    mainPreNMI();

    if (gEngineDataVar_225 != 0U) {
        OpaquePtr clear_color = &gEngineDataVar_235;
        setupClearScreen(clear_color);
    } else {
        OpaquePtr clear_color = &gEngineDataVar_236;
        setupClearScreen(clear_color);
    }

    osSetTime(0, 0, NULL);
    explosionFlushBlasts();
    mainPreNMI();
    frontSetMode((s32)gEngineDataVar_204);
    mmSetDelay(2);
    rumbleUpdate();
    load_save_flags = joyRead(load_save_flags, 2);

    gEngineDataVar_222 = 0;
    gEngineDataVar_223 = 1;
    gEngineStateVar_267 = 0;
    gEngineDataVar_228 = 1;

    dayfactor = (mainGetGameFlag(0x59) != 0) ? 0 : 0x100;

    if (gEngineDataVar_212 != 0U) {
        amWaitForMidiSync();
        gEngineDataVar_212 = 0U;
    }

    arcadeScreen = NULL;
    rumbleRumbles(1U);
    gEngineDataVar_272 = 0;
}

void camera_helper_15(void) {
    u8 text_buf[0x30];
    OpaquePtr level_name_raw = levelGetLevel();
    const u8 *level_name = level_name_raw;
    const JfgObject *player = camPlayerFromId(0);
    const s32 *mem_counters = camGetMemCounters();
    BytePtr *dl_cursor = camGfxCursorPtr();
    s32 idx;
    s16 y_pos;

    fontWindowSize(JFG_CAM_DEBUG_WIN_ID, 0xC8, 0xC0, 0x128, 0xE4);
    fontWindowColour(JFG_CAM_DEBUG_WIN_ID, 0, 0, 0, 0xA0);
    fontSetWindowNoise(0, 0, 0);
    camFontWindowDraw(dl_cursor, JFG_CAM_DEBUG_WIN_ID);
    fontSetWindowNoise(0, 0x50, 0);
    fontUseFont(3);
    fontColour(-1, -1, -1, -1, 0xFF);
    fontBackground(0, 0, 0, 0);

    if (level_name != NULL) {
        for (idx = 0; idx < 32; idx++) {
            u8 ch = level_name[idx];
            if ((ch >= 'a') && (ch <= 'z')) {
                ch = (u8)(ch - ('a' - 'A'));
            }
            text_buf[idx] = ch;
        }
        camFontPrintXY(dl_cursor, 0xD0, 0xC2, text_buf);
    }

    if (player != NULL) {
        Jfg_FormatBuffer(
            text_buf,
            &gEngineDataVar_782,
            (s32)player->pos.x,
            (s32)player->pos.y,
            (s32)player->pos.z
        );
        camFontPrintXY(dl_cursor, 0xD0, 0xC8, text_buf);
    }

    y_pos = 0xD0;
    for (idx = 0; idx < 3; idx++) {
        Jfg_FormatBuffer(text_buf, &gEngineDataVar_783, idx);
        camFontPrintXY(dl_cursor, 0xD0, y_pos, text_buf);
        Jfg_FormatBuffer(text_buf, &gEngineDataVar_784, mem_counters[idx] / 1024);
        camFontPrintXY(dl_cursor, 0xF0, y_pos, text_buf);
        y_pos = (s16)(y_pos + 6);
    }
}

void enableInterrupts(s32 status_mask) {
    (void)status_mask;
    if (gEngineDataVar_257 != 0) {
        /* TODO: restore COP0 Status register bits (Status |= status_mask) once HAL exposes COP0 status. */
    }
}

void setIntDisFlag(s8 flag) {
    gEngineDataVar_257 = flag;
}

void fastShortReflection(OpaquePtr vec_pair_raw, OpaquePtr normal_raw) {
    JfgShortReflectionPair *pair = vec_pair_raw;
    const Vec3s *normal = normal_raw;
    s32 ix = pair->incident.x;
    s32 iy = pair->incident.y;
    s32 iz = pair->incident.z;
    s32 nx = normal->x;
    s32 ny = normal->y;
    s32 nz = normal->z;
    s32 dot = ((ix * nx) + (iy * ny) + (iz * nz)) >> 12;

    pair->reflected.x = (s16)(((dot * nx) >> 13) - ix);
    pair->reflected.y = (s16)(((dot * ny) >> 13) - iy);
    /* Matches original binary instruction (subtracts incident.x instead of incident.z). */
    pair->reflected.z = (s16)(((dot * nz) >> 13) - ix);
}

void cameraHelper16BuildMtx(Mtx44 *out_mtx, const Vec3s *angles) {
    f32 sin_x = (f32)mathSinInterp((u32)(s32)angles->x) * JFG_Q16_INV_SCALE;
    f32 cos_x = (f32)mathCosInterp(angles->x) * JFG_Q16_INV_SCALE;
    f32 sin_y = (f32)mathSinInterp((u32)(s32)angles->y) * JFG_Q16_INV_SCALE;
    f32 cos_y = (f32)mathCosInterp(angles->y) * JFG_Q16_INV_SCALE;
    f32 sin_z = (f32)mathSinInterp((u32)(s32)angles->z) * JFG_Q16_INV_SCALE;
    f32 cos_z = (f32)mathCosInterp(angles->z) * JFG_Q16_INV_SCALE;

    (void)sin_x;
    (void)cos_x;
    (void)sin_y;
    (void)cos_y;
    (void)sin_z;
    (void)cos_z;

    out_mtx->m[0][3] = 0.0f;
    out_mtx->m[1][3] = 0.0f;
    out_mtx->m[2][3] = 0.0f;
    out_mtx->m[3][3] = 1.0f;
}

void camera_helper_16(s32 out_mtx_addr, s16 *angles) {
    /* TODO: game_api.h declares arg0 as s32 instead of OpaquePtr; use cameraHelper16BuildMtx once updated. */
    (void)out_mtx_addr;
    (void)angles;
}

s32 pointListRPYTransform(s32 count, const Vec3s *angles, const Vec3f *src_points, Vec3f *dst_points) {
    f32 sin_r;
    f32 cos_r;
    f32 sin_p;
    f32 cos_p;
    f32 sin_y;
    f32 cos_y;
    s32 i;

    if (count <= 0) {
        return 0;
    }

    sin_r = Sinf((u32)(s32)angles->x);
    cos_r = Cosf((s32)angles->x);
    sin_p = Sinf((u32)(s32)angles->y);
    cos_p = Cosf((s32)angles->y);
    sin_y = Sinf((u32)(s32)angles->z);
    cos_y = Cosf((s32)angles->z);

    for (i = 0; i < count; i++) {
        f32 x = src_points[i].x;
        f32 y = src_points[i].y;
        f32 z = src_points[i].z;
        f32 x1 = (x * cos_y) - (y * sin_y);
        f32 y1 = (y * cos_y) + (x * sin_y);
        f32 y2 = (y1 * cos_p) - (z * sin_p);
        f32 z2 = (z * cos_p) + (y1 * sin_p);

        dst_points[i].x = (x1 * cos_r) + (z2 * sin_r);
        dst_points[i].y = y2;
        dst_points[i].z = (z2 * cos_r) - (x1 * sin_r);
    }

    return 0;
}

s32 pointListRPY(s32 count, s16 *angles) {
    /* TODO: game_api.h omits (const Vec3f *src_points, Vec3f *dst_points) passed in $a2/$a3; use pointListRPYTransform once updated. */
    (void)count;
    (void)angles;
    return 0;
}

f32 splinePos(f32 p0, f32 p1, f32 p2, f32 p3, f32 t) {
    f32 t2 = t * t;
    f32 t3 = t * t2;
    f32 c3 = (gEngineDataVar_787 * p0) + (gMainExtData_4 * p1) + (gEngineDataVar_788 * p2) + (gMainExtData_5 * p3);
    f32 c2 = (gEngineDataVar_789 * p0) + (gMainExtData_6 * p1) + (gEngineDataVar_790 * p2) + (gMainExtData_7 * p3);
    f32 c1 = (gEngineDataVar_791 * p0) + (gMainExtData_8 * p2);

    return p1 + (c1 * t) + (c3 * t3) + (c2 * t2);
}

f32 Powerf(f32 base, s32 exponent) {
    f32 result = 1.0f;
    s32 i;

    if (exponent > 0) {
        for (i = 0; i < exponent; i++) {
            result *= base;
        }
    } else if (exponent < 0) {
        for (i = 0; i > exponent; i--) {
            result /= base;
        }
    }

    return result;
}

f32 Cosf(s32 angle) {
    return Sinf((u32)(angle + JFG_ANGLE_QUARTER));
}
