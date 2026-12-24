/* Jet Force Gemini objects module (props_10): animation sequence camera, path lookup, and playback controls. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b09.h"

OpaquePtr animseqCamera(s32 cam_idx, OpaquePtr out_cam_raw) {
    JfgAnimCameraNode *src = jfgAnimCamSlots()[cam_idx];

    if (src != NULL) {
        JfgTrackCam *out_cam = out_cam_raw;

        out_cam->pos.x = src->pos.x;
        out_cam->pos.y = src->pos.y;
        out_cam->pos.z = src->pos.z;
        out_cam->block_idx = src->block_idx;
        out_cam->rot_x = (s16)(JFG_CAM_HALF_ROT - (s32)src->rot_x);
        out_cam->rot_y = (s16)(-(s32)src->rot_y);
        out_cam->rot_z = src->rot_z;
        camSetFOV(gEngineDataVar_506, 0);
    }

    return src;
}

void animseqGetPathNumbers(f32 x, f32 y, f32 z, s16 *out_paths, s16 *out_nodes) {
    JfgAnimPathHeader **paths = jfgAnimPathSlots();
    s32 match_count = 0;
    s32 path_idx;
    s32 i;

    for (i = 0; i < JFG_ANIMSEQ_OUT_SLOTS; i++) {
        out_paths[i] = -1;
    }

    if (paths == NULL) {
        return;
    }

    for (path_idx = 0; path_idx < JFG_ANIMSEQ_MAX_PATHS; path_idx++) {
        const JfgAnimPathHeader *path = paths[path_idx];

        if (path != NULL) {
            const Wave4bObjectsJfgAnimPathNode *head = path->head;
            const Wave4bObjectsJfgAnimPathNode *node = head;
            s16 node_idx = 0;

            while (node != NULL) {
                f32 dy = node->pos.y - y;

                if ((dy > -JFG_ANIMSEQ_Y_RANGE) && (dy < JFG_ANIMSEQ_Y_RANGE)) {
                    f32 dx = node->pos.x - x;
                    f32 dz = node->pos.z - z;

                    if (((dx * dx) + (dz * dz)) < JFG_ANIMSEQ_XZ_DIST_SQ) {
                        out_paths[match_count] = (s16)path_idx;
                        out_nodes[match_count] = node_idx;
                        match_count++;
                        if (match_count == JFG_ANIMSEQ_MAX_MATCHES) {
                            return;
                        }
                        break;
                    }
                }

                if ((node->next == head) || (node->next == node)) {
                    node = NULL;
                } else {
                    node = node->next;
                    node_idx++;
                }
            }
        }
    }
}

OpaquePtr animseqWhichPathHasObject(s32 obj_id) {
    JfgAnimPathHeader **paths = jfgAnimPathSlots();
    s32 path_idx;

    for (path_idx = 0; path_idx < JFG_ANIMSEQ_MAX_PATHS; path_idx++) {
        JfgAnimPathHeader *path = paths[path_idx];

        if ((path != NULL) && (path->obj_id == obj_id)) {
            return path;
        }
    }

    return NULL;
}

s32 animseqGetFirstFreeIndex(void) {
    JfgAnimPathHeader **paths = jfgAnimPathSlots();
    s32 path_idx;

    for (path_idx = JFG_ANIMSEQ_MAX_PATHS - 1; path_idx >= 0; path_idx--) {
        if (paths[path_idx] == NULL) {
            return path_idx;
        }
    }

    return -1;
}

void animseqPlay(void) {
    playing = 1;
}

void animseqPause(void) {
    playing = 0;
}
