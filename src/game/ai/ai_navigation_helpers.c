/* Jet Force Gemini screen-clear and fade transition setup, update, and rendering helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b03.h"

s32 setupClearScreen(BytePtr config_raw) {
    JfgClearScreenConfig *cfg;

    if (gEngineDataVar_415 != 0) {
        return 0;
    }

    ai_helper_5();
    gEngineDataVar_416 = 1;

    if (config_raw == NULL) {
        return 0;
    }

    cfg = clearScreenConfigView(config_raw);
    gEngineDataVar_420 = cfg->fade_frames;
    gEngineDataVar_422 = cfg->fade_frames;
    gEngineDataVar_421 = cfg->hold_frames;
    gEngineDataVar_423 = ((cfg->flags & JFG_CLEAR_FLAG_FADE_OUT) == 0) ? 1 : 0;
    gEngineStateVar_520 = cfg->flags & JFG_CLEAR_FLAG_MODE_MASK;
    gEngineDataVar_418 = cfg->flags & JFG_CLEAR_FLAG_PING_PONG;
    gEngineDataVar_417 = (gEngineDataVar_423 == 0) ? 2 : 0;

    if ((s32)gEngineDataVar_420 > 0) {
        gEngineStateVar_529 = (s32)gEngineStateVar_522;
        gEngineStateVar_530 = (s32)gEngineStateVar_524;
        gEngineStateVar_531 = (s32)gEngineStateVar_526;
        gEngineStateVar_522 = cfg->r;
        gEngineStateVar_524 = cfg->g;
        gEngineStateVar_526 = cfg->b;

        switch ((s32)gEngineStateVar_520) {
        case JFG_SW_0:
            ai_helper_6(config_raw);
            break;

        case JFG_SW_1:
            ai_helper_9(
                config_raw,
                0xC,
                8,
                clearScreenAddressWord(&gEngineDataVar_430),
                clearScreenDataBytes(&gEngineDataVar_432),
                clearScreenDataBytes(&gEngineDataVar_433),
                clearScreenDataBytes(&gEngineDataVar_435),
                clearScreenDataBytes(&gEngineDataVar_435),
                clearScreenDataBytes(&gEngineDataVar_434)
            );
            break;

        case JFG_SW_2:
            ai_helper_9(
                config_raw,
                0xC,
                8,
                clearScreenAddressWord(&gEngineDataVar_431),
                clearScreenDataBytes(&gEngineDataVar_432),
                clearScreenDataBytes(&gEngineDataVar_433),
                clearScreenDataBytes(&gEngineDataVar_435),
                clearScreenDataBytes(&gEngineDataVar_435),
                clearScreenDataBytes(&gEngineDataVar_434)
            );
            break;

        case JFG_SW_3:
        case JFG_SW_4:
        case JFG_SW_5:
            ai_helper_9(
                config_raw,
                0xA,
                6,
                clearScreenAddressWord(&gEngineDataVar_436),
                clearScreenDataBytes(&gEngineDataVar_437),
                clearScreenDataBytes(&gEngineDataVar_438),
                clearScreenDataBytes(&gEngineDataVar_440),
                clearScreenDataBytes(&gEngineDataVar_440),
                clearScreenDataBytes(&gEngineDataVar_439)
            );
            break;

        case JFG_SW_6:
            ai_helper_14(clearScreenAddressWord(config_raw));
            break;

        default:
            break;
        }
    }

    return gEngineDataVar_419;
}

s32 updateClearScreen(s32 delta_frames) {
    s32 step_frames = delta_frames;

    if (gEngineDataVar_417 != 0) {
        gEngineDataVar_417 -= 1;
        step_frames = 0;
    } else if (step_frames > JFG_CLEAR_MAX_DELTA) {
        step_frames = JFG_CLEAR_MAX_DELTA;
    }

    if (gEngineDataVar_419 != 0) {
        if (gEngineDataVar_420 == 0) {
            gEngineDataVar_419 = -1;
            if (gEngineDataVar_421 == 0) {
                ai_helper_5();
                return gEngineDataVar_419;
            }
        }

        if ((s32)gEngineDataVar_420 > 0) {
            gEngineDataVar_428 = 1 - gEngineDataVar_428;
        }

        switch ((s32)gEngineStateVar_520) {
        case JFG_SW_0:
            ai_helper_7(step_frames);
            break;

        case JFG_SW_1:
        case JFG_SW_2:
        case JFG_SW_3:
        case JFG_SW_4:
        case JFG_SW_5:
            ai_helper_10(step_frames);
            break;

        case JFG_SW_6:
            ai_helper_15(step_frames);
            break;

        default:
            break;
        }
    }

    return gEngineDataVar_419;
}

void drawClearScreen(BytePtr *dlist, s32 mtx_addr, s32 draw_flags) {
    BytePtr *mtx_cursor = clearScreenMtxCursor(mtx_addr);

    if (gEngineDataVar_419 == 0) {
        return;
    }

    if (gOsTvType == 0U) {
        camOrthoYAspect(clearScreenBitsToFloat(gEngineDataVar_984));
    } else {
        camOrthoYAspect(gEngineDataVar_985);
    }

    camStandardOrtho(dlist, mtx_cursor);
    camOrthoYAspect(1.0f);

    switch ((s32)gEngineStateVar_520) {
    case JFG_SW_0:
        ai_helper_8(dlist, mtx_addr, draw_flags);
        break;

    case JFG_SW_1:
        ai_helper_11(dlist, mtx_addr, draw_flags);
        break;

    case JFG_SW_2:
        ai_helper_12(dlist, mtx_addr, draw_flags);
        break;

    case JFG_SW_3:
    case JFG_SW_4:
    case JFG_SW_5:
        ai_helper_13(dlist, mtx_addr, draw_flags);
        break;

    case JFG_SW_6:
        ai_helper_16(dlist, mtx_addr, draw_flags);
        break;

    default:
        break;
    }

    camSetView(dlist, mtx_cursor);
}

void ai_helper_5(void) {
    gEngineDataVar_419 = 0;
    gEngineDataVar_428 = 0;
}

void ai_helper_6(BytePtr config_raw) {
    JfgClearScreenConfig *cfg = clearScreenConfigView(config_raw);

    if ((cfg->flags & JFG_CLEAR_FLAG_FADE_OUT) != 0) {
        gEngineStateVar_536 = 255.0f;
        gEngineStateVar_537 = -255.0f / (f32)gEngineDataVar_420;
    } else {
        gEngineStateVar_536 = 0.0f;
        gEngineStateVar_537 = 255.0f / (f32)gEngineDataVar_420;
    }

    gEngineDataVar_419 = 1;
}

void ai_helper_7(s32 delta_frames) {
    s32 remaining = delta_frames;
    s32 stop_loop;

    do {
        stop_loop = 1;
        if ((s32)gEngineDataVar_420 > 0) {
            if (remaining < (s32)gEngineDataVar_420) {
                gEngineDataVar_420 -= (u16)remaining;
                gEngineStateVar_536 += gEngineStateVar_537 * (f32)remaining;
            } else {
                remaining -= (s32)gEngineDataVar_420;
                stop_loop = 0;
                gEngineStateVar_536 = (gEngineStateVar_537 < 0.0f) ? 0.0f : 255.0f;
                gEngineDataVar_420 = 0;
            }

            if (gEngineStateVar_536 < 0.0f) {
                gEngineStateVar_536 = 0.0f;
            } else if (gEngineStateVar_536 > 255.0f) {
                gEngineStateVar_536 = 255.0f;
            }

            gEngineStateVar_528 = (u8)gEngineStateVar_536;
        } else if (gEngineDataVar_421 != JFG_CLEAR_HOLD_INFINITE) {
            if (remaining < (s32)gEngineDataVar_421) {
                gEngineDataVar_421 -= (u16)remaining;
            } else {
                remaining -= (s32)gEngineDataVar_421;
                gEngineDataVar_421 = 0;
                if (gEngineDataVar_418 != 0) {
                    gEngineDataVar_418 = 0;
                    gEngineStateVar_537 = -gEngineStateVar_537;
                    stop_loop = 0;
                    gEngineDataVar_420 = gEngineDataVar_422;
                }
            }
        }
    } while ((stop_loop == 0) && (remaining > 0));
}

void ai_helper_8(BytePtr *dlist, s32 mtx_addr, s32 draw_flags) {
    s32 width = 0;
    s32 height = 0;
    u32 prim_color;
    u32 fill_rect;

    (void)mtx_addr;
    (void)draw_flags;

    viGetCurrentSize(&width, &height);

    clearScreenEmitGfx(dlist, JFG_GFX_CMD_DL_HEAD, (u32)clearScreenAddressWord(&gEngineDataVar_429));

    prim_color = ((u32)gEngineStateVar_522 << 24)
               | ((u32)gEngineStateVar_524 << 16)
               | ((u32)gEngineStateVar_526 << 8)
               | (u32)gEngineStateVar_528;
    clearScreenEmitGfx(dlist, JFG_GFX_CMD_SETPRIMCOLOR, prim_color);
    clearScreenEmitGfx(dlist, JFG_GFX_CMD_SETCOMBINE_SOLID_HI, JFG_GFX_CMD_SETCOMBINE_SOLID_LO);

    fill_rect = JFG_GFX_CMD_FILLRECT_HEAD
              | (((u32)width & 0x3FFU) << 14)
              | (((u32)height & 0x3FFU) << 2);
    clearScreenEmitGfx(dlist, fill_rect, 0U);

    texDPInit(dlist);
}
