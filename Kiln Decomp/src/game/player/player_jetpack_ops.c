/* Jet Force Gemini player module: dynamic light updates, object lighting evaluation, starfield wrapping, and 16-bit line rasterization. */

#include "game_api.h"
#include "subsystems/wave4a_player_b09.h"

static f32 starfieldStepAxis(f32 coord, f32 delta, f32 min_bound, f32 max_bound, f32 span) {
    f32 next = coord + delta;

    if (next < min_bound) {
        next += span;
    } else if (!(next < max_bound)) {
        next -= span;
    }
    return next;
}

static void cpuLineDraw(
    u16 *fb,
    u32 width,
    u32 height,
    u32 x0,
    u32 y0,
    u32 x1,
    u32 y1,
    u8 r,
    u8 g,
    u8 b,
    u8 blend_shift
) {
    s32 dx;
    s32 dy;
    s32 major_len;
    s32 minor_len;
    s32 steps;
    s32 major_step;
    s32 minor_step;
    s32 err;
    u32 rb_col;
    u32 g_col;
    u16 *pixel;

    if ((x0 >= width) || (y0 >= height) || (x1 >= width) || (y1 >= height)) {
        return;
    }

    rb_col = (((u32)r << 8) | ((u32)b >> 2)) & JFG_CPU_LINE_RB_MASK;
    g_col = ((u32)g << 3) & JFG_CPU_LINE_G_MASK;

    dx = (s32)x1 - (s32)x0;
    if (dx < 0) {
        dx = -dx;
    }
    dy = (s32)y1 - (s32)y0;
    if (dy < 0) {
        dy = -dy;
    }

    if (dy < dx) {
        major_len = dx;
        minor_len = dy;
        steps = dx;
        major_step = 1;
        minor_step = (s32)width;
        if ((s32)x0 < (s32)x1) {
            if ((s32)y1 < (s32)y0) {
                minor_step = -minor_step;
            }
        } else {
            if ((s32)y0 < (s32)y1) {
                minor_step = -minor_step;
            }
            x0 = x1;
            y0 = y1;
        }
    } else {
        major_len = dy;
        minor_len = dx;
        steps = dy;
        major_step = (s32)width;
        minor_step = 1;
        if ((s32)y0 < (s32)y1) {
            if ((s32)x1 < (s32)x0) {
                minor_step = -1;
            }
        } else {
            if ((s32)x0 < (s32)x1) {
                minor_step = -1;
            }
            x0 = x1;
            y0 = y1;
        }
    }

    err = -((major_len + 1) / 2);
    pixel = fb + ((y0 * width) + x0);

    if (blend_shift == 0U) {
        u16 solid_pixel = (u16)(rb_col | g_col | JFG_CPU_LINE_ALPHA_BIT);

        do {
            *pixel = solid_pixel;
            err += minor_len;
            steps--;
            pixel += major_step;
            if (err >= 0) {
                err -= major_len;
                pixel += minor_step;
            }
        } while (steps >= 0);
        return;
    }

    do {
        u16 dst = *pixel;
        u32 dst_rb = (u32)dst & JFG_CPU_LINE_RB_MASK;
        u32 dst_g = (u32)dst & JFG_CPU_LINE_G_MASK;
        u32 new_rb = ((((dst_rb << blend_shift) - dst_rb) + rb_col) >> blend_shift) & JFG_CPU_LINE_RB_MASK;
        u32 new_g = ((((dst_g << blend_shift) - dst_g) + g_col) >> blend_shift) & JFG_CPU_LINE_G_MASK;

        *pixel = (u16)(new_rb | new_g | JFG_CPU_LINE_ALPHA_BIT);
        err += minor_len;
        steps--;
        pixel += major_step;
        if (err >= 0) {
            err -= major_len;
            pixel += minor_step;
        }
    } while (steps >= 0);
}

void player_helper_18(OpaquePtr light_raw, s32 delta_ticks) {
    JfgDynamicLight *light = light_raw;
    JfgJetpackObj *parent = light->parent_obj;

    if ((parent != NULL) && (parent->inactive_flag == 0U)) {
        if (light->joint_idx >= 0) {
            JfgJetpackModelInst *model_inst = parent->model_slots[parent->model_idx];

            if ((model_inst != NULL) && ((s32)light->joint_idx < (s32)model_inst->model_def->joint_count)) {
                const Vec3f *joint_pos = &model_inst->joint_positions[light->joint_idx];

                light->pos.x = joint_pos->x;
                light->pos.y = joint_pos->y;
                light->pos.z = joint_pos->z;
                light->dirty_flags |= JFG_LIGHT_DIRTY_POS;
            }
        } else {
            pointListRPYTransform(1, &parent->rot, &light->offset, &light->pos);
            light->pos.x += parent->pos.x;
            light->pos.y += parent->pos.y;
            light->pos.z += parent->pos.z;
            light->dirty_flags |= JFG_LIGHT_DIRTY_POS;
        }

        light->dirty_flags |= JFG_LIGHT_DIRTY_DIR;
        if (light->track_light != NULL) {
            trackLightMove(light->track_light, light->pos.x, light->pos.y, light->pos.z);
        }
    }

    if (light->colour_cycle.table != NULL) {
        updateColourCycle(&light->colour_cycle, delta_ticks);
        light->r = light->colour_cycle.r;
        light->g = light->colour_cycle.g;
        light->b = light->colour_cycle.b;
        if ((light->flags & JFG_LIGHT_FLAG_LOCK_INTENSITY) == 0U) {
            light->intensity = light->colour_cycle.a;
            light->intensity_f = (f32)light->intensity;
        }
        light->dirty_flags |= JFG_LIGHT_DIRTY_COLOR;
    }

    if (light->rot_vel_x != 0) {
        light->dirty_flags |= JFG_LIGHT_DIRTY_DIR;
        light->rot_x = (s16)(light->rot_x + (light->rot_vel_x * delta_ticks));
    }

    if (light->rot_vel_y != 0) {
        light->dirty_flags |= JFG_LIGHT_DIRTY_DIR;
        light->rot_y = (s16)(light->rot_y + (light->rot_vel_y * delta_ticks));
    }

    if (((light->dirty_flags & JFG_LIGHT_DIRTY_POS) != 0U) ||
        ((parent != NULL) && (parent->inactive_flag == 0U))) {
        light->y_min = light->pos.y - light->y_range;
        light->y_max = light->pos.y + light->y_range;
    }

    if ((light->dirty_flags & JFG_LIGHT_DIRTY_COLOR) != 0U) {
        lightCreateLightTable((s32)light->r, (s32)light->g, (s32)light->b, light->light_table);
        if (light->track_light != NULL) {
            trackLightColour(
                light->track_light,
                (s32)light->r,
                (s32)light->g,
                (s32)light->b,
                (s32)light->intensity
            );
        }
    }

    if ((light->dirty_flags & JFG_LIGHT_DIRTY_DIR) != 0U) {
        if ((light->type == JFG_LIGHT_TYPE_SPOT) || (light->type == JFG_LIGHT_TYPE_DIRECTIONAL)) {
            Vec3s angles;

            angles.x = light->rot_x;
            angles.y = light->rot_y;
            angles.z = 0;
            light->dir.z = -1.0f;
            mathOneFloatPY(&angles.x, &light->dir);
            if ((parent != NULL) && (parent->inactive_flag == 0U)) {
                pointListRPYTransform(1, &parent->rot, &light->dir, &light->dir);
            }
            light->dir.x = -light->dir.x;
            light->dir.y = -light->dir.y;
            light->dir.z = -light->dir.z;
        }
    }

    light->dirty_flags = 0U;
}

void killLight(OpaquePtr light_raw) {
    JfgDynamicLight *target = light_raw;
    JfgDynamicLight **ptrs = jfgLightPtrTable();
    JfgDynamicLight *found = NULL;
    s32 count = gEngineDataVar_95;
    s32 idx = 0;

    while ((idx < count) && (found == NULL)) {
        if (ptrs[idx] == target) {
            found = ptrs[idx];
        }
        idx++;
    }

    if (found != NULL) {
        s32 shift_idx;

        if (target->track_light != NULL) {
            trackLightDelete(target->track_light);
        }

        gEngineDataVar_95--;
        for (shift_idx = idx - 1; shift_idx < gEngineDataVar_95; shift_idx++) {
            ptrs[shift_idx] = ptrs[shift_idx + 1];
        }
        ptrs[gEngineDataVar_95] = found;
    }
}

void player_helper_19(OpaquePtr obj_raw, OpaquePtr light_state_raw) {
    const JfgJetpackObj *obj = obj_raw;
    JfgLightingState *state = light_state_raw;
    const JfgLightLevelHeader *level_hdr;
    JfgDynamicLight **ptrs = jfgLightPtrTable();
    s32 max_ambient_boost = 0;
    s32 light_idx;
    u32 amb_min;
    s32 amb_range;

    state->light_count = 1;
    level_hdr = jfgGetLightLevelHeader();

    for (light_idx = 0; light_idx < gEngineDataVar_95; light_idx++) {
        const JfgDynamicLight *light = ptrs[light_idx];
        f32 dir_x;
        f32 dir_y;
        f32 dir_z;
        s32 intensity;
        JfgLitSlot *dest_slot;

        if (((light->flags & JFG_LIGHT_FLAG_ENABLED) == 0U) || (light->intensity == 0U)) {
            continue;
        }

        if (light->type == JFG_LIGHT_TYPE_DIRECTIONAL) {
            dir_x = light->dir.x;
            dir_y = light->dir.y;
            dir_z = light->dir.z;
            intensity = (s32)light->intensity;
        } else {
            f32 dist_xz_sq;
            f32 dist_sq;
            f32 dist;
            f32 dir_factor;

            dir_x = light->pos.x - obj->pos.x;
            dir_y = light->pos.y - obj->pos.y;
            dir_z = light->pos.z - obj->pos.z;
            dist_xz_sq = (dir_x * dir_x) + (dir_z * dir_z);
            intensity = 0;

            switch (light->type) {
            case JFG_LIGHT_TYPE_CYLINDER:
                if ((dist_xz_sq < light->radius_sq) &&
                    (light->y_min < obj->pos.y) &&
                    (obj->pos.y <= light->y_max)) {
                    intensity = (s32)lightDistanceCalc(
                        light->intensity_f,
                        sqrtf(dist_xz_sq),
                        light->inv_radius,
                        (s32)light->falloff_mode
                    );
                }
                break;

            case JFG_LIGHT_TYPE_SPOT:
                dist_sq = dist_xz_sq + (dir_y * dir_y);
                if (dist_sq < light->radius_sq) {
                    dist = sqrtf(dist_sq);
                    dir_factor = lightDirectionCalc(
                        light->dir.x,
                        light->dir.y,
                        light->dir.z,
                        dir_x,
                        dir_y,
                        dir_z,
                        dist
                    );
                    if (dir_factor > 0.0f) {
                        intensity = (s32)(lightDistanceCalc(
                            light->intensity_f,
                            dist,
                            light->inv_radius,
                            (s32)light->falloff_mode
                        ) * dir_factor);
                    }
                }
                break;

            default:
                dist_sq = dist_xz_sq + (dir_y * dir_y);
                if (dist_sq < light->radius_sq) {
                    intensity = (s32)lightDistanceCalc(
                        light->intensity_f,
                        sqrtf(dist_sq),
                        light->inv_radius,
                        (s32)light->falloff_mode
                    );
                }
                break;
            }
        }

        if (intensity == 0) {
            continue;
        }

        if (((light->flags & JFG_LIGHT_FLAG_AMBIENT_BOOST) != 0U) && (max_ambient_boost < intensity)) {
            max_ambient_boost = intensity;
        }

        if ((s32)state->light_count < JFG_LIGHT_MAX_SLOTS) {
            dest_slot = &state->lights[state->light_count];
            state->light_count = (s16)(state->light_count + 1);
        } else {
            JfgLitSlot *weakest = &state->lights[1];
            u8 weakest_inten = weakest->max_intensity;
            s32 slot_idx;

            for (slot_idx = 2; slot_idx < JFG_LIGHT_MAX_SLOTS; slot_idx++) {
                if (state->lights[slot_idx].max_intensity < weakest_inten) {
                    weakest = &state->lights[slot_idx];
                    weakest_inten = weakest->max_intensity;
                }
            }

            if ((s32)weakest->max_intensity >= intensity) {
                dest_slot = NULL;
            } else {
                dest_slot = weakest;
            }
        }

        if (dest_slot != NULL) {
            dest_slot->dir.x = dir_x;
            dest_slot->dir.y = dir_y;
            dest_slot->dir.z = dir_z;
            dest_slot->shift_val = 0U;
            dest_slot->dot_max = (s32)((1U << (8U - (u32)state->lights[0].shift_val)) << 6);
            dest_slot->max_intensity = (u8)intensity;
            dest_slot->min_intensity = 0U;
            dest_slot->range_intensity = (u8)intensity;
            dest_slot->intensity_scale = (s32)((u32)intensity << (u32)state->lights[0].shift_val);
            dest_slot->light_table = light->light_table;
        }
    }

    if (level_hdr->use_level_light != 0U) {
        amb_min = (u32)level_hdr->light_min;
        amb_range = (s32)level_hdr->light_max - (s32)amb_min;
    } else {
        amb_min = (u32)state->ambient_min;
        amb_range = (s32)state->ambient_max - (s32)amb_min;
    }

    if (max_ambient_boost >= JFG_LIGHT_AMBIENT_BOOST_MIN) {
        s32 boost_scale = JFG_LIGHT_AMBIENT_BOOST_SCALE - max_ambient_boost;

        amb_min = (u32)((boost_scale * (s32)amb_min) >> 8);
        amb_range = (boost_scale * amb_range) >> 8;
    }

    state->lights[0].max_intensity = (u8)((s32)amb_min + amb_range);
    state->lights[0].range_intensity = (u8)amb_range;
    state->lights[0].min_intensity = (u8)amb_min;
    state->lights[0].intensity_scale = (s32)((u32)amb_range << (u32)state->lights[0].shift_val);
}

void starfieldFastMove(
    s32 count,
    OpaquePtr stars_raw,
    f32 dx,
    f32 dy,
    f32 dz,
    f32 min_x,
    f32 max_x,
    f32 span_x,
    f32 min_y,
    f32 max_y,
    f32 span_y,
    f32 min_z,
    f32 max_z,
    f32 span_z
) {
    Vec3f *star = stars_raw;
    s32 move_x = (dx != 0.0f) ? 1 : 0;
    s32 move_y = (dy != 0.0f) ? 1 : 0;
    s32 move_z = (dz != 0.0f) ? 1 : 0;

    do {
        if (move_x != 0) {
            star->x = starfieldStepAxis(star->x, dx, min_x, max_x, span_x);
        }
        if (move_y != 0) {
            star->y = starfieldStepAxis(star->y, dy, min_y, max_y, span_y);
        }
        if (move_z != 0) {
            star->z = starfieldStepAxis(star->z, dz, min_z, max_z, span_z);
        }
        count--;
        star++;
    } while (count != 0);
}

void cpuLine(
    s32 fb_addr,
    u32 width,
    u32 height,
    u32 x0,
    u32 y0,
    u32 x1,
    u32 y1,
    u8 color_param
) {
    /* TODO: game_api.h types arg7 as u8 instead of u32 RGBA (r, g, b, blend_shift bytes on N64 stack). */
    cpuLineDraw(
        jfgFramebufferFromWord(fb_addr),
        width,
        height,
        x0,
        y0,
        x1,
        y1,
        color_param,
        color_param,
        color_param,
        color_param
    );
}
