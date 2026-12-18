/* Environment map coordinate generation, sprite/sky object controls, and model flag setter. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b14.h"

void lightEnviroMap(s32 vtx_base, BytePtr enviro_data, s32 normal_base, s32 dir_table_base) {
    const u8 *cursor = enviro_data;
    u32 normal_count = cursor[0];

    while (normal_count != 0U) {
        const JfgVec3s8 *dir_vec = jfgAddrToVec3s8(dir_table_base + ((s32)cursor[1] * 3));
        u16 flags = jfgReadEnviroU16(cursor, 2);
        u32 shift_s_idx = (flags >> 7) & JFG_ENVIRO_SHIFT_MASK;
        u32 shift_t_idx = flags & JFG_ENVIRO_SHIFT_MASK;
        u32 shift_s = (JFG_ENVIRO_SHIFT_BASE - shift_s_idx) & 31U;
        u32 shift_t = (JFG_ENVIRO_SHIFT_BASE - shift_t_idx) & 31U;
        u32 bias_s = JFG_ENVIRO_BIAS_BASE << (shift_s_idx & 31U);
        u32 bias_t = JFG_ENVIRO_BIAS_BASE << (shift_t_idx & 31U);
        s32 use_x_for_s = (flags & JFG_ENVIRO_FLAG_USE_X_FOR_S) != 0U;
        s32 use_z_for_t = (flags & JFG_ENVIRO_FLAG_USE_Z_FOR_T) != 0U;
        s32 dir_x = dir_vec->x;
        s32 dir_y = dir_vec->y;
        s32 dir_z = dir_vec->z;

        cursor += sizeof(JfgVec3s8) + 1;

        while (normal_count != 0U) {
            s16 normal_off = jfgReadEnviroS16(cursor, 0);
            const JfgVec3s8 *nrm = jfgAddrToVec3s8(normal_base + (s32)normal_off);
            s32 nx = nrm->x;
            s32 ny = nrm->y;
            s32 nz = nrm->z;
            s32 dot = (nx * dir_x) + (ny * dir_y) + (nz * dir_z);
            s32 s_diff;
            s32 t_diff;
            u32 s_coord;
            u32 t_coord;
            u32 packed_st;
            s32 has_more;

            cursor += sizeof(s16);

            if (use_x_for_s) {
                s_diff = (dot * nx) - (s32)((u32)dir_x << JFG_ENVIRO_DIR_FIXED_SHIFT);
            } else {
                s_diff = (dot * ny) - (s32)((u32)dir_y << JFG_ENVIRO_DIR_FIXED_SHIFT);
            }

            if (use_z_for_t) {
                t_diff = (dot * nz) - (s32)((u32)dir_z << JFG_ENVIRO_DIR_FIXED_SHIFT);
            } else {
                t_diff = (dot * ny) - (s32)((u32)dir_y << JFG_ENVIRO_DIR_FIXED_SHIFT);
            }

            s_coord = ((u32)s_diff >> shift_s) + bias_s;
            t_coord = ((u32)t_diff >> shift_t) + bias_t;
            packed_st = (s_coord << 16) | t_coord;

            do {
                s16 vtx_off = jfgReadEnviroS16(cursor, 0);
                s32 aligned_off;

                cursor += sizeof(s16);
                has_more = vtx_off & JFG_ENVIRO_VTX_MORE_BIT;
                aligned_off = (s32)vtx_off ^ has_more;
                jfgWritePackedTexCoord(vtx_base, aligned_off, packed_st);
            } while (has_more != 0);

            normal_count -= 1U;
        }

        normal_count = cursor[0];
    }
}

void spranimInit(OpaquePtr obj_raw, OpaquePtr def_raw) {
    JfgSpriteAnimObj *obj = obj_raw;
    const JfgSpriteAnimDef *def = def_raw;
    f32 speed_scale = (f32)def->speed_scale_byte;

    if (speed_scale < JFG_SPRANIM_MIN_SPEED_BYTE) {
        speed_scale = JFG_SPRANIM_MIN_SPEED_BYTE;
    }

    obj->scale = (*obj->base_scale_ptr) * (speed_scale / JFG_SPRANIM_SPEED_DIVISOR);
    obj->anim_param_or_sky_id = (s32)def->anim_param_byte;
    obj->anim_frame = (f32)def->initial_frame;
}

void spranimControl(OpaquePtr obj_raw, s32 delta_time) {
    JfgSpriteAnimObj *obj = obj_raw;
    s32 anim_mode = JFG_SPRANIM_DEFAULT_MODE;

    texAnimateSprite(*obj->sprite_slot, &anim_mode, obj->anim_param_or_sky_id, &obj->anim_frame, delta_time);
}

void sprasjiInit(OpaquePtr obj_raw, OpaquePtr def_raw) {
    JfgSpriteAnimObj *obj = obj_raw;
    const JfgSpriteAnimDef *def = def_raw;
    f32 speed_scale = (f32)def->speed_scale_byte;

    if (speed_scale < JFG_SPRANIM_MIN_SPEED_BYTE) {
        speed_scale = JFG_SPRANIM_MIN_SPEED_BYTE;
    }

    obj->scale = (*obj->base_scale_ptr) * (speed_scale / JFG_SPRANIM_SPEED_DIVISOR);
}

void spranimOnceControl(OpaquePtr obj_raw, s32 delta_time) {
    JfgSpriteAnimObj *obj = obj_raw;
    s32 anim_mode = JFG_SPRANIM_DEFAULT_MODE;
    f32 prev_frame = obj->anim_frame;

    texAnimateSprite(*obj->sprite_slot, &anim_mode, obj->anim_param_or_sky_id, &obj->anim_frame, delta_time);
    if (obj->anim_frame < prev_frame) {
        objFreeObject(obj_raw);
    }
}

void skyControl(OpaquePtr obj_raw, s32 unused_delta) {
    JfgSpriteAnimObj *obj = obj_raw;
    s32 hit_result = 0;

    (void)unused_delta;
    if (jfgHitPlayerAtPos(obj->pos.x, obj->pos.y, obj->pos.z, (f32)obj->trigger_radius, &hit_result) != 0) {
        trackSkySet(obj->anim_param_or_sky_id);
    }
}

void texscrollControl(OpaquePtr obj_raw, s32 delta_time) {
    JfgSpriteAnimObj *obj = obj_raw;
    JfgTexScrollState *scroll = obj->texscroll_state;
    s32 total_u = (scroll->step_u * delta_time) + scroll->accum_u;
    s32 total_v = (scroll->step_v * delta_time) + scroll->accum_v;

    scroll->accum_u = (s16)(total_u & 3);
    scroll->accum_v = (s16)(total_v & 3);
    trackAddTextureScroll((s32)scroll->tex_id, total_u >> 2, total_v >> 2);
}

void modelSetModelFlags(s32 flags) {
    gEngineDataVar_164 = flags;
}
