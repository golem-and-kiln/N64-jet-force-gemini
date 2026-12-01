/* Main loop orchestration, display list setup, window interpolation, boot init, and CIC6105 return-address patching. */

#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b03.h"

void RevealReturnAddresses(void) {
    OpaquePtr patch_tbl_raw = &gEngineDataVar_250;
    const u32 *patch_sites = patch_tbl_raw;
    s32 site_idx;

    for (site_idx = 0; site_idx < JFG_REVEAL_SITE_COUNT; site_idx++) {
        OpaquePtr insn_raw = jfgU32AsOpaque(patch_sites[-site_idx]);
        u32 *insn_ptr = insn_raw;
        s32 step;

        for (step = 0; step < JFG_REVEAL_SCAN_INSNS; step++) {
            u32 insn = insn_ptr[step];
            u32 opcode = insn >> 26;
            u32 imm16 = insn & 0xFFFFU;

            if ((opcode == JFG_MIPS_OP_ADDIU) && (imm16 == JFG_MIPS_MAGIC_IMM16)) {
                u32 rt = (insn >> 16) & 0x1FU;
                s32 *icache_word = jfgU32VarAsS32Arr(&insn_ptr[step]);

                insn_ptr[step] = JFG_MIPS_OR_RA_ZERO_BASE | (rt << 11);
                osWritebackDCache(&insn_ptr[step], 4);
                osInvalICache(icache_word, 4);
                break;
            }
        }
    }
}

void camera_helper_7(void) {
    u8 tv_retrace_offset = 0U;

    if (gOsTvType == 0U) {
        tv_retrace_offset = 0x0EU;
    } else if (gOsTvType == 1U) {
        tv_retrace_offset = 0U;
    } else if (gOsTvType == 2U) {
        tv_retrace_offset = 0x1CU;
    }

    osCreateScheduler(&sc, jfgU32VarAsBytePtrArr(&Time), 0x0D, tv_retrace_offset, 1);
    RevealReturnAddresses();
    mmInit();
    rzipInit();
    securitybuffer = mmAlloc(0x40, 0x7F7F7FFF);
    gEngineStateVar_266 = 0;
    gEngineDataVar_272 = 1;
    viInit(jfgOpaqueAsS32(&sc));
    mainPreNMI();
    piInit();
    mainPreNMI();
    /* TODO: binary passes &sc to rcpInit; game_api.h types rcpInit(void). */
    rcpInit();
    mainPreNMI();
    runlinkInitialise();
    mainPreNMI();
    gEngineDataVar_221 = 1;
    TrapDanglingJump(NULL, NULL, 0.0f);
    mainPreNMI();
    runlinkFreeCode(0x24);
    gEngineDataVar_272 = 0;
}

void camera_helper_8(s32 delta_frames) {
    if (delta_frames < gEngineDataVar_220) {
        s32 remaining = gEngineDataVar_220 - delta_frames;
        s32 fade_alpha = remaining * 4;

        gEngineDataVar_220 = remaining;
        if (fade_alpha >= 0x100) {
            fade_alpha = 0xFF;
        }
        /* TODO: binary passes (&gfx, gEngineStateVar_265, levelGetWorld(...), gEngineDataVar_217, fade_alpha) to overlay stub. */
        (void)fade_alpha;
        TrapDanglingJump(&gfx, jfgS32AsHandle((s32)gEngineStateVar_265), (f32)levelGetWorld(gEngineDataVar_200));
        return;
    }

    gEngineDataVar_220 = 0;
}

void camera_helper_9(void) {
    OpaquePtr gfx_base_raw = &gfxBase;
    OpaquePtr mtx_base_raw = &mtxBase;
    OpaquePtr vtx_base_raw = &vtxBase;
    OpaquePtr pol_base_raw = &polBase;
    const s32 *gfx_bases = gfx_base_raw;
    const u32 *mtx_bases = mtx_base_raw;
    const u32 *vtx_bases = vtx_base_raw;
    const u32 *pol_bases = pol_base_raw;
    BytePtr *gfx_cursor_ptr = jfgU32VarAsBytePtrArr(&gfx);
    BytePtr *mtx_cursor_ptr = jfgU32VarAsBytePtrArr(&mtx);
    BytePtr *vtx_cursor_ptr = jfgU32VarAsBytePtrArr(&vtx);
    s32 *pol_cursor_ptr = jfgU32VarAsS32Arr(&pol);
    JfgGfxCmd *dl_tail;
    s32 frame_time;

    if (blurOn != 0) {
        TrapDanglingJump(NULL, NULL, 0.0f);
    }
    osSetTime(0, 0, NULL);

    if (gEngineDataVar_226 == 8) {
        gfx = (u32)gfx_bases[frame];
        segSetBase(gfx_cursor_ptr, 0, 0);
        segSetBase(gfx_cursor_ptr, 1, jfgOpaqueAsS32(currentScreen));
        segSetBase(gfx_cursor_ptr, 2, jfgOpaqueAsS32(otherZbuf));
        segSetBase(gfx_cursor_ptr, 4, jfgOpaqueAsS32(currentScreen) - JFG_ZBUF_SEG_OFFSET);
    }

    rcpFast3d(gfx_bases[frame], (s32)gfx, 0, jfgOpaqueAsS32(currentScreen));
    if (blurOn != 0) {
        TrapDanglingJump(NULL, NULL, 0.0f);
    }

    frame ^= 1;
    diRcpTraceReset();
    gfx = (u32)gfx_bases[frame];
    mtx = mtx_bases[frame];
    vtx = vtx_bases[frame];
    pol = pol_bases[frame];

    diRcpTrace((s32)gfx, jfgOpaqueAsS32(&gEngineDataVar_776), 0x386);
    segSetBase(gfx_cursor_ptr, 0, 0);
    segSetBase(gfx_cursor_ptr, 1, jfgOpaqueAsS32(otherScreen));
    segSetBase(gfx_cursor_ptr, 2, jfgOpaqueAsS32(otherZbuf));
    segSetBase(gfx_cursor_ptr, 4, jfgOpaqueAsS32(otherScreen) - JFG_ZBUF_SEG_OFFSET);
    rcpInitSp(gfx_cursor_ptr);
    rcpInitDp(gfx_cursor_ptr);

    if (TrapDanglingJump(NULL, NULL, 0.0f) != 0) {
        if (gameInWindow != 0U) {
            camSetUserView(0, gEngineDataVar_193, gEngineDataVar_194, gEngineDataVar_195, gEngineDataVar_196);
            camEnableUserView(0, 1);
            rcpSetBorderColour(0, 0, 0);
        }
        rcpClearScreen(gfx_cursor_ptr, jfgOpaqueAsS32(&mtx), 1);
        camDisableUserView(0, 1);
    }

    load_save_flags = joyRead(load_save_flags, gEngineDataVar_251);
    diCpuTraceGetFault();
    if (gEngineStateVar_268 == 5) {
        diCpuTraceTick(gEngineDataVar_251);
    } else {
        camera_helper_12(jfgS32AsBytePtrArr(gEngineDataVar_251));
        if (gEngineStateVar_268 == 6) {
            camera_helper_11(gEngineDataVar_251);
        }
    }

    fxUnQueueScreenEffect(gfx_cursor_ptr);
    if (gEngineStateVar_267 == 1) {
        if (robotMission != 0U) {
            TrapDanglingJump(NULL, NULL, 0.0f);
        } else if (runlinkIsModuleLoaded(0x13) != 0) {
            TrapDanglingJump(&gfx, jfgU32VarAsS32Arr(&mtx), jfgOpaqueAsF32Bits(&vtx));
        }
    } else {
        camera_helper_8(gEngineDataVar_251);
    }

    frontUpdate(gfx_cursor_ptr, mtx_cursor_ptr, vtx_cursor_ptr, pol_cursor_ptr, jfgS32AsBytePtrArr(gEngineDataVar_251));
    if (runlinkIsModuleLoaded(0x16) != 0) {
        TrapDanglingJump(&gfx, jfgU32VarAsS32Arr(&mtx), jfgS32AsF32Bits(gEngineDataVar_251));
    }

    amAudioTick((s32)gEngineDataVar_252);
    diPrintfAll(gfx_cursor_ptr);
    if (gEngineDataVar_230 != 0) {
        camera_helper_15();
    }

    fontWindowsDraw(gfx_cursor_ptr, jfgOpaqueAsS32(&mtx), jfgOpaqueAsS32(&vtx));
    fontWindowDisable(4);
    fontWindowFlushStrings(4);
    if (updateClearScreen(gEngineDataVar_251) != 0) {
        drawClearScreen(gfx_cursor_ptr, jfgOpaqueAsS32(&mtx), jfgOpaqueAsS32(&vtx));
    }

    if ((gEngineStateVar_270 >= 8) && (mainDemoOnly() != 0)) {
        frontDemoMessage(jfgOpaqueAsS32(&gfx), gEngineDataVar_251);
    }

    diRcpTrace((s32)gfx, jfgOpaqueAsS32(&gEngineDataVar_777), 0x44B);
    dl_tail = jfgU32AsOpaque(gfx);
    dl_tail[0].word0 = JFG_GFX_RDPFULLSYNC;
    dl_tail[0].word1 = 0U;
    dl_tail[1].word0 = JFG_GFX_ENDDL;
    dl_tail[1].word1 = 0U;
    gfx += 16U;

    if ((runlinkIsModuleLoaded(2) != 0) && (fxFadeOn() == 0)) {
        TrapDanglingJump(NULL, NULL, 0.0f);
    }

    camTick(gEngineDataVar_251);
    camUserViewTick();
    camera_helper_10(gEngineDataVar_251);

    if (fadeCount != 0) {
        TrapDanglingJump(jfgS32AsOpaque(gEngineDataVar_251), NULL, 0.0f);
    }
    if ((runlinkIsModuleLoaded(0x17) != 0) && (mainGetPauseMode() == 0)) {
        TrapDanglingJump(jfgS32AsOpaque((gEngineDataVar_251 * dayfactor) >> 8), NULL, 0.0f);
    }
    if (runlinkIsModuleLoaded(0x27) != 0) {
        TrapDanglingJump(jfgS32AsOpaque(gEngineDataVar_251), NULL, 0.0f);
    }

    gEngineDataVar_226 = rcpWaitDP();
    mainUpdateZBCheck();
    mainCPUeffects(jfgOpaqueAsS16Arr(currentScreen), gEngineDataVar_251);
    trackUpdateTextureScroll();
    trackUpdateLighting(1, gEngineDataVar_251, NULL);
    runlinkTick();
    mmFreeTick();

    if (gEngineDataVar_243 != 0) {
        s32 width = 0;
        s32 height = 0;
        u32 word_count;

        viGetCurrentSize(&width, &height);
        word_count = ((u32)(width * height)) >> 1;
        if (word_count != 0U) {
            u32 idx;
            for (idx = 0U; idx < word_count; idx++) {
                otherScreen[idx] = currentScreen[idx];
            }
        }
    }

    gEngineDataVar_244 -= gEngineDataVar_251;
    if (gEngineDataVar_244 < 0) {
        gEngineDataVar_244 = 0;
    }

    gEngineDataVar_243 = 0;
    if (MAX_gfx < ((s32)(gfx - (u32)gfx_bases[frame]) >> 3)) {
        gEngineDataVar_243 = 1;
    }
    if (MAX_mtx < ((s32)(mtx - mtx_bases[frame]) >> 6)) {
        gEngineDataVar_243 = 1;
    }
    if (MAX_vtx < ((s32)(vtx - vtx_bases[frame]) / 10)) {
        gEngineDataVar_243 = 1;
    }
    if (MAX_pol < ((s32)(pol - pol_bases[frame]) >> 4)) {
        gEngineDataVar_243 = 1;
    }

    if (gEngineDataVar_243 != 0) {
        JfgGfxCmd *reset_dl = jfgU32AsOpaque((u32)gfx_bases[frame]);

        reset_dl[0].word0 = JFG_GFX_RDPFULLSYNC;
        reset_dl[0].word1 = 0U;
        reset_dl[1].word0 = JFG_GFX_ENDDL;
        reset_dl[1].word1 = 0U;
        gfx = (u32)gfx_bases[frame] + 16U;
        gEngineDataVar_244 = 0x3C;
    }

    frame_time = viFrameSync(gEngineDataVar_226);
    gEngineDataVar_251 = frame_time;
    if (gEngineDataVar_228 != 0) {
        viFrameRateReset();
        gEngineDataVar_251 = 2;
    } else if (frame_time >= 7) {
        gEngineDataVar_251 = 6;
    }

    camera_helper_14(gEngineDataVar_251);
}

void camera_helper_10(s32 delta_frames) {
    u8 in_window;

    if (gEngineDataVar_197 != 0) {
        gEngineDataVar_193 = gEngineStateVar_261;
        gEngineDataVar_194 = gEngineStateVar_262;
        gEngineDataVar_195 = gEngineStateVar_263;
        gEngineDataVar_196 = gEngineStateVar_264;
        gEngineDataVar_197 = (s16)(gEngineDataVar_197 - delta_frames);

        if (gEngineDataVar_197 > 0) {
            s32 t_q16 = ((s32)gEngineDataVar_197 << 16) / (s32)gEngineDataVar_198;

            gEngineDataVar_193 = (s16)(gEngineDataVar_193 + (((s32)(gEngineStateVar_257 - gEngineStateVar_261) * t_q16) >> 16));
            gEngineDataVar_194 = (s16)(gEngineDataVar_194 + (((s32)(gEngineStateVar_258 - gEngineStateVar_262) * t_q16) >> 16));
            gEngineDataVar_195 = (s16)(gEngineDataVar_195 + (((s32)(gEngineStateVar_259 - gEngineStateVar_263) * t_q16) >> 16));
            gEngineDataVar_196 = (s16)(gEngineDataVar_196 + (((s32)(gEngineStateVar_260 - gEngineStateVar_264) * t_q16) >> 16));
        } else {
            gEngineDataVar_197 = 0;
        }
    }

    in_window = (u8)(gEngineDataVar_197 != 0);
    if (in_window == 0U) {
        in_window = (u8)(gEngineDataVar_199 == 0);
    }
    gameInWindow = in_window;
}

void camera_helper_11(s32 unused_arg) {
    s32 start_mask = 0;
    s32 port;

    (void)unused_arg;
    for (port = 0; port < JFG_JOY_MAX_PORTS; port++) {
        start_mask |= joyGetButtons(port) & JFG_JOY_BTN_START;
    }

    if (start_mask != 0) {
        gEngineDataVar_333 = 1;
    }

    gEngineStateVar_270 += 1;
    if (gEngineStateVar_270 >= 0x0A) {
        frontSetLanguage(frontGetLanguage());
        frontSetScreenMode(frontGetScreenMode());
        frontSetWideAdjust();
        frontSetStereoMode(frontGetStereoMode());
        frontSetSfxVolume(frontGetSfxVolume());
        frontSetBgmVolume(frontGetBgmVolume());
        frontStoreScreenMode();
        mainFrontInit(2, 0, 0);
    }
}

void camera_helper_12(BytePtr *delta_ptr) {
    s32 delta_frames = jfgOpaqueAsS32(delta_ptr);
    OpaquePtr level_raw = levelGetLevel();
    const JfgMainLoopLevelDesc *level = level_raw;
    BytePtr *gfx_cursor_ptr = jfgU32VarAsBytePtrArr(&gfx);
    BytePtr *mtx_cursor_ptr = jfgU32VarAsBytePtrArr(&mtx);
    BytePtr *vtx_cursor_ptr = jfgU32VarAsBytePtrArr(&vtx);
    s32 *pol_cursor_ptr = jfgU32VarAsS32Arr(&pol);
    s32 buttons_or = 0;
    s32 pressed_or = 0;
    s32 pause_player = -1;
    s32 player_count;
    s32 cut_cam_active;
    s32 i;

    gEngineStateVar_193 = 1;
    if ((runlinkIsModuleLoaded(5) != 0) && (TrapDanglingJump(NULL, NULL, 0.0f) != 0) && (gEngineStateVar_267 == 0)) {
        TrapDanglingJump(NULL, NULL, 0.0f);
    }

    if ((cooperativeGame != 0U) && (robotMission != 0U)) {
        player_count = 2;
    } else if (multiPlayerGame != 0U) {
        player_count = (s32)numberOfPlayers;
    } else {
        player_count = 1;
    }

    for (i = 0; i < player_count; i++) {
        buttons_or |= joyGetButtons(i);
        pressed_or |= joyGetPressed(i);
        if ((pressed_or & JFG_JOY_BTN_START) != 0) {
            pause_player = i;
        }
    }
    (void)buttons_or;

    diRcpTrace((s32)gfx, jfgOpaqueAsS32(&gEngineDataVar_778), 0x62E);
    objResetAnimModels((s8)delta_frames);
    cut_cam_active = objCutCameraActive();
    gEngineDataVar_311 = 1;

    if ((gEngineStateVar_267 == 0) && (gEngineDataVar_242 == 0) && (cut_cam_active == 0)) {
        Time += (u32)delta_frames;
        animseqUpdate(jfgS32AsHandle(delta_frames));
        if (runlinkIsModuleLoaded(3) != 0) {
            TrapDanglingJump(jfgS32AsOpaque(delta_frames), NULL, 0.0f);
        }
        objObjectsTick(jfgS32AsOpaque(delta_frames));
        partUpdateParticles(delta_frames);
        animseqCamera(0, camGetPtr());
        trackUpdateFX(delta_ptr);

        if ((level->mode_6C != 1) &&
            (level->mode_6C != 2) &&
            ((pressed_or & JFG_JOY_BTN_START) != 0) &&
            (gEngineDataVar_227 == 0) &&
            (gEngineDataVar_222 == 0) &&
            (gEngineStateVar_268 == 0)) {
            rumbleKill(1);
            if ((multiPlayerGame == 0U) && (racingInGame == 0U)) {
                TrapDanglingJump(jfgS32AsOpaque(pause_player), NULL, 0.0f);
            } else {
                TrapDanglingJump(NULL, NULL, 0.0f);
            }
            gEngineDataVar_311 = 0;
        }
    } else if ((gEngineStateVar_267 == 0) && (gEngineDataVar_242 == 0) && (cut_cam_active != 0)) {
        objObjectsCutCameraTick(delta_frames);
        gEngineDataVar_311 = 0;
    } else {
        objObjectsPauseTick();
        gEngineDataVar_311 = 0;
    }

    if (gEngineDataVar_227 > 0) {
        gEngineDataVar_227 = (s16)(gEngineDataVar_227 - delta_frames);
        if (gEngineDataVar_227 < 0) {
            gEngineDataVar_227 = 0;
        }
    }

    objDoFrees();
    diRcpTrace((s32)gfx, jfgOpaqueAsS32(&gEngineDataVar_779), 0x683);
    trackDraw(gfx_cursor_ptr, jfgU32VarAsS32Arr(&mtx), jfgU32VarAsS32Arr(&vtx), pol_cursor_ptr, delta_frames);
    (void)mtx_cursor_ptr;
    (void)vtx_cursor_ptr;
    diRcpTrace((s32)gfx, jfgOpaqueAsS32(&gEngineDataVar_780), 0x6C0);
    subtitlesTick(delta_frames);

    if (runlinkIsModuleLoaded(7) != 0) {
        TrapDanglingJump(&gfx, jfgS32AsHandle(delta_frames), 0.0f);
    }
    if (arcadeScreen != NULL) {
        TrapDanglingJump(&gfx, jfgU32VarAsS32Arr(&mtx), jfgOpaqueAsF32Bits(&vtx));
    }

    prnBorder(gfx_cursor_ptr);
    diRcpTrace((s32)gfx, jfgOpaqueAsS32(&gEngineDataVar_781), 0x6DC);
}

s32 camera_helper_13(s16 obj_id, s16 *out_a, s16 *out_b, s16 *out_c, s16 *out_d) {
    switch (obj_id) {
    case JFG_SW_210:
        *out_a = 0xF9;
        break;
    case JFG_SW_181:
        *out_a = 0x13;
        break;
    case JFG_SW_195:
        *out_a = 0xC2;
        break;
    case JFG_SW_386:
        *out_a = 0x18B;
        break;
    case JFG_SW_233:
        *out_a = 0x18C;
        break;
    default:
        return 0;
    }

    *out_b = 0;
    *out_c = 0;
    *out_d = gEngineStateVar_265;
    return 1;
}
