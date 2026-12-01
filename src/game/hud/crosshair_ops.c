/* Level effect depth-sorting sprite drawer and dynamic cone effect allocation/freeing. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b11.h"

void fxDrawLevelEffects(s32 dl_cursor_addr, s32 mtx_cursor_addr, s32 vtx_cursor_addr, s32 unused_flags) {
    OpaquePtr cam_raw = camGetPtr();
    const JfgHudCamera *cam = cam_raw;
    OpaquePtr pool_raw = &gEngineStateVar_507;
    JfgHudLevelEffect *effects = pool_raw;
    JfgHudLevelEffect *active_effects[JFG_HUD_LEVEL_EFFECT_COUNT];
    f32 dist_sq[JFG_HUD_LEVEL_EFFECT_COUNT];
    s32 active_count = 0;
    s32 sorted;
    s32 i;

    (void)unused_flags;

    for (i = 0; i < JFG_HUD_LEVEL_EFFECT_COUNT; i++) {
        if ((effects[i].type != 0U) && (effects[i].allocated != 0U)) {
            f32 dx = cam->pos.x - effects[i].pos.x;
            f32 dy = cam->pos.y - effects[i].pos.y;
            f32 dz = cam->pos.z - effects[i].pos.z;

            active_effects[active_count] = &effects[i];
            dist_sq[active_count] = (dx * dx) + (dy * dy) + (dz * dz);
            active_count++;
        }
    }

    if (active_count <= 0) {
        return;
    }

    do {
        sorted = 1;
        for (i = 0; i < (active_count - 1); i++) {
            if (dist_sq[i] < dist_sq[i + 1]) {
                f32 swap_dist = dist_sq[i];
                JfgHudLevelEffect *swap_fx = active_effects[i];

                dist_sq[i] = dist_sq[i + 1];
                active_effects[i] = active_effects[i + 1];
                dist_sq[i + 1] = swap_dist;
                active_effects[i + 1] = swap_fx;
                sorted = 0;
            }
        }
    } while (sorted == 0);

    for (i = 0; i < active_count; i++) {
        if (active_effects[i]->type == JFG_HUD_LEVEL_EFFECT_TYPE_SPR) {
            hudDrawLevelEffectSprite(dl_cursor_addr, mtx_cursor_addr, vtx_cursor_addr, active_effects[i]);
        }
    }
}

void fxFreeCone(s32 *cone_raw) {
    OpaquePtr raw = cone_raw;
    JfgHudConeEffect *cone = raw;

    if (cone->tex0 != NULL) {
        texFreeTexture(cone->tex0);
    }
    if (cone->tex1 != NULL) {
        texFreeTexture(cone->tex1);
    }
    /* TODO: binary passes cone in $a0; game_api.h types mmFree(void). */
    mmFree();
}

OpaquePtr fxAllocateCone(
    s16 origin_x,
    s16 origin_y,
    s16 origin_z,
    s16 rot_x,
    s16 rot_y,
    f32 radius,
    f32 length,
    s32 segments,
    s32 tex0_id,
    s32 tex1_id
) {
    s32 tri_bytes;
    s32 vtx_bytes;
    OpaquePtr cone_raw;
    JfgHudConeEffect *cone;
    OpaquePtr payload_raw;
    BytePtr payload;
    OpaquePtr tri_ptr;
    OpaquePtr vtx0_ptr;
    OpaquePtr vtx1_ptr;

    if (segments == 0) {
        tri_bytes = JFG_HUD_CONE_DEFAULT_TRI_BYTES;
        vtx_bytes = JFG_HUD_CONE_DEFAULT_VTX_BYTES;
    } else {
        tri_bytes = segments * (s32)sizeof(JfgHudConeTri);
        vtx_bytes = (segments * (s32)sizeof(JfgHudConeVertex)) + (s32)sizeof(JfgHudConeVertex);
    }

    cone_raw = mmAlloc((s32)sizeof(JfgHudConeEffect) + tri_bytes + (vtx_bytes * 2), -1);
    if (cone_raw == NULL) {
        return NULL;
    }

    cone = cone_raw;
    cone->tex0 = (tex0_id >= 0) ? texLoadTexture(tex0_id) : NULL;
    cone->tex1 = (tex1_id >= 0) ? texLoadTexture(tex1_id) : NULL;

    payload_raw = cone + 1;
    payload = payload_raw;
    tri_ptr = payload;
    vtx0_ptr = payload + tri_bytes;
    vtx1_ptr = payload + tri_bytes + vtx_bytes;

    cone->tri_cmds = tri_ptr;
    cone->vtx_bufs[0] = vtx0_ptr;
    cone->vtx_bufs[1] = vtx1_ptr;
    cone->num_vertices = (u8)(segments + 1);
    cone->active_buf = 0U;
    cone->num_segments = (u8)segments;
    cone->rot_y = rot_y;
    cone->rot_x = rot_x;
    cone->radius = radius;
    cone->length = (s16)length;
    cone->origin_z = origin_z;
    cone->origin_y = origin_y;
    cone->origin_x = origin_x;

    if (cone->num_vertices == 1U) {
        hud_helper_41(cone, origin_x, origin_y, origin_z, rot_x, rot_y, radius, length);
    } else {
        hud_helper_40(cone, origin_x, origin_y, origin_z, rot_x, rot_y, radius, length);
    }
    fxMakeConeTextureCoords(cone, 0);

    return cone;
}
