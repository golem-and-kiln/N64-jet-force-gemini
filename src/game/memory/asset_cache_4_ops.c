/* ROM DMA copy helper and split-screen border display-list builder. */

#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b01.h"

static void prnEmitBorderRectPair(
    JfgGfxCommand **dl,
    u32 outer_lr,
    u32 outer_ul,
    u32 inner_lr,
    u32 inner_ul
) {
    rcpEmitCmd(dl, JFG_GFX_CMD_OP_SETPRIMCOLOR, 0U);
    rcpEmitCmd(dl, JFG_GFX_CMD_OP_FILLRECT | outer_lr, outer_ul);
    rcpEmitCmd(dl, JFG_GFX_RDPPIPESYNC, 0U);
    rcpEmitCmd(dl, JFG_GFX_CMD_OP_SETPRIMCOLOR, 0xFFU);
    rcpEmitCmd(dl, JFG_GFX_CMD_OP_FILLRECT | inner_lr, inner_ul);
    rcpEmitCmd(dl, JFG_GFX_RDPPIPESYNC, 0U);
}

void romCopy(s32 rom_addr, u32 *ram_dst, s32 size) {
    OpaquePtr dst_opaque = ram_dst;
    BytePtr dst_bytes = dst_opaque;
    s32 remaining = size;
    s32 chunk_size = JFG_ROM_COPY_CHUNK_SIZE;
    s32 dma_msg = 0;

    osInvalDCache(ram_dst, size);

    while (remaining > 0) {
        OpaquePtr chunk_dst = dst_bytes;

        if (remaining < chunk_size) {
            chunk_size = remaining;
        }

        osPiStartDma(&gEngineStateVar_290, 0, 0, rom_addr, chunk_dst, chunk_size, &gEngineStateVar_292);
        osRecvMesg(&gEngineStateVar_292, &dma_msg, 1);

        if (gEngineDataVar_272 != 0) {
            mainPreNMI();
        }

        remaining -= chunk_size;
        rom_addr += chunk_size;
        dst_bytes += chunk_size;
    }
}

void prnBorder(BytePtr *dl_cursor) {
    s32 num_cameras;
    s32 video_mode;
    s32 screen_w = 0;
    s32 screen_h = 0;
    u32 half_w;
    u32 half_h;
    JfgGfxCommand *dl;

    if (TrapDanglingJump(NULL, NULL, 0.0f) == 0) {
        return;
    }

    num_cameras = (s32)mainGetNumberOfCameras();
    video_mode = viGetVideoMode();
    if (num_cameras < 2) {
        return;
    }

    dl = rcpGetDlCursor(dl_cursor);
    viGetCurrentSize(&screen_w, &screen_h);
    half_w = (u32)screen_w >> 1;
    half_h = (u32)screen_h >> 1;

    rcpEmitCmd(&dl, JFG_GFX_CMD_OP_DL, rcpPtrWord(&gEngineDataVar_273));

    if ((num_cameras >= 3) || ((num_cameras == 2) && ((video_mode & 1) == 0) && (frontGet2PlayerSplit() == 0U))) {
        u32 width_bits = ((u32)screen_w & 0x3FFU) << 14;
        prnEmitBorderRectPair(
            &dl,
            width_bits | (((half_h + 2U) & 0x3FFU) << 2),
            ((half_h - 2U) & 0x3FFU) << 2,
            width_bits | (((half_h + 1U) & 0x3FFU) << 2),
            ((half_h - 1U) & 0x3FFU) << 2
        );
    }

    if ((num_cameras >= 3) || ((num_cameras == 2) && (((video_mode & 1) != 0) || (frontGet2PlayerSplit() != 0U)))) {
        u32 height_bits = ((u32)screen_h & 0x3FFU) << 2;
        prnEmitBorderRectPair(
            &dl,
            (((half_w + 2U) & 0x3FFU) << 14) | height_bits,
            ((half_w - 2U) & 0x3FFU) << 14,
            (((half_w + 1U) & 0x3FFU) << 14) | height_bits,
            ((half_w - 1U) & 0x3FFU) << 14
        );
    }

    rcpSetDlCursor(dl_cursor, dl);
    texDPInit(dl_cursor);
}
