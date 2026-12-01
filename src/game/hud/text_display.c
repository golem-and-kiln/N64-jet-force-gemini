/* Display-list field formatters and N64 CPU fault / breakpoint monitor thread. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b13.h"

s32 hud_helper_22(s32 dl_cmd_addr) {
    (void)dl_cmd_addr;
    return JFG_DL_PRINT_CMD_STRIDE;
}

s32 hud_helper_23(void) {
    s32 cmd_words[2] = {0, 0};
    s32 op = 0;
    s32 moveword_index = 0;
    s32 low8 = 0;
    s32 word1 = 0;
    u8 text_buf[64];

    hud_helper_11(cmd_words, &op, &moveword_index, &low8, &word1);
    switch (moveword_index) {
    case JFG_MW_NUMLIGHT:
    case JFG_MW_CLIP:
    case JFG_MW_SEGMENT:
    case JFG_MW_FOG:
    case JFG_MW_LIGHTCOL:
    case JFG_MW_POINTS:
        break;
    default:
        Jfg_FormatBuffer(text_buf, &gEngineDataVar_907, moveword_index);
        break;
    }

    return JFG_DL_PRINT_CMD_STRIDE;
}

s32 hud_helper_24(s32 dl_cmd_addr, s32 label_addr) {
    u8 text_buf[80];

    (void)dl_cmd_addr;
    Jfg_FormatBuffer(text_buf, &gEngineDataVar_908, label_addr);
    return JFG_DL_PRINT_CMD_STRIDE;
}

s32 hud_helper_25(OpaquePtr dl_cmd_raw, s32 label_addr) {
    JfgGfxCommand *cmd = dl_cmd_raw;
    u32 shift = (cmd->word0 >> 8) & 0xFFU;
    u32 mode_word = cmd->word1;
    u8 text_buf[80];

    Jfg_FormatBuffer(text_buf, &gEngineDataVar_909, label_addr);

    if (shift == JFG_MDSFT_RENDERMODE) {
        u32 rm = mode_word & 0xFFFFU;
        if ((rm != 0U) &&
            (rm != 0x2078U) && (rm != 0x2038U) && (rm != 0x49D8U) && (rm != 0x2D58U) &&
            (rm != 0x2D18U) && (rm != 0x4DD8U) && (rm != 0x2478U) && (rm != 0x45D8U) &&
            (rm != 0x7858U) && (rm != 0x7F58U) && (rm != 0x3078U) && (rm != 0x3478U) &&
            (rm != 0x2278U) && (rm != 0x007BU) && (rm != 0x2048U) && (rm != 0x2008U) &&
            (rm != 0x41C8U) && (rm != 0x7048U) && (rm != 0x7248U) && (rm != 0x3048U) &&
            (rm != 0x2248U) && (rm != 0x004BU) && (rm != 0x2230U) && (rm != 0x4A50U) &&
            (rm != 0x2E10U) && (rm != 0x4E50U) && (rm != 0x4B50U) && (rm != 0x4F50U) &&
            (rm != 0x0233U) && (rm != 0x4000U) && (rm != 0x4240U) && (rm != 0x7008U) &&
            (rm != 0x4340U) && (rm != 0x4203U) && (rm != 0x4040U)) {
            u32 cycle_type = (rm >> 8) & 3U;
            u32 zmode = (rm >> 10) & 3U;
            (void)cycle_type;
            (void)zmode;
        }
    }

    return JFG_DL_PRINT_CMD_STRIDE;
}

s32 hud_helper_26(OpaquePtr dl_cmd_raw, s32 label_addr, s32 flags_table_addr) {
    JfgGfxCommand *cmd = dl_cmd_raw;
    u32 geom_flags = cmd->word1;
    s32 is_first = 1;
    u32 bit;
    u8 text_buf[80];

    (void)flags_table_addr;
    Jfg_FormatBuffer(text_buf, &gEngineDataVar_910, label_addr, (s32)geom_flags);

    for (bit = 1U; bit < JFG_GEOM_MODE_BIT_LIMIT; bit <<= 1U) {
        if ((geom_flags & bit) != 0U) {
            if (is_first != 0) {
                is_first = 0;
            }
        }
    }

    return JFG_DL_PRINT_CMD_STRIDE;
}

void diCpuTraceInit(void) {
    OpaquePtr thread_entry = hud_helper_27;

    osCreateThread(
        &gEngineStateVar_497,
        JFG_CPU_TRACE_THREAD_ID,
        thread_entry,
        0,
        &gEngineStateVar_497,
        JFG_CPU_TRACE_THREAD_PRIORITY
    );
    osStartThread(&gEngineStateVar_497);
}

void hud_helper_27(s32 thread_arg) {
    s32 pending_events = 0;

    (void)thread_arg;
    osCreateMesgQueue(&gEngineStateVar_498, &gEngineStateVar_499, JFG_CPU_TRACE_QUEUE_CAPACITY);
    osSetEventMesg(JFG_CPU_TRACE_EVENT_FAULT, &gEngineStateVar_498, JFG_CPU_TRACE_MSG_FAULT);
    osSetEventMesg(JFG_CPU_TRACE_EVENT_BREAK, &gEngineStateVar_498, JFG_CPU_TRACE_MSG_BREAK);
    osCreatePiManager(
        JFG_CPU_TRACE_PI_PRIORITY,
        &gEngineStateVar_501,
        &gEngineStateVar_500,
        JFG_CPU_TRACE_QUEUE_CAPACITY
    );

    for (;;) {
        do {
            s32 msg = 0;

            osRecvMesg(&gEngineStateVar_498, &msg, 1);
            pending_events |= msg;
        } while ((pending_events & (JFG_CPU_TRACE_MSG_FAULT | JFG_CPU_TRACE_MSG_BREAK)) == 0);

        pending_events &= ~JFG_CPU_TRACE_MSG_FAULT;
        hud_helper_28();
        hud_helper_30();
    }
}

void hud_helper_28(void) {
    JfgOsThread *thread = jfgOsGetActiveThreadQueue();

    while (thread->priority != -1) {
        if ((thread->priority > 0) && (thread->priority < JFG_CPU_TRACE_MAX_THREAD_PRI)) {
            osStopThread(jfgOsThreadAsS32Ptr(thread));
        }
        thread = thread->tlnext;
    }
}

void hud_helper_29(s32 *thread_raw) {
    OpaquePtr thread_opaque = thread_raw;
    JfgOsThread *thread = thread_opaque;
    s32 *fault_sp = thread->fault_sp;

    gDebugPrintBuffer = gEngineDataVar_407;
    gDebugPrintCursor = gEngineDataVar_405;
    gDebugPrintLineCount = gEngineDataVar_406;

    Jfg_Bcopy(thread, jfgFaultDumpThreadPtr(), JFG_FAULT_DUMP_THREAD_BYTES);
    Jfg_Bcopy(fault_sp, jfgFaultDumpStackPtr(), JFG_FAULT_DUMP_STACK_BYTES);
    gEngineStateVar_502 = fault_sp;
    Jfg_Bcopy(fault_sp, &gEngineStateVar_503, JFG_FAULT_DUMP_STACK_BYTES);

    jfgPackWriteFaultDump(&gEngineDataVar_915, &gEngineDataVar_916, jfgFaultDumpAlignedSize());
}

void hud_helper_30(void) {
    JfgOsThread *thread = jfgOsGetActiveThreadQueue();

    while (thread->priority != -1) {
        if (thread->priority > 0) {
            u16 flags = thread->flags;

            if (((flags & JFG_OS_FLAG_FAULT) != 0U) || ((flags & JFG_OS_FLAG_CPU_BREAK) != 0U)) {
                break;
            }
        }
        thread = thread->tlnext;
    }

    if (thread->priority != -1) {
        hud_helper_29(jfgOsThreadAsS32Ptr(thread));
    }
    hud_helper_31(jfgOsThreadAsS32Ptr(thread));
}
