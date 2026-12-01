/* N64 controller SI initialization, polling, EPROM save/load dispatch, port remapping, and stick deadzone clamping. */

#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b03.h"

s32 joyInit(void) {
    OpaquePtr statuses_raw = &gEngineStateVar_230;
    OpaquePtr enabled_raw = &gEngineStateVar_241;
    OpaquePtr conn_raw = &connected;
    JfgContStatus *statuses = statuses_raw;
    u8 *enabled = enabled_raw;
    u8 *conn = conn_raw;
    u8 bitpattern = 0U;
    s32 i;

    osCreateMesgQueue(&gEngineStateVar_227, &gEngineStateVar_228, 1);
    osSetEventMesg(5, &gEngineStateVar_227, gEngineStateVar_229);
    osContInit(&gEngineStateVar_227, &bitpattern, &gEngineStateVar_230, &gEngineStateVar_230);
    osContStartReadData(&gEngineStateVar_227);
    joyResetMap();

    for (i = 0; i < JFG_JOY_MAX_PORTS; i++) {
        enabled[i] = 1U;
        conn[i] = 0U;
    }

    numberOfJoypads = 0;
    for (i = 0; i < JFG_JOY_MAX_PORTS; i++) {
        if (((bitpattern & (1U << i)) != 0U) && ((statuses[i].err_no & JFG_CONT_NO_RESPONSE_ERR) == 0U)) {
            conn[i] = 1U;
            numberOfJoypads += 1;
        }
    }

    if (conn[0] != 0U) {
        return 0;
    }

    for (i = 0; i < JFG_JOY_MAX_PORTS; i++) {
        enabled[i] = 0U;
    }
    return -1;
}

s32 joyRead(s32 save_flags, s32 tick_arg) {
    OpaquePtr pads_raw = &gEngineStateVar_231;
    OpaquePtr prev_pads_raw = &gEngineStateVar_234;
    OpaquePtr pressed_raw = &gEngineStateVar_235;
    OpaquePtr released_raw = &gEngineStateVar_236;
    OpaquePtr enabled_raw = &gEngineStateVar_241;
    OpaquePtr conn_raw = &connected;
    JfgContPad *pads = pads_raw;
    JfgContPad *prev_pads = prev_pads_raw;
    u16 *pressed = pressed_raw;
    u16 *released = released_raw;
    u8 *enabled = enabled_raw;
    u8 *conn = conn_raw;
    s32 recv_mesg = 0;
    s32 i;

    if (osRecvMesg(&gEngineStateVar_227, &recv_mesg, 0) == 0) {
        for (i = 0; i < JFG_JOY_MAX_PORTS; i++) {
            prev_pads[i] = pads[i];
        }

        osContGetReadData(&gEngineStateVar_231);
        numberOfJoypads = 0;
        for (i = 0; i < JFG_JOY_MAX_PORTS; i++) {
            if (pads[i].err_no == 0U) {
                conn[i] = 1U;
                numberOfJoypads += 1;
            } else {
                conn[i] = 0U;
            }
        }

        if (save_flags != 0) {
            OpaquePtr game_ptr = mainGetGame();

            if ((save_flags & 0x40000000) != 0) {
                packSaveGameEprom((s8)((save_flags >> 3) & 7), game_ptr);
            }
            if ((save_flags & 0x20000000) != 0) {
                packClearGameEprom((save_flags >> 6) & 7, jfgOpaqueAsS32(game_ptr));
            }
            if ((save_flags & 0x10000000) != 0) {
                for (i = 0; i < JFG_EPROM_SAVE_SLOT_COUNT; i++) {
                    packClearGameEprom(i, jfgOpaqueAsS32(game_ptr));
                }
            }
            if ((save_flags & 0x01000000) != 0) {
                packEraseEprom();
            }
            if (save_flags < 0) {
                packLoadGameEprom(save_flags & 7, game_ptr);
            }
            if ((save_flags & 0x08000000) != 0) {
                OpaquePtr game_arr_raw = jfgS32AsOpaque(mainGetGameArrayPtr());
                BytePtr slot_cursor = game_arr_raw;

                for (i = 0; i < JFG_EPROM_SAVE_SLOT_COUNT; i++) {
                    packLoadGameEprom(i, slot_cursor);
                    slot_cursor += JFG_EPROM_SAVE_SLOT_STRIDE;
                }
            }
            if ((save_flags & 0x04000000) != 0) {
                packLoadGlobalFlagsEprom(&globalflags);
            }
            if ((save_flags & 0x02000000) != 0) {
                packSaveGlobalFlagsEprom(&globalflags);
            }
            save_flags = 0;
        }

        rumbleTick(tick_arg);
        osContStartReadData(&gEngineStateVar_227);
    }

    for (i = 0; i < JFG_JOY_MAX_PORTS; i++) {
        u16 cur_btn;
        u16 prev_btn;
        u16 diff;

        if (enabled[i] == 0U) {
            pads[i].button = 0U;
            pads[i].stick_x = 0;
            pads[i].stick_y = 0;
        }
        cur_btn = pads[i].button;
        prev_btn = prev_pads[i].button;
        diff = (u16)(cur_btn ^ prev_btn);
        pressed[i] = (u16)(cur_btn & diff & gEngineDataVar_188);
        released[i] = (u16)(prev_btn & diff & gEngineDataVar_188);
    }

    return save_flags;
}

void joyResetMap(void) {
    OpaquePtr map_raw = &gEngineStateVar_237;
    u8 *ctrl_map = map_raw;

    ctrl_map[3] = 3U;
    ctrl_map[2] = 2U;
    ctrl_map[1] = 1U;
    ctrl_map[0] = 0U;
}

void joyDisable(s32 player_idx) {
    OpaquePtr enabled_raw = &gEngineStateVar_241;
    u8 *enabled = enabled_raw;

    enabled[player_idx & 3] = 0U;
}

void joyEnable(s32 player_idx) {
    OpaquePtr enabled_raw = &gEngineStateVar_241;
    u8 *enabled = enabled_raw;

    enabled[player_idx & 3] = 1U;
}

void joyCreateMap(BytePtr active_players) {
    OpaquePtr map_raw = &gEngineStateVar_237;
    u8 *ctrl_map = map_raw;
    s32 slot = 0;
    s32 i;

    for (i = 0; i < JFG_JOY_MAX_PORTS; i++) {
        if (active_players[i] != 0U) {
            ctrl_map[slot] = (u8)i;
            slot += 1;
        }
    }

    for (i = 0; i < JFG_JOY_MAX_PORTS; i++) {
        if (active_players[i] == 0U) {
            ctrl_map[slot] = (u8)i;
            slot += 1;
        }
    }
}

u8 joyGetController(s32 player_idx) {
    OpaquePtr map_raw = &gEngineStateVar_237;
    const u8 *ctrl_map = map_raw;

    return ctrl_map[player_idx];
}

u16 joyGetButtons(s32 player_idx) {
    OpaquePtr map_raw = &gEngineStateVar_237;
    OpaquePtr pads_raw = &gEngineStateVar_231;
    const u8 *ctrl_map = map_raw;
    const JfgContPad *pads = pads_raw;

    return pads[ctrl_map[player_idx]].button;
}

u16 joyGetPressed(s32 player_idx) {
    OpaquePtr map_raw = &gEngineStateVar_237;
    OpaquePtr pressed_raw = &gEngineStateVar_235;
    const u8 *ctrl_map = map_raw;
    const u16 *pressed = pressed_raw;

    return pressed[ctrl_map[player_idx]];
}

u16 joyGetReleased(s32 player_idx) {
    OpaquePtr map_raw = &gEngineStateVar_237;
    OpaquePtr released_raw = &gEngineStateVar_236;
    const u8 *ctrl_map = map_raw;
    const u16 *released = released_raw;

    return released[ctrl_map[player_idx]];
}

s32 joyGetStickX(s32 player_idx) {
    OpaquePtr map_raw = &gEngineStateVar_237;
    OpaquePtr pads_raw = &gEngineStateVar_231;
    const u8 *ctrl_map = map_raw;
    const JfgContPad *pads = pads_raw;

    return (s32)camera_helper_6(pads[ctrl_map[player_idx]].stick_x);
}

s8 joyGetAbsX(s32 player_idx) {
    OpaquePtr map_raw = &gEngineStateVar_237;
    OpaquePtr pads_raw = &gEngineStateVar_231;
    const u8 *ctrl_map = map_raw;
    const JfgContPad *pads = pads_raw;

    return pads[ctrl_map[player_idx]].stick_x;
}

s32 joyGetStickY(s32 player_idx) {
    OpaquePtr map_raw = &gEngineStateVar_237;
    OpaquePtr pads_raw = &gEngineStateVar_231;
    const u8 *ctrl_map = map_raw;
    const JfgContPad *pads = pads_raw;

    return (s32)camera_helper_6(pads[ctrl_map[player_idx]].stick_y);
}

s8 joyGetAbsY(s32 player_idx) {
    OpaquePtr map_raw = &gEngineStateVar_237;
    OpaquePtr pads_raw = &gEngineStateVar_231;
    const u8 *ctrl_map = map_raw;
    const JfgContPad *pads = pads_raw;

    return pads[ctrl_map[player_idx]].stick_y;
}

s8 camera_helper_6(s8 raw_axis) {
    if ((raw_axis <= JFG_STICK_DEADZONE) && (raw_axis >= -JFG_STICK_DEADZONE)) {
        return 0;
    }

    if (raw_axis > 0) {
        s8 adjusted = (s8)(raw_axis - 5);
        if (adjusted > JFG_STICK_MAX_MAGNITUDE) {
            return JFG_STICK_MAX_MAGNITUDE;
        }
        return adjusted;
    }

    {
        s8 adjusted = (s8)(raw_axis + 5);
        if (adjusted < -JFG_STICK_MAX_MAGNITUDE) {
            return -JFG_STICK_MAX_MAGNITUDE;
        }
        return adjusted;
    }
}

void joySetSecurity(void) {
    gEngineDataVar_188 = 0U;
}

void arithmeticFunction(s32 *cb_first, s32 *cb_second) {
    osRecvMesg(&gEngineStateVar_227, NULL, 1);
    TrapDanglingJump(cb_first, &gEngineStateVar_227, 0.0f);
    osRecvMesg(&gEngineStateVar_227, NULL, 1);
    TrapDanglingJump(&gEngineStateVar_227, NULL, 0.0f);
    osRecvMesg(&gEngineStateVar_227, NULL, 1);
    osContStartReadData(&gEngineStateVar_227);
    TrapDanglingJump(cb_second, NULL, 0.0f);
}

s32 joyCharVal(void) {
    return 1;
}
