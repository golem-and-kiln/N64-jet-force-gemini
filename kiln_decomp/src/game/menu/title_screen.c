/* Frontend options getters and setters for language, screen mode, audio, split-screen, and targeting. */

#include "game_api.h"
#include "subsystems/wave3b_menu_render_b09.h"

u8 frontGetLanguage(void) {
    return gEngineStateVar_427;
}

void frontSetLanguage(u8 language) {
    gEngineStateVar_427 = language;
    setLanguage((s32)language);
}

s32 frontGetScreenMode(void) {
    s32 mode = 0;

    if ((gEngineStateVar_426 & JFG_FRONT_SCREEN_BIT0_MASK) != 0) {
        mode = 1;
    }
    if ((gEngineStateVar_426 & JFG_FRONT_SCREEN_BIT1_MASK) != 0) {
        mode |= 2;
    }
    return mode;
}

void frontSetScreenMode(s32 screen_mode) {
    u8 masked_mode = (u8)(screen_mode & JFG_FRONT_SCREEN_MODE_MASK);

    if (gEngineDataVar_340 != masked_mode) {
        JfgFrontGlobalFlags *gf = frontGetGlobalFlags();

        gEngineDataVar_340 = masked_mode;
        if ((masked_mode & 1U) != 0U) {
            gf->fields.display_options_6C |= JFG_FRONT_FLAG_SCREEN_BIT0;
        } else {
            gf->fields.display_options_6C &= (u8)~JFG_FRONT_FLAG_SCREEN_BIT0;
        }

        if ((masked_mode & 2U) != 0U) {
            gf->fields.display_options_6C |= JFG_FRONT_FLAG_SCREEN_BIT1;
        } else {
            gf->fields.display_options_6C &= (u8)~JFG_FRONT_FLAG_SCREEN_BIT1;
        }
    }
}

void frontStoreScreenMode(void) {
    gEngineDataVar_339 = gEngineDataVar_340;
}

u8 frontRecallScreenMode(void) {
    return gEngineDataVar_339;
}

s32 frontGetLevelScreenMode(void) {
    /* TODO: game_api.h omits the s32 level_id parameter passed through to levelGetScreenMode. */
    switch (gEngineDataVar_340) {
        case 1:
            return 1;
        case 2:
            return levelGetScreenMode(0) | 2;
        case 3:
            return 3;
        default:
            return levelGetScreenMode(0);
    }
}

s8 frontGetWideAdjust(void) {
    return gEngineStateVar_428;
}

void frontSetWideAdjust(void) {
    /* TODO: game_api.h omits the s8 adjust parameter passed through to viSetWideAdjust. */
    viSetWideAdjust(0);
    gEngineStateVar_428 = viGetWideAdjust();
}

u8 frontGetStereoMode(void) {
    return gEngineStateVar_431;
}

void frontSetStereoMode(s32 stereo_mode) {
    s32 clamped_mode = stereo_mode;

    if (clamped_mode < JFG_FRONT_STEREO_MODE_MIN) {
        clamped_mode = JFG_FRONT_STEREO_MODE_MIN;
    }
    if (clamped_mode > JFG_FRONT_STEREO_MODE_MAX) {
        clamped_mode = JFG_FRONT_STEREO_MODE_MAX;
    }

    gEngineStateVar_431 = (u8)clamped_mode;
    alSurround_OutputType((s32)frontGetStereoOutputType(clamped_mode));
}

u16 frontGetSfxVolume(void) {
    return gEngineStateVar_429;
}

void frontSetSfxVolume(s32 volume) {
    s32 clamped_vol = volume;

    if (clamped_vol < JFG_FRONT_AUDIO_VOL_MIN) {
        clamped_vol = JFG_FRONT_AUDIO_VOL_MIN;
    }
    if (clamped_vol > JFG_FRONT_AUDIO_VOL_MAX) {
        clamped_vol = JFG_FRONT_AUDIO_VOL_MAX;
    }

    gEngineStateVar_429 = (u16)clamped_vol;
    gsSndpSetGlobalVolume((u32)clamped_vol);
}

u16 frontGetBgmVolume(void) {
    return gEngineStateVar_430;
}

void frontSetBgmVolume(s32 volume) {
    s32 clamped_vol = volume;

    if (clamped_vol < JFG_FRONT_AUDIO_VOL_MIN) {
        clamped_vol = JFG_FRONT_AUDIO_VOL_MIN;
    }
    if (clamped_vol > JFG_FRONT_AUDIO_VOL_MAX) {
        clamped_vol = JFG_FRONT_AUDIO_VOL_MAX;
    }

    gEngineStateVar_430 = (u16)clamped_vol;
    amTuneSetGlobalVolume((u32)clamped_vol);
}

u32 frontGet2PlayerSplit(void) {
    return ((u32)gEngineStateVar_426 << 3) >> 31;
}

void frontSet2PlayerSplit(s32 split_mode) {
    JfgFrontGlobalFlags *gf = frontGetGlobalFlags();
    u8 split_bit = (u8)((split_mode << 4) & JFG_FRONT_FLAG_SPLIT_BIT);

    gf->fields.display_options_6C = (u8)(split_bit | (gf->fields.display_options_6C & (u8)~JFG_FRONT_FLAG_SPLIT_BIT));
}

u8 frontGetTargetControl(s32 player_idx) {
    return frontGetPlayerTargetControl(player_idx);
}
