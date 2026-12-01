#ifndef SUBSYSTEMS_WAVE1_PILOT_B01_H
#define SUBSYSTEMS_WAVE1_PILOT_B01_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "common.h"
#include "types/memory.h"
#include "types/runlink.h"

#define JFG_RUNLINK_ACTIVE_SLOT_COUNT    16
#define JFG_RUNLINK_EMPTY_SLOT_ID        0x0FFB
#define JFG_RUNLINK_NO_CALLBACK_OFFSET   (-1)
#define JFG_RUNLINK_SYM_MODULE_SHIFT     20
#define JFG_RUNLINK_SYM_OFFSET_MASK      0x000FFFFFU
#define JFG_RUNLINK_MAIN_MODULE_CUTOFF   0x0FFCU
#define JFG_RUNLINK_RELOC_SECTION_MASK   0x0FU
#define JFG_RUNLINK_RELOC_SECTION_TEXT   0U
#define JFG_RUNLINK_RELOC_SECTION_DATA   3U
#define JFG_RUNLINK_RELOC_TYPE_SHIFT     4
#define JFG_RUNLINK_RELOC_TYPE_JUMP      4U
#define JFG_RUNLINK_RELOC_SITE_SHIFT     8
#define JFG_RUNLINK_RELOC_PAIR_CONSUMED  2
#define JFG_RUNLINK_TIMER_LOCK_MASK      0x003FU
#define JFG_RUNLINK_PRE_INIT_ADDR_DELTA  0x7FFFFBB0U

/* Active section base cache rooted at gEngineStateVar_342..gEngineStateVar_344. */
typedef struct JfgRunlinkSectionCache {
    u32 active_tag;
    BytePtr text_base;
    BytePtr data_base;
    BytePtr bss_base;
    JfgRunlinkRelocEntry *relocs;
} JfgRunlinkSectionCache;

typedef void (*JfgRunlinkModuleCallback)(void);

static inline JfgRunlinkModuleDesc *runlinkModuleTable(void) {
    return (JfgRunlinkModuleDesc *)(uintptr_t)gEngineStateVar_337;
}

static inline JfgRunlinkRelocEntry *runlinkMainRelocs(void) {
    OpaquePtr raw = gEngineStateVar_338;
    return raw;
}

static inline u32 *runlinkSymbolTable(void) {
    OpaquePtr raw = gEngineStateVar_339;
    return raw;
}

static inline JfgRunlinkSectionCache *runlinkSectionCache(void) {
    OpaquePtr raw = &gEngineStateVar_342;
    return raw;
}

static inline JfgRunlinkActiveSlot *runlinkActiveSlots(void) {
    OpaquePtr raw = &gEngineStateVar_346;
    return raw;
}

static inline u16 *runlinkModuleTimers(void) {
    OpaquePtr raw = gEngineStateVar_348;
    return raw;
}

static inline BytePtr runlinkDefaultSymbolName(void) {
    OpaquePtr raw = &gEngineDataVar_817;
    return raw;
}

static inline BytePtr runlinkMainTextBase(void) {
    BytePtr out = NULL;
    void (*fn)(s32) = amSetMuteMode;
    STATIC_ASSERT(sizeof(out) == sizeof(fn), "function and data pointers must match size");
    memcpy(&out, &fn, sizeof(out));
    return out;
}

static inline BytePtr runlinkMainDataBase(void) {
    OpaquePtr raw = &tuneSeqPlayer;
    return raw;
}

static inline BytePtr runlinkMainBssBase(void) {
    OpaquePtr raw = &gEngineStateVar_1;
    return raw;
}

static inline void runlinkInvokeModuleFn(OpaquePtr base, s32 offset) {
    BytePtr byte_base = base;
    BytePtr target = byte_base + offset;
    JfgRunlinkModuleCallback fn = NULL;
    STATIC_ASSERT(sizeof(target) == sizeof(fn), "function and data pointers must match size");
    memcpy(&fn, &target, sizeof(fn));
    fn();
}

static inline s32 runlinkIsTrapDanglingJump(const s32 *jump_slot) {
    uintptr_t trap_addr = 0;
    s32 (*fn)(OpaquePtr, s32 *, f32) = TrapDanglingJump;
    STATIC_ASSERT(sizeof(trap_addr) == sizeof(fn), "uintptr_t and function pointer must match size");
    memcpy(&trap_addr, &fn, sizeof(trap_addr));
    return (uintptr_t)(intptr_t)(*jump_slot) == trap_addr;
}

static inline u16 runlinkTrapJumpLow16(void) {
    uintptr_t trap_addr = 0;
    s32 (*fn)(OpaquePtr, s32 *, f32) = TrapDanglingJump;
    memcpy(&trap_addr, &fn, sizeof(trap_addr));
    return (u16)trap_addr;
}

static inline s32 runlinkLoadModuleSections(
    s32 module_id,
    const JfgRunlinkModuleDesc *desc,
    JfgRunlinkSectionCache *cache
) {
    if (module_id == 0) {
        cache->text_base = runlinkMainTextBase();
        cache->data_base = runlinkMainDataBase();
        cache->bss_base = runlinkMainBssBase();
        cache->relocs = runlinkMainRelocs();
        return gEngineStateVar_341;
    }
    cache->text_base = desc->loaded_addr;
    cache->data_base = cache->text_base + desc->text_size;
    cache->bss_base = cache->data_base + desc->data_size;
    {
        OpaquePtr reloc_buf = cache->bss_base + desc->bss_size;
        cache->relocs = reloc_buf;
    }
    return (s32)((u32)desc->reloc_ext_bytes >> 3);
}

static inline s32 runlinkPtrAtOrBelowAddr(const void *ptr, u32 addr) {
    return (uintptr_t)ptr <= (uintptr_t)addr;
}

static inline s32 runlinkAddressInTextRange(const void *base, u32 text_size, u32 addr) {
    uintptr_t start = (uintptr_t)base;
    uintptr_t target = (uintptr_t)addr;
    return (target >= start) && (target <= (start + (uintptr_t)text_size));
}

static inline s32 runlinkAddressOffsetFromBase(u32 addr, const void *base) {
    return (s32)((uintptr_t)addr - (uintptr_t)base);
}

#endif /* SUBSYSTEMS_WAVE1_PILOT_B01_H */
