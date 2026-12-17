/* Iterative track and object polygon-plane/edge collision intersection solver. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b10.h"

s32 trackGetIntersect(
    s32 obj_word,
    OpaquePtr start_pos_raw,
    OpaquePtr end_pos_raw,
    f32 radius,
    u16 flags,
    OpaquePtr hit_out_raw
) {
    Vec3f *start_pos = start_pos_raw;
    Vec3f *end_pos = end_pos_raw;
    JfgTrackIntersectHit *hit_out = hit_out_raw;
    u32 check_edges = flags & JFG_INTERSECT_FLAG_EDGE;
    u32 single_pass = flags & JFG_INTERSECT_FLAG_SINGLE_PASS;
    s32 any_hit = 0;
    s32 iter_count = 0;

    if (check_edges != 0U) {
        player_helper_1();
        hitPolyEdgeBuffer();
    }

    hit_out->hit_obj = NULL;
    hit_out->hit_flags = 0U;
    hit_out->normal.x = 0.0f;
    hit_out->normal.y = 0.0f;
    hit_out->normal.z = 0.0f;
    hit_out->plane_normal_x = 0.0f;
    hit_out->plane_normal_y = 0.0f;
    hit_out->plane_normal_z = 0.0f;
    hit_out->surface_type = 0U;
    hit_out->surface_flags = 0U;
    hit_out->ceiling_flag = 0U;
    hit_out->hit_sub_type = 0;
    hit_out->hit_dist = gEngineDataVar_616;

    if (single_pass == 0U) {
        s32 iter_hit;

        do {
            iter_hit = 0;

            if (hitPolyPlaneTest(jfgObjWordToOpaque(obj_word), start_pos, end_pos, hit_out, radius, flags, radius) != 0) {
                iter_hit = 1;
                any_hit = 1;
            }
            if (objects_helper_44(start_pos, end_pos, hit_out, radius, flags, radius) != 0) {
                iter_hit = 1;
                any_hit = 1;
            }

            if (check_edges != 0U) {
                if (hitPolyEdgeTest(start_pos, end_pos, hit_out, radius, flags) != 0) {
                    iter_hit = 1;
                    any_hit = 1;
                }
                if (objects_helper_45(start_pos, end_pos, hit_out, radius, flags) != 0) {
                    iter_hit = 1;
                    any_hit = 1;
                }
            }

            if (iter_hit != 0) {
                iter_count++;
                if (iter_count >= JFG_INTERSECT_MAX_ITERATIONS) {
                    iter_hit = 0;
                    *end_pos = *start_pos;
                    any_hit = 0;
                    hit_out->hit_flags = 0U;
                }
            }
        } while (iter_hit != 0);
    }

    return any_hit;
}
