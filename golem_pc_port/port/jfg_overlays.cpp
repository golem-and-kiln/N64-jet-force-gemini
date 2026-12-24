#include "librecomp/overlays.hpp"
#include "librecomp/addresses.hpp"
#include "recomp.h"
#include "librecomp_funcs.h"

#include "../recomp/generated/recomp_overlays.inl"

#include <cstdio>
#include <cstring>
#include <mutex>
#include <vector>

struct JfgActiveOverlay {
    uint32_t rom_addr;
    int32_t ram_addr;
    uint32_t size;
};

namespace {
std::mutex g_ovl_mutex;
std::vector<JfgActiveOverlay> g_active_overlays;

static void register_overlay_cxx_shims(uint32_t rom_addr, int32_t ram_addr) {
    switch (rom_addr) {
    case 0x01F64968u:
        recomp::overlays::add_loaded_function(ram_addr + 0x000, osCic6105SendData);
        recomp::overlays::add_loaded_function(ram_addr + 0x0C8, osCic6105StartGetData);
        recomp::overlays::add_loaded_function(ram_addr + 0x11C, osCic6105GetReadData);
        break;
    case 0x01FA5CD0u: recomp::overlays::add_loaded_function(ram_addr, osCartDmaTest3_6105); break;
    case 0x01FB7578u: recomp::overlays::add_loaded_function(ram_addr, osCartDmaTest4_6105); break;
    case 0x01FC11C0u: recomp::overlays::add_loaded_function(ram_addr, osCartTest3_6105); break;
    case 0x01FD02E8u: recomp::overlays::add_loaded_function(ram_addr, osCartTest4_6105); break;
    case 0x01FDD0A8u: recomp::overlays::add_loaded_function(ram_addr, osRamTest3_6105); break;
    case 0x01FEADB8u: recomp::overlays::add_loaded_function(ram_addr, osRamTest4_6105); break;
    default: break;
    }
}
} // namespace

void jfg_overlays_register(void) {
    recomp::overlays::overlay_section_table_data_t sections{};
    sections.code_sections = section_table;
    sections.num_code_sections = num_sections;
    sections.total_num_sections = num_sections;

    recomp::overlays::overlays_by_index_t ovls{};
    ovls.table = overlay_sections_by_index;
    ovls.len = ARRLEN(overlay_sections_by_index);

    recomp::overlays::register_overlays(sections, ovls);
}

void jfg_overlays_ensure_main_loaded(void) {
    /* librecomp's init() loads overlays within the first 1MB (0x1000 + 1MB).
       JFG's .main section exceeds 1MB, so explicitly ensure section 0 is registered in func_map. */
    for (size_t i = 0; i < num_sections; i++) {
        if (section_table[i].rom_addr == 0x00001000u) {
            if (section_table[i].size > 1024u * 1024u) {
                load_overlays(section_table[i].rom_addr, section_table[i].ram_addr, section_table[i].size);
            }
            break;
        }
    }
}

static void register_runlink_module(int32_t ram_addr, uint32_t raw_rom) {
    if (ram_addr == 0) {
        return;
    }

    const SectionTableEntry *matched = nullptr;
    for (size_t i = 0; i < num_sections; i++) {
        const SectionTableEntry &sec = section_table[i];
        if (sec.rom_addr < 0x01ED0000u) {
            continue; /* Skip .main */
        }
        if (sec.rom_addr == raw_rom || sec.rom_addr == (0x01ED3B20u + raw_rom)) {
            matched = &sec;
            break;
        }
    }

    if (!matched) {
        static int s_miss_logs = 0;
        if (s_miss_logs < 16) {
            fprintf(stderr, "[runlink] Unmatched module load: raw_rom=0x%08X ram=0x%08X\n",
                    raw_rom, static_cast<uint32_t>(ram_addr));
            s_miss_logs++;
        }
        return;
    }

    std::lock_guard<std::mutex> lock(g_ovl_mutex);
    const int32_t ram_end = ram_addr + static_cast<int32_t>(matched->size);
    for (auto it = g_active_overlays.begin(); it != g_active_overlays.end();) {
        const int32_t it_end = it->ram_addr + static_cast<int32_t>(it->size);
        const bool same_rom = (it->rom_addr == matched->rom_addr);
        const bool overlaps = (it->ram_addr < ram_end && it_end > ram_addr);
        if (same_rom || overlaps) {
            unload_overlays(it->ram_addr, it->size);
            it = g_active_overlays.erase(it);
        } else {
            ++it;
        }
    }

    load_overlays(matched->rom_addr, ram_addr, matched->size);
    register_overlay_cxx_shims(matched->rom_addr, ram_addr);
    g_active_overlays.push_back(JfgActiveOverlay{ matched->rom_addr, ram_addr, matched->size });
}

extern "C" void jfg_hook_runlink_load(uint8_t *rdram, recomp_context *ctx) {
    const int32_t ram_addr = static_cast<int32_t>(ctx->r4);
    const uint32_t raw_rom = static_cast<uint32_t>(MEM_W(ctx->r30, 0x4));
    register_runlink_module(ram_addr, raw_rom);
}

extern "C" void jfg_hook_runlink_resume(uint8_t *rdram, recomp_context *ctx) {
    const int32_t ram_addr = static_cast<int32_t>(MEM_W(ctx->r30, 0x0));
    const uint32_t raw_rom = static_cast<uint32_t>(MEM_W(ctx->r30, 0x4));
    register_runlink_module(ram_addr, raw_rom);
}

extern "C" void jfg_hook_runlink_unload(uint8_t *rdram, recomp_context *ctx) {
    (void)rdram;
    const int32_t ram_addr = static_cast<int32_t>(ctx->r4);
    if (ram_addr == 0) {
        return;
    }

    std::lock_guard<std::mutex> lock(g_ovl_mutex);
    for (auto it = g_active_overlays.begin(); it != g_active_overlays.end(); ++it) {
        if (it->ram_addr == ram_addr) {
            unload_overlays(it->ram_addr, it->size);
            g_active_overlays.erase(it);
            break;
        }
    }
}

size_t jfg_overlays_snapshot(JfgActiveOverlay *out, size_t max_count) {
    std::lock_guard<std::mutex> lock(g_ovl_mutex);
    const size_t n = (g_active_overlays.size() < max_count) ? g_active_overlays.size() : max_count;
    if (out && n > 0) {
        memcpy(out, g_active_overlays.data(), n * sizeof(JfgActiveOverlay));
    }
    return n;
}

void jfg_overlays_restore(const JfgActiveOverlay *entries, size_t count) {
    std::lock_guard<std::mutex> lock(g_ovl_mutex);
    for (const auto &e : g_active_overlays) {
        unload_overlays(e.ram_addr, e.size);
    }
    g_active_overlays.clear();

    if (!entries || count == 0) {
        return;
    }
    for (size_t i = 0; i < count; i++) {
        const JfgActiveOverlay &e = entries[i];
        if (e.ram_addr != 0 && e.size > 0) {
            load_overlays(e.rom_addr, e.ram_addr, e.size);
            register_overlay_cxx_shims(e.rom_addr, e.ram_addr);
            g_active_overlays.push_back(e);
        }
    }
}

extern "C" uint32_t jfg_overlays_find_ram_by_rom(uint32_t rom_addr) {
    std::lock_guard<std::mutex> lock(g_ovl_mutex);
    for (const auto &e : g_active_overlays) {
        if (e.rom_addr == rom_addr) {
            return static_cast<uint32_t>(e.ram_addr);
        }
    }
    return 0u;
}
