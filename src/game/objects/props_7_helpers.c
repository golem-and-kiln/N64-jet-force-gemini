/* Prop object alpha computation, distance fade, and frustum culling visibility checks. */

#include "game_api.h"
#include "subsystems/wave4b_objects_b12.h"

s32 objects_helper_43(BytePtr *obj_raw) {
    JfgPropObject *obj = jfgPropObjectFromRaw(obj_raw);
    const JfgFrustumPlane *planes = jfgPropGetFrustumPlanes();
    s32 visible = 1;
    s16 max_dist;
    s32 plane_idx;

    switch (obj->obj_type) {
    case JFG_PROP_TYPE_ATTACHED: {
        JfgPropObjectState *prop_state = obj->state;
        obj->alpha = (u8)prop_state->base_alpha;
        if (prop_state->target_obj != NULL) {
            s32 target_alpha = objects_helper_42(prop_state->target_obj);
            if (target_alpha != JFG_ALPHA_OPAQUE) {
                obj->alpha = (u8)(((s32)obj->alpha * target_alpha) >> 8);
            }
        }
        break;
    }
    case JFG_PROP_TYPE_PLAYER:
        obj->alpha = (u8)objects_helper_42(obj_raw);
        break;
    case JFG_PROP_TYPE_ALPHA_08: {
        JfgPropObjectState *prop_state = obj->state;
        obj->alpha = prop_state->alpha_08;
        break;
    }
    case JFG_PROP_TYPE_FADE_55: {
        JfgPropObjectState *prop_state = obj->state;
        obj->alpha = (u8)(JFG_ALPHA_OPAQUE - (s32)prop_state->fade_55);
        break;
    }
    case JFG_PROP_TYPE_OVERRIDE_43:
    case JFG_PROP_TYPE_OVERRIDE_61:
    case JFG_PROP_TYPE_OVERRIDE_80:
    case JFG_PROP_TYPE_OVERRIDE_81:
    case JFG_PROP_TYPE_OVERRIDE_85:
    case JFG_PROP_TYPE_OVERRIDE_86:
    case JFG_PROP_TYPE_OVERRIDE_94:
    case JFG_PROP_TYPE_OVERRIDE_102:
    case JFG_PROP_TYPE_OVERRIDE_103:
    case JFG_PROP_TYPE_OVERRIDE_122:
    case JFG_PROP_TYPE_OVERRIDE_123:
    case JFG_PROP_TYPE_OVERRIDE_126:
    case JFG_PROP_TYPE_OVERRIDE_134:
    case JFG_PROP_TYPE_OVERRIDE_166:
    case JFG_PROP_TYPE_OVERRIDE_167:
        obj->alpha = (u8)obj->alpha_override;
        break;
    case JFG_PROP_TYPE_OVERLAY_66:
        obj->alpha = jfgPropQueryOverlayAlpha(obj, camGetNo());
        break;
    case JFG_PROP_TYPE_ALPHA_07_84:
    case JFG_PROP_TYPE_ALPHA_07_168: {
        JfgPropObjectState *prop_state = obj->state;
        obj->alpha = prop_state->alpha_07;
        break;
    }
    case JFG_PROP_TYPE_CLAMP_110: {
        s32 alpha_val = obj->alpha_override;
        if (alpha_val >= JFG_ALPHA_OPAQUE) {
            obj->alpha = (u8)JFG_ALPHA_OPAQUE;
        } else {
            obj->alpha = (u8)alpha_val;
        }
        break;
    }
    case JFG_PROP_TYPE_KEEP_36:
    case JFG_PROP_TYPE_KEEP_46:
    case JFG_PROP_TYPE_KEEP_47:
    case JFG_PROP_TYPE_KEEP_48:
    case JFG_PROP_TYPE_KEEP_49:
    case JFG_PROP_TYPE_KEEP_51:
    case JFG_PROP_TYPE_KEEP_64:
    case JFG_PROP_TYPE_KEEP_82:
    case JFG_PROP_TYPE_KEEP_113:
    case JFG_PROP_TYPE_KEEP_139:
    case JFG_PROP_TYPE_KEEP_161:
    case JFG_PROP_TYPE_KEEP_171:
        break;
    default:
        obj->alpha = (u8)JFG_ALPHA_OPAQUE;
        break;
    }

    if (obj->alpha == 0U) {
        return 0;
    }

    max_dist = obj->def->max_draw_dist;
    if (max_dist != 0) {
        f32 dist = camDistance(obj->pos.x, obj->pos.y, obj->pos.z);
        f32 max_dist_f = (f32)max_dist;
        if (max_dist_f < dist) {
            visible = 0;
        } else {
            f32 remaining = max_dist_f - dist;
            f32 fade_band = max_dist_f * gEngineDataVar_615;
            if (remaining < fade_band) {
                obj->alpha = (u8)(s32)((f32)obj->alpha * (remaining / fade_band));
            }
        }
    }

    for (plane_idx = 0; (plane_idx < JFG_FRUSTUM_PLANE_COUNT) && (visible != 0); plane_idx++) {
        f32 signed_dist = (obj->pos.x * planes[plane_idx].a) +
                          (planes[plane_idx].b * obj->pos.y) +
                          (planes[plane_idx].c * obj->pos.z) +
                          planes[plane_idx].d +
                          obj->radius;
        if (signed_dist < 0.0f) {
            visible = 0;
        }
    }

    return visible;
}
