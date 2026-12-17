/* Player controller aimlock clearing, re-initialization, and full player spawn setup. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4a_player_b00.h"

void controlClearAimlocks(OpaquePtr player_state_raw) {
    JfgPlayerCtrlState *state = player_state_raw;
    s32 i;

    if (state->aimlocks[JFG_PLAYER_MAX_AIMLOCKS - 1] == NULL) {
        return;
    }

    for (i = JFG_PLAYER_MAX_AIMLOCKS - 1; i >= 0; i--) {
        JfgAimlockTargetObj *target = state->aimlocks[i];

        if (target != NULL) {
            target->aimlock_slots[(s32)state->player_idx] = 0;
            state->aimlocks[i] = NULL;
        }
    }
}

void controlPlayerReInit(
    OpaquePtr obj_raw,
    s32 pos_x_bits,
    s32 pos_y_bits,
    s32 pos_z_bits,
    s16 rot_x,
    s16 rot_y,
    s16 rot_z
) {
    JfgCtrlPlayerObj *obj = obj_raw;
    JfgPlayerCtrlState *state = obj->state;
    JfgPlayerInitDescBuf init_buf = {{0}};
    f32 pos_x = jfgBitsS32ToF32(pos_x_bits);
    f32 pos_y = jfgBitsS32ToF32(pos_y_bits);
    f32 pos_z = jfgBitsS32ToF32(pos_z_bits);

    init_buf.desc.player_idx = (u8)state->player_idx;
    init_buf.desc.character_id = (u8)state->character_id;
    init_buf.desc.rot_x = rot_x;
    init_buf.desc.rot_y = rot_y;
    init_buf.desc.rot_z = rot_z;

    obj->flags_06 = (s16)(obj->flags_06 & JFG_PLAYER_FLAGS_CLEAR_REINIT);
    obj->pos.x = pos_x;
    obj->pos.y = pos_y;
    obj->pos.z = pos_z;
    obj->block_id = trackGetBlock(pos_x, pos_y, pos_z);
    obj->alpha = 0xFFU;

    if (state->companion_obj_1A0 != NULL) {
        state->companion_obj_1A0->state->active_flag_A0 = 0;
    }

    if (state->aux_obj_5BC != NULL) {
        objFreeObject(state->aux_obj_5BC);
        state->aux_obj_5BC = NULL;
    }

    jfgZeroStateRange(&state->player_idx, &state->marker_BC[0]);
    jfgZeroStateRange(&state->range_F4[0], &state->marker_100[0]);
    jfgZeroStateRange(&state->cam_yaw, &state->cam_target_23C);
    jfgZeroStateRange(&state->range_340[0], &state->part_base_pos[0]);
    jfgZeroStateRange(&state->range_510[0], &state->hud_handle);
    jfgZeroStateRange(&state->state_568, &state->cone_ptrs[0]);
    jfgZeroStateRange(&state->aux_obj_5BC, &state->marker_5CA);

    state->marker_5CA = 0;
    controlEmptyPlayersHand(obj);
    controlClearAimlocks(state);
    controlPlayerInit(obj, init_buf.raw_words);
}

void controlDecapitatePlayer(s32 unused_arg) {
    (void)unused_arg;
}

void controlPlayerInit(OpaquePtr obj_raw, s32 *init_args) {
    JfgCtrlPlayerObj *obj = obj_raw;
    JfgPlayerCtrlState *state = obj->state;
    OpaquePtr init_raw = init_args;
    const JfgPlayerInitDesc *init_desc = init_raw;
    OpaquePtr char_raw;
    JfgGameCharProfile *game_char;
    OpaquePtr rig_raw = NULL;
    const JfgJetpackConeCfg *cone_cfgs;
    const JfgJetpackConeCfg *cone_cfg;
    JfgCtrlModel *model;
    JfgPlayerCamTarget *cam_target;
    s32 anim_id = 0;
    s32 i;

    state->health_cap_240 = JFG_PLAYER_HEALTH_CAP_INIT;
    state->player_idx = (s8)init_desc->player_idx;
    state->character_id = (s8)init_desc->character_id;

    char_raw = mainGetGameCharacter((s32)state->player_idx, (s32)state->character_id);
    game_char = char_raw;
    state->char_flags_189 = (s8)(game_char->flags_04 & 0x1FU);

    switch ((s32)state->character_id & JFG_PLAYER_CHAR_MASK) {
    case 0:
        state->char_scale_14 = gEngineDataVar_733;
        break;
    case 1:
        state->char_scale_14 = jfgBitsU32ToF32(gEngineDataVar_734);
        break;
    case 2:
        state->char_scale_14 = gEngineDataVar_735;
        break;
    default:
        state->char_scale_14 = 0.0f;
        break;
    }

    obj->rot_x = init_desc->rot_x;
    obj->rot_y = init_desc->rot_y;
    obj->rot_z = init_desc->rot_z;
    state->scale_x_48 = 1.0f;
    state->scale_y_4C = 1.0f;
    state->aim_yaw = obj->rot_x;
    state->alt_yaw = obj->rot_x;
    state->angle_120 = obj->rot_z;
    state->cam_yaw = (s16)(0x8000 - (s32)obj->rot_x);
    state->ground_y = obj->pos.y;

    for (i = JFG_PLAYER_MAX_AIMLOCKS - 1; i >= 0; i--) {
        state->aimlocks[i] = NULL;
    }

    if (((s32)state->character_id & JFG_PLAYER_CHAR_MASK) != 2) {
        state->mode_1F8 = 8;
    }

    if ((u32)(s32)state->character_id < JFG_PLAYER_CHAR_COUNT) {
        switch ((s32)state->character_id) {
        case 0:
        case 4:
            state->part_count = 5;
            state->flags_518 = (s32)0xCE002000U;
            state->flags_51C = 0x02000000;
            rig_raw = &gEngineDataVar_118;
            break;
        case 1:
        case 5:
            state->part_count = 5;
            state->flags_518 = (s32)0xCE00A000U;
            state->flags_51C = 0x04000000;
            rig_raw = &gEngineDataVar_119;
            break;
        case 2:
            state->part_count = 2;
            state->flags_518 = (s32)0xCE002000U;
            state->flags_51C = 0x08000000;
            rig_raw = &gEngineDataVar_120;
            break;
        case 6:
            state->part_count = 2;
            state->flags_518 = (s32)0xCE002000U;
            state->flags_51C = 0x08000000;
            rig_raw = &gEngineDataVar_121;
            break;
        case 3:
        case 7:
            state->part_count = 2;
            state->flags_518 = 0;
            state->flags_51C = 0;
            rig_raw = &gEngineDataVar_122;
            break;
        default:
            break;
        }
    }

    state->rig = rig_raw;
    switch ((s32)state->character_id & JFG_PLAYER_CHAR_MASK) {
    case 0:
    case 1:
        anim_id = JFG_PLAYER_ANIM_DEFAULT;
        break;
    case 2:
        anim_id = JFG_PLAYER_ANIM_LUPUS;
        break;
    default:
        break;
    }

    objAnimSetMove(obj, (s8)anim_id, 0.0f);
    objAnimSetMove(obj, (s8)anim_id, 0.0f);

    for (i = 0; i < (s32)state->part_count; i++) {
        state->part_base_pos[i] = state->rig->parts[i]->base_pos;
    }

    state->part_timer = 0;
    level_helper_19(obj, state, 0.0f);

    for (i = 0; i < (s32)state->part_count; i++) {
        state->prev_part_world_pos[i] = state->part_world_pos[i];
    }

    cone_cfgs = jfgGetJetpackConeCfgs();
    cone_cfg = &cone_cfgs[(s32)state->character_id & (JFG_PLAYER_CHAR_COUNT - 1)];
    model = obj->models[(s32)obj->model_idx]->model;

    if (cone_cfg->cone_count != 0U) {
        u8 attach_idx = cone_cfg->attach_start_idx;

        for (i = 0; i < (s32)cone_cfg->cone_count; i++, attach_idx++) {
            if (state->cone_ptrs[i] == NULL) {
                const JfgCtrlAttachPoint *ap = &model->attach_points[attach_idx];
                const JfgRingVertex *vtx = &model->vertices[ap->vtx_idx];

                state->cone_ptrs[i] = fxAllocateCone(
                    vtx->x,
                    vtx->y,
                    vtx->z,
                    cone_cfg->cone_arg_02,
                    cone_cfg->cone_arg_04,
                    (f32)cone_cfg->cone_arg_06,
                    (f32)cone_cfg->cone_arg_08,
                    (s32)cone_cfg->cone_arg_0A,
                    (s32)cone_cfg->cone_arg_0C,
                    (s32)cone_cfg->cone_arg_0E
                );
                state->cone_rand_phase[i] = (s8)mathRnd(JFG_PLAYER_CONE_RND_MIN, JFG_PLAYER_CONE_RND_MAX);
                state->cone_timer[i] = 0;
                state->cone_attach_idx[i] = attach_idx;
                state->cone_flags[i] = 0;
                state->cone_bone_idx[i] = (u8)ap->bone_idx;
            }
        }
    } else {
        state->cone_ptrs[1] = NULL;
        state->cone_ptrs[2] = NULL;
        state->cone_ptrs[3] = NULL;
        state->cone_ptrs[0] = NULL;
    }

    state->pos_copy = obj->pos;
    obj->shadow->height_34 = JFG_PLAYER_SHADOW_HEIGHT;
    obj->shadow->mode_09 = JFG_PLAYER_SHADOW_MODE;
    obj->shadow->flags_0A = (u16)(obj->shadow->flags_0A | JFG_PLAYER_SHADOW_FLAGS);
    state->state_192 = -1;
    state->lock_cam_pos_flag = 0;
    state->flags_514 = 0;
    state->timer_1FC = -2;
    state->timer_1FE = 0;
    state->state_200 = 0;
    state->scale_1EC = 1.0f;
    state->value_204 = 0.0f;
    state->rig_flag_531 = state->rig->rig_flag_04;
    state->prev_pos_208 = obj->pos;
    state->value_21C = 0;
    state->value_21E = 0xFF;
    state->value_220 = 0;
    state->state_19A = 0;
    state->value_224 = 0.0f;

    if (state->player_idx != -1) {
        camSetNo((s32)state->player_idx);
        level_helper_7(obj, state);
    }

    state->state_344 = 0;
    state->state_345 = 0;
    state->value_346 = 0;
    state->value_348 = 0;
    state->value_34A = 0;
    state->value_34C = 0.0f;
    state->value_350 = 1.0f;

    cam_target = jfgGetPlayerCamTarget();
    cam_target->flags_06 = 0;
    cam_target->offset.x = 0.0f;
    cam_target->offset.y = 0.0f;
    cam_target->offset.z = JFG_PLAYER_CAM_TARGET_Z;
    state->cam_target_23C = cam_target;
    state->state_568 = 0;

    if (game_char->health_00 < 0x100) {
        game_char->health_00 = (s16)(((game_char->max_health_units * 5) + 4) << 8);
    }

    obj->shadow->health_06 = game_char->health_00;
    state->weapon_cap_586 = game_char->weapon_cap_0C;
    state->weapon_cap_588 = game_char->weapon_cap_0E;
    state->flags_540 = (u8)(state->flags_540 & 0xFDU);
    state->snd_handle = 0;
    state->active_snd_id = 0;
    state->state_564 = 0;
    state->weapon_cap_58A = game_char->weapon_cap_10;

    if ((state->hud_handle == 0) && (multiPlayerGame == 0U)) {
        state->hud_handle = jfgCreatePlayerHudHandle();
    }

    if (state->cam_light == NULL) {
        JfgCtrlCamLightDesc cam_light_desc = {0};

        cam_light_desc.active = 1;
        cam_light_desc.r = (s8)0xC0;
        cam_light_desc.g = (s8)0xC0;
        cam_light_desc.b = (s8)0xFF;
        cam_light_desc.sprite_id = -1;
        cam_light_desc.radius_x = JFG_PLAYER_CAMLIGHT_RAD;
        cam_light_desc.radius_y = JFG_PLAYER_CAMLIGHT_RAD;
        cam_light_desc.joint_idx = -1;
        cam_light_desc.init_visible = 1;
        state->cam_light = camlightAdd(0, &cam_light_desc);
    }

    if (state->obj_light == NULL) {
        JfgCtrlObjLightDesc obj_light_desc = {0};

        obj_light_desc.light_type = 1;
        obj_light_desc.flags = 3;
        obj_light_desc.mode = 0x40;
        obj_light_desc.mode_arg = -1;
        obj_light_desc.radius = JFG_PLAYER_OBJLIGHT_RAD;
        obj_light_desc.inner_radius = JFG_PLAYER_OBJLIGHT_RAD;
        obj_light_desc.color_rgba[3] = 0xFFU;
        obj_light_desc.colour_cycle_id = -1;
        state->obj_light = addObjectLight(0, &obj_light_desc);
    }

    if (state->aux_obj_55C == NULL) {
        JfgPlayerAuxSetupDesc aux_setup = {0};
        OpaquePtr aux_raw;
        JfgPlayerAuxObj *aux_obj;

        aux_setup.type_id = JFG_PLAYER_AUX_OBJ_TYPE;
        aux_setup.size_flags = JFG_PLAYER_AUX_OBJ_FLAGS;
        aux_raw = objSetupObject(&aux_setup.type_id, 1);
        aux_obj = aux_raw;
        state->aux_obj_55C = aux_obj;
        aux_obj->owner_obj = obj;
        aux_obj->anim_timer = 0;
        aux_obj->pos = obj->pos;
        aux_obj->block_id = obj->block_id;
    }

    state->state_02 = 0;
    state->state_03 = 0;
    state->breath_timer_12E = 0;
    state->breath_sub_12F = 0;
    state->held_obj = NULL;
    state->timer_58C = 0;
    state->timer_592 = 0;
    state->value_130 = 0.0f;
    state->value_134 = 0.0f;
    state->ctrl_flag_5EE = 0;
    state->char_byte_585 = game_char->char_byte_70;
}
