/* Jet Force Gemini objects module (animation_extra): model rendering, lock-on reticles, and object print dispatch. */

#include "game_api.h"
#include "subsystems/wave4b_objects_b03.h"

static void objDrawTargetBox(s16 cx, s16 cy, s16 half, u8 color) {
    s16 left = (s16)(cx - half);
    s16 right = (s16)(cx + half);
    s16 top = (s16)(cy - half);
    s16 bottom = (s16)(cy + half);

    fxDrawLine(left, top, right, top, color);
    fxDrawLine(left, bottom, right, bottom, color);
    fxDrawLine(left, top, left, bottom, color);
    fxDrawLine(right, top, right, bottom, color);
}

static void objDrawLockonReticle(
    const Wave4bObjectsJfgAnimObject *obj,
    s32 cam_idx,
    u8 lock_mode,
    s16 crosshair_half,
    u32 fog_r
) {
    u8 part_idx = obj->lockon_part[cam_idx];
    Vec3f world_pos;
    f32 screen_x = 0.0f;
    f32 screen_y = 0.0f;
    s32 screen_w = 0;
    s32 screen_h = 0;
    s16 cx;
    s16 cy;
    u8 color;

    if (part_idx == JFG_LOCKON_PART_NONE) {
        world_pos = obj->obj_def->pos;
    } else {
        world_pos = obj->obj_def->parts[part_idx].pos;
    }

    if (camProjectPoint(world_pos.x, world_pos.y, world_pos.z, &screen_x, &screen_y, 1U) == 0) {
        return;
    }

    color = (fog_r == 0xFFU) ? 0x10U : 0U;
    viGetCurrentSize(&screen_w, &screen_h);
    cx = (s16)(s32)screen_x;
    cy = (s16)(s32)screen_y;

    if (lock_mode == JFG_LOCKON_BOX) {
        objDrawTargetBox(cx, cy, crosshair_half, color);
    } else if (lock_mode == JFG_LOCKON_CROSSHAIR) {
        fxDrawLine(0, cy, (s16)(cx - crosshair_half), cy, color);
        fxDrawLine((s16)(cx + crosshair_half), cy, (s16)(screen_w - 1), cy, color);
        fxDrawLine(cx, 0, cx, (s16)(cy - crosshair_half), color);
        fxDrawLine(cx, (s16)(cy + crosshair_half), cx, (s16)(screen_h - 1), color);
        objDrawTargetBox(cx, cy, crosshair_half, color);
    } else if (lock_mode == JFG_LOCKON_OCTAGON) {
        s16 half_size = (s16)(obj->lockon_timer[cam_idx] * 2);
        s16 diag_offset = (s16)(s32)((f32)half_size * gEngineDataVar_586);
        s16 inner_left = (s16)(cx - diag_offset);
        s16 inner_right = (s16)(cx + diag_offset);
        s16 outer_top = (s16)(cy - half_size);
        s16 outer_bot = (s16)(cy + half_size);
        s16 outer_left = (s16)(cx - half_size);
        s16 outer_right = (s16)(cx + half_size);
        s16 inner_top = (s16)(cy - diag_offset);
        s16 inner_bot = (s16)(cy + diag_offset);
        u8 corner_color = (u8)((color & 0xF0U) | 2U);

        fxDrawLine(inner_left, outer_top, inner_right, outer_top, color);
        fxDrawLine(inner_left, outer_bot, inner_right, outer_bot, color);
        fxDrawLine(outer_left, inner_top, outer_left, inner_bot, color);
        fxDrawLine(outer_right, inner_top, outer_right, inner_bot, color);
        fxDrawLine(outer_left, inner_bot, inner_left, outer_bot, corner_color);
        fxDrawLine(outer_left, inner_top, inner_left, outer_top, corner_color);
        fxDrawLine(outer_right, inner_bot, inner_right, outer_bot, corner_color);
        fxDrawLine(outer_right, inner_top, inner_right, outer_top, corner_color);
    }
}

s32 * objPrintModelObject(BytePtr *obj_raw) {
    OpaquePtr obj_opaque = obj_raw;
    Wave4bObjectsJfgAnimObject *obj = obj_opaque;
    s32 cam_idx = camGetNo() & 3;
    s16 obj_type = obj->obj_type;
    Wave4bObjectsJfgModelInstance *model_inst;
    Wave4bObjectsJfgModelInstance *lod_inst;
    Wave4bObjectsJfgModelHeader *model_hdr;
    Wave4bObjectsJfgModelHeader *lod_hdr;
    JfgPlayerAnimState *player_state = NULL;
    OpaquePtr selected_dl;
    s32 had_tex_anim = 0;
    u8 lock_mode;
    u8 lod_offset;

    if (obj_type == JFG_OBJ_TYPE_PLAYER) {
        const JfgPlayerAnimState *pstate = obj->state_ptr;
        if ((cam_idx != (s32)pstate->cam_idx) && (pstate->hide_timer > 0)) {
            return NULL;
        }
    }

    model_inst = obj->parts[obj->part_index];
    if (model_inst == NULL) {
        return NULL;
    }

    model_hdr = model_inst->model;
    lock_mode = obj->lockon_mode[cam_idx];

    if (lock_mode == JFG_LOCKON_TINT_FOG) {
        const JfgLockonFogColor *fog_col = obj->state_ptr;
        u32 packed = ((u32)fog_col->r << 24) | ((u32)fog_col->g << 16) | ((u32)fog_col->b << 8) | 0xFFU;
        jfgEmitMainDlCmd(JFG_GFX_CMD_SETFOGCOLOR, packed);
        jfgEmitMainDlCmd(JFG_GFX_CMD_MOVEWORD_FOG, JFG_GFX_FOG_DEFAULT_PARAMS);
    } else if (lock_mode != JFG_LOCKON_NONE) {
        s16 crosshair_half = (s16)(obj->lockon_timer[cam_idx] << 1);
        const JfgBugState *bug_state = (obj_type == JFG_OBJ_TYPE_ENEMY_BUG) ? obj->state_ptr : NULL;

        if ((obj->lockon_part[cam_idx] != JFG_LOCKON_PART_NONE) &&
            ((s32)obj->lockon_part[cam_idx] >= (s32)obj->obj_def->part_count)) {
            obj->lockon_part[cam_idx] = JFG_LOCKON_PART_NONE;
        }

        if ((gEngineDataVar_62 != 0U) && (obj->lockon_timer[cam_idx] < JFG_LOCKON_TIMER_MAX)) {
            obj->lockon_timer[cam_idx]++;
        }

        if (obj->lockon_mode[cam_idx] != JFG_LOCKON_SKIP) {
            u32 fog_r = 0x32U;
            u32 fog_g = 0xFFU;

            if (bug_state != NULL) {
                const JfgSquadMemberState *squad_state = bug_state->squad_obj->state_ptr;
                if (squadsIsTribal((s32)squad_state->tribal_id) != 0) {
                    fog_r = 0xFFU;
                    fog_g = 0x32U;
                }
            }

            if ((obj->lockon_timer[cam_idx] & 1U) != 0U) {
                if ((obj->obj_type != JFG_OBJ_TYPE_SPECIAL_6C) &&
                    (obj->obj_type != JFG_OBJ_TYPE_SPECIAL_82)) {
                    jfgEmitMainDlCmd(
                        JFG_GFX_CMD_SETFOGCOLOR,
                        (fog_r << 24) | ((fog_g & 0xFFU) << 16) | 0x32FFU
                    );
                    jfgEmitMainDlCmd(JFG_GFX_CMD_MOVEWORD_FOG, JFG_GFX_FOG_DEFAULT_PARAMS);
                }
            }

            if ((obj->lockon_mode[cam_idx] != JFG_LOCKON_NO_RETICLE) &&
                ((bug_state == NULL) || (bug_state->hp > 0))) {
                objDrawLockonReticle(obj, cam_idx, obj->lockon_mode[cam_idx], crosshair_half, fog_r);
            }
        }
    }

    lod_offset = gEngineDataVar_52;
    if ((lod_offset == 0U) && (obj->obj_header->lod_dist > 0.0f)) {
        if (obj->obj_header->lod_dist < -camGetProjZ(obj->pos.x, obj->pos.y, obj->pos.z)) {
            lod_offset += 1U;
        }
    }
    if (((s32)obj->part_index + (s32)lod_offset) >= (s32)obj->obj_header->lod_count) {
        lod_offset = 0U;
    }

    lod_inst = obj->parts[(s32)obj->part_index + (s32)lod_offset];
    lod_hdr = lod_inst->model;

    if (obj->obj_type == JFG_OBJ_TYPE_PLAYER) {
        player_state = obj->state_ptr;
        objDoPlayerTumble(obj_raw);
    }

    obj->active_vtx_data = model_inst->vtx_data;

    if (model_hdr->has_bones != 0) {
        if (model_inst->needs_update != 0) {
            OpaquePtr inst_bytes = model_inst;
            modGenAnimMatrices(inst_bytes, model_hdr, obj_raw, gEngineStateVar_104, 0.0f);
            lightObject(obj_raw, model_inst, obj->light_ptr, model_inst->matrices[model_inst->buf_idx]);
        }
    } else if (model_inst->needs_update != 0) {
        if (model_hdr->has_tex_anim != 0U) {
            model_inst->buf_idx = (s8)(model_inst->buf_idx ^ 1);
        }
        lightObject(obj_raw, model_inst, obj->light_ptr, model_inst->matrices[model_inst->buf_idx]);
    }

    if ((lod_inst != model_inst) && (lod_inst->needs_update != 0)) {
        lightObject(obj_raw, lod_inst, obj->light_ptr, model_inst->matrices[model_inst->buf_idx]);
        lod_inst->needs_update = 0;
    }

    if (model_hdr->has_tex_anim != 0U) {
        if (model_inst->needs_update != 0) {
            objAnimTextures(obj_raw, model_hdr, model_inst, (s32)model_inst->needs_update);
        }
        had_tex_anim = 1;
    }

    model_inst->needs_update = 0;
    if (player_state != NULL) {
        objUndoPlayerTumble(obj_raw);
    }

    selected_dl = (obj->alpha == JFG_ALPHA_OPAQUE) ? lod_hdr->opaque_dl : lod_hdr->translucent_dl;

    if (obj->obj_type == JFG_OBJ_TYPE_DOOR) {
        const JfgDoorState *door_state = obj->state_ptr;
        u32 shade = door_state->light_level & 0xFFU;
        jfgEmitMainDlCmd(
            JFG_GFX_CMD_SETPRIMCOLOR,
            (shade << 24) | (shade << 16) | (shade << 8) | (u32)obj->alpha
        );
    } else {
        jfgEmitMainDlCmd(JFG_GFX_CMD_SETPRIMCOLOR, 0xFFFFFF00U | (u32)obj->alpha);
    }

    if (model_hdr->has_bones == 0) {
        if ((obj->obj_type == JFG_OBJ_TYPE_SPECIAL_99) ||
            (obj->obj_type == JFG_OBJ_TYPE_SPECIAL_8A) ||
            (obj->obj_type == JFG_OBJ_TYPE_SPECIAL_A6)) {
            jfgCallModelRunlinkObj(obj);
        } else {
            jfgCamPushModelMtxObj(obj, gEngineStateVar_104, 0.0f);
        }
    }

    jfgEmitMainDlCmd(
        (jfgToSeg0Addr(model_inst->matrices[model_inst->buf_idx]) & 0x00FFFFFFU) | JFG_GFX_CMD_MODELDL,
        jfgToSeg0Addr(lod_inst->vtx_data)
    );

    if (had_tex_anim != 0) {
        u32 tex_seg0 = (lod_offset != 0U)
            ? jfgToSeg0Addr(&NullTextureOffsets)
            : jfgToSeg0Addr(model_inst->tex_offsets[model_inst->buf_idx]);
        jfgEmitMainDlCmd(JFG_GFX_CMD_SEGMENT_TEX, tex_seg0);
    }

    if (model_hdr->dl_count != 0) {
        s32 dl_idx;

        if ((model_hdr->dl_count + 1) > 0) {
            for (dl_idx = 0; dl_idx <= model_hdr->dl_count; dl_idx++) {
                objects_helper_18(obj_raw, dl_idx);
                if (had_tex_anim != 0) {
                    jfgEmitMainDlCmd(JFG_GFX_CMD_SEGMENT_TEX, jfgToSeg0Addr(&NullTextureOffsets));
                }
                jfgEmitMainDlCmd(JFG_GFX_CMD_DL, jfgToSeg0Addr(model_hdr->dl_list[dl_idx]));
            }
        }
    } else {
        jfgEmitMainDlCmd(JFG_GFX_CMD_DL, jfgToSeg0Addr(selected_dl));
    }

    jfgEmitMainDlCmd(JFG_GFX_CMD_MODELDL, 0U);
    camRestoreModelMtx(jfgMainDlCursorPtr());
    jfgTexDPInitMainDl();

    if (obj->obj_type == JFG_OBJ_TYPE_PLAYER) {
        OpaquePtr inst_raw = model_inst;
        OpaquePtr char_opaque = mainGetGameCharacter((s32)player_state->cam_idx, (s32)player_state->skin_idx);
        const Wave4bObjectsJfgGameCharProfile *char_profile = char_opaque;
        objects_helper_16(obj_raw, inst_raw, model_hdr, (s32)char_profile->gun_part_index, player_state->gun_mtx);
    } else if ((obj->obj_type == JFG_OBJ_TYPE_VEHICLE_OR_MECH) && (obj->attach_ptr != NULL)) {
        OpaquePtr inst_raw = model_inst;
        f32 *gun_mtx = obj->state_ptr;
        objects_helper_16(obj_raw, inst_raw, model_hdr, obj->gun_part_index, gun_mtx);
    }

    if ((obj->lockon_mode[cam_idx] != JFG_LOCKON_NONE) || (model_hdr->dl_count != 0)) {
        s16 fog_near = 0;
        s16 fog_far = 0;
        s16 fog_max_near = 0;
        u8 fog_r = 0;
        u8 fog_g = 0;
        u8 fog_b = 0;
        u8 fog_wave = 0;

        jfgTrackGetFogBytes(
            camGetNo(),
            &fog_near,
            &fog_far,
            &fog_max_near,
            &fog_r,
            &fog_g,
            &fog_b,
            &fog_wave
        );
        jfgEmitMainDlCmd(
            JFG_GFX_CMD_SETFOGCOLOR,
            ((u32)fog_r << 24) | ((u32)fog_g << 16) | ((u32)fog_b << 8) | 0xFFU
        );
        jfgEmitFogMultiplierOffset(fog_near, fog_far);
    }

    jfgEmitMainDlCmd(JFG_GFX_CMD_SETPRIMCOLOR, JFG_GFX_COLOR_WHITE_RGBA);
    jfgEmitMainDlCmd(JFG_GFX_CMD_SETENVCOLOR, JFG_GFX_COLOR_WHITE_RGBA);
    gEngineDataVar_52 = 0U;
    return NULL;
}

void objPrintObject(BytePtr *dl_ptr, BytePtr *mtx_ptr, BytePtr *vtx_ptr, OpaquePtr obj_raw) {
    const Wave4bObjectsJfgAnimObject *obj = obj_raw;

    if ((obj->flags_06 & JFG_OBJ_FLAG_HIDDEN_MASK) == 0) {
        s32 *obj_words = obj_raw;
        gEngineStateVar_80 = jfgPtrToWord(*dl_ptr);
        gEngineStateVar_81 = jfgPtrToWord(*mtx_ptr);
        gEngineStateVar_82 = jfgPtrToWord(*vtx_ptr);
        objects_helper_20(obj_words);
        *dl_ptr = jfgWordToBytePtr(gEngineStateVar_80);
        *mtx_ptr = jfgWordToBytePtr(gEngineStateVar_81);
        *vtx_ptr = jfgWordToBytePtr(gEngineStateVar_82);
    }
}
