#ifndef TYPES_RENDER_H
#define TYPES_RENDER_H

#include "common.h"
#include "types/math.h"

#define JFG_GFX_MOVEWORD_LIGHTCOL 0xBC00000AU
#define JFG_GFX_RDPPIPESYNC 0xE7000000U
#define JFG_GFX_SETGEOMETRYMODE 0xB7000000U
#define JFG_GFX_GEOM_DEFAULT_FLAGS 0x00010205U

typedef struct JfgGfxCommand {
    u32 word0;
    u32 word1;
} JfgGfxCommand;
STATIC_ASSERT(sizeof(JfgGfxCommand) == 8, "JfgGfxCommand must be 8 bytes");

typedef struct JfgModeConfig {
    u32 first_word;
    u32 second_word;
    u32 reserved_words[8];
} JfgModeConfig;
STATIC_ASSERT(sizeof(JfgModeConfig) == 0x28, "JfgModeConfig must be 40 bytes");

typedef struct JfgActiveViewportSlot {
    u8 prefix_bytes[0x16];
    u8 payload_bytes[0x8A];
} JfgActiveViewportSlot;
STATIC_ASSERT(sizeof(JfgActiveViewportSlot) == 0xA0, "JfgActiveViewportSlot must be 160 bytes");

typedef struct JfgFallbackViewportSlot {
    u8 payload_bytes[0x76];
} JfgFallbackViewportSlot;
STATIC_ASSERT(sizeof(JfgFallbackViewportSlot) == 0x76, "JfgFallbackViewportSlot must be 118 bytes");

typedef struct JfgViewportStateBlock {
    u8 header_bytes[0x15C];
    JfgFallbackViewportSlot fallback_slots[4];
} JfgViewportStateBlock;
STATIC_ASSERT(sizeof(JfgViewportStateBlock) == (0x15C + (4 * 0x76)), "JfgViewportStateBlock size mismatch");

typedef struct JfgRenderSlotState {
    u8 slot_bytes[0x4C];
} JfgRenderSlotState;
STATIC_ASSERT(sizeof(JfgRenderSlotState) == 0x4C, "JfgRenderSlotState must be 76 bytes");

typedef struct JfgCounterStateBlock {
    u8 header_bytes[0x474];
    u32 counters[16];
} JfgCounterStateBlock;
STATIC_ASSERT(sizeof(JfgCounterStateBlock) == 0x4B4, "JfgCounterStateBlock must be 1204 bytes");

typedef struct JfgSlotEntry {
    u8 header_bytes[0x93];
    u8 active_flags[16];
} JfgSlotEntry;

typedef struct JfgSlotGroup {
    s8 slot_offset;
    u8 group_bytes[0x1A7];
    JfgSlotEntry *slots[6];
} JfgSlotGroup;

#endif /* TYPES_RENDER_H */
