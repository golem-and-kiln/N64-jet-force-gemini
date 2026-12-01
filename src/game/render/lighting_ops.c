/* Particle-list cleanup and internal lighting-loop entry stubs for the render subsystem. */

#include "game_api.h"
#include "subsystems/wave3b_menu_render_b11.h"

void render_helper_22(void) {
    BytePtr *list_table = jfgGetPartListTable();
    JfgPartLineEffect *line_effects = jfgGetLinesArray();
    JfgPartPointStream *streams = jfgGetPointStreamsArray();
    s32 i;

    for (i = 0; i < JFG_PART_LIST_COUNT; i++) {
        render_helper_24(&list_table[i]);
    }

    gEngineDataVar_389 = 0;

    if (line_effects != NULL) {
        for (i = 0; i < maxlines; i++) {
            if ((line_effects[i].has_texture != 0U) && (line_effects[i].texture != NULL)) {
                texFreeTexture(line_effects[i].texture);
            }
        }
        /* TODO: binary passes lines in $a0; game_api.h types mmFree(void). */
        mmFree();
        lines = NULL;
    }

    if (streams != NULL) {
        for (i = 0; i < maxpointstreams; i++) {
            if ((streams[i].has_texture != 0U) && (streams[i].texture != NULL)) {
                texFreeTexture(streams[i].texture);
            }
        }
        /* TODO: binary passes pointstreams in $a0; game_api.h types mmFree(void). */
        mmFree();
        pointstreams = NULL;
    }

    if (pointpolys != 0U) {
        /* TODO: binary passes pointpolys in $a0; game_api.h types mmFree(void). */
        mmFree();
        pointpolys = 0U;
    }

    if (pointvtxinit != NULL) {
        /* TODO: binary passes pointvtxinit in $a0; game_api.h types mmFree(void). */
        mmFree();
        pointvtxinit = NULL;
    }

    if (trigdatbuffers != NULL) {
        /* TODO: binary passes trigdatbuffers in $a0; game_api.h types mmFree(void). */
        mmFree();
        trigdatbuffers = NULL;
        maxchildtriggerparticles = 0;
    }
}

void render_helper_23(void) {
    JfgPartVerticesState *verts_state = jfgGetPartVerticesState();

    if (verts_state->buffer != NULL) {
        /* TODO: binary passes partvertices.buffer in $a0; game_api.h types mmFree(void). */
        mmFree();
        verts_state->buffer = NULL;
        verts_state->count = 0;
    }
}

void render_helper_24(BytePtr *list_ptr) {
    JfgParticleList *list = jfgPartListFromBytePtr(*list_ptr);
    s32 i;

    if (list == NULL) {
        return;
    }

    for (i = 0; i < list->count; i++) {
        JfgParticleEntry *entry = &list->entries[i];

        switch ((s32)entry->kind) {
        case 2:
            texFreeSprite(entry->resource);
            break;
        case 0:
        case 1:
            texFreeTexture(entry->resource);
            break;
        case 3:
            modFreeModel(entry->resource);
            break;
        default:
            break;
        }
    }

    /* TODO: binary passes list in $a0; game_api.h types mmFree(void). */
    mmFree();
    *list_ptr = NULL;
}

void lightSingleLightEntry(OpaquePtr light_ptr, s32 color_mask) {
    /* Internal assembly entry label inside lightSingleLight; kept as ABI stub. */
    (void)light_ptr;
    (void)color_mask;
}

void lightSingleLightNext(OpaquePtr light_ptr, s32 color_mask) {
    /* Internal assembly entry label inside lightSingleLight; kept as ABI stub. */
    (void)light_ptr;
    (void)color_mask;
}

void lightTwoLightsStep(OpaquePtr light_ptr, s32 color_mask) {
    /* Internal assembly entry label inside lightTwoLights; kept as ABI stub. */
    (void)light_ptr;
    (void)color_mask;
}

void lightMultiLightLoop(OpaquePtr light_ptr) {
    /* Internal assembly entry label inside lightMultiLight; kept as ABI stub. */
    (void)light_ptr;
}

void lightMultiLightCheck(OpaquePtr light_ptr) {
    /* Internal assembly entry label inside lightMultiLight; kept as ABI stub. */
    (void)light_ptr;
}
