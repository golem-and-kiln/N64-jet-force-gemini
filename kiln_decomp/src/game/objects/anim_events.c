/* Object animation/render dispatch, texture UV scrolling, Z-sorting, and player/table queries. */

#include "game_api.h"
#include "subsystems/wave4b_objects_b00.h"

void objUndoPlayerTumble(OpaquePtr obj_raw) {
    JfgAnimObject *obj = obj_raw;

    if (obj->obj_type == JFG_OBJ_TYPE_PLAYER) {
        JfgAnimPlayerState *player_state = obj->player_state;

        obj->rot_x = (s16)(obj->rot_x - player_state->tumble_rot_x);
        obj->rot_y = (s16)(obj->rot_y - player_state->tumble_rot_y);
        obj->rot_z = (s16)(obj->rot_z - player_state->tumble_rot_z);
        obj->pos.y -= gEngineStateVar_108;
    }
}

void objects_helper_19(OpaquePtr obj_raw) {
    JfgAnimObject *obj = obj_raw;
    f32 scale_factor = 1.0f;

    if (obj->obj_type == JFG_OBJ_TYPE_PLAYER) {
        JfgAnimPlayerState *player_state = obj->player_state;

        scale_factor = player_state->scale_factor;
        player_state->render_timer_197 = JFG_OBJ_PLAYER_TIMER_RESET;
    }
    gEngineStateVar_104 = scale_factor;
}

void objects_helper_20(s32 *obj_raw) {
    JfgAnimObject *obj = jfgAnimObjFromWordPtr(obj_raw);

    objects_helper_19(obj);

    switch (obj->obj_type) {
    case JFG_OBJ_TYPE_SHOT_72:
    case JFG_OBJ_TYPE_SHOT_4E:
        TrapDanglingJump(&gEngineStateVar_80, jfgAnimU32AsS32WordPtr(&gEngineStateVar_81), jfgAnimOpaqueAsF32Bits(obj));
        return;
    case JFG_OBJ_TYPE_OVERLAY_81:
        TrapDanglingJump(&gEngineStateVar_80, jfgAnimU32AsS32WordPtr(&gEngineStateVar_81), jfgAnimU32VarAsF32Bits(&gEngineStateVar_82));
        return;
    case JFG_OBJ_TYPE_DOOR:
        objDrawDoor(jfgAnimObjAsBytePtrArr(obj));
        return;
    case JFG_OBJ_TYPE_ELEVATED_7A: {
        f32 saved_y = obj->pos.y;

        obj->pos.y = saved_y + JFG_OBJ_ELEVATED_Y_OFFSET;
        objPrintModelObject(jfgAnimObjAsBytePtrArr(obj));
        obj->pos.y = saved_y;
        return;
    }
    default:
        break;
    }

    switch ((s32)obj->def->render_mode) {
    case JFG_OBJ_RENDER_MODEL:
        objPrintModelObject(jfgAnimObjAsBytePtrArr(obj));
        break;
    case JFG_OBJ_RENDER_HELPER15:
        objects_helper_15(jfgAnimObjAsBytePtrArr(obj));
        break;
    case JFG_OBJ_RENDER_CUSTOM:
        objPrintCustomObject(jfgAnimObjAsBytePtrArr(obj));
        break;
    default:
        break;
    }
}

void objScrollTexture(OpaquePtr obj_raw, s32 dt) {
    JfgAnimObject *obj = obj_raw;
    JfgAnimObjectDef *def = obj->def;
    s16 scroll_u = (s16)(def->scroll_u_speed * dt);
    s16 scroll_v = (s16)(def->scroll_v_speed * dt);
    u8 target_part = def->scroll_part_idx;
    u8 target_tex_idx = def->scroll_tex_idx;
    s32 part_start;
    s32 part_end;
    s32 part_idx;

    if ((target_part != JFG_OBJ_TEXSCROLL_ALL_PARTS) && ((s32)target_part >= (s32)def->part_count)) {
        return;
    }

    if (target_part == JFG_OBJ_TEXSCROLL_ALL_PARTS) {
        part_start = 0;
        part_end = (s32)def->part_count;
    } else {
        part_start = (s32)target_part;
        part_end = part_start + 1;
    }

    for (part_idx = part_start; part_idx < part_end; part_idx++) {
        Wave4bObjectsJfgModelData *model = obj->part_slots[part_idx]->model;

        if ((s32)target_tex_idx < (s32)model->num_textures) {
            const JfgTexScrollHeader *tex = model->textures[target_tex_idx].tex;
            s32 u_mask = ((s32)tex->width_units << JFG_OBJ_TEX_FIXED_SHIFT) - 1;
            s32 v_mask = ((s32)tex->height_units << JFG_OBJ_TEX_FIXED_SHIFT) - 1;
            s32 num_batches = (s32)model->num_batches;
            s32 batch_idx;

            for (batch_idx = 0; batch_idx < num_batches; batch_idx++) {
                const Wave4bObjectsJfgModelBatch *batch = &model->batches[batch_idx];

                if (batch->tex_idx == target_tex_idx) {
                    s32 tri_idx;

                    for (tri_idx = (s32)batch->tri_start; tri_idx < (s32)model->batches[batch_idx + 1].tri_start; tri_idx++) {
                        Wave4bObjectsJfgModelTri *tri = &model->tris[tri_idx];

                        if (scroll_u != 0) {
                            s16 old_u0 = tri->u0;
                            s16 du1 = (s16)(tri->u1 - old_u0);
                            s16 du2 = (s16)(tri->u2 - old_u0);
                            s16 new_u0 = (s16)((old_u0 + scroll_u) & u_mask);

                            tri->u0 = new_u0;
                            tri->u1 = (s16)(new_u0 + du1);
                            tri->u2 = (s16)(new_u0 + du2);
                        }
                        if (scroll_v != 0) {
                            s16 old_v0 = tri->v0;
                            s16 dv1 = (s16)(tri->v1 - old_v0);
                            s16 dv2 = (s16)(tri->v2 - old_v0);
                            s16 new_v0 = (s16)((old_v0 + scroll_v) & v_mask);

                            tri->v0 = new_v0;
                            tri->v1 = (s16)(new_v0 + dv1);
                            tri->v2 = (s16)(new_v0 + dv2);
                        }
                    }
                }
            }
        }
    }
}

s16 objPartInv(s32 *out_count) {
    JfgAnimObject **obj_list;
    s32 min_idx;
    s32 max_idx;
    s32 left;
    s32 right;

    *out_count = gEngineStateVar_73;
    if (gEngineStateVar_78 != 0) {
        return gEngineStateVar_78;
    }

    obj_list = jfgAnimGetObjList();
    min_idx = gEngineStateVar_74;
    max_idx = gEngineStateVar_73 - 1;
    left = min_idx;
    right = max_idx;

    while (left <= right) {
        while ((left <= max_idx) && ((obj_list[left]->def->flags_14 & JFG_OBJ_DEF_FLAG_TRANSLUCENT) != 0U)) {
            left++;
        }
        while ((right >= min_idx) && ((obj_list[right]->def->flags_14 & JFG_OBJ_DEF_FLAG_TRANSLUCENT) == 0U)) {
            right--;
        }
        if (left < right) {
            JfgAnimObject *swap_tmp = obj_list[left];

            obj_list[left] = obj_list[right];
            obj_list[right] = swap_tmp;
            left++;
            right--;
        }
    }

    gEngineStateVar_78 = (s16)left;
    return (s16)left;
}

void objZsortGroup(s32 start_idx, s32 end_idx) {
    JfgAnimObject **obj_list = jfgAnimGetObjList();
    s32 span = end_idx - start_idx;
    s32 pass;
    s32 i;

    if (span <= 0) {
        return;
    }

    for (i = 0; i <= span; i++) {
        JfgAnimObject *obj = obj_list[start_idx + i];

        if (obj != NULL) {
            obj->sort_z = -camGetProjZ(obj->pos.x, obj->pos.y, obj->pos.z);
        }
    }

    for (pass = span; pass > 0; pass--) {
        s32 sorted = TRUE;
        JfgAnimObject *cur = obj_list[start_idx];

        for (i = 0; i < pass; i++) {
            JfgAnimObject *next = obj_list[start_idx + i + 1];

            if (next->sort_z < cur->sort_z) {
                obj_list[start_idx + i] = next;
                obj_list[start_idx + i + 1] = cur;
                sorted = FALSE;
            } else {
                cur = next;
            }
        }
        if (sorted) {
            break;
        }
    }
}

s32 objGetPlayerlist(s32 *out_count) {
    *out_count = gEngineStateVar_92;
    return jfgAnimBytePtrArrAsS32(playerlist);
}

void objAddAnimPlayer(s32 player_obj) {
    s32 *anim_players = animplayerlist;

    anim_players[gEngineStateVar_94] = player_obj;
    gEngineStateVar_94 += 1;
}

s32 objGetAnimPlayerlist(s32 *out_count) {
    *out_count = gEngineStateVar_94;
    return jfgAnimOpaqueAsS32(animplayerlist);
}

s32 objGetPlayerNo(s32 player_idx) {
    if ((gEngineStateVar_92 == 0) || (player_idx < 0) || (player_idx >= gEngineStateVar_92)) {
        return 0;
    }
    return jfgAnimBytePtrAsS32(playerlist[player_idx]);
}

void setObjectViewNormal(f32 x, f32 y, f32 z) {
    Vec3s *view_normal = jfgAnimGetViewNormalVec();
    f32 length = sqrtf((x * x) + (y * y) + (z * z));

    if (length != 0.0f) {
        f32 scale = JFG_OBJ_VIEW_NORMAL_SCALE / length;

        x *= scale;
        y *= scale;
        z *= scale;
    }

    view_normal->x = (s16)(s32)x;
    view_normal->y = (s16)(s32)y;
    view_normal->z = (s16)(s32)z;
}

s32 objGetTable(s32 table_idx) {
    const s32 *table_offsets;
    const s32 *tables;

    if ((table_idx < 0) || (table_idx >= Fmax)) {
        return jfgAnimOpaqueAsS32(Ftables);
    }

    table_offsets = Findex;
    tables = Ftables;
    return jfgAnimS32ArrElemAsS32(&tables[table_offsets[table_idx]]);
}

void objSetAnimGroup(s16 group_id) {
    gEngineStateVar_77 = group_id;
}
