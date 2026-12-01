/* Menu frame animation tick and track texture suspend/resume helpers. */

#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b01.h"

static void frontMenuFrameStepDamping(s32 delta_frames, f32 target_val, f32 rem_rate, f32 block_rate) {
    f32 cur_val = gMod012_frontmenuframetrackdrawi_bss_7;
    s32 rem;
    s32 i = 0;

    if (delta_frames <= 0) {
        return;
    }

    rem = delta_frames & 3;
    if (rem != 0) {
        do {
            i += 1;
            cur_val += (target_val - cur_val) * rem_rate;
        } while (i != rem);
    }

    for (; i < delta_frames; i += 4) {
        cur_val += (target_val - cur_val) * block_rate;
        cur_val += (target_val - cur_val) * block_rate;
        cur_val += (target_val - cur_val) * block_rate;
        cur_val += (target_val - cur_val) * block_rate;
    }

    gMod012_frontmenuframetrackdrawi_bss_7 = cur_val;
}

static void frontMenuFrameDispatchLevelChange(void) {
    s32 next_level = gMod012_frontmenuframetrackdrawi_bss_15;

    frontmenuframetrackdrawingon_step_2();
    if (runlinkIsModuleLoaded(JFG_MENU_FRAME_RUNLINK_PAUSE) != 0) {
        runlinkFreeCode(JFG_MENU_FRAME_RUNLINK_PAUSE);
    }

    if (next_level == 1) {
        if (runlinkIsModuleLoaded(JFG_MENU_FRAME_RUNLINK_RAIN) != 0) {
            rainSetDraw(1);
        }
        joyResetMap();
        mainPauseDisable(0x1E);
        mainChangeCameras(1);
        if (gMod012_frontmenuframetrackdrawi_bss_18 == JFG_MENU_FRAME_TITLE_MODE) {
            mainTitlePageInit();
        } else {
            mainChangeLevel(
                gMod012_frontmenuframetrackdrawi_bss_15,
                gMod012_frontmenuframetrackdrawi_bss_16,
                0,
                gMod012_frontmenuframetrackdrawi_bss_18,
                1,
                0
            );
        }
    } else if (next_level != -1) {
        if (runlinkIsModuleLoaded(JFG_MENU_FRAME_RUNLINK_RAIN) != 0) {
            rainSetDraw(1);
        }
        mainChangeCameras(1);
        if (gMod012_frontmenuframetrackdrawi_bss_18 == JFG_MENU_FRAME_TITLE_MODE) {
            mainTitlePageInit();
        } else {
            mainChangeLevel(
                gMod012_frontmenuframetrackdrawi_bss_15,
                gMod012_frontmenuframetrackdrawi_bss_16,
                gMod012_frontmenuframetrackdrawi_bss_17,
                gMod012_frontmenuframetrackdrawi_bss_18,
                1,
                0
            );
        }
    }
}

void frontMenuFrameTick(s32 delta_frames) {
    s32 flags;
    s32 width_step;
    s32 alpha_step;
    s32 height_dir = 0;

    if (gMod012_frontmenuframetrackdrawi_bss_20 == 0) {
        return;
    }

    flags = gMod012_frontmenuframetrackdrawi_bss_1;
    if ((flags & JFG_MENU_FRAME_FLAG_ACTIVE) == 0) {
        return;
    }

    alpha_step = (s32)gMod012_frontmenuframetrackdrawi_bss_12 * delta_frames;
    width_step = delta_frames * 8;

    if ((flags & JFG_MENU_FRAME_FLAG_OPEN) != 0) {
        s32 next_w = (s32)gMod012_frontmenuframetrackdrawi_bss_8 + width_step;

        if (next_w >= (JFG_MENU_FRAME_MAX_WIDTH_S16 + 1)) {
            next_w = JFG_MENU_FRAME_MAX_WIDTH_S16;
        }
        gMod012_frontmenuframetrackdrawi_bss_8 = (s16)next_w;

        if (gMod012_frontmenuframetrackdrawi_bss_7 < JFG_MENU_FRAME_CLOSE_THRESH) {
            s32 spin = (s32)gMod012_frontmenuframetrackdrawi_bss_6;

            if (spin > 0) {
                spin -= JFG_MENU_FRAME_HALF_TURN;
            }
            spin += delta_frames * JFG_MENU_FRAME_SPIN_RATE;
            if (spin > 0) {
                spin = 0;
            }
            gMod012_frontmenuframetrackdrawi_bss_6 = (s16)spin;

            if (spin == 0) {
                if (gMod012_frontmenuframetrackdrawi_bss_13 == 0U) {
                    amSndPlay(JFG_MENU_FRAME_SFX_OPEN, NULL);
                    gMod012_frontmenuframetrackdrawi_bss_13 = 1U;
                }
                height_dir = 3;
            } else {
                height_dir = 0;
            }

            if (gMod012_frontmenuframetrackdrawi_bss_5 == gMod012_frontmenuframetrackdrawi_bss_3) {
                s32 target_w = gMod012_frontmenuframetrackdrawi_bss_4;
                s32 bar_w = gMod012_frontmenuframetrackdrawi_bss_2 + width_step;

                gMod012_frontmenuframetrackdrawi_bss_2 = bar_w;
                if (target_w < bar_w) {
                    s32 next_fade = ((s32)gMod012_frontmenuframetrackdrawi_bss_10 + delta_frames) * 2;

                    gMod012_frontmenuframetrackdrawi_bss_10 =
                        (next_fade < 0x100) ? (u8)next_fade : 0xFFU;
                    gMod012_frontmenuframetrackdrawi_bss_2 = target_w;
                }
            }
        } else {
            gMod012_frontmenuframetrackdrawi_bss_6 =
                (s16)((s32)gMod012_frontmenuframetrackdrawi_bss_6 + (delta_frames * JFG_MENU_FRAME_SPIN_RATE));
            height_dir = 0;
        }

        frontMenuFrameStepDamping(
            delta_frames,
            0.0f,
            gMod012_frontmenuframetrackdrawi_data_15,
            gMod012_frontmenuframetrackdrawi_data_16
        );

        if (gMod012_frontmenuframetrackdrawi_bss_3 > 0) {
            s32 cur_alpha = (s32)gMod012_frontmenuframetrackdrawi_bss_9;

            if (alpha_step > 0) {
                gMod012_frontmenuframetrackdrawi_bss_9 =
                    (cur_alpha < (0xFF - alpha_step)) ? (u8)(cur_alpha + alpha_step) : 0xFFU;
            } else {
                gMod012_frontmenuframetrackdrawi_bss_9 =
                    (-alpha_step < cur_alpha) ? (u8)(cur_alpha + alpha_step) : 0U;
            }
        }

        if ((gMod012_frontmenuframetrackdrawi_bss_4 == gMod012_frontmenuframetrackdrawi_bss_2) &&
            (gMod012_frontmenuframetrackdrawi_bss_11 != 0U)) {
            frontmenuframetrackdrawingon_step_1();
        }
    } else {
        s16 cur_w;
        u8 cur_fade;
        s32 fade_step;

        if (gMod012_frontmenuframetrackdrawi_bss_11 == 0U) {
            frontMenuFrameDispatchLevelChange();
        }

        cur_w = gMod012_frontmenuframetrackdrawi_bss_8;
        flags = gMod012_frontmenuframetrackdrawi_bss_1;
        gMod012_frontmenuframetrackdrawi_bss_8 =
            (width_step < (s32)cur_w) ? (s16)((s32)cur_w - width_step) : 0;

        cur_fade = gMod012_frontmenuframetrackdrawi_bss_10;
        fade_step = delta_frames << 4;
        if (fade_step < (s32)cur_fade) {
            gMod012_frontmenuframetrackdrawi_bss_4 = JFG_MENU_FRAME_MIN_WIDTH;
            gMod012_frontmenuframetrackdrawi_bss_10 = (u8)((s32)cur_fade - fade_step);
            height_dir = 0;
        } else {
            s32 next_w = gMod012_frontmenuframetrackdrawi_bss_2 - width_step;
            u8 cur_alpha = gMod012_frontmenuframetrackdrawi_bss_9;
            s32 alpha_dec = delta_frames << 2;

            gMod012_frontmenuframetrackdrawi_bss_10 = 0U;
            if (next_w < JFG_MENU_FRAME_MIN_WIDTH) {
                next_w = JFG_MENU_FRAME_MIN_WIDTH;
            }
            gMod012_frontmenuframetrackdrawi_bss_4 = JFG_MENU_FRAME_MIN_WIDTH;
            gMod012_frontmenuframetrackdrawi_bss_2 = next_w;
            height_dir = 0;
            if ((JFG_MENU_FRAME_MIN_WIDTH - next_w) >= -4) {
                height_dir = -3;
                gMod012_frontmenuframetrackdrawi_bss_5 = 0;
            }

            if (gMod012_frontmenuframetrackdrawi_bss_3 == 0) {
                gMod012_frontmenuframetrackdrawi_bss_6 =
                    (s16)((s32)gMod012_frontmenuframetrackdrawi_bss_6 + (delta_frames * JFG_MENU_FRAME_SPIN_RATE));
                frontMenuFrameStepDamping(
                    delta_frames,
                    JFG_MENU_FRAME_FULL_OPEN_F,
                    gMod012_frontmenuframetrackdrawi_data_17,
                    gMod012_frontmenuframetrackdrawi_data_18
                );
            }

            gMod012_frontmenuframetrackdrawi_bss_9 =
                (alpha_dec < (s32)cur_alpha) ? (u8)((s32)cur_alpha - alpha_dec) : 0U;

            if ((JFG_MENU_FRAME_FULL_OPEN_F - gMod012_frontmenuframetrackdrawi_bss_7) < JFG_MENU_FRAME_DONE_EPS) {
                if ((flags & JFG_MENU_FRAME_FLAG_FADED) != 0) {
                    mainSetPauseMode(0);
                    /* TODO: game_api.h types amTuneSetFadeScaled(s32); binary passes (0.5f, 0x7F) in $f12/$a1. */
                    amTuneSetFadeScaled(JFG_MENU_FRAME_MAX_VOL);
                    flags = gMod012_frontmenuframetrackdrawi_bss_1 & ~JFG_MENU_FRAME_FLAG_FADED;
                }
                gMod012_frontmenuframetrackdrawi_bss_1 = flags & ~JFG_MENU_FRAME_FLAG_ACTIVE;
                if (runlinkIsModuleLoaded(JFG_MENU_FRAME_RUNLINK_RAIN) != 0) {
                    rainSetDraw(1);
                }
            }
        }
    }

    {
        s32 accel_dir = height_dir * delta_frames;
        s32 next_h = gMod012_frontmenuframetrackdrawi_bss_3 + (accel_dir * delta_frames);

        gMod012_frontmenuframetrackdrawi_bss_3 = next_h;
        if (((accel_dir > 0) && (gMod012_frontmenuframetrackdrawi_bss_5 < next_h)) ||
            ((accel_dir < 0) && (next_h < gMod012_frontmenuframetrackdrawi_bss_5))) {
            gMod012_frontmenuframetrackdrawi_bss_3 = gMod012_frontmenuframetrackdrawi_bss_5;
        }
    }
}

void frontmenuframetrackdrawingon_step_1(void) {
    JfgMenuTrackHeader *track = jfgMenuGetTrack();
    s32 tex_count = (s32)track->tex_count;
    JfgSuspendedTrackTex *backup;
    s32 i;

    gMod012_frontmenuframetrackdrawi_bss_21 = tex_count;
    backup = mmAlloc(tex_count * (s32)sizeof(JfgSuspendedTrackTex), -1);
    gMod012_frontmenuframetrackdrawi_bss_22 = backup;

    for (i = 0; i < (s32)track->tex_count; i++) {
        OpaquePtr tex_ptr = track->textures[i].tex_ptr;

        backup[i].tex_addr = tex_ptr;
        backup[i].tex_num = texGetTextureNum(jfgMenuOpaqueAsS32(tex_ptr));
        texFreeTexture(tex_ptr);
    }

    modSuspendModelTextures(jfgMenuExcludedModels());
    gMod012_frontmenuframetrackdrawi_bss_11 = 0U;
    frontmenuframetrackdrawingon_step_5();
    objSetObjRegionOverflow(1);
}

void frontmenuframetrackdrawingon_step_2(void) {
    s32 i;

    mmFlushFreeStack();
    runlinkResumeAll();

    for (i = 0; i < gMod012_frontmenuframetrackdrawi_bss_21; i++) {
        const JfgSuspendedTrackTex *backup = jfgMenuGetBackupArray();

        /* TODO: game_api.h types texLoadTextureAddr(s32); binary passes (tex_num, tex_addr) in $a0/$a1. */
        texLoadTextureAddr(backup[i].tex_num);
    }

    /* TODO: game_api.h types mmFree(void); binary passes gMod012_frontmenuframetrackdrawi_bss_22 in $a0. */
    mmFree();
    modResumeModelTextures();
    gMod012_frontmenuframetrackdrawi_bss_11 = 1U;
    objSetObjRegionOverflow(0);
}
