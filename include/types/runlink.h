#ifndef TYPES_RUNLINK_H
#define TYPES_RUNLINK_H

#include "common.h"

typedef struct JfgRunlinkModuleDesc {
    void *loaded_addr;
    u32 rom_rel_offset;
    u32 text_size;
    u32 data_size;
    u32 bss_size;
    u16 reloc_ext_bytes;
    u16 reloc_int_bytes;
    s32 init_offset;
    s32 exit_offset;
} JfgRunlinkModuleDesc;

typedef struct JfgRunlinkRelocEntry {
    u32 symbol_or_offset;
    u32 encoded_site;
} JfgRunlinkRelocEntry;
STATIC_ASSERT(sizeof(JfgRunlinkRelocEntry) == 8, "JfgRunlinkRelocEntry must be 8 bytes");

typedef struct JfgRunlinkActiveSlot {
    s32 slot_flags;
    s32 module_id;
} JfgRunlinkActiveSlot;
STATIC_ASSERT(sizeof(JfgRunlinkActiveSlot) == 8, "JfgRunlinkActiveSlot must be 8 bytes");

#endif /* TYPES_RUNLINK_H */
