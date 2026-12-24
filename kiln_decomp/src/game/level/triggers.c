/* Level table loading, metadata queries, initialization, music, and colour-cycle updates. */

#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b10.h"

void levelGetCounts(void) {
    JfgLevelHeader *scratch_level = mmAlloc((s32)sizeof(JfgLevelHeader), JFG_LEVEL_MM_TAG);
    s32 *rom_offsets = lvlLoadRomTable(JFG_ROM_FILE_LEVEL_OFFSETS);
    s32 *type_counts = lvlGetTypeCounts();
    JfgLevelSummary *summaries;
    s32 entry_count;
    s32 level_count;
    s32 idx;
    s32 *str_offsets;
    s32 first_str_off;
    s32 str_entries;
    s32 str_count;
    s32 blob_size;
    s32 aligned_blob_size;
    BytePtr str_buf;
    OpaquePtr *str_ptrs;

    gEngineStateVar_245 = rom_offsets;
    for (idx = 0; idx < JFG_LEVEL_TYPE_COUNT; idx++) {
        type_counts[idx] = 0;
    }

    entry_count = 0;
    if (rom_offsets[0] != -1) {
        s32 scan_idx = 1;

        do {
            entry_count = scan_idx;
            scan_idx += 1;
        } while (rom_offsets[scan_idx - 1] != -1);
    }

    level_count = entry_count - 1;
    gEngineStateVar_249 = level_count;
    summaries = mmAlloc(level_count * (s32)sizeof(JfgLevelSummary), JFG_LEVEL_MM_TAG);
    lvlSetSummaries(summaries);
    gEngineStateVar_250 = -1;
    lvlSetCurrentLevel(scratch_level);

    for (idx = 0; idx < gEngineStateVar_249; idx++) {
        JfgLevelHeader *level;
        JfgLevelSummary *summary;
        s32 level_type;
        u8 packed;

        lvlPiRomLoadSection(
            JFG_ROM_FILE_LEVEL_DATA,
            lvlGetCurrentLevel(),
            (u32)gEngineStateVar_245[idx],
            (s32)sizeof(JfgLevelHeader)
        );
        level = lvlGetCurrentLevel();

        if (gEngineStateVar_250 < (s32)level->world_id) {
            gEngineStateVar_250 = (s32)level->world_id;
        }

        level_type = (s32)level->level_type;
        if ((level_type >= 0) && (level_type < JFG_LEVEL_TYPE_COUNT)) {
            type_counts[level_type] += 1;
        }

        summary = &summaries[idx];
        summary->type = (u8)level->level_type;
        summary->world = level->world_id;
        summary->region_no = level->region_no;

        packed = summary->packed_flags;
        packed = (u8)(((u32)(s32)level->gfx_index << JFG_LEVEL_SUMMARY_PACK_GFX_SHIFT) | (packed & 0x1FU));
        packed = (u8)((((u32)(s32)level->blur_effect << JFG_LEVEL_SUMMARY_PACK_BLUR_SHIFT) & JFG_LEVEL_SUMMARY_PACK_BLUR_MASK) | (packed & 0xE7U));
        packed = (u8)((level->screen_mode & JFG_LEVEL_SUMMARY_PACK_SCREEN_MASK) | (packed & 0xF8U));
        summary->packed_flags = packed;

        summary->tune = level->tune_id;
    }

    gEngineStateVar_250 += 1;
    /* TODO: binary passes gEngineStateVar_245 then scratch_level; game_api.h types mmFree(void). */
    mmFree();
    mmFree();

    gEngineDataVar_189 = mmAlloc(JFG_LEVEL_NAME_BUF_SIZE, JFG_LEVEL_MM_TAG);
    str_offsets = lvlLoadRomTable(JFG_ROM_FILE_STR_OFFSETS);
    gEngineStateVar_245 = str_offsets;

    first_str_off = str_offsets[0];
    str_entries = 0;
    if (first_str_off != -1) {
        const s32 *cursor = str_offsets;

        do {
            str_entries += 1;
            cursor += 1;
        } while (*cursor != -1);
    }

    str_count = str_entries - 1;
    blob_size = str_offsets[str_count] - first_str_off;
    aligned_blob_size = mmAlign4(blob_size);
    str_buf = mmAlloc(aligned_blob_size + (str_count * 4), JFG_LEVEL_MM_TAG);
    str_ptrs = lvlByteOffset(str_buf, aligned_blob_size);
    gEngineStateVar_248 = str_ptrs;

    lvlPiRomLoadSection(JFG_ROM_FILE_STR_DATA, str_buf, 0U, blob_size);

    for (idx = 0; idx < str_count; idx++) {
        str_ptrs[idx] = lvlByteOffset(str_buf, gEngineStateVar_245[idx]);
    }

    /* TODO: binary passes gEngineStateVar_245; game_api.h types mmFree(void). */
    mmFree();
}

u8 levelNGetType(s32 level_idx) {
    if ((level_idx >= 0) && (level_idx < gEngineStateVar_249)) {
        const JfgLevelSummary *summaries = lvlGetSummaries();

        return summaries[level_idx].type;
    }
    return 0xFFU;
}

u8 levelGetTune(s32 level_idx) {
    if ((level_idx >= 0) && (level_idx < gEngineStateVar_249)) {
        const JfgLevelSummary *summaries = lvlGetSummaries();

        return summaries[level_idx].tune;
    }
    return 0xFFU;
}

s8 levelGetWorld(s32 level_idx) {
    if ((level_idx >= 0) && (level_idx < gEngineStateVar_249)) {
        const JfgLevelSummary *summaries = lvlGetSummaries();

        return summaries[level_idx].world;
    }
    return 0;
}

u8 levelGetRegionNo(s32 level_idx) {
    if ((level_idx >= 0) && (level_idx < gEngineStateVar_249)) {
        const JfgLevelSummary *summaries = lvlGetSummaries();

        return summaries[level_idx].region_no;
    }
    return 0U;
}

s32 levelGetScreenMode(s32 level_idx) {
    if ((level_idx >= 0) && (level_idx < gEngineStateVar_249)) {
        const JfgLevelSummary *summaries = lvlGetSummaries();

        return (s32)(summaries[level_idx].packed_flags & JFG_LEVEL_SUMMARY_PACK_SCREEN_MASK);
    }
    return 0;
}

u32 levelGetBlurEffect(s32 level_idx) {
    if ((level_idx >= 0) && (level_idx < gEngineStateVar_249)) {
        const JfgLevelSummary *summaries = lvlGetSummaries();

        return (u32)((summaries[level_idx].packed_flags >> JFG_LEVEL_SUMMARY_PACK_BLUR_SHIFT) & 3U);
    }
    return 0U;
}

u32 levelGetGfxIndex(s32 level_idx) {
    u32 default_idx = (u32)mainGetNumberOfCameras() - 1U;

    if ((level_idx >= 0) && (level_idx < gEngineStateVar_249)) {
        const JfgLevelSummary *summaries = lvlGetSummaries();
        u32 gfx_idx = (u32)summaries[level_idx].packed_flags >> JFG_LEVEL_SUMMARY_PACK_GFX_SHIFT;

        if (gfx_idx != 0U) {
            return gfx_idx;
        }
    }
    return default_idx;
}

s32 levelGetWorldRegions(s32 world_id, BytePtr out_regions) {
    const JfgLevelSummary *summaries = lvlGetSummaries();
    s32 count = 0;
    s32 i;

    for (i = 0; i < gEngineStateVar_249; i++) {
        if (world_id == (s32)summaries[i].world) {
            u8 region = summaries[i].region_no;

            if ((region != 0U) && (region != 0xFFU)) {
                s32 already_present = 0;
                s32 j;

                for (j = 0; j < count; j++) {
                    if (out_regions[j] == region) {
                        already_present = 1;
                        break;
                    }
                }
                if (already_present == 0) {
                    out_regions[count] = region;
                    count += 1;
                }
            }
        }
    }
    return count;
}

void levelInit(s32 level_idx, s32 entry_id, s32 unused_arg, s32 anim_group) {
    s32 *rom_offsets;
    s32 table_entries;
    s32 start_off;
    s32 size;
    JfgLevelHeader *level;
    Wave3aCamLvlJfgColourCycle *cycles;
    s32 *ambient_handles;
    s16 *ambient_ids;
    s32 free_slot = 0;
    s32 i;
    s32 slot;

    (void)unused_arg;
    rumbleKill(1);
    rom_offsets = lvlLoadRomTable(JFG_ROM_FILE_LEVEL_OFFSETS);
    gEngineStateVar_245 = rom_offsets;
    if (anim_group < 0) {
        anim_group = 0;
    }

    switch (mainGetNumberOfPlayers()) {
        case 2:
            gsSndpLimitVoices(12);
            break;
        case 3:
        case 4:
            gsSndpLimitVoices(16);
            break;
        default:
            gsSndpLimitVoices(8);
            break;
    }

    table_entries = 0;
    if (rom_offsets[0] != -1) {
        const s32 *cursor = rom_offsets;

        do {
            table_entries += 1;
            cursor += 1;
        } while (*cursor != -1);
    }
    if (level_idx >= (table_entries - 1)) {
        level_idx = 0;
    }

    start_off = gEngineStateVar_245[level_idx];
    size = gEngineStateVar_245[level_idx + 1] - start_off;
    level = mmAlloc(size, JFG_LEVEL_MM_TAG);
    lvlSetCurrentLevel(level);
    lvlPiRomLoadSection(JFG_ROM_FILE_LEVEL_DATA, level, (u32)start_off, size);
    mainPreNMI();
    /* TODO: binary passes gEngineStateVar_245; game_api.h types mmFree(void). */
    mmFree();

    gEngineStateVar_246 = level_idx;
    levelGetRegionFlags();

    cycles = lvlGetColourCycles();
    for (i = 0; i < JFG_LEVEL_COLOUR_CYCLE_COUNT; i++) {
        s16 cycle_id = lvlGetCurrentLevel()->colour_cycle_ids[i];

        if (cycle_id != -1) {
            initColourCycle(&cycles[i], (s32)cycle_id);
        }
    }

    level = lvlGetCurrentLevel();
    amTuneVoiceLimit((s32)level->tune_voice_limit);
    amTuneResetFade();
    mainPreNMI();
    setupLights((s32)lvlGetCurrentLevel()->light_count, 8, 16);
    mainPreNMI();
    squadsInitialiseBeforeObjects();
    mainPreNMI();
    hitReset();
    objSetAnimGroup((s16)anim_group);
    mainPreNMI();

    level = lvlGetCurrentLevel();
    lvlTrapSetupTrack(
        level->track_arg_54,
        level->track_arg_58,
        entry_id,
        level->track_arg_56,
        level->track_arg_CA,
        level->track_arg_E8
    );
    mainPreNMI();
    animseqSetupGroup(anim_group);
    mainPreNMI();
    squadsInitialiseAfterObjects();

    level = lvlGetCurrentLevel();
    if ((level->fog_near == 0) &&
        (level->fog_far == 0) &&
        (level->fog_r == 0U) &&
        (level->fog_g == 0U) &&
        (level->fog_b == 0U)) {
        for (i = 0; i < JFG_LEVEL_FOG_COUNT; i++) {
            trackSetFogOff(i);
        }
    } else {
        for (i = 0; i < JFG_LEVEL_FOG_COUNT; i++) {
            level = lvlGetCurrentLevel();
            trackSetFog(
                i,
                level->fog_near,
                level->fog_far,
                level->fog_range_param,
                level->fog_r,
                level->fog_g,
                level->fog_b,
                level->fog_alpha_param
            );
        }
    }

    level = lvlGetCurrentLevel();
    if (level->weather_intensity > 0) {
        setupWeather(
            (s32)level->weather_type,
            (s32)level->weather_intensity,
            (s32)level->weather_vel_x << 8,
            (s32)level->weather_vel_y << 8,
            (s32)level->weather_vel_z << 8,
            (s32)level->weather_param_A4 * 0x101,
            (s32)level->weather_param_A5 * 0x101
        );
        setWeatherLimits(-1, -0x200);
        level = lvlGetCurrentLevel();
    }

    if (level->sky_tex_flag == -1) {
        level->sky_tex = lvlOpaqueToS32(texLoadTexture(level->sky_tex));
        level = lvlGetCurrentLevel();
        level->sky_tex_scroll_x = 0;
        level->sky_tex_scroll_y = 0;
    }

    if (level->mix_cycle_table != -1) {
        level->mix_cycle_table = objGetTable(level->mix_cycle_table);
        resetMixCycle(lvlS32ToOpaque(lvlGetCurrentLevel()->mix_cycle_table));
        level = lvlGetCurrentLevel();
    }

    rcpSetScreenColour(level->screen_r, level->screen_g, level->screen_b);
    viFrameRateReset();
    levelTunePlay(1.0f);

    for (i = 0; i < JFG_LEVEL_FOG_COUNT; i++) {
        camSetNo(i);
        camSetFOV((f32)lvlGetCurrentLevel()->fov, 1);
    }
    camSetNo(0);

    level = lvlGetCurrentLevel();
    if (level->obj_table_E4 == -1) {
        level->obj_table_E4 = 0;
    } else {
        level->obj_table_E4 = objGetTable(level->obj_table_E4);
    }
    mainPreNMI();

    level = lvlGetCurrentLevel();
    if (level->night_vision != 0U) {
        fxInitNightVision(1);
        level = lvlGetCurrentLevel();
    }
    if (level->init_flag_C2 != 0) {
        TrapDanglingJump(NULL, NULL, 0.0f);
        level = lvlGetCurrentLevel();
    }
    if (level->blur_effect != 0) {
        TrapDanglingJump(NULL, NULL, 0.0f);
        level = lvlGetCurrentLevel();
    }
    if (level->init_flag_F7 != 0U) {
        TrapDanglingJump(level, NULL, 0.0f);
        level = lvlGetCurrentLevel();
    }
    if (level->init_timer_101 != 0U) {
        lvlTrapTimedEffect((u32)level->init_timer_101 * 60U, 12.0f);
    }

    mainPreNMI();
    runlinkFreeCode(0x18);
    runlinkFreeCode(0x1E);

    ambient_handles = lvlGetAmbientSndHandles();
    ambient_ids = lvlGetAmbientSndIds();
    level = lvlGetCurrentLevel();

    for (slot = 0; slot < JFG_LEVEL_AMBIENT_SLOTS; slot++) {
        s16 active_id = ambient_ids[slot];
        s32 still_used = 0;

        for (i = 0; i < JFG_LEVEL_AMBIENT_SLOTS; i++) {
            if (level->ambient_snd_ids[i] == active_id) {
                still_used = 1;
            }
        }
        if ((still_used == 0) && (ambient_handles[slot] != 0)) {
            ambient_ids[slot] = -1;
            lvlAmSndStop(ambient_handles[slot]);
        }
    }

    if (TrapDanglingJump(NULL, NULL, 0.0f) == 0) {
        level = lvlGetCurrentLevel();
        level->fog_near = JFG_LEVEL_DEFAULT_FOG_NEAR;
        level->fog_far = JFG_LEVEL_DEFAULT_FOG_FAR;
    }

    level = lvlGetCurrentLevel();
    for (i = 0; i < JFG_LEVEL_AMBIENT_SLOTS; i++) {
        s16 snd_id = level->ambient_snd_ids[i];

        if (snd_id != -1) {
            s32 needs_play = 1;

            for (slot = 0; slot < JFG_LEVEL_AMBIENT_SLOTS; slot++) {
                s16 cur_id = ambient_ids[slot];

                if (snd_id == cur_id) {
                    needs_play = 0;
                    break;
                }
                if (cur_id == -1) {
                    free_slot = slot;
                }
            }
            if (needs_play != 0) {
                amSndPlay((s32)((u16)snd_id), &ambient_handles[free_slot]);
                ambient_ids[free_slot] = lvlGetCurrentLevel()->ambient_snd_ids[i];
            }
        }
    }
}

void levelTunePlay(f32 tempo_scale) {
    const JfgLevelHeader *level = lvlGetCurrentLevel();

    if (level->tune_id != 0U) {
        if (level->tune_id != amTuneGetSeqNo()) {
            amTuneResetChls();
            amTunePlay(lvlGetCurrentLevel()->tune_id);
            amTuneResetFade();
            amTuneScaleTempo(tempo_scale);
            amTuneSetChlMask((s32)lvlGetCurrentLevel()->tune_chl_mask);
        }
    } else {
        amTuneStop();
    }
}

void levelUpdateColourCycling(s32 dt) {
    Wave3aCamLvlJfgColourCycle *cycles = lvlGetColourCycles();
    const JfgLevelHeader *level = lvlGetCurrentLevel();
    s32 i;

    for (i = 0; i < JFG_LEVEL_COLOUR_CYCLE_COUNT; i++) {
        if (level->colour_cycle_ids[i] != -1) {
            updateColourCycle(&cycles[i], dt);
        }
    }
}

s32 * levelGetColourCycling(void) {
    return &gEngineStateVar_253;
}

s32 levelGetNumber(void) {
    return gEngineStateVar_246;
}

u8 levelGetType(void) {
    const JfgLevelHeader *level = lvlGetCurrentLevel();

    return (u8)level->level_type;
}

u8 levelGetCamera(void) {
    const JfgLevelHeader *level = lvlGetCurrentLevel();

    if (level != NULL) {
        return level->camera_id;
    }
    return 0U;
}

s32 * levelGetLevel(void) {
    return gEngineStateVar_247;
}

s32 * levelGetName(s32 level_idx) {
    BytePtr name_buf = lvlGetNameBuffer();

    name_buf[0] = 0U;
    if (level_idx < gEngineStateVar_249) {
        s32 *rom_offsets = lvlLoadRomTable(JFG_ROM_FILE_LEVEL_OFFSETS);

        gEngineStateVar_245 = rom_offsets;
        if (rom_offsets != NULL) {
            lvlPiRomLoadSection(
                JFG_ROM_FILE_LEVEL_DATA,
                gEngineDataVar_189,
                (u32)rom_offsets[level_idx],
                JFG_LEVEL_NAME_BUF_SIZE
            );
            /* TODO: binary passes gEngineStateVar_245; game_api.h types mmFree(void). */
            mmFree();
        }
    }
    return gEngineDataVar_189;
}
