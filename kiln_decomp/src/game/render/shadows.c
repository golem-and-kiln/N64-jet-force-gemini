/* Particle pool allocation and spawning/initialization logic for render particles. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b14.h"

OpaquePtr render_helper_36(OpaquePtr owner_raw, OpaquePtr emitter_raw, s16 override_tex_id) {
    JfgParticleOwnerObj *owner = owner_raw;
    JfgPartEmitter *emitter = emitter_raw;
    JfgPartTypeEntry *part_type = jfgGetPartTypeEntry(emitter->part_id);
    u32 list_type = (u32)(part_type->type_and_subtype >> 4);
    s16 tex_id = override_tex_id;
    JfgPartEmitterDef *emitter_def;
    Wave3bMenuRenderJfgParticle *particle;
    f32 scale_x;
    f32 scale_y;
    u32 color_jitter_flags;
    u32 pos_jitter_flags;
    u32 rot_jitter_flags;

    if (list_type == JFG_PART_LIST_NONE) {
        return NULL;
    }

    if (tex_id == -1) {
        tex_id = part_type->default_tex_id;
    }

    emitter_def = emitter->def;
    particle = render_helper_37((s16)list_type, (s32)tex_id);
    if (particle == NULL) {
        return NULL;
    }

    particle->sub_type = part_type->type_and_subtype & 0x0FU;
    particle->part_state_2F = 0U;
    particle->owner = owner;
    particle->flags_50 = part_type->flags_00;
    particle->palette_ptr = part_type->palette_ptr;
    particle->priority = part_type->priority;

    if (((part_type->flags_00 & JFG_PART_TYPE_FLAG_ALPHA_PTR) != 0U) && (owner != NULL) && (owner->alpha_ptr != NULL)) {
        particle->alpha_scale = (s8)(s32)(*owner->alpha_ptr * 255.0f);
    } else {
        particle->alpha_scale = (s8)0xFF;
    }

    scale_x = emitter_def->scale_x;
    if ((emitter_def->jitter_flags & JFG_PART_JITTER_SCALE_X) != 0U) {
        s32 jitter_x = emitter_def->scale_x_jitter;
        scale_x += (f32)mathRnd(-jitter_x, jitter_x) * JFG_PART_FIXED16_INV;
    }
    particle->scale_x = part_type->base_scale * scale_x;

    scale_y = emitter_def->scale_y;
    if ((emitter_def->jitter_flags & JFG_PART_JITTER_SCALE_Y) != 0U) {
        s32 jitter_y = emitter_def->scale_y_jitter;
        scale_y += (f32)mathRnd(-jitter_y, jitter_y) * JFG_PART_FIXED16_INV;
    }

    if (((emitter_def->flags_00 & JFG_PART_DEF_FLAG_VEL_SCALE) != 0U) && (owner != NULL)) {
        f32 vx = owner->vel.x;
        f32 vy = owner->vel.y;
        f32 vz = owner->vel.z;
        particle->scale_rate = sqrtf((vx * vx) + (vy * vy) + (vz * vz)) * scale_y * gEngineDataVar_834;
    } else {
        particle->scale_rate = part_type->base_scale * scale_y;
    }

    if (gEngineDataVar_392 != 0.0f) {
        particle->scale_x *= gEngineDataVar_392;
        particle->scale_rate *= gEngineDataVar_392;
    }

    particle->life = (s16)(mathRnd((s32)(-part_type->life_jitter), (s32)part_type->life_jitter) + part_type->base_life);
    particle->blend_mode = part_type->blend_mode;

    if ((particle->flags_50 & JFG_PART_TYPE_FLAG_PALETTE) != 0U) {
        u32 pal_color = (u32)(*particle->palette_ptr);
        particle->color_r = (u8)((pal_color & 0xFF000000U) >> 24);
        particle->color_g = (u8)((pal_color & 0x00FF0000U) >> 16);
        particle->color_b = (u8)((pal_color & 0x0000FF00U) >> 8);
    } else {
        particle->color_r = part_type->color_r;
        particle->color_g = part_type->color_g;
        particle->color_b = part_type->color_b;
    }

    particle->end_r = part_type->end_r;
    particle->end_g = part_type->end_g;
    particle->end_b = part_type->end_b;

    color_jitter_flags = emitter_def->jitter_flags & JFG_PART_JITTER_COL_MASK;
    if (color_jitter_flags != 0U) {
        if ((color_jitter_flags & JFG_PART_JITTER_COL_R) != 0U) {
            s32 jr = (s32)emitter_def->color_r_jitter;
            particle->color_r = (u8)(particle->color_r + mathRnd(-jr, jr));
        }
        if ((color_jitter_flags & JFG_PART_JITTER_COL_G) != 0U) {
            s32 jg = (s32)emitter_def->color_g_jitter;
            particle->color_g = (u8)(particle->color_g + mathRnd(-jg, jg));
        }
        if ((color_jitter_flags & JFG_PART_JITTER_COL_B) != 0U) {
            s32 jb = (s32)emitter_def->color_b_jitter;
            particle->color_b = (u8)(particle->color_b + mathRnd(-jb, jb));
        }
    }

    particle->color_delay = part_type->color_delay;
    particle->color_idx = 0;
    particle->color_rate = part_type->color_rate;
    particle->alpha_fp8 = (s16)((u32)part_type->alpha_start << 8);
    if (particle->color_delay < particle->life) {
        s32 alpha_delta = ((s32)part_type->alpha_end - (s32)part_type->alpha_start) * 256;
        particle->alpha_step = (s16)(alpha_delta / ((s32)particle->life - (s32)particle->color_delay));
    } else {
        particle->alpha_step = 0;
    }

    particle->part_param_77 = (s8)part_type->byte_val_08;

    switch (particle->list_type) {
    case JFG_PART_LIST_SPRITE: {
        JfgParticleSprite *sprite = texLoadSprite((s32)tex_id, 0);
        particle->asset_ptr = sprite;
        if (sprite != NULL) {
            if ((sprite->frames[0]->flags_06 & JFG_PART_TEX_FLAG_ALPHA_MOD) != 0) {
                if ((particle->flags_50 & JFG_PART_TYPE_FLAG_FLIP_1000) != 0U) {
                    particle->flags_06 |= JFG_PART_OBJ_FLAG_BIT3;
                } else {
                    particle->flags_06 |= JFG_PART_OBJ_FLAG_BIT2;
                }
            }
            if ((emitter_def->flags_00 & JFG_PART_DEF_FLAG_RND_FRAME) != 0U) {
                particle->anim_frame = (f32)mathRnd(0, (s32)sprite->frame_count - 1);
            } else if ((particle->flags_50 & JFG_PART_TYPE_FLAG_TEX_BIT0) == 2U) {
                particle->anim_frame = (f32)sprite->frame_count - gEngineDataVar_835;
            } else {
                particle->anim_frame = 0.0f;
            }
        }
        break;
    }
    case JFG_PART_LIST_TEX_0:
    case JFG_PART_LIST_TEX_1:
        if (tex_id < 0) {
            particle->asset_ptr = NULL;
        } else {
            JfgParticleTexture *tex = texLoadTexture((s32)tex_id);
            if ((tex->flags_06 & JFG_PART_TEX_FLAG_ALPHA_MOD) != 0) {
                if ((particle->flags_50 & JFG_PART_TYPE_FLAG_FLIP_1000) != 0U) {
                    particle->flags_06 |= JFG_PART_OBJ_FLAG_BIT3;
                } else {
                    particle->flags_06 |= JFG_PART_OBJ_FLAG_BIT2;
                }
            }
            particle->asset_ptr = tex;
            particle->anim_frame = 0.0f;
        }
        break;
    case JFG_PART_LIST_MODEL:
        particle->asset_ptr = modLoadModel((s32)tex_id, 0);
        break;
    default:
        break;
    }

    render_helper_35(particle, owner_raw, emitter_raw, emitter_def);

    if (((emitter_def->flags_00 & JFG_PART_DEF_FLAG_ABS_POS) != 0U) || (owner == NULL)) {
        particle->rot.x = emitter_def->spawn_pos.x;
        particle->rot.y = emitter_def->spawn_pos.y;
        particle->rot.z = emitter_def->spawn_pos.z;
    } else {
        particle->rot.x = (s16)(owner->rot.x + emitter_def->spawn_pos.x);
        particle->rot.y = (s16)(owner->rot.y + emitter_def->spawn_pos.y);
        particle->rot.z = (s16)(owner->rot.z + emitter_def->spawn_pos.z);
    }

    pos_jitter_flags = emitter_def->jitter_flags & JFG_PART_JITTER_POS_MASK;
    if (pos_jitter_flags != 0U) {
        if ((pos_jitter_flags & JFG_PART_JITTER_POS_X) != 0U) {
            s32 jx = (s32)emitter_def->pos_jitter.x;
            particle->rot.x = (s16)(particle->rot.x + mathRnd(-jx, jx));
        }
        if ((pos_jitter_flags & JFG_PART_JITTER_POS_Y) != 0U) {
            s32 jy = (s32)emitter_def->pos_jitter.y;
            particle->rot.y = (s16)(particle->rot.y + mathRnd(-jy, jy));
        }
        if ((pos_jitter_flags & JFG_PART_JITTER_POS_Z) != 0U) {
            s32 jz = (s32)emitter_def->pos_jitter.z;
            particle->rot.z = (s16)(particle->rot.z + mathRnd(-jz, jz));
        }
    }

    particle->rot_vel.x = emitter_def->spawn_rot.x;
    particle->rot_vel.y = emitter_def->spawn_rot.y;
    particle->rot_vel.z = emitter_def->spawn_rot.z;

    rot_jitter_flags = emitter_def->jitter_flags & JFG_PART_JITTER_ROT_MASK;
    if (rot_jitter_flags != 0U) {
        if ((rot_jitter_flags & JFG_PART_JITTER_ROT_X) != 0U) {
            s32 rx = (s32)emitter_def->rot_jitter.x;
            particle->rot_vel.x = (s16)(particle->rot_vel.x + mathRnd(-rx, rx));
        }
        if ((rot_jitter_flags & JFG_PART_JITTER_ROT_Y) != 0U) {
            s32 ry = (s32)emitter_def->rot_jitter.y;
            particle->rot_vel.y = (s16)(particle->rot_vel.y + mathRnd(-ry, ry));
        }
        if ((rot_jitter_flags & JFG_PART_JITTER_ROT_Z) != 0U) {
            s32 rz = (s32)emitter_def->rot_jitter.z;
            particle->rot_vel.z = (s16)(particle->rot_vel.z + mathRnd(-rz, rz));
        }
    }

    render_helper_34(particle, owner_raw, emitter_raw, emitter_def);

    particle->gravity = jfgGetParticleGravity(particle->flags_50);
    if ((particle->flags_50 & JFG_PART_TYPE_FLAG_NEG_GRAV) != 0U) {
        particle->gravity = -particle->gravity;
    }

    if (particle->sub_type == JFG_PART_LIST_NONE) {
        f32 vx = particle->vel.x;
        f32 vy = particle->vel.y;
        f32 vz = particle->vel.z;
        particle->speed_or_dist = sqrtf((vx * vx) + (vy * vy) + (vz * vz));
    }

    if ((part_type->flags_00 & JFG_PART_TYPE_FLAG_TEX_EXTRA) != 0U) {
        particle->extra_58 = render_helper_28((s32)part_type->aux_param_a, (s32)part_type->aux_param_b);
    } else {
        particle->extra_58 = NULL;
    }

    if ((emitter_def->flags_00 & JFG_PART_DEF_FLAG_STEP_A) != 0U) {
        s32 count_a = (s32)emitter->step_counter_a + 1;
        emitter->step_counter_a = (u8)count_a;
        if (count_a >= emitter_def->step_period_a) {
            emitter->offset_a.x = (s16)(emitter->offset_a.x + emitter_def->step_delta_x_a);
            emitter->offset_a.y = (s16)(emitter->offset_a.y + emitter_def->step_delta_y_a);
            emitter->offset_a.z = (s16)(emitter->offset_a.z + emitter_def->step_delta_z_a);
            emitter->step_counter_a = (u8)(count_a - emitter_def->step_period_a);
        }
    }

    if ((emitter_def->flags_00 & JFG_PART_DEF_FLAG_STEP_B) != 0U) {
        s32 count_b = (s32)emitter->step_counter_b + 1;
        emitter->step_counter_b = (u8)count_b;
        if (count_b >= emitter_def->step_period_b) {
            emitter->offset_b.x = (s16)(emitter->offset_b.x + emitter_def->step_delta_x_b);
            emitter->offset_b.y = (s16)(emitter->offset_b.y + emitter_def->step_delta_y_b);
            emitter->offset_b.z = (s16)(emitter->offset_b.z + emitter_def->step_delta_z_b);
            emitter->step_counter_b = (u8)(count_b - emitter_def->step_period_b);
        }
    }

    if ((particle->asset_ptr == NULL) && (particle->list_type != JFG_PART_LIST_NO_ASSET)) {
        render_helper_38(particle);
        return NULL;
    }

    particle->state_54 = JFG_PART_INIT_STATE_VAL;
    if ((emitter_def->flags_00 & JFG_PART_DEF_FLAG_EXTRA_200000) != 0U) {
        particle->flags_50 |= 0x00200000U;
    }

    if ((particle->sub_type == JFG_PART_LIST_MODEL) && (owner != NULL)) {
        owner->emit_flag_A2 = 1;
    }

    return particle;
}

OpaquePtr render_helper_37(s16 list_idx, s32 search_mode) {
    Wave3bMenuRenderJfgParticleListV2 *plist;
    s32 word_idx = 0;
    s32 bit_idx;
    u32 word_val;
    s32 slot_idx;
    Wave3bMenuRenderJfgParticle *particle;

    if (list_idx >= JFG_PART_LIST_MAX_TYPES) {
        return NULL;
    }

    plist = jfgGetParticleList(list_idx);
    if (plist == NULL) {
        return NULL;
    }

    if (plist->active_count >= plist->max_count) {
        if (plist->overflow_logged == 0) {
            plist->overflow_logged = 1;
        }
        return NULL;
    }

    if (search_mode == -1) {
        while ((word_idx <= plist->last_word_idx) && (plist->free_bitmap[word_idx] == 0)) {
            word_idx += 1;
        }
        if (word_idx > plist->last_word_idx) {
            return NULL;
        }
        word_val = (u32)plist->free_bitmap[word_idx];
        bit_idx = 0;
        while ((word_val & (1U << bit_idx)) == 0U) {
            bit_idx += 1;
        }
    } else {
        word_idx = plist->last_word_idx;
        while ((word_idx > 0) && (plist->free_bitmap[word_idx] == 0)) {
            word_idx -= 1;
        }
        word_val = (u32)plist->free_bitmap[word_idx];
        if (word_val == 0U) {
            return NULL;
        }
        bit_idx = 31;
        while ((word_val & (1U << bit_idx)) == 0U) {
            bit_idx -= 1;
        }
    }

    plist->free_bitmap[word_idx] = (s32)(word_val & ~(1U << bit_idx));
    slot_idx = (word_idx << 5) + bit_idx;
    if (slot_idx >= plist->max_count) {
        return NULL;
    }

    particle = &plist->items[slot_idx];
    particle->list_type = list_idx;
    plist->active_count += 1;
    return particle;
}
