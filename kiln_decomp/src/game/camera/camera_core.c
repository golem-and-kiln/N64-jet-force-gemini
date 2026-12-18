/* Camera lens-flare lighting pool management, visibility checks, flare rendering, and camera blend lookup. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b00.h"

void camlightInit(void) {
    OpaquePtr pool_raw = &gEngineStateVar_156;
    JfgCamLightSlot *lights = pool_raw;
    s32 i;

    for (i = 0; i < JFG_CAMLIGHT_MAX_LIGHTS; i++) {
        lights[i].flags = 0U;
        lights[i].sprite = NULL;
    }
    gEngineDataVar_103 = 0;
}

s32 camlightFlush(void) {
    OpaquePtr pool_raw = &gEngineStateVar_156;
    JfgCamLightSlot *lights = pool_raw;
    s32 i;

    for (i = 0; i < JFG_CAMLIGHT_MAX_LIGHTS; i++) {
        OpaquePtr entry_raw = &lights[i];
        s32 *entry_words = entry_raw;
        camlightDelete(entry_words);
    }
    return 0;
}

s32 * camlightAdd(s32 owner_obj_addr, OpaquePtr desc_raw) {
    const JfgCamLightSpawnDesc *desc = desc_raw;
    OpaquePtr pool_raw = &gEngineStateVar_156;
    JfgCamLightSlot *lights = pool_raw;
    JfgCamLightSlot *slot = NULL;
    OpaquePtr owner_obj = camAddrAsOpaque(owner_obj_addr);
    OpaquePtr slot_raw;
    s32 *slot_words;
    s32 i;

    if (gEngineDataVar_102 >= JFG_CAMLIGHT_MAX_LIGHTS) {
        return NULL;
    }

    for (i = 0; i < JFG_CAMLIGHT_MAX_LIGHTS; i++) {
        if (lights[i].flags == 0U) {
            slot = &lights[i];
            break;
        }
    }
    if (slot == NULL) {
        return NULL;
    }

    gEngineDataVar_102 += 1;
    slot->rot_x = desc->rot_x;
    slot->rot_y = desc->rot_y;
    slot->rot_z = desc->rot_z;
    slot->flags = desc->flags;
    slot->visibility = (desc->init_visible == 0U) ? 0 : JFG_CAMLIGHT_MAX_VISIBILITY;

    slot->owner_obj = owner_obj;
    slot->size = (f32)desc->size_byte * gEngineDataVar_641;
    slot->offset = desc->offset;
    slot->has_offset = 0;
    slot->joint_idx = desc->joint_idx;
    if ((owner_obj != NULL)
        && ((slot->offset.x != 0.0f) || (slot->offset.y != 0.0f) || (slot->offset.z != 0.0f))) {
        slot->has_offset = 1;
    }
    slot->dirty_flags = JFG_CAMLIGHT_DIRTY_ALL;
    slot->zb_check_id = -1;

    slot_raw = slot;
    slot_words = slot_raw;
    camlightUpdate(slot_words);

    slot->r = desc->r;
    slot->g = desc->g;
    slot->b = desc->b;
    slot->a = desc->a;
    if (desc->sprite_id >= 0) {
        slot->sprite = texLoadSprite((s32)desc->sprite_id, 0);
    } else {
        slot->sprite = NULL;
    }

    slot->vis_dist = (f32)desc->vis_dist;
    slot->inv_vis_dist = 1.0f / slot->vis_dist;
    slot->flash_dist = (f32)desc->flash_dist;
    slot->inv_flash_dist = 1.0f / slot->flash_dist;

    if (gEngineDataVar_102 == 1) {
        gEngineDataVar_104 = camOpaqueAsWord(texLoadSprite(JFG_CAMLIGHT_DEFAULT_SPRITE_ID, 0));
    }
    return slot_words;
}

void camlightDelete(s32 *light_words) {
    OpaquePtr light_raw = light_words;
    JfgCamLightSlot *light = light_raw;

    if (light == NULL) {
        return;
    }
    if (light->flags == 0U) {
        return;
    }

    light->flags = 0U;
    if (light->sprite != NULL) {
        texFreeSprite(light->sprite);
        light->sprite = NULL;
    }

    gEngineDataVar_102 -= 1;
    if ((gEngineDataVar_102 == 0) && (gEngineDataVar_104 != 0)) {
        texFreeSprite(camAddrAsOpaque(gEngineDataVar_104));
        gEngineDataVar_104 = 0;
    }
}

void camlightUpdateAll(void) {
    OpaquePtr pool_raw = &gEngineStateVar_156;
    JfgCamLightSlot *lights = pool_raw;
    s32 i;

    if (gEngineDataVar_102 <= 0) {
        return;
    }

    for (i = 0; i < JFG_CAMLIGHT_MAX_LIGHTS; i++) {
        if (lights[i].flags != 0U) {
            OpaquePtr entry_raw = &lights[i];
            s32 *entry_words = entry_raw;
            camlightUpdate(entry_words);
        }
    }
}

void camlightUpdate(s32 *light_words) {
    OpaquePtr light_raw = light_words;
    JfgCamLightSlot *light = light_raw;
    JfgCamOwnerObj *owner;

    if (light == NULL) {
        return;
    }

    owner = light->owner_obj;
    if (((light->dirty_flags & JFG_CAMLIGHT_DIRTY_POS) != 0U) || (owner != NULL)) {
        if (owner == NULL) {
            light->pos = light->offset;
        } else if (light->joint_idx >= 0) {
            JfgLimbSlotData *slot = owner->model_slots[owner->model_slot_idx];
            if (slot != NULL) {
                JfgLimbModelDef *model_def = slot->def;
                if ((model_def != NULL) && ((s32)light->joint_idx < (s32)model_def->num_joints)) {
                    light->pos = slot->joint_positions[light->joint_idx];
                }
            }
        } else if (light->has_offset != 0) {
            /* TODO: binary passes (1, &owner->rot_x, &light->offset, &light->pos); game_api.h types pointListRPY(s32, s16 *). */
            pointListRPY(1, &owner->rot_x);
            light->pos.x += owner->pos.x;
            light->pos.y += owner->pos.y;
            light->pos.z += owner->pos.z;
        } else {
            light->pos = owner->pos;
        }
    }

    if (((light->dirty_flags & JFG_CAMLIGHT_DIRTY_DIR) != 0U) || (owner != NULL)) {
        light->dir.z = -1.0f;
        mathOneFloatPY(&light->rot_x, &light->dir);
        if (owner != NULL) {
            /* TODO: binary passes (1, &owner->rot_x, &light->dir, &light->dir); game_api.h types pointListRPY(s32, s16 *). */
            pointListRPY(1, &owner->rot_x);
        }
        light->dir.x = -light->dir.x;
        light->dir.y = -light->dir.y;
        light->dir.z = -light->dir.z;
    }

    light->dirty_flags = 0U;
}

void camlightVisibilityCheck(void) {
    OpaquePtr pool_raw = &gEngineStateVar_156;
    JfgCamLightSlot *lights = pool_raw;
    OpaquePtr cam_raw;
    const JfgCamStateSlice *cam;
    s32 idx;
    s32 ray_budget;
    s32 next_start_idx = 0;

    if (gEngineDataVar_102 <= 0) {
        return;
    }

    cam_raw = camGetPtr();
    cam = cam_raw;
    idx = gEngineDataVar_103;
    ray_budget = JFG_CAMLIGHT_RAY_BUDGET;

    do {
        JfgCamLightSlot *light = &lights[idx];
        u8 flags = light->flags;

        idx += 1;
        if (idx >= JFG_CAMLIGHT_MAX_LIGHTS) {
            idx = 0;
        }

        if ((flags & JFG_CAMLIGHT_FLAG_SKY) != 0U) {
            Vec3f proj_pos;
            f32 screen_x = 0.0f;
            f32 screen_y = 0.0f;

            if (mainGetZBCheck((s32)light->zb_check_id) == 0) {
                light->visibility = (s8)(light->visibility + JFG_CAMLIGHT_SKY_VIS_STEP);
                if (light->visibility > JFG_CAMLIGHT_MAX_VISIBILITY) {
                    light->visibility = JFG_CAMLIGHT_MAX_VISIBILITY;
                }
            } else {
                light->visibility = (s8)(light->visibility - JFG_CAMLIGHT_SKY_VIS_STEP);
                if (light->visibility < 0) {
                    light->visibility = 0;
                }
            }

            proj_pos.z = JFG_CAMLIGHT_SKY_PROJ_DIST;
            mathOneFloatPY(&light->rot_x, &proj_pos);
            proj_pos.x += cam->pos.x;
            proj_pos.y += cam->pos.y;
            proj_pos.z += cam->pos.z;

            if (camProjectPoint(proj_pos.x, proj_pos.y, proj_pos.z, &screen_x, &screen_y, 1U) != 0) {
                light->zb_check_id = (s8)mainAddZBCheck((s32)screen_x, (s32)screen_y, JFG_CAMLIGHT_ZB_SIZE);
            } else {
                light->zb_check_id = -1;
            }
        } else if (flags != 0U) {
            f32 dx = light->pos.x - cam->pos.x;
            f32 dy = light->pos.y - cam->pos.y;
            f32 dz = light->pos.z - cam->pos.z;
            f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

            if (dist_sq < (light->vis_dist * light->vis_dist)) {
                if ((flags & JFG_CAMLIGHT_FLAG_RAYCAST) != 0U) {
                    if (ray_budget != 0) {
                        camLightRaycastVis(cam_raw, light);
                        ray_budget -= 1;
                        if (ray_budget == 0) {
                            next_start_idx = idx;
                        }
                    }
                } else {
                    light->visibility = JFG_CAMLIGHT_MAX_VISIBILITY;
                }
            } else {
                light->visibility = 0;
            }
        }
    } while (idx != gEngineDataVar_103);

    if (ray_budget == 0) {
        gEngineDataVar_103 = next_start_idx;
    }
}

void camlightDraw(BytePtr *dl_ptr, s32 *mtx_ptr, s32 *vtx_ptr) {
    OpaquePtr pool_raw = &gEngineStateVar_156;
    JfgCamLightSlot *lights = pool_raw;
    OpaquePtr cam_raw;
    const JfgCamStateSlice *cam;
    OpaquePtr inv_proj_raw;
    const JfgMtx44Cols *inv_proj;
    Vec3f cam_fwd;
    JfgCamLightFlashColor flashes[JFG_CAMLIGHT_MAX_LIGHTS];
    s32 flash_count = 0;
    f32 dist = 0.0f;
    BytePtr dl_cursor;
    s32 mtx_cursor;
    BytePtr vtx_cursor;
    s32 i;

    if (gEngineDataVar_102 <= 0) {
        return;
    }

    dl_cursor = *dl_ptr;
    mtx_cursor = *mtx_ptr;
    vtx_cursor = camWordAsBytes(*vtx_ptr);
    camSyncGlobalDrawCursors(dl_cursor, mtx_cursor, vtx_cursor);

    cam_raw = camGetPtr();
    cam = cam_raw;
    inv_proj_raw = camGetInvProjMtx();
    inv_proj = inv_proj_raw;
    cam_fwd.x = -inv_proj->col2.x;
    cam_fwd.y = -inv_proj->col2.y;
    cam_fwd.z = -inv_proj->col2.z;

    for (i = 0; i < JFG_CAMLIGHT_MAX_LIGHTS; i++) {
        JfgCamLightSlot *light = &lights[i];
        u8 flags = light->flags;
        Vec3f light_pos;
        Vec3f to_light;
        f32 dir_atten;
        f32 dot_cam;
        f32 intensity;

        if ((flags == 0U) || (light->visibility <= 0) || (light->a == 0U)) {
            continue;
        }

        if ((flags & JFG_CAMLIGHT_FLAG_SKY) != 0U) {
            Vec3f sky_dir;

            sky_dir.z = -1.0f;
            mathOneFloatPY(&light->rot_x, &sky_dir);
            to_light.x = -sky_dir.x;
            to_light.y = -sky_dir.y;
            to_light.z = -sky_dir.z;

            light_pos.x = (sky_dir.x * -JFG_CAMLIGHT_SKY_PROJ_DIST) + cam->pos.x;
            light_pos.y = (sky_dir.y * -JFG_CAMLIGHT_SKY_PROJ_DIST) + cam->pos.y;
            light_pos.z = (sky_dir.z * -JFG_CAMLIGHT_SKY_PROJ_DIST) + cam->pos.z;
            dir_atten = 1.0f;
        } else {
            f32 dx = light->pos.x - cam->pos.x;
            f32 dy = light->pos.y - cam->pos.y;
            f32 dz = light->pos.z - cam->pos.z;
            f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);
            f32 inv_dist = 1.0f;

            light_pos = light->pos;
            dist = dist_sq;
            if (dist_sq > 0.0f) {
                dist = sqrtf(dist_sq);
                inv_dist = 1.0f / dist;
            }
            to_light.x = dx * inv_dist;
            to_light.y = dy * inv_dist;
            to_light.z = dz * inv_dist;

            dir_atten = 1.0f;
            if ((flags & JFG_CAMLIGHT_FLAG_ORIENTED) != 0U) {
                dir_atten = (light->dir.x * to_light.x)
                          + (light->dir.y * to_light.y)
                          + (light->dir.z * to_light.z);
            }
        }

        dot_cam = (cam_fwd.x * to_light.x) + (cam_fwd.y * to_light.y) + (cam_fwd.z * to_light.z);
        intensity = dir_atten * dot_cam;
        if (gEngineDataVar_642 < intensity) {
            f32 vis_scale = (f32)light->visibility * JFG_CAMLIGHT_VIS_SCALE_INV;
            f32 intensity_att = intensity * ((intensity - gEngineDataVar_643) * gEngineDataVar_644);
            f32 fade;
            OpaquePtr flare_table = NULL;

            if (dist < light->flash_dist) {
                f32 norm_dist = light->inv_flash_dist * dist;
                f32 flash_atten = (norm_dist < 0.5f)
                                ? intensity_att
                                : (2.0f * ((1.0f - norm_dist) * intensity_att));

                flashes[flash_count].r = light->r;
                flashes[flash_count].g = light->g;
                flashes[flash_count].b = light->b;
                flashes[flash_count].a = (u8)(s32)((f32)light->a * flash_atten);
                flash_count += 1;
            }

            if ((light->flags & JFG_CAMLIGHT_FLAG_SKY) == 0U) {
                f32 norm_vis = dist * light->inv_vis_dist;
                fade = (norm_vis > 0.5f) ? (2.0f * (1.0f - norm_vis)) : 1.0f;
            } else {
                fade = 1.0f;
            }

            if (light->sprite != NULL) {
                JfgCamLightSpriteObj sprite_obj = {0};
                u8 sprite_alpha = (u8)(s32)(255.0f * intensity_att * fade);

                sprite_obj.scale = light->size * intensity_att * vis_scale;
                sprite_obj.pos = light_pos;
                sprSetIA2ColOverride(0xFFU, 0xFFU, 0xFFU, light->r, light->g, light->b);
                camDoSprite(
                    &dl_cursor,
                    &mtx_cursor,
                    &vtx_cursor,
                    &sprite_obj,
                    camOpaqueAsWord(light->sprite),
                    JFG_CAMLIGHT_SPRITE_DRAW_MODE,
                    sprite_alpha
                );
                sprClearIA2ColOverride();
            }

            if ((light->flags & JFG_CAMLIGHT_FLAG_FLARE_B) != 0U) {
                flare_table = &gEngineDataVar_101;
            } else if ((light->flags & JFG_CAMLIGHT_FLAG_FLARE_A) != 0U) {
                flare_table = &gEngineDataVar_100;
            }

            if ((gEngineDataVar_645 < intensity_att) && (flare_table != NULL)) {
                f32 flare_scale_base = (intensity_att - gEngineDataVar_646) * gEngineDataVar_647;
                f32 flare_alpha = flare_scale_base * flare_scale_base * vis_scale * fade;
                f32 intensity_sq = intensity_att * intensity_att;
                f32 twice_dot = dot_cam * 2.0f;
                f32 refl_x = (twice_dot * cam_fwd.x) - to_light.x;
                f32 refl_y = (twice_dot * cam_fwd.y) - to_light.y;
                f32 refl_z = (twice_dot * cam_fwd.z) - to_light.z;
                f32 twice_refl;

                camSyncGlobalDrawCursors(dl_cursor, mtx_cursor, vtx_cursor);
                player_helper_22(
                    flare_table,
                    light_pos.x,
                    light_pos.y,
                    light_pos.z,
                    refl_x,
                    refl_y,
                    refl_z,
                    intensity_sq,
                    flare_alpha
                );

                twice_refl = ((refl_x * to_light.x) + (refl_y * to_light.y) + (refl_z * to_light.z)) * 2.0f;
                player_helper_22(
                    flare_table,
                    light_pos.x,
                    light_pos.y,
                    light_pos.z,
                    (twice_refl * to_light.x) - refl_x,
                    (twice_refl * to_light.y) - refl_y,
                    (twice_refl * to_light.z) - refl_z,
                    intensity_sq,
                    flare_alpha
                );
                dl_cursor = camU32AsBytes(gEngineStateVar_153);
                mtx_cursor = gEngineStateVar_154;
                vtx_cursor = camWordAsBytes(gEngineStateVar_155);
            }
        }
    }

    if (flash_count > 0) {
        s32 screen_w = 0;
        s32 screen_h = 0;
        u8 flash_r = 0U;
        u8 flash_g = 0U;
        u8 flash_b = 0U;
        u8 flash_a = 0U;
        u32 prim_rgba;
        u32 rect_cmd0;

        viGetCurrentSize(&screen_w, &screen_h);
        player_helper_21(flash_count, flashes, &flash_r, &flash_g, &flash_b, &flash_a);

        prim_rgba = ((u32)flash_r << 24) | ((u32)flash_g << 16) | ((u32)flash_b << 8) | (u32)flash_a;
        rect_cmd0 = JFG_CAM_DL_OP_FILLRECT
                  | (((u32)screen_w & 0x3FFU) << 14)
                  | (((u32)screen_h & 0x3FFU) << 2);

        camEmitGfxCmd(&dl_cursor, JFG_CAM_DL_OP_DL, camDataWordAddr(&gEngineDataVar_99));
        camEmitGfxCmd(&dl_cursor, JFG_CAM_DL_OP_SETPRIMCOLOR, prim_rgba);
        camEmitGfxCmd(&dl_cursor, rect_cmd0, 0U);
        camEmitGfxCmd(&dl_cursor, JFG_CAM_DL_OP_RDPPIPESYNC, 0U);
    }

    texDPInit(&dl_cursor);
    camSyncGlobalDrawCursors(dl_cursor, mtx_cursor, vtx_cursor);
    *dl_ptr = dl_cursor;
    *mtx_ptr = mtx_cursor;
    *vtx_ptr = camBytesAsWord(vtx_cursor);
}

f32 cameraGetBlend(s32 slot_idx) {
    OpaquePtr table_raw = &gEngineStateVar_175;
    const JfgCamBlendSlot *slots = table_raw;
    return slots[slot_idx].blend;
}
