#ifndef SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B13_H
#define SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B13_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/render.h"
#include "types/jfg_helpers.h"
#include "game_api.h"

/*
 * Typed structures, display-list disassembler constants, and zero-cast adapters
 * for RCP trace / DL printing (src/game/hud/hud_weapons.c) and CPU fault trace /
 * DL field formatting (src/game/hud/text_display.c).
 */

/* RCP trace ring buffer sizing and allocator tag. */
#define JFG_RCP_TRACE_ALLOC_SIZE       0x600
#define JFG_RCP_TRACE_ALLOC_TAG        0xFFFFFF
#define JFG_RCP_TRACE_MAX_ENTRIES      0x80
#define JFG_DL_PRINT_CMD_STRIDE        8

/* CPU trace thread / fault / PI manager constants. */
#define JFG_CPU_TRACE_THREAD_ID        0
#define JFG_CPU_TRACE_THREAD_PRIORITY  0xFF
#define JFG_CPU_TRACE_EVENT_FAULT      0xC
#define JFG_CPU_TRACE_EVENT_BREAK      0xA
#define JFG_CPU_TRACE_MSG_FAULT        8
#define JFG_CPU_TRACE_MSG_BREAK        2
#define JFG_CPU_TRACE_QUEUE_CAPACITY   8
#define JFG_CPU_TRACE_PI_PRIORITY      0x96
#define JFG_CPU_TRACE_MAX_THREAD_PRI   0x80

/* N64 OSThread flag bits checked by the fault monitor. */
#define JFG_OS_FLAG_CPU_BREAK          0x01U
#define JFG_OS_FLAG_FAULT              0x02U

/* Hardware RDRAM crash dump layout written to Controller Pak on CPU fault. */
#define JFG_FAULT_DUMP_BASE_ADDR       0x80700000U
#define JFG_FAULT_DUMP_THREAD_ADDR     0x80705094U
#define JFG_FAULT_DUMP_STACK_ADDR      0x80705294U
#define JFG_FAULT_DUMP_THREAD_BYTES    0x230
#define JFG_FAULT_DUMP_STACK_BYTES     0x200
#define JFG_FAULT_DUMP_ALIGN           0x20U

/* Geometry-mode bitmask iteration limit for hud_helper_26. */
#define JFG_GEOM_MODE_BIT_LIMIT        0x100001U

/* Fast3D / F3DEX display-list command opcodes dispatched by diRcpPrintDL. */
typedef enum JfgDlOpcode {
    JFG_DL_OP_SPNOOP            = 0x00,
    JFG_DL_OP_MTX               = 0x01,
    JFG_DL_OP_RESERVED0         = 0x02,
    JFG_DL_OP_MOVEMEM           = 0x03,
    JFG_DL_OP_VTX               = 0x04,
    JFG_DL_OP_RESERVED1         = 0x05,
    JFG_DL_OP_DL                = 0x06,
    JFG_DL_OP_RESERVED2         = 0x07,
    JFG_DL_OP_RESERVED3         = 0x08,
    JFG_DL_OP_SPRITE2D_BASE     = 0x09,
    JFG_DL_OP_TRI4              = 0xB1,
    JFG_DL_OP_RDPHALF_2         = 0xB2,
    JFG_DL_OP_RDPHALF_1         = 0xB3,
    JFG_DL_OP_RDPHALF_CONT      = 0xB4,
    JFG_DL_OP_LINE3D            = 0xB5,
    JFG_DL_OP_CLEARGEOMETRYMODE = 0xB6,
    JFG_DL_OP_SETGEOMETRYMODE   = 0xB7,
    JFG_DL_OP_ENDDL             = 0xB8,
    JFG_DL_OP_SETOTHERMODE_L    = 0xB9,
    JFG_DL_OP_SETOTHERMODE_H    = 0xBA,
    JFG_DL_OP_TEXTURE           = 0xBB,
    JFG_DL_OP_MOVEWORD          = 0xBC,
    JFG_DL_OP_POPMTX            = 0xBD,
    JFG_DL_OP_CULLDL            = 0xBE,
    JFG_DL_OP_TRI1              = 0xBF,
    JFG_DL_OP_NOOP              = 0xC0,
    JFG_DL_OP_TEXRECT           = 0xE4,
    JFG_DL_OP_TEXRECTFLIP       = 0xE5,
    JFG_DL_OP_RDPLOADSYNC       = 0xE6,
    JFG_DL_OP_RDPPIPESYNC       = 0xE7,
    JFG_DL_OP_RDPTILESYNC       = 0xE8,
    JFG_DL_OP_RDPFULLSYNC       = 0xE9,
    JFG_DL_OP_SETKEYGB          = 0xEA,
    JFG_DL_OP_SETKEYR           = 0xEB,
    JFG_DL_OP_SETCONVERT        = 0xEC,
    JFG_DL_OP_SETSCISSOR        = 0xED,
    JFG_DL_OP_SETPRIMDEPTH      = 0xEE,
    JFG_DL_OP_RDPSETOTHERMODE   = 0xEF,
    JFG_DL_OP_LOADTLUT          = 0xF0,
    JFG_DL_OP_SETTILESIZE       = 0xF2,
    JFG_DL_OP_LOADBLOCK         = 0xF3,
    JFG_DL_OP_LOADTILE          = 0xF4,
    JFG_DL_OP_SETTILE           = 0xF5,
    JFG_DL_OP_FILLRECT          = 0xF6,
    JFG_DL_OP_SETFILLCOLOR      = 0xF7,
    JFG_DL_OP_SETFOGCOLOR       = 0xF8,
    JFG_DL_OP_SETBLENDCOLOR     = 0xF9,
    JFG_DL_OP_SETPRIMCOLOR      = 0xFA,
    JFG_DL_OP_SETENVCOLOR       = 0xFB,
    JFG_DL_OP_SETCOMBINE        = 0xFC,
    JFG_DL_OP_SETIMG            = 0xFD,
    JFG_DL_OP_SETZIMG           = 0xFE,
    JFG_DL_OP_SETCIMG           = 0xFF
} JfgDlOpcode;

/* G_MOVEWORD index values inspected by hud_helper_23. */
typedef enum JfgMoveWordIndex {
    JFG_MW_MATRIX   = 0x00,
    JFG_MW_NUMLIGHT = 0x02,
    JFG_MW_CLIP     = 0x04,
    JFG_MW_SEGMENT  = 0x06,
    JFG_MW_FOG      = 0x08,
    JFG_MW_LIGHTCOL = 0x0A,
    JFG_MW_POINTS   = 0x0C
} JfgMoveWordIndex;

/* G_SETOTHERMODE_L shift values inspected by hud_helper_25. */
typedef enum JfgOtherModeLShift {
    JFG_MDSFT_ALPHACOMPARE = 0,
    JFG_MDSFT_ZSRCSEL      = 2,
    JFG_MDSFT_RENDERMODE   = 3,
    JFG_MDSFT_BLENDER      = 16
} JfgOtherModeLShift;

/* 12-byte RCP display-list trace marker entry (128 entries per double-buffer). */
typedef struct JfgRcpTraceEntry {
    u32 dl_addr;    /* 0x00 */
    s32 file_addr;  /* 0x04 */
    s32 line;       /* 0x08 */
} JfgRcpTraceEntry;

STATIC_ASSERT(sizeof(JfgRcpTraceEntry) == 0x0C, "JfgRcpTraceEntry must be 12 bytes");
STATIC_ASSERT(offsetof(JfgRcpTraceEntry, dl_addr) == 0x00, "JfgRcpTraceEntry.dl_addr offset mismatch");
STATIC_ASSERT(offsetof(JfgRcpTraceEntry, file_addr) == 0x04, "JfgRcpTraceEntry.file_addr offset mismatch");
STATIC_ASSERT(offsetof(JfgRcpTraceEntry, line) == 0x08, "JfgRcpTraceEntry.line offset mismatch");

/* N64 libultra OSThread layout as accessed by the CPU fault monitor (0x230 bytes). */
typedef struct JfgOsThread {
    struct JfgOsThread *next;   /* 0x00 */
    s32 priority;               /* 0x04 */
    OpaquePtr queue;            /* 0x08 */
    struct JfgOsThread *tlnext; /* 0x0C */
    u16 state;                  /* 0x10 */
    u16 flags;                  /* 0x12 */
    s32 id;                     /* 0x14 */
    s32 fp;                     /* 0x18 */
    u8 context_prefix[0xD8];    /* 0x1C..0xF3 */
    s32 *fault_sp;              /* 0xF4 */
    u8 context_suffix[0x138];   /* 0xF8..0x22F */
} JfgOsThread;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgOsThread) == 0x230, "JfgOsThread must be 0x230 bytes on 32-bit targets");
STATIC_ASSERT(offsetof(JfgOsThread, priority) == 0x04, "JfgOsThread.priority offset mismatch");
STATIC_ASSERT(offsetof(JfgOsThread, tlnext) == 0x0C, "JfgOsThread.tlnext offset mismatch");
STATIC_ASSERT(offsetof(JfgOsThread, flags) == 0x12, "JfgOsThread.flags offset mismatch");
STATIC_ASSERT(offsetof(JfgOsThread, fault_sp) == 0xF4, "JfgOsThread.fault_sp offset mismatch");
#endif

static inline void jfgRcpTraceSetBuf(s32 buf_idx, OpaquePtr buf) {
    if (buf_idx == 0) {
        gEngineDataVar_399 = (u32)(uintptr_t)buf;
    } else {
        gEngineDataVar_400 = (u32 *)buf;
    }
}

static inline JfgRcpTraceEntry *jfgRcpTraceGetBuf(s32 buf_idx) {
    if (buf_idx == 0) {
        return (JfgRcpTraceEntry *)(uintptr_t)gEngineDataVar_399;
    }
    return (JfgRcpTraceEntry *)(void *)gEngineDataVar_400;
}

static inline s32 *jfgRcpTraceCounts(void) {
    return &gEngineStateVar_496;
}

static inline s32 jfgDlPrintSimple(BytePtr dl_cur, const s32 *label_sym) {
    return hud_helper_24((s32)(intptr_t)dl_cur, (s32)(intptr_t)label_sym);
}

static inline s32 jfgDlPrintOtherModeL(BytePtr dl_cur, const s32 *label_sym) {
    return hud_helper_25(dl_cur, (s32)(intptr_t)label_sym);
}

static inline s32 jfgDlPrintGeomFlags(BytePtr dl_cur, const s32 *label_sym, const s32 *flags_sym) {
    return hud_helper_26(dl_cur, (s32)(intptr_t)label_sym, (s32)(intptr_t)flags_sym);
}

static inline s32 jfgDlPrintTri1(BytePtr dl_cur) {
    return hud_helper_22((s32)(intptr_t)dl_cur);
}

static inline JfgOsThread *jfgOsGetActiveThreadQueue(void) {
    return (JfgOsThread *)(void *)__osGetActiveQueue();
}

static inline s32 *jfgOsThreadAsS32Ptr(JfgOsThread *thread) {
    return (s32 *)(void *)thread;
}

static inline OpaquePtr jfgFaultDumpBasePtr(void) {
    return (OpaquePtr)(uintptr_t)JFG_FAULT_DUMP_BASE_ADDR;
}

static inline OpaquePtr jfgFaultDumpThreadPtr(void) {
    return (OpaquePtr)(uintptr_t)JFG_FAULT_DUMP_THREAD_ADDR;
}

static inline OpaquePtr jfgFaultDumpStackPtr(void) {
    return (OpaquePtr)(uintptr_t)JFG_FAULT_DUMP_STACK_ADDR;
}

static inline s32 jfgFaultDumpAlignedSize(void) {
    u32 size = (JFG_FAULT_DUMP_STACK_ADDR + (u32)JFG_FAULT_DUMP_STACK_BYTES) - JFG_FAULT_DUMP_BASE_ADDR;

    if ((size & (JFG_FAULT_DUMP_ALIGN - 1U)) != 0U) {
        size = (size & ~(JFG_FAULT_DUMP_ALIGN - 1U)) + JFG_FAULT_DUMP_ALIGN;
    }
    return (s32)size;
}

static inline s32 jfgPackWriteFaultDump(const s32 *game_name, const s32 *ext_name, s32 size) {
    return packWriteFile(
        0,
        -1,
        (BytePtr)(const void *)game_name,
        (BytePtr)(const void *)ext_name,
        (u32 *)jfgFaultDumpBasePtr(),
        size
    );
}

#endif /* SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B13_H */
