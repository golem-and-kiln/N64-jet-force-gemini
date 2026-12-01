/* Jet Force Gemini character select badge animation, stat readout, and keyboard screen init. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b13.h"

static void frontBadgeUpdateMainSlot(JfgB13MenuFrontSlot *slot, JfgB13MenuObj *obj, s32 dt, f32 *out_anim_target) {
    JfgB13MenuObj *cam_obj = jfgMod041CamObj();
    JfgB13MenuCamState *cam_state;
    f32 target_x;
    f32 dist_x;
    s32 i;

    if (cam_obj == NULL) {
        gMod041_frontcharbadge_bss_9 = menuCamGetObjPtr();
        cam_obj = jfgMod041CamObj();
    }
    if (cam_obj == NULL) {
        return;
    }

    cam_state = cam_obj->state_68;
    gMod041_frontcharbadge_bss_10 = cam_state;
    if (cam_state == NULL) {
        return;
    }

    if ((cam_state->anim_frame <= 0.5f) || ((cam_state->flags & 4) == 0)) {
        target_x = 240.0f;
    } else {
        target_x = 100.0f;
    }

    dist_x = slot->pos.x - target_x;
    if (dist_x < 0.0f) {
        dist_x = -dist_x;
    }

    if (((cam_state->flags & 2) != 0) && (dist_x < 1.0f) && (target_x == 100.0f)) {
        for (i = 0; i < dt; i++) {
            s32 rot = (s32)slot->rot_x;
            s32 rem;
            s32 step;

            if (rot < 0) {
                rot += JFG_B13_BADGE_ROT_HALF;
                slot->rot_x = (s16)rot;
            }
            rem = JFG_B13_BADGE_ROT_HALF - rot;
            step = (rem >= (JFG_B13_BADGE_ROT_CAP + 1)) ? (JFG_B13_BADGE_ROT_CAP >> 4) : (rem >> 4);
            slot->rot_x = (s16)(rot + step);
        }

        if ((JFG_B13_BADGE_ROT_HALF - (s32)slot->rot_x) < 0x800) {
            *out_anim_target = gMod041_frontcharbadge_data_17;
        } else {
            *out_anim_target = gMod041_frontcharbadge_data_18;
        }
    } else {
        *out_anim_target = gMod041_frontcharbadge_data_19;
        slot->rot_x = (s16)((s32)slot->rot_x + (dt * JFG_B13_BADGE_ROT_STEP));
    }

    for (i = 0; i < dt; i++) {
        slot->pos.x += (target_x - slot->pos.x) * gMod041_frontcharbadge_data_20;
    }

    if (slot->pos.x > 230.0f) {
        obj->tex_frame_3A = cam_state->char_idx;
        if ((cam_state->flags & 4) != 0) {
            frontTeleporterTick(dt);
        }
    }
}

static void frontBadgeDrawStatsOverlay(s32 badge_idx, JfgB13MenuObj *obj, s32 dt) {
    s16 badge_state = gMod041_frontcharbadge_data_7;
    s16 phase_timer;
    s32 draw_stats = 1;
    s32 scroll_active = 0;
    s32 scroll_dir = 0;

    if (badge_state == 4) {
        return;
    }

    phase_timer = (s16)(jfgMod041GetPhaseTimer() + (s16)dt);
    jfgMod041SetPhaseTimer(phase_timer);

    switch (badge_state) {
    case 0:
        draw_stats = 0;
        break;
    case 1:
        if (phase_timer >= 0x79) {
            jfgMod041SetPhaseTimer(0);
            gMod041_frontcharbadge_data_7 = gMod041_frontcharbadge_bss_6;
            jfgMod041SetStatBar(0, 0);
            jfgMod041SetStatBar(1, 0);
            jfgMod041SetStatBar(2, 0);
            jfgMod041SetStatBar(3, 0);
        } else {
            scroll_active = 1;
        }
        break;
    case 2:
        scroll_dir = -0x40;
        if (phase_timer >= 0x3D) {
            jfgMod041SetPhaseTimer(0);
            gMod041_frontcharbadge_data_7 = 1;
            gMod041_frontcharbadge_bss_6 = 3;
        }
        break;
    case 3:
        scroll_dir = 0x40;
        if (phase_timer >= 0x3D) {
            jfgMod041SetPhaseTimer(0);
            gMod041_frontcharbadge_data_7 = 1;
            gMod041_frontcharbadge_bss_6 = 2;
        }
        break;
    default:
        break;
    }

    if (badge_idx == 0) {
        const JfgMod041BadgeTable *table = jfgMod041BadgeTable();
        const JfgB13BadgeFrontEntry *entry = jfgB13FrontendBadgeEntry((s32)table->front_slot_idx[(s32)obj->tex_frame_3A]);
        s32 scroll_y = gMod041_frontcharbadge_data_9 + (scroll_dir * dt);

        if (scroll_y < 0) {
            scroll_y = 0;
        }
        if (scroll_y >= (s32)entry->max_scroll) {
            scroll_y = (s32)entry->max_scroll - 1;
        }
        gMod041_frontcharbadge_data_9 = scroll_y;
    }

    if ((draw_stats == 0) || (fxFadeOn() != 0) || (badge_idx != 0)) {
        return;
    }

    {
        const JfgMod041BadgeTable *table = jfgMod041BadgeTable();
        const JfgB13BadgeStatCoord *coords = jfgMod041StatCoords(badge_idx);
        s32 stat_idx;

        for (stat_idx = 0; stat_idx < JFG_B13_BADGE_STAT_COUNT; stat_idx++) {
            u8 num_str[16];
            u16 stat_val = jfgMod041GetStatBar(stat_idx);
            s16 x = coords[stat_idx].x;

            fxInttostr(num_str, (s32)stat_val * 100, 0);
            if ((stat_idx >= 2) && (num_str[1] != '\0')) {
                const u8 *cursor = &num_str[1];
                u8 next_ch;

                do {
                    next_ch = cursor[1];
                    cursor++;
                    x = (s16)(x - 4);
                } while (next_ch != '\0');
            }

            fxTinyPrint(x, coords[stat_idx].y, num_str);

            if (scroll_active != 0) {
                stat_val = (u16)(stat_val + (u16)(table->stat_rates[stat_idx] * (u16)dt));
            }
            if ((s32)stat_val >= (JFG_B13_BADGE_STAT_MAX + 1)) {
                stat_val = 0;
            }
            jfgMod041SetStatBar(stat_idx, stat_val);
        }

        if (badge_idx == 0) {
            fxTinyPrint(0xF0, 0x89, jfgMod041BadgeLabel(0));
        } else {
            fxTinyPrint(0xD3, 0x86, jfgMod041BadgeLabel(1));
        }

        if (scroll_active != 0) {
            s32 timer = gMod041_frontcharbadge_data_6 - dt;
            gMod041_frontcharbadge_data_6 = timer;

            while (timer < 0) {
                BytePtr label = jfgMod041BadgeLabel(badge_idx);
                s32 label_len = jfgMod041BadgeLabelLen(badge_idx);
                u8 first_ch = label[0];
                s32 k;

                for (k = 0; k < label_len; k++) {
                    label[k] = label[k + 1];
                }
                label[label_len] = first_ch;
                timer += 6;
                gMod041_frontcharbadge_data_6 = timer;
            }
        }
    }
}

static void frontBadgeUpdateHumAudio(s32 dt) {
    s16 glow_vol = jfgMod041GetGlowVol();
    s16 flicker_timer = jfgMod041GetFlickerTimer();
    s32 decay;

    if (glow_vol > 0) {
        s32 vol = glow_vol >> 1;

        if (gMod041_frontcharbadge_data_10 == 0) {
            amSndPlay(JFG_B13_BADGE_SFX_HUM, &gMod041_frontcharbadge_data_10);
            vol = jfgMod041GetGlowVol() >> 1;
        }
        if (vol >= 0x80) {
            vol = 0x7F;
        }
        amSndSetVol(JFG_B13_BADGE_SFX_HUM, gMod041_frontcharbadge_data_10, vol & 0xFF);
    } else if (gMod041_frontcharbadge_data_10 != 0) {
        jfgB13SndStop(gMod041_frontcharbadge_data_10);
    }

    if (flicker_timer < dt) {
        s16 rnd_vol = (s16)mathRnd(0x80, 0xFF);
        glow_vol = jfgMod041GetGlowVol();
        if (glow_vol < rnd_vol) {
            jfgMod041SetGlowVol(rnd_vol);
            gMod041_frontcharbadge_bss_8 = (s16)mathRnd(1, 8);
        }
        jfgMod041SetFlickerTimer((s16)mathRnd(0xA0, 0xFF));
    } else {
        jfgMod041SetFlickerTimer((s16)(flicker_timer - dt));
    }

    glow_vol = jfgMod041GetGlowVol();
    decay = (s32)gMod041_frontcharbadge_bss_8 * dt;
    if (decay < glow_vol) {
        jfgMod041SetGlowVol((s16)(glow_vol - decay));
    } else {
        jfgMod041SetGlowVol(0);
    }
}

void frontCharBadge(s32 badge_idx, s32 show_badge, s32 dt) {
    JfgB13MenuFrontSlot *slots = jfgB13CurrentSlots();
    s32 slot_idx = (badge_idx == 0) ? JFG_B13_BADGE_SLOT_MAIN : JFG_B13_BADGE_SLOT_SECONDARY;
    JfgB13MenuFrontSlot *slot = &slots[slot_idx];
    JfgB13MenuObj *obj = jfgB13FrontendObj((s32)slot->def_idx);
    s16 badge_state = gMod041_frontcharbadge_data_7;
    f32 anim_target = 0.0f;

    if ((badge_state == 4) && (obj->anim_frame < gMod041_frontcharbadge_data_15)) {
        jfgMod041SetStatBar(0, 0);
        jfgMod041SetStatBar(1, 0);
        jfgMod041SetStatBar(2, 0);
        jfgMod041SetStatBar(3, 0);
        gMod041_frontcharbadge_data_7 = 1;
        jfgMod041SetPhaseTimer(0);
        gMod041_frontcharbadge_bss_6 = 3;
        badge_state = 1;
    } else if (gMod041_frontcharbadge_data_16 < obj->anim_frame) {
        gMod041_frontcharbadge_data_7 = 4;
        badge_state = 4;
    }

    if (badge_state != 4) {
        objScrollTexture(obj, dt);
    }
    obj->state_6C[(s32)obj->tex_frame_3A]->frame_delta = (s8)dt;

    if (badge_idx == 0) {
        frontBadgeUpdateMainSlot(slot, obj, dt, &anim_target);
    } else {
        slot->rot_x = 0;
        if (show_badge != 0) {
            anim_target = gMod041_frontcharbadge_data_22;
        } else {
            obj->anim_frame = 1.0f;
            anim_target = gMod041_frontcharbadge_data_23;
        }
    }

    objAnimDframe(obj, anim_target, (f32)dt);
    if (anim_target != gMod041_frontcharbadge_data_11) {
        if (gMod041_frontcharbadge_data_12 != 0) {
            jfgB13SndStop(gMod041_frontcharbadge_data_12);
        }
        if (anim_target == gMod041_frontcharbadge_data_24) {
            amSndPlay(JFG_B13_BADGE_SFX_MOVE_FAST, &gMod041_frontcharbadge_data_12);
        } else {
            amSndPlay(JFG_B13_BADGE_SFX_MOVE_SLOW, &gMod041_frontcharbadge_data_12);
        }
    }

    if (gMod041_frontcharbadge_data_25 < obj->anim_frame) {
        if ((slot->pos.x < 110.0f) || (badge_idx != 0)) {
            jfgMod041SetGlowVol(0xFF);
            gMod041_frontcharbadge_data_9 = 0;
            gMod041_frontcharbadge_bss_8 = 3;
        }
    }
    gMod041_frontcharbadge_data_11 = anim_target;

    if (badge_idx == 0) {
        rcpClearZBuffer(
            jfgB13GfxCursor(),
            320,
            240,
            (s32)((slot->pos.x - 56.0f) + 160.0f),
            (s32)((120.0f - slot->pos.y) - 142.0f),
            (s32)((slot->pos.x + 45.0f) + 160.0f),
            (s32)((120.0f - slot->pos.y) + 47.0f)
        );
    }

    camStandardPersp(jfgB13GfxCursor(), jfgB13MtxCursor());
    frontDrawCharBadge(badge_idx, gMod041_frontcharbadge_data_9);

    if (obj->anim_frame < gMod041_frontcharbadge_data_26) {
        frontBadgeDrawStatsOverlay(badge_idx, obj, dt);
        if (gMod041_frontcharbadge_data_7 != 4) {
            frontBadgeUpdateHumAudio(dt);
        }
    } else if (gMod041_frontcharbadge_data_10 != 0) {
        jfgB13SndStop(gMod041_frontcharbadge_data_10);
    }
}

void frontKeyboardInit(void) {
    JfgB13MenuFrontSlot *slots = jfgB13CurrentSlots();
    JfgKeyboardKeySlot *key_slots = jfgMod042KeySlots();
    JfgKeyboardSaveSlotEntry *save_entries = jfgMod042SaveSlotEntries();
    s8 *name_buf = jfgMod042NameBuffer();
    s32 i;

    if (gMod042_frontkeyboardgettiltlist_data_3 != 0) {
        return;
    }

    gMod042_frontkeyboardgettiltlist_data_3 = 1;
    loadFrontEndList(jfgMod042InitList());
    setupFrontEndList(jfgMod042SetupList());

    slots[JFG_B13_SLOT_KB_BG].def_idx = 0x97;
    slots[JFG_B13_SLOT_KB_CURSOR_A].rot_x = JFG_B13_SLOT_ROT_LOCKED;
    jfgMod042SetCursorBlink(0x7FF0);
    slots[JFG_B13_SLOT_KB_CURSOR_B].rot_x = JFG_B13_SLOT_ROT_LOCKED;

    for (i = 0; i < JFG_B13_KB_KEY_COUNT; i++) {
        key_slots[i].anim_val = 0.0f;
    }

    jfgMod042SetNameCursor(name_buf);
    name_buf[0] = 0;
    jfgMod042SetScrollState(0);
    jfgMod042SetScrollPos(-20.0f);
    jfgMod042SetInputLock(0);
    jfgMod042SetKeyMode(0);
    jfgMod042SetConfirmFlag(0);
    jfgMod042SetSelectedSlot(0);

    mainLoadAllGames(jfgB13DataWordAddr(&gMod042_frontkeyboardgettiltlist_bss_20));

    for (i = 0; i < JFG_B13_KB_SAVE_SLOT_COUNT; i++) {
        save_entries[i].slot_id = -1;
        save_entries[i].status = 0;
    }

    amTunePlay(2);
    gMod042_frontkeyboardgettiltlist_bss_1 = 0;
}
