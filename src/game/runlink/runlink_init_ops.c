/* Runlink dynamic overlay initialisation, suspension, resumption, flushing, and destruct timers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave1_pilot_b02.h"

s32 runlink_helper_2(s32 module_id) {
    JfgRunlinkModuleDesc *modules = runlinkGetModuleDescs();
    JfgRunlinkModuleDesc *desc = &modules[module_id];
    OpaquePtr timers_raw = gEngineStateVar_348;
    u16 *timers = timers_raw;
    OpaquePtr relocs_raw = gEngineStateVar_338;
    JfgRunlinkRelocEntry *base_relocs = relocs_raw;
    OpaquePtr sym_raw = gEngineStateVar_339;
    const u32 *sym_table = sym_raw;
    OpaquePtr slots_raw = &gEngineStateVar_346;
    JfgRunlinkActiveSlot *slots = slots_raw;
    s32 reloc_count;
    s32 reloc_idx;
    s32 slot_idx;

    runlink_helper_1(module_id);

    if (desc->loaded_addr == NULL) {
        for (slot_idx = 0; slot_idx < RUNLINK_NUM_SUSPEND_SLOTS; slot_idx++) {
            if (slots[slot_idx].module_id == module_id) {
                /* TODO: binary passes (slot->saved_addr + desc->text_size); game_api.h types mmFree(void). */
                s32 free_res = mmFree();
                slots[slot_idx].module_id = RUNLINK_SLOT_EMPTY;
                return free_res;
            }
        }
        return 0;
    }

    /* TODO: binary passes desc->loaded_addr; game_api.h types mmFree(void). */
    mmFree();
    desc->loaded_addr = NULL;
    timers[module_id] = 0;

    reloc_count = gEngineStateVar_341;
    for (reloc_idx = 0; reloc_idx < reloc_count; reloc_idx++) {
        JfgRunlinkRelocEntry *entry = &base_relocs[reloc_idx];
        u32 sym_word = sym_table[entry->symbol_or_offset];
        u32 target_module = sym_word >> 20;
        u32 encoded = entry->encoded_site;
        u32 section_type = encoded & RUNLINK_RELOC_SECTION_MASK;

        if (target_module >= RUNLINK_EXT_SYM_THRESHOLD) {
            target_module = 0;
        }

        if (target_module == (u32)module_id) {
            OpaquePtr patch_addr = runlinkMainSectionPatchPtr(section_type, encoded >> RUNLINK_RELOC_SITE_SHIFT);
            u32 reloc_kind;
            u16 trap_arg;

            if (section_type == RUNLINK_RELOC_SECTION_DATA) {
                encoded &= ~RUNLINK_RELOC_SECTION_MASK;
            }
            reloc_kind = (encoded >> RUNLINK_RELOC_TYPE_SHIFT) & RUNLINK_RELOC_SECTION_MASK;
            trap_arg = (reloc_kind == RUNLINK_RELOC_KIND_JAL) ? runlinkTrapJumpLow16() : 0U;
            boot_helper_17(patch_addr, trap_arg, (s32)reloc_kind);
        }

        entry->encoded_site = (encoded & ~RUNLINK_RELOC_SECTION_MASK) | section_type;
    }

    return 0;
}

s32 runlinkFlushModules(void) {
    OpaquePtr slots_raw = &gEngineStateVar_346;
    JfgRunlinkActiveSlot *slots = slots_raw;
    s32 module_id;
    s32 slot_idx;

    for (module_id = gEngineStateVar_340 - 1; module_id > 0; module_id--) {
        runlink_helper_2(module_id);
    }

    for (slot_idx = 0; slot_idx < RUNLINK_NUM_SUSPEND_SLOTS; slot_idx++) {
        if (slots[slot_idx].module_id != RUNLINK_SLOT_EMPTY) {
            /* TODO: binary passes (slot->saved_addr + modules[mod_id].text_size); game_api.h types mmFree(void). */
            mmFree();
            slots[slot_idx].module_id = RUNLINK_SLOT_EMPTY;
        }
    }

    return 0;
}

void runlinkInitialise(void) {
    u32 desc_table_bytes = RUNLINK_ROM_DESCS_END - RUNLINK_ROM_DESCS_START;
    s32 sym_table_bytes = (s32)(RUNLINK_ROM_DESCS_START - RUNLINK_ROM_SYMS_START);
    s32 base_reloc_bytes = (s32)(RUNLINK_ROM_SYMS_START - RUNLINK_ROM_BASE_RELOC_START);
    OpaquePtr modules_raw;
    JfgRunlinkModuleDesc *modules;
    OpaquePtr syms_raw;
    OpaquePtr base_reloc_buf;
    s32 *reloc_header;
    OpaquePtr slots_raw = &gEngineStateVar_346;
    JfgRunlinkActiveSlot *slots = slots_raw;
    OpaquePtr timers_raw;
    s32 slot_idx;
    s32 mod_idx;

    gEngineDataVar_310 = (s32)(RUNLINK_ROM_STRINGS_END - RUNLINK_ROM_STRINGS_START);

    modules_raw = mmAlloc((s32)(desc_table_bytes + 0x20U), RUNLINK_MM_TAG_DEFAULT);
    runlinkSetModuleDescs(modules_raw);
    modules = modules_raw;
    runlinkRomCopy(RUNLINK_ROM_DESCS_START, &modules[1], (s32)desc_table_bytes);

    syms_raw = mmAlloc(sym_table_bytes, RUNLINK_MM_TAG_DEFAULT);
    gEngineStateVar_339 = syms_raw;
    runlinkRomCopy(RUNLINK_ROM_SYMS_START, syms_raw, sym_table_bytes);

    base_reloc_buf = mmAlloc(base_reloc_bytes, RUNLINK_MM_TAG_DEFAULT);
    gEngineStateVar_338 = base_reloc_buf;
    runlinkRomCopy(RUNLINK_ROM_BASE_RELOC_START, base_reloc_buf, base_reloc_bytes);

    reloc_header = gEngineStateVar_338;
    gEngineStateVar_341 = reloc_header[0];
    gEngineStateVar_338 = reloc_header + 1;
    gEngineStateVar_340 = (s32)((desc_table_bytes >> 5) + 1U);

    for (slot_idx = 0; slot_idx < RUNLINK_NUM_SUSPEND_SLOTS; slot_idx++) {
        slots[slot_idx].module_id = RUNLINK_SLOT_EMPTY;
    }

    timers_raw = mmAlloc(gEngineStateVar_340 * 2, RUNLINK_MM_TAG_DEFAULT);
    gEngineStateVar_348 = timers_raw;
    memset(timers_raw, 0, (size_t)(gEngineStateVar_340 * 2));

    modules[0].loaded_addr = runlinkMainCodeStart();
    modules[0].rom_rel_offset = 0;
    modules[0].text_size = runlinkMainTextSize();
    modules[0].data_size = runlinkMainDataSize();
    modules[0].bss_size = runlinkMainBssSize();
    modules[0].reloc_ext_bytes = (u16)(gEngineStateVar_341 << 3);
    modules[0].reloc_int_bytes = 0;

    for (mod_idx = 1; mod_idx < gEngineStateVar_340; mod_idx++) {
        modules[mod_idx].rom_rel_offset += RUNLINK_ROM_DESCS_END;
    }

    gEngineDataVar_309 = 0;
}

void runlinkSuspendCode(s32 module_id) {
    JfgRunlinkModuleDesc *modules = runlinkGetModuleDescs();
    JfgRunlinkModuleDesc *desc = &modules[module_id];
    OpaquePtr slots_raw = &gEngineStateVar_346;
    JfgRunlinkActiveSlot *slots = slots_raw;
    s32 slot_idx;

    if (desc->loaded_addr == NULL) {
        return;
    }

    for (slot_idx = 0; slot_idx < RUNLINK_NUM_SUSPEND_SLOTS; slot_idx++) {
        if (slots[slot_idx].module_id == RUNLINK_SLOT_EMPTY) {
            s32 prev_delay = mmGetDelay();
            s32 data_bss_reloc_size;

            slots[slot_idx].slot_flags = runlinkOpaqueToAddr(desc->loaded_addr);
            slots[slot_idx].module_id = module_id;
            mmSetDelay(0);
            gEngineDataVar_308 = 1;
            runlinkFreeCode(module_id);
            gEngineDataVar_308 = 0;
            mmSetDelay(prev_delay);

            data_bss_reloc_size = (s32)(desc->data_size + desc->bss_size + desc->reloc_ext_bytes);
            runlinkAllocDataReserveAtAddr(data_bss_reloc_size, slots[slot_idx].slot_flags, desc->text_size, RUNLINK_MM_TAG_RELOC);
            return;
        }
    }
}

void runlinkResumeCode(s32 module_id) {
    JfgRunlinkModuleDesc *modules = runlinkGetModuleDescs();
    JfgRunlinkModuleDesc *desc = &modules[module_id];
    OpaquePtr slots_raw = &gEngineStateVar_346;
    JfgRunlinkActiveSlot *slots = slots_raw;
    OpaquePtr reloc_ctx_raw = &gEngineStateVar_342;
    JfgRunlinkRelocContext *reloc_ctx = reloc_ctx_raw;
    OpaquePtr sym_raw = gEngineStateVar_339;
    const u32 *sym_table = sym_raw;
    JfgRunlinkActiveSlot *slot = NULL;
    JfgRunlinkRelocEntry *int_relocs = NULL;
    JfgRunlinkRelocEntry *ext_relocs;
    u32 int_reloc_count;
    u32 ext_reloc_count;
    u32 reloc_idx;
    s32 prev_delay;
    s32 total_size;
    s32 slot_idx;
    s32 other_id;

    for (slot_idx = 0; slot_idx < RUNLINK_NUM_SUSPEND_SLOTS; slot_idx++) {
        if (slots[slot_idx].module_id == module_id) {
            slot = &slots[slot_idx];
            break;
        }
    }
    if (slot == NULL) {
        return;
    }

    prev_delay = mmGetDelay();
    mmSetDelay(0);
    /* TODO: binary passes (slot->saved_addr + desc->text_size); game_api.h types mmFree(void). */
    mmFree();
    mmSetDelay(prev_delay);

    total_size = (s32)(desc->text_size + desc->data_size + desc->bss_size + desc->reloc_ext_bytes);
    desc->loaded_addr = runlinkAllocAtAddr(total_size, slot->slot_flags, RUNLINK_MM_TAG_RELOC);
    if (desc->loaded_addr == NULL) {
        return;
    }

    if (desc->reloc_int_bytes != 0U) {
        OpaquePtr int_reloc_buf = mmAlloc((s32)desc->reloc_int_bytes, RUNLINK_MM_TAG_RELOC);
        if (int_reloc_buf == NULL) {
            /* TODO: binary passes desc->loaded_addr; game_api.h types mmFree(void). */
            mmFree();
            return;
        }
        int_relocs = int_reloc_buf;
        runlinkRomCopy(
            desc->rom_rel_offset + desc->text_size + desc->data_size + desc->reloc_ext_bytes,
            int_relocs,
            (s32)desc->reloc_int_bytes);
    }

    reloc_ctx->text_base = desc->loaded_addr;
    reloc_ctx->data_base = runlinkByteOffset(reloc_ctx->text_base, desc->text_size);
    reloc_ctx->bss_base = runlinkByteOffset(reloc_ctx->data_base, desc->data_size);
    reloc_ctx->reloc_base = runlinkByteOffset(reloc_ctx->bss_base, desc->bss_size);

    runlinkRomCopy(desc->rom_rel_offset, desc->loaded_addr, (s32)desc->text_size);

    if (int_relocs != NULL) {
        prev_delay = mmGetDelay();
        int_reloc_count = (u32)desc->reloc_int_bytes >> 3;
        for (reloc_idx = 0; reloc_idx < int_reloc_count; reloc_idx++) {
            if ((int_relocs[reloc_idx].encoded_site >> RUNLINK_RELOC_SITE_SHIFT) < desc->text_size) {
                if (boot_helper_18(&int_relocs[reloc_idx]) == RUNLINK_RELOC_HI_LO_PAIR) {
                    reloc_idx++;
                }
            }
        }
        mmSetDelay(0);
        /* TODO: binary passes int_relocs; game_api.h types mmFree(void). */
        mmFree();
        mmSetDelay(prev_delay);
    }

    ext_relocs = reloc_ctx->reloc_base;
    ext_reloc_count = (u32)desc->reloc_ext_bytes >> 3;
    for (reloc_idx = 0; reloc_idx < ext_reloc_count; reloc_idx++) {
        if ((ext_relocs[reloc_idx].encoded_site >> RUNLINK_RELOC_SITE_SHIFT) < desc->text_size) {
            if (boot_helper_18(&ext_relocs[reloc_idx]) == RUNLINK_RELOC_HI_LO_PAIR) {
                reloc_idx++;
            }
        }
    }

    for (other_id = 0; other_id < gEngineStateVar_340; other_id++) {
        JfgRunlinkModuleDesc *other_desc = &modules[other_id];
        JfgRunlinkRelocEntry *other_relocs;
        s32 other_reloc_count;
        s32 other_idx;

        if (other_desc->loaded_addr == NULL || other_id == module_id) {
            continue;
        }

        if (other_id == 0) {
            OpaquePtr base_relocs_raw = gEngineStateVar_338;
            reloc_ctx->text_base = runlinkMainCodeStart();
            reloc_ctx->data_base = &tuneSeqPlayer;
            reloc_ctx->bss_base = &gEngineStateVar_1;
            other_relocs = base_relocs_raw;
            reloc_ctx->reloc_base = other_relocs;
            other_reloc_count = gEngineStateVar_341;
        } else {
            reloc_ctx->text_base = other_desc->loaded_addr;
            reloc_ctx->data_base = runlinkByteOffset(reloc_ctx->text_base, other_desc->text_size);
            reloc_ctx->bss_base = runlinkByteOffset(reloc_ctx->data_base, other_desc->data_size);
            other_relocs = runlinkByteOffset(reloc_ctx->bss_base, other_desc->bss_size);
            reloc_ctx->reloc_base = other_relocs;
            other_reloc_count = (s32)((u32)other_desc->reloc_ext_bytes >> 3);
        }

        for (other_idx = 0; other_idx < other_reloc_count; other_idx++) {
            u32 sym_word = sym_table[other_relocs[other_idx].symbol_or_offset];
            u32 target_module = sym_word >> 20;
            u32 section_type = other_relocs[other_idx].encoded_site & RUNLINK_RELOC_SECTION_MASK;

            if (target_module >= RUNLINK_EXT_SYM_THRESHOLD) {
                target_module = 0;
            }

            if (target_module == (u32)module_id &&
                (section_type == 0U || section_type == RUNLINK_RELOC_SECTION_DATA)) {
                if (boot_helper_18(&other_relocs[other_idx]) == RUNLINK_RELOC_HI_LO_PAIR) {
                    other_idx++;
                }
            }
        }
    }

    slot->module_id = RUNLINK_SLOT_EMPTY;
}

s32 runlinkResumeAll(void) {
    OpaquePtr slots_raw = &gEngineStateVar_346;
    JfgRunlinkActiveSlot *slots = slots_raw;
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < RUNLINK_NUM_SUSPEND_SLOTS; slot_idx++) {
        if (slots[slot_idx].module_id != RUNLINK_SLOT_EMPTY) {
            runlinkResumeCode(slots[slot_idx].module_id);
        }
    }

    return 0;
}

void runlinkSetDestructTimer(s32 module_id, s32 destruct_timer, s32 grace_timer) {
    OpaquePtr timers_raw = gEngineStateVar_348;
    u16 *timers = timers_raw;
    u32 entry = ((u32)destruct_timer << RUNLINK_TIMER_DESTRUCT_SHIFT) |
                ((u32)grace_timer & RUNLINK_TIMER_GRACE_MASK);

    timers[module_id] = (u16)entry;
}

void runlinkTick(void) {
    OpaquePtr timers_raw = gEngineStateVar_348;
    u16 *timers = timers_raw;
    s32 module_id;

    if (gEngineDataVar_311 == 0 || gEngineStateVar_340 <= 0) {
        return;
    }

    for (module_id = gEngineStateVar_340 - 1; module_id >= 0; module_id--) {
        u16 entry = timers[module_id];
        u32 grace = entry & RUNLINK_TIMER_GRACE_MASK;
        u32 destruct;

        if (grace != 0U) {
            entry = (u16)((entry & ~RUNLINK_TIMER_GRACE_MASK) |
                          ((grace - 1U) & RUNLINK_TIMER_GRACE_MASK));
            timers[module_id] = entry;
        }

        destruct = (u32)entry >> RUNLINK_TIMER_DESTRUCT_SHIFT;
        if (destruct != 0U) {
            u32 next_destruct = (destruct - 1U) & RUNLINK_TIMER_DESTRUCT_MASK;
            timers[module_id] = (u16)((next_destruct << RUNLINK_TIMER_DESTRUCT_SHIFT) |
                                      (entry & RUNLINK_TIMER_GRACE_MASK));
            if (next_destruct == 0U) {
                runlinkFreeCode(module_id);
            }
        }
    }
}

s32 runlinkLowMemoryPanic(void) {
    OpaquePtr timers_raw = gEngineStateVar_348;
    u16 *timers = timers_raw;
    s32 module_id;

    if (gEngineStateVar_340 <= 0) {
        return 0;
    }

    for (module_id = gEngineStateVar_340 - 1; module_id >= 0; module_id--) {
        u16 entry = timers[module_id];

        if ((entry >> RUNLINK_TIMER_DESTRUCT_SHIFT) != 0 &&
            (entry & RUNLINK_TIMER_GRACE_MASK) == 0U) {
            runlinkFreeCode(module_id);
            timers[module_id] = 0;
        }
    }

    return 0;
}
