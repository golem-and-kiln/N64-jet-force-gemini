/* Hint text stream rendering/level launch and blood spurt/hit sprite lifecycle. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b18.h"

s32 hinttextupdate_step_20(s32 dl_handle, OpaquePtr text_stream_raw, s32 scroll_line) {
    BytePtr cursor = text_stream_raw;
    s32 has_more = 0;
    s32 done = 0;
    s32 line_height = (s32)fontYSpacing(JFG_HINT_FONT_ID);
    s32 lines_left = (JFG_HINT_VIEWPORT_HEIGHT / line_height) - 1;
    s32 cursor_y = ((JFG_HINT_VIEWPORT_HEIGHT - (lines_left * line_height)) >> 1) + JFG_HINT_VIEWPORT_TOP_Y;

    fontBackground(0, 0, 0, 0);
    fontColour(-1, -1, -1, -1, (gMod007_hinttextupdate_data_4 * 0xFF) >> 8);
    fontUseFont(JFG_HINT_FONT_ID);

    while (done == 0) {
        s32 shadow_mode = 0;
        u8 opcode = cursor[0];
        s32 pos_x = JFG_HINT_DEFAULT_X;
        s32 wrap_w = JFG_HINT_DEFAULT_WRAP_W;
        BytePtr line_text = NULL;
        s32 indent_flag = 0;

        switch (opcode) {
        case JFG_HINT_CMD_NEWLINE:
            if (scroll_line == 0) {
                lines_left--;
                cursor_y += line_height;
            } else {
                scroll_line--;
            }
            cursor += 4;
            break;

        case JFG_HINT_CMD_TEXT_CENTER:
            line_text = jfgHintUnpackStreamStr(cursor);
            cursor += 4;
            shadow_mode = JFG_HINT_SHADOW_CENTER;
            pos_x = JFG_HINT_CENTER_X;
            break;

        case JFG_HINT_CMD_TEXT:
            line_text = jfgHintUnpackStreamStr(cursor);
            cursor += 4;
            break;

        case JFG_HINT_CMD_TEXT_RIGHT:
            line_text = jfgHintUnpackStreamStr(cursor);
            cursor += 4;
            shadow_mode = JFG_HINT_SHADOW_RIGHT;
            pos_x = JFG_HINT_RIGHT_X;
            break;

        case JFG_HINT_CMD_TEXT_INDENT:
            line_text = jfgHintUnpackStreamStr(cursor);
            cursor += 4;
            indent_flag = 1;
            break;

        case JFG_HINT_CMD_SET_COLOUR: {
            u8 r = cursor[1];
            u8 g = cursor[2];
            u8 b = cursor[3];
            u8 a = cursor[5];
            s32 alpha_arg = ((s32)cursor[6] * gMod007_hinttextupdate_data_4) >> 8;

            cursor += 8;
            fontColour((s8)r, (s8)g, (s8)b, (s8)a, alpha_arg);
            break;
        }

        case JFG_HINT_CMD_SET_BG: {
            u8 r = cursor[1];
            u8 g = cursor[2];
            u8 b = cursor[3];
            u8 a = cursor[5];

            cursor += 8;
            fontBackground((s8)r, (s8)g, (s8)b, (s8)a);
            break;
        }

        default:
            done = 1;
            break;
        }

        while ((line_text != NULL) && (lines_left >= 0)) {
            BytePtr line_start = NULL;

            if (indent_flag != 0) {
                pos_x += JFG_HINT_INDENT_X;
                wrap_w -= JFG_HINT_INDENT_X;
            }

            line_text = fontGetLine(JFG_HINT_FONT_ID, line_text, wrap_w, &line_start);
            if (line_text != NULL) {
                if (scroll_line == 0) {
                    lines_left--;
                    if (lines_left >= 0) {
                        u8 saved_ch = *line_text;

                        *line_text = 0U;
                        jfgHintFontPrintXY(dl_handle, pos_x, cursor_y, line_start, shadow_mode);
                        *line_text = saved_ch;
                        cursor_y += line_height;
                    }
                } else {
                    scroll_line--;
                }
            }

            if (indent_flag != 0) {
                pos_x -= JFG_HINT_INDENT_X;
                wrap_w += JFG_HINT_INDENT_X;
                indent_flag = 0;
            }
        }

        if (lines_left < 0) {
            has_more = 1;
            done = 1;
        }
    }

    return has_more;
}

void hinttextLoadObject(f32 pos_x, f32 pos_y, f32 pos_z, f32 rot_y, f32 scale) {
    JfgHintObjectSetup setup;
    JfgHintNpcObj *npc_obj;

    if (gMod007_hinttextupdate_data_21 == -1) {
        return;
    }

    hinttextFreeObject();

    setup.type_id = (s16)gMod007_hinttextupdate_data_21;
    setup.flags_02 = 0x10;
    setup.flags_03 = 0;
    setup.pos_x = (s16)(s32)pos_x;
    setup.pos_y = (s16)(s32)pos_y;
    setup.pos_z = (s16)(s32)pos_z;
    setup.rot_y = (s8)(s32)rot_y;
    setup.flags_0B = 0;
    setup.scale = scale;

    npc_obj = jfgHintSetupObject(&setup);
    gMod007_hinttextupdate_data_20 = npc_obj;
    if (npc_obj != NULL) {
        npc_obj->state_3C = 0;
    }
    gMod007_hinttextupdate_data_21 = -1;
}

void hinttextFreeObject(void) {
    JfgHintNpcObj *npc_obj = gMod007_hinttextupdate_data_20;

    if (npc_obj != NULL) {
        npc_obj->remove_flag = 1;
        gMod007_hinttextupdate_data_20 = NULL;
    }
}

void hinttextStartLevel(void) {
    Wave8ModsObjectsJfgHintPlayerObjV2 *player;
    s32 next_char;

    if (gMod007_hinttextupdate_data_22 == -1) {
        return;
    }

    player = jfgHintGetPlayerObj(0);
    if (player != NULL) {
        controlSetPlayerSetup(
            (s16)(s32)player->pos.x,
            (s16)(s32)(player->pos.y + 2.0f),
            (s16)(s32)player->pos.z,
            player->rot_x
        );
    }

    next_char = (s32)mainGetNextCharacter();
    mainChangeLevel(gMod007_hinttextupdate_data_22, next_char, 0, (s32)frontGetMode(), 1, 0);
    gMod007_hinttextupdate_data_22 = -1;
}

void bloodspurtupdateall_step_1(void) {
    JfgBloodSpurt *spurts = jfgBloodGetSpurts();
    s32 idx;

    for (idx = 0; idx < JFG_BLOOD_TEX_COUNT; idx++) {
        jfgBloodSetTexture(idx, texLoadTexture(JFG_BLOOD_TEX_BASE_ID + idx));
    }
    jfgBloodSetSprite(texLoadSprite(JFG_BLOOD_SPRITE_ID, 1));

    for (idx = 0; idx < JFG_BLOOD_SPURT_POOL_SIZE; idx++) {
        spurts[idx].state = JFG_BLOOD_STATE_FREE;
    }

    gMod008_bloodspurtupdateall_bss_11 = 0;
    gMod008_bloodspurtupdateall_data_4 = 1;
    gMod008_bloodspurtupdateall_bss_1 = 0;
    gMod008_bloodspurtupdateall_bss_2 = 0;
    gMod008_bloodspurtupdateall_bss_12 = 0;
}

void bloodSpurtFreeLib(void) {
    if (gMod008_bloodspurtupdateall_data_4 != 0) {
        JfgBloodSpurt *spurts = jfgBloodGetSpurts();
        OpaquePtr sprite = jfgBloodGetSprite();
        s32 idx;

        for (idx = 0; idx < JFG_BLOOD_TEX_COUNT; idx++) {
            OpaquePtr tex = jfgBloodGetTexture(idx);
            if (tex != NULL) {
                texFreeTexture(tex);
            }
        }
        if (sprite != NULL) {
            texFreeSprite(sprite);
        }
        for (idx = 0; idx < JFG_BLOOD_SPURT_POOL_SIZE; idx++) {
            spurts[idx].state = JFG_BLOOD_STATE_FREE;
        }
        gMod008_bloodspurtupdateall_bss_11 = 0;
    }

    gMod008_bloodspurtupdateall_data_4 = 0;
    gMod008_bloodspurtupdateall_bss_1 = 0;
    gMod008_bloodspurtupdateall_bss_2 = 0;
}

void bloodSpurtAdd(
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    f32 vel_x,
    f32 vel_y,
    f32 vel_z,
    s32 alpha,
    s32 color_idx,
    f32 scale
) {
    JfgBloodSpurt *spurts = jfgBloodGetSpurts();
    s32 idx;

    if (gMod008_bloodspurtupdateall_data_4 == 0) {
        bloodspurtupdateall_step_1();
    }

    if (gMod008_bloodspurtupdateall_bss_1 >= JFG_BLOOD_SPURT_POOL_SIZE) {
        return;
    }

    for (idx = 0; idx < JFG_BLOOD_SPURT_POOL_SIZE; idx++) {
        if (spurts[idx].state == JFG_BLOOD_STATE_FREE) {
            JfgBloodSpurt *spurt = &spurts[idx];
            s16 scaled_alpha = (s16)(alpha << JFG_BLOOD_ALPHA_SHIFT);

            spurt->vel.x = vel_x;
            spurt->vel.y = vel_y;
            spurt->vel.z = vel_z;
            spurt->state = JFG_BLOOD_STATE_FLYING;
            spurt->lifetime = JFG_BLOOD_DECAL_LIFETIME;
            spurt->prev_pos.x = pos_x;
            spurt->prev_pos.y = pos_y;
            spurt->prev_pos.z = pos_z;
            spurt->sprite_frame = 0.0f;
            spurt->scale = scale;
            spurt->pos.x = pos_x;
            spurt->pos.y = pos_y;
            spurt->pos.z = pos_z;
            spurt->tracer_tex_idx = (u8)mathRnd(0, 1);
            spurt->alpha_cur = scaled_alpha;
            spurt->alpha_target = scaled_alpha;
            if (rainbowblood != 0U) {
                spurt->color_idx = (u8)mathRnd(0, JFG_BLOOD_RAINBOW_MAX_COLOR);
            } else {
                spurt->color_idx = (u8)color_idx;
            }
            spurt->splat_tex_idx = (u8)mathRnd(0, JFG_BLOOD_SPLAT_TEX_MAX_IDX);
            gMod008_bloodspurtupdateall_bss_1++;
            return;
        }
    }
}

void bloodHitSpriteAdd(f32 pos_x, f32 pos_y, f32 pos_z, s32 alpha, s32 color_idx) {
    JfgBloodHitSprite *hit_sprites = jfgBloodGetHitSprites();
    s32 idx;

    if (gMod008_bloodspurtupdateall_data_4 == 0) {
        bloodspurtupdateall_step_1();
    }

    if (gMod008_bloodspurtupdateall_bss_2 >= JFG_BLOOD_HIT_SPRITE_POOL_SIZE) {
        return;
    }

    for (idx = 0; idx < JFG_BLOOD_HIT_SPRITE_POOL_SIZE; idx++) {
        if (hit_sprites[idx].active == 0U) {
            JfgBloodHitSprite *hit = &hit_sprites[idx];

            hit->pos.x = pos_x;
            hit->pos.y = pos_y;
            hit->pos.z = pos_z;
            hit->alpha = (u8)alpha;
            hit->active = 1U;
            hit->sprite_frame = 0.0f;
            hit->color_idx = (u8)color_idx;
            gMod008_bloodspurtupdateall_bss_2++;
            return;
        }
    }
}

void bloodSpurtUpdateAll(s32 delta_frames) {
    f32 dt = (f32)delta_frames;
    JfgBloodSpurt *spurts = jfgBloodGetSpurts();
    JfgBloodHitSprite *hit_sprites = jfgBloodGetHitSprites();
    OpaquePtr blood_sprite = jfgBloodGetSprite();
    s32 anim_loop = 1;
    f32 kill_y = (f32)jfgBloodGetTrackHeader()->min_y - JFG_BLOOD_FALL_KILL_OFFSET;
    s32 idx;

    for (idx = 0; idx < JFG_BLOOD_SPURT_POOL_SIZE; idx++) {
        JfgBloodSpurt *spurt = &spurts[idx];

        switch (spurt->state) {
        case JFG_BLOOD_STATE_FLYING: {
            spurt->pos.y += spurt->vel.y * dt;
            if (spurt->pos.y < kill_y) {
                spurt->state = JFG_BLOOD_STATE_FREE;
                gMod008_bloodspurtupdateall_bss_1--;
            } else {
                s32 is_odd = idx & 1;

                spurt->pos.x += spurt->vel.x * dt;
                spurt->pos.z += spurt->vel.z * dt;
                spurt->vel.y -= gMod008_bloodspurtupdateall_data_7 * dt;

                if (((is_odd != 0) && (gMod008_bloodspurtupdateall_bss_12 != 0)) ||
                    ((is_odd == 0) && (gMod008_bloodspurtupdateall_bss_12 == 0))) {
                    JfgBloodTrackHit hit;

                    if (trackNearestIntersection(0, &spurt->prev_pos, &spurt->pos, &hit, JFG_BLOOD_TRACK_FLAGS, 0) != 0) {
                        u16 sfx_id;

                        spurt->splat_normal = hit.normal;
                        spurt->splat_dist = hit.plane_dist;
                        spurt->pos = hit.hit_pos;
                        spurt->alpha_target = (s16)((0xFFU - (((hit.surface_flags >> 22) & 7U) << 5)) << JFG_BLOOD_ALPHA_SHIFT);
                        spurt->scale *= 2.0f + ((f32)(mathRnd(0, 0xFF) - 0x80) * gMod008_bloodspurtupdateall_data_8);

                        sfx_id = (u16)(mathRnd(0, 3) + JFG_BLOOD_SFX_SPLAT_BASE);
                        jfgBloodPlaySndXYZ(sfx_id, spurt->pos, JFG_BLOOD_SFX_PRIORITY);

                        if ((hit.hit_obj == 0) && (hit.surface_type != JFG_BLOOD_WATER_SURFACE_TYPE)) {
                            f32 horiz_len = sqrtf((hit.normal.z * hit.normal.z) + (hit.normal.x * hit.normal.x));
                            s16 pitch = (s16)(Arctanf(hit.normal.y, horiz_len) - JFG_BLOOD_ANGLE_QUARTER_TURN);
                            s16 yaw = (s16)Arctanf(-hit.normal.x, -hit.normal.z);
                            s16 roll = (s16)mathRnd(-0x8000, 0x7FFF);
                            s32 neg_pitch = -(s32)pitch;
                            f32 cos_roll = Cosf((s32)roll);
                            f32 sin_roll = Sinf((u32)(s32)roll);
                            f32 cos_pitch = Cosf(neg_pitch);
                            f32 sin_pitch = Sinf((u32)neg_pitch);
                            f32 cos_yaw = Cosf((s32)yaw);
                            f32 sin_yaw = Sinf((u32)(s32)yaw);
                            f32 sin10 = JFG_BLOOD_SPLAT_HALF_EXTENT * sin_roll;
                            f32 cos10 = JFG_BLOOD_SPLAT_HALF_EXTENT * cos_roll;
                            f32 spurt_scale = spurt->scale;
                            f32 ax_local = ((-JFG_BLOOD_SPLAT_HALF_EXTENT * cos_roll) + sin10) * spurt_scale;
                            f32 ay_local = (cos10 - (-JFG_BLOOD_SPLAT_HALF_EXTENT * sin_roll)) * spurt_scale;
                            f32 ay_pitched = ay_local * cos_pitch;
                            f32 bx_local = (cos10 + sin10) * spurt_scale;
                            f32 by_local = (cos10 - sin10) * spurt_scale;
                            f32 by_pitched = by_local * cos_pitch;

                            spurt->has_splat = 1U;
                            spurt->splat_vtx_a.x = (s16)(s32)((ax_local * cos_yaw) + (ay_pitched * sin_yaw));
                            spurt->splat_vtx_a.y = (s16)(s32)(ay_local * sin_pitch);
                            spurt->splat_vtx_a.z = (s16)(s32)((ay_pitched * cos_yaw) - (ax_local * sin_yaw));

                            spurt->splat_vtx_b.x = (s16)(s32)((bx_local * cos_yaw) + (by_pitched * sin_yaw));
                            spurt->splat_vtx_b.y = (s16)(s32)(by_local * sin_pitch);
                            spurt->splat_vtx_b.z = (s16)(s32)((by_pitched * cos_yaw) - (bx_local * sin_yaw));
                        } else {
                            spurt->has_splat = 0U;
                        }

                        spurt->state = JFG_BLOOD_STATE_SPLASH;
                    } else {
                        spurt->prev_pos = spurt->pos;
                    }
                }
            }
            break;
        }

        case JFG_BLOOD_STATE_SPLASH:
            spurt->alpha_cur = (s16)(spurt->alpha_cur + ((s32)(spurt->alpha_target - spurt->alpha_cur) >> 1));
            if (texAnimateSprite(blood_sprite, &anim_loop, JFG_BLOOD_SPLASH_ANIM_RATE, &spurt->sprite_frame, delta_frames) != 0) {
                spurt->state = JFG_BLOOD_STATE_DECAL;
            }
            break;

        case JFG_BLOOD_STATE_DECAL:
            spurt->lifetime = (s16)(spurt->lifetime - delta_frames);
            if (spurt->lifetime < 0) {
                spurt->state = JFG_BLOOD_STATE_FREE;
                gMod008_bloodspurtupdateall_bss_1--;
            }
            break;

        default:
            break;
        }
    }

    gMod008_bloodspurtupdateall_bss_12 ^= 1;
    anim_loop = 1;

    for (idx = 0; idx < JFG_BLOOD_HIT_SPRITE_POOL_SIZE; idx++) {
        JfgBloodHitSprite *hit = &hit_sprites[idx];

        if ((hit->active != 0U) &&
            (texAnimateSprite(blood_sprite, &anim_loop, JFG_BLOOD_HIT_ANIM_RATE, &hit->sprite_frame, delta_frames) != 0)) {
            hit->active = 0U;
            gMod008_bloodspurtupdateall_bss_2--;
        }
    }
}
