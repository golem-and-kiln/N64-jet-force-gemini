/* Address-to-module and nearest-symbol lookup helper for loaded runlink overlays. */

#include "game_api.h"
#include "subsystems/wave1_pilot_b01.h"

s32 runlinkGetAddressInfo(u32 addr, s32 *out_module, s32 *out_offset, BytePtr *out_name) {
    JfgRunlinkModuleDesc *modules = runlinkModuleTable();
    u32 *sym_table = runlinkSymbolTable();
    s32 module_count;
    s32 mod_idx;

    *out_module = 0;
    *out_offset = 0;
    if (out_name != NULL) {
        *out_name = runlinkDefaultSymbolName();
    }

    if (gEngineDataVar_309 != 0) {
        *out_offset = (s32)(addr + JFG_RUNLINK_PRE_INIT_ADDR_DELTA);
        return 1;
    }

    if (out_name != NULL) {
        s32 sym_count = gEngineDataVar_310;
        BytePtr best_sym_ptr = NULL;
        s32 best_sym_idx = 0;
        s32 sym_idx;

        for (sym_idx = 0; sym_idx < sym_count; sym_idx++) {
            u32 sym_entry = sym_table[sym_idx];
            u32 sym_mod_idx = sym_entry >> JFG_RUNLINK_SYM_MODULE_SHIFT;
            JfgRunlinkModuleDesc *desc = &modules[sym_mod_idx];

            if (desc->loaded_addr != NULL) {
                u32 sym_off = sym_entry & JFG_RUNLINK_SYM_OFFSET_MASK;
                BytePtr base = desc->loaded_addr;
                BytePtr sym_ptr = base + sym_off;

                if ((sym_off <= desc->text_size) &&
                    runlinkPtrAtOrBelowAddr(sym_ptr, addr) &&
                    (best_sym_ptr < sym_ptr)) {
                    best_sym_ptr = sym_ptr;
                    best_sym_idx = sym_idx;
                }
            }
        }

        if (best_sym_ptr != NULL) {
            *out_name = GetSymbolName(best_sym_idx);
        }
    }

    module_count = gEngineStateVar_340;
    for (mod_idx = 0; mod_idx < module_count; mod_idx++) {
        JfgRunlinkModuleDesc *desc = &modules[mod_idx];

        if (runlinkAddressInTextRange(desc->loaded_addr, desc->text_size, addr)) {
            *out_module = mod_idx;
            *out_offset = runlinkAddressOffsetFromBase(addr, desc->loaded_addr);
            return 1;
        }
    }

    return 0;
}
