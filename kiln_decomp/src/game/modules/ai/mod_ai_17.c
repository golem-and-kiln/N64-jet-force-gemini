/* Jet Force Gemini smart squadron navigation: region-edge avoidance, object-bounds detouring, and target slot caching. */

#include <math.h>
#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b11.h"

static s32 jfgIsCombatAngleBlocked(f32 pt_x, f32 pt_z) {
    if (gMod155_squadroncontrolsmart_bss_21 != 0) {
        JfgSmartObject *squaddie = jfgGetSmartSquaddieObj();
        s16 angle_to_squaddie = (s16)(Arctanf(squaddie->pos.z - pt_z,
                                              squaddie->pos.x - pt_x) - 0x8000);
        s16 diff = (s16)mathDiffAngle((s16)gMod155_squadroncontrolsmart_bss_22, angle_to_squaddie);
        s32 abs_diff = (diff < 0) ? -diff : diff;

        if (abs_diff < JFG_SMART_COMBAT_ANGLE_LIMIT) {
            return 1;
        }
    }
    return 0;
}

static s32 jfgIsNavSegmentValid(s16 ax, s16 az, s16 bx, s16 bz) {
    if (DoesLineCrossRegion((f32)ax, (f32)az, (f32)bx, (f32)bz,
                            (u32)gMod155_squadroncontrolsmart_bss_18,
                            NULL, -1, 0xFFU) != 0) {
        return 0;
    }
    if (squadroncontrolsmart_step_2((f32)bx, (f32)bz, jfgGetCurrentSmartRegion()) == 0) {
        return 0;
    }
    if (jfgIsCombatAngleBlocked((f32)ax, (f32)az) != 0) {
        return 0;
    }
    return 1;
}

static void jfgActivateSmartSlot(JfgSquadSmartSlot *slot, JfgSmartObject *target_obj,
                                 BytePtr *target_obj_raw) {
    JfgSmartSquadState *squad_state = jfgGetSmartSquadState();
    s16 target_x = (s16)(s32)target_obj->pos.x;
    s16 target_z = (s16)(s32)target_obj->pos.z;

    slot->target_x = target_x;
    slot->target_z = target_z;
    if ((squad_state->squad_mode_a == JFG_SMART_MODE_COMBAT_ALT) ||
        (squad_state->squad_mode_b == JFG_SMART_MODE_COMBAT_ALT)) {
        gMod155_squadroncontrolsmart_bss_21 = 1;
    } else {
        gMod155_squadroncontrolsmart_bss_21 = 0;
    }
    slot->combat_flag = (u8)gMod155_squadroncontrolsmart_bss_21;
    squadroncontrolsmart_step_5(target_x, target_z, target_obj_raw);
    slot->record_count = (u8)gMod155_squadroncontrolsmart_data_1;
}

s32 squadroncontrolsmart_step_3(f32 x, f32 z, OpaquePtr obj_raw, s32 region_idx) {
    JfgSmartObject *obj = obj_raw;
    JfgSmartObjModel *model = obj->model;
    JfgSmartObject *squaddie = jfgGetSmartSquaddieObj();
    f32 center_x = (model->bounds_x_min + model->bounds_x_max) * 0.5f;
    f32 span_x = model->bounds_x_max - model->bounds_x_min;
    f32 center_z = (model->bounds_z_min + model->bounds_z_max) * 0.5f;
    f32 span_z = model->bounds_z_max - model->bounds_z_min;
    f32 diag_len = sqrtf((span_z * span_z) + (span_x * span_x));
    f32 clearance = squaddie->hitbox->radius_xz + JFG_SMART_CLEARANCE_PAD;
    s16 approach_angle = (s16)(Arctanf(x - center_x, z - center_z) - 0x8000);
    f32 probe_dist = (diag_len * 0.5f) + clearance;
    s16 start_x = (s16)(s32)((Sinf((u32)(s32)approach_angle) * probe_dist) + center_x);
    s16 start_z = (s16)(s32)((Cosf((s32)approach_angle) * probe_dist) + center_z);
    s32 side = 0;

    if (squadroncontrolsmart_step_2((f32)start_x, (f32)start_z, jfgGetCurrentSmartRegion()) == 0) {
        return 2;
    }

    for (side = 1; side >= 0; side--) {
        s32 side_offset = (side != 0) ? -0x4000 : 0x4000;
        s16 end_angle = (s16)(side_offset + approach_angle);
        s16 end_x = (s16)(s32)((Sinf((u32)(s32)end_angle) * diag_len) + (f32)start_x);
        s16 end_z = (s16)(s32)((Cosf((s32)end_angle) * diag_len) + (f32)start_z);

        if (jfgIsCombatAngleBlocked((f32)start_x, (f32)start_z) == 0) {
            f32 dx = (f32)start_x - x;
            f32 dz = (f32)start_z - z;
            s32 dist_sq_i32 = jfgClampDistSqToS32((dx * dx) + (dz * dz));

            return squadroncontrolsmart_step_1(start_x, start_z, end_x, end_z,
                                               (region_idx << 16) + side, dist_sq_i32);
        }
    }

    return 0;
}

void squadroncontrolsmart_step_4(s16 x, s16 z, BytePtr *region_raw) {
    JfgSmartRegion *region = jfgSmartRegionFromBytePtrPtr(region_raw);
    s32 region_idx = jfgGetRegionIndex(region);
    s32 vertex_count = region->vertex_count;
    JfgSmartObject *squaddie = jfgGetSmartSquaddieObj();
    f32 clearance = squaddie->hitbox->radius_xz + JFG_SMART_CLEARANCE_PAD;
    s32 edge_idx = 0;

    if (vertex_count == 0) {
        return;
    }

    for (edge_idx = vertex_count - 1; edge_idx >= 0; edge_idx--) {
        s32 v0_idx = (vertex_count - 1) - edge_idx;
        Wave7ModsAiJfgRegionVertex *v0 = &region->vertices[v0_idx];
        Wave7ModsAiJfgRegionVertex *v1 = (edge_idx != 0) ? (v0 + 1) : &region->vertices[0];
        s16 angle0 = (s16)(Arctanf((f32)(z - v0->z), (f32)(x - v0->x)) - 0x8000);
        s16 angle1 = (s16)(Arctanf((f32)(z - v1->z), (f32)(x - v1->x)) - 0x8000);
        s32 dx0 = v0->x - x;
        s32 dz0 = v0->z - z;
        s32 dx1 = v1->x - x;
        s32 dz1 = v1->z - z;
        u32 dist0_sq = (u32)((dx0 * dx0) + (dz0 * dz0));
        u32 dist1_sq = (u32)((dx1 * dx1) + (dz1 * dz1));
        Wave7ModsAiJfgRegionVertex *v_near = NULL;
        Wave7ModsAiJfgRegionVertex *v_far = NULL;
        s16 near_angle = 0;
        s16 edge_angle = 0;
        s16 half_diff = 0;
        s16 bisector_angle = 0;
        s16 probe_x = 0;
        s16 probe_z = 0;
        s32 far_side = 0;
        u32 best_dist_sq = 0;
        f32 corner_dist = 0.0f;
        f32 outer_dist = 0.0f;

        if ((s16)mathDiffAngle(angle0, angle1) >= JFG_SMART_MIN_EDGE_DIFF_ANGLE) {
            continue;
        }

        if (dist0_sq < dist1_sq) {
            best_dist_sq = dist0_sq;
            v_near = v0;
            v_far = v1;
            near_angle = angle0;
            far_side = 0;
        } else {
            best_dist_sq = dist1_sq;
            v_near = v1;
            v_far = v0;
            near_angle = angle1;
            far_side = 1;
        }

        edge_angle = (s16)(Arctanf((f32)(v_near->z - v_far->z), (f32)(v_near->x - v_far->x)) - 0x8000);
        half_diff = (s16)(mathDiffAngle(edge_angle, near_angle) >> 1);
        corner_dist = clearance / Sinf((u32)(s32)half_diff);
        if (far_side != 0) {
            bisector_angle = (s16)(half_diff + edge_angle - 0x8000);
        } else {
            bisector_angle = (s16)(half_diff + edge_angle);
        }

        outer_dist = corner_dist + clearance;
        probe_x = (s16)(s32)((Cosf((s32)bisector_angle) * outer_dist) + (f32)v_near->x);
        probe_z = (s16)(s32)((Sinf((u32)(s32)bisector_angle) * outer_dist) + (f32)v_near->z);
        if (squadroncontrolsmart_step_2((f32)probe_x, (f32)probe_z, jfgGetCurrentSmartRegion()) == 0) {
            continue;
        }

        {
            s16 pt_a_x = (s16)(s32)((Cosf((s32)bisector_angle) * corner_dist) + (f32)v_near->x);
            s16 pt_a_z = (s16)(s32)((Sinf((u32)(s32)bisector_angle) * corner_dist) + (f32)v_near->z);
            s16 reflected_angle = (s16)(near_angle - mathDiffAngle(near_angle, bisector_angle));
            s16 pt_b_x = (s16)(s32)((Cosf((s32)reflected_angle) * corner_dist) + (f32)v_near->x);
            s16 pt_b_z = (s16)(s32)((Sinf((u32)(s32)reflected_angle) * corner_dist) + (f32)v_near->z);

            if (jfgIsNavSegmentValid(pt_a_x, pt_a_z, pt_b_x, pt_b_z) != 0) {
                squadroncontrolsmart_step_1(pt_a_x, pt_a_z, pt_b_x, pt_b_z,
                                            (region_idx << 16) + edge_idx, (s32)best_dist_sq);
            } else {
                s16 perp_angle = (far_side != 0) ? (s16)(-0x8000 - edge_angle) : (s16)(-edge_angle);
                s16 off_x = (s16)(s32)((Sinf((u32)(s32)perp_angle) * clearance) + (f32)v_near->x);
                s16 off_z = (s16)(s32)((Cosf((s32)perp_angle) * clearance) + (f32)v_near->z);
                s16 seg_end_x = (s16)(pt_a_x + ((off_x - pt_a_x) * 2));
                s16 seg_end_z = (s16)(pt_a_z + ((off_z - pt_a_z) * 2));
                s16 seg_angle = 0;
                s32 dx_b = 0;
                s32 dz_b = 0;
                f32 seg_len = 0.0f;
                f32 ext_len = 0.0f;

                pt_b_x = seg_end_x;
                pt_b_z = seg_end_z;
                DoLinesIntersect(x, z,
                                 v_near->x + ((v_near->x - x) * 4),
                                 v_near->z + ((v_near->z - z) * 4),
                                 pt_a_x, pt_a_z, seg_end_x, seg_end_z,
                                 &pt_b_x, &pt_b_z);

                dx_b = pt_b_x - pt_a_x;
                dz_b = pt_b_z - pt_a_z;
                seg_angle = (s16)Arctanf((f32)dx_b, (f32)dz_b);
                seg_len = sqrtf((f32)((dx_b * dx_b) + (dz_b * dz_b)));
                ext_len = seg_len + clearance;
                pt_b_x = (s16)(s32)((Sinf((u32)(s32)seg_angle) * ext_len) + (f32)pt_a_x);
                pt_b_z = (s16)(s32)((Cosf((s32)seg_angle) * ext_len) + (f32)pt_a_z);

                if (jfgIsNavSegmentValid(pt_a_x, pt_a_z, pt_b_x, pt_b_z) != 0) {
                    squadroncontrolsmart_step_1(pt_a_x, pt_a_z, pt_b_x, pt_b_z,
                                                (region_idx << 16) + edge_idx, (s32)best_dist_sq);
                }
            }
        }
    }
}

void squadroncontrolsmart_step_5(s16 target_x, s16 target_z, BytePtr *target_obj_raw) {
    JfgSmartObject *target_obj = jfgSmartObjFromBytePtrPtr(target_obj_raw);
    JfgSmartSquadState *squad_state = jfgGetSmartSquadState();
    s32 region_word = GetRegion((s32)squad_state->region_idx);
    JfgSmartRegion *main_region = jfgSmartRegionFromWord(region_word);
    JfgSmartRegion *sub = NULL;
    JfgSmartObject **squad_list = NULL;
    s32 squad_count = 0;
    s32 squad_idx = 0;

    gMod155_squadroncontrolsmart_data_1 = 0;
    gMod155_squadroncontrolsmart_bss_18 = region_word;
    squadroncontrolsmart_step_4(target_x, target_z, jfgSmartRegionAsBytePtrPtr(main_region));

    sub = main_region->next;
    while (sub != NULL) {
        if (((sub->flags & JFG_SMART_REGION_FLAG_ACTIVE) != 0) &&
            ((sub->flags & JFG_SMART_REGION_FLAG_DISABLED) == 0)) {
            JfgSmartObject *attached = sub->attached_obj;

            if (attached == NULL) {
                squadroncontrolsmart_step_4(target_x, target_z, jfgSmartRegionAsBytePtrPtr(sub));
            } else if ((attached->obj_type != JFG_SMART_OBJ_TYPE_SPECIAL) ||
                       (attached->flags_3A < 2)) {
                if ((sub->flags & JFG_SMART_REGION_FLAG_OBJECT) != 0) {
                    squadroncontrolsmart_step_3((f32)target_x, (f32)target_z,
                                                attached, jfgGetRegionIndex(sub));
                } else {
                    squadroncontrolsmart_step_4(target_x, target_z, jfgSmartRegionAsBytePtrPtr(sub));
                }
            }
        }
        sub = sub->next;
    }

    squad_list = jfgGetSmartSquadronList(&squad_count);
    for (squad_idx = squad_count - 1; squad_idx >= 0; squad_idx--) {
        JfgSmartObject *squad_obj = squad_list[squad_idx];
        JfgSmartSquadState *curr_squad_state = jfgGetObjSquadState(squad_obj);
        JfgSmartObject *member = curr_squad_state->member_head;

        while (member != NULL) {
            JfgSmartMemberState *member_state = jfgGetObjMemberState(member);

            if ((member->queued_for_removal == 0) && (member_state->target_obj == target_obj)) {
                s32 record_count = gMod155_squadroncontrolsmart_data_1;
                Wave7ModsAiJfgSquadSmartRecord *records = jfgGetSquadSmartRecords();
                JfgSmartNavState *nav = member_state->nav_state;
                s32 rec_idx = 0;

                if (nav != NULL) {
                    for (rec_idx = 0; rec_idx < record_count; rec_idx++) {
                        if (records[rec_idx].param4 == nav->record_id) {
                            records[rec_idx].flags_10 =
                                ((s32)curr_squad_state->squad_id << 16) +
                                (s32)member_state->member_idx + 1;
                            break;
                        }
                    }
                }
            }
            member = member_state->next_member;
        }
    }
}

void squadroncontrolsmart_step_6(BytePtr *target_obj_raw) {
    JfgSmartObject *target_obj = jfgSmartObjFromBytePtrPtr(target_obj_raw);
    JfgSquadSmartSlot *slots = jfgGetSquadSmartSlots();
    s32 i = 0;

    if (target_obj->obj_type == JFG_SMART_OBJ_TYPE_ACTOR) {
        JfgSmartMemberState *target_state = jfgGetObjMemberState(target_obj);

        if ((target_state->flags_00 & JFG_SMART_MEMBER_FLAG0_DEAD_OR_OFF) != 0) {
            gMod155_squadroncontrolsmart_bss_2 = NULL;
            gMod155_squadroncontrolsmart_data_1 = 0;
            return;
        }
    }

    for (i = 0; i < JFG_SMART_SLOT_COUNT; i++) {
        if (slots[i].target_obj == target_obj) {
            gMod155_squadroncontrolsmart_bss_2 = slots[i].records_buf;
            jfgActivateSmartSlot(&slots[i], target_obj, target_obj_raw);
            return;
        }
    }

    for (i = 0; i < JFG_SMART_SLOT_COUNT; i++) {
        if (slots[i].target_obj == NULL) {
            slots[i].target_obj = target_obj;
            slots[i].ttl_timer = JFG_SMART_SLOT_TTL_INIT;
            if (slots[i].records_buf == NULL) {
                slots[i].records_buf = mmAlloc(JFG_SMART_RECORDS_ALLOC_BYTES, -1);
            }
            gMod155_squadroncontrolsmart_bss_2 = slots[i].records_buf;
            if (slots[i].records_buf != NULL) {
                jfgActivateSmartSlot(&slots[i], target_obj, target_obj_raw);
            }
            return;
        }
    }
}
