/* Squaddie terrain collision response, bounce physics, impact audio, and movement step. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b21.h"

static void jfgPlayCollisionImpactSfx(
    JfgSquadActorObj *squaddie,
    Wave7ModsAiJfgSquadUnitRuntime *runtime,
    f32 impact_speed
) {
    if (((runtime->flags_05 >> 1) & 0x07U) == 0U) {
        jfgSquadPlaySfxXYZ(
            JFG_SQUAD_SFX_COLLISION,
            &squaddie->pos,
            JFG_SQUAD_SFX_PRIORITY,
            &runtime->snd_handle_B8
        );

        runtime = jfgSquadCurrentRuntime();
        if (runtime->snd_handle_B8 != 0) {
            f32 vol_scale = impact_speed * gMod003_squadstidyeventlist_data_47;
            f32 vol_raw;
            s32 vol;

            if (vol_scale > 1.0f) {
                vol_scale = 1.0f;
            }
            vol_raw = 127.0f * vol_scale;
            vol = (s32)vol_raw;
            if (vol < 0) {
                vol = 0xFF;
            }
            jfgSquadSetSfxVolXYZ(runtime->snd_handle_B8, vol & 0xFF);
            runtime = jfgSquadCurrentRuntime();
        }
    }

    runtime->flags_05 |= JFG_SQUAD_FLAG05_HIT_SFX_MASK;
}

void squadstidyeventlist_step_95(void) {
    Wave7ModsAiJfgSquadUnitRuntime *runtime = jfgSquadCurrentRuntime();
    JfgSquadActorObj *squaddie;
    JfgSquadActorBounds *bounds;
    JfgSquadTrackHit hit_info;
    OpaquePtr hit_poly;
    JfgSquadBaddyData *baddy_data;
    f32 damping;

    if ((runtime->flags_00 & JFG_SQUAD_FLAG00_NO_COLLISION) != 0U) {
        return;
    }

    squaddie = jfgSquadCurrentActor();
    bounds = squaddie->def_40->bounds_50;

    runtime->prev_pos_2C.y += bounds->y_offset_0C;
    squaddie->pos.y += bounds->y_offset_0C;

    squaddie = jfgSquadCurrentActor();
    jfgSquadMakeTrackPolylist(
        &runtime->prev_pos_2C,
        &squaddie->pos,
        &squaddie->def_40->bounds_50->y_offset_0C,
        JFG_SQUAD_POLYLIST_FLAGS
    );

    squaddie = jfgSquadCurrentActor();
    bounds = squaddie->def_40->bounds_50;
    hit_poly = jfgSquadTrackGetIntersect(
        squaddie,
        &runtime->prev_pos_2C,
        &squaddie->pos,
        bounds->y_offset_0C,
        (u16)bounds->intersect_mask_10,
        &hit_info
    );

    runtime = jfgSquadCurrentRuntime();
    squaddie = jfgSquadCurrentActor();
    runtime->prev_pos_2C.y -= squaddie->def_40->bounds_50->y_offset_0C;
    squaddie->pos.y -= squaddie->def_40->bounds_50->y_offset_0C;

    runtime = jfgSquadCurrentRuntime();
    runtime->hit_flags_18 = hit_info.hit_flags;

    if (hit_poly != NULL) {
        if (runtime->mission_id_1A == JFG_SQUAD_MISSION_STATE_WAYPOINT) {
            if ((runtime->flags_02 & JFG_SQUAD_FLAG02_AIRBORNE_LOCK) != 0U) {
                runtime->anim_slot_4B = 0U;
                ClearMissionFields(2, 0);
                runtime = jfgSquadCurrentRuntime();
                runtime->flags_00 &= (u8)~JFG_SQUAD_FLAG00_NO_GRAVITY_BIT;
                runtime->flags_02 &= (u8)~JFG_SQUAD_FLAG02_AIRBORNE_LOCK;
            }
        } else {
            runtime->flags_00 &= (u8)~JFG_SQUAD_FLAG00_NO_GRAVITY_BIT;
        }
    } else {
        runtime->flags_00 |= JFG_SQUAD_FLAG00_NO_GRAVITY_BIT;
        if (runtime->mission_id_1A == JFG_SQUAD_MISSION_STATE_WAYPOINT) {
            runtime->flags_02 |= JFG_SQUAD_FLAG02_AIRBORNE_LOCK;
        }
    }

    squaddie = jfgSquadCurrentActor();
    runtime->prev_pos_2C = squaddie->pos;

    if (hit_poly != NULL) {
        f32 vel_mag = sqrtf(
            (squaddie->vel.x * squaddie->vel.x) +
            (squaddie->vel.y * squaddie->vel.y) +
            (squaddie->vel.z * squaddie->vel.z)
        );
        f32 bounce_speed = vel_mag;

        baddy_data = jfgSquadCurrentBaddyData();
        if (baddy_data->flags_27 < 0) {
            f32 two_dot;

            if (vel_mag != 0.0f) {
                f32 neg_mag = -vel_mag;

                squaddie->vel.x /= neg_mag;
                squaddie->vel.y /= neg_mag;
                squaddie->vel.z /= neg_mag;
            }

            bounce_speed = vel_mag * gMod003_squadstidyeventlist_data_46;
            two_dot = 2.0f * (
                (hit_info.normal.x * squaddie->vel.x) +
                (hit_info.normal.y * squaddie->vel.y) +
                (hit_info.normal.z * squaddie->vel.z)
            );
            squaddie->vel.x = ((hit_info.normal.x * two_dot) - squaddie->vel.x) * bounce_speed;
            squaddie->vel.y = ((hit_info.normal.y * two_dot) - squaddie->vel.y) * bounce_speed;
            squaddie->vel.z = ((hit_info.normal.z * two_dot) - squaddie->vel.z) * bounce_speed;
        } else {
            if ((runtime->hit_flags_18 & JFG_SQUAD_HIT_FLAG_SURFACE_MASK) != 0U) {
                squaddie->vel.y = 0.0f;
            } else {
                squaddie->vel.y = -squaddie->vel.y * 0.5f;
            }
            runtime->flags_00 &= (u8)~JFG_SQUAD_FLAG00_NO_GRAVITY_BIT;
        }

        jfgPlayCollisionImpactSfx(squaddie, runtime, bounce_speed);
    }

    baddy_data = jfgSquadCurrentBaddyData();
    runtime = jfgSquadCurrentRuntime();
    if (((baddy_data->flags_26 & JFG_BADDY_FLAG26_GRAVITY) != 0U) &&
        ((runtime->flags_02 & JFG_SQUAD_FLAG02_GRAVITY_SKIP) == 0U)) {
        squaddie = jfgSquadCurrentActor();
        squaddie->vel.y -= 1.0f;
    }

    squaddie = jfgSquadCurrentActor();
    damping = gMod003_squadstidyeventlist_data_48;
    squaddie->vel.x *= damping;
    squaddie->vel.y *= damping;
    squaddie->vel.z *= damping;

    objMoveXYZ(squaddie, squaddie->vel.x, squaddie->vel.y, squaddie->vel.z);
}

void squadstidyeventlist_step_96(OpaquePtr squaddie_raw) {
    JfgSquadActorObj *squaddie = squaddie_raw;
    Wave7ModsAiJfgSquadUnitRuntime *runtime = jfgSquadCurrentRuntime();
    Wave7ModsAiJfgSquadBaddyCtrl *ctrl;
    JfgSquadActorObj *muzzle_obj;

    if (((runtime->flags_02 & JFG_SQUAD_FLAG02_INACTIVE_GUARD) != 0U) &&
        ((runtime->flags_03 & JFG_SQUAD_FLAG03_ACTIVE_OVERRIDE) == 0U)) {
        return;
    }

    ctrl = jfgSquadCurrentCtrl();
    if (ctrl->baddy_type_2C == JFG_BADDY_TYPE_SLUG_BOSS) {
        SlugBossMover(squaddie_raw, jfgSquadGetFrameTimeScale());
        return;
    }

    if (((ctrl->flags_28 & JFG_SQUADRON_FLAG28_MOVING_MASK) != 0U) ||
        ((runtime->flags_01 & JFG_SQUAD_FLAG01_FORCE_MOVE) != 0U)) {
        squadstidyeventlist_step_95();
        squadstidyeventlist_step_48(squaddie_raw);
    } else {
        runtime->prev_pos_2C = squaddie->pos;
        objMoveXYZ(squaddie_raw, squaddie->vel.x, squaddie->vel.y, squaddie->vel.z);
    }

    runtime = jfgSquadCurrentRuntime();
    muzzle_obj = runtime->muzzle_obj_B4;
    if (muzzle_obj != NULL) {
        muzzle_obj->pos = squaddie->pos;
        muzzle_obj->block_id = squaddie->block_id;
    }
}
