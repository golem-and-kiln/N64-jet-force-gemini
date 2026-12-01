/* Corkscrew attack and gun turret AI movers, zombie flob lifecycle, and CIC6105 RAM test 4. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b15.h"

void CorkScrewAttackMover(OpaquePtr obj_raw, f32 *out_x, f32 *out_y, f32 *out_z) {
    JfgB15Object *obj = obj_raw;
    JfgB15SquaddieState *squaddie = obj->state_ptr;
    JfgB15Object *closest_player = jfgB15ObjFromWord(squadsGetClosestPlayer());
    JfgB15BaddyData *baddy_data = jfgB15BaddyFromWord(GetBaddyData(obj_raw));
    JfgB15Object *squadron = squaddie->owner_obj;
    s16 yaw;
    f32 dist;

    squaddie->target_obj = closest_player;
    if (squaddie->spin_timer != 0U) {
        squaddie->spin_timer = (u8)(squaddie->spin_timer - 1U);
        obj->rot_z = (s16)(obj->rot_z + ((s32)squaddie->spin_dir << 11));
    } else {
        squaddie->flags_03 &= (u8)~JFG_B15_SQUADDIE_FLAG03_SPINNING;
    }

    switch (squaddie->state_1B) {
    case JFG_B15_CORKSCREW_STATE_INIT:
        yaw = (s16)(mathRnd(-0x2000, 0x2000) + closest_player->rot_x);
        dist = (f32)(s16)mathRnd(0x226, 0x28A);
        squaddie->dest_pos.x = closest_player->pos.x - (Sinf((u32)(s32)yaw) * dist);
        squaddie->dest_pos.y = (f32)mathRnd(0x3C, 0xC8) + closest_player->pos.y;
        squaddie->dest_pos.z = closest_player->pos.z - (Cosf((s32)yaw) * dist);
        squaddie->state_1B = JFG_B15_CORKSCREW_STATE_APPROACH;
        squaddie->spin_timer = 0x20U;
        squaddie->spin_dir = (s8)mathRnd(-2, 3);
        if (squaddie->spin_dir == 0) {
            squaddie->spin_dir = -3;
        }
        squaddie->flags_03 |= JFG_B15_SQUADDIE_FLAG03_SPINNING;
        break;

    case JFG_B15_CORKSCREW_STATE_APPROACH:
        *out_x = squaddie->dest_pos.x;
        *out_y = squaddie->dest_pos.y;
        *out_z = squaddie->dest_pos.z;
        if (GetRange(obj->pos.x, obj->pos.y, obj->pos.z, *out_x, *out_y, *out_z) < 200.0f) {
            squaddie->state_1B = JFG_B15_CORKSCREW_STATE_SWOOP;
        }
        break;

    case JFG_B15_CORKSCREW_STATE_SWOOP:
        *out_x = closest_player->pos.x;
        *out_y = closest_player->pos.y + 80.0f;
        *out_z = closest_player->pos.z;
        if (GetRange(obj->pos.x, obj->pos.y, obj->pos.z, *out_x, *out_y, *out_z) < 600.0f) {
            squaddie->state_1B = JFG_B15_CORKSCREW_STATE_FIRE;
            squaddie->burst_shots_left = 6U;
            squaddie->shot_delay = 1U;
        }
        break;

    case JFG_B15_CORKSCREW_STATE_FIRE:
        *out_x = closest_player->pos.x;
        *out_y = closest_player->pos.y + 80.0f;
        *out_z = closest_player->pos.z;
        squaddie->shot_delay = (u8)(squaddie->shot_delay - 1U);
        if (squaddie->shot_delay == 0U) {
            u32 wing_side = ((u32)squaddie->flags_03 >> 6) & 1U;

            squadsFireWeapon((s32)wing_side, 0U, 0);
            if ((baddy_data->flags_24 & JFG_B15_BADDY_FLAG24_ALT_WING) != 0) {
                u32 next_side = (((u32)squaddie->flags_03 >> 6) & 1U) ^ 1U;

                squaddie->flags_03 = (u8)((next_side << 6) |
                                          (squaddie->flags_03 & ~JFG_B15_SQUADDIE_FLAG03_WING_SIDE));
            }
            squaddie->shot_delay = 2U;
            squaddie->burst_shots_left = (u8)(squaddie->burst_shots_left - 1U);
            if (squaddie->burst_shots_left == 0U) {
                yaw = (s16)(mathRnd(-0x2000, 0x2000) + closest_player->rot_x);
                dist = 800.0f;
                squaddie->dest_pos.x = closest_player->pos.x - (Sinf((u32)(s32)yaw) * dist);
                squaddie->dest_pos.y = (f32)mathRnd(0x258, 0x28A) + closest_player->pos.y;
                squaddie->dest_pos.z = closest_player->pos.z - (Cosf((s32)yaw) * dist);
                squaddie->state_1B = JFG_B15_CORKSCREW_STATE_PULLOUT;
            }
        }
        break;

    case JFG_B15_CORKSCREW_STATE_PULLOUT:
        *out_x = squaddie->dest_pos.x;
        *out_y = squaddie->dest_pos.y;
        *out_z = squaddie->dest_pos.z;
        if (GetRange(obj->pos.x, obj->pos.y, obj->pos.z, *out_x, *out_y, *out_z) < 200.0f) {
            squaddie->state_1B = JFG_B15_CORKSCREW_STATE_REJOIN;
        }
        break;

    case JFG_B15_CORKSCREW_STATE_REJOIN:
        squadsGetFormationPosition(squadron, (s32)squaddie->member_idx, out_x, out_y, out_z);
        if (GetRange(obj->pos.x, obj->pos.y, obj->pos.z, *out_x, *out_y, *out_z) < 200.0f) {
            ClearMissionFields(1, (s8)0xC8);
        }
        break;

    default:
        break;
    }
}

s32 CorkScrewAttackFacer(OpaquePtr obj_raw, s32 target_x, s32 target_y, s32 target_z) {
    JfgB15Object *obj = obj_raw;
    JfgB15SquaddieState *squaddie = obj->state_ptr;

    (void)target_x;
    (void)target_y;
    (void)target_z;

    if ((s32)squaddie->state_1B < JFG_B15_CORKSCREW_STATE_FACER_MAX) {
        return 2;
    }
    return 0;
}

void BTSBGunTurret(OpaquePtr obj_raw) {
    JfgB15Object *obj = obj_raw;
    JfgB15SquaddieState *squaddie = obj->state_ptr;

    if (DoesSquaddieWantToFire(0.0f, 0.0f, 0x2000) != 0) {
        if (squaddie->mission_id != JFG_B15_MISSION_GUN_TURRET) {
            TryToSetMission(JFG_B15_MISSION_OWNER_FIRE, (s32)JFG_B15_MISSION_GUN_TURRET, 0U, 0U, 0U);
        }
    }
}

void TurretFireMover(OpaquePtr obj_raw, f32 *out_x, f32 *out_y, f32 *out_z) {
    JfgB15Object *obj = obj_raw;
    JfgB15SquaddieState *squaddie = obj->state_ptr;

    *out_x = squaddie->dest_pos.x;
    *out_y = squaddie->dest_pos.y;
    *out_z = squaddie->dest_pos.z;

    switch (squaddie->state_1B) {
    case JFG_B15_TURRET_STATE_SPIN_UP:
        squaddie->turret_spin_speed =
            (s16)(squaddie->turret_spin_speed + (iDeltaTime * JFG_B15_TURRET_SPIN_ACCEL));
        if (squaddie->turret_spin_speed >= JFG_B15_TURRET_MAX_SPIN_SPEED) {
            squaddie->turret_spin_speed = JFG_B15_TURRET_MAX_SPIN_SPEED;
            squaddie->burst_shots_left = JFG_B15_TURRET_BURST_COUNT;
            squaddie->shot_delay = JFG_B15_TURRET_SHOT_INTERVAL;
            squaddie->state_1B = JFG_B15_TURRET_STATE_FIRING;
        }
        break;

    case JFG_B15_TURRET_STATE_FIRING:
        squaddie->shot_delay = (u8)(squaddie->shot_delay - 1U);
        if (squaddie->shot_delay == 0U) {
            u32 next_side;

            squadsFireWeapon(0, 0U, 0);
            next_side = (((u32)squaddie->flags_03 >> 6) & 1U) ^ 1U;
            squaddie->flags_03 = (u8)((next_side << 6) |
                                      (squaddie->flags_03 & ~JFG_B15_SQUADDIE_FLAG03_WING_SIDE));
            squaddie->shot_delay = JFG_B15_TURRET_SHOT_INTERVAL;
            squaddie->burst_shots_left = (u8)(squaddie->burst_shots_left - 1U);
            if (squaddie->burst_shots_left == 0U) {
                squaddie->state_1B = JFG_B15_TURRET_STATE_SPIN_DOWN;
            }
        }
        break;

    case JFG_B15_TURRET_STATE_SPIN_DOWN:
        squaddie->turret_spin_speed =
            (s16)(squaddie->turret_spin_speed - (iDeltaTime * JFG_B15_TURRET_SPIN_ACCEL));
        if (squaddie->turret_spin_speed <= 0) {
            ClearMissionFields(1, 0);
            squaddie->turret_spin_speed = 0;
        }
        break;

    default:
        break;
    }

    squaddie->action_a8 = (s16)(squaddie->action_a8 + squaddie->turret_spin_speed);
}

void zombieFlobInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB15Object *obj = obj_raw;
    const JfgB15ZombieFlobSetup *setup = setup_raw;
    JfgB15ZombieFlobState *flob_state = obj->state_ptr;
    JfgB15FlobHitState *hit_state;

    obj->vel.x = 0.0f;
    obj->vel.y = 0.0f;
    obj->vel.z = 0.0f;
    obj->rot_x = setup->rot_x;
    obj->rot_y = setup->rot_y;
    obj->rot_z = (s16)mathRnd(0, 0xFFFF);
    obj->prev_pos.x = 0.0f;

    hitInitObjectHit(
        jfgB15ObjAsF32Ptr(obj),
        (s16)((s32)setup->hit_type << 8),
        1,
        2,
        0,
        0,
        0,
        JFG_B15_FLOB_HIT_SIZE,
        JFG_B15_FLOB_HIT_SIZE,
        JFG_B15_FLOB_HIT_MASS,
        JFG_B15_FLOB_HIT_BOUNCE,
        JFG_B15_FLOB_HIT_FLAGS
    );

    flob_state->life_timer = (s16)objTvTimes((s32)setup->duration_ticks * 6);
    flob_state->hit_type = setup->hit_type;
    flob_state->parent_obj = setup->parent_obj;
    flob_state->spin_speed = (s8)mathRnd(-0x80, 0x7F);
    flob_state->attached = 1U;
    flob_state->joint_idx = setup->joint_idx;

    hit_state = obj->hit_state;
    hit_state->flags_00 &= (u8)~JFG_B15_FLOB_HIT_FLAG_SETTLED;
}

void zombieFlobControl(OpaquePtr obj_raw, s32 delta_time) {
    JfgB15Object *obj = obj_raw;
    JfgB15ZombieFlobState *flob_state = obj->state_ptr;
    JfgB15FlobHitState *hit_state = obj->hit_state;

    runlinkSetDestructTimer(gMod153_zombieflobinit_data_1, 2, 2);

    if ((flob_state->life_timer > 0) && ((hit_state->flags_00 & JFG_B15_FLOB_HIT_FLAG_SETTLED) == 0U)) {
        f32 vx = obj->vel.x;
        f32 vz = obj->vel.z;

        flob_state->life_timer = (s16)(flob_state->life_timer - delta_time);
        obj->rot_x = (s16)(Arctanf(obj->vel.x, obj->vel.z) - 0x8000);
        obj->rot_y = (s16)Arctanf(obj->vel.y, sqrtf((vx * vx) + (vz * vz)));
        obj->rot_z = (s16)(obj->rot_z + ((s32)flob_state->spin_speed * JFG_B15_FLOB_SPIN_SCALE));

        if (flob_state->attached != 0U) {
            JfgB15Object *parent = flob_state->parent_obj;
            JfgB15ModelInst *model_inst = parent->model_insts[(s32)parent->lod_idx];

            obj->action_state_84 = 0;
            if (model_inst != NULL) {
                if (model_inst->anim_dirty != 0) {
                    SquaddieLightAndAnimate(parent);
                }
                obj->pos = model_inst->joint_positions[flob_state->joint_idx];
            }
        } else {
            u8 on_ground = hit_state->flags_00 & JFG_B15_FLOB_HIT_FLAG_ON_GROUND;

            if ((hit_state->impact_flag != 0U) && (on_ground == 0U)) {
                bloodSpurtAdd(
                    obj->pos.x,
                    obj->pos.y,
                    obj->pos.z,
                    -hit_state->hit_normal.x,
                    -hit_state->hit_normal.y,
                    -hit_state->hit_normal.z,
                    (s32)((*obj->light_level) * 255.0f),
                    1,
                    1.0f
                );
            }

            on_ground = hit_state->flags_00 & JFG_B15_FLOB_HIT_FLAG_ON_GROUND;
            if ((on_ground == 0U) && (hit_state->speed > JFG_B15_FLOB_SPEED_THRESHOLD)) {
                obj->action_state_84 = 1;
                partUpdateTriggers(obj_raw, delta_time);
            } else if ((on_ground != 0U) && ((hit_state->ground_y - obj->pos.y) > JFG_B15_FLOB_LIQUID_DEPTH_MIN)) {
                obj->action_state_84 = 8;
                partUpdateTriggers(obj_raw, delta_time);
            } else {
                obj->action_state_84 = 0;
            }
        }
    } else {
        s32 fade_step = delta_time * JFG_B15_FLOB_FADE_RATE;

        if (fade_step < (s32)obj->alpha) {
            obj->alpha = (u8)((s32)obj->alpha - fade_step);
        } else {
            objFreeObject(obj_raw);
        }
    }
}

s32 osRamTest4_6105(void) {
    if (JFG_CIC6105_RAM_TEST4_REG != JFG_CIC6105_RAM_TEST4_MAGIC) {
        return 0;
    }
    return 1;
}
