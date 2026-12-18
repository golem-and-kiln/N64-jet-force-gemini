/* Video interface (VI) initialization, mode switching, buffer allocation, timing, and frame sync. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b18.h"

s32 modelGetModelFlags(void) {
    return gEngineDataVar_164;
}

void viInit(s32 sched_ptr) {
    s32 *raw_buffers = jfgRenderViRawBuffers();
    s32 default_height = 0;

    if (gOsTvType == JFG_VI_TV_PAL) {
        viFramesPerSecond = JFG_VI_FPS_PAL;
        gEngineStateVar_367 = gEngineDataVar_818;
        default_height = JFG_VI_HEIGHT_PAL;
        gEngineStateVar_368 = gEngineDataVar_819;
    } else {
        viFramesPerSecond = JFG_VI_FPS_NTSC;
        gEngineStateVar_367 = gEngineDataVar_820;
        default_height = JFG_VI_HEIGHT_NTSC;
        gEngineStateVar_368 = JFG_VI_DEFAULT_ASPECT_F;
    }

    osCreateMesgQueue(&gEngineStateVar_350, &gEngineStateVar_349, JFG_VI_MESG_QUEUE_CAP);
    osScAddClient(
        jfgRenderWordAsS32Array(sched_ptr),
        &gEngineStateVar_351,
        &gEngineStateVar_350,
        JFG_VI_SC_CLIENT_ID
    );
    raw_buffers[0] = jfgRenderOpaqueAsWord(
        mmAlloc((default_height * 0x500) + JFG_VI_FB_ALIGN_PAD, -1)
    );

    gEngineStateVar_363 = 0;
    gEngineStateVar_358 = 0;
    gEngineStateVar_359 = 0;
    gEngineStateVar_360 = 1;
    viNoZbufferRealloc = 0;
    viChangeMode(0);
    gEngineDataVar_318 = 1;
    gEngineStateVar_362 = 1;
}

void viChangeMode(s32 video_mode) {
    s32 *raw_buffers = jfgRenderViRawBuffers();
    s32 *aligned_buffers = jfgRenderViAlignedBuffers();
    const JfgViModeEntry *mode_table = jfgRenderViModeTable();
    const JfgViModeEntry *mode_entry = NULL;
    s32 fb0_aligned = 0;
    s32 fb_size = 0;
    s32 sub_mode = 0;
    s8 pending_triple = 0;

    gEngineStateVar_361 = (s8)((video_mode & JFG_VI_MODE_MASK) & ~gEngineDataVar_318);
    gEngineDataVar_318 = 0;
    if (gOsTvType == JFG_VI_TV_MPAL) {
        gEngineStateVar_361 = (s8)(gEngineStateVar_361 + JFG_VI_MODE_MPAL_OFFSET);
    } else if (gOsTvType == JFG_VI_TV_PAL) {
        gEngineStateVar_361 = (s8)(gEngineStateVar_361 + JFG_VI_MODE_PAL_OFFSET);
    }

    mode_entry = &mode_table[gEngineStateVar_361];
    gEngineDataVar_315 = (f32)mode_entry->width / JFG_VI_BASE_WIDTH_F;
    gEngineDataVar_316 = (f32)mode_entry->height / JFG_VI_BASE_HEIGHT_F;
    fontSetWindow0((s16)mode_entry->width, (s16)mode_entry->height);

    if (viNoZbufferRealloc == 0) {
        viFreeZBuffer(mode_entry->width, mode_entry->height);
    }

    if (raw_buffers[1] != 0) {
        /* TODO: binary passes raw_buffers[1] in $a0; game_api.h types mmFree(void). */
        mmFree();
        raw_buffers[1] = 0;
    }
    if (raw_buffers[2] != 0) {
        /* TODO: binary passes raw_buffers[2] in $a0; game_api.h types mmFree(void). */
        mmFree();
        raw_buffers[2] = 0;
    }

    gEngineStateVar_357 = 0;
    fb0_aligned = (raw_buffers[0] + JFG_VI_FB_ALIGN_MASK) & ~JFG_VI_FB_ALIGN_MASK;
    sub_mode = gEngineStateVar_361 & JFG_VI_MODE_MASK;
    aligned_buffers[0] = fb0_aligned;
    fb_size = (s32)((u32)mode_entry->width * (u32)mode_entry->height * 2U);
    aligned_buffers[1] = 0;
    aligned_buffers[2] = 0;

    if ((sub_mode != 2) && (sub_mode != 3)) {
        aligned_buffers[1] = fb0_aligned + fb_size;
    } else {
        s32 alloc_fb1 = jfgRenderOpaqueAsWord(mmAlloc(fb_size + JFG_VI_FB_ALIGN_PAD, -1));

        raw_buffers[1] = alloc_fb1;
        aligned_buffers[1] = (alloc_fb1 + JFG_VI_FB_ALIGN_MASK) & ~JFG_VI_FB_ALIGN_MASK;
    }

    pending_triple = gEngineStateVar_359;
    if (pending_triple != 0) {
        s32 alloc_fb2 = jfgRenderOpaqueAsWord(mmAlloc(fb_size + JFG_VI_FB_ALIGN_PAD, -1));

        raw_buffers[2] = alloc_fb2;
        aligned_buffers[2] = (alloc_fb2 + JFG_VI_FB_ALIGN_MASK) & ~JFG_VI_FB_ALIGN_MASK;
    }
    gEngineStateVar_358 = pending_triple;

    if (gEngineStateVar_360 != 0) {
        render_helper_1(jfgRenderWordAsS32Array(aligned_buffers[0]), fb_size);
        render_helper_1(jfgRenderWordAsS32Array(aligned_buffers[1]), fb_size);
        if (gEngineStateVar_358 != 0) {
            render_helper_1(jfgRenderWordAsS32Array(aligned_buffers[2]), fb_size);
        }
    }
    gEngineStateVar_360 = 1;

    if (viNoZbufferRealloc == 0) {
        viAllocateZBuffer(mode_entry->width, mode_entry->height);
    }

    viFrameRateReset();
    render_helper_3();
    viSetTiming();
    viNoZbufferRealloc = 0;
}

void viReset(void) {
    s32 width = 0;
    s32 height = 0;
    u32 word_count = 0;
    u32 i = 0;

    viGetCurrentSize(&width, &height);
    word_count = ((u32)width * (u32)height) >> 1;

    for (i = 0; i < word_count; i++) {
        currentScreen[i] = 0;
    }
    for (i = 0; i < word_count; i++) {
        otherScreen[i] = 0;
    }

    osWritebackDCacheAll(0, NULL);

    if ((gEngineStateVar_361 != 0) && (gEngineStateVar_361 != JFG_VI_MODE_MPAL_OFFSET)) {
        if (gOsTvType == JFG_VI_TV_PAL) {
            gEngineStateVar_361 = JFG_VI_RESET_MODE_PAL;
        } else if (gOsTvType == JFG_VI_TV_MPAL) {
            gEngineStateVar_361 = JFG_VI_RESET_MODE_MPAL;
        } else {
            gEngineStateVar_361 = JFG_VI_RESET_MODE_NTSC;
        }
        viSetTiming();
    }

    osViBlack(0);
}

void viAllocateZBuffer(s32 width, s32 height) {
    s32 alloc_size = (s32)((u32)width * (u32)height * 2U) + JFG_VI_FB_ALIGN_PAD;
    OpaquePtr raw_zbuf = NULL;

    gEngineStateVar_356 = alloc_size;
    raw_zbuf = mmAlloc(alloc_size, -1);
    gEngineDataVar_313 = jfgRenderOpaqueAsWord(raw_zbuf);
    otherZbuf = jfgRenderAlignedZbuf(raw_zbuf);
}

void viFreeZBuffer(s32 width, s32 height) {
    (void)width;
    (void)height;

    if (gEngineDataVar_313 != 0) {
        /* TODO: binary passes gEngineDataVar_313 in $a0; game_api.h types mmFree(void). */
        mmFree();
        gEngineDataVar_313 = 0;
        otherZbuf = NULL;
        gEngineStateVar_356 = 0;
    }
}

void viSetTiming(void) {
    const JfgViModeEntry *mode_entry = &jfgRenderViModeTable()[gEngineStateVar_361];
    JfgViMode *vi_mode = jfgRenderViModeRegs();
    s32 *src_mode = render_helper_2(mode_entry->mode_id);
    s32 v_offset = mode_entry->v_offset;
    s32 v_start_delta = 0;
    s32 v_end_base = 0;
    s32 i = 0;

    render_helper_4(jfgRenderS32ArrayAsBytes(src_mode), vi_mode, JFG_VI_MODE_STRUCT_SIZE);

    gEngineStateVar_353 = mode_entry->width;
    gEngineStateVar_354 = (mode_entry->width << 9) / mode_entry->disp_width;

    if (((gEngineStateVar_361 & 1) != 0)
        && (((u32)gEngineStateVar_426 & JFG_VI_WIDE_ADJUST_FLAG_BIT) != 0U)) {
        v_offset += (s32)gEngineStateVar_363;
    }

    v_start_delta = (s32)((u32)v_offset << 17);
    v_end_base = JFG_VI_HEIGHT_NTSC - v_offset;

    for (i = 0; i < 2; i++) {
        s32 v_start_shifted = vi_mode->fld_regs[i].v_start + v_start_delta;

        vi_mode->fld_regs[i].origin = mode_entry->width * 2;
        vi_mode->fld_regs[i].y_scale = (mode_entry->height << 10) / mode_entry->disp_height;
        vi_mode->fld_regs[i].v_start = v_start_shifted - ((v_end_base - mode_entry->disp_height) * 2);
    }

    if (gEngineDataVar_317 != 0) {
        /* TODO: binary passes only vi_mode in $a0; game_api.h types 4 args on osViSetMode. */
        osViSetMode(jfgRenderViModeAsS32(), v_start_delta, v_end_base, 0);
    }
    osViSetSpecialFeatures(JFG_VI_SPECIAL_FEATURES);
    gEngineDataVar_317 = 1;
}

s32 viGetCurrentSize(s32 *out_width, s32 *out_height) {
    const JfgViModeEntry *mode_entry = &jfgRenderViModeTable()[gEngineStateVar_361];

    *out_width = mode_entry->width;
    *out_height = mode_entry->height;
    return 0;
}

void viConvertXY(s32 *x_coord, s32 *y_coord) {
    *x_coord = (s32)((f32)(*x_coord) * gEngineDataVar_315);
    *y_coord = (s32)((f32)(*y_coord) * gEngineDataVar_316);
}

void viGetScaleXY(f32 *out_scale_x, f32 *out_scale_y) {
    *out_scale_x = gEngineDataVar_315;
    *out_scale_y = gEngineDataVar_316;
}

void viFrameRateReset(void) {
    gEngineStateVar_366 = 1U;
    gEngineStateVar_364 = 0U;
    gEngineStateVar_365 = 2U;
    runInOneFrame = 0;
}

s32 viFrameSync(s32 sync_mode) {
    s32 vblanks = 1;
    s32 result_vblanks = 0;

    if (gEngineStateVar_362 != 0) {
        gEngineStateVar_362 -= 1;
        if (gEngineStateVar_362 == 0) {
            osViBlack(0);
        }
    }

    if (sync_mode != JFG_VI_SYNC_SKIP_RENDER_MODE) {
        render_helper_3();
    }

    while (osRecvMesg(&gEngineStateVar_350, NULL, 0) != -1) {
        vblanks = (vblanks + 1) & 0xFF;
    }

    if (gEngineStateVar_365 == JFG_VI_SYNC_SLOW_THRESHOLD) {
        if (vblanks < JFG_VI_SYNC_SLOW_THRESHOLD) {
            gEngineStateVar_364 = (u8)(gEngineStateVar_364 + 1U);
            if (gEngineStateVar_364 >= JFG_VI_SYNC_RECOVER_FRAMES) {
                gEngineStateVar_365 = 2U;
            }
        } else {
            gEngineStateVar_364 = 0U;
        }
    } else if ((vblanks >= JFG_VI_SYNC_SLOW_THRESHOLD) && (gEngineStateVar_366 == 0U)) {
        gEngineStateVar_365 = JFG_VI_SYNC_SLOW_THRESHOLD;
        gEngineStateVar_364 = 0U;
    }

    if (runInOneFrame != 0) {
        gEngineStateVar_365 = 1U;
    }

    while (vblanks < (s32)gEngineStateVar_365) {
        osRecvMesg(&gEngineStateVar_350, NULL, 1);
        vblanks = (vblanks + 1) & 0xFF;
    }

    result_vblanks = vblanks;
    osViSwapBuffer(otherScreen);
    osRecvMesg(&gEngineStateVar_350, NULL, 1);
    gEngineStateVar_366 = 0U;
    return result_vblanks;
}

s32 viGetVideoMode(void) {
    return gEngineStateVar_361 & JFG_VI_MODE_MASK;
}

s8 viGetWideAdjust(void) {
    return gEngineStateVar_363;
}

void viSetWideAdjust(s8 wide_adjust) {
    if (wide_adjust < JFG_VI_WIDE_ADJUST_MIN) {
        wide_adjust = JFG_VI_WIDE_ADJUST_MIN;
    }
    if (wide_adjust > JFG_VI_WIDE_ADJUST_MAX) {
        wide_adjust = JFG_VI_WIDE_ADJUST_MAX;
    }

    gEngineStateVar_363 = wide_adjust;
    viSetTiming();
}

void viSetTrippleBuffer(s32 enabled) {
    gEngineStateVar_359 = (s8)(enabled & 1);
}

s8 viGetTrippleBuffer(void) {
    return gEngineStateVar_358;
}
