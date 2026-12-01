/* Level teardown, per-world level cycling, and per-region object trigger bitflags. */

#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b10.h"

void levelFreeAll(void) {
    const JfgLevelHeader *level;

    fxFreeNightVision(1);
    fxClearLevelEffects();
    rcpSetScreenColour(0U, 0U, 0U);
    /* TODO: binary passes gEngineStateVar_247; game_api.h types mmFree(void). */
    mmFree();
    amAmbientStop();
    freeLights();
    camlightFlush();
    trackFreeAll();
    hitFree();
    amResetAudioMap();
    gEngineDataVar_40 = 0;
    amSetMuteMode(0);

    level = lvlGetCurrentLevel();
    if (level->weather_intensity > 0) {
        freeWeather();
        level = lvlGetCurrentLevel();
    }
    if (level->sky_tex_flag == -1) {
        texFreeTexture(lvlS32ToOpaque(level->sky_tex));
    }

    runlinkFlushModules();
    fxCpuTextureFlush();
}

s32 levelGetNextOfWorld(s32 start_level, s8 world_id) {
    const JfgLevelSummary *summaries = lvlGetSummaries();
    s32 level_count = gEngineStateVar_249;
    s32 next_level = start_level + 1;

    if (next_level >= level_count) {
        next_level = 0;
    }
    while ((next_level != start_level) && (world_id != summaries[next_level].world)) {
        next_level += 1;
        if (next_level >= level_count) {
            next_level = 0;
        }
    }
    return next_level;
}

s32 levelGetPrevOfWorld(s32 start_level, s8 world_id) {
    const JfgLevelSummary *summaries = lvlGetSummaries();
    s32 prev_level = start_level - 1;

    if (prev_level < 0) {
        prev_level = gEngineStateVar_249 - 1;
    }
    while ((prev_level != start_level) && (world_id != summaries[prev_level].world)) {
        prev_level -= 1;
        if (prev_level < 0) {
            prev_level = gEngineStateVar_249 - 1;
        }
    }
    return prev_level;
}

void levelInitRegionFlags(void) {
    JfgRegionFlags *regions = lvlGetAllRegionFlags();
    s32 region_idx;
    s32 byte_idx;

    for (region_idx = 0; region_idx < JFG_MAX_REGION_FLAG_SLOTS; region_idx++) {
        regions[region_idx].next_object_id = 0U;
        for (byte_idx = 0; byte_idx < JFG_REGION_FLAG_BYTES; byte_idx++) {
            regions[region_idx].flags[byte_idx] = 0U;
        }
    }
}

void levelGetRegionFlags(void) {
    const JfgLevelHeader *level = lvlGetCurrentLevel();
    u8 slot = level->region_slot;
    JfgRegionFlags *region;

    if ((s32)slot >= JFG_MAX_REGION_FLAG_SLOTS) {
        gEngineDataVar_192 = NULL;
        return;
    }

    region = &lvlGetAllRegionFlags()[slot];
    lvlSetActiveRegionFlags(region);
    region->next_object_id = 0U;
}

u8 levelGetObjectID(s32 count) {
    JfgRegionFlags *region = lvlGetActiveRegionFlags();
    u8 base_id;
    s32 next_id;

    if (region == NULL) {
        return 0xFFU;
    }

    base_id = region->next_object_id;
    next_id = (s32)base_id + count;
    if (next_id >= (JFG_MAX_REGION_OBJECT_ID + 1)) {
        return 0xFFU;
    }

    region->next_object_id = (u8)next_id;
    return base_id;
}

void levelSetObjectFlag(s32 object_id) {
    JfgRegionFlags *region = lvlGetActiveRegionFlags();

    if (region != NULL) {
        region->flags[object_id >> 3] |= (u8)(1U << (object_id & 7));
    }
}

s32 levelObjectFlagSet(s32 object_id) {
    const JfgLevelHeader *level = lvlGetCurrentLevel();
    const JfgRegionFlags *region = lvlGetActiveRegionFlags();
    u8 region_no = level->region_no;

    if ((region_no == 0U) || (region_no == 0xFFU) || (region == NULL)) {
        return 0;
    }
    return ((region->flags[object_id >> 3] & (u8)(1U << (object_id & 7))) != 0U) ? 1 : 0;
}
