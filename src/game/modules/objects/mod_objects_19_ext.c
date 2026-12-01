/* Procedural fire texture generator, module exit audio cleanup, CIC6105 stub, and floater/corkscrew squadron AI. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b15.h"

static u16 jfgFireTexelFromIntensity(u8 intensity) {
    s16 alpha = (s16)intensity;
    s16 high_nibble = (s16)(alpha >> 4);

    if (high_nibble != 0) {
        alpha = (s16)(alpha * high_nibble);
    }
    if (alpha >= 0x100) {
        alpha = JFG_FIRE_TEX_ALPHA_MAX;
    }
    return (u16)((u16)alpha | ((u16)intensity << 8));
}

static void jfgFloaterPickTargetXZ(
    JfgB15SquaddieState *squaddie,
    JfgB15Object *squadron,
    JfgB15SquadronState *squad_state
) {
    s16 angle = (s16)mathRnd(0, 0xFFFF);
    s32 max_dist = (s32)squad_state->wander_radius_xz << 4;
    f32 dist = (f32)mathRnd(-max_dist, max_dist);

    squaddie->dest_pos.x =
        (Cosf((s32)angle) * dist) +
        (squadron->pos.x + (f32)((s32)squad_state->area_offset_x << 4));
    squaddie->dest_pos.z =
        (Sinf((u32)(s32)angle) * dist) +
        (squadron->pos.z + (f32)((s32)squad_state->area_offset_z << 4));
}

void GenerateFireTexture(s32 tex_slot, OpaquePtr tex_header_raw, OpaquePtr unused_arg) {
    JfgFireTexHeader *tex_header = tex_header_raw;
    u8 buf_toggle = gMod143_fatbobdrawshockwave_data_4;
    u8 width = tex_header->width;
    u8 height = tex_header->height;
    s32 last_row = (s32)height - 1;
    u8 *src_buf;
    u8 *dst_buf;
    const u8 *seed_src;
    const u8 *src_px;
    u16 *out_row;
    u32 total_pixels;
    s32 row;
    s32 col;
    u32 idx;

    (void)unused_arg;

    if (buf_toggle != 0U) {
        src_buf = jfgB15GetCpuTexBufA(tex_slot);
    } else {
        src_buf = jfgB15GetCpuTexBufB(tex_slot);
    }

    if (width != 0U) {
        u8 *bottom_row = &src_buf[(u32)last_row * (u32)width];

        for (col = 0; col < (s32)width; col++) {
            bottom_row[col] = (u8)mathRnd(0, 0xFF);
        }
        buf_toggle = gMod143_fatbobdrawshockwave_data_4;
    }

    buf_toggle = (u8)(buf_toggle ^ 1U);
    gMod143_fatbobdrawshockwave_data_4 = buf_toggle;

    if (buf_toggle != 0U) {
        dst_buf = jfgB15GetCpuTexBufA(tex_slot);
    } else {
        dst_buf = jfgB15GetCpuTexBufB(tex_slot);
    }

    if (last_row != 0) {
        for (row = 0; row < (s32)height - 1; row++) {
            const u8 *row_curr = &src_buf[row * (s32)width];
            const u8 *row_below = &row_curr[width];
            u8 *row_out = &dst_buf[row * (s32)width];

            row_out[0] = (u8)(((s32)row_below[0] + (s32)row_curr[0] +
                               (s32)row_below[(s32)width - 1] + (s32)row_below[1]) >> 2);
            for (col = 1; col < (s32)width - 1; col++) {
                row_out[col] = (u8)(((s32)row_below[col] + (s32)row_curr[col] +
                                     (s32)row_below[col - 1] + (s32)row_below[col + 1]) >> 2);
            }
            row_out[(s32)width - 1] =
                (u8)(((s32)row_below[(s32)width - 1] + (s32)row_curr[(s32)width - 1] +
                      (s32)row_below[(s32)width - 2] + (s32)row_below[0]) >> 2);
        }
    }

    total_pixels = (u32)height * (u32)width;
    for (idx = 0U; idx < total_pixels; idx++) {
        s16 cooled = (s16)((s32)dst_buf[idx] - JFG_FIRE_TEX_COOL_STEP);

        if (cooled < 0) {
            cooled = 0;
        }
        dst_buf[idx] = (u8)cooled;
    }

    seed_src = jfgB15GetFireSeedData();
    if (gMod143_fatbobdrawshockwave_data_5 != 0) {
        for (idx = 0U; idx < total_pixels; idx++) {
            dst_buf[idx] = seed_src[idx];
        }
        gMod143_fatbobdrawshockwave_data_5 = 0;
    }

    if (height == 0U) {
        return;
    }

    src_px = dst_buf;
    out_row = tex_header->pixels;
    for (row = 0; row < (s32)height; row++) {
        s32 row_rem = last_row - row;

        if ((row_rem & 1) != 0) {
            for (col = 0; col < (s32)width; col++) {
                out_row[col] = jfgFireTexelFromIntensity(*src_px++);
            }
        } else {
            for (col = 0; col < (s32)width; col++) {
                out_row[col ^ 2] = jfgFireTexelFromIntensity(*src_px++);
            }
        }
        out_row += width;
    }
}

void _AutoExit00143(void) {
    if (gMod143_fatbobdrawshockwave_data_2 != 0) {
        amSndStop();
    }
}

s32 osRamTest3_6105(void) {
    return 1;
}

void BTSBFloater(OpaquePtr obj_raw) {
    JfgB15Object *obj = obj_raw;
    JfgB15SquaddieState *squaddie = obj->state_ptr;
    JfgB15Object *squadron = squaddie->owner_obj;
    JfgB15SquadronState *squad_state = squadron->state_ptr;

    if (squaddie->mission_id != JFG_B15_MISSION_FLOATER_FIRE) {
        if ((DoesSquaddieWantToFire(0.0f, 0.0f, 0x7FFF) != 0) &&
            (TryToSetMission(JFG_B15_MISSION_OWNER_FIRE, (s32)JFG_B15_MISSION_FLOATER_FIRE, 0U, 0U, 0U) != 0)) {
            s32 roll_a = mathRnd(0, 0x32);
            s32 roll_b = mathRnd(0, 0x32);

            if ((s32)squad_state->fire_chance >= (roll_b + roll_a)) {
                squadsFireWeapon(0, 0U, 0);
                squadsFireWeapon(1, 0U, 0);
            }
            ClearMissionFields(1, 0);
        }
    }
}

s32 FloaterMover(OpaquePtr obj_raw) {
    JfgB15Object *obj = obj_raw;
    JfgB15SquaddieState *squaddie = obj->state_ptr;
    JfgB15Object *squadron = squaddie->owner_obj;
    JfgB15SquadronState *squad_state = squadron->state_ptr;
    f32 half_height = (f32)((s32)squad_state->hover_half_height << 4);
    f32 center_y = squadron->pos.y + (f32)((s32)squad_state->area_offset_y << 4);
    f32 max_y = center_y + half_height;
    f32 min_y = center_y - half_height;
    f32 pos_y;

    if ((squaddie->action_a8 & JFG_B15_FLOATER_FLAG_INIT) == 0) {
        jfgFloaterPickTargetXZ(squaddie, squadron, squad_state);
        TryToSetAnim(0, JFG_B15_ANIM_FLOATER_RISE, 0, 0);
        squaddie->action_a8 = JFG_B15_FLOATER_FLAG_INIT;
    }

    pos_y = obj->pos.y;
    if (max_y <= pos_y) {
        if ((squaddie->action_a8 & JFG_B15_FLOATER_FLAG_DESCENDING) == 0) {
            squaddie->action_a8 = (s16)(squaddie->action_a8 | JFG_B15_FLOATER_FLAG_DESCENDING);
            TryToSetAnim(0, JFG_B15_ANIM_FLOATER_FALL, 0, 0);
        }
    } else if (pos_y <= min_y) {
        if ((squaddie->action_a8 & JFG_B15_FLOATER_FLAG_DESCENDING) != 0) {
            squaddie->action_a8 = (s16)(squaddie->action_a8 & ~JFG_B15_FLOATER_FLAG_DESCENDING);
            TryToSetAnim(0, JFG_B15_ANIM_FLOATER_RISE, 0, 0);
            jfgFloaterPickTargetXZ(squaddie, squadron, squad_state);
        }
    }

    if ((squaddie->action_a8 & JFG_B15_FLOATER_FLAG_DESCENDING) != 0) {
        squaddie->dest_pos.y = min_y - JFG_B15_FLOATER_Y_MARGIN;
        obj->action_state_84 = 0;
    } else {
        squaddie->dest_pos.y = max_y + JFG_B15_FLOATER_Y_MARGIN;
        obj->action_state_84 = 8;
    }

    return TryToUpdateAnim(0U, 1.0f);
}

void BTSBGalaxianCorkScrew(OpaquePtr obj_raw) {
    JfgB15Object *obj = obj_raw;
    JfgB15SquaddieState *squaddie = obj->state_ptr;
    JfgB15Object *squadron = squaddie->owner_obj;
    JfgB15SquadronState *squad_state = squadron->state_ptr;

    if (DoesSquaddieWantToFire(0.0f, 0.0f, 0x7FFF) != 0) {
        s32 roll_a = mathRnd(0, 0x32);
        s32 roll_b = mathRnd(0, 0x32);

        if ((roll_b + roll_a) < (s32)squad_state->corkscrew_chance) {
            if ((squaddie->mission_id != JFG_B15_MISSION_CORKSCREW) &&
                (TryToSetMission(JFG_B15_MISSION_OWNER_CORKSCREW, (s32)JFG_B15_MISSION_CORKSCREW, 0U, 0U, 0U) != 0)) {
                TryToSetAnim(
                    JFG_B15_ANIM_GROUP_CORKSCREW,
                    JFG_B15_ANIM_CORKSCREW,
                    JFG_B15_ANIM_PRIORITY_CORKSCREW,
                    0
                );
            }
        }
    }
}
