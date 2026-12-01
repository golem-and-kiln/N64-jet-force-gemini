/* Squaddie smart-facing and locomotion step dispatch (squadstidyeventlist_step_89). */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b20.h"

static s32 jfgShouldStopForAnimOrMode(
    const JfgB20AnimData *anim_data,
    const JfgB20SquaddieState *squaddie_state
) {
    u8 mode = squaddie_state->mode_0A;

    if (((anim_data->flags_04 & JFG_B20_ANIM_FLAG_ROT_LOCKED) != 0U) &&
        (jfgB20GetTargetDist() == 0.0f)) {
        return 1;
    }

    return (mode == JFG_B20_SQUADDIE_MODE_IDLE) ||
           (mode == JFG_B20_SQUADDIE_MODE_HOLD_6) ||
           (mode == JFG_B20_SQUADDIE_MODE_HOLD_7);
}

static void jfgStopSquaddieMotion(JfgB20SquadObj *squaddie) {
    jfgB20SetTargetYaw(squaddie->rot.x);
    squaddie->vel.x = 0.0f;
    squaddie->vel.z = 0.0f;
    squadstidyeventlist_step_48(squaddie);
}

static void jfgRunSquaddieWalkStep(void) {
    squadstidyeventlist_step_69();
    squadstidyeventlist_step_70();
    squadstidyeventlist_step_77();
    squadstidyeventlist_step_74();
    squadstidyeventlist_step_73(0.5f, 1.0f);
    squadstidyeventlist_step_82();
    squadstidyeventlist_step_75();
}

void squadstidyeventlist_step_89(void) {
    JfgB20SquadObj *squaddie = jfgB20SquaddieObj();
    JfgB20SquaddieState *squaddie_state = jfgB20SquaddieState();
    const JfgB20SquadronState *squadron_state = jfgB20SquadronState();
    const JfgB20AnimData *anim_data = jfgB20GetAnimData(squaddie);
    u8 mission_id = squaddie_state->mission_id_1A;

    if ((squadron_state->mode_32 == JFG_B20_SQUAD_MODE_SMART_FACER) &&
        ((mission_id == 0U) ||
         (mission_id == JFG_B20_MISSION_PATROL_POINT) ||
         (mission_id == JFG_B20_MISSION_HOLD))) {
        s16 target_yaw;
        s16 head_yaw;
        f32 max_fwd;
        f32 target_dist;
        f32 back_speed;

        if ((jfgShouldStopForAnimOrMode(anim_data, squaddie_state) != 0) ||
            (squaddie_state->flags_03 < 0)) {
            jfgStopSquaddieMotion(squaddie);
            return;
        }

        if ((jfgB20BaddyData()->flags_24 & JFG_B20_BADDY_FLAG_WALK_STEP) != 0U) {
            jfgRunSquaddieWalkStep();
            return;
        }

        target_yaw = jfgB20GetTargetYaw();
        head_yaw = (s16)(squaddie_state->head_yaw_0C -
                         (s16)mathDiffAngle((s32)squaddie->rot.x, (s32)target_yaw));
        if (head_yaw >= (JFG_B20_HEAD_YAW_LIMIT + 1)) {
            head_yaw = JFG_B20_HEAD_YAW_LIMIT;
        } else if (head_yaw < -JFG_B20_HEAD_YAW_LIMIT) {
            head_yaw = -JFG_B20_HEAD_YAW_LIMIT;
        }

        squaddie_state->head_yaw_0C = head_yaw;
        squaddie->rot.x = target_yaw;

        max_fwd = (f32)squadron_state->max_fwd_speed_24;
        target_dist = jfgB20GetTargetDist();
        back_speed = (target_dist < max_fwd)
                         ? -target_dist
                         : (f32)(-(s32)squadron_state->max_fwd_speed_24);

        squaddie->vel.x = Sinf((u32)(s32)squaddie->rot.x) * back_speed;
        squaddie->vel.z = Cosf((s32)squaddie->rot.x) * back_speed;
        squaddie_state->move_yaw_1C = (s16)Arctanf(squaddie->vel.x, squaddie->vel.z);
        squaddie_state->speed_20 = sqrtf(
            (squaddie->vel.x * squaddie->vel.x) + (squaddie->vel.z * squaddie->vel.z)
        );
        squaddie_state->turn_vel_4C = 0;

        squadstidyeventlist_step_74();
        squadstidyeventlist_step_73(gMod003_squadstidyeventlist_data_41, 1.0f);
        squadstidyeventlist_step_82();
        return;
    }

    if (jfgShouldStopForAnimOrMode(anim_data, squaddie_state) != 0) {
        jfgStopSquaddieMotion(squaddie);
        return;
    }

    jfgRunSquaddieWalkStep();
}
