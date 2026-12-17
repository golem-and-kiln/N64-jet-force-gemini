/* Vela/Lupus magic ability controller, fog fader, and orbital cut camera (mod_029_girlmagicfog). */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b02.h"

void girlUpdateMagic(OpaquePtr girl_obj_raw, OpaquePtr girl_state_raw, s32 delta_frames) {
    JfgGirlMagicObj *girl_obj = girl_obj_raw;
    JfgGirlMagicPlayerState *girl_state = girl_state_raw;
    JfgGirlMagicObj *magic_obj;
    JfgGirlMagicObj *target;
    s32 timer;

    runlinkSetDestructTimer(gMod029_girlmagicfog_data_1, 2, 2);

    switch (girl_state->magic_state) {
    case JFG_GIRL_MAGIC_START:
        if (girl_state->disable_magic != 0U) {
            girl_state->magic_state = JFG_GIRL_MAGIC_IDLE;
            break;
        }
        if (girl_state->move_timer == 0.0f) {
            JfgGirlMagicObjSetup setup;

            girlMagicFadeFog(1.0f, JFG_GIRL_MAGIC_FOG_FADE_SEC);
            girlMagicCameraInit(girl_obj_raw);
            girl_state->magic_state = JFG_GIRL_MAGIC_CHARGE;
            gMod029_girlmagicfog_bss_24 = JFG_GIRL_MAGIC_CHARGE_FRAMES;

            setup.type_id = JFG_GIRL_MAGIC_EFFECT_TYPE;
            setup.reserved_02 = 0;
            setup.pos_x = 0;
            setup.pos_y = 0;
            setup.pos_z = 0;
            setup.param_0A = 0;
            setup.param_0B = JFG_GIRL_MAGIC_EFFECT_PARAM_B;
            setup.param_0C = 0;
            setup.param_0D = 0;

            magic_obj = jfgGirlSetupMagicObj(&setup, 1);
            gMod029_girlmagicfog_bss_4 = magic_obj;
            if (magic_obj != NULL) {
                magic_obj->owner_obj_3C = 0;
                magic_obj->flags_06 |= JFG_GIRL_MAGIC_FLAG_HIDDEN;
            }
        }
        break;

    case JFG_GIRL_MAGIC_CHARGE:
        gMod029_girlmagicfog_bss_24 -= delta_frames;
        if (gMod029_girlmagicfog_bss_24 <= 0) {
            girl_state->magic_state = JFG_GIRL_MAGIC_SEARCH;
        }
        break;

    case JFG_GIRL_MAGIC_SEARCH: {
        s32 idx = 0;
        s32 count = 0;
        JfgGirlMagicObj * const *obj_list = jfgGirlObjList(&idx, &count);

        target = NULL;
        while (idx < count) {
            JfgGirlMagicObj *cand = obj_list[idx++];
            f32 dx;
            f32 dy;
            f32 dz;
            BytePtr track_heights = NULL;
            BytePtr hit_heights = NULL;

            if (cand->obj_type != JFG_GIRL_MAGIC_ENEMY_TYPE) {
                continue;
            }
            if ((cand->hitbox == NULL) || (cand->hitbox->hp <= 0)) {
                continue;
            }
            if (squadsIsTribal(cand->model_id) != 0) {
                continue;
            }

            dx = girl_obj->pos.x - cand->pos.x;
            dy = girl_obj->pos.y - cand->pos.y;
            dz = girl_obj->pos.z - cand->pos.z;
            if (((dx * dx) + (dy * dy) + (dz * dz)) >= gMod029_girlmagicfog_data_8) {
                continue;
            }

            if ((trackGetHeights(cand->pos.x, cand->pos.z, JFG_GIRL_MAGIC_HEIGHT_MASK, &track_heights) != 0) &&
                (cand->pos.y < jfgGirlHeightAt(track_heights))) {
                continue;
            }
            if ((hitGetHeights(cand->pos.x, cand->pos.z, JFG_GIRL_MAGIC_HEIGHT_MASK, &hit_heights) != 0) &&
                (cand->pos.y < jfgGirlHeightAt(hit_heights))) {
                continue;
            }

            target = cand;
            break;
        }

        gMod029_girlmagicfog_bss_3 = target;
        if (target == NULL) {
            girl_state->magic_state = JFG_GIRL_MAGIC_FINISH;
            gMod029_girlmagicfog_bss_2 = JFG_GIRL_MAGIC_FINISH_FRAMES;
            girlMagicFadeFog(0.0f, JFG_GIRL_MAGIC_FOG_FADE_SEC);
        } else {
            f32 sky_y = target->pos.y + JFG_GIRL_MAGIC_SKY_OFFSET_Y;

            jfgGirlSetTargetX(target->pos.x);
            jfgGirlSetTargetY(sky_y);
            jfgGirlSetTargetZ(target->pos.z);

            magic_obj = gMod029_girlmagicfog_bss_4;
            if (magic_obj != NULL) {
                objMoveXYZ(
                    magic_obj,
                    target->pos.x - magic_obj->pos.x,
                    sky_y - magic_obj->pos.y,
                    target->pos.z - magic_obj->pos.z
                );
                magic_obj->flags_06 &= (s16)~JFG_GIRL_MAGIC_FLAG_HIDDEN;
            }

            girl_state->magic_state = JFG_GIRL_MAGIC_STRIKE;
            gMod029_girlmagicfog_bss_1 = JFG_GIRL_MAGIC_STRIKE_FRAMES;
            girlMagicCutCamera(
                target->pos.x,
                target->pos.y,
                target->pos.z,
                JFG_GIRL_MAGIC_CUT_DIST,
                JFG_GIRL_MAGIC_CUT_HEIGHT,
                (s16)mathRnd(0, JFG_GIRL_MAGIC_RAND_MAX),
                JFG_GIRL_MAGIC_CUT_DURATION_SEC
            );
            amSndPlay(JFG_GIRL_MAGIC_SFX_CAST, NULL);
        }
        break;
    }

    case JFG_GIRL_MAGIC_STRIKE:
        timer = gMod029_girlmagicfog_bss_1;
        if (timer != 0) {
            timer -= delta_frames;
            if (timer < 0) {
                timer = 0;
            }
            gMod029_girlmagicfog_bss_1 = timer;

            magic_obj = gMod029_girlmagicfog_bss_4;
            if (magic_obj != NULL) {
                f32 t = (f32)timer / JFG_GIRL_MAGIC_STRIKE_DIVISOR;
                f32 dest_x;
                f32 dest_y;
                f32 dest_z;

                target = gMod029_girlmagicfog_bss_3;
                dest_x = target->pos.x + ((jfgGirlGetTargetX() - target->pos.x) * t);
                dest_y = target->pos.y + ((jfgGirlGetTargetY() - target->pos.y) * t);
                dest_z = target->pos.z + ((jfgGirlGetTargetZ() - target->pos.z) * t);

                objMoveXYZ(
                    magic_obj,
                    dest_x - magic_obj->pos.x,
                    dest_y - magic_obj->pos.y,
                    dest_z - magic_obj->pos.z
                );
                magic_obj->runtime_flags = 1;
                partUpdateTriggers(magic_obj, delta_frames);
                timer = gMod029_girlmagicfog_bss_1;
            }

            if (timer == 0) {
                target = gMod029_girlmagicfog_bss_3;
                target->hitbox->hp = (s16)(target->hitbox->hp - JFG_GIRL_MAGIC_DAMAGE);
                target->hitbox->hit_timer = 0;
                jfgGirlExplosionStart(
                    JFG_GIRL_MAGIC_EXPLOSION_TYPE,
                    (s16)target->pos.x,
                    (s16)(target->pos.y + JFG_GIRL_MAGIC_HIT_OFFSET_Y),
                    (s16)target->pos.z,
                    JFG_GIRL_MAGIC_EXPLOSION_BLAST,
                    girl_obj_raw
                );
                amSndPlayXYZ(
                    JFG_GIRL_MAGIC_SFX_HIT,
                    jfgAiFloatBits(target->pos.x),
                    target->pos.y,
                    jfgAiFloatBits(target->pos.z),
                    JFG_GIRL_MAGIC_SND_FLAGS,
                    NULL
                );
                gMod029_girlmagicfog_bss_2 = JFG_GIRL_MAGIC_COOLDOWN_FRAMES;

                magic_obj = gMod029_girlmagicfog_bss_4;
                if (magic_obj != NULL) {
                    magic_obj->flags_06 |= JFG_GIRL_MAGIC_FLAG_HIDDEN;
                }
            }
        } else {
            gMod029_girlmagicfog_bss_2 -= delta_frames;
            if (gMod029_girlmagicfog_bss_2 <= 0) {
                girl_state->magic_state = JFG_GIRL_MAGIC_SEARCH;
            }
        }
        break;

    case JFG_GIRL_MAGIC_FINISH:
        gMod029_girlmagicfog_bss_2 -= delta_frames;
        if (gMod029_girlmagicfog_bss_2 <= 0) {
            girl_state->magic_state = JFG_GIRL_MAGIC_IDLE;
            if (gMod029_girlmagicfog_bss_4 != NULL) {
                objFreeObject(gMod029_girlmagicfog_bss_4);
            }
        }
        break;

    default:
        break;
    }

    girlMagicUpdateFog(delta_frames);
}

void girlMagicCameraInit(OpaquePtr girl_obj_raw) {
    JfgGirlMagicObj *girl_obj = girl_obj_raw;
    JfgGirlMagicObj *cam_obj = jfgGirlCamListObj();
    f32 center_x = girl_obj->pos.x;
    f32 center_z = girl_obj->pos.z;
    f32 dx;
    f32 dz;

    jfgGirlSetCamCenterX(center_x);
    gMod029_girlmagicfog_bss_9 = girl_obj->pos.y + JFG_GIRL_MAGIC_CAM_HEIGHT_OFF;
    jfgGirlSetCamCenterZ(center_z);

    dx = cam_obj->pos.x - center_x;
    dz = cam_obj->pos.z - center_z;
    jfgGirlSetCamDist(sqrtf((dx * dx) + (dz * dz)));
    jfgGirlSetCamHeight(0.0f);
    jfgGirlSetCamYaw((s16)(JFG_GIRL_MAGIC_YAW_HALF_TURN - Arctanf(dx, dz)));
    jfgGirlSetCamYawSpeed(0);
    gMod029_girlmagicfog_data_2 = 0;
}

void girlMagicCamera(OpaquePtr cam_obj_raw, s32 unused_arg, s32 delta_frames) {
    JfgGirlMagicObj *cam_obj = cam_obj_raw;
    s32 cut_timer = gMod029_girlmagicfog_data_2;

    (void)unused_arg;

    if (cut_timer > 0) {
        cut_timer -= delta_frames;
        gMod029_girlmagicfog_data_2 = cut_timer;
        if (cut_timer <= 0) {
            cam_obj->rot_x = gMod029_girlmagicfog_bss_15;
            cam_obj->rot_y = gMod029_girlmagicfog_bss_16;
            cut_timer = 0;
            gMod029_girlmagicfog_data_2 = 0;
        } else {
            JfgGirlMagicObj *magic_obj = gMod029_girlmagicfog_bss_4;

            cam_obj->pos.x = gMod029_girlmagicfog_bss_17;
            cam_obj->pos.y = gMod029_girlmagicfog_bss_18;
            cam_obj->pos.z = gMod029_girlmagicfog_bss_19;

            if (magic_obj != NULL) {
                JfgGirlMagicObj *ctrl_cam = jfgGirlControlCamObj();
                f32 dx = ctrl_cam->pos.x - magic_obj->pos.x;
                f32 dy = ctrl_cam->pos.y - magic_obj->pos.y;
                f32 dz = ctrl_cam->pos.z - magic_obj->pos.z;

                cam_obj->rot_x = (s16)(JFG_GIRL_MAGIC_YAW_HALF_TURN - Arctanf(dx, dz));
                cam_obj->rot_y = (s16)Arctanf(dy, sqrtf((dx * dx) + (dz * dz)));
                cut_timer = gMod029_girlmagicfog_data_2;
            } else {
                cam_obj->rot_x = gMod029_girlmagicfog_bss_20;
                cam_obj->rot_y = gMod029_girlmagicfog_bss_21;
                cut_timer = gMod029_girlmagicfog_data_2;
            }
        }
    }

    if (cut_timer <= 0) {
        f32 dist = jfgGirlGetCamDist();
        f32 blend = 1.0f - Powerf(gMod029_girlmagicfog_data_9, delta_frames);
        f32 height = jfgGirlGetCamHeight();
        s16 yaw_speed = (s16)(jfgGirlGetCamYawSpeed() + (delta_frames * JFG_GIRL_MAGIC_CAM_YAW_ACCEL));
        s16 yaw;
        f32 off_x;
        f32 off_z;
        s16 target_rot_x;
        s16 target_rot_y;
        f32 rot_blend;

        dist += (JFG_GIRL_MAGIC_CAM_TARGET_DIST - dist) * blend;
        height += (JFG_GIRL_MAGIC_CAM_TARGET_HEIGHT - height) * blend;
        jfgGirlSetCamDist(dist);
        jfgGirlSetCamHeight(height);

        if (yaw_speed > JFG_GIRL_MAGIC_CAM_YAW_MAX) {
            yaw_speed = JFG_GIRL_MAGIC_CAM_YAW_MAX;
        }
        jfgGirlSetCamYawSpeed(yaw_speed);

        yaw = (s16)(jfgGirlGetCamYaw() + (yaw_speed * delta_frames));
        jfgGirlSetCamYaw(yaw);

        off_x = Sinf((u32)(s32)yaw) * dist;
        off_z = -Cosf((s32)yaw) * dist;

        cam_obj->pos.x = jfgGirlGetCamCenterX() + off_x;
        cam_obj->pos.y = gMod029_girlmagicfog_bss_9 + height;
        cam_obj->pos.z = jfgGirlGetCamCenterZ() + off_z;

        target_rot_x = (s16)(JFG_GIRL_MAGIC_YAW_HALF_TURN - Arctanf(off_x, off_z));
        target_rot_y = (s16)Arctanf(height, dist);
        rot_blend = 1.0f - Powerf(JFG_GIRL_MAGIC_CAM_ROT_DAMP, delta_frames);

        cam_obj->rot_x = dAngle(cam_obj->rot_x, target_rot_x, rot_blend);
        cam_obj->rot_y = dAngle(cam_obj->rot_y, target_rot_y, rot_blend);
    }
}

void girlMagicCutCamera(f32 x, f32 y, f32 z, f32 dist, f32 height, s16 yaw, f32 duration_sec) {
    JfgGirlMagicObj *cam_list = jfgGirlCamListObj();
    f32 off_x = Sinf((u32)(s32)yaw) * dist;
    f32 off_z = -Cosf((s32)yaw) * dist;

    gMod029_girlmagicfog_bss_17 = x + off_x;
    gMod029_girlmagicfog_bss_18 = y + height;
    gMod029_girlmagicfog_bss_19 = z + off_z;
    gMod029_girlmagicfog_bss_20 = (s16)(JFG_GIRL_MAGIC_YAW_HALF_TURN - Arctanf(off_x, off_z));
    gMod029_girlmagicfog_bss_21 = (s16)Arctanf(height, dist);
    gMod029_girlmagicfog_bss_22 = cam_list->rot_x;
    gMod029_girlmagicfog_bss_23 = cam_list->rot_y;
    gMod029_girlmagicfog_data_2 = (s32)(duration_sec * JFG_GIRL_MAGIC_STRIKE_DIVISOR);
}

void girlMagicFadeFog(f32 target_blend, f32 duration_sec) {
    s32 frames = (s32)(duration_sec * JFG_GIRL_MAGIC_STRIKE_DIVISOR);

    gMod029_girlmagicfog_data_4 = gMod029_girlmagicfog_data_3;
    gMod029_girlmagicfog_data_5 = target_blend;
    gMod029_girlmagicfog_data_6 = frames;
    gMod029_girlmagicfog_data_7 = frames;
}
