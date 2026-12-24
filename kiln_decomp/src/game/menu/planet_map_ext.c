/* Swept-sphere polygon plane intersection and surface response against the active collision polylist. */

#include "game_api.h"
#include "subsystems/wave3b_menu_render_b06.h"

static void hitComputePrevPosInObjSpace(
    JfgHitColObj *obj,
    JfgHitObjState *state,
    const Vec3f *prev_pos,
    Vec3f *out_prev_pos
) {
    u8 mtx_idx = state->active_mtx_idx;

    if (obj->obj_type == JFG_HIT_OBJ_TYPE_DYNAMIC_37) {
        *out_prev_pos = *prev_pos;
        hitTrapDynamicObjPrevPos(obj, out_prev_pos);
    } else if (state->has_prev_mtx != 0) {
        Vec3f local_pt = {0.0f, 0.0f, 0.0f};
        mathMtxXFMF(
            &state->inv_matrices[mtx_idx ^ 1U],
            prev_pos->x,
            prev_pos->y,
            prev_pos->z,
            &local_pt.x,
            &local_pt.y,
            &local_pt.z
        );
        mathMtxXFMF(
            &state->fwd_matrices[mtx_idx],
            local_pt.x,
            local_pt.y,
            local_pt.z,
            &out_prev_pos->x,
            &out_prev_pos->y,
            &out_prev_pos->z
        );
    } else {
        *out_prev_pos = *prev_pos;
    }
}

static s32 hitPointInsideTriEdges(
    const JfgHitCollisionData *col_data,
    const JfgHitTriPlaneInfo *tri_info,
    const Vec3f *local_hit,
    f32 edge_tol
) {
    s32 edge_idx = 0;

    for (edge_idx = 0; edge_idx < 3; edge_idx++) {
        u16 raw_edge = tri_info->edge_planes[edge_idx];
        u16 flip_bit = raw_edge & JFG_HIT_EDGE_FLIP_BIT;
        const Vec4f *edge_plane = &col_data->planes[raw_edge ^ flip_bit];
        f32 edge_dist = (edge_plane->x * local_hit->x) +
                        (edge_plane->y * local_hit->y) +
                        (edge_plane->z * local_hit->z) +
                        edge_plane->w;

        if (flip_bit != 0U) {
            edge_dist = -edge_dist;
        }
        if (edge_dist > edge_tol) {
            return 0;
        }
    }

    return 1;
}

static void hitApplyPlaneResponse(
    Vec3f *cur_pos,
    JfgHitResult *hit_out,
    const Vec3f *hit_pt,
    const Vec3f *normal,
    f32 plane_d,
    f32 cur_dist,
    f32 radius,
    u16 flags
) {
    if ((flags & JFG_HIT_TEST_PUSH_MASK) != 0U) {
        if ((flags & JFG_HIT_TEST_SPHERE_FLAG) != 0U) {
            f32 pushed_radius = radius + hitBitsToFloat(gEngineDataVar_1017);
            cur_pos->x = (pushed_radius * normal->x) + hit_pt->x;
            cur_pos->y = (pushed_radius * normal->y) + hit_pt->y;
            cur_pos->z = (pushed_radius * normal->z) + hit_pt->z;
        } else {
            f32 push = gEngineDataVar_1018 - cur_dist;
            cur_pos->x += push * normal->x;
            cur_pos->y += push * normal->y;
            cur_pos->z += push * normal->z;
        }

        hit_out->hit_normal = *normal;

        if (gEngineDataVar_1019 <= normal->y) {
            hit_out->hit_flags |= JFG_HIT_FLAG_FLOOR;
        } else if (normal->y <= hitBitsToFloat(gEngineDataVar_1020)) {
            hit_out->hit_flags |= JFG_HIT_FLAG_CEIL;
        } else {
            hit_out->hit_flags |= JFG_HIT_FLAG_WALL;
        }
    } else if (gEngineDataVar_1021 <= normal->y) {
        cur_pos->y = (-(((cur_pos->z * normal->z) + (normal->x * cur_pos->x)) + plane_d) / normal->y) +
                     hitBitsToFloat(gEngineDataVar_1022);
        hit_out->hit_normal = *normal;
        hit_out->hit_flags |= JFG_HIT_FLAG_FLOOR;
    } else if (normal->y <= gEngineDataVar_1023) {
        f32 push = gEngineDataVar_1024 - cur_dist;
        cur_pos->x += push * normal->x;
        cur_pos->y += push * normal->y;
        cur_pos->z += push * normal->z;
        hit_out->hit_flags |= JFG_HIT_FLAG_CEIL;
    } else {
        f32 neg_dist = -cur_dist;
        Vec3f proj_pos = {0.0f, 0.0f, 0.0f};
        f32 dx = 0.0f;
        f32 dy = 0.0f;
        f32 dz = 0.0f;
        f32 cos_slope = 0.0f;

        proj_pos.x = cur_pos->x + (neg_dist * normal->x);
        proj_pos.y = cur_pos->y + (neg_dist * normal->y);
        proj_pos.z = cur_pos->z + (neg_dist * normal->z);

        dx = cur_pos->x - proj_pos.x;
        dy = cur_pos->y - proj_pos.y;
        dz = cur_pos->z - proj_pos.z;

        cos_slope = Cosf((s16)Arctanf(dy, sqrtf((dx * dx) + (dz * dz))));
        if (cos_slope != 0.0f) {
            f32 horiz_push = (neg_dist + gEngineDataVar_1025) / cos_slope;
            f32 horiz_len = sqrtf((normal->x * normal->x) + (normal->z * normal->z));
            cur_pos->x += horiz_push * (normal->x / horiz_len);
            cur_pos->z += horiz_push * (normal->z / horiz_len);
        } else {
            *cur_pos = proj_pos;
        }

        hit_out->hit_flags |= JFG_HIT_FLAG_WALL;
    }
}

static void hitRecordObjContact(
    JfgHitColObj *ignore_obj,
    JfgHitObjState *cur_state,
    Mtx44 *cur_inv_mtx,
    const Vec3f *cur_pos,
    const JfgHitResult *hit_out,
    u16 flags
) {
    if ((cur_state->contacts != NULL) &&
        ((hit_out->hit_flags & JFG_HIT_FLAG_FLOOR) != 0U) &&
        (cur_state->contact_count < JFG_HIT_MAX_CONTACTS)) {
        JfgHitContact *contact = &cur_state->contacts[cur_state->contact_count];
        mathMtxXFMF(
            cur_inv_mtx,
            cur_pos->x,
            cur_pos->y,
            cur_pos->z,
            &contact->local_pos.x,
            &contact->local_pos.y,
            &contact->local_pos.z
        );
        contact->obj_vel = ignore_obj->vel_or_delta;
        contact->flags_byte = (s8)flags;
        cur_state->contact_count += 1U;
    }

    switch (ignore_obj->obj_type) {
        case JFG_HIT_OBJ_TYPE_A4:
            cur_state->accum_130 += JFG_HIT_ACCUM_A4_STEP;
            break;
        case JFG_HIT_OBJ_TYPE_A5:
            cur_state->accum_130 += JFG_HIT_ACCUM_A5_STEP;
            break;
        case JFG_HIT_OBJ_TYPE_AA:
        case JFG_HIT_OBJ_TYPE_AC:
            cur_state->accum_130 += ignore_obj->hitbox->surface_param_06;
            break;
        default:
            break;
    }

    cur_state->touched_flag_12A = 1;
}

s32 hitPolyPlaneTest(
    OpaquePtr ignore_obj_raw,
    OpaquePtr prev_pos_raw,
    OpaquePtr cur_pos_raw,
    OpaquePtr hit_out_raw,
    f32 radius,
    u16 flags,
    f32 edge_tol
) {
    JfgHitColObj *ignore_obj = ignore_obj_raw;
    const Vec3f *prev_pos = prev_pos_raw;
    Vec3f *cur_pos = cur_pos_raw;
    JfgHitResult *hit_out = hit_out_raw;
    OpaquePtr *poly_list = hitGetPolyList();
    const s16 *batch_indices = hitGetBatchIndexTable();
    JfgHitColObj *cur_obj = NULL;
    JfgHitObjState *cur_state = NULL;
    Wave3bMenuRenderJfgHitModelDef *cur_model_def = NULL;
    JfgHitCollisionData *cur_col_data = NULL;
    Mtx44 *cur_inv_mtx = NULL;
    f32 cur_obj_scale = 1.0f;
    Vec3f local_prev_pos = {0.0f, 0.0f, 0.0f};
    s32 hit_found = 0;
    s32 poly_idx = 0;

    for (poly_idx = 0; poly_idx < gEngineStateVar_585; poly_idx++) {
        OpaquePtr raw_entry = poly_list[poly_idx];
        JfgHitTriPlaneInfo *tri_info = NULL;
        Vec4f xform_plane = {0.0f, 0.0f, 0.0f, 0.0f};
        Vec3f normal = {0.0f, 0.0f, 0.0f};
        Vec3f move_delta = {0.0f, 0.0f, 0.0f};
        Vec3f hit_pt = {0.0f, 0.0f, 0.0f};
        Vec3f local_hit = {0.0f, 0.0f, 0.0f};
        f32 plane_d = 0.0f;
        f32 cur_dist = 0.0f;
        f32 prev_dist = 0.0f;
        f32 t = 0.0f;

        if (hitIsPolyListObjMarker(raw_entry) != 0) {
            Wave3bMenuRenderJfgHitModelInst *model_inst = NULL;

            cur_obj = hitDecodePolyListObj(raw_entry);
            cur_state = cur_obj->state;
            model_inst = cur_obj->models[cur_state->model_slot_idx];
            cur_model_def = model_inst->model_def;
            cur_col_data = (model_inst->col_override != NULL)
                ? model_inst->col_override
                : cur_model_def->col_data;
            cur_inv_mtx = &cur_state->inv_matrices[cur_state->active_mtx_idx];
            cur_obj_scale = cur_obj->scale;
            edge_tol /= cur_obj_scale;

            hitComputePrevPosInObjSpace(cur_obj, cur_state, prev_pos, &local_prev_pos);
            continue;
        }

        if ((cur_obj == NULL) || (cur_obj == ignore_obj)) {
            continue;
        }

        tri_info = raw_entry;
        matrixTransposeVectorMultiply(
            cur_inv_mtx,
            &cur_col_data->planes[tri_info->plane_idx],
            &xform_plane
        );

        normal.x = xform_plane.x * cur_obj_scale;
        normal.y = xform_plane.y * cur_obj_scale;
        normal.z = xform_plane.z * cur_obj_scale;
        plane_d = (xform_plane.w * cur_obj_scale) - radius;

        cur_dist = (normal.x * cur_pos->x) + (normal.y * cur_pos->y) + (normal.z * cur_pos->z) + plane_d;
        if (cur_dist >= 0.0f) {
            continue;
        }

        prev_dist = (normal.x * local_prev_pos.x) +
                    (normal.y * local_prev_pos.y) +
                    (normal.z * local_prev_pos.z) +
                    plane_d;
        if (prev_dist < 0.0f) {
            continue;
        }

        t = prev_dist / (prev_dist - cur_dist);
        move_delta.x = (cur_pos->x - local_prev_pos.x) * t;
        move_delta.y = (cur_pos->y - local_prev_pos.y) * t;
        move_delta.z = (cur_pos->z - local_prev_pos.z) * t;

        hit_pt.x = (local_prev_pos.x + move_delta.x) - (radius * normal.x);
        hit_pt.y = (local_prev_pos.y + move_delta.y) - (radius * normal.y);
        hit_pt.z = (local_prev_pos.z + move_delta.z) - (radius * normal.z);

        mathMtxXFMF(
            cur_inv_mtx,
            hit_pt.x,
            hit_pt.y,
            hit_pt.z,
            &local_hit.x,
            &local_hit.y,
            &local_hit.z
        );

        if (hitPointInsideTriEdges(cur_col_data, tri_info, &local_hit, edge_tol) == 0) {
            continue;
        }

        hit_out->dist_sq = (move_delta.x * move_delta.x) +
                           (move_delta.y * move_delta.y) +
                           (move_delta.z * move_delta.z);
        hit_found = 1;

        hitApplyPlaneResponse(cur_pos, hit_out, &hit_pt, &normal, plane_d, cur_dist, radius, flags);

        hit_out->plane_normal = normal;
        hit_out->surface_type_24 = 0;
        hit_out->surface_flags = cur_model_def->batches[batch_indices[poly_idx]].flags;

        if (cur_obj != hit_out->hit_obj) {
            hit_out->hit_obj = cur_obj;
            hit_out->hit_count += 1;
        }

        if (ignore_obj != NULL) {
            hitRecordObjContact(ignore_obj, cur_state, cur_inv_mtx, cur_pos, hit_out, flags);
        }

        break;
    }

    return hit_found;
}
