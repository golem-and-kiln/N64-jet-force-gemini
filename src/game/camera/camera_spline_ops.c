/* Camera viewport reset and scissor/viewport display-list emission. */

#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b04.h"

void camResetView(BytePtr *dl_head) {
    const JfgCamViewportConfig *configs = camGetViewportConfigs();
    s32 width = 0;
    s32 height = 0;

    gEngineStateVar_205 = 4;
    viGetCurrentSize(&width, &height);

    if ((configs[gEngineStateVar_205].flags & 1U) == 0U) {
        JfgGfxCommand *cmd = camAllocGfxCmd(dl_head);
        u32 x_max = (u32)(s32)((f32)(u32)(width - 1) * 4.0f) & 0xFFFU;
        u32 y_max = (u32)(s32)((f32)(u32)(height - 1) * 4.0f) & 0xFFFU;
        u32 half_w = (u32)width >> 1;
        u32 half_h = (u32)height >> 1;

        cmd->word0 = JFG_GFX_SETSCISSOR;
        cmd->word1 = (x_max << 12) | y_max;
        camSetViewport(dl_head, (s32)half_w, (s32)half_h, half_w, half_h);
    } else {
        camSetScissor(dl_head);
        camSetViewport(dl_head, 0, 0, 0U, 0U);
    }

    gEngineStateVar_205 = 0;
}
