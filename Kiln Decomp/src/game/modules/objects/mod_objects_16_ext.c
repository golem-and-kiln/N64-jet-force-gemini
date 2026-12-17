/* Jet Force Gemini modules/objects module (mod_objects_16_ext): region particle control/draw and robot target/collectable handlers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b10.h"

s32 * regionidControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgB10Object *obj = obj_raw;
    JfgB10RegionState *state = obj->state;
    OpaquePtr hit_players[16];
    s32 hit_count;
    s32 prev_intensity;
    s32 intensity;
    s32 i;

    memset(hit_players, 0, sizeof(hit_players));
    hit_count = jfgB10HitPlayer(obj->pos, (f32)state->hit_radius_0A, hit_players);
    prev_intensity = (s32)state->intensity;

    if (hit_count != 0) {
        intensity = prev_intensity + (delta_frames * 4);
        if (intensity >= 0x100) {
            intensity = 0xFF;
        }
        if (state->player_inside == 0U) {
            jfgB10PlaySndXYZ(JFG_REGION_SFX_ENTER, obj->pos, 4U, NULL);
            state->player_inside = 1U;
        }
    } else {
        intensity = prev_intensity - (delta_frames * 8);
        if (intensity < 0) {
            intensity = 0;
        }
        if (state->player_inside != 0U) {
            jfgB10PlaySndXYZ(JFG_REGION_SFX_EXIT, obj->pos, 4U, NULL);
            state->player_inside = 0U;
        }
    }

    state->intensity = (u8)intensity;
    if (intensity != 0) {
        f32 speed_scale = gMod117_regionidinit_data_3;
        f32 min_spread = (f32)state->min_spread;
        f32 half_spread_span = ((f32)state->max_spread - min_spread) * 0.5f;

        for (i = 0; i < JFG_REGION_PARTICLE_COUNT; i++) {
            JfgB10RegionParticle *particle = &state->particles[i];
            s32 step;

            for (step = 0; step < delta_frames; step++) {
                f32 cos_factor;
                f32 ang_num;
                f32 ang_den;

                particle->phase_02 = (s16)(particle->phase_02 + particle->phase_step_06);
                cos_factor = Cosf((s32)particle->phase_02) + 1.0f;
                ang_num = (f32)((s32)particle->speed_04 << 16) * (3.0f - cos_factor);
                ang_den = speed_scale * (((half_spread_span * cos_factor) + min_spread) * particle->radius_mul_08);

                particle->sprite_phase_0C = (s8)(particle->sprite_phase_0C + particle->sprite_phase_step_0D);
                particle->rot_phase_0E = (s8)(particle->rot_phase_0E + particle->rot_phase_step_0F);
                particle->angle_00 = (s16)(particle->angle_00 + (s32)(ang_num / ang_den));
            }
        }
    }

    if (state->child_obj == NULL) {
        regionidinit_step_1(obj_raw);
    }
    if (state->child_obj != NULL) {
        JfgB10RegionChildState *child_state = state->child_obj->state;
        f32 alpha_norm = (f32)intensity / JFG_REGION_LIGHT_MAX;

        child_state->alpha_B8 = alpha_norm;
        child_state->alpha_BC = alpha_norm;
    }

    if (prev_intensity != intensity) {
        if ((obj->light_slot != NULL) && (*obj->light_slot != NULL)) {
            changeLightIntensity(*obj->light_slot, intensity & 0xFF);
        }
    }

    return NULL;
}

void regionidDraw(s32 dl_cursor_raw, s32 mtx_cursor_raw, s32 vtx_cursor_raw, OpaquePtr obj_raw) {
    JfgB10Object *obj = obj_raw;
    JfgB10RegionState *state = obj->state;
    JfgB10ObjDef *def;
    s32 *spr_slot;
    s32 spr_handle;
    Mtx44 xf_mtx;
    Vec3f part_pos[JFG_REGION_PARTICLE_COUNT];
    f32 proj_z[JFG_REGION_PARTICLE_COUNT];
    u8 sort_idx[JFG_REGION_PARTICLE_COUNT];
    JfgB10SpriteObj spr_desc;
    f32 saved_pos_y;
    f32 saved_scale;
    f32 min_spread;
    f32 intensity_norm;
    f32 y_scale;
    f32 half_spread_span;
    f32 base_spr_scale;
    s32 i;
    s32 pass;

    if (state->intensity == 0U) {
        return;
    }

    def = obj->def;
    if (def == NULL) {
        return;
    }

    spr_slot = def->sprites_AC;
    if (spr_slot == NULL) {
        return;
    }

    spr_handle = *spr_slot;
    saved_pos_y = obj->pos.y;
    saved_scale = obj->scale;
    obj->pos.y = saved_pos_y + JFG_REGION_DRAW_Y_OFFSET;
    obj->scale = gMod117_regionidinit_data_4;
    jfgB10BuildScaleRpyXyzMtx(obj, &xf_mtx);
    /* TODO: binary passes &xf_mtx in $a1 to matrix_SCL_RPY_XYZ; game_api.h omits arg 1. */
    matrix_SCL_RPY_XYZ(&obj->rot_x);
    obj->scale = saved_scale;
    obj->pos.y = saved_pos_y;

    min_spread = (f32)state->min_spread;
    intensity_norm = (f32)state->intensity / JFG_REGION_LIGHT_MAX;
    y_scale = (f32)(state->y_scale * 2) * 0.5f;
    half_spread_span = ((f32)state->max_spread - min_spread) * 0.5f;

    for (i = 0; i < JFG_REGION_PARTICLE_COUNT; i++) {
        const JfgB10RegionParticle *particle = &state->particles[i];
        f32 cos_factor = Cosf((s32)particle->phase_02) + 1.0f;
        f32 radial_dist = ((half_spread_span * cos_factor) + min_spread) * particle->radius_mul_08;
        f32 local_x = Sinf((u32)(s32)particle->angle_00) * radial_dist * intensity_norm;
        f32 local_y = (y_scale * cos_factor) * intensity_norm;
        f32 local_z = Cosf((s32)particle->angle_00) * radial_dist * intensity_norm;

        mathMtxXFMF(&xf_mtx, local_x, local_y, local_z, &part_pos[i].x, &part_pos[i].y, &part_pos[i].z);
        proj_z[i] = camGetProjZ(part_pos[i].x, part_pos[i].y, part_pos[i].z);
        sort_idx[i] = (u8)i;
    }

    for (pass = JFG_REGION_PARTICLE_COUNT - 1; pass > 0; pass--) {
        for (i = 0; i < pass; i++) {
            if (proj_z[i + 1] < proj_z[i]) {
                f32 tmp_z = proj_z[i];
                u8 tmp_idx = sort_idx[i];

                proj_z[i] = proj_z[i + 1];
                proj_z[i + 1] = tmp_z;
                sort_idx[i] = sort_idx[i + 1];
                sort_idx[i + 1] = tmp_idx;
            }
        }
    }

    memset(&spr_desc, 0, sizeof(spr_desc));
    sprSetIA2ColOverride(0xFFU, 0xFFU, 0xFFU, state->color_r, state->color_g, state->color_b);
    base_spr_scale = gMod117_regionidinit_data_5;

    for (i = 0; i < JFG_REGION_PARTICLE_COUNT; i++) {
        u8 idx = sort_idx[i];
        const JfgB10RegionParticle *particle = &state->particles[idx];

        spr_desc.pos = part_pos[idx];
        spr_desc.rot_z = (s16)((s32)particle->rot_phase_0E << 8);
        spr_desc.scale = (Sinf((u32)((s32)particle->sprite_phase_0C << 8)) * JFG_REGION_SPR_SCALE_AMP) + base_spr_scale;
        camDoSprite(
            jfgB10WordAsBytePtrPtr(dl_cursor_raw),
            jfgB10WordAsS32Ptr(mtx_cursor_raw),
            jfgB10WordAsBytePtrPtr(vtx_cursor_raw),
            &spr_desc,
            spr_handle,
            JFG_REGION_SPR_FLAGS,
            state->intensity
        );
    }

    sprClearIA2ColOverride();
}

OpaquePtr robottargetinit_step_1(void) {
    s32 start_idx = 0;
    s32 end_idx = 0;
    JfgB10Object **obj_list = jfgB10GetObjList(&start_idx, &end_idx);
    JfgB10Object *found = NULL;
    s32 i;

    for (i = start_idx; i < end_idx; i++) {
        JfgB10Object *candidate = obj_list[i];

        if (candidate->obj_type == JFG_OBJ_TYPE_ROBOT_TARGET_2) {
            found = candidate;
        }
    }

    return found;
}

void robottargetInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB10Object *obj = obj_raw;
    const JfgB10RobotTargetSetup *setup = setup_raw;
    JfgB10RobotTargetState *target_state = &obj->ext_88.robot_target;

    target_state->objective_id_00 = setup->objective_id_0A;
    target_state->health_01 = setup->health_0B;
    target_state->spark_count_02 = setup->spark_count_0C;
    target_state->hide_on_hit_03 = setup->hide_on_hit_0D;
    target_state->anim_cmd_04 = setup->anim_cmd_10;
    target_state->target_id_06 = 0xFF;
    target_state->anim_arg_05 = setup->anim_arg_11;

    obj->rot_x = (s16)((s32)setup->rot_x_0E << 8);
    obj->flags_3A = 0;
    obj->rot_y = (s16)((s32)setup->rot_y_0F << 8);

    hitInitObjectHit(
        jfgB10ObjAsF32(obj),
        (s16)(((u32)setup->health_0B & 0xFFU) << 8),
        0,
        8,
        0,
        0,
        0,
        20.0f,
        20.0f,
        -1.0f,
        1.0f,
        JFG_B10_HIT_DEFAULT_FLAGS
    );
}

void robottargetControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgB10Object *obj = obj_raw;
    JfgB10Hitbox *hitbox = obj->hitbox;
    JfgB10DamageSource *damage_src = obj->damage_source;
    JfgB10Object *player;
    JfgB10RobotTargetState *target_state;

    (void)delta_frames;

    if ((hitbox == NULL) || (damage_src == NULL) || (hitbox->health_06 <= 0)) {
        return;
    }

    player = jfgB10PlayerFromWord(objGetPlayerNo(0));
    target_state = &obj->ext_88.robot_target;

    if (player != NULL) {
        JfgB10PlayerState *player_state = player->state;

        if ((player_state != NULL) && (player_state->robot_mode_10D == 1U)) {
            hitbox->health_06 = (s16)(hitbox->health_06 - damage_src->damage_130);
        }
    }

    if (hitbox->health_06 <= 0) {
        if (target_state->hide_on_hit_03 != 0U) {
            obj->flags_3A = 1;
        }

        if (target_state->spark_count_02 != 0U) {
            JfgB10SparkSpawnDesc spark;
            f32 spark_scale = gMod118_robottargetinit_data_2;
            s32 count = (s32)target_state->spark_count_02;
            s32 i;

            memset(&spark, 0, sizeof(spark));
            spark.pos = obj->pos;
            spark.tex_id = 0x14;
            spark.lifetime = 0x0AU;
            spark.alpha = 0xFFU;
            spark.color_a = -0x7F01;
            spark.color_b = 0xFF0000FFU;

            for (i = 0; i < count; i++) {
                spark.yaw = (s16)mathRnd(-0x8000, 0x7FFF);
                spark.pitch = (s16)mathRnd(-0x3000, 0x3C00);
                spark.speed = (f32)mathRnd(0x46, 0x5A) * spark_scale;
                spark.scale = (f32)mathRnd(0x19, 0x32) * spark_scale;
                sparkAdd(&spark);
            }
        }

        switch (target_state->anim_cmd_04) {
        case 0U:
            animseqPlay();
            break;
        case 1U:
            animseqPause();
            break;
        case 2U:
            animseqStartPath((s32)target_state->anim_arg_05);
            break;
        case 3U:
            animseqStopPath((s32)target_state->anim_arg_05);
            break;
        case 4U:
            animseqHoldPath((s32)target_state->anim_arg_05);
            break;
        case 5U:
            animseqSetupGroup((s32)target_state->anim_arg_05);
            break;
        }

        hitbox->health_06 = 0;
        amSndPlay(JFG_ROBOT_TARGET_SFX_DESTROY, NULL);
        robotUpdateObjectives((s32)target_state->objective_id_00, 1);
    }
}

void robotcollectableInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgB10Object *obj = obj_raw;
    const JfgB10RobotCollectableSetup *setup = setup_raw;
    JfgB10RobotCollectableState *collect_state = &obj->ext_88.robot_collect;

    collect_state->radius = (f32)setup->radius_0B;
    collect_state->alpha = JFG_ROBOT_COLLECT_ALPHA_INIT;
    collect_state->objective_id = (s16)setup->objective_id_0A;
}
