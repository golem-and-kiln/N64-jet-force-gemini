/* Dog boss (Lupus-scale) idle selection, animation stepping, and floor collision helpers. */

#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b01.h"

s16 *dogbosscontrol_step_6(OpaquePtr ctrl_raw) {
    JfgBossCtrlState *ctrl = ctrl_raw;
    f32 side_speed = ctrl->side_speed_10;

    if (side_speed < 0.0f) {
        return NULL;
    }
    if (side_speed > 0.0f) {
        return NULL;
    }
    return jfgBossAnimIdToS16Ptr(JFG_DOG_ANIM_GROUP_IDLE);
}

void dogbosscontrol_step_7(s16 *obj_raw, s16 *ctrl_raw, s32 anim_group, s16 *blend_raw) {
    JfgBossObj *obj = jfgBossObjFromS16(obj_raw);
    u8 target_anim;

    (void)ctrl_raw;

    if (obj->anim_id_3B == JFG_BOSS_NO_ANIM_CHANGE) {
        return;
    }

    target_anim = kDogBossAnimTable[anim_group].with_gun;
    if ((s32)target_anim != (s32)obj->anim_id_3B) {
        objAnimSetMove(obj, (s8)target_anim, jfgBossF32FromS16Ptr(blend_raw));
    }
}

void dogbosscontrol_step_8(s16 *obj_raw, OpaquePtr ctrl_raw, f32 dt_frames) {
    JfgBossObj *obj = jfgBossObjFromS16(obj_raw);
    JfgBossCtrlState *ctrl = ctrl_raw;
    s8 cur_anim = obj->anim_id_3B;
    f32 anim_rate = kDogBossAnimRates[(s32)cur_anim];
    s32 next_anim_group = (s32)cur_anim;
    f32 start_frame = obj->anim_frame_28;
    f32 blend_frame = start_frame;
    f32 next_frame = (anim_rate * dt_frames) + start_frame;

    switch (cur_anim) {
        case JFG_DOG_ANIM_GROUP_IDLE:
            next_anim_group = jfgBossStep6AnimGroup(ctrl);
            if (ctrl->side_speed_10 != 0.0f) {
                blend_frame = JFG_BOSS_ANIM_BLEND_STRIDE;
            }
            break;

        case JFG_DOG_ANIM_GROUP_STRAFE:
            anim_rate *= ctrl->side_speed_10;
            next_anim_group = jfgBossStep6AnimGroup(ctrl);
            if (ctrl->side_speed_10 == 0.0f) {
                blend_frame = 0.0f;
            }
            break;

        case JFG_DOG_ANIM_GROUP_ACTION:
            if (next_frame >= 1.0f) {
                next_anim_group = jfgBossStep6AnimGroup(ctrl);
                blend_frame = 0.0f;
            }
            break;

        case JFG_DOG_ANIM_GROUP_FALL:
            if (next_frame > 1.0f) {
                anim_rate = (1.0f - start_frame) / dt_frames;
            }
            break;

        case JFG_DOG_ANIM_GROUP_LAND:
            if (next_frame > 1.0f) {
                anim_rate = (1.0f - start_frame) / dt_frames;
            }
            if (ctrl->jump_wait_56B == 0) {
                next_anim_group = jfgBossStep6AnimGroup(ctrl);
                blend_frame = 0.0f;
            }
            break;

        default:
            break;
    }

    objAnimDframe(obj, anim_rate, dt_frames);
    charAnimSoundTick(obj, start_frame, anim_rate);
    dogbosscontrol_step_7(obj_raw, jfgBossCtrlToS16Ptr(ctrl_raw), next_anim_group, jfgBossF32ToS16Ptr(blend_frame));
}

void dogbosscontrol_step_9(s16 *obj_raw, s16 *ctrl_raw, f32 dt_frames) {
    JfgBossObj *obj = jfgBossObjFromS16(obj_raw);
    JfgBossCtrlState *ctrl = jfgBossCtrlFromS16(ctrl_raw);
    f32 height_above_floor = 0.0f;

    if (jfgBossStepPhysicsAndFloor(
            obj,
            ctrl,
            dt_frames,
            gMod051_dogbosscontrol_data_11,
            &height_above_floor
        ) == FALSE) {
        return;
    }

    if (height_above_floor <= 0.0f) {
        u8 weapon_mode = ctrl->weapon_mode_568;

        if ((weapon_mode == JFG_BOSS_MODE_AIRBORNE) &&
            (obj->anim_id_3B == JFG_DOG_ANIM_GROUP_FALL)) {
            ctrl->jump_wait_56B = JFG_BOSS_LAND_WAIT_TICKS;
            dogbosscontrol_step_7(obj_raw, ctrl_raw, JFG_DOG_ANIM_GROUP_LAND, jfgBossF32ToS16Ptr(0.0f));
        } else if (weapon_mode != JFG_BOSS_MODE_GROUND) {
            dogbosscontrol_step_7(obj_raw, ctrl_raw, jfgBossStep6AnimGroup(ctrl), NULL);
        }

        if (ctrl->weapon_mode_568 != JFG_BOSS_MODE_LOCKED) {
            ctrl->weapon_mode_568 = JFG_BOSS_MODE_GROUND;
        }
        obj->vel_y = 0.0f;
        objMoveXYZ(obj, 0.0f, -height_above_floor, 0.0f);
    } else if ((obj->anim_id_3B == JFG_DOG_ANIM_GROUP_JUMP_LAUNCH) &&
               (obj->pos.y < ctrl->jump_start_y_57C)) {
        if (height_above_floor > JFG_BOSS_FALL_MIN_CLEARANCE) {
            dogbosscontrol_step_7(obj_raw, ctrl_raw, JFG_DOG_ANIM_GROUP_FALL, jfgBossF32ToS16Ptr(0.0f));
        }
    } else if (height_above_floor > JFG_BOSS_FALL_MIN_CLEARANCE) {
        u8 weapon_mode = ctrl->weapon_mode_568;

        if (weapon_mode != JFG_BOSS_MODE_AIRBORNE) {
            if (weapon_mode != JFG_BOSS_MODE_LOCKED) {
                ctrl->weapon_mode_568 = JFG_BOSS_MODE_AIRBORNE;
            }
            dogbosscontrol_step_7(obj_raw, ctrl_raw, JFG_DOG_ANIM_GROUP_FALL, jfgBossF32ToS16Ptr(0.0f));
        }
    }
}
