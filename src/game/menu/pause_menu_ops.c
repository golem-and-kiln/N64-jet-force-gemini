/* Pause menu command stream initialization helper. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b04.h"

void menu_helper_10(void) {
    OpaquePtr base_raw = gEngineDataVar_498;
    u8 *base_bytes = base_raw;
    u32 offset = (u32)(*gEngineDataVar_498) & JFG_SUBTITLE_ROM_OFFSET_MASK;
    u8 *stream = base_bytes + offset;

    menuSetCmdStream(stream);
    gEngineDataVar_503 = menu_helper_9();
}
