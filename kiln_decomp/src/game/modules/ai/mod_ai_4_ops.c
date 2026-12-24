/* Squaddie closest-player query, preprocessing, region lookups, and lighting/animation updates. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b16.h"

OpaquePtr squadstidyeventlist_step_56(f32 x, f32 y, f32 z) {
    f32 best_dist_sq = gMod003_squadstidyeventlist_data_22;
    JfgAiActor *closest_player = NULL;
    s32 player_count = 0;
    JfgAiActor **players = jfgB16GetPlayerList(&player_count);

    while (player_count-- != 0) {
        JfgAiActor *player = *players++;
        Wave7ModsAiJfgAiPlayerState *player_state = player->state;
        f32 dist_sq = GetRangeSquared(player->pos.x, player->pos.y, player->pos.z, x, y, z);

        if (dist_sq < best_dist_sq) {
            best_dist_sq = dist_sq;
            closest_player = player;
        }

        if (player_state->has_partner != 0U) {
            JfgAiActor *partner = player_state->partner_obj;

            dist_sq = GetRangeSquared(partner->pos.x, partner->pos.y, partner->pos.z, x, y, z);
            if (dist_sq < best_dist_sq) {
                best_dist_sq = dist_sq;
                closest_player = partner;
            }
        }
    }

    return closest_player;
}

s32 squadsGetClosestPlayer(void) {
    return jfgB16OpaqueToWord(gMod003_squadstidyeventlist_bss_23);
}

void squadstidyeventlist_step_57(OpaquePtr squaddie_raw) {
    JfgAiActor *squaddie = squaddie_raw;
    Wave7ModsAiJfgSquaddieStateV2 *squaddie_state = squaddie->state;

    if (squaddie_state->target_obj == NULL) {
        if (squaddie->model_id == JFG_B16_BLACK_ANT_MODEL_ID) {
            BTSBBlackAnt(squaddie);
        } else {
            Wave7ModsAiJfgSquadronState *squadron_state = gMod003_squadstidyeventlist_bss_19;

            if ((squadron_state->flags_91 & JFG_B16_MISSION_FLAG91_TARGET_PLR) != 0U) {
                squaddie_state->target_obj = gMod003_squadstidyeventlist_bss_23;
            } else {
                squaddie_state->target_obj = NULL;
            }
        }
    }
}

s32 squadsPrepareToProcessSquaddie(OpaquePtr squaddie_raw) {
    JfgAiActor *squaddie = squaddie_raw;
    Wave7ModsAiJfgSquaddieStateV2 *squaddie_state;
    JfgAiActor *squadron;
    Wave7ModsAiJfgSquadronState *squadron_state;

    gMod003_squadstidyeventlist_bss_17 = NULL;
    gMod003_squadstidyeventlist_bss_18 = NULL;
    gMod003_squadstidyeventlist_bss_19 = NULL;
    gMod003_squadstidyeventlist_bss_16 = squaddie;

    if (squaddie == NULL) {
        return 0;
    }

    squaddie_state = squaddie->state;
    gMod003_squadstidyeventlist_bss_17 = squaddie_state;
    if (squaddie_state->flags_07 < 0) {
        return 0;
    }

    squadron = squaddie_state->owner_obj;
    gMod003_squadstidyeventlist_bss_18 = squadron;
    if (squadron == NULL) {
        return 0;
    }

    squadron_state = squadron->state;
    gMod003_squadstidyeventlist_bss_19 = squadron_state;
    gMod003_squadstidyeventlist_bss_23 = squadstidyeventlist_step_56(
        squaddie->pos.x,
        squaddie->pos.y,
        squaddie->pos.z
    );
    squadstidyeventlist_step_57(gMod003_squadstidyeventlist_bss_16);
    gMod003_squadstidyeventlist_bss_22 = squaddie_state->target_obj;
    CopyStaticsToKernel(gMod003_squadstidyeventlist_bss_16, gMod003_squadstidyeventlist_bss_18);
    CopyStaticsToPatrolNodes(gMod003_squadstidyeventlist_bss_18);

    return (GetBaddyData(gMod003_squadstidyeventlist_bss_16) != 0) ? 1 : 0;
}

void squadstidyeventlist_step_58(OpaquePtr squadron_raw) {
    JfgAiActor *squadron = squadron_raw;
    Wave7ModsAiJfgSquadronState *squadron_state = squadron->state;
    JfgAiActor *squaddie = squadron_state->member_head;

    gMod003_squadstidyeventlist_bss_18 = squadron;
    gMod003_squadstidyeventlist_bss_19 = squadron_state;
    gMod003_squadstidyeventlist_bss_16 = squaddie;

    if (squaddie != NULL) {
        Wave7ModsAiJfgSquaddieStateV2 *squaddie_state = squaddie->state;

        gMod003_squadstidyeventlist_bss_17 = squaddie_state;
        gMod003_squadstidyeventlist_bss_22 = squaddie_state->target_obj;
        gMod003_squadstidyeventlist_bss_23 = squadstidyeventlist_step_56(
            squaddie->pos.x,
            squaddie->pos.y,
            squaddie->pos.z
        );
    } else {
        gMod003_squadstidyeventlist_bss_17 = NULL;
        gMod003_squadstidyeventlist_bss_22 = NULL;
        gMod003_squadstidyeventlist_bss_23 = squadstidyeventlist_step_56(
            squadron->pos.x,
            squadron->pos.y,
            squadron->pos.z
        );
    }

    CopyStaticsToKernel(gMod003_squadstidyeventlist_bss_16, gMod003_squadstidyeventlist_bss_18);
    CopyStaticsToPatrolNodes(gMod003_squadstidyeventlist_bss_18);
}

void squadstidyeventlist_step_59(OpaquePtr region_raw, s32 edge_idx, BytePtr prev_edge_out, BytePtr next_edge_out) {
    const JfgRegion *region = region_raw;
    s32 masked_idx = edge_idx & 0xFF;

    *prev_edge_out = (u8)(masked_idx - 1);
    *next_edge_out = (u8)(masked_idx + 1);

    if (masked_idx == 0) {
        *prev_edge_out = (u8)(region->vertex_count - 1);
        return;
    }

    if (region->vertex_count == (masked_idx + 1)) {
        *next_edge_out = 0U;
    }
}

s32 GetRegion(s32 region_idx) {
    s32 base_addr = gMod003_squadstidyeventlist_data_6;

    if (base_addr != 0) {
        return base_addr + (region_idx * (s32)sizeof(JfgRegion));
    }
    return 0;
}

s32 GetRegionIndex(s32 region_addr) {
    return (region_addr - gMod003_squadstidyeventlist_data_6) / (s32)sizeof(JfgRegion);
}

s32 WhichRegionIsPointIn(s16 x, s16 z) {
    s32 region_count = gMod003_squadstidyeventlist_bss_2;
    JfgRegion *regions = jfgB16GetRegionsBase();
    s32 idx;

    for (idx = 1; idx < region_count; idx++) {
        if ((regions[idx].active_flag != 0) &&
            (IsPointInRegion((f32)x, (f32)z, &regions[idx]) != 0)) {
            return idx;
        }
    }

    return 0;
}

s32 IsPointInSibling(f32 x, f32 z) {
    JfgAiActor *squaddie = gMod003_squadstidyeventlist_bss_16;
    Wave7ModsAiJfgSquadronState *squadron_state = gMod003_squadstidyeventlist_bss_19;
    f32 radius = squaddie->hitbox->radius_xz;
    f32 radius_sq = radius * radius;
    JfgAiActor *member = squadron_state->member_head;

    while (member != NULL) {
        Wave7ModsAiJfgSquaddieStateV2 *member_state = member->state;

        if ((member != gMod003_squadstidyeventlist_bss_16) &&
            (GetRangeSquared2D(member->pos.x, member->pos.z, x, z) <= radius_sq)) {
            return 1;
        }
        member = member_state->next_member;
    }

    return 0;
}

void SquaddieLightAndAnimate(OpaquePtr squaddie_raw) {
    JfgAiActor *squaddie = squaddie_raw;
    Wave7ModsAiJfgSquaddieStateV2 *squaddie_state = squaddie->state;
    Wave7ModsAiJfgAiModelInst *inst;
    JfgAiActor *owner;

    if (squaddie->def_40->render_mode_1E == JFG_B16_ACTOR_RENDER_SKIP_MODE) {
        return;
    }

    inst = squaddie->inst_list_6C[(s32)squaddie->active_lod_3A];
    if (inst->dirty_0A != 0) {
        JfgAiModelDef *model = inst->model_00;

        if (model->has_bones_4E != 0) {
            modGenAnimMatrices(jfgB16ModelInstAsBytes(inst), model, squaddie, 1.0f, 0.0f);
            lightObject(squaddie, inst, squaddie->light_54, inst->mtx_bufs_10[(s32)inst->mtx_buf_idx_0B]);
        } else {
            if (model->tex_anim_flag_11 != 0U) {
                inst->mtx_buf_idx_0B = (s8)(1 - inst->mtx_buf_idx_0B);
            }
            lightObject(squaddie, inst, squaddie->light_54, inst->mtx_bufs_10[(s32)inst->mtx_buf_idx_0B]);
        }

        if (model->tex_anim_flag_11 != 0U) {
            objAnimTextures(squaddie, model, inst, (s32)inst->dirty_0A);
        }
        inst->dirty_0A = 0;
    }

    owner = squaddie_state->owner_obj;
    if (owner != NULL) {
        Wave7ModsAiJfgSquadronState *owner_state = owner->state;

        if (owner_state->baddy_type_2C == JFG_B16_SQUAD_BADDY_TYPE_GLOW) {
            const Vec3f *joint_pos = inst->joint_positions_68;
            JfgAiActor *attached_obj = squaddie_state->attached_obj_A8;
            f32 light_x = joint_pos->x;
            f32 light_y = joint_pos->y;
            f32 light_z = joint_pos->z;

            if ((squaddie_state->flags_06 & JFG_B16_SQUADDIE_FLAG06_LIGHT_KILL) != 0U) {
                if (attached_obj != NULL) {
                    objFreeObject(attached_obj);
                    squaddie_state->attached_obj_A8 = NULL;
                }
                if ((squaddie_state->track_light_C0 != NULL) &&
                    ((squaddie_state->flags_06 & JFG_B16_SQUADDIE_FLAG06_LIGHT_KEEP) == 0U)) {
                    trackLightDelete(squaddie_state->track_light_C0);
                    squaddie_state->track_light_C0 = NULL;
                }
                if ((squaddie_state->obj_light_C4 != NULL) &&
                    ((squaddie_state->flags_06 & JFG_B16_SQUADDIE_FLAG06_LIGHT_KEEP) == 0U)) {
                    killLight(squaddie_state->obj_light_C4);
                    squaddie_state->obj_light_C4 = NULL;
                }
            } else {
                if (attached_obj != NULL) {
                    attached_obj->pos.x = light_x;
                    attached_obj->pos.y = light_y;
                    attached_obj->pos.z = light_z;
                } else {
                    JfgSquaddieAttachSetup attach_setup;
                    JfgAiActor *spawned;

                    attach_setup.type_id = JFG_B16_ATTACH_OBJ_TYPE;
                    attach_setup.param_02 = JFG_B16_ATTACH_OBJ_PARAM_02;
                    attach_setup.param_03 = 0;
                    attach_setup.pos_x = (s16)(s32)light_x;
                    attach_setup.pos_y = (s16)(s32)light_y;
                    attach_setup.pos_z = (s16)(s32)light_z;
                    attach_setup.param_0A = JFG_B16_ATTACH_OBJ_PARAM_0A;
                    attach_setup.param_0B = JFG_B16_ATTACH_OBJ_PARAM_0B;
                    attach_setup.param_0C = 0;
                    attach_setup.reserved_0D = 0;

                    spawned = jfgB16SetupAttachObj(&attach_setup, 1);
                    if (spawned != NULL) {
                        spawned->setup_ptr_3C = NULL;
                        squaddie_state->attached_obj_A8 = spawned;
                    }
                }

                if (squaddie_state->track_light_C0 != NULL) {
                    trackLightMove(squaddie_state->track_light_C0, light_x, light_y, light_z);
                } else {
                    OpaquePtr track_light = trackLightAdd(light_x, light_y, light_z, 150.0f, 100.0f, 0xFF, 0xE0, 0);

                    squaddie_state->track_light_C0 = track_light;
                    if (track_light != NULL) {
                        trackLightMove(track_light, light_x, light_y, light_z);
                    }
                }

                if (squaddie_state->obj_light_C4 == NULL) {
                    JfgB16ObjectLightDesc light_desc;

                    light_desc.type = JFG_B16_OBJ_LIGHT_TYPE;
                    light_desc.falloff_mode = JFG_B16_OBJ_LIGHT_FALLOFF;
                    light_desc.flags = JFG_B16_OBJ_LIGHT_FLAGS;
                    light_desc.joint_idx = 0U;
                    light_desc.id = 0;
                    light_desc.offset_x = (s16)(s32)light_x;
                    light_desc.offset_y = (s16)(s32)light_y;
                    light_desc.offset_z = (s16)(s32)light_z;
                    light_desc.radius = JFG_B16_OBJ_LIGHT_RADIUS;
                    light_desc.cylinder_height = JFG_B16_OBJ_LIGHT_RADIUS;
                    light_desc.r = 0xFFU;
                    light_desc.g = 0xFFU;
                    light_desc.b = 0U;
                    light_desc.intensity = 0xFFU;
                    light_desc.colour_cycle_id = -1;
                    light_desc.rot_x_hi = 0U;
                    light_desc.rot_y_hi = 0U;

                    squaddie_state->obj_light_C4 = jfgB16AddObjectLight(squaddie, &light_desc);
                }
            }
        }
    }

    if ((squaddie_state->flags_00 & JFG_B16_SQUADDIE_FLAG00_LIGHT_A) != 0U) {
        /* Binary intentionally reuses hitbox->pos.x for all three coordinates here. */
        f32 hit_x = squaddie->hitbox->pos.x;

        if (squaddie_state->track_light_C0 != NULL) {
            trackLightMove(squaddie_state->track_light_C0, hit_x, hit_x, hit_x);
        } else {
            OpaquePtr track_light = trackLightAdd(hit_x, hit_x, hit_x, 250.0f, 125.0f, 0xFF, 0xC0, 0);

            squaddie_state->track_light_C0 = track_light;
            if (track_light != NULL) {
                trackLightMove(track_light, hit_x, hit_x, hit_x);
            }
        }

        if (squaddie_state->obj_light_C4 == NULL) {
            JfgB16ObjectLightDesc light_desc;

            light_desc.type = JFG_B16_OBJ_LIGHT_TYPE;
            light_desc.falloff_mode = JFG_B16_OBJ_LIGHT_FALLOFF;
            light_desc.flags = JFG_B16_OBJ_LIGHT_FLAGS;
            light_desc.joint_idx = 0U;
            light_desc.id = 0;
            light_desc.offset_x = (s16)(s32)hit_x;
            light_desc.offset_y = (s16)(s32)hit_x;
            light_desc.offset_z = (s16)(s32)hit_x;
            light_desc.radius = JFG_B16_OBJ_LIGHT_RADIUS;
            light_desc.cylinder_height = JFG_B16_OBJ_LIGHT_RADIUS;
            light_desc.r = 0xFFU;
            light_desc.g = 0xD2U;
            light_desc.b = 0x96U;
            light_desc.intensity = 0xFFU;
            light_desc.colour_cycle_id = -1;
            light_desc.rot_x_hi = 0U;
            light_desc.rot_y_hi = 0U;

            squaddie_state->obj_light_C4 = jfgB16AddObjectLight(squaddie, &light_desc);
        }

        squaddie_state->flags_06 |= JFG_B16_SQUADDIE_FLAG06_LIGHT_KEEP;
        return;
    }

    if ((squaddie_state->flags_08 & JFG_B16_SQUADDIE_FLAG08_LIGHT_B_REQ) != 0U) {
        /* Binary intentionally reuses hitbox->pos.x for all three coordinates here. */
        f32 hit_x = squaddie->hitbox->pos.x;
        OpaquePtr obj_light;

        squaddie_state->flags_08 |= JFG_B16_SQUADDIE_FLAG08_LIGHT_B_ON;

        if (gMod003_squadstidyeventlist_data_11 != 0) {
            if (squaddie_state->track_light_C0 != NULL) {
                trackLightMove(squaddie_state->track_light_C0, hit_x, hit_x, hit_x);
            } else {
                OpaquePtr track_light = trackLightAdd(hit_x, hit_x, hit_x, 250.0f, 125.0f, 0, 0xD4, 0xFF);

                squaddie_state->track_light_C0 = track_light;
                if (track_light != NULL) {
                    trackLightMove(track_light, hit_x, hit_x, hit_x);
                }
            }
        } else {
            if (squaddie_state->track_light_C0 != NULL) {
                trackLightDelete(squaddie_state->track_light_C0);
            }
            squaddie_state->track_light_C0 = NULL;
        }

        obj_light = squaddie_state->obj_light_C4;
        if (obj_light == NULL) {
            JfgB16ObjectLightDesc light_desc;

            light_desc.type = JFG_B16_OBJ_LIGHT_TYPE;
            light_desc.falloff_mode = JFG_B16_OBJ_LIGHT_FALLOFF;
            light_desc.flags = JFG_B16_OBJ_LIGHT_FLAGS;
            light_desc.joint_idx = 0U;
            light_desc.id = 0;
            light_desc.offset_x = (s16)(s32)hit_x;
            light_desc.offset_y = (s16)(s32)hit_x;
            light_desc.offset_z = (s16)(s32)hit_x;
            light_desc.radius = JFG_B16_OBJ_LIGHT_RADIUS;
            light_desc.cylinder_height = JFG_B16_OBJ_LIGHT_RADIUS;
            light_desc.r = 0U;
            light_desc.g = 0xD4U;
            light_desc.b = 0xFFU;
            light_desc.intensity = 0xFFU;
            light_desc.colour_cycle_id = -1;
            light_desc.rot_x_hi = 0U;
            light_desc.rot_y_hi = 0U;

            obj_light = jfgB16AddObjectLight(squaddie, &light_desc);
            squaddie_state->obj_light_C4 = obj_light;
        }

        if (obj_light != NULL) {
            if (gMod003_squadstidyeventlist_data_11 != 0) {
                turnLightOn(obj_light);
            } else {
                turnLightOff(obj_light);
            }
        }

        squaddie_state->flags_06 |= JFG_B16_SQUADDIE_FLAG06_LIGHT_KEEP;
    }
}

void squadsGetChildPolyPosition(s32 child_idx, f32 *out_x, f32 *out_y, f32 *out_z) {
    JfgAiActor *squaddie = gMod003_squadstidyeventlist_bss_16;
    Wave7ModsAiJfgAiModelInst *inst = squaddie->inst_list_6C[(s32)squaddie->active_lod_3A];

    if (inst != NULL) {
        if (inst->dirty_0A != 0) {
            SquaddieLightAndAnimate(squaddie);
        }

        if (child_idx < (s32)inst->model_00->joint_count_2D) {
            const Vec3f *joints = inst->joint_positions_68;

            if (joints != NULL) {
                *out_x = joints[child_idx].x;
                *out_y = joints[child_idx].y;
                *out_z = joints[child_idx].z;
            }
            return;
        }

        squaddie = gMod003_squadstidyeventlist_bss_16;
    }

    *out_x = squaddie->hitbox->pos.x;
    *out_y = squaddie->hitbox->pos.y;
    *out_z = squaddie->hitbox->pos.z;
}
