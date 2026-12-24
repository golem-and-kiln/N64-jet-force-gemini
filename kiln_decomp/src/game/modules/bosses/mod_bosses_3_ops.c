/* Mantis boss AI state machine, joint visibility commands, and weapon spawning. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b05.h"

static void mantisStepJump(Wave6aModsBossesJfgMantisObjV2 *mantis_obj, JfgMantisCtrlState *mantis_state,
                           f32 prev_frame, s32 dt, f32 t_start, f32 t_denom,
                           f32 arc_height, f32 land_frame) {
    s32 anim_done = objAnimDframe(mantis_obj, JFG_MANTIS_ANIM_SPD_JUMP, (f32)dt);
    f32 t;

    if (anim_done != 0) {
        mantis_obj->anim_frame = 1.0f;
    }

    t = (mantis_obj->anim_frame - t_start) / t_denom;
    if (t > 0.0f) {
        f32 dx;
        f32 dy;
        f32 dz;

        if (t > 1.0f) {
            t = 1.0f;
        }
        dx = ((mantis_state->jump_delta.x * t) + mantis_state->jump_start.x) - mantis_obj->pos.x;
        dy = (Sinf((u32)(s32)(JFG_MANTIS_HALF_TURN_RAD_UNITS * t)) * arc_height) +
             (((mantis_state->jump_delta.y * t) + mantis_state->jump_start.y) - mantis_obj->pos.y);
        dz = ((mantis_state->jump_delta.z * t) + mantis_state->jump_start.z) - mantis_obj->pos.z;

        mantis_obj->rot_x = (s16)((s32)((f32)mantis_state->jump_rot_delta_x * t) + mantis_state->jump_rot_start_x);
        mantis_obj->rot_y = (s16)((s32)((f32)mantis_state->jump_rot_delta_y * t) + mantis_state->jump_rot_start_y);
        objMoveXYZ(mantis_obj, dx, dy, dz);
    }

    if ((prev_frame < land_frame) && (land_frame <= mantis_obj->anim_frame)) {
        jfg_mantis_land(mantis_obj, mantis_state);
    }
    if (anim_done != 0) {
        jfg_mantis_step4(mantis_obj, mantis_state);
    }
}

static void mantisSetupAimedShot(JfgMantisShotSetup *setup, Wave6aModsBossesJfgMantisObjV2 *mantis_obj,
                                 const Vec3f *origin, const Vec3f *target,
                                 s16 obj_type, s8 kind, s8 param_0b,
                                 s32 yaw_offset, f32 scale, f32 speed) {
    f32 dx = target->x - origin->x;
    f32 dy = target->y - origin->y;
    f32 dz = target->z - origin->z;

    setup->obj_type = obj_type;
    setup->pos_x = (s16)(s32)origin->x;
    setup->pos_y = (s16)(s32)origin->y;
    setup->pos_z = (s16)(s32)origin->z;
    setup->kind = kind;
    setup->param_0B = param_0b;
    setup->yaw = (s16)(Arctanf(dx, dz) + yaw_offset);
    setup->pitch = (s16)Arctanf(dy, sqrtf((dx * dx) + (dz * dz)));
    setup->scale = scale;
    setup->speed = speed;
    setup->owner = mantis_obj;
}

static void mantisSyncHitboxAndJoints(Wave6aModsBossesJfgMantisObjV2 *mantis_obj, JfgMantisCtrlState *mantis_state, s32 dt) {
    const JfgMantisPartMapEntry *part_map = jfg_mantis_part_map();
    Wave6aModsBossesJfgMantisHitbox *hitbox = mantis_obj->hitbox;
    JfgMantisHitboxPart *hitbox_part = hitbox->parts;
    JfgMantisJointCmd *cmd_cursor = &mantis_state->joint_cmds[JFG_MANTIS_JOINT_CMD_HEADER_COUNT];
    u8 hit_part_idx;
    s32 i;

    mantis_state->joint_cmds[0].cmd_id = JFG_MANTIS_JOINT_NECK_BASE;
    mantis_state->joint_cmds[0].value = (s16)mantis_state->neck_yaw;
    mantis_state->joint_cmds[1].cmd_id = JFG_MANTIS_JOINT_HEAD_0;
    mantis_state->joint_cmds[1].value = (s16)(mantis_state->neck_yaw >> 2);
    mantis_state->joint_cmds[2].cmd_id = JFG_MANTIS_JOINT_HEAD_1;
    mantis_state->joint_cmds[2].value = (s16)(mantis_state->neck_yaw >> 2);
    mantis_state->joint_cmds[3].cmd_id = JFG_MANTIS_JOINT_HEAD_2;
    mantis_state->joint_cmds[3].value = (s16)(mantis_state->neck_yaw >> 2);
    mantis_state->joint_cmds[4].cmd_id = JFG_MANTIS_JOINT_HEAD_3;
    mantis_state->joint_cmds[4].value = (s16)(mantis_state->neck_yaw >> 2);

    while (part_map->limb_index != JFG_MANTIS_END_SENTINEL) {
        u8 part_flags = (u8)((hitbox_part->flags_30 | JFG_MANTIS_HITBOX_FLAG_ACTIVE) &
                             ~JFG_MANTIS_HITBOX_FLAG_DAMAGED);
        u8 limb_idx = part_map->limb_index;

        hitbox_part->flags_30 = part_flags;
        if (limb_idx != JFG_MANTIS_NO_LIMB_SENTINEL) {
            u8 limb_flags = mantis_state->limb_flags[limb_idx];
            if ((limb_flags & JFG_MANTIS_LIMB_FLAG_DESTROYED) != 0) {
                hitbox_part->flags_30 = (u8)(part_flags | JFG_MANTIS_HITBOX_FLAG_DAMAGED);
            } else if ((limb_flags & JFG_MANTIS_LIMB_FLAG_ATTACKING) != 0) {
                hitbox_part->flags_30 &= (u8)~JFG_MANTIS_HITBOX_FLAG_ACTIVE;
            }
        }
        hitbox_part++;
        part_map++;
    }

    for (i = JFG_MANTIS_LIMB_COUNT - 1; i >= 0; i--) {
        u8 flags = mantis_state->limb_flags[i];
        if ((flags & JFG_MANTIS_LIMB_MASK_PHASE_A) != 0) {
            flags = (u8)(flags - 0x10U);
        }
        if ((flags & JFG_MANTIS_LIMB_MASK_PHASE_B) != 0) {
            flags = (u8)(flags - 0x40U);
        }
        mantis_state->limb_flags[i] = (u8)(flags & ~JFG_MANTIS_LIMB_FLAG_HIT);
    }

    hit_part_idx = hitbox->hit_part_31;
    if (hit_part_idx != JFG_MANTIS_HITBOX_NO_HIT) {
        u8 limb_idx = jfg_mantis_part_map()[hit_part_idx].limb_index;
        if (limb_idx != JFG_MANTIS_NO_LIMB_SENTINEL) {
            if ((mantis_state->limb_flags[limb_idx] & JFG_MANTIS_LIMB_FLAG_ATTACKING) != 0) {
                mantis_state->limb_flags[limb_idx] |= JFG_MANTIS_LIMB_FLAG_HIT;
            }
        }
        hitbox->hit_part_31 = JFG_MANTIS_HITBOX_NO_HIT;
    }

    for (i = JFG_MANTIS_LIMB_COUNT - 1; i >= 0; i--) {
        mantis_state->limb_flags[i] &= (u8)~JFG_MANTIS_LIMB_FLAG_ATTACKING;
    }

    jfg_mantis_step5(mantis_obj, mantis_state, dt);

    for (i = JFG_MANTIS_LIMB_COUNT - 1; i >= 0; i--) {
        u8 part_val = mantis_state->detached_parts[i];
        if (part_val != JFG_MANTIS_PART_INACTIVE) {
            cmd_cursor[0].cmd_id = (s16)((part_val * 6) | JFG_MANTIS_JOINT_HIDE_FLAG);
            cmd_cursor[0].value = JFG_MANTIS_JOINT_HIDE_VALUE;
            cmd_cursor[1].cmd_id = (s16)(((part_val * 6) + 2) | JFG_MANTIS_JOINT_HIDE_FLAG);
            cmd_cursor[1].value = JFG_MANTIS_JOINT_HIDE_VALUE;
            cmd_cursor[2].cmd_id = (s16)(((part_val * 6) + 4) | JFG_MANTIS_JOINT_HIDE_FLAG);
            cmd_cursor[2].value = JFG_MANTIS_JOINT_HIDE_VALUE;
            cmd_cursor += 3;
        }
    }
    cmd_cursor->cmd_id = JFG_MANTIS_JOINT_CMD_END;
}

static void mantisSpawnProjectiles(Wave6aModsBossesJfgMantisObjV2 *mantis_obj, JfgMantisCtrlState *mantis_state,
                                   JfgMantisPlayerObj *player, JfgMantisAnimModel *anim_model) {
    JfgMantisShotSetup shot_setup;
    Wave6aModsBossesJfgMantisMissileSetup missile_setup;
    const Vec3f *target_pos;
    JfgMantisSpawnedShot *spawned;
    s32 i;

    switch ((JfgMantisSpawnCmd)mantis_state->spawn_cmd) {
        case JFG_MANTIS_SPAWN_MISSILES:
            missile_setup.obj_type = JFG_MANTIS_OBJ_TYPE_MISSILE;
            missile_setup.reserved_02 = 0;
            missile_setup.pitch = 0;
            missile_setup.roll = 0;
            missile_setup.param_10 = JFG_MANTIS_MISSILE_PARAM_10;
            missile_setup.param_11 = JFG_MANTIS_MISSILE_PARAM_11;
            missile_setup.param_12 = JFG_MANTIS_MISSILE_PARAM_12;
            missile_setup.param_14 = JFG_MANTIS_MISSILE_PARAM_14;
            missile_setup.param_16 = JFG_MANTIS_MISSILE_PARAM_16;
            missile_setup.param_18 = JFG_MANTIS_MISSILE_PARAM_18;
            missile_setup.param_1A = JFG_MANTIS_MISSILE_PARAM_1A;

            if (jfg_mantis_get_player(0) != NULL) {
                const JfgMantisMountsA *mounts = anim_model->mounts_a;

                missile_setup.pos_x = (s16)(s32)mounts->left_missile_pos.x;
                missile_setup.pos_y = (s16)(s32)mounts->left_missile_pos.y;
                missile_setup.pos_z = (s16)(s32)mounts->left_missile_pos.z;
                missile_setup.yaw = (s16)(mantis_obj->rot_x + JFG_MANTIS_MISSILE_YAW_OFFSET);
                spawned = jfg_mantis_spawn_missile(&missile_setup);
                if (spawned != NULL) {
                    spawned->timer_3C = 0;
                }

                missile_setup.pos_x = (s16)(s32)mounts->right_missile_pos.x;
                missile_setup.pos_y = (s16)(s32)mounts->right_missile_pos.y;
                missile_setup.pos_z = (s16)(s32)mounts->right_missile_pos.z;
                missile_setup.yaw = (s16)(mantis_obj->rot_x - JFG_MANTIS_MISSILE_YAW_OFFSET);
                spawned = jfg_mantis_spawn_missile(&missile_setup);
                if (spawned != NULL) {
                    spawned->timer_3C = 0;
                }
            }
            jfg_boss_snd_play_xyz(JFG_MANTIS_SFX_MISSILE, mantis_obj->pos, JFG_MANTIS_SFX_FLAGS);
            break;

        case JFG_MANTIS_SPAWN_JAW_A:
        case JFG_MANTIS_SPAWN_JAW_B:
            target_pos = &player->hitbox->parts[0].pos;
            mantisSetupAimedShot(&shot_setup, mantis_obj, &anim_model->mounts_a->jaw_pos, target_pos,
                                 JFG_MANTIS_OBJ_TYPE_BOLT, JFG_MANTIS_BOLT_KIND_JAW,
                                 JFG_MANTIS_BOLT_PARAM_DEFAULT, JFG_MANTIS_YAW_HALF_TURN,
                                 JFG_MANTIS_BOLT_SCALE_JAW, JFG_MANTIS_BOLT_SPEED_JAW);
            spawned = jfg_mantis_spawn_shot(&shot_setup);
            if (spawned != NULL) {
                spawned->timer_3C = 0;
                jfg_boss_snd_play_xyz(JFG_MANTIS_SFX_JAW_SHOT, spawned->pos, JFG_MANTIS_SFX_FLAGS);
            }
            break;

        case JFG_MANTIS_SPAWN_CHEST:
            target_pos = &player->hitbox->parts[0].pos;
            mantisSetupAimedShot(&shot_setup, mantis_obj, &anim_model->mounts_a->chest_pos, target_pos,
                                 JFG_MANTIS_OBJ_TYPE_ENERGY, JFG_MANTIS_BOLT_KIND_CHEST,
                                 JFG_MANTIS_BOLT_PARAM_DEFAULT, JFG_MANTIS_YAW_HALF_TURN,
                                 JFG_MANTIS_BOLT_SCALE_CHEST, JFG_MANTIS_BOLT_SPEED_CHEST);
            spawned = jfg_mantis_spawn_shot(&shot_setup);
            if (spawned != NULL) {
                spawned->timer_3C = 0;
                jfg_boss_snd_play_xyz(JFG_MANTIS_SFX_CHEST_SHOT, spawned->pos, JFG_MANTIS_SFX_FLAGS);
            }
            break;

        case JFG_MANTIS_SPAWN_VOLLEY: {
            const f32 *volley_speeds = jfg_mantis_volley_speeds();
            JfgMantisSpawnedShot *last_spawned = NULL;

            target_pos = &player->hitbox->parts[0].pos;
            mantisSetupAimedShot(&shot_setup, mantis_obj, &anim_model->mounts_b->volley_pos, target_pos,
                                 JFG_MANTIS_OBJ_TYPE_ENERGY, JFG_MANTIS_BOLT_KIND_JAW,
                                 JFG_MANTIS_BOLT_PARAM_VOLLEY, JFG_MANTIS_VOLLEY_YAW_START,
                                 JFG_MANTIS_BOLT_SCALE_VOLLEY, 0.0f);
            for (i = JFG_MANTIS_VOLLEY_SHOT_COUNT - 1; i >= 0; i--) {
                shot_setup.speed = volley_speeds[i] * JFG_MANTIS_BOLT_SPEED_VOLLEY;
                spawned = jfg_mantis_spawn_shot(&shot_setup);
                last_spawned = spawned;
                if (spawned != NULL) {
                    spawned->timer_3C = 0;
                }
                shot_setup.yaw = (s16)(shot_setup.yaw + JFG_MANTIS_VOLLEY_YAW_STEP);
            }
            if (last_spawned != NULL) {
                jfg_boss_snd_play_xyz(JFG_MANTIS_SFX_VOLLEY_SHOT, last_spawned->pos, JFG_MANTIS_SFX_FLAGS);
            }
            break;
        }

        case JFG_MANTIS_SPAWN_TAIL_A:
        case JFG_MANTIS_SPAWN_TAIL_B:
            target_pos = &player->hitbox->parts[0].pos;
            mantisSetupAimedShot(&shot_setup, mantis_obj, &anim_model->mounts_a->tail_pos, target_pos,
                                 JFG_MANTIS_OBJ_TYPE_BOLT, JFG_MANTIS_BOLT_KIND_TAIL,
                                 JFG_MANTIS_BOLT_PARAM_DEFAULT, JFG_MANTIS_YAW_HALF_TURN,
                                 gMod067_mantismissilefree_data_36, JFG_MANTIS_BOLT_SPEED_TAIL);
            spawned = jfg_mantis_spawn_shot(&shot_setup);
            if (spawned != NULL) {
                spawned->timer_3C = 0;
                jfg_boss_snd_play_xyz(JFG_MANTIS_SFX_TAIL_SHOT, spawned->pos, JFG_MANTIS_SFX_FLAGS);
            }
            break;

        default:
            break;
    }

    mantis_state->spawn_cmd = JFG_MANTIS_SPAWN_NONE;
}

void mantisControl(s16 *obj_raw, s32 dt) {
    Wave6aModsBossesJfgMantisObjV2 *mantis_obj = jfg_mantis_obj_from_s16(obj_raw);
    JfgMantisCtrlState *mantis_state = mantis_obj->state;
    JfgMantisPlayerObj *player = jfg_mantis_get_player(0);
    JfgMantisAnimModel *anim_model = *mantis_obj->model_slot;
    Wave6aModsBossesJfgMantisObjV2 **mantis_pair = jfg_mantis_pair_table();
    const Wave6aModsBossesJfgMantisAnimEntry *anim_table = jfg_mantis_anim_table();
    s32 target_yaw;
    f32 prev_frame;
    s8 ai_state;
    s32 anim_done;
    s32 i;

    if ((player == NULL) || (anim_model == NULL)) {
        return;
    }

    target_yaw = Arctanf(mantis_obj->pos.x - player->pos.x, mantis_obj->pos.z - player->pos.z) - mantis_obj->rot_x;
    for (i = 0; i < dt; i++) {
        mantis_state->neck_yaw += (mathDiffAngle(mantis_state->neck_yaw, target_yaw) >> 3);
    }

    mantisSyncHitboxAndJoints(mantis_obj, mantis_state, dt);

    if (mantis_state->mantis_id == 0) {
        jfg_mantis_edit_menu(mantis_obj);
    }

    prev_frame = mantis_obj->anim_frame;
    ai_state = mantis_state->ai_state;

    switch ((JfgMantisAiState)ai_state) {
        case JFG_MANTIS_STATE_IDLE_A:
        case JFG_MANTIS_STATE_IDLE_B: {
            objAnimDframe(mantis_obj, anim_table[ai_state].speed, (f32)dt);
            if (mantis_state->idle_timer != -1) {
                mantis_state->idle_timer = (s8)(mantis_state->idle_timer - dt);
                if (mantis_state->idle_timer <= 0) {
                    mantis_state->idle_timer = 0;
                    jfg_mantis_step4(mantis_obj, mantis_state);
                }
            } else {
                Wave6aModsBossesJfgMantisObjV2 *partner = mantis_pair[(mantis_state->mantis_id ^ 1) & 1];
                if ((partner != NULL) && (partner->state->idle_timer == -1)) {
                    mantis_state->idle_timer = JFG_MANTIS_IDLE_SYNC_TICKS;
                    partner->state->idle_timer = JFG_MANTIS_IDLE_SYNC_TICKS;
                }
            }
            break;
        }

        case JFG_MANTIS_STATE_FIRE_MISSILES:
            anim_done = objAnimDframe(mantis_obj, JFG_MANTIS_ANIM_SPD_FIRE_MISSILES, (f32)dt);
            if ((prev_frame < gMod067_mantismissilefree_data_16) &&
                (gMod067_mantismissilefree_data_16 <= mantis_obj->anim_frame)) {
                mantis_state->spawn_cmd = JFG_MANTIS_SPAWN_MISSILES;
            }
            if ((prev_frame < gMod067_mantismissilefree_data_17) &&
                (gMod067_mantismissilefree_data_17 <= mantis_obj->anim_frame)) {
                mantis_state->spawn_cmd = JFG_MANTIS_SPAWN_MISSILES;
            }
            if (anim_done != 0) {
                jfg_mantis_step4(mantis_obj, mantis_state);
            }
            break;

        case JFG_MANTIS_STATE_JAW_ATTACK_A:
        case JFG_MANTIS_STATE_JAW_ATTACK_B:
            if (ai_state == JFG_MANTIS_STATE_JAW_ATTACK_A) {
                anim_done = objAnimDframe(mantis_obj, JFG_MANTIS_ANIM_SPD_JAW_A, (f32)dt);
                if (prev_frame < gMod067_mantismissilefree_data_18) {
                    mantis_state->limb_flags[2] |= JFG_MANTIS_LIMB_FLAG_ATTACKING;
                    if (gMod067_mantismissilefree_data_18 <= mantis_obj->anim_frame) {
                        mantis_state->spawn_cmd = JFG_MANTIS_SPAWN_JAW_A;
                    }
                }
            } else {
                anim_done = objAnimDframe(mantis_obj, JFG_MANTIS_ANIM_SPD_JAW_B, (f32)dt);
                if (prev_frame < gMod067_mantismissilefree_data_19) {
                    mantis_state->limb_flags[2] |= JFG_MANTIS_LIMB_FLAG_ATTACKING;
                    if (gMod067_mantismissilefree_data_19 <= mantis_obj->anim_frame) {
                        mantis_state->spawn_cmd = JFG_MANTIS_SPAWN_JAW_B;
                    }
                }
            }
            if (mantis_obj->hitbox->hp <= 0) {
                mantis_state->explosion_script = jfg_mantis_explosion_script_p1();
                mantis_state->explosion_timer = 0;
                jfg_mantis_step3_cmd(mantis_obj, mantis_state, JFG_MANTIS_CMD_DIE_PHASE_1);
            } else if (anim_done != 0) {
                jfg_mantis_step4(mantis_obj, mantis_state);
            }
            break;

        case JFG_MANTIS_STATE_JUMP_A:
            mantisStepJump(mantis_obj, mantis_state, prev_frame, dt,
                           gMod067_mantismissilefree_data_20, gMod067_mantismissilefree_data_21,
                           JFG_MANTIS_JUMP_ARC_HIGH, gMod067_mantismissilefree_data_22);
            break;

        case JFG_MANTIS_STATE_JUMP_B:
            mantisStepJump(mantis_obj, mantis_state, prev_frame, dt,
                           gMod067_mantismissilefree_data_23, gMod067_mantismissilefree_data_24,
                           JFG_MANTIS_JUMP_ARC_HIGH, gMod067_mantismissilefree_data_25);
            break;

        case JFG_MANTIS_STATE_HOP_A:
        case JFG_MANTIS_STATE_HOP_C:
        case JFG_MANTIS_STATE_HOP_E:
            mantisStepJump(mantis_obj, mantis_state, prev_frame, dt,
                           gMod067_mantismissilefree_data_26, gMod067_mantismissilefree_data_27,
                           JFG_MANTIS_JUMP_ARC_LOW, gMod067_mantismissilefree_data_28);
            break;

        case JFG_MANTIS_STATE_HOP_B:
        case JFG_MANTIS_STATE_HOP_D:
        case JFG_MANTIS_STATE_HOP_F:
            mantisStepJump(mantis_obj, mantis_state, prev_frame, dt,
                           gMod067_mantismissilefree_data_29, JFG_MANTIS_JUMP_PHASE_5_DENOM,
                           JFG_MANTIS_JUMP_ARC_LOW, gMod067_mantismissilefree_data_30);
            break;

        case JFG_MANTIS_STATE_TRANSITION_A:
        case JFG_MANTIS_STATE_TRANSITION_B:
            if (objAnimDframe(mantis_obj, anim_table[ai_state].speed, (f32)dt) != 0) {
                jfg_mantis_step4(mantis_obj, mantis_state);
            }
            break;

        case JFG_MANTIS_STATE_CHEST_ATTACK:
            anim_done = objAnimDframe(mantis_obj, JFG_MANTIS_ANIM_SPD_CHEST, (f32)dt);
            if (prev_frame < gMod067_mantismissilefree_data_31) {
                mantis_state->limb_flags[3] |= JFG_MANTIS_LIMB_FLAG_ATTACKING;
                if (gMod067_mantismissilefree_data_31 <= mantis_obj->anim_frame) {
                    mantis_state->spawn_cmd = JFG_MANTIS_SPAWN_CHEST;
                }
            }
            if (mantis_obj->hitbox->hp <= 0) {
                mantis_state->explosion_script = jfg_mantis_explosion_script_p2();
                mantis_state->explosion_timer = 0;
                jfg_mantis_step3_cmd(mantis_obj, mantis_state, JFG_MANTIS_CMD_DIE_PHASE_2);
            } else if (anim_done != 0) {
                jfg_mantis_step4(mantis_obj, mantis_state);
            }
            break;

        case JFG_MANTIS_STATE_VOLLEY_ATTACK:
            anim_done = objAnimDframe(mantis_obj, JFG_MANTIS_ANIM_SPD_VOLLEY, (f32)dt);
            if (prev_frame < gMod067_mantismissilefree_data_32) {
                mantis_state->limb_flags[1] |= JFG_MANTIS_LIMB_FLAG_ATTACKING;
                if (gMod067_mantismissilefree_data_32 <= mantis_obj->anim_frame) {
                    mantis_state->spawn_cmd = JFG_MANTIS_SPAWN_VOLLEY;
                }
            }
            if (mantis_obj->hitbox->hp <= 0) {
                if (player->hitbox->hp < JFG_MANTIS_HP_PLAYER_MIN_GUARD) {
                    mantis_obj->hitbox->hp = JFG_MANTIS_HP_PLAYER_MIN_GUARD;
                } else if ((mantis_pair[0] != NULL) && (mantis_pair[1] != NULL)) {
                    mantis_state->explosion_script = jfg_mantis_explosion_script_p4();
                    mantis_state->explosion_timer = 0;
                    jfg_mantis_step3_cmd(mantis_obj, mantis_state, JFG_MANTIS_CMD_DIE_FINAL);
                } else {
                    player->state->level_exit_timer = JFG_MANTIS_PLAYER_WIN_TIMER;
                    amTuneSetFade(JFG_MANTIS_DEATH_TUNE_FADE_SEC, 0);
                    mainChangeLevel(JFG_MANTIS_VICTORY_LEVEL_ID, mainGetNextCharacter(), 0, frontGetMode(), 0, 0);
                }
            } else if (anim_done != 0) {
                jfg_mantis_step4(mantis_obj, mantis_state);
            }
            break;

        case JFG_MANTIS_STATE_RECOVER_P2:
            if (objAnimDframe(mantis_obj, JFG_MANTIS_ANIM_SPD_PHASE_RECOVER, (f32)dt) != 0) {
                mantismissilefree_step_2();
                mantis_state->limb_flags[2] |= JFG_MANTIS_LIMB_FLAG_DESTROYED;
                jfg_mantis_ensure_not_targetted(mantis_obj);
                mantis_obj->hitbox->hp = JFG_MANTIS_HP_PHASE_2;
                jfg_mantis_step4(mantis_obj, mantis_state);
            }
            break;

        case JFG_MANTIS_STATE_RECOVER_P3:
            if (objAnimDframe(mantis_obj, JFG_MANTIS_ANIM_SPD_PHASE_RECOVER, (f32)dt) != 0) {
                mantismissilefree_step_2();
                mantis_state->limb_flags[3] |= JFG_MANTIS_LIMB_FLAG_DESTROYED;
                jfg_mantis_ensure_not_targetted(mantis_obj);
                mantis_obj->hitbox->hp = JFG_MANTIS_HP_PHASE_3;
                jfg_mantis_step4(mantis_obj, mantis_state);
            }
            break;

        case JFG_MANTIS_STATE_RECOVER_P4:
            if (objAnimDframe(mantis_obj, JFG_MANTIS_ANIM_SPD_PHASE_RECOVER, (f32)dt) != 0) {
                mantismissilefree_step_2();
                mantis_state->limb_flags[5] |= JFG_MANTIS_LIMB_FLAG_DESTROYED;
                jfg_mantis_ensure_not_targetted(mantis_obj);
                mantis_obj->hitbox->hp = JFG_MANTIS_HP_PHASE_4;
                jfg_mantis_step4(mantis_obj, mantis_state);
            }
            break;

        case JFG_MANTIS_STATE_TAIL_ATTACK_A:
        case JFG_MANTIS_STATE_TAIL_ATTACK_B:
            anim_done = objAnimDframe(mantis_obj, JFG_MANTIS_ANIM_SPD_TAIL, (f32)dt);
            if (ai_state == JFG_MANTIS_STATE_TAIL_ATTACK_A) {
                if (prev_frame < gMod067_mantismissilefree_data_33) {
                    mantis_state->limb_flags[5] |= JFG_MANTIS_LIMB_FLAG_ATTACKING;
                    if (gMod067_mantismissilefree_data_33 <= mantis_obj->anim_frame) {
                        mantis_state->spawn_cmd = JFG_MANTIS_SPAWN_TAIL_A;
                    }
                }
            } else {
                if (prev_frame < gMod067_mantismissilefree_data_34) {
                    mantis_state->limb_flags[5] |= JFG_MANTIS_LIMB_FLAG_ATTACKING;
                    if (gMod067_mantismissilefree_data_34 <= mantis_obj->anim_frame) {
                        mantis_state->spawn_cmd = JFG_MANTIS_SPAWN_TAIL_B;
                    }
                }
            }
            if (mantis_obj->hitbox->hp <= 0) {
                mantis_state->explosion_script = jfg_mantis_explosion_script_p3();
                mantis_state->explosion_timer = 0;
                jfg_mantis_step3_cmd(mantis_obj, mantis_state, JFG_MANTIS_CMD_DIE_PHASE_3);
            } else if (anim_done != 0) {
                jfg_mantis_step4(mantis_obj, mantis_state);
            }
            break;

        case JFG_MANTIS_STATE_ROAR_PHASE4:
            anim_done = objAnimDframe(mantis_obj, JFG_MANTIS_ANIM_SPD_CHEST, (f32)dt);
            if ((prev_frame < gMod067_mantismissilefree_data_35) &&
                (gMod067_mantismissilefree_data_35 <= mantis_obj->anim_frame)) {
                amSndPlay(JFG_MANTIS_SFX_ROAR, NULL);
            }
            if (anim_done != 0) {
                mantis_obj->anim_frame = 1.0f;
                if (gMod067_mantismissilefree_data_3 == 0) {
                    amTuneSetVolume(JFG_MANTIS_PHASE4_TUNE_VOL);
                    amTunePlay(JFG_MANTIS_PHASE4_TUNE_ID);
                    amTuneSetFade(JFG_MANTIS_PHASE4_TUNE_FADE_SEC, JFG_MANTIS_PHASE4_TUNE_FADE_ARG);
                    gMod067_mantismissilefree_data_3 = 1;
                }
                jfg_mantis_step4(mantis_obj, mantis_state);
            }
            break;

        case JFG_MANTIS_STATE_DEATH:
            if (objAnimDframe(mantis_obj, JFG_MANTIS_ANIM_SPD_DEATH, (f32)dt) != 0) {
                mantis_pair[mantis_state->mantis_id] = NULL;
                if ((mantis_pair[0] == NULL) && (mantis_pair[1] == NULL)) {
                    mainChangeLevel(JFG_MANTIS_VICTORY_LEVEL_ID, mainGetNextCharacter(), 0, frontGetMode(), 1, 0);
                } else {
                    mantismissilefree_step_2();
                }
                objFreeObject(mantis_obj);
                return;
            }
            break;

        default:
            break;
    }

    if (anim_model->dirty_0A != 0) {
        jfg_mantis_gen_anim_and_light(mantis_obj, anim_model);
        anim_model->dirty_0A = 0;
    }

    mantisSpawnProjectiles(mantis_obj, mantis_state, player, anim_model);
}
