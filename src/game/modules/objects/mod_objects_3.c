/* Spark pool clear, physics integration, depth-sorting, and tracer rendering. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b18.h"

void sparkFreeAll(void) {
    JfgSpark **pool = jfgSparkGetPool();

    while (gMod009_frontcleanupmap_bss_2 != 0) {
        sparkFree(pool[0]);
    }
}

void sparkUpdate(s32 delta_frames) {
    JfgSpark **pool = jfgSparkGetPool();
    f32 gravity = jfgSparkGetGravity();
    s32 idx;

    if (delta_frames == 0) {
        return;
    }

    idx = 0;
    while (idx < gMod009_frontcleanupmap_bss_2) {
        JfgSpark *spark = pool[idx];

        spark->life = (s16)(spark->life - delta_frames);
        if (spark->life > 0) {
            s32 step;
            u8 alpha;

            spark->prev_pos = spark->pos;
            for (step = 0; step < delta_frames; step++) {
                spark->pos.x += spark->vel.x;
                spark->pos.y += spark->vel.y;
                spark->pos.z += spark->vel.z;
                spark->vel.y -= gravity;
            }

            alpha = (spark->life < JFG_SPARK_FADE_THRESHOLD)
                ? (u8)(((s32)spark->max_alpha * (s32)spark->life) >> 5)
                : (u8)spark->max_alpha;
            spark->prim_color = (spark->prim_color & ~0xFFU) | (u32)alpha;
            idx++;
        } else {
            sparkFree(spark);
        }
    }
}

s32 sparkDraw(s32 dl_ptr_word, s32 vtx_ptr_word) {
    JfgSpark **pool = jfgSparkGetPool();
    s32 count = gMod009_frontcleanupmap_bss_2;
    f32 proj_z[JFG_SPARK_MAX_SINGLEPLAYER];
    s32 pass;
    s32 idx;
    s32 result;

    for (idx = 0; idx < count; idx++) {
        JfgSpark *spark = pool[idx];
        proj_z[idx] = camGetProjZ(spark->pos.x, spark->pos.y, spark->pos.z);
    }

    for (pass = count - 1; pass > 0; pass--) {
        for (idx = 0; idx < pass; idx++) {
            if (proj_z[idx + 1] < proj_z[idx]) {
                f32 tmp_z = proj_z[idx];
                JfgSpark *tmp_spark = pool[idx];

                proj_z[idx] = proj_z[idx + 1];
                proj_z[idx + 1] = tmp_z;
                pool[idx] = pool[idx + 1];
                pool[idx + 1] = tmp_spark;
            }
        }
    }

    result = count;
    for (idx = 0; idx < count; idx++) {
        result = jfgSparkDrawTracer(dl_ptr_word, vtx_ptr_word, pool[idx]);
    }

    return result;
}
