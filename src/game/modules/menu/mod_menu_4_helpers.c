/* Implements the pause tribal status screen and weapon D-pad preload/unload helper. */

#include <stdio.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b06.h"

static s32 jfgIsWorldUnlocked(const JfgMenuGameSave *game, s32 world_idx) {
    u32 world_bit = 1U << (u32)world_idx;

    if ((game->chars[1].unlocked_worlds & world_bit) != 0U) {
        return 1;
    }
    if ((mainGetGameFlag(JFG_MENU_FLAG_CHAR_VELA) != 0) &&
        ((game->chars[0].unlocked_worlds & world_bit) != 0U)) {
        return 1;
    }
    if ((mainGetGameFlag(JFG_MENU_FLAG_CHAR_LUPUS) != 0) &&
        ((game->chars[2].unlocked_worlds & world_bit) != 0U)) {
        return 1;
    }
    return 0;
}

static s32 jfgArrayContainsS16(const s16 *items, s32 count, s16 target) {
    s32 i;

    for (i = 0; i < count; i += 1) {
        if (items[i] == target) {
            return 1;
        }
    }
    return 0;
}

void tribalScreen(s32 delta_ticks) {
    JfgMenuLevelState *level = jfgMenuLevelState();
    JfgMenuGameSave *game;
    JfgMenuObjectSlot *objects = jfgMenuCurrentObjects();
    const s8 *tribal_table = jfgMenuTribalTable();
    s32 world_id;
    s16 icon_x;
    s32 move_left = 0;
    s32 move_right = 0;
    s32 prev_world;
    f32 saved_scale;
    u8 regions[JFG_MENU_REGION_BUF_SIZE];
    s32 region_count;
    s32 row_y;
    s32 total_saved = 0;
    s32 total_dead = 0;
    s32 total_remaining = 0;
    s32 total_time = 0;
    char text_buf[36];
    char hours_str[4];
    char mins_str[4];
    char secs_str[4];
    char cs_str[4];
    s32 i;

    frontmenupodiumgettiltlist_step_1();
    camOverrideProjScales(1.0f, 1.0f);
    camSetFOV(JFG_MENU_CAM_FOV_TRIBAL, 1);
    camStandardPersp(jfgMenuGlobalGfxSlot(), jfgMenuGlobalMtxSlot());
    frontDrawObj(0x1F);

    world_id = gMod018_frontmenupodiumgettiltli_bss_13;
    switch (world_id) {
    case JFG_TRIBAL_WORLD_1:
    case JFG_TRIBAL_WORLD_2:
    case JFG_TRIBAL_WORLD_3:
    case JFG_TRIBAL_WORLD_6:
    case JFG_TRIBAL_WORLD_8:
    case JFG_TRIBAL_WORLD_9:
    case JFG_TRIBAL_WORLD_12:
        icon_x = -0x55;
        break;
    default:
        icon_x = -0x46;
        break;
    }
    frontMapDrawWorldIcon(world_id, icon_x, 0x3C, delta_ticks);

    fontUseFont(JFG_MENU_FONT_DEFAULT);
    fontColour(
        JFG_MENU_COLOUR_BYTE_FF,
        JFG_MENU_COLOUR_BYTE_FF,
        JFG_MENU_COLOUR_BYTE_FF,
        JFG_MENU_COLOUR_BYTE_FF,
        JFG_MENU_ALPHA_FULL
    );
    jfgMenuPrintXY(0x5A, 0x5A, frontGetWorldName(gMod018_frontmenupodiumgettiltli_bss_13), 4);

    game = jfgMenuGameSave();
    if (gMod018_frontmenupodiumgettiltli_bss_15 == 0) {
        s8 joy_dx = jfgMenuJoyDxAt(gMod019_pauseupdate_bss_11);

        move_right = (joy_dx >= (JFG_MENU_JOY_AXIS_THRESH + 1));
        move_left = (joy_dx < -JFG_MENU_JOY_AXIS_THRESH);
    }

    prev_world = gMod018_frontmenupodiumgettiltli_bss_13;
    if (move_left != 0) {
        s32 next_world = prev_world - 1;
        s32 found = 0;

        do {
            if (next_world < 0) {
                next_world = JFG_MENU_WORLD_COUNT - 1;
            }
            gMod018_frontmenupodiumgettiltli_bss_13 = next_world;
            if (jfgIsWorldUnlocked(game, next_world) != 0) {
                found = 1;
            }
            next_world = gMod018_frontmenupodiumgettiltli_bss_13 - 1;
        } while (found == 0);

        amSndPlay((gMod018_frontmenupodiumgettiltli_bss_13 != prev_world) ? JFG_MENU_SND_MOVE : JFG_MENU_SND_BUMP, NULL);
    }

    if (move_right != 0) {
        s32 next_world = gMod018_frontmenupodiumgettiltli_bss_13 + 1;
        s32 found = 0;

        do {
            if (next_world >= JFG_MENU_WORLD_COUNT) {
                next_world = 0;
            }
            gMod018_frontmenupodiumgettiltli_bss_13 = next_world;
            if (jfgIsWorldUnlocked(game, next_world) != 0) {
                found = 1;
            }
            next_world = gMod018_frontmenupodiumgettiltli_bss_13 + 1;
        } while (found == 0);

        amSndPlay((gMod018_frontmenupodiumgettiltli_bss_13 != prev_world) ? JFG_MENU_SND_MOVE : JFG_MENU_SND_BUMP, NULL);
    }

    camStandardOrtho(jfgMenuGlobalGfxSlot(), jfgMenuGlobalMtxSlot());

    objects[JFG_MENU_OBJ_TRIBAL_ICON].pos.x = 13.0f;
    objects[JFG_MENU_OBJ_TRIBAL_ICON].pos.y = 68.0f;
    objects[JFG_MENU_OBJ_TRIBAL_ICON].extra = 0.0f;
    frontDrawObj(JFG_MENU_OBJ_TRIBAL_ICON);

    objects[JFG_MENU_OBJ_TRIBAL_ICON].extra = 1.0f;
    objects[JFG_MENU_OBJ_TRIBAL_ICON].pos.x += 41.0f;
    frontDrawObj(JFG_MENU_OBJ_TRIBAL_ICON);

    objects[JFG_MENU_OBJ_TRIBAL_ICON].extra = 2.0f;
    objects[JFG_MENU_OBJ_TRIBAL_ICON].pos.x += 41.0f;
    frontDrawObj(JFG_MENU_OBJ_TRIBAL_ICON);

    saved_scale = objects[JFG_MENU_OBJ_TRIBAL_ICON].scale;
    objects[JFG_MENU_OBJ_TRIBAL_ICON].pos.x = -13.0f;
    objects[JFG_MENU_OBJ_TRIBAL_ICON].pos.y = -5.0f;
    objects[JFG_MENU_OBJ_TRIBAL_ICON].extra = 0.0f;
    objects[JFG_MENU_OBJ_TRIBAL_ICON].scale = saved_scale * JFG_MENU_TRIBAL_ICON_SCALE;
    frontDrawObj(JFG_MENU_OBJ_TRIBAL_ICON);

    objects[JFG_MENU_OBJ_TRIBAL_ICON].extra = 1.0f;
    objects[JFG_MENU_OBJ_TRIBAL_ICON].pos.x += 30.0f;
    frontDrawObj(JFG_MENU_OBJ_TRIBAL_ICON);

    objects[JFG_MENU_OBJ_TRIBAL_ICON].extra = 2.0f;
    objects[JFG_MENU_OBJ_TRIBAL_ICON].pos.x += 30.0f;
    frontDrawObj(JFG_MENU_OBJ_TRIBAL_ICON);
    objects[JFG_MENU_OBJ_TRIBAL_ICON].scale = saved_scale;

    objects[JFG_MENU_OBJ_CLOCK_ICON].pos.x = 18.0f;
    objects[JFG_MENU_OBJ_CLOCK_ICON].pos.y = 28.0f;
    frontDrawObj(JFG_MENU_OBJ_CLOCK_ICON);

    saved_scale = objects[JFG_MENU_OBJ_CLOCK_ICON].scale;
    objects[JFG_MENU_OBJ_CLOCK_ICON].pos.x = 90.0f;
    objects[JFG_MENU_OBJ_CLOCK_ICON].pos.y = -5.0f;
    objects[JFG_MENU_OBJ_CLOCK_ICON].scale = saved_scale * JFG_MENU_TRIBAL_ICON_SCALE;
    frontDrawObj(JFG_MENU_OBJ_CLOCK_ICON);
    objects[JFG_MENU_OBJ_CLOCK_ICON].scale = saved_scale;

    region_count = levelGetWorldRegions(gMod018_frontmenupodiumgettiltli_bss_13, regions);
    row_y = 0x88;
    for (i = 0; i < region_count; i += 1) {
        u8 region_id = regions[i];
        const JfgMenuRegionSaveStats *rstats = &game->regions[region_id];
        u8 saved = rstats->tribals_saved;
        u8 dead = rstats->tribals_dead;
        s32 remaining = ((s32)tribal_table[region_id] - (s32)saved) - (s32)dead;

        total_saved += (s32)saved;
        total_dead += (s32)dead;
        total_remaining += remaining;
        total_time += rstats->best_time;

        jfgMenuPrintXY(0x82, row_y, jfgMenuFrontTextIndexedWord(JFG_MENU_TEXT_REGION_BASE, (s32)region_id), 1);

        sprintf(text_buf, jfgMenuStr(&gMod018_frontmenupodiumgettiltli_data_33), remaining);
        jfgMenuPrintXYStr(0x96, row_y, text_buf, 1);

        sprintf(text_buf, jfgMenuStr(&gMod018_frontmenupodiumgettiltli_data_34), (s32)saved);
        jfgMenuPrintXYStr(0xB4, row_y, text_buf, 1);

        sprintf(text_buf, jfgMenuStr(&gMod018_frontmenupodiumgettiltli_data_35), (s32)dead);
        jfgMenuPrintXYStr(0xD2, row_y, text_buf, 1);

        jfgMenuGetHourTime(rstats->best_time, hours_str, mins_str, secs_str, cs_str);
        sprintf(text_buf, jfgMenuStr(&gMod018_frontmenupodiumgettiltli_data_36), hours_str, mins_str, secs_str);
        jfgMenuPrintXYStr(0x10E, row_y, text_buf, 1);

        row_y += 0x0E;
    }

    if (gMod018_frontmenupodiumgettiltli_bss_13 == (s32)level->world_id) {
        u8 cur_region = level->region_id;

        if ((cur_region != 0xFFU) && (cur_region != 0U)) {
            fontColour(0, JFG_MENU_COLOUR_BYTE_FF, 0, JFG_MENU_COLOUR_BYTE_FF, JFG_MENU_ALPHA_FULL);
            jfgMenuPrintXY(0x82, row_y, jfgMenuFrontTextIndexedWord(JFG_MENU_TEXT_REGION_BASE, (s32)cur_region), 1);

            sprintf(text_buf, jfgMenuStr(&gMod018_frontmenupodiumgettiltli_data_37), (s32)game->cur_tribals_remaining);
            jfgMenuPrintXYStr(0x96, row_y, text_buf, 1);

            sprintf(text_buf, jfgMenuStr(&gMod018_frontmenupodiumgettiltli_data_38), (s32)game->cur_tribals_saved);
            jfgMenuPrintXYStr(0xB4, row_y, text_buf, 1);

            sprintf(text_buf, jfgMenuStr(&gMod018_frontmenupodiumgettiltli_data_39), (s32)game->cur_tribals_dead);
            jfgMenuPrintXYStr(0xD2, row_y, text_buf, 1);

            jfgMenuGetHourTime((s32)game->level_time_ticks, hours_str, mins_str, secs_str, cs_str);
            sprintf(text_buf, jfgMenuStr(&gMod018_frontmenupodiumgettiltli_data_40), hours_str, mins_str, secs_str);
            jfgMenuPrintXYStr(0x10E, row_y, text_buf, 1);

            fontColour(
                JFG_MENU_COLOUR_BYTE_FF,
                JFG_MENU_COLOUR_BYTE_FF,
                JFG_MENU_COLOUR_BYTE_FF,
                JFG_MENU_COLOUR_BYTE_FF,
                JFG_MENU_ALPHA_FULL
            );
        }
    }

    sprintf(text_buf, jfgMenuStr(&gMod018_frontmenupodiumgettiltli_data_41), total_remaining);
    jfgMenuPrintXYStr(0xAF, 0x48, text_buf, 4);

    sprintf(text_buf, jfgMenuStr(&gMod018_frontmenupodiumgettiltli_data_42), total_saved);
    jfgMenuPrintXYStr(0xD8, 0x48, text_buf, 4);

    sprintf(text_buf, jfgMenuStr(&gMod018_frontmenupodiumgettiltli_data_43), total_dead);
    jfgMenuPrintXYStr(0x101, 0x48, text_buf, 4);

    jfgMenuGetHourTime(total_time, hours_str, mins_str, secs_str, cs_str);
    sprintf(text_buf, jfgMenuStr(&gMod018_frontmenupodiumgettiltli_data_44), hours_str, mins_str, secs_str);
    jfgMenuPrintXYStr(0xF0, 0x5A, text_buf, 1);

    if ((joyGetPressed(gMod019_pauseupdate_bss_11) & JFG_MENU_JOY_B_MASK) != 0U) {
        pauseSetScreen(JFG_MENU_PAUSE_SCREEN_MAIN);
        gMod018_frontmenupodiumgettiltli_bss_15 = 1;
    }
}

void weaponScreenSetupDpad(void) {
    JfgMenuGameSave *game = jfgMenuGameSave();
    s16 *dpad_slots = jfgMenuDpadSlots();
    s16 old_unique[JFG_MENU_DPAD_SLOT_COUNT];
    s16 new_unique[JFG_MENU_DPAD_SLOT_COUNT];
    s32 old_count = 0;
    s32 new_count = 0;
    s32 i;

    for (i = 0; i < JFG_MENU_DPAD_SLOT_COUNT; i += 1) {
        s16 item = dpad_slots[i];

        if ((item != -1) && (jfgArrayContainsS16(old_unique, old_count, item) == 0)) {
            old_unique[old_count] = item;
            old_count += 1;
        }
    }

    for (i = 0; i < JFG_MENU_DPAD_SLOT_COUNT; i += 1) {
        s16 item = (s16)(game->dpad_weapons[i] + JFG_MENU_DPAD_WEAPON_OFFSET);

        dpad_slots[i] = item;
        if (jfgArrayContainsS16(new_unique, new_count, item) == 0) {
            new_unique[new_count] = item;
            new_count += 1;
        }
    }

    for (i = 0; i < old_count; i += 1) {
        if (jfgArrayContainsS16(new_unique, new_count, old_unique[i]) == 0) {
            freeFrontEndItem(old_unique[i]);
        }
    }

    for (i = 0; i < new_count; i += 1) {
        if (jfgArrayContainsS16(old_unique, old_count, new_unique[i]) == 0) {
            loadFrontEndItem((s32)new_unique[i]);
        }
    }
}
