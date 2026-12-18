/* BSP region convexity validation, edge insertion, and integer math helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b04.h"

s32 createbspfromregion_step_1(OpaquePtr region_raw) {
    const JfgBspRegion *region = region_raw;
    const JfgBspRegionEdge *edges = jfgGetBspRegionEdges();
    u16 edge_count = region->edge_count;
    u16 first_idx = region->first_edge_idx;
    u16 edge_idx;

    if ((edge_count == 1U) || (edge_count == 0U)) {
        return 1;
    }

    for (edge_idx = 0U; edge_idx < edge_count; edge_idx++) {
        const JfgBspRegionEdge *cur_edge = &edges[first_idx + edge_idx];
        u16 next_idx = ((u32)edge_idx + 1U < (u32)edge_count) ? (u16)(edge_idx + 1U) : 0U;
        const JfgBspRegionEdge *next_edge = &edges[first_idx + next_idx];
        s16 cur_angle = (s16)Arctanf(cur_edge->z1 - cur_edge->z0, cur_edge->x1 - cur_edge->x0);
        s16 next_angle = (s16)Arctanf(next_edge->z1 - next_edge->z0, next_edge->x1 - next_edge->x0);

        if ((next_edge->x0 != cur_edge->x1) || (next_edge->z0 != cur_edge->z1)) {
            s16 gap_angle = (s16)Arctanf(next_edge->z0 - cur_edge->z1, next_edge->x0 - cur_edge->x1);

            if ((mathDiffAngle((s32)cur_angle, (s32)gap_angle) < 0) ||
                (mathDiffAngle((s32)gap_angle, (s32)next_angle) < 0)) {
                return 0;
            }
        } else if (mathDiffAngle((s32)cur_angle, (s32)next_angle) < 0) {
            return 0;
        }
    }

    return 1;
}

void createbspfromregion_step_2(f32 x0, f32 z0, f32 x1, f32 z1, u8 flag_10, u8 flag_11) {
    s32 edge_count;
    JfgBspRegionEdge *edges;

    if ((x0 == x1) && (z0 == z1)) {
        return;
    }

    edge_count = gMod142_createbspfromregion_bss_4;
    if (edge_count >= JFG_BSP_REGION_MAX_EDGES) {
        for (;;) {
        }
    }

    edges = jfgGetBspRegionEdges();
    edges[edge_count].x0 = x0;
    edges[edge_count].z0 = z0;
    edges[edge_count].x1 = x1;
    edges[edge_count].z1 = z1;
    edges[edge_count].edge_flag_10 = flag_10;
    edges[edge_count].edge_flag_11 = flag_11;
    gMod142_createbspfromregion_bss_4 = edge_count + 1;
}

s32 createbspfromregion_step_3(s32 a, s32 b) {
    if (b < a) {
        return a;
    }
    return b;
}

s32 createbspfromregion_step_4(s32 val) {
    if (val >= 0) {
        return val;
    }
    return -val;
}
