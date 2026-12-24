/* Jet Force Gemini breakable glass, grub enemy, health pickup, and invincibility pickup handlers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b08.h"

void glassControl(OpaquePtr glass_obj_raw, s32 dt) {
    Wave8ModsObjectsJfgGlassObj *glass_obj = glass_obj_raw;
    Wave8ModsObjectsJfgGlassState *state;
    JfgPickupAttackerObj *attacker;
    JfgGlassCamRot *cam;
    s32 hp;

    runlinkSetDestructTimer(gMod101_glassdraw_data_2, 2, 2);
    if ((glass_obj->flags_06 & JFG_GLASS_FLAG_DONE) != 0) {
        return;
    }

    state = glass_obj->state;
    attacker = glass_obj->attacker;
    cam = camGetPtr();
    hp = glass_obj->hp;
    glass_obj->buf_idx = 1 - glass_obj->buf_idx;

    if (hp <= 0) {
        hp -= dt;
        glass_obj->hp = hp;
        if (-hp >= JFG_GLASS_SHARD_DONE_TICKS) {
            JfgGlassSubData *sub_data = glass_obj->sub_data;

            if ((sub_data != NULL) && ((sub_data->flags_03 & JFG_GLASS_FLAG_SHATTER_KEEP) != 0U)) {
                glass_obj->flags_06 = (s16)(glass_obj->flags_06 | JFG_GLASS_FLAG_DONE);
            } else {
                objFreeObject(glass_obj);
            }
        } else {
            glassdraw_step_2(glass_obj, state, dt);
        }
        return;
    }

    {
        JfgGlassTexHeader *tex = state->texture;
        Wave8ModsObjectsJfgGlassTri *tris = state->pane_tris[glass_obj->buf_idx];
        s16 ref_rot_x = (s16)(-glass_obj->rot_x);
        s16 ref_rot_y = (s16)(-glass_obj->rot_y);
        u8 tex_w = tex->width_units;
        u8 tex_h = tex->height_units;
        s32 half_s = (s32)tex_w << 4;
        s32 half_t = (s32)tex_h << 4;
        s32 center_s;
        s32 center_t;
        s16 s_hi;
        s16 s_lo;
        s16 t_lo;
        s16 t_hi;

        if (multiPlayerGame == 0U) {
            ref_rot_x = (s16)(ref_rot_x + cam->rot_x);
            ref_rot_y = (s16)(ref_rot_y - cam->rot_y);
        }

        center_s = half_s + (((s32)tex_w * (s32)ref_rot_x) >> 11);
        s_hi = (s16)(center_s + half_s);
        s_lo = (s16)(center_s - half_s);
        tris[0].s0 = s_hi;
        tris[0].s1 = s_hi;
        tris[0].s2 = s_lo;
        tris[1].s0 = s_hi;
        tris[1].s1 = s_lo;
        tris[1].s2 = s_lo;

        center_t = half_t + (((s32)tex_h * (s32)ref_rot_y) >> 11);
        t_lo = (s16)(center_t - half_t);
        t_hi = (s16)(center_t + half_t);
        tris[0].t0 = t_lo;
        tris[0].t1 = t_hi;
        tris[0].t2 = t_hi;
        tris[1].t0 = t_lo;
        tris[1].t1 = t_hi;
        tris[1].t2 = t_lo;
    }

    if (attacker->hit_flag != 0U) {
        glass_obj->hp -= (s32)attacker->damage;
        if (glass_obj->hp <= 0) {
            JfgPickupHitbox *hitbox = glass_obj->hitbox;

            glass_obj->hp = 0;
            hitbox->flags_0A &= (u16)~JFG_GLASS_HIT_FLAG_ACTIVE;
            glassdraw_step_1(glass_obj, state);
            jfgW8PlaySfxXYZ(JFG_GLASS_SFX_SHATTER, glass_obj->pos, 4U, NULL);
            if (state->shards == NULL) {
                objFreeObject(glass_obj);
            }
        }
    }
}

void glassDraw(BytePtr *dl_cursor, s32 *mtx_cursor, OpaquePtr glass_obj_raw) {
    Wave8ModsObjectsJfgGlassObj *glass_obj = glass_obj_raw;
    Wave8ModsObjectsJfgGlassState *state;

    runlinkSetDestructTimer(gMod101_glassdraw_data_2, 2, 2);
    state = glass_obj->state;
    camPushModelMtx(dl_cursor, mtx_cursor, jfgW8ObjWordAddr(glass_obj), 1.0f, 0.0f);
    texDPTextureX(dl_cursor, state->texture, 0x0F, 0);

    jfgW8EmitGbiCmd(dl_cursor, JFG_GLASS_GBI_SETPRIMCOLOR, JFG_GLASS_COLOR_WHITE);
    jfgW8EmitGbiCmd(dl_cursor, JFG_GLASS_GBI_SETENVCOLOR, JFG_GLASS_COLOR_WHITE);

    if (glass_obj->hp > 0) {
        u32 vtx_addr = jfgW8GlassKseg0Addr(state->pane_verts);
        u32 vtx_cmd_hi = ((((vtx_addr & 6U) | 0x20U) & 0xFFU) << 16)
                       | JFG_GLASS_GBI_VTX_OP
                       | JFG_GLASS_GBI_PANE_VTX_CMD_TAIL;
        u32 tri_addr = jfgW8GlassKseg0Addr(state->pane_tris[glass_obj->buf_idx]);

        jfgW8EmitGbiCmd(dl_cursor, vtx_cmd_hi, vtx_addr);
        jfgW8EmitGbiCmd(dl_cursor, JFG_GLASS_GBI_PANE_TRI_CMD, tri_addr);
    } else {
        Wave8ModsObjectsJfgGlassTri *tri_cursor = state->shard_tris;
        Wave8ModsObjectsJfgGlassVtx *vtx_cursor = state->shard_verts[glass_obj->buf_idx];
        s32 remaining_verts = JFG_GLASS_SHARD_TOTAL_VERTS;

        while (remaining_verts != 0) {
            u32 vtx_addr = jfgW8GlassKseg0Addr(vtx_cursor);
            s32 batch_verts;
            s32 batch_tris;
            u32 vtx_cmd_hi;
            u32 tri_bytes;
            u32 tri_cmd_hi;

            if (remaining_verts >= (JFG_GLASS_SHARD_MAX_BATCH_VERTS + 1)) {
                batch_verts = JFG_GLASS_SHARD_MAX_BATCH_VERTS;
                batch_tris = JFG_GLASS_SHARD_MAX_BATCH_TRIS;
                remaining_verts -= JFG_GLASS_SHARD_MAX_BATCH_VERTS;
            } else {
                batch_tris = remaining_verts / 3;
                batch_verts = remaining_verts;
                remaining_verts = 0;
            }

            vtx_cmd_hi = (((((u32)batch_verts * 8U) | (vtx_addr & 6U)) & 0xFFU) << 16)
                       | JFG_GLASS_GBI_VTX_OP
                       | (((u32)(batch_verts * 10) + 8U) & 0xFFFFU);
            jfgW8EmitGbiCmd(dl_cursor, vtx_cmd_hi, vtx_addr);

            tri_bytes = (u32)(batch_tris * 0x10);
            tri_cmd_hi = (((((u32)(batch_tris - 1) * 0x10U) | 1U) & 0xFFU) << 16)
                       | JFG_GLASS_GBI_TRI_OP
                       | (tri_bytes & 0xFFFFU);
            jfgW8EmitGbiCmd(dl_cursor, tri_cmd_hi, jfgW8GlassKseg0Addr(tri_cursor));

            vtx_cursor += batch_verts;
            tri_cursor += batch_tris;
        }
    }

    camRestoreModelMtx(dl_cursor);
}

void grubInit(OpaquePtr grub_obj_raw, OpaquePtr setup_raw) {
    JfgGrubObj *grub_obj = grub_obj_raw;
    JfgGrubSetup *setup = setup_raw;
    f32 hit_radius;

    grub_obj->scale = (f32)setup->scale_byte * gMod103_grubinit_data_2;
    hit_radius = grub_obj->scale * JFG_GRUB_HIT_RADIUS_SCALE;

    hitInitObjectHit(
        jfgW8ObjAsF32(grub_obj),
        (s16)((s32)setup->hit_hp << 8),
        1,
        1,
        0,
        0,
        0,
        hit_radius,
        hit_radius,
        -1.0f,
        1.0f,
        JFG_GRUB_HIT_FLAGS
    );

    grub_obj->grub.speed = (f32)setup->speed_byte * gMod103_grubinit_data_3;
    grub_obj->grub.hit_flash_timer = 0;
    grub_obj->grub.prev_hp = grub_obj->hitbox->hp;
    grub_obj->grub.bonus_item_id = setup->bonus_item_id;
}

void grubControl(OpaquePtr grub_obj_raw, s32 dt) {
    JfgGrubObj *grub_obj = grub_obj_raw;
    JfgGrubData *grub = &grub_obj->grub;
    s16 hp;

    runlinkSetDestructTimer(gMod103_grubinit_data_1, 2, 2);
    hp = grub_obj->hitbox->hp;

    if (hp > 0) {
        if (hp < grub->prev_hp) {
            grub->hit_flash_timer = JFG_GRUB_FLASH_TICKS;
            hp = grub_obj->hitbox->hp;
        }
        grub->prev_hp = hp;
        if (grub->hit_flash_timer > 0) {
            objAnimDframe(grub_obj, JFG_GRUB_ANIM_SPEED_HIT, (f32)dt);
            grub->hit_flash_timer = (s8)(grub->hit_flash_timer - dt);
        } else {
            objAnimDframe(grub_obj, JFG_GRUB_ANIM_SPEED_IDLE, (f32)dt);
        }
        return;
    }

    objCreateBonusItem(grub_obj->pos.x, grub_obj->pos.y, grub_obj->pos.z, (s32)grub->bonus_item_id);
    grub_obj->runtime_flags = 1;
    partUpdateTriggers(grub_obj, 2);
    objFreeObject(grub_obj);
}

void healthPickupInit(OpaquePtr pickup_obj_raw, OpaquePtr setup_raw, s32 skip_ground_snap) {
    JfgHealthPickupObj *pickup_obj = pickup_obj_raw;
    JfgHealthPickupSetup *setup = setup_raw;
    JfgHealthPickupState *state = pickup_obj->state;
    s8 pickup_kind;

    if ((skip_ground_snap == 0) && (setup->flags_03 != 1U)) {
        JfgPickupModelBounds *bounds = pickup_obj->def_ptr->bounds_50;
        f32 y_offset = bounds->y_offset;
        f32 ray_radius = bounds->radius;
        Vec3f ray_start;
        Vec3f ray_end;
        s32 hit_info = 0;

        ray_start.x = pickup_obj->pos.x;
        ray_start.y = pickup_obj->pos.y + y_offset + ray_radius;
        ray_start.z = pickup_obj->pos.z;
        ray_end.x = pickup_obj->pos.x;
        ray_end.y = (pickup_obj->pos.y + y_offset) - ray_radius;
        ray_end.z = pickup_obj->pos.z;

        trackMakePolylist(
            1.0f,
            &ray_start,
            &ray_end,
            &ray_radius,
            JFG_HEALTH_PICKUP_RAY_FLAGS,
            0,
            NULL,
            0,
            0,
            0,
            0,
            0,
            0
        );
        if (trackGetIntersect(0, &ray_start, &ray_end, ray_radius, 1U, &hit_info) != 0) {
            pickup_obj->pos.x = ray_end.x;
            pickup_obj->pos.y = ray_end.y - y_offset;
            pickup_obj->pos.z = ray_end.z;
        }
    }

    state->spawn_pos = pickup_obj->pos;
    state->track_block = (u8)pickup_obj->track_block;
    state->respawn_timer = 0;
    state->despawn_timer = 0;
    state->respawn_sec = setup->respawn_sec;
    state->pickup_obj_type = setup->type_id;
    state->flag_offset = setup->flag_offset;

    if (setup->flags_03 == 1U) {
        state->despawn_timer = JFG_HEALTH_PICKUP_DESPAWN_TICKS;
    }

    pickup_kind = setup->pickup_kind;
    pickup_obj->fade_alpha = 0xFF;
    pickup_obj->pickup_kind = (s32)pickup_kind;
    pickup_obj->scale = pickup_obj->def_ptr->base_scale;
    if (pickup_kind == 1) {
        pickup_obj->scale *= gMod104_healthpickupinit_data_2;
    }
    if (pickup_kind == 2) {
        pickup_obj->scale *= gMod104_healthpickupinit_data_3;
    }
}

void healthPickupControl(OpaquePtr pickup_obj_raw, s32 dt) {
    JfgHealthPickupObj *pickup_obj = pickup_obj_raw;
    JfgHealthPickupState *state = pickup_obj->state;
    JfgPickupPlayerObj *hit_players[8];
    s32 hit_count;
    s32 in_collect_range = 0;
    JfgPickupPlayerObj *player = NULL;
    JfgPickupHitbox *player_hitbox;
    JfgPickupPlayerState *player_state;
    JfgPickupCharData *char_data;
    s16 cap_hp;

    runlinkSetDestructTimer(gMod104_healthpickupinit_data_1, 2, 2);

    if (state->despawn_timer != 0) {
        state->despawn_timer = (s16)(state->despawn_timer - dt);
        if (state->despawn_timer <= 0) {
            objFreeObject(pickup_obj);
            return;
        }
        if (state->despawn_timer < JFG_HEALTH_PICKUP_FADE_THRESHOLD) {
            pickup_obj->fade_alpha = (s32)state->despawn_timer * 2;
        }
    }

    if (pickup_obj->fade_alpha == 0) {
        pickup_obj->pos = state->spawn_pos;
        pickup_obj->track_block = (s16)state->track_block;
        if (pickup_obj->flags_7C != NULL) {
            *pickup_obj->flags_7C |= JFG_FISH_FOOD_FLAG_SUNK;
        }
    }

    if (state->pickup_obj_type == JFG_HEALTH_PICKUP_GEMINI_TYPE) {
        if (mainGetGameFlag((s32)state->flag_offset + JFG_HEALTH_PICKUP_GEMINI_FLAG_BASE) != 0) {
            objFreeObject(pickup_obj);
            return;
        }
        objAnimDframe(pickup_obj, JFG_HEALTH_PICKUP_ANIM_SPEED, (f32)dt);
    } else {
        s32 frame_limit = JFG_HEALTH_PICKUP_SPRITE_FRAMES;

        texAnimateSprite(
            pickup_obj->tex_entries[pickup_obj->tex_slot],
            &frame_limit,
            JFG_HEALTH_PICKUP_SPRITE_RATE,
            &pickup_obj->tex_anim_time,
            dt
        );
    }

    hit_count = hitPlayer(
        pickup_obj->pos.x,
        pickup_obj->pos.y,
        pickup_obj->pos.z,
        JFG_HEALTH_PICKUP_DETECT_RADIUS,
        0,
        jfgW8PlayerHitListWord(hit_players)
    );
    if (hit_count != 0) {
        f32 dx;
        f32 dy;
        f32 dz;

        player = hit_players[0];
        dx = pickup_obj->pos.x - player->pos.x;
        dy = pickup_obj->pos.y - player->pos.y;
        dz = pickup_obj->pos.z - player->pos.z;
        if (((dx * dx) + (dy * dy) + (dz * dz)) < JFG_HEALTH_PICKUP_COLLECT_DIST_SQ) {
            in_collect_range = 1;
        }
    }

    if (pickup_obj->fade_alpha == 0) {
        state->respawn_timer = (s16)(state->respawn_timer - dt);
        if (state->respawn_timer <= 0) {
            state->respawn_timer = 0;
            if (in_collect_range == 0) {
                pickup_obj->fade_alpha = dt;
            }
        }
        return;
    }

    pickup_obj->fade_alpha += dt * 4;
    if (pickup_obj->fade_alpha >= 0x100) {
        pickup_obj->fade_alpha = 0xFF;
    }

    if (hit_count == 0) {
        return;
    }

    if (mathRnd(0, 0x3E8) >= 0x321) {
        pickup_obj->runtime_flags |= 1;
    } else {
        pickup_obj->runtime_flags &= ~1;
    }
    partUpdateTriggers(pickup_obj, dt);

    if (in_collect_range == 0) {
        return;
    }

    player_hitbox = player->hitbox;
    player_state = player->state;
    if (player_hitbox->hp < JFG_HEALTH_PICKUP_MIN_HP) {
        return;
    }

    char_data = mainGetGameCharacter((s32)player_state->char_id, (s32)player_state->char_mode);
    if (state->pickup_obj_type == JFG_HEALTH_PICKUP_GEMINI_TYPE) {
        if (char_data->capacity_tier >= JFG_HEALTH_PICKUP_MAX_CAPACITY) {
            instQueueMsg(player->state, JFG_HEALTH_PICKUP_MSG_GEMINI_FULL);
            return;
        }
        char_data->capacity_tier = (s16)(char_data->capacity_tier + 1);
        cap_hp = (s16)(((char_data->capacity_tier * 5) + 4) << 8);
        player_hitbox->hp = cap_hp;
        instQueueMsg(player->state, JFG_HEALTH_PICKUP_MSG_GEMINI);
        amSndPlay(JFG_HEALTH_PICKUP_SFX_GEMINI, NULL);
        mainSetGameFlag((s32)state->flag_offset + JFG_HEALTH_PICKUP_GEMINI_FLAG_BASE, 1);
    } else {
        s32 max_units = (char_data->capacity_tier * 5) + 4;

        cap_hp = (s16)(max_units << 8);
        if (pickup_obj->pickup_kind == 1) {
            player_hitbox->hp = (s16)(player_hitbox->hp + 0x500);
            amSndPlay(JFG_HEALTH_PICKUP_SFX_MEDIUM, NULL);
        } else if (pickup_obj->pickup_kind == 2) {
            player_hitbox->hp = cap_hp;
            amSndPlay(JFG_HEALTH_PICKUP_SFX_FULL, NULL);
        } else {
            player_hitbox->hp = (s16)(player_hitbox->hp + 0x100);
            amSndPlay(JFG_HEALTH_PICKUP_SFX_SMALL, NULL);
        }
        instQueueMsg(player->state, (s16)(pickup_obj->pickup_kind + JFG_HEALTH_PICKUP_MSG_BASE));
    }

    if (cap_hp < player_hitbox->hp) {
        player_hitbox->hp = cap_hp;
    }

    if (state->respawn_sec != 0U) {
        state->respawn_timer = (s16)(state->respawn_sec * 0x3C);
        pickup_obj->fade_alpha = 0;
    } else {
        objFreeObject(pickup_obj);
    }
}

void invincibilityInit(OpaquePtr inv_obj_raw, OpaquePtr setup_raw) {
    JfgInvincibilityObj *inv_obj = inv_obj_raw;
    JfgInvincibilitySetup *setup = setup_raw;

    inv_obj->duration_ticks = (s16)(setup->duration_sec * 0x3C);
    inv_obj->respawn_timer = 0;
    inv_obj->active_alpha = 0xFF;
    inv_obj->respawn_ticks = (s16)(setup->respawn_sec * 0x3C);
}

void invincibilityControl(OpaquePtr inv_obj_raw, s16 dt) {
    JfgInvincibilityObj *inv_obj = inv_obj_raw;
    JfgPickupPlayerObj *hit_players[8];
    s32 hit_count;
    s32 i;

    hit_count = hitPlayer(
        inv_obj->pos.x,
        inv_obj->pos.y,
        inv_obj->pos.z,
        JFG_INVINC_DETECT_RADIUS,
        0,
        jfgW8PlayerHitListWord(hit_players)
    );

    if (inv_obj->active_alpha == 0) {
        inv_obj->respawn_timer = (s16)(inv_obj->respawn_timer - dt);
        if (inv_obj->respawn_timer <= 0) {
            inv_obj->respawn_timer = 0;
            if (hit_count == 0) {
                inv_obj->active_alpha = dt;
            }
        }
        return;
    }

    inv_obj->rot_x = (s16)(inv_obj->rot_x + (dt << 8));
    inv_obj->active_alpha = (s16)(inv_obj->active_alpha + (dt * 4));
    if (inv_obj->active_alpha >= 0x100) {
        inv_obj->active_alpha = 0xFF;
    }

    if (hit_count <= 0) {
        return;
    }

    for (i = 0; i < hit_count; i++) {
        JfgPickupPlayerObj *player = hit_players[i];
        JfgPickupPlayerState *player_state = player->state;

        if (player_state->invinc_timer == 0) {
            JfgInvincShieldObj *shield_obj;

            if (player_state->shield_obj == NULL) {
                JfgInvincShieldSetup *shield_setup = jfgW8InvincShieldSetup();

                shield_setup->owner_player = player;
                shield_setup->pos_x = (s16)(s32)player->pos.x;
                shield_setup->pos_y = (s16)(s32)player->pos.y;
                shield_setup->pos_z = (s16)(s32)player->pos.z;
                shield_obj = jfgW8SetupInvincShield(shield_setup);
                player_state->shield_obj = shield_obj;
                if (shield_obj != NULL) {
                    shield_obj->sub_data = NULL;
                }
            }

            shield_obj = player_state->shield_obj;
            if (shield_obj != NULL) {
                shield_obj->state->timer = inv_obj->duration_ticks;
            }

            player_state->invinc_timer = inv_obj->duration_ticks;
            inv_obj->respawn_timer = inv_obj->respawn_ticks;
            if (inv_obj->respawn_timer != 0) {
                inv_obj->active_alpha = 0;
            } else {
                objFreeObject(inv_obj);
            }
            instQueueMsg(player->state, JFG_INVINC_MSG_COLLECTED);
        }
    }
}
