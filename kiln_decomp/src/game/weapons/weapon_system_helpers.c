/* Radial explosion blast sphere overlap test helper. */

#include "game_api.h"
#include "subsystems/wave1_pilot_b04.h"

s32 explosionBlastHit(f32 x, f32 y, f32 z, f32 hit_radius, s32 exact_center) {
    JfgBlast *blasts;
    s32 i;

    if (gEngineDataVar_108 == 0) {
        return 0;
    }

    blasts = jfgGetBlastTable();
    for (i = 0; i < JFG_MAX_EXPLOSION_BLASTS; i++) {
        if (blasts[i].timer != 0) {
            f32 dx = blasts[i].pos.x - x;
            f32 dy = blasts[i].pos.y - y;
            f32 dz = blasts[i].pos.z - z;
            f32 effective_radius = (exact_center == 0) ? (hit_radius + blasts[i].radius) : hit_radius;
            f32 dist_sq = ((dx * dx) + (dy * dy)) + (dz * dz);

            if (dist_sq < (effective_radius * effective_radius)) {
                return 1;
            }
        }
    }

    return 0;
}
