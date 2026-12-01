#ifndef SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B14_H
#define SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B14_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/jfg_engine_structs.h"
#include "types/jfg_helpers.h"
#include "types/jfg_overlay_globals.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for the crash/fault
 * debugger UI, watchpoint reporter, and circular debug log buffer (batch b14).
 */

#define JFG_CIC_ID_EXPECTED           0x17D9U
#define JFG_DBG_CLEAR_FRAMES          0x64
#define JFG_DBG_TICKS_PER_SEC         0x3D
#define JFG_DBG_VI_SPECIAL_FEATURES   0xA2

#define JFG_DBG_PAGE_FAULT            0
#define JFG_DBG_PAGE_MEM_VIEW         1
#define JFG_DBG_PAGE_STATE_504        2
#define JFG_DBG_PAGE_STATE_505        3
#define JFG_DBG_PAGE_STATE_506        4
#define JFG_DBG_PAGE_MM_SLOTS         5
#define JFG_DBG_PAGE_HEADER_COUNT     5

#define JFG_DBG_NIBBLE_MIN            1
#define JFG_DBG_NIBBLE_MAX            5
#define JFG_DBG_NIBBLE_COUNT          8

#define JFG_DBG_MEM_DUMP_WINDOW_BYTES 0xA0U
#define JFG_DBG_MEM_COL_RIGHT_X       0xA8
#define JFG_DBG_MEM_COL_STEP_X        0x94
#define JFG_DBG_MEM_COL_STOP_X        (-0x80)
#define JFG_DBG_MEM_ROW_MAX           0x14
#define JFG_DBG_RDRAM_END_OFFSET      0x003FFF60U

#define JFG_DBG_LOG_CAPACITY          500
#define JFG_DBG_LOG_ENTRY_STRIDE      41
#define JFG_DBG_LOG_MAX_CHARS         40
#define JFG_DBG_LOG_BUFFER_BYTES      (JFG_DBG_LOG_CAPACITY * JFG_DBG_LOG_ENTRY_STRIDE)
#define JFG_DBG_LOG_VISIBLE_ROWS      20
#define JFG_DBG_LOG_MAX_PAGES         25
#define JFG_DBG_LOG_START_Y           0x1E
#define JFG_DBG_LINE_HEIGHT           8

#define JFG_DBG_MM_VISIBLE_SLOTS      0x12
#define JFG_DBG_MM_START_Y            0x2C
#define JFG_DBG_MM_TAG_ROM            0xFFU
#define JFG_DBG_MM_TAG_SYS            0xFEU

#define JFG_DBG_BTN_A                 0x8000U
#define JFG_DBG_BTN_B                 0x4000U
#define JFG_DBG_BTN_Z                 0x2000U
#define JFG_DBG_BTN_D_UP              0x0800U
#define JFG_DBG_BTN_D_DOWN            0x0400U
#define JFG_DBG_BTN_R                 0x0010U
#define JFG_DBG_BTN_C_UP              0x0008U
#define JFG_DBG_BTN_C_DOWN            0x0004U
#define JFG_DBG_BTN_C_LEFT            0x0002U
#define JFG_DBG_BTN_C_RIGHT           0x0001U
#define JFG_DBG_BTN_C_VERTICAL        (JFG_DBG_BTN_C_UP | JFG_DBG_BTN_C_DOWN)

#define JFG_DBG_FAULT_CAUSE_MALLOC    0xFFFFFFFFU
#define JFG_DBG_EXC_CODE_SHIFT        2U
#define JFG_DBG_EXC_CODE_MASK         0x1FU
#define JFG_DBG_EXC_TABLE_LEN         0x10U

#define JFG_DBG_PHASE_DONE            4

#define JFG_DBG_TRACK_FLAG_0          0x01U
#define JFG_DBG_TRACK_FLAG_1          0x02U
#define JFG_DBG_TRACK_FLAG_2          0x04U
#define JFG_DBG_TRACK_FLAG_3          0x08U

/* N64 MIPS R4300i __OSThreadContext (0x210 bytes, big-endian 64-bit GPR halves). */
typedef struct JfgCpuContext {
    u32 at_hi;
    u32 at_lo;
    u32 v0_hi;
    u32 v0_lo;
    u32 v1_hi;
    u32 v1_lo;
    u32 a0_hi;
    u32 a0_lo;
    u32 a1_hi;
    u32 a1_lo;
    u32 a2_hi;
    u32 a2_lo;
    u32 a3_hi;
    u32 a3_lo;
    u32 t0_hi;
    u32 t0_lo;
    u32 t1_hi;
    u32 t1_lo;
    u32 t2_hi;
    u32 t2_lo;
    u32 t3_hi;
    u32 t3_lo;
    u32 t4_hi;
    u32 t4_lo;
    u32 t5_hi;
    u32 t5_lo;
    u32 t6_hi;
    u32 t6_lo;
    u32 t7_hi;
    u32 t7_lo;
    u32 s0_hi;
    u32 s0_lo;
    u32 s1_hi;
    u32 s1_lo;
    u32 s2_hi;
    u32 s2_lo;
    u32 s3_hi;
    u32 s3_lo;
    u32 s4_hi;
    u32 s4_lo;
    u32 s5_hi;
    u32 s5_lo;
    u32 s6_hi;
    u32 s6_lo;
    u32 s7_hi;
    u32 s7_lo;
    u32 t8_hi;
    u32 t8_lo;
    u32 t9_hi;
    u32 t9_lo;
    u32 gp_hi;
    u32 gp_lo;
    u32 sp_hi;
    u32 sp_lo;
    u32 fp_hi;
    u32 fp_lo;
    u32 ra_hi;
    u32 ra_lo;
    u32 lo_hi;
    u32 lo_lo;
    u32 hi_hi;
    u32 hi_lo;
    u32 sr;
    u32 pc;
    u32 cause;
    u32 badvaddr;
    u32 rcp;
    u32 fpcsr;
    u32 fp_regs[64];
} JfgCpuContext;

STATIC_ASSERT(sizeof(JfgCpuContext) == 0x210, "JfgCpuContext must be 528 bytes");
STATIC_ASSERT(offsetof(JfgCpuContext, a0_lo) == 0x1C, "JfgCpuContext.a0_lo offset mismatch");
STATIC_ASSERT(offsetof(JfgCpuContext, a1_lo) == 0x24, "JfgCpuContext.a1_lo offset mismatch");
STATIC_ASSERT(offsetof(JfgCpuContext, ra_lo) == 0xE4, "JfgCpuContext.ra_lo offset mismatch");
STATIC_ASSERT(offsetof(JfgCpuContext, sr) == 0xF8, "JfgCpuContext.sr offset mismatch");
STATIC_ASSERT(offsetof(JfgCpuContext, pc) == 0xFC, "JfgCpuContext.pc offset mismatch");
STATIC_ASSERT(offsetof(JfgCpuContext, cause) == 0x100, "JfgCpuContext.cause offset mismatch");
STATIC_ASSERT(offsetof(JfgCpuContext, badvaddr) == 0x104, "JfgCpuContext.badvaddr offset mismatch");

/* N64 libultra OSThread layout (0x230 bytes, 32-bit pointer slots). */
typedef struct JfgCpuThread {
    u32 next;
    s32 priority;
    u32 queue;
    u32 tlnext;
    u16 state;
    u16 flags;
    s32 id;
    s32 fp;
    u32 thprof;
    JfgCpuContext ctx;
} JfgCpuThread;

STATIC_ASSERT(sizeof(JfgCpuThread) == 0x230, "JfgCpuThread must be 560 bytes");
STATIC_ASSERT(offsetof(JfgCpuThread, id) == 0x14, "JfgCpuThread.id offset mismatch");
STATIC_ASSERT(offsetof(JfgCpuThread, ctx) == 0x20, "JfgCpuThread.ctx offset mismatch");

/* 20-byte memory allocator slot table entry returned by mmGetSlotPtr(). */
typedef struct JfgDbgMmSlot {
    u32 addr;
    s32 size;
    s16 state;
    s16 prev_idx;
    s16 next_idx;
    s16 free_slot_idx;
    u32 tag;
} JfgDbgMmSlot;

STATIC_ASSERT(sizeof(JfgDbgMmSlot) == 0x14, "JfgDbgMmSlot must be 20 bytes");
STATIC_ASSERT(offsetof(JfgDbgMmSlot, state) == 0x08, "JfgDbgMmSlot.state offset mismatch");
STATIC_ASSERT(offsetof(JfgDbgMmSlot, next_idx) == 0x0C, "JfgDbgMmSlot.next_idx offset mismatch");
STATIC_ASSERT(offsetof(JfgDbgMmSlot, tag) == 0x10, "JfgDbgMmSlot.tag offset mismatch");

/* ABI adapters between game_api.h signatures and typed C99 code. */
static inline u32 dbgGetMainExtBaseAddr(void) {
    return (u32)(uintptr_t)&gMainExtData_305;
}

static inline u32 dbgGetMinRdramAddr(void) {
    return (u32)(uintptr_t)&amSetMuteMode;
}

static inline u32 dbgGetMaxRdramAddr(void) {
    return 0x80000000U + JFG_DBG_RDRAM_END_OFFSET;
}

static inline const u32 *dbgMemAddrToWordPtr(u32 addr) {
    return (const u32 *)(uintptr_t)addr;
}

static inline const u32 *dbgEngineStateWordEnd(const void *symbol_ptr) {
    return symbol_ptr;
}

static inline u32 dbgWatchpointAddress(const s32 *watch_addr_raw) {
    return (u32)(uintptr_t)watch_addr_raw;
}

static inline s32 *dbgThreadToS32Ptr(JfgCpuThread *thread) {
    OpaquePtr raw = thread;
    return raw;
}

static inline JfgDbgMmSlot *dbgGetMmSlots(s32 bank) {
    return (JfgDbgMmSlot *)(uintptr_t)(u32)mmGetSlotPtr(bank);
}

static inline JfgObject *dbgU32ToObject(u32 obj_addr) {
    return (JfgObject *)(uintptr_t)obj_addr;
}

static inline JfgObject *dbgGetPlayerObject(s32 player_no) {
    return (JfgObject *)(uintptr_t)(u32)objGetPlayerNo(player_no);
}

static inline s32 dbgIsKseg0Ptr(const void *ptr) {
    return (ptr != NULL) && (((u32)(uintptr_t)ptr & 0x80000000U) != 0U);
}

static inline u8 *dbgGetLogLine(s32 index) {
    u8 *tail = (u8 *)&gDebugPrintBuffer;
    u8 *ring_base = tail - JFG_DBG_LOG_BUFFER_BYTES;
    return ring_base + (index * JFG_DBG_LOG_ENTRY_STRIDE);
}

static inline void dbgFormatBufferVa(u8 *dst, s32 fmt_addr, s32 *args) {
    Jfg_FormatBufferVa(dst, (OpaquePtr)(uintptr_t)(u32)fmt_addr, args);
}

/*
 * TODO: cpuXYPrintf in game_api.h has a fixed 4-arg ABI (s32, s32, s32, s32);
 * once updated to variadic (...), forward all varargs directly.
 */
static inline void dbgPrintf0(s32 x, s32 y, const s32 *fmt) {
    cpuXYPrintf(x, y, (s32)(uintptr_t)fmt, 0);
}

static inline void dbgPrintf1(s32 x, s32 y, const s32 *fmt, s32 a0) {
    cpuXYPrintf(x, y, (s32)(uintptr_t)fmt, a0);
}

static inline void dbgPrintf2(s32 x, s32 y, const s32 *fmt, s32 a0, s32 a1) {
    s32 args[2];
    args[0] = a0;
    args[1] = a1;
    (void)args[1];
    cpuXYPrintf(x, y, (s32)(uintptr_t)fmt, args[0]);
}

static inline void dbgPrintfMemWord(s32 x, s32 y, const s32 *fmt, const u32 *word_ptr, u32 word_val) {
    dbgPrintf2(x, y, fmt, (s32)(uintptr_t)word_ptr, (s32)word_val);
}

static inline void dbgPrintfFaultName(s32 x, s32 y, const s32 *fmt, s32 phase_name, const s32 *obj_name) {
    dbgPrintf2(x, y, fmt, phase_name, (s32)(uintptr_t)obj_name);
}

static inline void dbgPrintfFreeRam(s32 x, s32 y, const s32 *fmt) {
    cpuXYPrintf(x, y, (s32)(uintptr_t)fmt, (s32)(intptr_t)FreeRAM);
}

static inline void dbgPrintfLevelInfo(s32 x, s32 y, const s32 *fmt, const s32 *level_ptr) {
    cpuXYPrintf(x, y, (s32)(uintptr_t)fmt, (s32)(uintptr_t)level_ptr);
}

static inline void dbgPrintfLogEntry(s32 x, s32 y, const s32 *fmt, s32 line_no, s32 slot_idx, const u8 *line_buf) {
    s32 args[3];
    args[0] = line_no;
    args[1] = slot_idx;
    args[2] = (s32)(uintptr_t)line_buf;
    (void)args[1];
    (void)args[2];
    cpuXYPrintf(x, y, (s32)(uintptr_t)fmt, args[0]);
}

static inline void dbgPrintfPlayerPos(s32 x, s32 y, const s32 *fmt, const Vec3f *pos) {
    s32 args[3];
    args[0] = (s32)(uintptr_t)&pos->x;
    args[1] = (s32)(uintptr_t)&pos->y;
    args[2] = (s32)(uintptr_t)&pos->z;
    (void)args[1];
    (void)args[2];
    cpuXYPrintf(x, y, (s32)(uintptr_t)fmt, args[0]);
}

#endif /* SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B14_H */
