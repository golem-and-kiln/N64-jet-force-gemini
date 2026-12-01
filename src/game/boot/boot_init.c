/* System boot entry, main thread stack canary check, and RCP scheduler thread/fault handlers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave1_pilot_b05.h"

void boot(void) {
    OpaquePtr idle_entry = camera_helper_3;

    osInitialize();
    osCreateThread(&gEngineStateVar_198, 1, idle_entry, 0, &gEngineStateVar_195, 0);
    osStartThread(&gEngineStateVar_198);
}

void bootCheckStack(void) {
    OpaquePtr bottom_raw = &gEngineStateVar_196;
    OpaquePtr top_raw = &gEngineStateVar_197;
    JfgStackCanaryPair *bottom = bottom_raw;
    JfgStackCanaryPair *top = top_raw;
    u32 next_top_low = top->low + 1U;
    u32 next_bottom_low = bottom->low + 1U;

    top->high += (next_top_low == 0U) ? 1U : 0U;
    top->low = next_top_low;
    bottom->high += (next_bottom_low == 0U) ? 1U : 0U;
    bottom->low = next_bottom_low;
}

void boot_helper_1(BytePtr *sched_raw) {
    OpaquePtr sched_opaque = sched_raw;
    JfgScheduler *sched = sched_opaque;
    OpaquePtr cmd_q = &sched->cmd_queue;
    s32 msg = 0;

    while (1) {
        osRecvMesg(cmd_q, &msg, 1);

        switch (msg) {
            case JFG_SCHED_MSG_AUDIO_START:
                boot_helper_2(sched_raw);
                break;

            case JFG_SCHED_MSG_VI_RETRACE:
                boot_helper_7(sched_raw);
                gEngineDataVar_304 += 1;
                break;

            case JFG_SCHED_MSG_SP_DONE:
                boot_helper_8(sched_raw);
                break;

            case JFG_SCHED_MSG_DP_DONE:
                boot_helper_9(sched_raw);
                break;

            case JFG_SCHED_MSG_CLIENT_TICK: {
                JfgScClient *client;
                for (client = sched->client_list; client != NULL; client = client->next) {
                    osSendMesg(client->msg_q, &sched->retrace_msg, 0);
                }
                break;
            }

            default: {
                JfgScTask *task = (JfgScTask *)(intptr_t)msg;
                OpaquePtr task_opaque = task;
                JfgScTask *next_rsp = NULL;
                JfgScTask *next_rdp = NULL;
                s32 avail;

                boot_helper_11(sched_raw, task_opaque);
                avail = (((sched->cur_rsp_task == NULL) ? 1 : 0) << 1) |
                        ((sched->cur_rdp_task == NULL) ? 1 : 0);
                if (scScheduleTask(sched, &next_rsp, &next_rdp, avail) != avail) {
                    OpaquePtr next_rsp_raw = next_rsp;
                    OpaquePtr next_rdp_raw = next_rdp;
                    boot_helper_12(sched_raw, next_rsp_raw, next_rdp_raw);
                }
                break;
            }
        }
    }
}

void boot_helper_2(BytePtr *sched_raw) {
    OpaquePtr sched_opaque = sched_raw;
    JfgScheduler *sched = sched_opaque;
    JfgScTask *next_rsp = NULL;
    JfgScTask *next_rdp = NULL;
    s32 avail;

    if (sched->audio_list_head != NULL) {
        sched->do_audio = 1;
    }

    if ((sched->do_audio != 0) && (sched->cur_rsp_task != NULL)) {
        boot_helper_13(sched_raw);
        return;
    }

    avail = (((sched->cur_rsp_task == NULL) ? 1 : 0) << 1) |
            ((sched->cur_rdp_task == NULL) ? 1 : 0);
    if (scScheduleTask(sched, &next_rsp, &next_rdp, avail) != avail) {
        OpaquePtr next_rsp_raw = next_rsp;
        OpaquePtr next_rdp_raw = next_rdp;
        boot_helper_12(sched_raw, next_rsp_raw, next_rdp_raw);
    }
}

s32 * boot_helper_3(s32 task_id) {
    switch (task_id) {
        case JFG_CRASH_TASK_1:
            return &gEngineDataVar_796;
        case JFG_CRASH_TASK_2:
            return &gEngineDataVar_797;
        case JFG_CRASH_TASK_3:
            return &gEngineDataVar_798;
        case JFG_CRASH_TASK_4:
            return &gEngineDataVar_799;
        case JFG_CRASH_TASK_5:
            return &gEngineDataVar_800;
        case JFG_CRASH_TASK_6:
            return &gEngineDataVar_801;
        case JFG_CRASH_TASK_7: {
            /* TODO: gEngineDataVar_802 is typed as u32 in game_api.h; it is an s32* crash label entry. */
            OpaquePtr entry_raw = &gEngineDataVar_802;
            return entry_raw;
        }
        default:
            return &gEngineDataVar_803;
    }
}

void boot_helper_4(OpaquePtr task_raw) {
    (void)task_raw;
}

s32 * boot_helper_5(BytePtr *sched_raw, s32 cmd_count, s32 *dl_mid_raw, BytePtr *msg_q_raw, s32 dl_start_addr) {
    OpaquePtr sched_opaque = sched_raw;
    OpaquePtr dl_mid_opaque = dl_mid_raw;
    OpaquePtr msg_q_opaque = msg_q_raw;
    JfgScheduler *sched = sched_opaque;
    JfgGfxCommand *dl_mid = dl_mid_opaque;
    s32 *msg_q = msg_q_opaque;
    s32 msg = 0;

    while (1) {
        JfgGfxCommand saved_cmd0 = dl_mid[0];
        JfgGfxCommand saved_cmd1 = dl_mid[1];
        s32 vi_ticks = 0;
        s32 dp_done = 0;
        s32 step;

        dl_mid[0].word0 = JFG_GFX_RDPFULLSYNC;
        dl_mid[0].word1 = 0U;
        dl_mid[1].word0 = JFG_GFX_ENDDL;
        dl_mid[1].word1 = 0U;

        __osSpSetStatus(JFG_SP_CLEAR_INTR_STATUS);
        osDpSetStatus(JFG_DP_CLEAR_STATUS);
        osWritebackDCacheAll(0, NULL);
        osSpTaskLoad(&sched->cur_rsp_task->ostask, NULL);
        osSpTaskStartGo(&sched->cur_rsp_task->ostask);

        do {
            osRecvMesg(msg_q, &msg, 1);
            if (msg == JFG_SCHED_MSG_VI_RETRACE) {
                vi_ticks += 1;
            } else if (msg == JFG_SCHED_MSG_DP_DONE) {
                dp_done = 1;
            }
        } while ((vi_ticks < 10) && (dp_done == 0));

        dl_mid[0] = saved_cmd0;
        dl_mid[1] = saved_cmd1;

        if (cmd_count < 2) {
            if (((dl_mid[0].word0 >> 24) & 0xFFU) == JFG_GFX_CMD_DL) {
                u32 print_addr = (u32)(uintptr_t)(dl_mid - 0x28);
                JfgGfxCommand *print_ptr;
                OpaquePtr print_raw;
                u32 sub_dl_addr;
                JfgGfxCommand *sub_dl;
                s32 sub_count = 0;
                s32 mid_step;
                u32 sub_mid_addr;
                JfgGfxCommand *sub_mid;
                OpaquePtr sub_dl_raw;
                OpaquePtr sub_mid_raw;

                if (print_addr < 0x80000000U) {
                    print_addr += 0x80000000U;
                }
                if ((s32)print_addr < dl_start_addr) {
                    print_addr = (u32)dl_start_addr;
                }
                print_ptr = (JfgGfxCommand *)(uintptr_t)print_addr;
                print_raw = print_ptr;
                diRcpPrintDL(print_raw, (s32)(intptr_t)dl_mid, 0x50);

                sub_dl_addr = dl_mid[0].word1;
                if (sub_dl_addr < 0x80000000U) {
                    sub_dl_addr += 0x80000000U;
                }
                sub_dl = (JfgGfxCommand *)(uintptr_t)sub_dl_addr;
                while (((sub_dl[sub_count].word0 >> 24) & 0xFFU) != JFG_GFX_CMD_ENDDL) {
                    sub_count += 1;
                }

                mid_step = (sub_count + 1) / 2;
                sub_mid_addr = (u32)(uintptr_t)(sub_dl + mid_step);
                if (sub_mid_addr < 0x80000000U) {
                    sub_mid_addr += 0x80000000U;
                }
                sub_mid = (JfgGfxCommand *)(uintptr_t)sub_mid_addr;

                sub_dl_raw = sub_dl;
                sub_mid_raw = sub_mid;
                diRcpPrintDL(sub_dl_raw, (s32)(intptr_t)sub_mid, 0xA0);
                return boot_helper_5(sched_raw, mid_step, sub_mid_raw, msg_q_raw, (s32)(intptr_t)sub_dl);
            } else {
                OpaquePtr result_raw = dl_mid;
                return result_raw;
            }
        }

        step = (cmd_count + 1) / 2;
        cmd_count = step;
        if (dp_done != 0) {
            dl_mid += step;
        } else {
            dl_mid -= step;
        }
    }
}

s32 * boot_helper_6(BytePtr *sched_raw, s32 *out_sp_a, s32 *out_sp_b, s32 *out_sp_c, s32 *out_dp_a, s32 *out_dp_b, s32 *out_dp_c) {
    OpaquePtr sched_opaque = sched_raw;
    JfgScheduler *sched = sched_opaque;
    JfgScTask *task = sched->cur_rsp_task;
    u32 half_cmds = task->ostask.data_size >> 1;
    JfgGfxCommand *mid_dl = task->ostask.data_ptr + half_cmds;
    s32 dbg_queue[6];
    s32 dbg_msgs[8];
    OpaquePtr dbg_q_raw = dbg_queue;
    OpaquePtr cmd_q_raw = &sched->cmd_queue;
    OpaquePtr mid_dl_raw = mid_dl;
    OpaquePtr fault_raw;
    JfgGfxCommand *fault_dl;
    s32 sp_a = 0;
    s32 sp_b = 0;
    s32 sp_c = 0;
    s32 dp_a = 0;
    s32 dp_b = 0;
    s32 dp_c = 0;
    u32 print_addr;
    s32 start_addr;
    JfgGfxCommand *print_ptr;
    OpaquePtr print_raw;

    osCreateMesgQueue(dbg_queue, dbg_msgs, 8);
    osSetEventMesg(JFG_OS_EVENT_SP, dbg_queue, JFG_SCHED_MSG_SP_DONE);
    osSetEventMesg(JFG_OS_EVENT_DP, dbg_queue, JFG_SCHED_MSG_DP_DONE);
    osViSetEvent(dbg_q_raw, JFG_SCHED_MSG_VI_RETRACE, 1);

    fault_raw = boot_helper_5(
        sched_raw,
        (s32)half_cmds,
        mid_dl_raw,
        dbg_q_raw,
        (s32)(intptr_t)task->ostask.data_ptr
    );
    fault_dl = fault_raw;

    osSetEventMesg(JFG_OS_EVENT_SP, cmd_q_raw, JFG_SCHED_MSG_SP_DONE);
    osSetEventMesg(JFG_OS_EVENT_DP, cmd_q_raw, JFG_SCHED_MSG_DP_DONE);
    osViSetEvent(cmd_q_raw, JFG_SCHED_MSG_VI_RETRACE, 1);

    *out_dp_a = 0;
    *out_sp_a = 0;
    diRcpTraceGetInfo((u32)(uintptr_t)fault_dl, &sp_a, &sp_b, &sp_c, &dp_a, &dp_b, &dp_c);

    if (sp_a != 0) {
        *out_sp_a = sp_a;
        *out_sp_b = sp_b;
        *out_sp_c = sp_c;
    }
    if (dp_a != 0) {
        *out_dp_a = dp_a;
        *out_dp_b = dp_b;
        *out_dp_c = dp_c;
    }

    print_addr = (u32)(uintptr_t)(fault_dl - 0x28);
    if (print_addr < 0x80000000U) {
        print_addr += 0x80000000U;
    }
    start_addr = (s32)(intptr_t)task->ostask.data_ptr;
    if ((s32)print_addr < start_addr) {
        print_addr = (u32)start_addr;
    }
    print_ptr = (JfgGfxCommand *)(uintptr_t)print_addr;
    print_raw = print_ptr;
    diRcpPrintDL(print_raw, (s32)(intptr_t)fault_dl, 0x50);

    return fault_raw;
}

void boot_helper_7(BytePtr *sched_raw) {
    OpaquePtr sched_opaque = sched_raw;
    JfgScheduler *sched = sched_opaque;
    s32 *rsp_fault_dl = NULL;
    s32 *rdp_fault_dl = NULL;
    s32 clear_rsp = 0;
    u8 clear_rdp = 0U;
    JfgScTask *rsp_task;
    JfgScTask *rdp_task;
    JfgScTask *pending_task;
    JfgScClient *client;
    s32 msg = 0;
    JfgScTask *next_rsp = NULL;
    JfgScTask *next_rdp = NULL;
    s32 avail;
    u32 next_frames_low;

    if (sched->cur_rsp_task != NULL) {
        gEngineDataVar_301 += 1;
    }
    if (sched->cur_rdp_task != NULL) {
        gEngineDataVar_302 += 1;
    }

    rsp_task = sched->cur_rsp_task;
    if ((gEngineDataVar_301 >= 11) && (rsp_task != NULL)) {
        if (gEngineStateVar_322 != 0) {
            s32 sp_a = 0;
            s32 sp_b = 0;
            s32 sp_c = 0;
            s32 dp_a = 0;
            s32 dp_b = 0;
            s32 dp_c = 0;

            boot_helper_3(rsp_task->task_id);
            boot_helper_4(rsp_task);
            if (sched->cur_rsp_task->ostask.type == JFG_SC_TASK_TYPE_GFX) {
                rsp_fault_dl = boot_helper_6(sched_raw, &sp_a, &sp_b, &sp_c, &dp_a, &dp_b, &dp_c);
            }
            gEngineStateVar_322 = 0;
        }
        gEngineDataVar_301 = 0;
        clear_rsp = 1;
        __osSpSetStatus(JFG_SP_CLEAR_INTR_STATUS);
    } else if (rsp_task != NULL) {
        gEngineStateVar_322 = 1;
    }

    rdp_task = sched->cur_rdp_task;
    if ((gEngineDataVar_302 >= 11) && (rdp_task != NULL)) {
        if (rdp_task->msg_mode == 0) {
            osSendMesg(rdp_task->msg_q, &gEngineDataVar_300, 1);
        }
        if (gEngineStateVar_323 != 0) {
            s32 sp_a = 0;
            s32 sp_b = 0;
            s32 sp_c = 0;
            s32 dp_a = 0;
            s32 dp_b = 0;
            s32 dp_c = 0;

            boot_helper_3(sched->cur_rdp_task->task_id);
            boot_helper_4(sched->cur_rdp_task);
            if (sched->cur_rdp_task->ostask.type == JFG_SC_TASK_TYPE_GFX) {
                rdp_fault_dl = boot_helper_6(sched_raw, &sp_a, &sp_b, &sp_c, &dp_a, &dp_b, &dp_c);
            }
            gEngineStateVar_323 = 0;
        }
        clear_rdp = 1U;
        sched->cur_rdp_frames = 0U;
        gEngineDataVar_302 = 0;
        __osSpSetStatus(JFG_SP_CLEAR_INTR_STATUS);
        osDpSetStatus(JFG_DP_CLEAR_STATUS);
    } else if (rdp_task != NULL) {
        gEngineStateVar_323 = 1;
    }

    if ((rsp_fault_dl != NULL) || (rdp_fault_dl != NULL)) {
        s32 dbg_queue[6];
        s32 dbg_msgs[8];
        OpaquePtr dbg_q_raw = dbg_queue;
        JfgScTask *active_task;
        OpaquePtr data_ptr_raw;
        BytePtr dl_cursor;
        OpaquePtr cur_screen_raw = currentScreen;
        BytePtr cur_screen_bytes = cur_screen_raw;
        OpaquePtr fmt_805 = &gEngineDataVar_805;
        OpaquePtr fmt_806 = &gEngineDataVar_806;
        OpaquePtr fmt_807 = &gEngineDataVar_807;
        OpaquePtr fmt_808 = &gEngineDataVar_808;
        OpaquePtr fmt_809 = &gEngineDataVar_809;
        OpaquePtr fmt_810 = &gEngineDataVar_810;
        OpaquePtr fmt_811 = &gEngineDataVar_811;
        s32 y_pos = 0x6E;
        s32 final_y;
        OpaquePtr fullsync_raw;
        JfgGfxCommand *fullsync_cmd;

        osCreateMesgQueue(dbg_queue, dbg_msgs, 8);
        osSetEventMesg(JFG_OS_EVENT_SP, dbg_queue, JFG_SCHED_MSG_SP_DONE);
        osSetEventMesg(JFG_OS_EVENT_DP, dbg_queue, JFG_SCHED_MSG_DP_DONE);
        osViSetEvent(dbg_q_raw, JFG_SCHED_MSG_VI_RETRACE, 1);

        active_task = (sched->cur_rsp_task != NULL) ? sched->cur_rsp_task : sched->cur_rdp_task;
        data_ptr_raw = active_task->ostask.data_ptr;
        dl_cursor = data_ptr_raw;

        segSetBase(&dl_cursor, 0, 0);
        segSetBase(&dl_cursor, 1, (s32)(intptr_t)otherScreen);
        segSetBase(&dl_cursor, 2, (s32)(intptr_t)otherZbuf);
        segSetBase(&dl_cursor, 4, (s32)(intptr_t)(cur_screen_bytes - 0x500));

        if (rsp_fault_dl != NULL) {
            diPrintfSetXY(0x1E, 0x1E);
            diPrintf(fmt_805, (s32)(intptr_t)rsp_fault_dl, 0, 0);
        }
        if (rdp_fault_dl != NULL) {
            diPrintfSetXY(0x1E, 0x46);
            diPrintf(fmt_806, (s32)(intptr_t)rdp_fault_dl, 0, 0);
        }
        if (gEngineDataVar_231 != 0U) {
            diPrintfSetXY(0x1E, 0x6E);
            diPrintf(fmt_807, 0, 0, 0);
            y_pos = 0x78;
        }
        if (gEngineDataVar_232 != 0U) {
            diPrintfSetXY(0x1E, (s8)y_pos);
            diPrintf(fmt_808, 0, 0, 0);
            y_pos += 0xA;
        }
        if (gEngineDataVar_233 != 0U) {
            diPrintfSetXY(0x1E, (s8)y_pos);
            diPrintf(fmt_809, 0, 0, 0);
            y_pos += 0xA;
        }
        final_y = y_pos + 0xA;
        if (gEngineDataVar_234 != 0U) {
            diPrintfSetXY(0x1E, (s8)y_pos);
            diPrintf(fmt_810, 0, 0, 0);
            final_y = y_pos + 0x14;
        }

        diPrintfSetXY(0x1E, (s8)final_y);
        diPrintf(fmt_811, (s32)(intptr_t)&gEngineDataVar_804, 0, 0);
        diPrintfAll(&dl_cursor);

        __osSpSetStatus(JFG_SP_CLEAR_INTR_STATUS);
        osDpSetStatus(JFG_DP_CLEAR_STATUS);

        fullsync_raw = dl_cursor;
        fullsync_cmd = fullsync_raw;
        fullsync_cmd[0].word0 = JFG_GFX_RDPFULLSYNC;
        fullsync_cmd[0].word1 = 0U;
        fullsync_cmd[1].word0 = JFG_GFX_ENDDL;
        fullsync_cmd[1].word1 = 0U;
        dl_cursor += 2U * sizeof(JfgGfxCommand);

        osWritebackDCacheAll(0, NULL);
        osSpTaskLoad(&active_task->ostask, NULL);
        osSpTaskStartGo(&active_task->ostask);

        while (1) {
        }
    }

    if (clear_rsp != 0) {
        sched->cur_rsp_task = NULL;
    }
    if (clear_rdp != 0U) {
        sched->cur_rdp_task = NULL;
    }

    {
        OpaquePtr intr_q = &sched->interrupt_queue;
        while (osRecvMesg(intr_q, &msg, 0) != -1) {
            JfgScTask *queued_task = (JfgScTask *)(intptr_t)msg;
            OpaquePtr queued_opaque = queued_task;
            boot_helper_11(sched_raw, queued_opaque);
        }
    }

    avail = (((sched->cur_rsp_task == NULL) ? 1 : 0) << 1) |
            ((sched->cur_rdp_task == NULL) ? 1 : 0);
    if (scScheduleTask(sched, &next_rsp, &next_rdp, avail) != avail) {
        OpaquePtr next_rsp_raw = next_rsp;
        OpaquePtr next_rdp_raw = next_rdp;
        boot_helper_12(sched_raw, next_rsp_raw, next_rdp_raw);
    }

    next_frames_low = (u32)gEngineDataVar_306 + 1U;
    gEngineDataVar_305 += (next_frames_low == 0U) ? 1 : 0;
    gEngineDataVar_306 = (s32)next_frames_low;

    pending_task = sched->pending_notify_task;
    sched->cur_rdp_frames += 1U;
    if ((pending_task != NULL) && (sched->cur_rdp_frames >= 2U)) {
        if (pending_task->msg_q != 0) {
            OpaquePtr default_msg = &gEngineDataVar_299;
            OpaquePtr notify_msg = ((pending_task->msg_mode != 0) || (pending_task->msg != NULL))
                ? pending_task->msg
                : default_msg;
            osSendMesg(pending_task->msg_q, notify_msg, 1);
        }
        sched->cur_rdp_frames = 0U;
        sched->pending_notify_task = NULL;
    }

    for (client = sched->client_list; client != NULL; client = client->next) {
        if (client->type == 1U) {
            gEngineDataVar_303 -= 1;
            if (gEngineDataVar_303 <= 0) {
                osSendMesg(client->msg_q, sched_raw, 0);
                if (sched->audio_list_head != NULL) {
                    boot_helper_2(sched_raw);
                }
                gEngineDataVar_303 = (s8)amAudioMgrGetNextFrameCount();
            }
        } else if (client->type == 2U) {
            osSendMesg(client->msg_q, sched_raw, 0);
        }
    }
}

void boot_helper_8(BytePtr *sched_raw) {
    OpaquePtr sched_opaque = sched_raw;
    JfgScheduler *sched = sched_opaque;
    JfgScTask *task = sched->cur_rsp_task;
    JfgScTask *next_rsp = NULL;
    JfgScTask *next_rdp = NULL;
    s32 avail;

    sched->cur_rsp_task = NULL;
    if ((task->state & JFG_SC_STATE_YIELDING) != 0U) {
        if (osSpTaskYielded(&task->ostask, task) != 0) {
            task->state |= JFG_SC_STATE_YIELDED;
            if ((task->flags & 7U) == (u32)JFG_SC_MODE_PARALLEL) {
                task->next = sched->gfx_list_head;
                sched->gfx_list_head = task;
                if (sched->gfx_list_tail == NULL) {
                    sched->gfx_list_tail = task;
                }
            }
        } else {
            task->state &= ~JFG_SC_STATE_SP_BUSY;
        }
    } else {
        task->state &= ~JFG_SC_STATE_SP_BUSY;
        boot_helper_10(sched_raw, task);
    }

    avail = (((sched->cur_rsp_task == NULL) ? 1 : 0) << 1) |
            ((sched->cur_rdp_task == NULL) ? 1 : 0);
    if (scScheduleTask(sched, &next_rsp, &next_rdp, avail) != avail) {
        OpaquePtr next_rsp_raw = next_rsp;
        OpaquePtr next_rdp_raw = next_rdp;
        boot_helper_12(sched_raw, next_rsp_raw, next_rdp_raw);
    }
}
