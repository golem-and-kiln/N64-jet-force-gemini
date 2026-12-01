/* Dynamic overlay (runlink) module loading, relocation patching, dangling jump recovery, and unloading. */

#include "game_api.h"
#include "subsystems/wave1_pilot_b01.h"

static void runlinkApplyRelocations(JfgRunlinkRelocEntry *entries, u32 entry_count) {
    u32 idx = 0U;

    while (idx < entry_count) {
        if (boot_helper_18(&entries[idx]) == JFG_RUNLINK_RELOC_PAIR_CONSUMED) {
            idx++;
        }
        idx++;
    }
}

s32 runlinkDownloadCode(s32 module_id) {
    JfgRunlinkModuleDesc *modules = runlinkModuleTable();
    JfgRunlinkModuleDesc *desc = &modules[module_id];
    JfgRunlinkActiveSlot *active_slots = runlinkActiveSlots();
    JfgRunlinkSectionCache *cache = runlinkSectionCache();
    u32 *sym_table = runlinkSymbolTable();
    JfgRunlinkRelocEntry *internal_relocs = NULL;
    OpaquePtr internal_relocs_buf = NULL;
    u32 alloc_size;
    u32 *loaded_u32;
    s32 *loaded_s32;
    s32 slot_idx;
    s32 module_count;
    s32 other_id;

    if (desc->loaded_addr != NULL) {
        return 1;
    }

    for (slot_idx = 0; slot_idx < JFG_RUNLINK_ACTIVE_SLOT_COUNT; slot_idx++) {
        if (active_slots[slot_idx].module_id == module_id) {
            return 0;
        }
    }

    gEngineDataVar_261 = module_id;
    alloc_size = desc->text_size + desc->data_size + desc->bss_size + desc->reloc_ext_bytes;
    desc->loaded_addr = mmAlloc((s32)alloc_size, JFG_ROM_ALLOC_TAG);
    gEngineDataVar_261 = -1;
    if (desc->loaded_addr == NULL) {
        return 0;
    }

    if (desc->reloc_int_bytes != 0U) {
        u32 int_rom_offset;

        internal_relocs_buf = mmAlloc((s32)desc->reloc_int_bytes, JFG_ROM_ALLOC_TAG);
        internal_relocs = internal_relocs_buf;
        if (internal_relocs_buf == NULL) {
            mmFree();
            return 0;
        }
        int_rom_offset = desc->rom_rel_offset + desc->text_size + desc->data_size + desc->reloc_ext_bytes;
        romCopy((s32)int_rom_offset, internal_relocs_buf, (s32)desc->reloc_int_bytes);
    }

    cache->text_base = desc->loaded_addr;
    cache->data_base = cache->text_base + desc->text_size;
    cache->bss_base = cache->data_base + desc->data_size;
    {
        OpaquePtr reloc_buf = cache->bss_base + desc->bss_size;
        cache->relocs = reloc_buf;
    }

    loaded_u32 = desc->loaded_addr;
    loaded_s32 = desc->loaded_addr;

    if (desc->bss_size == 0U) {
        romCopy((s32)desc->rom_rel_offset,
                loaded_u32,
                (s32)(desc->text_size + desc->data_size + desc->reloc_ext_bytes));
    } else {
        OpaquePtr bss_raw = cache->bss_base;
        OpaquePtr relocs_raw = cache->relocs;
        u32 *bss_words = bss_raw;
        u32 bss_word_count = desc->bss_size >> 2;
        u32 word_idx;

        romCopy((s32)desc->rom_rel_offset,
                loaded_u32,
                (s32)(desc->text_size + desc->data_size));
        for (word_idx = 0U; word_idx < bss_word_count; word_idx++) {
            bss_words[word_idx] = 0U;
        }
        romCopy((s32)(desc->rom_rel_offset + desc->text_size + desc->data_size),
                relocs_raw,
                (s32)desc->reloc_ext_bytes);
    }

    osInvalICache(loaded_s32, (s32)desc->text_size);

    if (internal_relocs != NULL) {
        s32 saved_delay = mmGetDelay();

        runlinkApplyRelocations(internal_relocs, (u32)desc->reloc_int_bytes >> 3);
        mmSetDelay(0);
        mmFree();
        mmSetDelay(saved_delay);
    }

    runlinkApplyRelocations(cache->relocs, (u32)desc->reloc_ext_bytes >> 3);

    module_count = gEngineStateVar_340;
    for (other_id = 0; other_id < module_count; other_id++) {
        JfgRunlinkModuleDesc *other_desc = &modules[other_id];

        if ((other_desc->loaded_addr != NULL) && (other_id != module_id)) {
            s32 other_reloc_count = runlinkLoadModuleSections(other_id, other_desc, cache);
            JfgRunlinkRelocEntry *other_relocs = cache->relocs;
            s32 reloc_idx = 0;

            while (reloc_idx < other_reloc_count) {
                JfgRunlinkRelocEntry *entry = &other_relocs[reloc_idx];
                u32 sym_module = sym_table[entry->symbol_or_offset] >> JFG_RUNLINK_SYM_MODULE_SHIFT;

                if (sym_module >= JFG_RUNLINK_MAIN_MODULE_CUTOFF) {
                    sym_module = 0U;
                }
                if ((s32)sym_module == module_id) {
                    u32 section = entry->encoded_site & JFG_RUNLINK_RELOC_SECTION_MASK;

                    if ((section == JFG_RUNLINK_RELOC_SECTION_TEXT) ||
                        (section == JFG_RUNLINK_RELOC_SECTION_DATA)) {
                        if (boot_helper_18(entry) == JFG_RUNLINK_RELOC_PAIR_CONSUMED) {
                            reloc_idx++;
                        }
                    }
                }
                reloc_idx++;
            }
        }
    }

    if (desc->init_offset != JFG_RUNLINK_NO_CALLBACK_OFFSET) {
        runlinkInvokeModuleFn(desc->loaded_addr, desc->init_offset);
    }

    return 1;
}

s32 runlinkEnsureJumpIsValid(s32 *jump_slot) {
    JfgRunlinkModuleDesc *modules;
    JfgRunlinkSectionCache *cache;
    u32 *sym_table;
    s32 module_count;
    s32 mod_idx;

    if (!runlinkIsTrapDanglingJump(jump_slot)) {
        return 0;
    }

    modules = runlinkModuleTable();
    cache = runlinkSectionCache();
    sym_table = runlinkSymbolTable();
    module_count = gEngineStateVar_340;

    for (mod_idx = 0; mod_idx < module_count; mod_idx++) {
        JfgRunlinkModuleDesc *desc = &modules[mod_idx];

        if (desc->loaded_addr != NULL) {
            s32 reloc_count = runlinkLoadModuleSections(mod_idx, desc, cache);
            JfgRunlinkRelocEntry *relocs = cache->relocs;
            s32 reloc_idx;

            for (reloc_idx = 0; reloc_idx < reloc_count; reloc_idx++) {
                JfgRunlinkRelocEntry *entry = &relocs[reloc_idx];
                BytePtr base = ((entry->encoded_site & JFG_RUNLINK_RELOC_SECTION_MASK) == JFG_RUNLINK_RELOC_SECTION_DATA)
                    ? cache->data_base
                    : cache->text_base;
                OpaquePtr site = base + (entry->encoded_site >> JFG_RUNLINK_RELOC_SITE_SHIFT);

                if (jump_slot == site) {
                    u32 target_module = sym_table[entry->symbol_or_offset] >> JFG_RUNLINK_SYM_MODULE_SHIFT;

                    if (target_module >= JFG_RUNLINK_MAIN_MODULE_CUTOFF) {
                        target_module = 0U;
                    }
                    runlinkDownloadCode((s32)target_module);
                    return 1;
                }
            }
        }
    }

    return 0;
}

s32 runlinkIsModuleLoaded(s32 module_id) {
    JfgRunlinkModuleDesc *modules = runlinkModuleTable();
    return modules[module_id].loaded_addr != NULL;
}

void runlink_helper_1(s32 module_id) {
    JfgRunlinkModuleDesc *modules = runlinkModuleTable();
    JfgRunlinkModuleDesc *desc = &modules[module_id];
    JfgRunlinkActiveSlot *active_slots = runlinkActiveSlots();
    OpaquePtr loaded_addr;
    s32 slot_idx;

    if (desc->exit_offset == JFG_RUNLINK_NO_CALLBACK_OFFSET) {
        return;
    }

    loaded_addr = desc->loaded_addr;
    if (loaded_addr == NULL) {
        for (slot_idx = 0; slot_idx < JFG_RUNLINK_ACTIVE_SLOT_COUNT; slot_idx++) {
            if (module_id == active_slots[slot_idx].module_id) {
                runlinkResumeCode(module_id);
                loaded_addr = desc->loaded_addr;
                break;
            }
        }
    }

    if (loaded_addr != NULL) {
        runlinkInvokeModuleFn(loaded_addr, desc->exit_offset);
    }
}

u32 runlinkFreeCode(s32 module_id) {
    JfgRunlinkModuleDesc *modules = runlinkModuleTable();
    JfgRunlinkModuleDesc *desc = &modules[module_id];
    JfgRunlinkActiveSlot *active_slots = runlinkActiveSlots();
    JfgRunlinkSectionCache *cache = runlinkSectionCache();
    u32 *sym_table = runlinkSymbolTable();
    u16 *timers;
    s32 module_count;
    s32 other_id;

    if (gEngineDataVar_308 == 0) {
        runlink_helper_1(module_id);
    }

    if (desc->loaded_addr == NULL) {
        s32 slot_idx;

        for (slot_idx = 0; slot_idx < JFG_RUNLINK_ACTIVE_SLOT_COUNT; slot_idx++) {
            if (module_id == active_slots[slot_idx].module_id) {
                mmFree();
                active_slots[slot_idx].module_id = JFG_RUNLINK_EMPTY_SLOT_ID;
                break;
            }
        }
        return 0U;
    }

    mmFree();
    desc->loaded_addr = NULL;

    timers = runlinkModuleTimers();
    timers[module_id] = 0U;

    module_count = gEngineStateVar_340;
    for (other_id = 0; other_id < module_count; other_id++) {
        JfgRunlinkModuleDesc *other_desc = &modules[other_id];

        if ((other_desc->loaded_addr != NULL) && (other_id != module_id)) {
            s32 reloc_count = runlinkLoadModuleSections(other_id, other_desc, cache);
            JfgRunlinkRelocEntry *entries = cache->relocs;
            s32 reloc_idx;

            for (reloc_idx = 0; reloc_idx < reloc_count; reloc_idx++) {
                JfgRunlinkRelocEntry *entry = &entries[reloc_idx];
                u32 sym_module = sym_table[entry->symbol_or_offset] >> JFG_RUNLINK_SYM_MODULE_SHIFT;
                u32 section = entry->encoded_site & JFG_RUNLINK_RELOC_SECTION_MASK;

                if (sym_module >= JFG_RUNLINK_MAIN_MODULE_CUTOFF) {
                    sym_module = 0U;
                }
                if ((s32)sym_module == module_id) {
                    BytePtr site_addr;
                    u32 reloc_type;
                    u16 patch_val;

                    if (section == JFG_RUNLINK_RELOC_SECTION_DATA) {
                        entry->encoded_site &= ~JFG_RUNLINK_RELOC_SECTION_MASK;
                        site_addr = cache->data_base + (entry->encoded_site >> JFG_RUNLINK_RELOC_SITE_SHIFT);
                    } else {
                        site_addr = cache->text_base + (entry->encoded_site >> JFG_RUNLINK_RELOC_SITE_SHIFT);
                    }
                    reloc_type = (entry->encoded_site >> JFG_RUNLINK_RELOC_TYPE_SHIFT) & JFG_RUNLINK_RELOC_SECTION_MASK;
                    patch_val = (reloc_type == JFG_RUNLINK_RELOC_TYPE_JUMP) ? runlinkTrapJumpLow16() : 0U;
                    boot_helper_17(site_addr, patch_val, (s32)reloc_type);
                }
                entry->encoded_site = (entry->encoded_site & ~JFG_RUNLINK_RELOC_SECTION_MASK) | section;
            }
        }
    }

    return 0U;
}
