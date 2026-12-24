/* Jet Force Gemini credits sequence tick/render and multiplayer HUD instrument setup/teardown. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b14.h"

static void creditsUpdateActiveLines(Wave6bModsMenuJfgCreditLine *credits, s32 delta, s32 *all_settled_out) {
    s32 all_settled = 1;
    s32 i;

    for (i = 0; i < JFG_CREDITS_LINE_COUNT; i++) {
        Wave6bModsMenuJfgCreditLine *line = &credits[i];
        s32 step_x;

        if (line->text == 0) {
            continue;
        }

        step_x = delta << JFG_CREDITS_MOVE_SPEED_SHIFT;
        if (line->timer > 0) {
            if (line->hold == 0) {
                line->timer = (s16)(line->timer - delta);
                all_settled = 0;
            }
            if ((i & 1) != 0) {
                line->x = (s16)(line->x - step_x);
                if (line->x < JFG_CREDITS_CENTER_X) {
                    line->x = JFG_CREDITS_CENTER_X;
                }
            } else {
                line->x = (s16)(line->x + step_x);
                if (line->x >= (JFG_CREDITS_CENTER_X + 1)) {
                    line->x = JFG_CREDITS_CENTER_X;
                }
            }
        } else if (line->hold == 0) {
            if ((i & 1) != 0) {
                line->x = (s16)(line->x + step_x);
                if (line->x >= (JFG_CREDITS_EXIT_RIGHT_X + 1)) {
                    line->x = JFG_CREDITS_EXIT_RIGHT_X;
                    line->text = 0;
                } else {
                    all_settled = 0;
                }
            } else {
                line->x = (s16)(line->x - step_x);
                if (line->x < JFG_CREDITS_EXIT_LEFT_X) {
                    line->x = JFG_CREDITS_EXIT_LEFT_X;
                    line->text = 0;
                } else {
                    all_settled = 0;
                }
            }
        }
    }

    *all_settled_out = all_settled;
}

static void creditsStepScript(Wave6bModsMenuJfgCreditLine *credits, s32 all_settled) {
    const s32 *str_table = jfgMod059StringTable();
    s16 *script = jfgMod059GetScriptPtr();
    s16 cmd = script[0];

    if (cmd == JFG_CREDITS_CMD_END) {
        jfgMod059SetDone(1);
        mainTitlePageInit();
        return;
    }

    if (cmd == JFG_CREDITS_CMD_RELEASE) {
        s16 slot_idx = script[1];

        jfgMod059SetScriptPtr(script + 1);
        credits[slot_idx].hold = 0;
        credits[slot_idx].timer = 0;
        jfgMod059SetScriptPtr(script + 2);
        return;
    }

    if (cmd != JFG_CREDITS_CMD_SPAWN) {
        return;
    }

    if (all_settled != 0) {
        s16 spawn_count = script[1];
        s16 hold_timer = script[2];

        amSndPlay(JFG_CREDITS_SFX_WHOOSH, NULL);
        gMod059_frontcreditsinit_bss_11 = 0;

        script += 3;
        jfgMod059SetScriptPtr(script);
        jfgMod059SetTimer(hold_timer);

        if (spawn_count != 0) {
            s16 str_idx = jfgMod059GetStringIdx();
            s32 slot_idx = 0;

            while (spawn_count != 0) {
                if (credits[slot_idx].text == 0) {
                    spawn_count = (s16)(spawn_count - 1);
                    credits[slot_idx].text = str_table[str_idx];
                    str_idx = (s16)(str_idx + 1);
                    credits[slot_idx].timer = hold_timer;
                }
                slot_idx++;
            }
            jfgMod059SetStringIdx(str_idx);
        }

        while (script[0] == JFG_CREDITS_CMD_HOLD) {
            s16 hold_slot = script[1];

            jfgMod059SetScriptPtr(script + 1);
            credits[hold_slot].hold = 1;
            script += 2;
            jfgMod059SetScriptPtr(script);
        }
    } else if (gMod059_frontcreditsinit_bss_11 == 0) {
        amSndPlay(JFG_CREDITS_SFX_WHOOSH, NULL);
        gMod059_frontcreditsinit_bss_11 = 1;
    }
}

void frontCredits(s32 delta) {
    Wave6bModsMenuJfgCreditLine *credits = jfgMod059CreditLines();
    s32 all_settled = 1;
    s32 i;

    creditsUpdateActiveLines(credits, delta, &all_settled);

    if (jfgMod059GetDone() == 0) {
        s16 timer = (s16)(jfgMod059GetTimer() - delta);

        jfgMod059SetTimer(timer);
        if (timer <= 0) {
            creditsStepScript(credits, all_settled);
        }
    }

    if (jfgMod059GetDone() == 0) {
        BytePtr *gfx_cursor = jfgMenuGfxCursor();

        fontUseFont(JFG_CREDITS_FONT_ID);
        for (i = 0; i < JFG_CREDITS_LINE_COUNT; i++) {
            Wave6bModsMenuJfgCreditLine *line = &credits[i];

            if (line->text != 0) {
                fontColour(0, 0, 0, (s8)0xFF, 0xFF);
                jfgMenuPrintXY(gfx_cursor, (s32)line->x, (s32)line->y, line->text, JFG_CREDITS_TEXT_ALIGN);
                fontColour((s8)0xFF, (s8)0xFF, (s8)0xFF, (s8)0xFF, 0xFF);
                jfgMenuPrintXY(
                    gfx_cursor,
                    (s32)line->x + 1,
                    (s32)line->y + 1,
                    line->text,
                    JFG_CREDITS_TEXT_ALIGN
                );
            }
        }
    }
}

void frontInitMultiInstruments(void) {
    Wave6bModsMenuJfgMenuFrontSlotV2 *slots = jfgMenuCurrentSlots();
    JfgMultiMeterVtx *outer_verts = jfgMod061OuterRingVerts();
    JfgMultiMeterVtx *inner_verts = jfgMod061InnerRingVerts();
    JfgMultiDialQuad *dial_quads = jfgMod061DialQuads();
    JfgMultiPlayerHudState *hud_states = jfgMod061HudStates();
    s32 angle = 0;
    s32 i;

    loadFrontEndList(jfgMod061FeLoadList());
    setupFrontEndList(jfgMod061FeSetupList());
    slots[0].scale *= 0.75f;

    outer_verts[0].x = 0;
    outer_verts[0].y = 0;
    outer_verts[0].z = 0;

    inner_verts[0].x = 0;
    inner_verts[0].y = 0;
    inner_verts[0].z = 0;
    inner_verts[0].r = 0xFFU;
    inner_verts[0].g = 0xFFU;
    inner_verts[0].b = 0xFFU;
    inner_verts[0].a = 0xFFU;

    for (i = 0; i < JFG_MULTI_INST_RING_SEGMENTS; i++) {
        f32 sin_cur = Sinf((u32)angle);
        f32 cos_cur = Cosf(angle);
        s32 next_angle = angle + JFG_MULTI_INST_ANGLE_STEP;
        f32 sin_next;
        f32 cos_next;

        outer_verts[i + 1].x = (s16)(s32)(JFG_MULTI_INST_OUTER_RADIUS * sin_cur);
        outer_verts[i + 1].y = (s16)(s32)(JFG_MULTI_INST_OUTER_RADIUS * cos_cur);
        outer_verts[i + 1].z = 0;

        inner_verts[i + 1].x = (s16)(s32)(JFG_MULTI_INST_INNER_RADIUS * sin_cur);
        inner_verts[i + 1].y = (s16)(s32)(JFG_MULTI_INST_INNER_RADIUS * cos_cur);
        inner_verts[i + 1].z = 0;
        inner_verts[i + 1].r = 0xFFU;
        inner_verts[i + 1].g = 0xFFU;
        inner_verts[i + 1].b = 0xFFU;
        inner_verts[i + 1].a = 0xFFU;

        dial_quads[i].center_x = JFG_MULTI_INST_DIAL_CENTER;
        dial_quads[i].center_y = JFG_MULTI_INST_DIAL_CENTER;
        dial_quads[i].x0 = (s16)(s32)((JFG_MULTI_INST_DIAL_RADIUS * sin_cur) + JFG_MULTI_INST_DIAL_OFFSET);
        dial_quads[i].y0 = (s16)(s32)((JFG_MULTI_INST_DIAL_RADIUS * cos_cur) + JFG_MULTI_INST_DIAL_OFFSET);

        sin_next = Sinf((u32)next_angle);
        dial_quads[i].x1 = (s16)(s32)((sin_next * JFG_MULTI_INST_DIAL_RADIUS) + JFG_MULTI_INST_DIAL_OFFSET);
        cos_next = Cosf(next_angle);
        dial_quads[i].y1 = (s16)(s32)((cos_next * JFG_MULTI_INST_DIAL_RADIUS) + JFG_MULTI_INST_DIAL_OFFSET);

        angle = next_angle;
    }

    for (i = 0; i < JFG_MULTI_INST_PLAYER_COUNT; i++) {
        s32 slot_idx;

        for (slot_idx = 0; slot_idx < JFG_MULTI_INST_PLAYER_COUNT; slot_idx++) {
            hud_states[i].bars[slot_idx].val_a = 0;
            hud_states[i].bars[slot_idx].val_b = 0;
        }
    }

    instInitHealthMeter();
    initColourCycle(jfgMod061CycleA(), JFG_MULTI_INST_CYCLE_ID_A);
    initColourCycle(jfgMod061CycleB(), JFG_MULTI_INST_CYCLE_ID_B);
    jfgMod061SetMeterTimer(0.0f);
    instInitMsgQueues();

    for (i = 0; i < JFG_MULTI_INST_PLAYER_COUNT; i++) {
        jfgMod061SetPanelTex(i, texLoadTexture(JFG_MULTI_INST_TEX_BASE + i));
    }

    gMod061_frontcleanupmultiinstrum_bss_9 = 0;
}

void frontCleanupMultiInstruments(void) {
    s32 i;

    freeFrontEndList(jfgMod061FeLoadList());
    instFreeHealthMeter();
    for (i = 0; i < JFG_MULTI_INST_PLAYER_COUNT; i++) {
        texFreeTexture(jfgMod061GetPanelTex(i));
    }
}
