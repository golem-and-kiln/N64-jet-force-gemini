/* Jet Force Gemini HUD message queues, instrument visibility, time formatting, and world map initialization. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b00.h"

void instScreenToSpriteCoord(s32 *x, s32 *y) {
    s32 screen_w = 0;
    s32 screen_h = 0;

    viGetCurrentSize(&screen_w, &screen_h);
    *x -= (s32)((u32)screen_w >> 1);
    *y = (s32)((u32)screen_h >> 1) - *y;
}

void instInitMsgQueues(void) {
    JfgInstMsgQueue *queues = jfgInstMsgQueues();
    s8 *bar_y = jfgInstMsgBarY();
    s16 *bar_width = jfgInstMsgBarWidth();
    s32 idx;

    for (idx = 0; idx < JFG_INST_MSG_QUEUE_COUNT; idx++) {
        Jfg_Bzero(&queues[idx], (s32)sizeof(JfgInstMsgQueue));
        queues[idx].current_msg = -1;
        bar_y[idx] = JFG_INST_MSG_BAR_Y_HIDDEN;
        bar_width[idx] = 0;
    }
}

s32 instGetBarY(void) {
    return jfgInstGetBarYAddr();
}

s32 instGetBarWidth(void) {
    return jfgInstGetBarWidthAddr();
}

void instQueueMsg(BytePtr player_ptr, s16 msg_id) {
    s32 player_idx = (s8)*player_ptr;
    JfgInstMsgQueue *queue = &jfgInstMsgQueues()[player_idx];

    if (queue->count == JFG_INST_MSG_QUEUE_CAP) {
        queue->read_idx = (u8)(queue->read_idx + 1U);
        if (queue->read_idx >= JFG_INST_MSG_QUEUE_CAP) {
            queue->read_idx = 0U;
        }
        queue->count = (u8)(queue->count - 1U);
    }

    queue->msgs[queue->write_idx] = msg_id;
    queue->write_idx = (u8)(queue->write_idx + 1U);
    if (queue->write_idx >= JFG_INST_MSG_QUEUE_CAP) {
        queue->write_idx = 0U;
    }
    queue->count = (u8)(queue->count + 1U);
}

void instLockMsg(BytePtr player_ptr, s16 msg_id) {
    s32 player_idx = (s8)*player_ptr;
    JfgInstMsgQueue *queue = &jfgInstMsgQueues()[player_idx];

    queue->locked = 1U;
    queue->current_msg = msg_id;
}

void instUnlockMsg(BytePtr player_ptr) {
    s32 player_idx = (s8)*player_ptr;

    jfgInstMsgQueues()[player_idx].locked = 0U;
}

void instMsgQueueTick(BytePtr player_ptr, s32 delta_ticks) {
    s32 player_idx = (s8)*player_ptr;
    JfgInstMsgQueue *queue = &jfgInstMsgQueues()[player_idx];
    JfgInstFrontObjSlot *slots = jfgInstCurrentObjects();
    s8 *bar_y = jfgInstMsgBarY();
    s16 *bar_width = jfgInstMsgBarWidth();

    if ((queue->timer != 0) || (queue->count != 0U) || (queue->locked != 0U)) {
        if (numberOfPlayers == 1U) {
            if (slots[JFG_INST_MSG_SLOT_1P].pos.x < JFG_INST_MSG_1P_X_SHOWN) {
                slots[JFG_INST_MSG_SLOT_1P].pos.x += (f32)(delta_ticks * 8);
                if (slots[JFG_INST_MSG_SLOT_1P].pos.x > JFG_INST_MSG_1P_X_SHOWN) {
                    slots[JFG_INST_MSG_SLOT_1P].pos.x = JFG_INST_MSG_1P_X_SHOWN;
                }
            }
        } else if (bar_y[player_idx] >= (JFG_INST_MSG_BAR_Y_SHOWN + 1)) {
            s32 cur_idx;

            bar_y[player_idx] = (s8)(bar_y[player_idx] - (delta_ticks * 2));
            cur_idx = (s8)*player_ptr;
            if (bar_y[cur_idx] < JFG_INST_MSG_BAR_Y_SHOWN) {
                bar_y[cur_idx] = JFG_INST_MSG_BAR_Y_SHOWN;
            }
        } else {
            s32 cur_idx;

            bar_width[player_idx] = (s16)(bar_width[player_idx] + (delta_ticks * 4));
            cur_idx = (s8)*player_ptr;
            if (bar_width[cur_idx] >= (JFG_INST_MSG_BAR_WIDTH_MAX + 1)) {
                bar_width[cur_idx] = JFG_INST_MSG_BAR_WIDTH_MAX;
            }
        }

        if (queue->locked == 0U) {
            if ((numberOfPlayers == 1U) || (bar_y[(s8)*player_ptr] == JFG_INST_MSG_BAR_Y_SHOWN)) {
                queue->timer = (s16)(queue->timer - delta_ticks);
            }

            if (queue->timer < 0) {
                if (queue->count == 0U) {
                    queue->timer = 0;
                } else {
                    u8 read_idx = queue->read_idx;

                    queue->timer = (s16)(queue->timer + objTvTimes(JFG_INST_MSG_SHOW_TICKS));
                    queue->read_idx = (u8)(read_idx + 1U);
                    queue->scroll_offset = 0;
                    queue->current_msg = queue->msgs[read_idx];
                    if (queue->read_idx >= JFG_INST_MSG_QUEUE_CAP) {
                        queue->read_idx = 0U;
                    }
                    queue->count = (u8)(queue->count - 1U);
                }
            }
        }
    } else if (numberOfPlayers == 1U) {
        slots[JFG_INST_MSG_SLOT_1P].pos.x -= (f32)(delta_ticks * 8);
        if (slots[JFG_INST_MSG_SLOT_1P].pos.x < JFG_INST_MSG_1P_X_HIDDEN) {
            slots[JFG_INST_MSG_SLOT_1P].pos.x = JFG_INST_MSG_1P_X_HIDDEN;
        }
    } else {
        s32 cur_idx;

        bar_width[player_idx] = (s16)(bar_width[player_idx] - (delta_ticks * 4));
        cur_idx = (s8)*player_ptr;
        if (bar_width[cur_idx] < 0) {
            bar_width[cur_idx] = 0;
            cur_idx = (s8)*player_ptr;
            bar_y[cur_idx] = (s8)(bar_y[cur_idx] + (delta_ticks * 2));
            cur_idx = (s8)*player_ptr;
            if (bar_y[cur_idx] >= (JFG_INST_MSG_BAR_Y_HIDDEN + 1)) {
                bar_y[cur_idx] = JFG_INST_MSG_BAR_Y_HIDDEN;
            }
        }
    }
}

void frontSetInstrumentsHide(s8 hide) {
    hideinstruments = hide;
}

void frontGetTime(s32 frames, s32 out_min_buf, s32 out_sec_buf, s32 out_cs_buf) {
    s32 scaled_frames = frames;
    s32 mins;
    s32 mins_frames;
    s32 secs;
    s32 centisecs;

    if (viFramesPerSecond == JFG_INST_PAL_FPS) {
        scaled_frames = (s32)((f64)(f32)scaled_frames * jfgInstPalScaleFactorA());
    }

    mins = scaled_frames / JFG_INST_FRAMES_PER_MINUTE;
    if (mins < 10) {
        Jfg_FormatBuffer(jfgInstS32ToOpaque(out_min_buf), &gMod006_instlockmsg_data_7, mins);
    } else {
        Jfg_FormatBuffer(jfgInstS32ToOpaque(out_min_buf), &gMod006_instlockmsg_data_8, mins);
    }

    mins_frames = mins * JFG_INST_FRAMES_PER_MINUTE;
    secs = (scaled_frames - mins_frames) / JFG_INST_FRAMES_PER_SECOND;
    if (secs < 10) {
        Jfg_FormatBuffer(jfgInstS32ToOpaque(out_sec_buf), &gMod006_instlockmsg_data_9, secs);
    } else {
        Jfg_FormatBuffer(jfgInstS32ToOpaque(out_sec_buf), &gMod006_instlockmsg_data_10, secs);
    }

    centisecs = (((scaled_frames - (secs * JFG_INST_FRAMES_PER_SECOND)) - mins_frames) * 100) / JFG_INST_FRAMES_PER_SECOND;
    if (centisecs < 10) {
        Jfg_FormatBuffer(jfgInstS32ToOpaque(out_cs_buf), &gMod006_instlockmsg_data_11, centisecs);
    } else {
        Jfg_FormatBuffer(jfgInstS32ToOpaque(out_cs_buf), &gMod006_instlockmsg_data_12, centisecs);
    }
}

void frontGetHourTime(s32 frames, s32 out_hr_buf, s32 out_min_buf, s32 out_sec_buf, s32 out_cs_buf) {
    s32 scaled_frames = frames;
    s32 total_mins;
    s32 disp_mins;
    s32 mins_frames;
    s32 secs;
    s32 centisecs;

    if (viFramesPerSecond == JFG_INST_PAL_FPS) {
        scaled_frames = (s32)((f64)(f32)scaled_frames * jfgInstPalScaleFactorB());
    }

    total_mins = scaled_frames / JFG_INST_FRAMES_PER_MINUTE;
    disp_mins = total_mins % JFG_INST_MINUTES_PER_HOUR;
    if (disp_mins < 10) {
        Jfg_FormatBuffer(jfgInstS32ToOpaque(out_min_buf), &gMod006_instlockmsg_data_13, disp_mins);
    } else {
        Jfg_FormatBuffer(jfgInstS32ToOpaque(out_min_buf), &gMod006_instlockmsg_data_14, disp_mins);
    }

    mins_frames = total_mins * JFG_INST_FRAMES_PER_MINUTE;
    secs = (scaled_frames - mins_frames) / JFG_INST_FRAMES_PER_SECOND;
    if (secs < 10) {
        Jfg_FormatBuffer(jfgInstS32ToOpaque(out_sec_buf), &gMod006_instlockmsg_data_15, secs);
    } else {
        Jfg_FormatBuffer(jfgInstS32ToOpaque(out_sec_buf), &gMod006_instlockmsg_data_16, secs);
    }

    centisecs = (((scaled_frames - (secs * JFG_INST_FRAMES_PER_SECOND)) - mins_frames) * 100) / JFG_INST_FRAMES_PER_SECOND;
    if (centisecs < 10) {
        Jfg_FormatBuffer(jfgInstS32ToOpaque(out_cs_buf), &gMod006_instlockmsg_data_17, centisecs);
    } else {
        Jfg_FormatBuffer(jfgInstS32ToOpaque(out_cs_buf), &gMod006_instlockmsg_data_18, centisecs);
    }

    Jfg_FormatBuffer(jfgInstS32ToOpaque(out_hr_buf), &gMod006_instlockmsg_data_19, total_mins / JFG_INST_MINUTES_PER_HOUR);
}

void frontInitMap(s32 map_mode) {
    JfgMapFrontState *front_state = jfgMapGetFrontState();
    const JfgMapWorldIconDesc *icon_table = jfgMapWorldIconTable();
    JfgMapWorldIcon2D *icons_2d = jfgMapWorldIcons2D();
    JfgInstFrontObjSlot *slots = jfgInstCurrentObjects();
    JfgMapGameSave *game_save;
    s32 entry_idx;
    s32 active_char;
    s32 cur_world;
    s32 found_world;

    if (gMod009_frontcleanupmap_data_18 != 0) {
        return;
    }

    gMod009_frontcleanupmap_bss_22 = map_mode;
    gMod009_frontcleanupmap_bss_23 = (map_mode == 1) ? gMod019_pauseupdate_bss_11 : 0;

    runInOneFrame = 1;
    loadFrontEndList(jfgMapDataList8());
    loadFrontEndList(jfgMapDataList9());
    setupFrontEndList(jfgMapDataList10());
    setupFrontEndList(jfgMapDataList11());

    front_state->map_flag_3A = 0;
    gMod009_frontcleanupmap_bss_10 = 0.0f;
    gMod009_frontcleanupmap_bss_11 = 0.0f;
    gMod009_frontcleanupmap_bss_19 = 0;

    for (entry_idx = 0; entry_idx < JFG_MAP_WORLD_ENTRY_COUNT; entry_idx++) {
        frontcleanupmap_step_9(jfgMapWorldEntryPtr(entry_idx));
    }

    gMod009_frontcleanupmap_bss_18 = (runlinkIsModuleLoaded(JFG_MAP_RUNLINK_MOD_ID) != 0) ? 0 : 1;

    starfieldInit(
        JFG_MAP_STARFIELD_PARAM_0,
        JFG_MAP_STARFIELD_PARAM_1,
        JFG_MAP_STARFIELD_PARAM_2,
        JFG_MAP_STARFIELD_PARAM_3,
        JFG_MAP_STARFIELD_COLOR,
        JFG_MAP_STARFIELD_ALPHA,
        JFG_MAP_STARFIELD_PARAM_3
    );

    gMod009_frontcleanupmap_bss_16 = 0;
    gMod009_frontcleanupmap_data_19 = 0;

    if (icon_table[0].mode == JFG_MAP_ICON_MODE_2D) {
        const JfgMapWorldIcon2D *icon_2d = &icons_2d[icon_table[0].slot_idx];

        gMod009_frontcleanupmap_bss_12 = (f32)((s32)icon_2d->x << 8);
        gMod009_frontcleanupmap_bss_13 = (f32)((s32)icon_2d->y << 8);
    } else {
        const JfgInstFrontObjSlot *slot = &slots[icon_table[0].slot_idx];

        gMod009_frontcleanupmap_bss_12 = slot->pos.x * JFG_MAP_FIXED_POINT_SCALE;
        gMod009_frontcleanupmap_bss_13 = slot->pos.y * JFG_MAP_FIXED_POINT_SCALE;
    }

    gMod009_frontcleanupmap_bss_14 = gMod009_frontcleanupmap_bss_12;
    gMod009_frontcleanupmap_bss_15 = gMod009_frontcleanupmap_bss_13;
    jfgMapSetBss17Float(icon_table[0].param_04);
    gMod009_frontcleanupmap_bss_21 = (s32)icon_table[0].param_08;
    gMod009_frontcleanupmap_bss_20 = 0;

    game_save = mainGetGame();
    if (mainGetGameFlag(JFG_MAP_GAME_FLAG_0) != 0) {
        game_save->flags_1c0 = (u16)(game_save->flags_1c0 | JFG_MAP_FLAG_1C0_BIT);
    }
    if (mainGetGameFlag(JFG_MAP_GAME_FLAG_2) != 0) {
        u16 *flags_2ac = jfgMapGameFlags2AC(game_save);

        *flags_2ac = (u16)(*flags_2ac | JFG_MAP_FLAG_2AC_BIT);
    }

    active_char = (s32)(game_save->current_char & JFG_MAP_CHAR_MASK);
    gMod009_frontcleanupmap_data_21 = active_char;
    frontcleanupmap_step_6(jfgMapGetStep6Context(), (s16)(active_char << 8), 3);
    gMod009_frontcleanupmap_data_18 = 1;

    cur_world = levelGetWorld((s32)(game_save->chars[active_char].level_word_00 >> 5));
    found_world = 0;
    for (entry_idx = 0; (icon_table[entry_idx].mode != JFG_MAP_ICON_END) && (found_world == 0); entry_idx++) {
        if (cur_world == (s32)icon_table[entry_idx].world_id) {
            found_world = 1;
            frontcleanupmap_step_1(entry_idx);
            gMod009_frontcleanupmap_bss_12 = gMod009_frontcleanupmap_bss_14;
            gMod009_frontcleanupmap_bss_13 = gMod009_frontcleanupmap_bss_15;
            gMod009_frontcleanupmap_bss_10 = gMod009_frontcleanupmap_bss_12;
            gMod009_frontcleanupmap_bss_11 = gMod009_frontcleanupmap_bss_13 - JFG_MAP_CAM_Y_OFFSET;
        }
    }

    gMod009_frontcleanupmap_bss_24 = 0;
}

void frontCleanupMap(void) {
    starfieldFree();
    if (gMod009_frontcleanupmap_bss_18 != 0) {
        runlinkFreeCode(JFG_MAP_RUNLINK_MOD_ID);
    }
    freeFrontEndList(jfgMapDataList8());
    freeFrontEndList(jfgMapDataList9());
    runInOneFrame = 0;
    gMod009_frontcleanupmap_data_18 = 0;
}

void frontMapInitWorldIcons(void) {
    s32 entry_idx;

    loadFrontEndList(jfgMapDataList9());
    setupFrontEndList(jfgMapDataList11());
    gMod009_frontcleanupmap_bss_19 = 0;

    for (entry_idx = 0; entry_idx < JFG_MAP_WORLD_ENTRY_COUNT; entry_idx++) {
        frontcleanupmap_step_9(jfgMapWorldEntryPtr(entry_idx));
    }
}

void frontMapDrawWorldIcon(s32 world_id, s16 pos_x, s16 pos_y, s32 icon_rot) {
    const JfgMapWorldIconDesc *icon_table = jfgMapWorldIconTable();
    JfgMapWorldIcon2D *icons_2d = jfgMapWorldIcons2D();
    JfgInstFrontObjSlot *slots = jfgInstCurrentObjects();
    s32 found = 0;
    s32 idx;

    gMod009_frontcleanupmap_bss_10 = 0.0f;
    gMod009_frontcleanupmap_bss_11 = 0.0f;

    for (idx = 0; (icon_table[idx].mode != JFG_MAP_ICON_END) && (found == 0); idx++) {
        if (world_id != (s32)icon_table[idx].world_id) {
            continue;
        }

        found = 1;
        if (icon_table[idx].mode == JFG_MAP_ICON_MODE_2D) {
            JfgMapWorldIcon2D *icon_2d = &icons_2d[icon_table[idx].slot_idx];

            icon_2d->x = pos_x;
            icon_2d->y = pos_y;
            camStandardOrtho(jfgInstGfxCursor(), jfgInstMtxCursor());
            frontcleanupmap_step_2(icon_2d, icon_rot);
            frontcleanupmap_step_4(icon_2d);
        } else {
            s32 rot_128 = icon_rot << 7;
            s32 rot_256 = icon_rot << 8;

            slots[icon_table[idx].slot_idx].pos.x = (f32)pos_x;
            slots[icon_table[idx].slot_idx].pos.y = (f32)pos_y;

            slots[16].rot_x = (s16)(slots[16].rot_x + rot_256);
            slots[17].rot_x = (s16)(slots[17].rot_x + rot_128);
            slots[44].rot_x = (s16)(slots[44].rot_x + rot_128);
            slots[18].rot_x = (s16)(slots[18].rot_x - (icon_rot * 0xA0));
            slots[14].rot_x = (s16)(slots[14].rot_x + rot_256);
            slots[20].rot_x = (s16)(slots[20].rot_x + rot_256);
            slots[43].rot_x = (s16)(slots[43].rot_x + rot_256);
            slots[43].rot_y = (s16)(slots[43].rot_y + (icon_rot << 5));
            slots[15].rot_x = (s16)(slots[15].rot_x + rot_256);

            frontcleanupmap_step_7(icon_table[idx].slot_idx);
        }
    }
}
