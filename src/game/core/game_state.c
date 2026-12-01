/* Core game state transitions: PreNMI shutdown, Z-buffer checks, CPU screen FX, viewport windowing, and level changes. */

#include "game_api.h"
#include "subsystems/wave1_pilot_b08.h"

void mainPreNMI(void) {
    if (mainResetPressed() == 0) {
        return;
    }

    amStop();
    if (gEngineDataVar_221 != 0) {
        u32 elapsed;
        osSetTime(0, 0, NULL);
        do {
            elapsed = osGetTime();
        } while (elapsed < 0x22ADD7U);
    }

    __osSpSetStatus(0xAAAA82);
    osDpSetStatus(0x1D6);
    viReset();
    rumbleKill(1);
    rumbleTick(2);
    rumbleTick(2);
    rumbleTick(2);

    for (;;) {
    }
}

s32 mainAddZBCheck(s32 center_x, s32 center_y, s32 radius) {
    void *checks_raw = &gEngineStateVar_255;
    JfgZBCheckEntry *checks = checks_raw;
    s32 screen_w = 0;
    s32 screen_h = 0;
    s32 slot = -1;

    viGetCurrentSize(&screen_w, &screen_h);
    if (gEngineDataVar_253 < 8) {
        s32 x_max = center_x + radius;
        s32 y_max = center_y + radius;
        s32 x_min = center_x - radius;
        s32 y_min = center_y - radius;

        if ((x_max >= 0) && (y_max >= 0) && (x_min < screen_w) && (y_min < screen_h)) {
            JfgZBCheckEntry *entry;

            if (x_min < 0) {
                x_min = 0;
            }
            if (y_min < 0) {
                y_min = 0;
            }
            if (x_max >= screen_w) {
                x_max = screen_w - 1;
            }
            if (y_max >= screen_h) {
                y_max = screen_h - 1;
            }

            slot = gEngineDataVar_253;
            gEngineDataVar_253 += 1;
            entry = &checks[slot];
            entry->x = (s16)x_min;
            entry->y = (s16)y_min;
            entry->width = (s8)((x_max - x_min) + 1);
            entry->height = (s8)((y_max - y_min) + 1);
        }
    }
    return slot;
}

void mainUpdateZBCheck(void) {
    void *checks_raw = &gEngineStateVar_255;
    JfgZBCheckEntry *checks = checks_raw;
    const void *zbuf_raw = otherZbuf;
    const u16 *zbuf = zbuf_raw;
    s32 screen_w = 0;
    s32 screen_h = 0;
    s32 idx;

    viGetCurrentSize(&screen_w, &screen_h);
    for (idx = 0; idx < 8; idx++) {
        JfgZBCheckEntry *entry = &checks[idx];
        s8 clear_flag = 1;

        if (gEngineDataVar_253 > 0) {
            s32 rows = entry->height;
            const u16 *row_ptr = zbuf + (((s32)entry->y * screen_w) + (s32)entry->x);
            s32 r;

            gEngineDataVar_253 -= 1;
            for (r = 0; (r < rows) && (clear_flag != 0); r++) {
                s32 cols = entry->width;
                s32 c;

                for (c = cols - 1; c >= 0; c--) {
                    if ((row_ptr[c] & 0xFFFCU) == 0xFFFCU) {
                        clear_flag = 0;
                        break;
                    }
                }
                row_ptr += screen_w;
            }
        }
        entry->result = clear_flag;
    }
}

s8 mainGetZBCheck(s32 index) {
    const void *checks_raw = &gEngineStateVar_255;
    const JfgZBCheckEntry *checks = checks_raw;

    if ((index < 0) || (index >= 8)) {
        return 1;
    }
    return checks[index].result;
}

void mainCPUeffects(s16 *framebuf, s32 unused_arg) {
    s32 width = 0;
    s32 height = 0;
    s32 view_x1 = 0;
    s32 view_y1 = 0;
    s32 view_x2 = 0;
    s32 view_y2 = 0;

    (void)unused_arg;
    viGetCurrentSize(&width, &height);
    if (camIsUserView(0) != 0) {
        camGetUserView(0, &view_x1, &view_y1, &view_x2, &view_y2);
        height = (view_y2 - view_y1) + 1;
        framebuf += view_y1 * width;
    }

    if ((fxFadeOn() == 0) && (runlinkIsModuleLoaded(5) != 0) && (TrapDanglingJump(NULL, NULL, 0.0f) != 0)) {
        if (gEngineStateVar_462 > 0) {
            if ((u32)height >= (u32)gEngineStateVar_462) {
                f32 density = rainDensity();
                /* TODO: module-5 runlink call takes (s16 *framebuf, s32 width, s32 prev_height, f32 unk_256, f32 density);
                 * game_api.h types TrapDanglingJump as (OpaquePtr, s32 *, f32). */
                TrapDanglingJump(framebuf, &width, density);
            }
        }
        gEngineStateVar_462 = height;
    }

    fxGenerateTextures();
    if ((runlinkIsModuleLoaded(2) != 0) && (fxFadeOn() == 0)) {
        TrapDanglingJump(NULL, NULL, 0.0f);
    }
    if (fxFadeOn() == 0) {
        fxOutputLines();
        return;
    }
    fxInitLines();
}

void mainSetGameWindow(s16 x0, s16 y0, s16 x1, s16 y1, s32 target_x0, s32 target_y0, s32 target_x1, s32 target_y1, s32 duration) {
    gEngineStateVar_257 = x0;
    gEngineStateVar_258 = y0;
    gEngineStateVar_259 = x1;
    gEngineStateVar_260 = y1;
    gEngineStateVar_261 = (s16)target_x0;
    gEngineStateVar_262 = (s16)target_y0;
    gEngineStateVar_263 = (s16)target_x1;
    gEngineStateVar_264 = (s16)target_y1;

    if (duration < 0) {
        gEngineDataVar_198 = (s16)(-duration);
        gEngineDataVar_199 = 1;
    } else {
        gEngineDataVar_198 = (s16)duration;
        gEngineDataVar_199 = 0;
    }
    gEngineDataVar_197 = gEngineDataVar_198;
}

s16 mainGameWindowChanging(void) {
    return gEngineDataVar_197;
}

void mainGameWindowSize(s32 *out_x0, s32 *out_y0, s32 *out_x1, s32 *out_y1) {
    *out_x0 = gEngineDataVar_193;
    *out_y0 = gEngineDataVar_194;
    *out_x1 = gEngineDataVar_195;
    *out_y1 = gEngineDataVar_196;
}

void mainValidateRestart(s32 *level_id, s32 *entry_id, s32 *param_id) {
    s32 level = *level_id;

    if ((level == 0xF5) || (level == 0xFA) || (level == 0x11D) || (level == 0x16B) || (level == 0x196)) {
        *level_id = 0xF5;
        *entry_id = 0;
        *param_id = 0;
    }
}

void mainRestartAfterDeath(void) {
    if (gEngineDataVar_222 != 0) {
        return;
    }

    if (camera_helper_13(gEngineDataVar_200, &gEngineDataVar_205, &gEngineDataVar_206, &gEngineDataVar_207, &gEngineDataVar_211) == 0) {
        if ((gEngineStateVar_265 == 0) || (gEngineStateVar_265 == 0xFF) || (gEngineDataVar_217 > 0)) {
            if ((gEngineStateVar_265 != 0) && (gEngineStateVar_265 != 0xFF)) {
                gEngineDataVar_217 -= 1;
                gEngineDataVar_218 = 1;
            }
            gEngineDataVar_205 = gEngineDataVar_200;
            gEngineDataVar_206 = gEngineDataVar_203;
            gEngineDataVar_211 = gEngineStateVar_265;
            gEngineDataVar_207 = gEngineDataVar_202;
        } else {
            gEngineDataVar_205 = gEngineDataVar_213;
            gEngineDataVar_206 = gEngineDataVar_214;
            gEngineDataVar_207 = gEngineDataVar_215;
            gEngineDataVar_211 = gEngineDataVar_216;
            gEngineDataVar_219 = 1;
        }
    }

    gEngineDataVar_209 = gEngineDataVar_201;
    gEngineDataVar_210 = gEngineDataVar_204;

    if (gEngineDataVar_219 != 0) {
        JfgGameplayState *gp = jfgGetGameplay();
        JfgCharacterProgress *prog = &gp->characters[gEngineDataVar_209 & 3];

        if ((prog->state_04 & 0x1FU) == 1U) {
            prog->state_04 &= (u16)~0x1FU;
        }
    }

    if (fxFadeOn() == 0) {
        void *clear_color = &gEngineDataVar_238;
        gEngineDataVar_225 = 0U;
        setupClearScreen(clear_color);
    }
    gEngineDataVar_222 = 0x1E;
}

void mainChangeLevel(s32 level_id, s32 character_id, s32 entrance_id, s32 mode, s32 use_white_fade, s32 flags) {
    if ((gEngineDataVar_222 != 0) &&
        (level_id == gEngineDataVar_205) &&
        (character_id == gEngineDataVar_209) &&
        (mode == gEngineDataVar_210)) {
        return;
    }

    if (gEngineStateVar_268 == 0) {
        if (level_id == 0x11E) {
            if (mainGetGameFlag(0x5E) != 0) {
                level_id = 0x130;
            }
        } else if (level_id == 0xC2) {
            if (mainGetGameFlag(0x4D) != 0) {
                level_id = 0x179;
            }
        } else if (level_id == 0x14C) {
            controlClearPlayerSetup();
        }
    }

    gEngineDataVar_205 = (s16)level_id;
    gEngineDataVar_206 = 0;
    gEngineDataVar_207 = (s16)entrance_id;
    gEngineDataVar_209 = (s16)character_id;
    gEngineDataVar_210 = (s16)mode;
    gEngineDataVar_211 = (s16)levelGetRegionNo((s32)(s16)level_id);

    if (((flags & 1) != 0) &&
        (gEngineStateVar_265 != 0) &&
        (gEngineStateVar_265 != 0xFF) &&
        (((gEngineStateVar_265 != gEngineDataVar_211) && (gEngineDataVar_211 != 0xFF)) || (mode == 0x11))) {
        gEngineDataVar_224 = 1;
        /* TODO: runlink overlay call passes (&gEngineDataVar_211, 0xFF); game_api.h types arg1 as s32*. */
        TrapDanglingJump(&gEngineDataVar_211, NULL, 0.0f);
        mainSetPauseMode(1);
    }

    if (gEngineDataVar_222 <= 0) {
        u8 current_seq;

        gEngineDataVar_222 = 10;
        if (fxFadeOn() == 0) {
            if (gEngineDataVar_224 == 0) {
                if (use_white_fade != 0) {
                    void *clear_color = &gEngineDataVar_237;
                    gEngineDataVar_225 = 1U;
                    setupClearScreen(clear_color);
                } else {
                    void *clear_color = &gEngineDataVar_238;
                    gEngineDataVar_225 = 0U;
                    setupClearScreen(clear_color);
                }
            }
            gEngineDataVar_222 = 0x1E;
        }

        current_seq = amTuneGetSeqNo();
        if ((levelGetTune(gEngineDataVar_205) != current_seq) && (mainGetPauseMode() == 0)) {
            amTuneSetFade(gEngineDataVar_785, 0);
        }
        rumbleKill(1);
        rumbleRumbles(0U);
    }
}

void mainSetAnimGroup(s16 anim_group) {
    gEngineDataVar_206 = anim_group;
}

s16 mainGetAnimGroup(void) {
    return gEngineDataVar_203;
}

void mainChangeCameras(s16 cam_mode) {
    gEngineDataVar_208 = cam_mode;
}

s16 mainGetNextCharacter(void) {
    return gEngineDataVar_209;
}

s16 mainGetNextLevel(void) {
    return gEngineDataVar_205;
}

void mainSyncNextLevel(void) {
    gEngineDataVar_212 = 1U;
}

void mainSetMode(s32 mode) {
    gEngineStateVar_268 = mode;
}
