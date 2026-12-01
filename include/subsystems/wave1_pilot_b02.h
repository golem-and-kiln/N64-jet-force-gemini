#ifndef SUBSYSTEMS_WAVE1_PILOT_B02_H
#define SUBSYSTEMS_WAVE1_PILOT_B02_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/runlink.h"

/* Runlink overlay manager constants matching ROM layout and slot/timer bitfields. */
#define RUNLINK_SLOT_EMPTY           0x0FFB
#define RUNLINK_MM_TAG_DEFAULT       (-1)
#define RUNLINK_MM_TAG_RELOC         0x7F7F7FFF
#define RUNLINK_NUM_SUSPEND_SLOTS    16
#define RUNLINK_EXT_SYM_THRESHOLD    0x0FFC
#define RUNLINK_TIMER_GRACE_MASK     0x003FU
#define RUNLINK_TIMER_DESTRUCT_MASK  0x03FFU
#define RUNLINK_TIMER_DESTRUCT_SHIFT 6
#define RUNLINK_RELOC_SECTION_MASK   0x0FU
#define RUNLINK_RELOC_TYPE_SHIFT     4
#define RUNLINK_RELOC_SITE_SHIFT     8
#define RUNLINK_RELOC_SECTION_DATA   3U
#define RUNLINK_RELOC_KIND_JAL       4U
#define RUNLINK_RELOC_HI_LO_PAIR     2

#define RUNLINK_ROM_DESCS_START      0x01ED2780U
#define RUNLINK_ROM_DESCS_END        0x01ED3B20U
#define RUNLINK_ROM_SYMS_START       0x01ED0270U
#define RUNLINK_ROM_BASE_RELOC_START 0x01ECF220U
#define RUNLINK_ROM_STRINGS_START    0x01FEB040U
#define RUNLINK_ROM_STRINGS_END      0x01FED550U

/* Active module section bases used during relocation patching (at gEngineStateVar_342). */
typedef struct JfgRunlinkRelocContext {
    s32 context_header;
    OpaquePtr text_base;
    OpaquePtr data_base;
    OpaquePtr bss_base;
    JfgRunlinkRelocEntry *reloc_base;
} JfgRunlinkRelocContext;

/* Inline bridges between game_api.h scalar ABI placeholders and typed runlink structs. */
static inline JfgRunlinkModuleDesc *runlinkGetModuleDescs(void) {
    return (JfgRunlinkModuleDesc *)(uintptr_t)gEngineStateVar_337;
}

static inline void runlinkSetModuleDescs(OpaquePtr base) {
    gEngineStateVar_337 = (u32)(uintptr_t)base;
}

static inline OpaquePtr runlinkMainCodeStart(void) {
    return (OpaquePtr)(uintptr_t)&amSetMuteMode;
}

static inline u32 runlinkMainTextSize(void) {
    return (u32)((uintptr_t)&tuneSeqPlayer - (uintptr_t)&amSetMuteMode);
}

static inline u32 runlinkMainDataSize(void) {
    return (u32)((uintptr_t)&gEngineStateVar_1 - (uintptr_t)&tuneSeqPlayer);
}

static inline u32 runlinkMainBssSize(void) {
    return (u32)((uintptr_t)&gMainBssEnd - (uintptr_t)&gEngineStateVar_1);
}

static inline OpaquePtr runlinkMainSectionPatchPtr(u32 section_type, u32 offset) {
    u8 *base = (section_type == RUNLINK_RELOC_SECTION_DATA)
                   ? (u8 *)&tuneSeqPlayer
                   : (u8 *)(uintptr_t)&amSetMuteMode;
    return base + offset;
}

static inline u16 runlinkTrapJumpLow16(void) {
    return (u16)(uintptr_t)&TrapDanglingJump;
}

static inline OpaquePtr runlinkByteOffset(u8 *base, u32 offset) {
    return base + offset;
}

static inline void runlinkRomCopy(u32 rom_addr, OpaquePtr dst, s32 size) {
    romCopy((s32)rom_addr, (u32 *)dst, size);
}

static inline s32 runlinkOpaqueToAddr(OpaquePtr ptr) {
    return (s32)(uintptr_t)ptr;
}

static inline OpaquePtr runlinkAllocAtAddr(s32 size, s32 base_addr, s32 tag) {
    return (OpaquePtr)(uintptr_t)mmAllocAtAddr(size, (u32)base_addr, tag);
}

static inline void runlinkAllocDataReserveAtAddr(s32 size, s32 base_addr, u32 offset, s32 tag) {
    mmAllocAtAddr(size, (u32)base_addr + offset, tag);
}

#endif /* SUBSYSTEMS_WAVE1_PILOT_B02_H */
