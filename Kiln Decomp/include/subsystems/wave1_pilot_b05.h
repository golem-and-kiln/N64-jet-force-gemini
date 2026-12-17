#ifndef SUBSYSTEMS_WAVE1_PILOT_B05_H
#define SUBSYSTEMS_WAVE1_PILOT_B05_H

#include <stddef.h>
#include "common.h"
#include "types/render.h"

#define JFG_GFX_RDPFULLSYNC        0xE9000000U
#define JFG_GFX_ENDDL              0xB8000000U
#define JFG_GFX_MOVEWORD_SEGMENT   0xBC000006U
#define JFG_GFX_CMD_DL             0x06U
#define JFG_GFX_CMD_ENDDL          0xB8U

#define JFG_SP_CLEAR_INTR_STATUS   0x00AAAA82
#define JFG_DP_CLEAR_STATUS        0x000001D6

#define JFG_OS_EVENT_SP            4
#define JFG_OS_EVENT_DP            9

#define JFG_SC_TASK_TYPE_GFX       1
#define JFG_SC_TASK_TYPE_AUDIO     2

#define JFG_SC_STATE_DP_BUSY       0x01U
#define JFG_SC_STATE_SP_BUSY       0x02U
#define JFG_SC_STATE_YIELDING      0x10U
#define JFG_SC_STATE_YIELDED       0x20U

#define JFG_SC_FLAG_PRIORITY       0x10U
#define JFG_SC_FLAG_DEFER_NOTIFY   0x20U

#define JFG_SC_AVAIL_RDP           0x01
#define JFG_SC_AVAIL_RSP           0x02
#define JFG_SC_AVAIL_BOTH          0x03

/* Number of consecutive 60 Hz VI retraces (~183 ms) before the RCP watchdog declares a crash. */
#define JFG_SC_WATCHDOG_TIMEOUT_VIS 11

typedef enum JfgSchedMsgId {
    JFG_SCHED_MSG_AUDIO_START = 0x63,
    JFG_SCHED_MSG_VI_RETRACE  = 0x29A,
    JFG_SCHED_MSG_SP_DONE     = 0x29B,
    JFG_SCHED_MSG_DP_DONE     = 0x29C,
    JFG_SCHED_MSG_CLIENT_TICK = 0x29D
} JfgSchedMsgId;

typedef enum JfgScTaskMode {
    JFG_SC_MODE_RDP      = 1,
    JFG_SC_MODE_RSP      = 2,
    JFG_SC_MODE_PARALLEL = 3,
    JFG_SC_MODE_4        = 4,
    JFG_SC_MODE_5        = 5,
    JFG_SC_MODE_6        = 6,
    JFG_SC_MODE_7        = 7
} JfgScTaskMode;

typedef enum JfgCrashTaskId {
    JFG_CRASH_TASK_AUDIO    = 1, /* "(Audio task)" */
    JFG_CRASH_TASK_GAME     = 2, /* "(Game task)" */
    JFG_CRASH_TASK_DI       = 3, /* "(DI task)\n" */
    JFG_CRASH_TASK_DI_BENCH = 4, /* "(DI benchmark test)\n" */
    JFG_CRASH_TASK_CLONE    = 5, /* "(Clone task)\n" */
    JFG_CRASH_TASK_REFRACT  = 6, /* "(Refract task)\n" */
    JFG_CRASH_TASK_BLUR     = 7  /* "(Blur task)\n" */
} JfgCrashTaskId;

/* 64-bit canary word pair checked at both ends of the main thread stack. */
typedef struct JfgStackCanaryPair {
    u32 high;
    u32 low;
} JfgStackCanaryPair;
STATIC_ASSERT(sizeof(JfgStackCanaryPair) == 8, "JfgStackCanaryPair must be 8 bytes");

/* Framebuffer dimension/stride descriptor attached to a scheduler RDP task. */
typedef struct JfgScFbInfo {
    s32 width;
    s32 height;
} JfgScFbInfo;
STATIC_ASSERT(sizeof(JfgScFbInfo) == 8, "JfgScFbInfo must be 8 bytes");

/* Scheduler message buffer passed to registered clients. */
typedef struct JfgScMsg {
    s16 type;
    u8 body[0x1E];
} JfgScMsg;
STATIC_ASSERT(sizeof(JfgScMsg) == 0x20, "JfgScMsg must be 32 bytes");

/* Registered scheduler client node (audio or video/retrace consumer). */
typedef struct JfgScClient {
    u8 type;
    u8 reserved_01[3];
    struct JfgScClient *next;
    s32 msg_q;
} JfgScClient;

/* Embedded OSTask payload starting at offset 0x10 within JfgScTask. */
typedef struct JfgOsTask {
    s32 type;
    u32 flags;
    u32 ucode_words[8];
    s32 framebuffer;
    JfgScFbInfo *fb_info;
    JfgGfxCommand *data_ptr;
    u32 data_size;
    u32 yield_words[2];
} JfgOsTask;

/* Rareware-customized libultra OSScTask node. */
typedef struct JfgScTask {
    struct JfgScTask *next;       /* 0x00 */
    u32 state;                    /* 0x04 */
    u32 flags;                    /* 0x08 */
    u32 reserved_0C;              /* 0x0C */
    JfgOsTask ostask;             /* 0x10..0x4F */
    s32 msg_q;                    /* 0x50 */
    OpaquePtr msg;                /* 0x54 */
    u32 reserved_58[4];           /* 0x58..0x67 */
    s32 msg_mode;                 /* 0x68 */
    s32 task_id;                  /* 0x6C */
} JfgScTask;

/* Rareware-customized libultra OSSched state structure. */
typedef struct JfgScheduler {
    u8 header_00[0x20];
    JfgScMsg retrace_msg;             /* 0x020 */
    s32 cmd_queue[14];                /* 0x040..0x077 */
    s32 interrupt_queue[14];          /* 0x078..0x0AF */
    u8 thread_storage[0x230];         /* 0x0B0..0x2DF */
    JfgScClient *client_list;         /* 0x2E0 */
    JfgScTask *audio_list_head;       /* 0x2E4 */
    JfgScTask *gfx_list_head;         /* 0x2E8 */
    JfgScTask *audio_list_tail;       /* 0x2EC */
    JfgScTask *gfx_list_tail;         /* 0x2F0 */
    JfgScTask *cur_rsp_task;          /* 0x2F4 */
    JfgScTask *cur_rdp_task;          /* 0x2F8 */
    JfgScTask *pending_notify_task;   /* 0x2FC */
    u32 cur_rdp_frames;               /* 0x300 */
    s32 do_audio;                     /* 0x304 */
} JfgScheduler;

/* Typed scheduler dispatch helper matching the binary ABI of scScheduleTaskAbi. */
s32 scScheduleTask(JfgScheduler *sched, JfgScTask **out_rsp, JfgScTask **out_rdp, s32 avail_mask);

#endif /* SUBSYSTEMS_WAVE1_PILOT_B05_H */
