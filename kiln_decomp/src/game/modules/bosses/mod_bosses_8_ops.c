/* Jet Force Gemini modules/bosses module (mod_bosses_8_ops): implements BTSBSlugBoss phase and part state machine. */

#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b16.h"

static void slugBossInitPhaseCtrl(
    Wave6aModsBossesJfgSlugBossObj *boss_obj,
    Wave6aModsBossesJfgSlugBossStateV2 *state,
    JfgSlugBossPhaseCtrl **phase_ctrl_out
) {
    s32 list_start = 0;
    s32 list_end = 0;
    BytePtr *obj_list = objGetObjList(&list_start, &list_end);
    JfgSlugBossPhaseCtrl *phase_ctrl = jfgSlugPhaseCtrlGlobal();
    Wave6aModsBossesJfgSlugBossMesh *mesh = boss_obj->mesh;
    s32 part_idx;
    s32 obj_idx;

    gMod149_maggotbombinit_bss_5 = 0;
    gMod149_maggotbombinit_bss_4 = 0;
    state->phase_ctrl = phase_ctrl;
    phase_ctrl->phase = JFG_SLUG_INIT_PHASE;
    phase_ctrl->attack_step = 0;
    phase_ctrl->move_speed = JFG_SLUG_INIT_MOVE_SPEED;
    *phase_ctrl_out = phase_ctrl;

    for (part_idx = (s32)mesh->part_count - 1; part_idx >= 0; part_idx--) {
        mesh->parts[part_idx].flash_timer = 0;
        mesh->parts[part_idx].flags |= JFG_SLUG_PART_FLAG_ACTIVE;
    }

    for (obj_idx = list_start; obj_idx < list_end; obj_idx++) {
        Wave6aModsBossesJfgSlugBossObj *candidate = jfgSlugObjFromBytes(obj_list[obj_idx]);
        if (candidate->obj_type == JFG_SLUG_TRIGGER_OBJ_TYPE) {
            gMod149_maggotbombinit_bss_3 = candidate;
            break;
        }
    }
}

static u16 slugBossUpdatePhaseDamage(
    Wave6aModsBossesJfgSlugBossObj *boss_obj,
    Wave6aModsBossesJfgSlugBossStateV2 *state,
    JfgSlugBossPhaseCtrl *phase_ctrl
) {
    Wave6aModsBossesJfgSlugBossMeshPart *parts = boss_obj->mesh->parts;
    u16 active_flags = state->active_flags;

    switch ((s32)(phase_ctrl->phase & JFG_SLUG_PHASE_MASK)) {
    case JFG_SLUG_PHASE_1:
        if (!(active_flags & JFG_SLUG_FLAG_EYE_L_BROKEN) &&
            (parts[JFG_SLUG_PART_EYE_R].damage >= JFG_SLUG_EYE_DAMAGE_THRESHOLD)) {
            state->pending_flags |= JFG_SLUG_FLAG_EYE_L_BROKEN;
            parts[JFG_SLUG_PART_EYE_R].flags |= JFG_SLUG_PART_FLAG_DESTROYED;
            jfgSlugEnsureNotTargetted(boss_obj);
            active_flags = state->active_flags;
        }
        if (!(active_flags & JFG_SLUG_FLAG_EYE_R_BROKEN) &&
            (parts[JFG_SLUG_PART_EYE_L].damage >= JFG_SLUG_EYE_DAMAGE_THRESHOLD)) {
            state->pending_flags |= JFG_SLUG_FLAG_EYE_R_BROKEN;
            parts[JFG_SLUG_PART_EYE_L].flags |= JFG_SLUG_PART_FLAG_DESTROYED;
            jfgSlugEnsureNotTargetted(boss_obj);
            active_flags = state->active_flags;
        }
        break;
    case JFG_SLUG_PHASE_2:
        if (!(active_flags & JFG_SLUG_FLAG_SHELL_BROKEN) &&
            (parts[JFG_SLUG_PART_SHELL].damage >= JFG_SLUG_SHELL_DAMAGE_THRESHOLD)) {
            jfgSlugEnsureNotTargetted(boss_obj);
            parts[JFG_SLUG_PART_SHELL].flags |= JFG_SLUG_PART_FLAG_DESTROYED;
            parts[JFG_SLUG_PART_SHELL].flash_timer = 0;
            state->pending_flags |= JFG_SLUG_FLAG_SHELL_BROKEN;
            state->boss_flag_4B = 0;
            state->flags_02 |= JFG_SLUG_STATE_FLAG_SHELL_DEAD;
            TryToSetAnimByIndex(JFG_SLUG_ANIM_GROUP_SHELL, JFG_SLUG_ANIM_SHELL_BREAK);
            active_flags = state->active_flags;
        }
        break;
    case JFG_SLUG_PHASE_3:
        if (!(active_flags & JFG_SLUG_FLAG_CLAW_D_BROKEN) &&
            (parts[JFG_SLUG_PART_CLAW_D].damage >= JFG_SLUG_CLAW_DAMAGE_THRESHOLD)) {
            state->pending_flags |= JFG_SLUG_FLAG_CLAW_D_BROKEN;
            parts[JFG_SLUG_PART_CLAW_D].flags |= JFG_SLUG_PART_FLAG_DESTROYED;
            active_flags = state->active_flags;
        }
        if (!(active_flags & JFG_SLUG_FLAG_CLAW_B_BROKEN) &&
            (parts[JFG_SLUG_PART_CLAW_B].damage >= JFG_SLUG_CLAW_DAMAGE_THRESHOLD)) {
            state->pending_flags |= JFG_SLUG_FLAG_CLAW_B_BROKEN;
            parts[JFG_SLUG_PART_CLAW_B].flags |= JFG_SLUG_PART_FLAG_DESTROYED;
            active_flags = state->active_flags;
        }
        if (!(active_flags & JFG_SLUG_FLAG_CLAW_C_BROKEN) &&
            (parts[JFG_SLUG_PART_CLAW_C].damage >= JFG_SLUG_CLAW_DAMAGE_THRESHOLD)) {
            state->pending_flags |= JFG_SLUG_FLAG_CLAW_C_BROKEN;
            parts[JFG_SLUG_PART_CLAW_C].flags |= JFG_SLUG_PART_FLAG_DESTROYED;
            active_flags = state->active_flags;
        }
        if (!(active_flags & JFG_SLUG_FLAG_CLAW_A_BROKEN) &&
            (parts[JFG_SLUG_PART_CLAW_A].damage >= JFG_SLUG_CLAW_DAMAGE_THRESHOLD)) {
            state->pending_flags |= JFG_SLUG_FLAG_CLAW_A_BROKEN;
            parts[JFG_SLUG_PART_CLAW_A].flags |= JFG_SLUG_PART_FLAG_DESTROYED;
            active_flags = state->active_flags;
        }
        break;
    case JFG_SLUG_PHASE_4:
        if (!(active_flags & JFG_SLUG_FLAG_CORE_BROKEN) &&
            (parts[JFG_SLUG_PART_CORE].damage >= JFG_SLUG_CORE_DAMAGE_THRESHOLD)) {
            state->pending_flags |= JFG_SLUG_FLAG_CORE_BROKEN;
            parts[JFG_SLUG_PART_CORE].flags |= JFG_SLUG_PART_FLAG_DESTROYED;
            phase_ctrl->phase = JFG_SLUG_PHASE_5;
            squadsChangeLevel(JFG_SLUG_LEVEL_WARP_ID, objTvTimes(JFG_SLUG_LEVEL_WARP_DELAY));
            active_flags = state->active_flags;
        }
        break;
    default:
        break;
    }

    return active_flags;
}

static s32 slugBossSelectPhase1Anim(Wave6aModsBossesJfgSlugBossStateV2 *state, JfgSlugBossPhaseCtrl *phase_ctrl) {
    s32 anim_index = JFG_SLUG_ANIM_SHELL_BREAK;
    u8 attack_step = phase_ctrl->attack_step;

    if (attack_step >= JFG_SLUG_STEP_COUNT) {
        phase_ctrl->attack_step = 0;
        attack_step = 0;
    }

    switch ((JfgSlugBossAttackStep)attack_step) {
    case JFG_SLUG_STEP_2:
        phase_ctrl->sub_flag = 1;
        /* fall through */
    case JFG_SLUG_STEP_0:
        anim_index = (state->active_flags & JFG_SLUG_FLAG_EYE_L_BROKEN) ? 1 : 2;
        break;
    case JFG_SLUG_STEP_3:
        phase_ctrl->sub_flag = 1;
        /* fall through */
    case JFG_SLUG_STEP_1:
        anim_index = (state->active_flags & JFG_SLUG_FLAG_EYE_R_BROKEN) ? 2 : 1;
        break;
    case JFG_SLUG_STEP_5:
        phase_ctrl->sub_flag = 1;
        /* fall through */
    case JFG_SLUG_STEP_4:
        if (state->active_flags & JFG_SLUG_FLAG_EYE_R_BROKEN) {
            anim_index = 2;
        } else if (state->active_flags & JFG_SLUG_FLAG_EYE_L_BROKEN) {
            anim_index = 1;
        } else {
            anim_index = 3;
        }
        break;
    default:
        break;
    }

    return anim_index;
}

static s32 slugBossSelectPhase23Anim(Wave6aModsBossesJfgSlugBossStateV2 *state) {
    u16 active_flags = state->active_flags;

    if (gMod149_maggotbombinit_bss_2 != 0) {
        if (!(active_flags & JFG_SLUG_FLAG_CLAW_D_BROKEN) ||
            !(active_flags & JFG_SLUG_FLAG_CLAW_C_BROKEN)) {
            return 5;
        }
        return 4;
    }

    if (!(active_flags & JFG_SLUG_FLAG_CLAW_B_BROKEN) ||
        !(active_flags & JFG_SLUG_FLAG_CLAW_A_BROKEN)) {
        return 4;
    }
    return 5;
}

void BTSBSlugBoss(OpaquePtr obj_raw) {
    Wave6aModsBossesJfgSlugBossObj *boss_obj = obj_raw;
    Wave6aModsBossesJfgSlugBossStateV2 *state = boss_obj->state;
    JfgSlugBossChildState *child_state = state->child_obj->state;
    Wave6aModsBossesJfgSlugBossObj *closest_player = jfgSlugGetClosestPlayer();
    JfgSlugBossPhaseCtrl *phase_ctrl = state->phase_ctrl;
    Wave6aModsBossesJfgSlugBossMeshPart *parts;
    u16 active_flags;
    s32 runtime_flags;
    s32 anim_index;
    u8 phase;

    if (phase_ctrl == NULL) {
        slugBossInitPhaseCtrl(boss_obj, state, &phase_ctrl);
    }

    state->target_player = closest_player;
    state->target_yaw = (s16)(Arctanf(
        boss_obj->pos.x - closest_player->pos.x,
        boss_obj->pos.z - closest_player->pos.z
    ) - boss_obj->rot_x);
    state->yaw = state->target_yaw;
    boss_obj->rot_x = (s16)-JFG_SLUG_HALF_TURN;
    boss_obj->mesh->anim_param = child_state->mesh_param;

    active_flags = slugBossUpdatePhaseDamage(boss_obj, state, phase_ctrl);
    parts = boss_obj->mesh->parts;

    if ((active_flags & JFG_SLUG_FLAG_CLAW_D_BROKEN) &&
        (active_flags & JFG_SLUG_FLAG_CLAW_B_BROKEN) &&
        (active_flags & JFG_SLUG_FLAG_CLAW_C_BROKEN) &&
        (active_flags & JFG_SLUG_FLAG_CLAW_A_BROKEN)) {
        if (parts[JFG_SLUG_PART_BODY_A].flags & JFG_SLUG_PART_FLAG_ACTIVE) {
            parts[JFG_SLUG_PART_BODY_A].flags &= (u8)~JFG_SLUG_PART_FLAG_ACTIVE;
            parts[JFG_SLUG_PART_BODY_A].flash_timer = JFG_SLUG_PART_FLASH_TIMER;
            parts[JFG_SLUG_PART_CORE].flags &= (u8)~JFG_SLUG_PART_FLAG_ACTIVE;
            parts[JFG_SLUG_PART_CORE].flash_timer = JFG_SLUG_PART_FLASH_TIMER;
            state->flash_flags |= JFG_SLUG_FLASH_FLAG_CORE;
            objSetFlashPartColour(
                JFG_SLUG_FLASH_COLOR_WHITE,
                JFG_SLUG_FLASH_COLOR_WHITE,
                JFG_SLUG_FLASH_COLOR_WHITE,
                JFG_SLUG_FLASH_PARTS_ONE
            );
        }
    }

    runtime_flags = boss_obj->runtime_flags;
    if (runtime_flags & JFG_SLUG_RUNTIME_FLAG_EYE_R) {
        if (state->active_flags & JFG_SLUG_FLAG_EYE_R_BROKEN) {
            runtime_flags &= ~JFG_SLUG_RUNTIME_FLAG_EYE_R;
            boss_obj->runtime_flags = runtime_flags;
        }
    }
    if (runtime_flags & JFG_SLUG_RUNTIME_FLAG_EYE_L) {
        if (state->active_flags & JFG_SLUG_FLAG_EYE_L_BROKEN) {
            boss_obj->runtime_flags = runtime_flags & ~JFG_SLUG_RUNTIME_FLAG_EYE_L;
        }
    }

    if ((child_state->mode != JFG_SLUG_CHILD_MODE_ACTIVE) ||
        (state->counter_4A != 0) ||
        (state->status == JFG_SLUG_STATUS_LOCKED)) {
        return;
    }

    if (phase_ctrl->phase == JFG_SLUG_PHASE_4) {
        return;
    }

    if (TryToSetMission(JFG_SLUG_MISSION_ID, JFG_SLUG_MISSION_STEP, 0, 0, 0) == 0) {
        return;
    }

    phase = phase_ctrl->phase;
    anim_index = JFG_SLUG_ANIM_SHELL_BREAK;

    if (phase & JFG_SLUG_PHASE_INTRO_FLAG) {
        anim_index = JFG_SLUG_ANIM_INTRO_ALT;
    } else {
        phase_ctrl->sub_flag = 0;
        switch ((JfgSlugBossPhase)phase) {
        case JFG_SLUG_PHASE_1:
            if ((state->active_flags & JFG_SLUG_FLAG_EYE_R_BROKEN) &&
                (state->active_flags & JFG_SLUG_FLAG_EYE_L_BROKEN)) {
                phase = JFG_SLUG_PHASE_2;
                phase_ctrl->phase = phase;
            }
            break;
        case JFG_SLUG_PHASE_2:
            if (state->active_flags & JFG_SLUG_FLAG_SHELL_BROKEN) {
                phase = JFG_SLUG_PHASE_3;
                phase_ctrl->phase = phase;
            }
            break;
        case JFG_SLUG_PHASE_3:
            if ((state->active_flags & JFG_SLUG_FLAG_CLAW_A_BROKEN) &&
                (state->active_flags & JFG_SLUG_FLAG_CLAW_C_BROKEN) &&
                (state->active_flags & JFG_SLUG_FLAG_CLAW_B_BROKEN) &&
                (state->active_flags & JFG_SLUG_FLAG_CLAW_D_BROKEN)) {
                phase = JFG_SLUG_PHASE_4;
                phase_ctrl->phase = phase;
            }
            break;
        default:
            break;
        }

        switch ((JfgSlugBossPhase)phase) {
        case JFG_SLUG_PHASE_1:
            anim_index = slugBossSelectPhase1Anim(state, phase_ctrl);
            break;
        case JFG_SLUG_PHASE_2:
        case JFG_SLUG_PHASE_3:
            anim_index = slugBossSelectPhase23Anim(state);
            break;
        case JFG_SLUG_PHASE_5:
            anim_index = JFG_SLUG_ANIM_PHASE_FINAL;
            break;
        default:
            break;
        }
    }

    TryToSetAnimByIndex(JFG_SLUG_ANIM_GROUP_MAIN, anim_index);
    state->anim_state = JFG_SLUG_POST_ANIM_STATE;
}
