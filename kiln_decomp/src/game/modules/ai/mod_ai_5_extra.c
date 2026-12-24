/* Tail steps for squaddie weapon firing: SFX selection, projectile spawning, and shield attachment. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b17.h"

static void fireWeaponSelectSfxLow(JfgSquadsFireWeaponState *st) {
    u16 squad_type = jfgFireWeaponGetSquadType(st);

    if ((s32)squad_type >= 0x2B) {
        if ((s32)squad_type < 0x2E) {
            if (squad_type == 0x2DU) {
                jfgFireWeaponSetSoundDesc(st, 0xC5U, 1);
            } else {
                jfgFireWeaponSetSoundDesc(st, 0x0CU, 3);
            }
        } else {
            switch ((s32)squad_type) {
            case JFG_AI_SQUAD_TYPE_84:
            case JFG_AI_SQUAD_TYPE_95:
            case JFG_AI_SQUAD_TYPE_109:
            case JFG_AI_SQUAD_TYPE_140:
                jfgFireWeaponSetSoundDesc(st, 0x1D7U, 2);
                break;
            case JFG_AI_SQUAD_TYPE_131:
            case JFG_AI_SQUAD_TYPE_141:
                jfgFireWeaponSetSoundDesc(st, 0xC4U, 0);
                break;
            case JFG_AI_SQUAD_TYPE_153:
            case JFG_AI_SQUAD_TYPE_156:
                jfgFireWeaponSetSoundDesc(st, 0x115U, 2);
                break;
            default:
                jfgFireWeaponSetSoundDesc(st, 0x0CU, 3);
                break;
            }
        }
    } else if ((squad_type == 0x29U) || (squad_type == 0x2AU)) {
        jfgFireWeaponSetSoundDesc(st, 0xC4U, 0);
    } else {
        jfgFireWeaponSetSoundDesc(st, 0x0CU, 3);
    }

    jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_SND_DISPATCH);
}

static void fireWeaponSetupAndRegisterProj(JfgSquadsFireWeaponState *st) {
    Wave7ModsAiJfgAiObject *proj = jfgAiObjFromWordPtr(objSetupObject(jfgFireWeaponGetSetupPtr(st), 1));

    if (proj != NULL) {
        proj->def_3C = NULL;
        if ((proj->obj_type == JFG_AI_OBJ_TYPE_PROJ_9B) ||
            (proj->obj_type == JFG_AI_OBJ_TYPE_PROJ_A1)) {
            Wave7ModsAiJfgAiObject *squaddie = jfgAiGetCurrentSquaddie();

            jfgAiGetCurrentSquaddieState()->weapon_obj_A8 = proj;
            objRegisterDependancy(jfgAiObjToBytesPtr(proj), squaddie);
        }
    }

    jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_DONE);
}

static void fireWeaponLaunchWeaponA8(JfgSquadsFireWeaponState *st, f32 gravity, s32 clear_field_0c) {
    Wave7ModsAiJfgAiObject *proj = jfgAiGetCurrentSquaddieState()->weapon_obj_A8;

    if (proj != NULL) {
        JfgAiProjState *proj_state = proj->state;
        Vec3f muzzle_pos = jfgFireWeaponGetMuzzlePos(st);
        Vec3f target_pos = jfgFireWeaponGetTargetPos(st);
        f32 speed = jfgFireWeaponGetSpeed(st);

        if (clear_field_0c != 0) {
            proj_state->proj_state_0C = 0;
        } else {
            proj_state->proj_state_0D = 0;
        }

        proj->vel.x = 0.0f;
        proj->vel.y = 0.0f;
        proj->vel.z = -speed;
        proj->rot_x = jfgFireWeaponGetAimYaw(st);
        proj->rot_y = GetThrowElevation(
            muzzle_pos.x,
            muzzle_pos.y,
            muzzle_pos.z,
            target_pos.x,
            target_pos.y,
            target_pos.z,
            speed,
            gravity,
            0
        );
        proj->rot_z = (s16)mathRnd(0, 0xFFFF);
        mathOneFloatPY(&proj->rot_x, &proj->vel);
        jfgAiPlaySfxXYZ(JFG_AI_SFX_THROW, proj->pos.x, proj->pos.y, proj->pos.z, 4U, NULL);
    }

    jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_LOOP_END);
}

static void fireWeaponAttachShield(JfgSquadsFireWeaponState *st, s32 weapon_slot) {
    Wave7ModsAiJfgAiObject *squaddie = jfgAiGetCurrentSquaddie();
    Wave7ModsAiJfgAiObject *proj;

    squaddie->runtime_flags |= (u32)(weapon_slot + 4);
    jfgFireWeaponSetSetup15(st);
    proj = jfgAiObjFromWordPtr(objSetupObject(jfgFireWeaponGetSetup15Ptr(st), 1));

    if (proj != NULL) {
        JfgSquaddieState *squaddie_state = jfgAiGetCurrentSquaddieState();
        JfgAiProjState *proj_state = proj->state;

        proj->def_3C = NULL;
        proj->flags_06 |= JFG_AI_OBJ_FLAG06_ACTIVE;
        proj_state->owner_obj = jfgAiGetCurrentSquaddie();

        if (squaddie_state->weapon_obj_A8 != NULL) {
            objFreeObject(squaddie_state->weapon_obj_A8);
        }
        squaddie_state->weapon_obj_A8 = proj;

        hitInitObjectHit(
            jfgAiObjToF32Ptr(proj),
            4,
            1,
            4,
            0,
            0,
            0,
            32.0f,
            32.0f,
            -1.0f,
            1.0f,
            0x11U
        );
    }

    jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_LOOP_END);
}

static void fireWeaponDetachShield(JfgSquadsFireWeaponState *st, s32 weapon_slot) {
    JfgSquaddieState *squaddie_state = jfgAiGetCurrentSquaddieState();
    Wave7ModsAiJfgAiObject *squaddie;

    if (squaddie_state->weapon_obj_A8 != NULL) {
        objFreeObject(squaddie_state->weapon_obj_A8);
        squaddie_state->weapon_obj_A8 = NULL;
    }

    squaddie = jfgAiGetCurrentSquaddie();
    squaddie->runtime_flags &= ~(u32)(weapon_slot + 4);
    jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_LOOP_END);
}

static void fireWeaponThrowProjectile(
    JfgSquadsFireWeaponState *st,
    s32 weapon_slot,
    u32 weapon_type
) {
    if (jfgAiGetFreeRam() >= JFG_AI_FREE_RAM_WEAPON_MIN) {
        u8 squad_accuracy = jfgAiGetCurrentSquadronState()->accuracy;
        Vec3f muzzle_pos = jfgFireWeaponGetMuzzlePos(st);
        Vec3f target_pos = jfgFireWeaponGetTargetPos(st);
        f32 speed = jfgFireWeaponGetSpeed(st);
        s16 pitch_elev = GetThrowElevation(
            muzzle_pos.x,
            muzzle_pos.y,
            muzzle_pos.z,
            target_pos.x,
            target_pos.y + 20.0f,
            target_pos.z,
            speed,
            gMod003_squadstidyeventlist_data_29,
            0
        );
        s16 *setup_ptr = jfgFireWeaponSetSetupThrow(
            st,
            weapon_slot,
            weapon_type,
            squad_accuracy,
            pitch_elev,
            speed
        );
        Wave7ModsAiJfgAiObject *proj = jfgAiObjFromWordPtr(objSetupObject(setup_ptr, 1));

        if (proj != NULL) {
            JfgAiProjState *proj_state = proj->state;

            proj->def_3C = NULL;
            proj_state->proj_state_0C = 0;
            proj->vel.x = 0.0f;
            proj->vel.y = 0.0f;
            proj->vel.z = -speed;
            proj->rot_x = jfgFireWeaponGetAimYaw(st);
            proj->rot_y = GetThrowElevation(
                muzzle_pos.x,
                muzzle_pos.y,
                muzzle_pos.z,
                target_pos.x,
                target_pos.y,
                target_pos.z,
                speed,
                gMod003_squadstidyeventlist_data_30,
                0
            );
            proj->rot_z = (s16)mathRnd(0, 0xFFFF);
            mathOneFloatPY(&proj->rot_x, &proj->vel);
        }
    }

    jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_LOOP_END);
}

void squadsFireWeaponStepTail(
    s32 weapon_slot,
    u32 weapon_type,
    s16 aim_y_offset,
    JfgSquadsFireWeaponState *st
) {
    s32 step = jfgFireWeaponGetStep(st);

    (void)aim_y_offset;

    switch (step) {
    case JFG_FIRE_STEP_RESUME_SND:
    case JFG_FIRE_STEP_SFX_JOIN:
    case JFG_FIRE_STEP_SFX_DONE:
    case JFG_FIRE_STEP_SFX_EXIT:
        jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_SND_DISPATCH);
        break;

    case JFG_FIRE_STEP_SFX_LOW:
    case JFG_FIRE_STEP_SFX_MID:
        fireWeaponSelectSfxLow(st);
        break;

    case JFG_FIRE_STEP_SFX_29_2A: {
        u16 squad_type = jfgFireWeaponGetSquadType(st);

        if ((squad_type == 0x29U) || (squad_type == 0x2AU)) {
            jfgFireWeaponSetSoundDesc(st, 0xC4U, 0);
        } else {
            jfgFireWeaponSetSoundDesc(st, 0x0CU, 3);
        }
        jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_SND_DISPATCH);
        break;
    }

    case JFG_FIRE_STEP_SFX_CHECK_2A:
        if (jfgFireWeaponGetSquadType(st) == 0x2AU) {
            jfgFireWeaponSetSoundDesc(st, 0xC4U, 0);
        } else {
            jfgFireWeaponSetSoundDesc(st, 0x0CU, 3);
        }
        jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_SND_DISPATCH);
        break;

    case JFG_FIRE_STEP_SFX_41:
    case JFG_FIRE_STEP_SFX_C5:
        jfgFireWeaponSetSoundDesc(st, 0xC5U, 1);
        jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_SND_DISPATCH);
        break;

    case JFG_FIRE_STEP_SFX_115:
        jfgFireWeaponSetSoundDesc(st, 0x115U, 2);
        jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_SND_DISPATCH);
        break;

    case JFG_FIRE_STEP_SFX_1D7:
        jfgFireWeaponSetSoundDesc(st, 0x1D7U, 2);
        jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_SND_DISPATCH);
        break;

    case JFG_FIRE_STEP_SFX_C4_BRANCH:
    case JFG_FIRE_STEP_SFX_C4:
        jfgFireWeaponSetSoundDesc(st, 0xC4U, 0);
        jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_SND_DISPATCH);
        break;

    case JFG_FIRE_STEP_SFX_DEFAULT_BRANCH:
    case JFG_FIRE_STEP_SFX_0C:
        jfgFireWeaponSetSoundDesc(st, 0x0CU, 3);
        jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_SND_DISPATCH);
        break;

    case JFG_FIRE_STEP_WEAPON_72:
        if (jfgAiGetFreeRam() >= JFG_AI_FREE_RAM_WEAPON_MIN) {
            jfgFireWeaponSetSetup72(st, weapon_slot, jfgAiGetCurrentSquadronState()->accuracy);
            fireWeaponSetupAndRegisterProj(st);
        } else {
            jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_LOOP_END);
        }
        break;

    case JFG_FIRE_STEP_LAUNCH_A8_A:
        fireWeaponLaunchWeaponA8(st, gMod003_squadstidyeventlist_data_26, 0);
        break;

    case JFG_FIRE_STEP_ATTACH_SHIELD:
        fireWeaponAttachShield(st, weapon_slot);
        break;

    case JFG_FIRE_STEP_DETACH_SHIELD:
        fireWeaponDetachShield(st, weapon_slot);
        break;

    case JFG_FIRE_STEP_CHECK_SHIELD:
        if (jfgAiReadFirstByte(jfgAiGetCurrentSquaddieState()->weapon_obj_A8) != 0U) {
            jfgFireWeaponSetSetup38(st);
            fireWeaponSetupAndRegisterProj(st);
        } else {
            jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_LOOP_END);
        }
        break;

    case JFG_FIRE_STEP_WEAPON_38:
        jfgFireWeaponSetSetup38(st);
        fireWeaponSetupAndRegisterProj(st);
        break;

    case JFG_FIRE_STEP_RET_57:
        jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_LOOP_END);
        break;

    case JFG_FIRE_STEP_WEAPON_E2: {
        Vec3f muzzle_pos = jfgFireWeaponGetMuzzlePos(st);
        Vec3f target_pos = jfgFireWeaponGetTargetPos(st);
        f32 speed = jfgFireWeaponGetSpeed(st);
        s16 pitch_elev = GetThrowElevation(
            muzzle_pos.x,
            muzzle_pos.y,
            muzzle_pos.z,
            target_pos.x,
            target_pos.y,
            target_pos.z,
            speed,
            gMod003_squadstidyeventlist_data_27,
            0
        );

        jfgFireWeaponSetSetupE2(
            st,
            jfgAiGetCurrentSquadronState()->accuracy,
            pitch_elev,
            speed
        );
        fireWeaponSetupAndRegisterProj(st);
        break;
    }

    case JFG_FIRE_STEP_SPAWN_F4:
        if (jfgAiGetFreeRam() >= JFG_AI_FREE_RAM_WEAPON_MIN) {
            JfgSquaddieState *squaddie_state = jfgAiGetCurrentSquaddieState();

            if (squaddie_state->weapon_obj_AC == NULL) {
                s16 *setup_ptr = jfgFireWeaponSetSetupF4(
                    st,
                    jfgAiGetCurrentSquadronState()->accuracy
                );
                Wave7ModsAiJfgAiObject *proj = jfgAiObjFromWordPtr(objSetupObject(setup_ptr, 1));

                if (proj != NULL) {
                    proj->def_3C = NULL;
                    jfgAiGetCurrentSquaddieState()->weapon_obj_AC = proj;
                }
            }
        }
        jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_LOOP_END);
        break;

    case JFG_FIRE_STEP_WEAPON_A4:
        if (jfgAiGetFreeRam() >= JFG_AI_FREE_RAM_WEAPON_MIN) {
            jfgFireWeaponSetSetupA4(st, jfgAiGetCurrentSquadronState()->accuracy);
            fireWeaponSetupAndRegisterProj(st);
        } else {
            jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_LOOP_END);
        }
        break;

    case JFG_FIRE_STEP_WEAPON_233:
        if (jfgAiGetFreeRam() >= JFG_AI_FREE_RAM_WEAPON_MIN) {
            jfgFireWeaponSetSetup233(st, jfgAiGetCurrentSquadronState()->accuracy);
            fireWeaponSetupAndRegisterProj(st);
        } else {
            jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_LOOP_END);
        }
        break;

    case JFG_FIRE_STEP_WEAPON_234:
        if (jfgAiGetFreeRam() >= JFG_AI_FREE_RAM_WEAPON_MIN) {
            jfgFireWeaponSetSetup234(st, jfgAiGetCurrentSquadronState()->accuracy);
            fireWeaponSetupAndRegisterProj(st);
        } else {
            jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_LOOP_END);
        }
        break;

    case JFG_FIRE_STEP_WEAPON_235:
        if (jfgAiGetFreeRam() >= JFG_AI_FREE_RAM_WEAPON_MIN) {
            jfgFireWeaponSetSetup235(st, weapon_slot, jfgAiGetCurrentSquadronState()->accuracy);
            fireWeaponSetupAndRegisterProj(st);
        } else {
            jfgFireWeaponSetStep(st, JFG_FIRE_RETURN_LOOP_END);
        }
        break;

    case JFG_FIRE_STEP_LAUNCH_A8_B:
        fireWeaponLaunchWeaponA8(st, gMod003_squadstidyeventlist_data_28, 1);
        break;

    case JFG_FIRE_STEP_THROW_235_236:
        fireWeaponThrowProjectile(st, weapon_slot, weapon_type);
        break;

    case JFG_FIRE_STEP_SETUP_OBJ:
    case JFG_FIRE_STEP_SETUP_CHECK_TYPE:
    case JFG_FIRE_STEP_SETUP_DONE:
    case JFG_FIRE_STEP_SETUP_CHECK_A1:
    case JFG_FIRE_STEP_SETUP_TAIL:
    case JFG_FIRE_STEP_REGISTER_DEP:
        fireWeaponSetupAndRegisterProj(st);
        break;

    default:
        jfgFireWeaponSetStep(st, -1);
        break;
    }
}
