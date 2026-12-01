/* Controller Pak PFS inode page-chain traversal helper (__osPfsGetNextPage). */

#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b18.h"

s32 audio_helper_25(OpaquePtr pfs_raw, BytePtr last_bank, OpaquePtr inode_raw, OpaquePtr unit_raw) {
    JfgPfsHandle *pfs = pfs_raw;
    JfgPfsInode *inode = inode_raw;
    JfgPfsInodeUnit *unit = unit_raw;
    u16 next_ipage;

    if (unit->bank != *last_bank) {
        s32 ret;

        *last_bank = unit->bank;
        ret = __osPfsRWInode(pfs, inode, 0, (s32)unit->bank);
        if (ret != 0) {
            return ret;
        }
    }

    *unit = inode->inode_page[unit->page];
    next_ipage = jfgPfsInodeUnitVal(*unit);

    if (((s32)next_ipage < pfs->inode_start_page) ||
        ((s32)unit->bank >= (s32)pfs->banks) ||
        ((s32)unit->page <= 0) ||
        ((s32)unit->page >= JFG_PFS_INODE_PAGES)) {
        if (next_ipage == JFG_PFS_EOF_PAGE) {
            return JFG_PFS_ERR_INVALID;
        }
        return JFG_PFS_ERR_CONTRFAIL;
    }

    return 0;
}
