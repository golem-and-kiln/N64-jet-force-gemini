/* RCP scheduler queue, task completion/yield/dispatch, and display-list segment base helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave1_pilot_b05.h"

void scHandleRDP(BytePtr *sched_raw) {
    OpaquePtr sched_opaque = sched_raw;
    JfgScheduler *sched = sched_opaque;
    JfgScTask *task = sched->cur_rdp_task;
    JfgScTask *next_rsp = NULL;
    JfgScTask *next_rdp = NULL;
    s32 avail;

    sched->cur_rdp_task = NULL;
    task->state &= ~JFG_SC_STATE_DP_BUSY;
    scNotifyTaskDone(sched_raw, task);

    avail = (((sched->cur_rsp_task == NULL) ? 1 : 0) << 1) |
            ((sched->cur_rdp_task == NULL) ? 1 : 0);
    if (scScheduleTask(sched, &next_rsp, &next_rdp, avail) != avail) {
        OpaquePtr next_rsp_raw = next_rsp;
        OpaquePtr next_rdp_raw = next_rdp;
        scExecuteTasks(sched_raw, next_rsp_raw, next_rdp_raw);
    }
}

s32 * __scTaskReady(s32 *task_raw) {
    if (task_raw != NULL) {
        s32 cur_fb = osViGetCurrentFramebuffer();
        if (osViGetNextFramebuffer() != cur_fb) {
            return NULL;
        }
        return task_raw;
    }
    return NULL;
}

s32 scNotifyTaskDone(BytePtr *sched_raw, OpaquePtr task_raw) {
    OpaquePtr sched_opaque = sched_raw;
    JfgScheduler *sched = sched_opaque;
    JfgScTask *task = task_raw;

    if ((task->state & (JFG_SC_STATE_DP_BUSY | JFG_SC_STATE_SP_BUSY)) != 0U) {
        return 0;
    }

    if (task->msg_q != 0) {
        OpaquePtr default_msg = &gScDefaultDoneMsg;
        OpaquePtr notify_msg = ((task->msg_mode != 0) || (task->msg != NULL)) ? task->msg : default_msg;

        if ((task->flags & JFG_SC_FLAG_DEFER_NOTIFY) != 0U) {
            if (sched->cur_rdp_frames < 2U) {
                sched->pending_notify_task = task;
                return 1;
            }
            osSendMesg(task->msg_q, notify_msg, 1);
            sched->cur_rdp_frames = 0U;
            return 1;
        }
        osSendMesg(task->msg_q, notify_msg, 1);
    }

    return 1;
}

void scAppendTask(BytePtr *sched_raw, s32 *task_raw) {
    OpaquePtr sched_opaque = sched_raw;
    OpaquePtr task_opaque = task_raw;
    JfgScheduler *sched = sched_opaque;
    JfgScTask *task = task_opaque;

    if (task->ostask.type == JFG_SC_TASK_TYPE_AUDIO) {
        if (sched->audio_list_tail != NULL) {
            sched->audio_list_tail->next = task;
        } else {
            sched->audio_list_head = task;
        }
        sched->audio_list_tail = task;
    } else {
        if (sched->gfx_list_tail != NULL) {
            sched->gfx_list_tail->next = task;
        } else {
            sched->gfx_list_head = task;
        }
        sched->gfx_list_tail = task;
    }

    task->next = NULL;
    task->state = task->flags & (JFG_SC_STATE_DP_BUSY | JFG_SC_STATE_SP_BUSY);
}

void scExecuteTasks(BytePtr *sched_raw, s32 *sp_task_raw, s32 *dp_task_raw) {
    OpaquePtr sched_opaque = sched_raw;
    OpaquePtr sp_opaque = sp_task_raw;
    OpaquePtr dp_opaque = dp_task_raw;
    JfgScheduler *sched = sched_opaque;
    JfgScTask *sp_task = sp_opaque;
    JfgScTask *dp_task = dp_opaque;

    if (sp_task != NULL) {
        if (sp_task->ostask.type == JFG_SC_TASK_TYPE_AUDIO) {
            osWritebackDCacheAll(0, NULL);
        }
        sp_task->state &= ~(JFG_SC_STATE_YIELDING | JFG_SC_STATE_YIELDED);
        osSpTaskLoad(&sp_task->ostask, sp_task_raw);
        osSpTaskStartGo(&sp_task->ostask);
        gScSpWatchdogTicks = 0;
        gScDpWatchdogTicks = 0;
        sched->cur_rsp_task = sp_task;
        if (sp_task == dp_task) {
            sched->cur_rdp_task = dp_task;
        }
    }

    if ((dp_task != NULL) && (dp_task != sp_task)) {
        JfgScFbInfo *fb_info = dp_task->ostask.fb_info;
        osDpSetNextBuffer(dp_task->ostask.framebuffer, sp_task_raw, fb_info->width, fb_info->height);
        sched->cur_rdp_task = dp_task;
    }
}

void scYieldGfxTask(BytePtr *sched_raw) {
    OpaquePtr sched_opaque = sched_raw;
    JfgScheduler *sched = sched_opaque;
    JfgScTask *task = sched->cur_rsp_task;

    if (task->ostask.type == JFG_SC_TASK_TYPE_GFX) {
        task->state |= JFG_SC_STATE_YIELDING;
        /* TODO: osGetTime returns 64-bit OSTime ($v0:$v1) in binary; game_api.h types return as u32. */
        gScYieldTimestampLow = osGetTime();
        gScYieldTimestampHigh = 0U;
        osSpTaskYield();
    }
}

s32 scScheduleTask(JfgScheduler *sched, JfgScTask **out_rsp, JfgScTask **out_rdp, s32 avail_mask) {
    s32 avail = avail_mask;

    while (1) {
        JfgScTask *gfx_head = sched->gfx_list_head;
        JfgScTask *aud_head = sched->audio_list_head;
        s32 next_avail = avail;

        if ((sched->do_audio != 0) && ((avail & JFG_SC_AVAIL_RSP) != 0)) {
            if ((gfx_head != NULL) && ((gfx_head->flags & JFG_SC_FLAG_PRIORITY) != 0U)) {
                *out_rsp = gfx_head;
            } else {
                *out_rsp = aud_head;
                sched->do_audio = 0;
                sched->audio_list_head = aud_head->next;
                if (sched->audio_list_head == NULL) {
                    sched->audio_list_tail = NULL;
                }
            }
            next_avail = avail & ~JFG_SC_AVAIL_RSP;
            if (next_avail == avail) {
                return next_avail;
            }
            avail = next_avail;
            continue;
        }

        {
            OpaquePtr gfx_head_opaque = gfx_head;
            if (__scTaskReady(gfx_head_opaque) != NULL) {
                JfgScTaskMode task_mode = (JfgScTaskMode)(gfx_head->flags & 7U);
                switch (task_mode) {
                    case JFG_SC_MODE_RDP:
                    case JFG_SC_MODE_4:
                    case JFG_SC_MODE_5:
                        break;

                    case JFG_SC_MODE_PARALLEL:
                        if ((gfx_head->state & JFG_SC_STATE_YIELDED) != 0U) {
                            if ((avail & JFG_SC_AVAIL_RSP) != 0) {
                                *out_rsp = gfx_head;
                                next_avail = avail & ~JFG_SC_AVAIL_RSP;
                                if ((gfx_head->state & JFG_SC_STATE_DP_BUSY) != 0U) {
                                    *out_rdp = gfx_head;
                                    next_avail &= ~JFG_SC_AVAIL_RDP;
                                }
                                sched->gfx_list_head = gfx_head->next;
                                if (sched->gfx_list_head == NULL) {
                                    sched->gfx_list_tail = NULL;
                                }
                            }
                        } else if (avail == JFG_SC_AVAIL_BOTH) {
                            *out_rdp = gfx_head;
                            *out_rsp = gfx_head;
                            next_avail = avail & ~JFG_SC_AVAIL_BOTH;
                            sched->gfx_list_head = gfx_head->next;
                            if (sched->gfx_list_head == NULL) {
                                sched->gfx_list_tail = NULL;
                            }
                        }
                        break;

                    case JFG_SC_MODE_RSP:
                    case JFG_SC_MODE_6:
                    case JFG_SC_MODE_7:
                        if (((gfx_head->state & JFG_SC_STATE_SP_BUSY) != 0U) && ((avail & JFG_SC_AVAIL_RSP) != 0)) {
                            *out_rsp = gfx_head;
                            next_avail = avail & ~JFG_SC_AVAIL_RSP;
                        }
                        if (((gfx_head->state & JFG_SC_STATE_DP_BUSY) != 0U) && ((next_avail & JFG_SC_AVAIL_RDP) != 0)) {
                            *out_rdp = gfx_head;
                            next_avail &= ~JFG_SC_AVAIL_RDP;
                            sched->gfx_list_head = gfx_head->next;
                            if (sched->gfx_list_head == NULL) {
                                sched->gfx_list_tail = NULL;
                            }
                        }
                        break;

                    default:
                        break;
                }
            }
        }

        if (next_avail == avail) {
            return next_avail;
        }
        avail = next_avail;
    }
}

s32 scScheduleTaskAbi(BytePtr *sched_raw, s32 out_rsp_addr, BytePtr *out_rdp_raw, BytePtr *avail_raw) {
    /* TODO: game_api.h swaps (out_rsp, out_rdp, avail_mask) parameters; callers use scScheduleTask. */
    (void)sched_raw;
    (void)out_rsp_addr;
    (void)out_rdp_raw;
    (void)avail_raw;
    return 0;
}

void segSetBase(BytePtr *dl_cursor, s32 seg_id, s32 seg_addr) {
    OpaquePtr cmd_raw = *dl_cursor;
    JfgGfxCommand *cmd = cmd_raw;

    *dl_cursor += sizeof(JfgGfxCommand);
    cmd->word0 = JFG_GFX_MOVEWORD_SEGMENT | ((((u32)seg_id * 4U) & 0xFFFFU) << 8);
    cmd->word1 = (u32)seg_addr + 0x80000000U;
}
