/* Jet Force Gemini custom object rendering dispatch and double-sliding door renderer. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b04.h"

static void objEmitLaserVtxCmd(const void *vtx_buf) {
    u32 seg_addr = jfgKseg0ToSeg0(vtx_buf);
    u32 align_bits = seg_addr & JFG_GFX_CMD_VTX_LASER_ALIGN_MASK;
    u32 flags = ((align_bits | JFG_GFX_CMD_VTX_LASER_FLAG_MASK) & 0xFFU) << 16;

    jfgObjEmitGfxCmd(flags | JFG_GFX_CMD_VTX_LASER_BASE, seg_addr);
}

static s16 objDrawLaserMesh(JfgObjInstance *obj, BytePtr *obj_raw) {
    JfgLaserMeshState *state = obj->state_ptr;
    const JfgLaserColorPair *colors = jfgLaserColorTable();
    s32 tex_word;
    s32 batch;

    if (state->active_flag_A78 == 0) {
        return obj->obj_type;
    }

    tex_word = obj->def_ptr->tex_list_AC[0];
    jfgPushCustomModelMtx(obj_raw);
    jfgSetCustomTex(tex_word);

    jfgObjEmitGfxCmd(JFG_GFX_CMD_SETPRIMCOLOR, JFG_GFX_PRIM_COLOR_LASER);
    jfgObjEmitGfxCmd(JFG_GFX_CMD_SETENVCOLOR, colors[state->color_idx_A83].env_color_0);

    for (batch = 0; batch < JFG_LASER_BATCH_COUNT; batch++) {
        s32 pair_idx = batch * 2;

        objEmitLaserVtxCmd(&state->vtx_bufs_600[pair_idx][0]);
        jfgObjEmitGfxCmd(JFG_GFX_CMD_TRI_LASER_VTX, jfgKseg0ToSeg0(&state->tri_bufs_000[pair_idx][0]));

        objEmitLaserVtxCmd(&state->vtx_bufs_600[pair_idx + 1][0]);
        jfgObjEmitGfxCmd(JFG_GFX_CMD_TRI_LASER_VTX, jfgKseg0ToSeg0(&state->tri_bufs_000[pair_idx + 1][0]));

        if (batch == 0) {
            jfgObjEmitGfxCmd(JFG_GFX_CMD_RDPPIPESYNC, 0U);
            jfgObjEmitGfxCmd(JFG_GFX_CMD_SETENVCOLOR, colors[state->color_idx_A83].env_color_1);
        }
    }

    jfgPopCustomModelMtx();

    if (state->has_sprite_A7F != 0) {
        jfgObjEmitGfxCmd(JFG_GFX_CMD_RDPPIPESYNC, 0U);
        jfgObjEmitGfxCmd(JFG_GFX_CMD_SETPRIMCOLOR, JFG_GFX_PRIM_COLOR_LASER);
        jfgDrawCustomSpriteDirect(
            obj->def_ptr->tex_list_AC[1],
            (s16)(s32)obj->pos.x,
            (s16)(s32)obj->pos.y,
            (s16)(s32)obj->pos.z,
            state->sprite_frame_A76,
            state->sprite_scale_A54
        );
    }

    return jfgInitCustomTexDP();
}

static s16 objDrawTetherBeam(JfgObjInstance *obj, BytePtr *obj_raw) {
    JfgTetherBeamState *state = obj->state_ptr;
    JfgObjInstance *target;
    s32 seg_idx;

    if (state->skip_flag_23 != 0) {
        return obj->obj_type;
    }

    target = state->target_obj_00;
    if (target->queued_for_removal != 0) {
        return (s16)objFreeObject(obj_raw);
    }

    if (target->obj_type == JFG_OBJ_TYPE_ACTOR) {
        jfgNotifyActorTargetBeforeTracer(state->target_obj_00);
    }

    for (seg_idx = JFG_TETHER_SEGMENT_COUNT - 1; seg_idx >= 0; seg_idx--) {
        Vec3f start_pos = {0.0f, 0.0f, 0.0f};
        Vec3f end_pos = {0.0f, 0.0f, 0.0f};

        if ((jfgQueryTargetJointPos(state->target_obj_00, state->joint_ids_10[seg_idx], &start_pos) != 0) &&
            (jfgQueryTargetJointPos(state->target_obj_00, state->joint_ids_10[seg_idx + 1], &end_pos) != 0)) {
            jfgDrawTetherTracer(
                obj->def_ptr->tex_list_AC[0],
                &start_pos,
                &end_pos,
                JFG_TRACER_DEFAULT_WIDTH,
                obj->runtime_flags | JFG_TRACER_ALPHA_MASK
            );
        }
    }

    return 0;
}

s16 objPrintCustomObject(BytePtr *obj_raw) {
    JfgObjInstance *obj = jfgObjFromRaw(obj_raw);
    s16 result = obj->obj_type;

    switch (obj->obj_type) {
    case JFG_CUSTOM_OBJ_SIMPLE_16: {
        JfgSimpleCustomObjState *state = obj->state_ptr;
        s32 *frame_data = jfgSimpleObjFramePtr(state, state->frame_idx_FC);
        s32 *state_words = jfgSimpleObjWordPtr(obj->state_ptr);

        if (state->mode_FD == JFG_SIMPLE_OBJ_MODE_SCALED_ALPHA) {
            s32 alpha0 = (s32)(state->alpha_num_110 * 0xFFU) >> 8;
            s32 alpha1 = (s32)(state->alpha_num_114 * 0xFFU) >> 8;

            obj->scale = obj->def_ptr->base_scale * state->scale_mul_10C;
            result = jfgDrawCustomSimpleObj(
                obj_raw, frame_data, 6, state_words, 8, state->frame_param_F8, 0xA, 0, JFG_FLOAT_ONE_BITS, alpha0, alpha1
            );
        } else {
            result = jfgDrawCustomSimpleObj(
                obj_raw, frame_data, 6, state_words, 8, state->frame_param_F8, 0xA, 0, JFG_FLOAT_ONE_BITS, 0xFF, 0xFF
            );
        }
        break;
    }
    case JFG_CUSTOM_OBJ_SHARD_CLUSTER:
        result = (s16)objPrintShardCluster(obj_raw);
        break;
    case JFG_CUSTOM_OBJ_TETHER_BEAM:
        result = objDrawTetherBeam(obj, obj_raw);
        break;
    case JFG_CUSTOM_OBJ_SHOCKWAVE:
        result = jfgDrawCustomShockWave(obj_raw);
        break;
    case JFG_CUSTOM_OBJ_OVERLAY_3F:
        result = jfgDrawCustomHelper17(obj_raw);
        break;
    case JFG_CUSTOM_OBJ_SEVERED_LIMB:
        result = (s16)objPrintSeveredLimb(obj_raw);
        break;
    case JFG_CUSTOM_OBJ_OVERLAY_29:
    case JFG_CUSTOM_OBJ_OVERLAY_44:
    case JFG_CUSTOM_OBJ_OVERLAY_AA:
        result = jfgCallCustomObjOverlay3(obj_raw);
        break;
    case JFG_CUSTOM_OBJ_OVERLAY_52:
    case JFG_CUSTOM_OBJ_OVERLAY_58:
    case JFG_CUSTOM_OBJ_OVERLAY_7F:
    case JFG_CUSTOM_OBJ_OVERLAY_8B:
    case JFG_CUSTOM_OBJ_OVERLAY_92:
    case JFG_CUSTOM_OBJ_OVERLAY_97:
    case JFG_CUSTOM_OBJ_OVERLAY_AB:
    case JFG_CUSTOM_OBJ_OVERLAY_AD:
    case JFG_CUSTOM_OBJ_OVERLAY_AE:
        result = jfgCallCustomObjOverlay4(obj_raw);
        break;
    case JFG_CUSTOM_OBJ_MODEL_7B:
        if (obj->model_id == JFG_OBJ_MODEL_SPECIAL_1FB) {
            result = jfgDrawCustomModel7B(
                obj_raw, jfgWordFromOpaque(obj->model_insts[0]), (s32)obj->alpha_39
            );
        }
        break;
    case JFG_CUSTOM_OBJ_LASER_MESH:
        result = objDrawLaserMesh(obj, obj_raw);
        break;
    case JFG_CUSTOM_OBJ_CUSTOM_9D:
        result = (s16)objects_helper_14(obj_raw);
        break;
    case JFG_CUSTOM_OBJ_TRACER: {
        JfgTracerA2State *state = obj->state_ptr;
        Vec3f *end_pos = (state->use_alt_pos_63 != 0)
            ? &obj->hit_state->alt_pos_0C
            : &obj->hit_state->default_pos_18;
        s32 model_inst_word = jfgWordFromOpaque(obj->model_insts[obj->subpart_idx_3A]);

        result = jfgDrawCustomTracer(
            model_inst_word,
            state,
            &obj->pos,
            end_pos,
            state->tracer_width_6C,
            obj->runtime_flags | JFG_TRACER_ALPHA_MASK
        );
        break;
    }
    default:
        break;
    }

    return result;
}

void objDrawDoor(BytePtr *obj_raw) {
    JfgObjInstance *obj = jfgObjFromRaw(obj_raw);
    Wave4bObjectsJfgDoorState *door_state = obj->state_ptr;

    if (door_state->door_mode_42 == JFG_DOOR_MODE_DOUBLE_SLIDE) {
        f32 slide_dist;
        f32 offset_x;
        f32 offset_z;

        if (door_state->open_offset_34 == 0) {
            obj->subpart_idx_3A = JFG_DOOR_SUBPART_CENTER;
            objPrintModelObject(obj_raw);
            return;
        }

        slide_dist = (f32)door_state->open_offset_34;
        offset_x = Cosf(-(s32)obj->rot_x) * slide_dist;
        offset_z = Sinf((u32)(-(s32)obj->rot_x)) * slide_dist;

        obj->subpart_idx_3A = JFG_DOOR_SUBPART_LEFT;
        obj->pos.x -= offset_x;
        obj->pos.z -= offset_z;
        objPrintModelObject(obj_raw);

        obj->subpart_idx_3A = JFG_DOOR_SUBPART_RIGHT;
        obj->pos.x += 2.0f * offset_x;
        obj->pos.z += 2.0f * offset_z;
        objPrintModelObject(obj_raw);

        obj->subpart_idx_3A = JFG_DOOR_SUBPART_CENTER;
        obj->pos.x -= offset_x;
        obj->pos.z -= offset_z;
        return;
    }

    if (door_state->door_mode_42 == JFG_DOOR_MODE_SCALE_OVERRIDE) {
        gEngineStateVar_104 = door_state->scale_override_04;
        objPrintModelObject(obj_raw);
        gEngineStateVar_104 = 1.0f;
        return;
    }

    objPrintModelObject(obj_raw);
}
