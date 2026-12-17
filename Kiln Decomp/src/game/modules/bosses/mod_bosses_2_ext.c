/* Mantis boss pair phase scripting, action command dispatch, and landing impact effects. */

#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b01.h"

void mantismissilefree_step_2(void) {
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < 2; slot_idx++) {
        JfgMantisObj *mantis = jfgMantisGetPairObj(slot_idx);

        if (mantis != NULL) {
            JfgMantisState *state = mantis->state;

            state->script_idx_08 = 0U;
            state->script_ptr_04 = kMantisPhaseScripts[gMod067_mantismissilefree_data_2 + slot_idx];
            if (state->timer_0F == -1) {
                state->timer_0F = JFG_MANTIS_TIMER_REARM_FRAMES;
            }
        }
    }

    gMod067_mantismissilefree_data_2 += 2;
}

void mantismissilefree_step_3(s16 *obj_raw, OpaquePtr state_raw, s16 *cmd_raw) {
    JfgMantisObj *obj = jfgMantisObjFromS16(obj_raw);
    JfgMantisState *state = state_raw;
    s32 cmd_id = jfgMantisCmdFromS16Ptr(cmd_raw);

    switch (cmd_id) {
        case JFG_MANTIS_CMD_TIMED_IDLE_00:
            state->mode_01 = 0;
            state->timer_0F = JFG_MANTIS_TIMER_WAIT_FRAMES;
            objAnimSetMove(obj, 0, 0.0f);
            break;

        case JFG_MANTIS_CMD_ANIM_0F:
            state->mode_01 = 1;
            objAnimSetMove(obj, 0x0F, 0.0f);
            break;

        case JFG_MANTIS_CMD_PREP_B_C0_A:
            state->flags_0B |= JFG_MANTIS_FLAG_BIT_C0;
            state->mode_01 = 0x0A;
            objAnimSetMove(obj, 0x0A, 0.0f);
            break;

        case JFG_MANTIS_CMD_PREP_B_C0_B:
            state->flags_0B |= JFG_MANTIS_FLAG_BIT_C0;
            state->mode_01 = 0x0B;
            objAnimSetMove(obj, 0x0B, 0.0f);
            break;

        case JFG_MANTIS_CMD_TIMED_WAIT_02:
            state->mode_01 = 0x0C;
            state->timer_0F = JFG_MANTIS_TIMER_WAIT_FRAMES;
            objAnimSetMove(obj, 2, 0.0f);
            break;

        case JFG_MANTIS_CMD_ANIM_08:
            state->mode_01 = 0x0D;
            objAnimSetMove(obj, 8, 0.0f);
            break;

        case JFG_MANTIS_CMD_ANIM_09:
            state->mode_01 = 0x0E;
            objAnimSetMove(obj, 9, 0.0f);
            break;

        case JFG_MANTIS_CMD_PREP_C_C0:
            state->flags_0C |= JFG_MANTIS_FLAG_BIT_C0;
            state->mode_01 = 0x0F;
            objAnimSetMove(obj, 0x14, 0.0f);
            break;

        case JFG_MANTIS_CMD_ANIM_15:
            state->mode_01 = 0x10;
            objAnimSetMove(obj, 0x15, 0.0f);
            break;

        case JFG_MANTIS_CMD_SFX_1B7_ANIM_16:
            jfgMantisPlaySfxXYZ(JFG_MANTIS_SFX_A, obj->pos, JFG_MANTIS_SFX_PRIORITY, NULL);
            state->mode_01 = 0x11;
            objAnimSetMove(obj, 0x16, 0.0f);
            break;

        case JFG_MANTIS_CMD_SFX_1B8_ANIM_17:
            jfgMantisPlaySfxXYZ(JFG_MANTIS_SFX_B, obj->pos, JFG_MANTIS_SFX_PRIORITY, NULL);
            state->mode_01 = 0x12;
            objAnimSetMove(obj, 0x17, 0.0f);
            break;

        case JFG_MANTIS_CMD_SFX_1B7_ANIM_18:
            jfgMantisPlaySfxXYZ(JFG_MANTIS_SFX_A, obj->pos, JFG_MANTIS_SFX_PRIORITY, NULL);
            state->mode_01 = 0x13;
            objAnimSetMove(obj, 0x18, 0.0f);
            break;

        case JFG_MANTIS_CMD_IDLE_WAIT:
            state->mode_01 = 0;
            state->timer_0F = -1;
            objAnimSetMove(obj, 0, 0.0f);
            break;

        case JFG_MANTIS_CMD_PREP_E_C0_A:
            state->flags_0E |= JFG_MANTIS_FLAG_BIT_C0;
            state->mode_01 = 0x14;
            objAnimSetMove(obj, 0x0D, 0.0f);
            break;

        case JFG_MANTIS_CMD_PREP_E_C0_B:
            state->flags_0E |= JFG_MANTIS_FLAG_BIT_C0;
            state->mode_01 = 0x15;
            objAnimSetMove(obj, 0x0E, 0.0f);
            break;

        case JFG_MANTIS_CMD_POSE_19:
            state->mode_01 = 0x16;
            objAnimSetMove(obj, 0x19, 0.0f);
            break;

        case JFG_MANTIS_CMD_ROAR_LAND:
            jfgMantisPlaySfxXYZ(JFG_MANTIS_SFX_B, obj->pos, JFG_MANTIS_SFX_PRIORITY, NULL);
            state->mode_01 = 0x17;
            objAnimSetMove(obj, 7, 0.0f);
            break;

        default:
            mantisJump(obj_raw, state_raw, cmd_id);
            break;
    }
}

void mantismissilefree_step_4(s16 *obj_raw, OpaquePtr state_raw) {
    JfgMantisState *state = state_raw;
    const s8 *script = state->script_ptr_04;
    u8 idx = state->script_idx_08;
    s8 cmd = script[idx];

    if (cmd == JFG_MANTIS_CMD_LOOP_END) {
        idx = 0U;
        state->script_idx_08 = 0U;
        cmd = script[0];
        while (cmd != JFG_MANTIS_CMD_LOOP_START) {
            idx = (u8)(idx + 1U);
            state->script_idx_08 = idx;
            cmd = script[idx];
        }
    }

    if (cmd == JFG_MANTIS_CMD_LOOP_START) {
        idx = (u8)(idx + 1U);
        state->script_idx_08 = idx;
        cmd = state->script_ptr_04[idx];
    }

    if (state->skip_cmd_02 == cmd) {
        idx = (u8)(idx + 1U);
        state->script_idx_08 = idx;
        cmd = state->script_ptr_04[idx];
    }

    mantismissilefree_step_3(obj_raw, state_raw, jfgMantisCmdToS16Ptr((s32)cmd));
    state->script_idx_08 = (u8)(state->script_idx_08 + 1U);
}

void mantisLand(OpaquePtr obj_raw, s32 unused_param) {
    JfgMantisObj *obj = jfgMantisObjFromOpaque(obj_raw);
    JfgMantisLandSetup setup = { 0 };
    JfgMantisRingObj *ring_obj;
    f32 cam_dist;

    (void)unused_param;

    cam_dist = camDistance(obj->pos.x, obj->pos.y, obj->pos.z);
    if (cam_dist < JFG_MANTIS_LAND_SHAKE_DIST_MAX) {
        s32 shake_frames;

        if (cam_dist < JFG_MANTIS_LAND_SHAKE_DIST_NEAR) {
            shake_frames = JFG_MANTIS_LAND_SHAKE_MAX_FRAMES;
        } else {
            shake_frames = (s32)(
                ((JFG_MANTIS_LAND_SHAKE_DIST_MAX - cam_dist) * (f32)JFG_MANTIS_LAND_SHAKE_MAX_FRAMES) /
                JFG_MANTIS_LAND_SHAKE_DIST_SPAN
            );
        }
        camStartShake(0, 0.0f, 0.0f, JFG_MANTIS_LAND_SHAKE_AMP, shake_frames);
    }

    jfgMantisPlaySfxXYZ(JFG_MANTIS_SFX_LAND, obj->pos, JFG_MANTIS_SFX_PRIORITY, NULL);

    setup.type_id = JFG_MANTIS_LAND_RING_OBJ_TYPE;
    setup.pos_x = (s16)(s32)obj->pos.x;
    setup.pos_y = (s16)(s32)obj->pos.y;
    setup.pos_z = (s16)(s32)obj->pos.z;
    setup.rot_x = 0;
    setup.rot_y = JFG_MANTIS_LAND_RING_ROT_Y;
    setup.rot_z = JFG_MANTIS_LAND_RING_ROT_Z;
    setup.scale = 1.0f;

    ring_obj = jfgMantisSetupObject(&setup, 1);
    if (ring_obj != NULL) {
        ring_obj->def_3C = NULL;
    }
}
