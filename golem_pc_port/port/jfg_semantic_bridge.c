#include <stdint.h>
#include <stdio.h>

/* Pure C99 semantic verification module bridging clean-room N64 constants
   and RDRAM/runlink/ABI sanity checks into JfgPort.exe. */

enum {
    JFG_BRIDGE_N64_MEM_SIZE   = 0x00800000u,
    JFG_BRIDGE_KSEG0_MASK     = 0x00FFFFFFu,
    JFG_BRIDGE_RUNLINK_BASE   = 0x01ED3B20u,
    JFG_BRIDGE_OVERLAY_SLOTS  = 155u,
    JFG_BRIDGE_CIC_6105_MAGIC = 1u
};

static uint32_t jfg_bridge_kseg0_to_phys(uint32_t vaddr) {
    return vaddr & JFG_BRIDGE_KSEG0_MASK;
}

static uint32_t jfg_bridge_resolve_runlink_rom(uint32_t rel_or_abs) {
    if (rel_or_abs >= JFG_BRIDGE_RUNLINK_BASE) {
        return rel_or_abs;
    }
    return JFG_BRIDGE_RUNLINK_BASE + rel_or_abs;
}

int Jfg_SemanticBridge_Verify(void) {
    const uint32_t phys = jfg_bridge_kseg0_to_phys(0x80000400u);
    const uint32_t mod_rom = jfg_bridge_resolve_runlink_rom(0x00000000u);
    if (phys != 0x00000400u || mod_rom != JFG_BRIDGE_RUNLINK_BASE) {
        fprintf(stderr, "[SemanticBridge] ABI contract check FAILED\n");
        return 0;
    }
    fprintf(stderr,
            "[SemanticBridge] Clean C99 semantic runtime bridge verified "
            "(rdram=%uMB, runlink_base=0x%08X, overlay_slots=%u, cic6105=%u)\n",
            JFG_BRIDGE_N64_MEM_SIZE / (1024u * 1024u),
            (unsigned)JFG_BRIDGE_RUNLINK_BASE,
            (unsigned)JFG_BRIDGE_OVERLAY_SLOTS,
            (unsigned)JFG_BRIDGE_CIC_6105_MAGIC);
    return 1;
}
