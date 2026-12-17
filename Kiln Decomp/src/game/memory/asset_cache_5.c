/* RCP Fast3D task submission, DP synchronization, clear-screen, and mosaic clear helpers. */

#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b01.h"

static void rcpEmitMosaicPass(
    JfgGfxCommand **dl,
    const JfgTextureHeader *tex,
    u32 y_start,
    u32 limit_x,
    u32 limit_y,
    u32 tile_w,
    u32 tile_h,
    u32 y_step
) {
    u32 y_pos = y_start;
    s32 x_offset = 0;

    rcpEmitCmd(dl, rcpBuildTexDlCmdWord(tex->cmd_count), rcpSegZeroAddr(tex->dl_cmds));

    if (y_pos >= limit_y) {
        return;
    }

    do {
        s32 x_pos = -x_offset;

        if ((u32)x_pos < limit_x) {
            u32 y_bottom = (y_pos + tile_h) & 0xFFFU;
            u32 y_top = y_pos & 0xFFFU;

            do {
                s32 x_right = x_pos + (s32)tile_w;
                u32 x_right_bits = ((u32)x_right & 0xFFFU) << 12;

                if (x_pos < 0) {
                    u32 neg_x = (u32)(-x_pos);
                    rcpEmitCmd(dl, JFG_GFX_CMD_OP_TEXRECT | x_right_bits | y_bottom, y_top);
                    rcpEmitCmd(dl, JFG_GFX_CMD_OP_TEXRECT_COEFF, neg_x << 19);
                } else {
                    u32 x_left_bits = ((u32)x_pos & 0xFFFU) << 12;
                    rcpEmitCmd(dl, JFG_GFX_CMD_OP_TEXRECT | x_right_bits | y_bottom, x_left_bits | y_top);
                    rcpEmitCmd(dl, JFG_GFX_CMD_OP_TEXRECT_COEFF, 0U);
                }
                rcpEmitCmd(dl, JFG_GFX_CMD_OP_TEXRECT_FLIP, JFG_GFX_TEXRECT_UNIT_STEP);
                x_pos = x_right;
            } while ((u32)x_pos < limit_x);
        }

        y_pos += y_step;
        x_offset = (x_offset + gEngineDataVar_278) & (s32)(tile_w - 1U);
    } while (y_pos < limit_y);
}

s32 rcpFast3d(s32 dl_start, s32 dl_end, s32 task_mode, s32 fb_index) {
    JfgRcpScTask *task = NULL;
    OpaquePtr task_raw;
    u32 task_flags = JFG_RCP_FLAG_SP_TASK;
    s32 cache_tag = dl_start;

    gEngineDataVar_287 = 1;

    switch (task_mode) {
    case JFG_RCP_TASK_MODE_MAIN:
        task = rcpGetTaskSlot(&gEngineStateVar_313, gEngineDataVar_283);
        gEngineDataVar_283 ^= 1;
        cache_tag = (s32)JFG_RCP_COLOR_MAIN;
        task_flags = JFG_RCP_FLAG_DP_SP_TASK;
        task->msg_q = &gEngineStateVar_300;
        task->debug_color_0 = JFG_RCP_COLOR_MAIN;
        task->debug_color_1 = JFG_RCP_COLOR_MAIN;
        task->task_id = JFG_RCP_TASK_ID_MAIN;
        break;

    case JFG_RCP_TASK_MODE_CLONE:
        task = rcpGetTaskSlot(&gEngineStateVar_314, gEngineDataVar_284);
        gEngineDataVar_284 ^= 1;
        cache_tag = (s32)JFG_RCP_COLOR_CLONE;
        task->msg_q = &cloneDoneMsgQueue;
        task->msg = &gEngineDataVar_288;
        task->debug_color_0 = JFG_RCP_COLOR_CLONE;
        task->debug_color_1 = JFG_RCP_COLOR_CLONE;
        task->task_id = JFG_RCP_TASK_ID_CLONE;
        break;

    case JFG_RCP_TASK_MODE_REFRACT:
        task = rcpGetTaskSlot(&gEngineStateVar_315, gEngineDataVar_285);
        gEngineDataVar_285 ^= 1;
        cache_tag = (s32)JFG_RCP_COLOR_REFRACT;
        task->msg_q = &refractDoneMsgQueue;
        task->msg = &gEngineDataVar_289;
        task->debug_color_0 = JFG_RCP_COLOR_REFRACT;
        task->debug_color_1 = JFG_RCP_COLOR_REFRACT;
        task->task_id = JFG_RCP_TASK_ID_REFRACT;
        break;

    case JFG_RCP_TASK_MODE_BLUR:
        task = rcpGetTaskSlot(&gEngineStateVar_316, gEngineDataVar_286);
        gEngineDataVar_286 ^= 1;
        cache_tag = (s32)JFG_RCP_COLOR_BLUR;
        task->msg_q = &gEngineStateVar_320;
        task->msg = &gEngineDataVar_290;
        task->debug_color_0 = JFG_RCP_COLOR_BLUR;
        task->debug_color_1 = JFG_RCP_COLOR_BLUR;
        task->task_id = JFG_RCP_TASK_ID_BLUR;
        break;

    default:
        return 0;
    }

    task->next = NULL;
    task->flags = task_flags;
    task->framebuffer = fb_index;
    task->task_type = 1;
    task->task_flags = 2U;
    task->ucode_boot = &gRspMicrocodeChunk_2;
    task->ucode_boot_size = (u32)((uintptr_t)&gRspMicrocodeChunk_3 - (uintptr_t)&gRspMicrocodeChunk_2);
    task->ucode = &gRspMicrocodeChunk_3;
    task->ucode_data = &gEngineDataVar_1100;
    task->ucode_data_size = 0x800U;
    task->dram_stack = &gEngineStateVar_296;
    task->dram_stack_size = 0x400U;
    task->output_buff = NULL;
    task->output_buff_size = NULL;
    task->data_ptr = dl_start;
    task->data_size = (dl_end - dl_start) >> 3;
    task->yield_data_ptr = &gEngineStateVar_448;
    task->yield_data_size = 0xA00U;
    task->priority_a = 0xFFU;
    task->priority_b = 0xFFU;
    task->msg_mode = 0;

    task_raw = task;
    osWritebackDCacheAll(cache_tag, task_raw);
    osSendMesg(gEngineStateVar_317, task_raw, 1);
    return 0;
}

s32 rcpWaitDP(void) {
    s32 dp_msg_word = 0;
    s32 refract_msg_word = 0;
    s32 blur_msg_word = 0;
    JfgRcpTaskReply *reply;

    if (gEngineDataVar_287 == 0) {
        return 0;
    }

    osRecvMesg(&gEngineStateVar_300, &dp_msg_word, 1);

    if (blurTaskActive != 0) {
        osRecvMesg(&gEngineStateVar_320, &blur_msg_word, 1);
        blurTaskActive = 0;
    }
    if (refractTaskActive != 0) {
        osRecvMesg(&refractDoneMsgQueue, &refract_msg_word, 1);
        refractTaskActive = 0;
    }
    if (cloneTaskActive != 0) {
        TrapDanglingJump(NULL, NULL, 0.0f);
        cloneTaskActive = 0;
    }

    gEngineDataVar_287 = 0;
    reply = rcpDecodeTaskReply(dp_msg_word);
    return reply->status;
}

void rcpSetScreenColour(u8 red, u8 green, u8 blue) {
    gEngineDataVar_274 = red;
    gEngineDataVar_275 = green;
    gEngineDataVar_276 = blue;
}

void rcpSetBorderColour(s32 red, s32 green, s32 blue) {
    gEngineDataVar_277 = (s32)rcpPackRgba5551Pair(red, green, blue);
}

void rcpClearZBuffer(
    BytePtr *dl_cursor,
    s32 screen_w,
    s32 screen_h,
    s32 x0,
    s32 y0,
    s32 x1,
    s32 y1
) {
    JfgGfxCommand *dl;
    u32 max_x;
    u32 max_y;
    u32 scissor_lr;
    u32 zbuf_cimg_w0;
    u32 aligned_x0;
    u32 aligned_x1;

    if ((otherZbuf == NULL) || (x0 >= x1) || (y0 >= y1)) {
        return;
    }

    dl = rcpGetDlCursor(dl_cursor);
    max_x = (u32)(screen_w - 1);
    max_y = (u32)(screen_h - 1);
    scissor_lr = (((u32)(s32)((f32)max_x * 4.0f) & 0xFFFU) << 12) |
                 ((u32)(s32)((f32)max_y * 4.0f) & 0xFFFU);
    zbuf_cimg_w0 = JFG_GFX_CMD_OP_SETCIMG | (max_x & 0xFFFU);
    aligned_x0 = (u32)x0 & ~3U;
    aligned_x1 = (u32)(x1 + 3) & ~3U;

    rcpEmitCmd(&dl, JFG_GFX_RDPPIPESYNC, 0U);
    rcpEmitCmd(&dl, JFG_GFX_CMD_OP_SETSCISSOR, scissor_lr);
    rcpEmitCmd(&dl, JFG_GFX_CMD_OP_RDPLOAD_MODE, 0U);
    rcpEmitCmd(&dl, zbuf_cimg_w0, JFG_GFX_SEG_ZBUFFER);
    rcpEmitCmd(&dl, JFG_GFX_CMD_OP_SETFILLCOLOR, JFG_GFX_ZBUF_FILL_VALUE);
    rcpEmitCmd(
        &dl,
        JFG_GFX_CMD_OP_FILLRECT | ((aligned_x1 & 0x3FFU) << 14) | (((u32)y1 & 0x3FFU) << 2),
        ((aligned_x0 & 0x3FFU) << 14) | (((u32)y0 & 0x3FFU) << 2)
    );
    rcpEmitCmd(&dl, JFG_GFX_RDPPIPESYNC, 0U);
    rcpEmitCmd(&dl, zbuf_cimg_w0, JFG_GFX_SEG_COLOR_FB);

    rcpSetDlCursor(dl_cursor, dl);
}

void rcpClearScreen(BytePtr *dl_cursor, s32 mtx_arg, s32 clear_color) {
    s32 screen_w = 0;
    s32 screen_h = 0;
    JfgGfxCommand *dl;

    viGetCurrentSize(&screen_w, &screen_h);
    rcpClearZBuffer(dl_cursor, screen_w, screen_h, 0, 0, screen_w, screen_h);

    if (clear_color != 0) {
        s32 is_user_view = camIsUserView(0);

        if (gEngineDataVar_281 != 0) {
            rcpCheckClear(dl_cursor);
        } else if (gEngineDataVar_279 != NULL) {
            rcpMosaicClear(dl_cursor);
        } else if (gEngineDataVar_282 != 0U) {
            rcpInvokeClearCallback(gEngineDataVar_282, dl_cursor, mtx_arg);
        } else {
            u32 fill_color = (is_user_view != 0)
                                 ? (u32)gEngineDataVar_277
                                 : rcpPackRgba5551Pair(
                                       (s32)gEngineDataVar_274,
                                       (s32)gEngineDataVar_275,
                                       (s32)gEngineDataVar_276
                                   );
            u32 fill_rect_lr = (((u32)(screen_w - 1) & 0x3FFU) << 14) |
                               (((u32)(screen_h - 1) & 0x3FFU) << 2);

            dl = rcpGetDlCursor(dl_cursor);
            rcpEmitCmd(&dl, JFG_GFX_CMD_OP_SETFILLCOLOR, fill_color);
            rcpEmitCmd(&dl, JFG_GFX_CMD_OP_FILLRECT | fill_rect_lr, 0U);
            rcpSetDlCursor(dl_cursor, dl);
        }

        if (is_user_view != 0) {
            s32 view_x0 = 0;
            s32 view_y0 = 0;
            s32 view_x1 = 0;
            s32 view_y1 = 0;

            if (camGetVisibleUserView(0, &view_x0, &view_y0, &view_x1, &view_y1) != 0) {
                u32 prim_rgba = ((u32)gEngineDataVar_274 << 24) |
                                ((u32)gEngineDataVar_275 << 16) |
                                ((u32)gEngineDataVar_276 << 8) | 0xFFU;
                u32 rect_lr = (((u32)view_x1 & 0x3FFU) << 14) | (((u32)view_y1 & 0x3FFU) << 2);
                u32 rect_ul = (((u32)view_x0 & 0x3FFU) << 14) | (((u32)view_y0 & 0x3FFU) << 2);

                dl = rcpGetDlCursor(dl_cursor);
                rcpEmitCmd(&dl, JFG_GFX_CMD_OP_SETOTHERMODE_H_CLEAR, 0U);
                rcpEmitCmd(&dl, JFG_GFX_CMD_OP_SETPRIMCOLOR, prim_rgba);
                rcpEmitCmd(&dl, JFG_GFX_CMD_OP_SETCOMBINE, JFG_GFX_COMBINE_PRIM_LOW);
                rcpEmitCmd(&dl, JFG_GFX_CMD_OP_SETOTHERMODE_L, JFG_GFX_OTHERMODE_L_XLU);
                rcpEmitCmd(&dl, JFG_GFX_CMD_OP_FILLRECT | rect_lr, rect_ul);
                rcpSetDlCursor(dl_cursor, dl);
            }
        }
    }

    dl = rcpGetDlCursor(dl_cursor);
    rcpEmitCmd(&dl, JFG_GFX_RDPPIPESYNC, 0U);
    rcpSetDlCursor(dl_cursor, dl);
    camSetScissor(dl_cursor);
}

void rcpInitDp(BytePtr *dl_cursor) {
    s32 screen_w = 0;
    s32 screen_h = 0;
    JfgGfxCommand *dl;

    viGetCurrentSize(&screen_w, &screen_h);
    dl = rcpGetDlCursor(dl_cursor);

    rcpEmitCmd(&dl, JFG_GFX_RDPPIPESYNC, 0U);
    rcpEmitCmd(&dl, JFG_GFX_CMD_OP_SETCIMG | ((u32)(screen_w - 1) & 0xFFFU), JFG_GFX_SEG_COLOR_FB);
    rcpEmitCmd(&dl, JFG_GFX_CMD_OP_SETZIMG, JFG_GFX_SEG_ZBUFFER);
    rcpEmitCmd(&dl, JFG_GFX_CMD_OP_DL, rcpPtrWord(&gEngineDataVar_292));

    rcpSetDlCursor(dl_cursor, dl);
}

void rcpInitDpNoSize(BytePtr *dl_cursor) {
    JfgGfxCommand *dl = rcpGetDlCursor(dl_cursor);

    rcpEmitCmd(&dl, JFG_GFX_CMD_OP_DL, rcpPtrWord(&gEngineDataVar_292));
    rcpSetDlCursor(dl_cursor, dl);
}

void rcpInitSp(BytePtr *dl_cursor) {
    JfgGfxCommand *dl = rcpGetDlCursor(dl_cursor);

    rcpEmitCmd(&dl, JFG_GFX_CMD_OP_DL, rcpPtrWord(&gEngineDataVar_291));
    rcpSetDlCursor(dl_cursor, dl);
}

void rcpInit(void) {
    gEngineStateVar_317 = osScGetInterruptQ();
    osCreateMesgQueue(&gEngineStateVar_297, &gEngineStateVar_298, 1);
    osCreateMesgQueue(&gEngineStateVar_299, &gEngineStateVar_301, 8);
    osCreateMesgQueue(&gEngineStateVar_300, &gEngineStateVar_302, 8);
    osCreateMesgQueue(&cloneDoneMsgQueue, &gEngineStateVar_318, 8);
    osCreateMesgQueue(&refractDoneMsgQueue, &gEngineStateVar_319, 8);
    osCreateMesgQueue(&gEngineStateVar_320, &gEngineStateVar_321, 8);
}

void rcpMosaicClear(BytePtr *dl_cursor) {
    s32 screen_w = 0;
    s32 screen_h = 0;
    u32 limit_x;
    u32 limit_y;
    JfgTextureHeader *tex0 = gEngineDataVar_279;
    JfgTextureHeader *tex1 = gEngineDataVar_280;
    JfgGfxCommand *dl;

    viGetCurrentSize(&screen_w, &screen_h);
    dl = rcpGetDlCursor(dl_cursor);

    rcpEmitCmd(&dl, JFG_GFX_CMD_OP_DL, rcpPtrWord(&gEngineDataVar_293));

    limit_x = (u32)screen_w * 4U;
    limit_y = (u32)screen_h * 4U;

    if (tex1 == NULL) {
        u32 tile_w = (u32)tex0->width * 4U;
        u32 tile_h = (u32)tex0->height * 4U;

        rcpEmitMosaicPass(&dl, tex0, 0U, limit_x, limit_y, tile_w, tile_h, tile_h);
    } else {
        u32 tile_w = (u32)tex0->width * 4U;
        u32 tile_h0 = (u32)tex0->height * 4U;
        u32 tile_h1 = (u32)tex1->height * 4U;
        u32 row_step = tile_h0 + tile_h1;

        rcpEmitMosaicPass(&dl, tex0, 0U, limit_x, limit_y, tile_w, tile_h0, row_step);
        rcpEmitMosaicPass(&dl, tex1, tile_h0, limit_x * 4U, limit_y * 4U, tile_w, tile_h1, row_step);
    }

    rcpEmitCmd(&dl, JFG_GFX_RDPPIPESYNC, 0U);
    rcpSetDlCursor(dl_cursor, dl);
}
