/* Light-show main display-list draw pass rendering spark trails and billboard sprites. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b04.h"

void lightShowDraw(BytePtr *dl_cursor, s32 mtx_cursor, s32 vtx_cursor, OpaquePtr obj_raw) {
    JfgLightShowObj *obj = obj_raw;
    JfgLightShowState *state = obj->state_68;
    s32 i = 0;

    camRestoreModelMtx(NULL);
    texDPTextureX(dl_cursor, obj->tex_list_6C[0], JFG_LIGHTSHOW_TEX_FLAGS, 0);

    for (i = 0; i < (s32)state->spark_count; i++) {
        lightshowdraw_step_5(dl_cursor, &state->sparks[i]);
    }

    for (i = 0; i < (s32)state->spark_count; i++) {
        lightshowdraw_step_6(
            dl_cursor,
            mtx_cursor,
            vtx_cursor,
            &state->sparks[i],
            obj->def_40->sprite_ids_AC[0]
        );
    }

    jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_RDPPIPESYNC, 0U);
    jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_SETPRIMCOLOR, 0xFFFFFFFFU);
    jfgEmitGfxCmd(dl_cursor, JFG_GBI_CMD_SETENVCOLOR, 0xFFFFFFFFU);
}
