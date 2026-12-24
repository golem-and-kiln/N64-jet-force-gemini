/* Particle freeing, per-frame particle simulation, and line-trail segment emission. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b15.h"

void render_helper_38(OpaquePtr particle_raw) {
    Wave3bMenuRenderJfgParticleV2 *particle = particle_raw;
    JfgPartList *list;
    s16 list_type = particle->list_type;

    if ((list_type < 0) || (list_type >= JFG_PART_LIST_TOTAL_COUNT)) {
        return;
    }

    switch (list_type) {
        case JFG_SW_2:
            if (particle->graphic != NULL) {
                texFreeSprite(particle->graphic);
                particle->graphic = NULL;
            }
            break;

        case JFG_SW_3:
            if (particle->graphic != NULL) {
                modFreeModel(particle->graphic);
                particle->graphic = NULL;
            }
            break;

        case JFG_SW_0:
        case JFG_SW_1:
        case JFG_SW_4:
            break;

        default:
            return;
    }

    if (particle->child_trigger != NULL) {
        particle->child_trigger->active = 0U;
    }

    list = partGetList(particle->list_type);
    if (list->active_count > 0) {
        s32 particle_idx;

        if (particle->graphic != NULL) {
            texFreeTexture(particle->graphic);
        }

        particle_idx = (s32)(particle - list->particles);
        list->active_count--;
        particle->list_type = JFG_PART_LIST_TYPE_FREE;
        list->free_mask[particle_idx >> 5] |= 1U << (particle_idx & 0x1F);
    }
}

s32 render_helper_39(OpaquePtr particle_raw, s32 dt) {
    Wave3bMenuRenderJfgParticleV2 *particle = particle_raw;
    Vec3f prev_pos = {0.0f, 0.0f, 0.0f};
    s16 list_type;

    if (particle->flags & JFG_PART_FLAG_SKIP_UPDATE) {
        particle->flags &= ~JFG_PART_FLAG_SKIP_UPDATE;
        return 0;
    }

    gEngineStateVar_477 = dt;
    if (particle->flags & JFG_PART_FLAG_SKIP_INIT) {
        particle->flags ^= JFG_PART_FLAG_SKIP_INIT;
        if (particle->motion_mode == JFG_PART_MOTION_CIRCLE) {
            gEngineStateVar_477 = 0;
            render_helper_48(particle);
            gEngineStateVar_477 = dt;
        }
        return 0;
    }

    if (particle->list_type == JFG_PART_LIST_TYPE_INACTIVE) {
        return 0;
    }

    particle->life = (s16)(particle->life - gEngineStateVar_477);
    if (particle->life <= 0) {
        render_helper_38(particle);
        return 1;
    }

    list_type = particle->list_type;
    if (list_type == 2) {
        if (particle->flags & JFG_PART_FLAG_SPRITE_ANIM) {
            texAnimateSprite(
                particle->graphic,
                &particle->flags,
                (s32)particle->anim_speed,
                &particle->anim_frame,
                gEngineStateVar_477
            );
        }
    } else if ((list_type == 1) || (list_type == 0)) {
        if (particle->graphic != NULL) {
            texAnimateTexSprite(particle->graphic, &particle->flags);
        }
    }

    if (!(particle->flags & JFG_PART_FLAG_AT_REST)) {
        if (particle->flags & JFG_PART_FLAG_COLLIDE) {
            prev_pos = particle->pos;
        }

        switch (particle->motion_mode) {
            case JFG_PART_MOTION_ORBIT:
                hud_helper_1(particle);
                break;

            case JFG_PART_MOTION_CIRCLE:
                render_helper_48(particle);
                break;

            case JFG_PART_MOTION_GRAVITY:
                render_helper_47(particle);
                break;

            case JFG_PART_MOTION_THRUST:
                hud_helper_3(particle);
                break;

            default:
                hud_helper_2(particle);
                break;
        }

        if (particle->flags & JFG_PART_FLAG_COLLIDE) {
            JfgPartCollisionEntry *entries = partGetCollisionEntries();
            JfgPartCollisionEntry *slot = &entries[gEngineDataVar_393];
            s32 should_replace = 0;

            if (slot->particle == NULL) {
                should_replace = 1;
            } else if ((particle->bounce_count < slot->particle->bounce_count) ||
                       (slot->particle->life < particle->life)) {
                should_replace = 1;
            }

            if (should_replace != 0) {
                u8 idx;

                slot->particle = particle;
                gEngineDataVar_393 = 0U;
                slot->prev_pos = prev_pos;

                for (idx = 1U; (s32)idx < JFG_PART_COLLISION_SLOT_COUNT; idx++) {
                    Wave3bMenuRenderJfgParticleV2 *candidate = entries[idx].particle;

                    if (candidate == NULL) {
                        gEngineDataVar_393 = idx;
                        break;
                    }
                    if (entries[gEngineDataVar_393].particle->bounce_count < candidate->bounce_count) {
                        gEngineDataVar_393 = idx;
                    }
                }
            }
        }
    }

    if (particle->flags & JFG_PART_FLAG_COLOR_CYCLE) {
        if (particle->color_delay == 0) {
            ColorRGBA8 color;

            particle->color_idx = (s16)(particle->color_idx + gEngineStateVar_477);
            while ((s32)particle->color_idx >= (s32)particle->color_count) {
                particle->color_idx = (s16)(particle->color_idx - (s16)particle->color_count);
            }
            color = particle->color_table[particle->color_idx];
            particle->r = color.r;
            particle->g = color.g;
            particle->b = color.b;
        } else {
            particle->color_delay = (s16)(particle->color_delay - gEngineStateVar_477);
            if (particle->color_delay < 0) {
                particle->color_idx = (s16)(particle->color_idx - particle->color_delay);
            }
        }
    }

    if (particle->alpha_delay == 0) {
        particle->alpha_fixed = (s16)(particle->alpha_fixed + (gEngineStateVar_477 * particle->alpha_vel));
    } else {
        particle->alpha_delay = (s16)(particle->alpha_delay - gEngineStateVar_477);
        if (particle->alpha_delay < 0) {
            s16 overrun = particle->alpha_delay;

            particle->alpha_delay = 0;
            particle->alpha_fixed = (s16)(particle->alpha_fixed - (overrun * particle->alpha_vel));
        }
    }

    if (particle->child_trigger != NULL) {
        particle->child_trigger->timer = (s16)(particle->child_trigger->timer + dt);
        render_helper_33(particle, particle->child_trigger);
    }

    return 0;
}

void render_helper_40(OpaquePtr particle_raw, OpaquePtr trigger_raw) {
    Wave3bMenuRenderJfgParticleV2 *particle = particle_raw;
    JfgPartTrigger *trigger = trigger_raw;
    JfgPartType *part_type = partGetPartType(trigger->part_type_idx);
    JfgPartLine *line;
    JfgPartLineSeg *seg;
    s32 seg_count;
    f32 half_width;
    Vec3f center;
    Vec3f half_vec;
    u32 axis;

    if ((part_type->mode_word >> 28) != JFG_PART_TYPE_MODE_LINE) {
        return;
    }

    if (trigger->line_or_stream_idx == JFG_PART_INDEX_NONE) {
        return;
    }

    line = &partGetLines()[trigger->line_or_stream_idx];
    seg_count = line->count;
    if (seg_count == JFG_PART_LINE_MAX_SEGS) {
        return;
    }

    seg = line->segments[seg_count];
    line->count = seg_count + 1;
    seg->life = part_type->life;

    if (part_type->flags & JFG_PART_TYPE_FLAG_COLOR_CYCLE) {
        ColorRGBA8 *color_table = line->color_table;
        ColorRGBA8 color;

        if (color_table == NULL) {
            line->color_count = (s16)part_type->color_count;
            color_table = part_type->color_table;
            line->color_table = color_table;
        }
        color = color_table[0];
        seg->r = color.r;
        seg->g = color.g;
        seg->b = color.b;
    } else {
        seg->r = part_type->r;
        seg->g = part_type->g;
        seg->b = part_type->b;
    }

    seg->alpha_delay = part_type->alpha_delay;
    seg->color_idx = 0;
    seg->color_delay = part_type->color_delay;
    seg->alpha_fixed = (s16)((s32)part_type->alpha_start << 8);
    if (seg->alpha_delay < seg->life) {
        seg->alpha_vel = (s16)(
            (((s32)part_type->alpha_end - (s32)part_type->alpha_start) << 8) /
            (s32)(seg->life - seg->alpha_delay)
        );
    } else {
        seg->alpha_vel = 0;
    }

    half_width = part_type->width_scale * trigger->trig_def->scale;
    center.x = (f32)trigger->offset_x;
    center.y = (f32)trigger->offset_y;
    center.z = (f32)trigger->offset_z;
    partPointListRPY(1, &particle->rot, &center, &center);

    center.x += particle->pos.x;
    center.y += particle->pos.y;
    center.z += particle->pos.z;

    if (trigger->trig_def->flags & JFG_PART_TRIG_FLAG_VEL_SCALE) {
        f32 speed = sqrtf(
            (particle->vel.x * particle->vel.x) +
            (particle->vel.y * particle->vel.y) +
            (particle->vel.z * particle->vel.z)
        );

        half_width = (half_width * speed) * gEngineDataVar_837;
    }

    axis = part_type->mode_word & JFG_PART_TYPE_AXIS_MASK;
    if (!(part_type->flags & JFG_PART_TYPE_FLAG_VEL_ALIGNED)) {
        half_vec.x = 0.0f;
        half_vec.y = 0.0f;
        half_vec.z = 0.0f;
        if (axis == 1U) {
            half_vec.y = half_width;
        } else if (axis == 2U) {
            half_vec.z = half_width;
        } else {
            half_vec.x = half_width;
        }
        partPointListRPY(1, &particle->rot, &half_vec, &half_vec);
    } else {
        f32 speed_sq =
            (particle->vel.x * particle->vel.x) +
            (particle->vel.y * particle->vel.y) +
            (particle->vel.z * particle->vel.z);
        f32 scale = (speed_sq < gEngineDataVar_838) ? 1.0f : (half_width / sqrtf(speed_sq));
        f32 scaled_x = particle->vel.x * scale;
        f32 scaled_y = particle->vel.y * scale;
        f32 scaled_z = particle->vel.z * scale;

        if (axis == 0U) {
            half_vec.x = -scaled_z;
            half_vec.y = scaled_y;
            half_vec.z = scaled_x;
        } else if (axis == 1U) {
            half_vec.x = scaled_x;
            half_vec.y = -scaled_z;
            half_vec.z = scaled_y;
        } else {
            half_vec.x = scaled_x;
            half_vec.y = scaled_y;
            half_vec.z = scaled_z;
        }
    }

    seg->x0 = (s16)(s32)(center.x + half_vec.x);
    seg->y0 = (s16)(s32)(center.y + half_vec.y);
    seg->z0 = (s16)(s32)(center.z + half_vec.z);
    seg->x1 = (s16)(s32)(center.x - half_vec.x);
    seg->y1 = (s16)(s32)(center.y - half_vec.y);
    seg->z1 = (s16)(s32)(center.z - half_vec.z);
}
