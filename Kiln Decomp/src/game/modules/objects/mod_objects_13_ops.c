/* Generic player init, CIC 6105 check, ammo pickup, bubbler, buoy, and butterfly initialization. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b06.h"

void genericplayerInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgGenericPlayerObj *obj = obj_raw;
    const JfgGenericPlayerSetup *setup = setup_raw;
    JfgGenericPlayerState *state = obj->state;
    s32 screen_width = 0;
    s32 screen_height = 0;

    viGetCurrentSize(&screen_width, &screen_height);
    state->player_index = setup->player_index;
    state->aim_pitch_02 = 0;
    state->aim_yaw_04 = 0;
    state->aim_flags_06 = 0;
    state->score_timer_08 = 0;
    state->char_id = setup->char_id;
    state->ammo = clayPigeonAmmo;
    state->grenades = clayPigeonGrenades;
    state->center_x = (f32)((u32)screen_width >> 1);
    state->center_y = (f32)((u32)screen_height >> 1);
    state->crosshair_dx = 0.0f;
    state->crosshair_dy = 0.0f;
}

s32 osCartDmaTest3_6105(void) {
    if (securitybuffer != NULL) {
        u32 *sec_words = securitybuffer;

        romCopy(JFG_CART_DMA_ROM_OFFSET, sec_words, JFG_CART_DMA_READ_BYTES);
        if ((sec_words[0] == JFG_CIC6105_MAGIC_WORD0) &&
            (sec_words[1] == JFG_CIC6105_MAGIC_WORD1)) {
            return 1;
        }
    }
    return 0;
}

void ammoPickupInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgAmmoPickupObj *obj = obj_raw;
    const JfgAmmoPickupSetup *setup = setup_raw;
    JfgAmmoPickupState *state = obj->state;

    state->pickup_type = setup->pickup_type;
    state->respawn_secs = (u8)setup->respawn_secs;
    state->weapon_id = setup->weapon_id;
    state->respawn_timer = 0;
    state->fade.alpha = JFG_AMMO_PICKUP_ALPHA_MAX;
    state->flag_id = setup->flag_id;
    obj->yaw = (s16)(setup->yaw_byte << 8);
    objAnimSetMove(obj, 0, 0.0f);
}

void ammoPickupControl(BytePtr obj_raw_bytes, s16 delta_frames) {
    OpaquePtr obj_raw = obj_raw_bytes;
    JfgAmmoPickupObj *obj = obj_raw;
    JfgAmmoPickupState *state = obj->state;
    JfgAmmoPlayerObj *hit_players[JFG_AMMO_PICKUP_MAX_PLAYERS] = {0};
    s32 hit_count;
    s32 i;

    runlinkSetDestructTimer(gMod072_ammopickupinit_data_1, 2, 2);

    if ((state->pickup_type == JFG_AMMO_PICKUP_CAPACITY) &&
        (mainGetGameFlag((s32)state->flag_id + JFG_AMMO_PICKUP_FLAG_OFFSET) != 0)) {
        objFreeObject(obj);
        return;
    }

    if ((state->pickup_type == JFG_AMMO_PICKUP_LARGE) ||
        (state->pickup_type == JFG_AMMO_PICKUP_CAPACITY)) {
        obj->yaw = (s16)(obj->yaw + (delta_frames << JFG_AMMO_PICKUP_YAW_SHIFT));
    }

    hit_count = hitPlayer(
        obj->pos.x,
        obj->pos.y,
        obj->pos.z,
        JFG_AMMO_PICKUP_HIT_RADIUS,
        0,
        jfgAmmoPlayersWord(hit_players)
    );

    if (state->fade.alpha == 0) {
        state->respawn_timer = (s16)(state->respawn_timer - delta_frames);
        if (state->respawn_timer <= 0) {
            state->respawn_timer = 0;
            if (hit_count == 0) {
                state->fade.alpha = delta_frames;
            }
        }
        return;
    }

    state->fade.alpha = (s16)(state->fade.alpha + (delta_frames * JFG_AMMO_PICKUP_FADE_STEP));
    if (state->fade.alpha >= (JFG_AMMO_PICKUP_ALPHA_MAX + 1)) {
        state->fade.alpha = JFG_AMMO_PICKUP_ALPHA_MAX;
    }

    for (i = 0; i < hit_count; i++) {
        JfgAmmoPlayerState *player_state = hit_players[i]->state;
        u8 weapon_id = state->weapon_id;
        OpaquePtr char_raw = mainGetGameCharacter(player_state->player_idx, player_state->char_id);
        JfgAmmoCharStats *char_stats = char_raw;
        OpaquePtr wdef_raw = controlGetWeaponDef((s32)weapon_id);
        const JfgAmmoWeaponDef *weapon_def = wdef_raw;
        s32 can_collect = 0;

        if ((char_stats->unlocked_weapons & (1U << weapon_id)) != 0U) {
            if ((state->pickup_type != JFG_AMMO_PICKUP_CAPACITY) ||
                (weapon_def->capacity_cap >= (char_stats->max_ammo[weapon_id] + weapon_def->capacity_upgrade))) {
                can_collect = 1;
            }
        }

        if (can_collect != 0) {
            s16 msg_id = (s16)weapon_id;

            i = hit_count;
            switch (state->pickup_type) {
            case JFG_AMMO_PICKUP_SMALL: {
                u16 max_ammo = char_stats->max_ammo[weapon_id];
                u16 new_ammo = (u16)(char_stats->ammo[weapon_id] + weapon_def->ammo_small);

                msg_id = (s16)(weapon_id + JFG_AMMO_MSG_BASE_SMALL);
                char_stats->ammo[weapon_id] = (new_ammo > max_ammo) ? max_ammo : new_ammo;
                amSndPlay(JFG_AMMO_PICKUP_SND_DEFAULT, NULL);
                break;
            }
            case JFG_AMMO_PICKUP_LARGE: {
                u16 max_ammo = char_stats->max_ammo[weapon_id];
                u16 new_ammo = (u16)(char_stats->ammo[weapon_id] + weapon_def->ammo_large);

                msg_id = (s16)(weapon_id + JFG_AMMO_MSG_BASE_LARGE);
                char_stats->ammo[weapon_id] = (new_ammo > max_ammo) ? max_ammo : new_ammo;
                amSndPlay(JFG_AMMO_PICKUP_SND_DEFAULT, NULL);
                break;
            }
            case JFG_AMMO_PICKUP_CAPACITY:
                msg_id = (s16)(weapon_id + JFG_AMMO_MSG_BASE_CAPACITY);
                char_stats->max_ammo[weapon_id] = (u16)(char_stats->max_ammo[weapon_id] + weapon_def->capacity_upgrade);
                mainSetGameFlag((s32)state->flag_id + JFG_AMMO_PICKUP_FLAG_OFFSET, 1);
                amSndPlay(JFG_AMMO_PICKUP_SND_CAPACITY, NULL);
                break;
            case JFG_AMMO_PICKUP_FULL:
                msg_id = (s16)(weapon_id + JFG_AMMO_MSG_BASE_FULL);
                char_stats->ammo[weapon_id] = char_stats->max_ammo[weapon_id];
                amSndPlay(JFG_AMMO_PICKUP_SND_DEFAULT, NULL);
                break;
            default:
                break;
            }

            instQueueMsg(jfgAmmoPlayerStateAsBytes(player_state), msg_id);
            if (state->respawn_secs != 0) {
                state->respawn_timer = (s16)(state->respawn_secs * JFG_AMMO_PICKUP_TICKS_PER_SEC);
                state->fade.alpha = 0;
            } else {
                objFreeObject(obj);
            }
        }
    }
}

u8 ammoPickupGetFade(OpaquePtr obj_raw, s32 player_no) {
    const JfgAmmoPickupObj *obj = obj_raw;
    const JfgAmmoPickupState *state = obj->state;
    const JfgAmmoPlayerObj *player = jfgAmmoPlayerFromHandle(objGetPlayerNo(player_no));

    if (player != NULL) {
        u8 weapon_id = state->weapon_id;
        OpaquePtr char_raw = mainGetGameCharacter(player_no, player->state->char_id);
        const JfgAmmoCharStats *char_stats = char_raw;
        OpaquePtr wdef_raw = controlGetWeaponDef((s32)weapon_id);
        const JfgAmmoWeaponDef *weapon_def = wdef_raw;

        if (((char_stats->unlocked_weapons & (1U << weapon_id)) == 0U) ||
            ((state->pickup_type == JFG_AMMO_PICKUP_CAPACITY) &&
             (weapon_def->capacity_cap < (char_stats->max_ammo[weapon_id] + weapon_def->capacity_upgrade)))) {
            return (u8)((state->fade.alpha >> 2) & 0xFF);
        }
    }
    return state->fade.bytes.low_byte;
}

void bubblerInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgBubblerObj *obj = obj_raw;
    const JfgBubblerSetup *setup = setup_raw;

    partInitTriggerPos(obj->trigger_70, setup->param_0B, (s16)setup->param_0A, 0, 0, 0);
    obj->spawn_chance = (s32)setup->spawn_chance;
}

void bubblerControl(BytePtr obj_raw_bytes, s32 delta_frames) {
    OpaquePtr obj_raw = obj_raw_bytes;
    JfgBubblerObj *obj = obj_raw;

    if (obj->spawn_chance >= mathRnd(0, JFG_BUBBLER_RAND_MAX)) {
        obj->trigger_active = 1;
    } else {
        obj->trigger_active = 0;
    }
    partUpdateTriggers(obj, delta_frames);
}

void buoyInit(s32 obj_handle, s32 setup_handle) {
    (void)setup_handle;
    hitInitObjectHit(
        jfgBuoyObjHandleAsF32Ptr(obj_handle),
        -1,
        JFG_BUOY_HIT_SHAPE,
        JFG_BUOY_HIT_GROUP,
        0,
        0,
        0,
        JFG_BUOY_HIT_RADIUS,
        JFG_BUOY_HIT_RADIUS,
        JFG_BUOY_HIT_MASS,
        JFG_BUOY_HIT_IMPULSE,
        JFG_BUOY_HIT_FLAGS
    );
}

void buoyControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgBuoyObj *obj = obj_raw;

    obj->anim_phase += (f32)delta_frames * JFG_BUOY_SPIN_RATE;
}

void butterflyInit(OpaquePtr obj_raw, OpaquePtr setup_raw, s32 reinit) {
    JfgButterflyObj *obj = obj_raw;
    const JfgButterflySetup *setup = setup_raw;
    JfgButterflyState *state = obj->state;
    const JfgButterflyTexEntry *tex_table = jfgButterflyTexTable();
    const Vec3s *wing_table = jfgButterflyWingTable();
    const JfgButterflyWingTex *tex_hdr;
    s32 mask_u = 0;
    s32 mask_v = 0;
    s32 i;

    if (reinit == 0) {
        obj->vel.y = 0.0f;
        state->bob_dir = 0;
        state->target_obj = NULL;
        state->timer_104 = 0;
        state->ai_state = JFG_BUTTERFLY_STATE_IDLE;
        state->turn_speed = JFG_BUTTERFLY_TURN_RATE_MIN;
        state->speed = 0.0f;

        for (i = 0; i < JFG_BUTTERFLY_WING_ENTRY_COUNT; i++) {
            state->tex_entries[i].header_bytes[0] = tex_table[i].header_bytes[0];
            state->tex_entries[i].header_bytes[1] = tex_table[i].header_bytes[1];
            state->tex_entries[i].header_bytes[2] = tex_table[i].header_bytes[2];
            state->tex_entries[i].header_bytes[3] = tex_table[i].header_bytes[3];
        }

        for (i = 0; i < JFG_BUTTERFLY_WING_VTX_COUNT; i++) {
            s32 buf;

            for (buf = 0; buf < 2; buf++) {
                state->wing_verts[buf][i].x = wing_table[i].x;
                state->wing_verts[buf][i].y = wing_table[i].y;
                state->wing_verts[buf][i].z = wing_table[i].z;
                state->wing_verts[buf][i].r = 0xFFU;
                state->wing_verts[buf][i].g = 0xFFU;
                state->wing_verts[buf][i].b = 0xFFU;
                state->wing_verts[buf][i].a = 0xFFU;
            }
        }
        state->wing_buf_idx = 1U;
    }

    obj->scale = (f32)setup->scale_byte * gMod080_butterflyinit_data_3;
    if ((s32)setup->tex_idx < (s32)obj->def->part_count) {
        state->tex_ptr = obj->part_slots[setup->tex_idx];
    } else {
        state->tex_ptr = obj->part_slots[0];
    }

    tex_hdr = state->tex_ptr;
    if (tex_hdr != NULL) {
        mask_u = (tex_hdr->width_units - 1) << JFG_BUTTERFLY_TEX_COORD_SHIFT;
        mask_v = (tex_hdr->height_units - 1) << JFG_BUTTERFLY_TEX_COORD_SHIFT;
    }

    for (i = 0; i < JFG_BUTTERFLY_WING_ENTRY_COUNT; i++) {
        s32 pair;

        for (pair = 0; pair < 3; pair++) {
            state->tex_entries[i].uv_pairs[pair][0] = (s16)(tex_table[i].uv_pairs[pair][0] & mask_u);
            state->tex_entries[i].uv_pairs[pair][1] = (s16)(tex_table[i].uv_pairs[pair][1] & mask_v);
        }
    }

    state->alpha_primary = JFG_BUTTERFLY_ALPHA_INIT;
    state->alpha_secondary = JFG_BUTTERFLY_ALPHA_INIT;
    state->fade_scale = 1.0f;
}
