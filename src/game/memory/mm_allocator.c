/* Region-based memory allocator, delayed free stack, and block coalescing helpers. */

#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b02.h"

static u32 mmBuildAllocTag(void) {
    s32 module_id = 0;
    s32 offset = 0;

    if (gEngineDataVar_260 != -1) {
        return (u32)gEngineDataVar_260 | JFG_ALLOC_PRIMARY_MASK;
    }
    if (gEngineDataVar_261 != -1) {
        return (u32)gEngineDataVar_261 | JFG_ALLOC_SECONDARY_MASK;
    }

    runlinkGetAddressInfo(JFG_ALLOC_DEBUG_TAG - 8U, &module_id, &offset, NULL);
    return ((u32)module_id << 24) | (u32)offset;
}

void mmInit(void) {
    OpaquePtr heap_end = mmComputeMainHeapEnd(gEngineDataVar_259);
    s32 heap_bytes = mmPtrDiffBytes(heap_end, &gMainBssEnd);

    gEngineStateVar_274 = -1;
    mmSetHeapEnd(heap_end);
    memory_helper_1(&gMainBssEnd, heap_bytes, JFG_MM_MAIN_REGION_SLOTS);
    mmSetDelay(2);
    gEngineStateVar_277 = 0;
}

u8 mmExtended(void) {
    return gEngineDataVar_259;
}

s32 mmAllocRegion(s32 size_bytes, s32 max_slots) {
    s32 total_bytes = size_bytes + (max_slots * (s32)sizeof(JfgMmSlot));
    OpaquePtr region_buf = mmAlloc(total_bytes, -1);

    return mmOpaqueToS32(memory_helper_1(region_buf, total_bytes, max_slots));
}

s32 * memory_helper_1(s32 *region_mem, s32 region_bytes, s32 max_slots) {
    JfgMmRegion *regions = mmGetRegions();
    s32 *region_free_bytes = mmGetRegionFreeBytes();
    s32 region_idx = gEngineStateVar_274 + 1;
    JfgMmRegion *region = &regions[region_idx];
    JfgMmSlot *slots = mmS32PtrToSlots(region_mem);
    s32 slot_table_bytes;
    s32 avail_bytes;
    s16 idx;

    gEngineStateVar_274 = region_idx;
    region->max_slots = max_slots;
    region->active_slot_count = 0;
    region->slots = slots;
    region->total_bytes = region_bytes;

    for (idx = 0; (s32)idx < region->max_slots; idx = (s16)(idx + 1)) {
        slots[idx].free_slot_idx = idx;
    }

    slot_table_bytes = max_slots * (s32)sizeof(JfgMmSlot);
    slots[0].addr = mmAlignAddr16(slots + max_slots);
    avail_bytes = region_bytes - slot_table_bytes;
    slots[0].size = avail_bytes;
    slots[0].state = JFG_MM_STATE_FREE;
    slots[0].prev_idx = -1;
    slots[0].next_idx = -1;
    region->active_slot_count += 1;

    if (region_idx == 0) {
        mmSetFreeRamBytes(avail_bytes);
    }
    region_free_bytes[region_idx] = avail_bytes;
    return mmSlotsToS32Ptr(region->slots);
}

OpaquePtr mmAlloc(s32 size, s32 color_tag) {
    u32 tag;

    (void)color_tag;
    tag = mmBuildAllocTag();
    return mmS32ToOpaque(memory_helper_2(0, size, (s32)tag));
}

OpaquePtr mmAlloc2(s32 size, s32 color_tag) {
    u32 tag;

    (void)color_tag;
    tag = mmBuildAllocTag();
    return mmS32ToOpaque(memory_helper_2(0, size, (s32)tag));
}

s32 memory_helper_2(s32 region_idx, s32 size, s32 tag) {
    JfgMmRegion *regions = mmGetRegions();
    JfgMmRegion *region = &regions[region_idx];
    JfgMmSlot *slots;
    s32 best_size = 0x7FFFFFFF;
    s16 best_idx = -1;
    s16 slot_idx = 0;

    if ((region->active_slot_count + 1) == region->max_slots) {
        return 0;
    }

    if ((size & 0xF) != 0) {
        size = (size & ~0xF) + 0x10;
    }

    slots = region->slots;
    do {
        JfgMmSlot *slot = &slots[slot_idx];

        if ((slot->state == JFG_MM_STATE_FREE) && (slot->size >= size) && (slot->size < best_size)) {
            best_size = slot->size;
            best_idx = slot_idx;
        }
        slot_idx = slot->next_idx;
    } while (slot_idx != -1);

    if (best_idx != -1) {
        memory_helper_7(region_idx, best_idx, size, JFG_MM_STATE_ALLOCATED, JFG_MM_STATE_FREE, tag);
        return (s32)slots[best_idx].addr;
    }

    return 0;
}

s32 mmAllocR(s32 region_ptr_addr) {
    JfgMmRegion *regions = mmGetRegions();
    s32 region_idx = gEngineStateVar_274;

    /* TODO: binary passes (region_ptr, size) in $a0/$a1; game_api.h types mmAllocR(s32). */
    while (region_idx != 0) {
        if (region_ptr_addr == mmOpaqueToS32(regions[region_idx].slots)) {
            return memory_helper_2(region_idx, 0, 0);
        }
        region_idx -= 1;
    }

    return 0;
}

u32 mmAllocAtAddr(s32 size, u32 addr, s32 tag) {
    JfgMmRegion *regions = mmGetRegions();
    JfgMmRegion *main_region = &regions[0];
    JfgMmSlot *slots;
    u32 alloc_tag;
    s16 slot_idx;

    (void)tag;
    alloc_tag = mmBuildAllocTag();

    if ((main_region->active_slot_count + 1) == main_region->max_slots) {
        return 0U;
    }

    if ((size & 0xF) != 0) {
        size = (size & ~0xF) + 0x10;
    }

    slots = main_region->slots;
    slot_idx = 0;
    while (slot_idx != -1) {
        JfgMmSlot *slot = &slots[slot_idx];

        if (slot->state == JFG_MM_STATE_FREE) {
            u32 block_start = slot->addr;
            if ((addr >= block_start) && ((block_start + (u32)slot->size) >= (addr + (u32)size))) {
                if (addr == block_start) {
                    memory_helper_7(0, slot_idx, size, JFG_MM_STATE_ALLOCATED, JFG_MM_STATE_FREE, (s32)alloc_tag);
                    return slot->addr;
                } else {
                    s16 new_idx = memory_helper_7(
                        0,
                        slot_idx,
                        (s32)(addr - block_start),
                        JFG_MM_STATE_FREE,
                        JFG_MM_STATE_ALLOCATED,
                        (s32)alloc_tag
                    );
                    memory_helper_7(0, new_idx, size, JFG_MM_STATE_ALLOCATED, JFG_MM_STATE_FREE, (s32)alloc_tag);
                    return slots[new_idx].addr;
                }
            }
        }
        slot_idx = slot->next_idx;
    }

    return 0U;
}

void mmSetDelay(s32 delay) {
    gEngineStateVar_278 = delay;
}

void mmFlushFreeStack(void) {
    s32 *free_ptrs = mmGetFreeStackPtrs();

    while (gEngineStateVar_277 > 0) {
        gEngineStateVar_277 -= 1;
        memory_helper_3(free_ptrs[gEngineStateVar_277]);
    }
}

s32 mmFree(void) {
    /* TODO: binary passes ptr in $a0; game_api.h types mmFree(void). */
    if (gEngineStateVar_278 == 0) {
        memory_helper_3(0);
        return 0;
    }
    memory_helper_4(0);
    return 0;
}

void mmFreeTick(void) {
    s32 *free_ptrs = mmGetFreeStackPtrs();
    u8 *free_delays = mmGetFreeStackDelays();
    s32 idx = 0;

    if (mmGetFreeRamBytes() < JFG_MM_PANIC_FREE_THRESHOLD) {
        runlinkLowMemoryPanic();
        if ((mmGetFreeRamBytes() < JFG_MM_CRITICAL_FREE_THRESHOLD) &&
            (runlinkIsModuleLoaded(JFG_MM_RUNLINK_PANIC_MODULE) != 0)) {
            TrapDanglingJump(NULL, NULL, 0.0f);
        }
    }

    while (idx < gEngineStateVar_277) {
        free_delays[idx] = (u8)(free_delays[idx] - 1U);
        if (free_delays[idx] == 0U) {
            memory_helper_3(free_ptrs[idx]);
            gEngineStateVar_277 -= 1;
            free_ptrs[idx] = free_ptrs[gEngineStateVar_277];
            free_delays[idx] = free_delays[gEngineStateVar_277];
        } else {
            idx += 1;
        }
    }
}

void memory_helper_3(s32 addr) {
    JfgMmRegion *regions = mmGetRegions();
    s32 region_idx = memory_helper_5((u32)addr);
    JfgMmSlot *slots = regions[region_idx].slots;
    s16 slot_idx = 0;

    while (slot_idx != -1) {
        JfgMmSlot *slot = &slots[slot_idx];

        if ((u32)addr == slot->addr) {
            if ((slot->state == JFG_MM_STATE_ALLOCATED) || (slot->state == JFG_MM_STATE_LOCKED)) {
                memory_helper_6(region_idx, slot_idx);
            }
            return;
        }
        slot_idx = slot->next_idx;
    }
}

void memory_helper_4(s32 addr) {
    s32 *free_ptrs = mmGetFreeStackPtrs();
    u8 *free_delays = mmGetFreeStackDelays();
    s32 count = gEngineStateVar_277;

    free_ptrs[count] = addr;
    free_delays[count] = (u8)gEngineStateVar_278;
    gEngineStateVar_277 = count + 1;
}

s32 memory_helper_5(u32 addr) {
    JfgMmRegion *regions = mmGetRegions();
    s32 region_idx = gEngineStateVar_274;

    while (region_idx > 0) {
        JfgMmRegion *region = &regions[region_idx];
        u32 base = mmOpaqueToU32(region->slots);

        if ((addr > base) && (addr < (base + (u32)region->total_bytes))) {
            return region_idx;
        }
        region_idx -= 1;
    }

    return region_idx;
}

void memory_helper_6(s32 region_idx, s16 slot_idx) {
    JfgMmRegion *regions = mmGetRegions();
    s32 *region_free_bytes = mmGetRegionFreeBytes();
    JfgMmRegion *region = &regions[region_idx];
    JfgMmSlot *slots = region->slots;
    JfgMmSlot *slot = &slots[slot_idx];
    s16 next_idx = slot->next_idx;
    s16 prev_idx = slot->prev_idx;

    slot->state = JFG_MM_STATE_FREE;
    if (region_idx == 0) {
        mmSetFreeRamBytes(mmGetFreeRamBytes() + slot->size);
    }
    region_free_bytes[region_idx] += slot->size;

    if (next_idx != -1) {
        JfgMmSlot *next_slot = &slots[next_idx];

        if (next_slot->state == JFG_MM_STATE_FREE) {
            s16 after_idx = next_slot->next_idx;

            slot->size += next_slot->size;
            slot->next_idx = after_idx;
            if (after_idx != -1) {
                slots[after_idx].prev_idx = slot_idx;
            }
            region->active_slot_count -= 1;
            slots[region->active_slot_count].free_slot_idx = next_idx;
        }
    }

    if (prev_idx != -1) {
        JfgMmSlot *prev_slot = &slots[prev_idx];

        if (prev_slot->state == JFG_MM_STATE_FREE) {
            s16 after_idx = slot->next_idx;

            prev_slot->size += slot->size;
            prev_slot->next_idx = after_idx;
            if (after_idx != -1) {
                slots[after_idx].prev_idx = prev_idx;
            }
            region->active_slot_count -= 1;
            slots[region->active_slot_count].free_slot_idx = slot_idx;
        }
    }
}

s32 mmGetSlotPtr(s32 region_idx) {
    JfgMmRegion *regions = mmGetRegions();

    return mmOpaqueToS32(regions[region_idx].slots);
}
