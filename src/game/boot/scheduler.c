/* Squadron event forwarding, runlink relocation patching, symbol name lookup, and CIC6105 boot RAM checks. */

#include "game_api.h"
#include "subsystems/wave1_pilot_b07.h"

static void bootApplyRelocInstruction(JfgMipsInsn *insn, u32 value, s32 reloc_kind) {
    u32 kind = (u32)reloc_kind & 0xFFU;

    switch (kind) {
    case JFG_RELOC_KIND_WORD32:
        insn->word = value;
        break;
    case JFG_RELOC_KIND_JUMP26:
        insn->word = (insn->word & 0xFC000000U) | ((value >> 2) & 0x03FFFFFFU);
        break;
    case JFG_RELOC_KIND_HI16: {
        u16 hi16 = (u16)(value >> 16);
        if ((value & 0x8000U) != 0U) {
            hi16 = (u16)(hi16 + 1U);
        }
        insn->parts.imm16 = hi16;
        break;
    }
    case JFG_RELOC_KIND_LO16:
        insn->parts.imm16 = (u16)value;
        break;
    default:
        break;
    }

    osWritebackDCache(insn, 4);
    osInvalICache(&insn->s32_word, 4);
}

void squadsAddInterestingEvent(s32 event_obj, s16 event_type, s16 range_val, s16 extra_val, u8 flag_a, u8 flag_b, u8 flag_c) {
    (void)event_obj;
    (void)event_type;
    (void)extra_val;
    (void)flag_a;
    (void)flag_b;
    (void)flag_c;

    if (runlinkIsModuleLoaded(JFG_MODULE_SQUADS) != 0) {
        /* Overlay-3 call site patched at runtime by runlink. */
        TrapDanglingJump(NULL, NULL, (f32)range_val);
    }
}

void CopyStaticsToKernel(OpaquePtr primary_obj_raw, OpaquePtr secondary_obj_raw) {
    JfgSquadronObj *primary_obj = primary_obj_raw;
    JfgSquadronObj *secondary_obj = secondary_obj_raw;

    gEngineStateVar_332 = primary_obj_raw;
    if (primary_obj != NULL) {
        gEngineStateVar_333 = primary_obj->state_ptr;
    } else {
        gEngineStateVar_333 = NULL;
    }

    if (secondary_obj != NULL) {
        gEngineStateVar_334 = &secondary_obj->head.rot_x;
        gEngineStateVar_335 = secondary_obj->state_ptr;
        return;
    }

    gEngineStateVar_334 = NULL;
    gEngineStateVar_335 = NULL;
}

OpaquePtr GetSymbolName(s32 sym_index) {
    static JfgSymNameBuffer sym_name_buf;
    u32 entry_rom_addr = ((u32)sym_index * 4U) + JFG_SYMTAB_OFFSETS_ROM;
    s32 str_rel_offset;
    u32 str_rom_addr;
    u32 align_off;

    romCopy((s32)(entry_rom_addr & ~7U), sym_name_buf.words, 8);
    str_rel_offset = (s32)sym_name_buf.words[(entry_rom_addr & 7U) >> 2];

    str_rom_addr = (u32)str_rel_offset + JFG_SYMTAB_STRINGS_ROM;
    align_off = str_rom_addr & 7U;
    romCopy((s32)(str_rom_addr & ~7U), sym_name_buf.words, 0x60);

    return &sym_name_buf.bytes[align_off];
}

OpaquePtr boot_helper_16(s32 sym_index, s32 mod_index, OpaquePtr reloc_raw, s32 *insn_ptr) {
    JfgRunlinkRelocItem *reloc = reloc_raw;
    JfgRunlinkModuleDesc *mod_table = runlinkGetModuleDescTable();
    u32 sym_entry = (u32)gEngineStateVar_339[sym_index];
    u32 reloc_mode = reloc->site.encoded_site & 0xFU;
    u32 target_mod = sym_entry >> 20;
    s32 section_offset = 0;

    switch (reloc_mode) {
    case JFG_RELOC_MODE_EXTERNAL: {
        u8 *mod_base;

        switch (target_mod) {
        case JFG_SEG_MAIN_DATA_ALT:
        case JFG_SEG_MAIN_DATA:
            target_mod = 0U;
            section_offset = runlinkMainDataSectionOffset();
            break;
        case JFG_SEG_MAIN_BSS:
            target_mod = 0U;
            section_offset = runlinkMainBssSectionOffset();
            break;
        default:
            break;
        }

        mod_base = runlinkGetModuleBase(&mod_table[target_mod]);
        if (mod_base == NULL) {
            u8 reloc_kind = (u8)(reloc->site.parts.flags_byte >> 4);

            if ((reloc_kind == JFG_RELOC_KIND_JUMP26) || (reloc_kind == JFG_RELOC_KIND_WORD32)) {
                return runlinkTrapJumpOpaque();
            }
            return &gEngineStateVar_345;
        }

        return mod_base + (sym_entry & 0xFFFFFU) + section_offset;
    }

    case JFG_RELOC_MODE_SECTION: {
        u8 *mod_base = runlinkGetModuleBase(&mod_table[mod_index]);
        u8 *target_addr = mod_base + reloc->symbol_or_offset;

        if ((reloc->site.parts.flags_byte >> 4) == JFG_RELOC_KIND_WORD32) {
            target_addr += *insn_ptr;
        }
        return target_addr;
    }

    case JFG_RELOC_MODE_JUMP: {
        u8 *mod_base = runlinkGetModuleBase(&mod_table[mod_index]);
        u32 jump_offset = ((u32)*insn_ptr & 0x03FFFFFFU) * 4U;

        return mod_base + jump_offset;
    }

    default:
        return NULL;
    }
}

void boot_helper_17(OpaquePtr insn_raw, u16 value, s32 reloc_kind) {
    JfgMipsInsn *insn = insn_raw;

    bootApplyRelocInstruction(insn, (u32)value, reloc_kind);
}

s32 boot_helper_18(OpaquePtr reloc_raw) {
    JfgRunlinkRelocItem *reloc = reloc_raw;
    JfgRunlinkModuleDesc *mod_table = runlinkGetModuleDescTable();
    u32 site_word = reloc->site.encoded_site;
    u8 flags_byte = reloc->site.parts.flags_byte;
    u32 orig_mode = site_word & 0xFU;
    u32 reloc_kind = (u32)flags_byte >> 4;
    JfgMipsInsn *insn;
    OpaquePtr resolved;
    u32 target_val;

    if (orig_mode == JFG_RELOC_MODE_DATA) {
        reloc->site.parts.flags_byte = (u8)(flags_byte & 0xF0U);
        insn = runlinkRelocSiteData(site_word >> 8);
    } else {
        insn = runlinkRelocSiteText(site_word >> 8);
    }

    resolved = boot_helper_16((s32)reloc->symbol_or_offset, 0, reloc, NULL);
    target_val = jfgOpaqueToU32(resolved);

    if (reloc_kind == JFG_RELOC_KIND_HI16) {
        u32 target_mod = (u32)gEngineStateVar_339[reloc->symbol_or_offset] >> 20;
        JfgMipsInsn *lo_insn;
        s32 lo_imm;
        u32 addend;

        if (target_mod >= 0xFFCU) {
            target_mod = 0U;
        }
        if (((reloc->site.encoded_site & 0xFU) == 0U) &&
            (runlinkGetModuleBase(&mod_table[target_mod]) == NULL)) {
            target_val = jfgOpaqueToU32(&gEngineStateVar_345);
        }

        lo_insn = runlinkRelocSiteText(reloc[1].site.encoded_site >> 8);
        lo_imm = (s16)lo_insn->parts.imm16;
        addend = ((u32)insn->parts.imm16 << 16) + (u32)lo_imm;
        if (addend != jfgOpaqueToU32(&gEngineStateVar_345)) {
            target_val += addend;
        }

        bootApplyRelocInstruction(insn, target_val, JFG_RELOC_KIND_HI16);
        bootApplyRelocInstruction(lo_insn, target_val, JFG_RELOC_KIND_LO16);
        reloc->site.parts.flags_byte = (u8)((orig_mode & 0xFU) | (reloc->site.parts.flags_byte & 0xF0U));
        return 2;
    }

    if (reloc_kind == JFG_RELOC_KIND_LO16) {
        u32 target_mod = (u32)gEngineStateVar_339[reloc->symbol_or_offset] >> 20;

        if (target_mod >= 0xFFCU) {
            target_mod = 0U;
        }
        if (((reloc->site.encoded_site & 0xFU) == 0U) &&
            (runlinkGetModuleBase(&mod_table[target_mod]) == NULL)) {
            target_val = jfgOpaqueToU32(&gEngineStateVar_345);
        }

        target_val += (u32)insn->parts.imm16;
        bootApplyRelocInstruction(insn, target_val, JFG_RELOC_KIND_LO16);
        reloc->site.parts.flags_byte = (u8)((orig_mode & 0xFU) | (reloc->site.parts.flags_byte & 0xF0U));
        return 1;
    }

    bootApplyRelocInstruction(insn, target_val, (s32)(reloc_kind & 0xFFU));
    reloc->site.parts.flags_byte = (u8)((orig_mode & 0xFU) | (reloc->site.parts.flags_byte & 0xF0U));
    return 1;
}

s32 osBootRamTest1_6105(void) {
    s32 matched = 0;

    if (JFG_BOOT_CIC6105_RAM_TEST1_REG == JFG_BOOT_CIC6105_MAGIC1) {
        matched = 1;
    }
    JFG_BOOT_CIC6105_RAM_TEST1_REG = 0U;
    return matched;
}

s32 osBootRamTest2_6105(void) {
    s32 matched = 0;

    if (JFG_BOOT_CIC6105_RAM_TEST2_REG == JFG_BOOT_CIC6105_MAGIC2) {
        matched = 1;
    }
    JFG_BOOT_CIC6105_RAM_TEST2_REG = 0U;
    return matched;
}
