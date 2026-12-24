/* Particle frame update, terrain bounce resolution, display-list draw dispatch, and spacing-code setter. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b15.h"

void partUpdateParticles(s32 dt) {
    JfgPartCollisionEntry *collision_entries = partGetCollisionEntries();
    JfgPartLine *line_entries = partGetLines();
    Wave3bMenuRenderJfgPartPointStream *stream_entries = partGetPointStreams();
    s32 i;
    s32 list_idx;

    gEngineDataVar_393 = 0U;
    for (i = 0; i < JFG_PART_COLLISION_SLOT_COUNT; i++) {
        collision_entries[i].particle = NULL;
    }

    for (list_idx = 0; list_idx < JFG_PART_LIST_UPDATE_COUNT; list_idx++) {
        JfgPartList *list = partGetList(list_idx);

        if (list != NULL) {
            for (i = 0; i < list->capacity; i++) {
                if (list->particles[i].list_type != JFG_PART_LIST_TYPE_FREE) {
                    render_helper_39(&list->particles[i], dt);
                }
            }
        }
    }

    if (line_entries != NULL) {
        for (i = 0; i < maxlines; i++) {
            if (line_entries[i].active != JFG_PART_STATE_FREE) {
                render_helper_41(partLineAsWords(&line_entries[i]), dt, 0);
            }
        }
    }

    if (stream_entries != NULL) {
        for (i = 0; i < maxpointstreams; i++) {
            if (stream_entries[i].active != JFG_PART_STATE_FREE) {
                render_helper_42(partStreamAsBytesPtr(&stream_entries[i]), dt);
            }
        }
    }

    for (i = 0; i < JFG_PART_COLLISION_SLOT_COUNT; i++) {
        Wave3bMenuRenderJfgParticleV2 *particle = collision_entries[i].particle;

        if (particle != NULL) {
            f32 radius = JFG_PART_COLLIDE_RADIUS;
            JfgPartTrackHit hit;

            partTrackMakePolylist(
                1,
                &collision_entries[i].prev_pos,
                &particle->pos,
                &radius,
                JFG_PART_POLYLIST_FLAGS
            );
            if (trackGetIntersect(0, &collision_entries[i].prev_pos, &particle->pos, radius, 1U, &hit) != 0) {
                f32 speed = sqrtf(
                    (particle->vel.x * particle->vel.x) +
                    (particle->vel.y * particle->vel.y) +
                    (particle->vel.z * particle->vel.z)
                );

                if (hit.normal.y > JFG_PART_FLOOR_NORMAL_Y) {
                    particle->bounce_count++;
                }

                if (speed != 0.0f) {
                    f32 neg_speed = -speed;

                    particle->vel.x /= neg_speed;
                    particle->vel.y /= neg_speed;
                    particle->vel.z /= neg_speed;
                }

                if ((speed < gEngineDataVar_839) && (hit.normal.y > JFG_PART_FLOOR_NORMAL_Y)) {
                    particle->vel.x = 0.0f;
                    particle->vel.y = 0.0f;
                    particle->vel.z = 0.0f;
                    particle->flags |= JFG_PART_FLAG_AT_REST;
                } else {
                    f32 rev_vx = particle->vel.x;
                    f32 rev_vy = particle->vel.y;
                    f32 rev_vz = particle->vel.z;
                    f32 bounce_speed = speed * gEngineDataVar_840;
                    f32 two_dot = 2.0f * (
                        (hit.normal.z * rev_vz) +
                        (hit.normal.x * rev_vx) +
                        (hit.normal.y * rev_vy)
                    );

                    particle->vel.x = ((hit.normal.x * two_dot) - rev_vx) * bounce_speed;
                    particle->vel.y = ((hit.normal.y * two_dot) - rev_vy) * bounce_speed;
                    particle->vel.z = ((hit.normal.z * two_dot) - rev_vz) * bounce_speed;
                }
            }
        }
    }
}

void partDraw(BytePtr *dl_cursor, s32 cam_ctx) {
    BytePtr vtx_cursor = partGetVertexBuffer(gEngineDataVar_391);

    partEmitRdpPipeSync(dl_cursor);
    camSetNo(0);
    partDrawScene(dl_cursor, cam_ctx, &vtx_cursor);
    gEngineDataVar_391 ^= 1;
}

void partNullifyCircularParticleParents(OpaquePtr parent_raw) {
    JfgPartParentObj *parent = parent_raw;
    s32 list_idx;

    for (list_idx = 0; list_idx < JFG_PART_LIST_TOTAL_COUNT; list_idx++) {
        JfgPartList *list = partGetList(list_idx);
        s32 i;

        if (list == NULL) {
            continue;
        }

        for (i = 0; i < list->capacity; i++) {
            Wave3bMenuRenderJfgParticleV2 *particle = &list->particles[i];

            if ((particle->list_type != JFG_PART_LIST_TYPE_FREE) &&
                (particle->motion_mode == JFG_PART_MOTION_CIRCLE)) {
                particle->local_pos.x += parent->pos.x;
                particle->local_pos.y += parent->pos.y;
                particle->local_pos.z += parent->pos.z;
                particle->parent = NULL;
            }
        }
    }
}

void sprintfSetSpacingCodes(s32 spacing_codes) {
    gEngineDataVar_395 = spacing_codes;
}
