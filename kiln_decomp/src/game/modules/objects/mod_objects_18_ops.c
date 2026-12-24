/* Planar reflection pass renderer (realReflectPrint) for models, weapons, beams, and shockwaves. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b14.h"

static void realReflectEmitReflectedMtx(
    BytePtr *dl_cursor,
    s32 *mtx_cursor,
    const JfgB14Transform *xf,
    Mtx44 *proj_mtx,
    s32 yaw_angle,
    s32 use_shiruken_yaw
) {
    Mtx44 local_mtx;
    Mtx44 mvp_mtx;

    jfgB14BuildScaleRpyXyzMtx(xf, &local_mtx);
    if (use_shiruken_yaw != 0) {
        jfgB14YawMtx(yaw_angle, &local_mtx);
    }
    mathMtxCatF(&local_mtx, proj_mtx, &mvp_mtx);
    mathMtxF2L(&mvp_mtx, jfgB14MtxFromWord(*mtx_cursor));

    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_MTX_PUSH, jfgB14Seg0Word((u32)*mtx_cursor));
    *mtx_cursor += (s32)sizeof(Mtx44);
}

static void realReflectDrawWeaponOverlay(
    BytePtr *dl_cursor,
    s32 *mtx_cursor,
    s32 vtx_cursor_word,
    JfgB14ReflectObj *obj
) {
    Wave8ModsObjectsJfgB14PlayerState *player_state = NULL;
    Mtx44 *weapon_mtx;
    u8 weapon_idx;

    if (obj->obj_type == JFG_B14_OBJ_TYPE_PLAYER) {
        JfgB14CharRecord *char_rec;
        player_state = obj->state;
        char_rec = mainGetGameCharacter(player_state->player_idx, player_state->char_slot);
        weapon_idx = char_rec->weapon_idx;
        weapon_mtx = &player_state->weapon_mtx;
    } else {
        weapon_mtx = obj->state;
        weapon_idx = (u8)obj->color_or_slot;
    }

    if ((obj->extra != NULL) && (obj->extra->weapon_obj != NULL)) {
        Wave8ModsObjectsJfgB14ModelInst *w_inst;

        if (weapon_idx > JFG_B14_WEAPON_SLOT_MAX) {
            weapon_idx = JFG_B14_WEAPON_SLOT_MAX;
        }
        w_inst = obj->extra->weapon_obj->model_insts[weapon_idx];
        if (w_inst != NULL) {
            JfgB14ModelData *w_model = w_inst->model;
            u32 w_dl = (obj->alpha < 0xFFU) ? w_model->trans_dl : w_model->opaque_dl;
            u32 w_tex = (w_model->tex_anim_flag != 0U)
                ? jfgB14Seg0Word(w_inst->tex_table[w_inst->mtx_buf_idx])
                : jfgB14GetNullTexSeg0();
            u32 vtx_dl = w_inst->vtx_dl[w_inst->mtx_buf_idx];

            mathMtxF2L(weapon_mtx, jfgB14MtxFromWord(*mtx_cursor));
            jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_MTX_WEAPON, jfgB14Seg0Word((u32)*mtx_cursor));
            *mtx_cursor += (s32)sizeof(Mtx44);

            jfgB14EmitGfxCmd(
                dl_cursor,
                ((jfgB14Seg0Word(vtx_dl) & 0x00FFFFFFU) | JFG_B14_GFX_CMD_MODELDL),
                jfgB14Seg0Word(w_inst->vtx_buf)
            );
            jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_TEXTURE_NULL, w_tex);
            jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_DL, jfgB14Seg0Word(w_dl));
            jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_MODELDL, 0U);
        }
    }

    if ((obj->obj_type == JFG_B14_OBJ_TYPE_PLAYER) && (player_state->flamethrower != NULL)) {
        JfgB14FlamethrowerState *flame = player_state->flamethrower;
        if ((((u32)flame->flags_620 << 6) >> 26) != 0U) {
            jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_MOVEWORD_LIGHT, 0U);
            jfgB14DrawFlamethrower(obj, flame, dl_cursor, mtx_cursor, vtx_cursor_word);
        }
    }
}

static void realReflectDrawModelObj(
    BytePtr *dl_cursor,
    s32 *mtx_cursor,
    s32 vtx_cursor_word,
    JfgB14ReflectObj *obj,
    f32 plane_y,
    f32 height_above,
    Mtx44 *proj_mtx,
    s32 *need_restore_proj
) {
    Wave8ModsObjectsJfgB14ModelInst *base_inst = obj->model_insts[obj->lod_idx];
    JfgB14ModelData *base_model = base_inst->model;
    s32 has_tex_anim = (base_model->tex_anim_flag != 0U) ? 1 : 0;
    s32 lod_bias = 0;
    Wave8ModsObjectsJfgB14ModelInst *draw_inst;
    JfgB14ModelData *draw_model;
    u32 model_dl;
    s32 drew_mtx = 0;

    if (obj->def->lod_dist > 0.0f) {
        if (obj->def->lod_dist < -camGetProjZ(obj->pos.x, obj->pos.y, obj->pos.z)) {
            lod_bias = 1;
        }
    }
    if ((obj->lod_idx + lod_bias) >= obj->def->num_lods) {
        lod_bias = 0;
    }

    draw_inst = obj->model_insts[obj->lod_idx + lod_bias];
    draw_model = draw_inst->model;
    model_dl = (obj->alpha == 0xFFU) ? draw_model->opaque_dl : draw_model->trans_dl;

    if (base_model->has_bones == 0) {
        JfgB14Transform xf;
        s32 yaw_angle = 0;
        s32 is_shiruken = (obj->obj_type == JFG_B14_OBJ_TYPE_SHIRUKEN) ? 1 : 0;

        xf.rot_x = (s16)(obj->rot_x + JFG_B14_ROT_FLIP_X);
        xf.rot_y = obj->rot_y;
        xf.rot_z = obj->rot_z;
        xf.flags_06 = 0;
        xf.scale = -obj->scale;
        xf.pos.x = obj->pos.x;
        xf.pos.y = plane_y - height_above;
        xf.pos.z = obj->pos.z;

        if (is_shiruken != 0) {
            JfgB14ShirukenState *shiruken_state = obj->state;
            yaw_angle = shiruken_state->spin_yaw;
        }
        realReflectEmitReflectedMtx(dl_cursor, mtx_cursor, &xf, proj_mtx, yaw_angle, is_shiruken);
        drew_mtx = 1;
    } else if (base_inst->dirty == 0) {
        JfgB14Transform inv_xf;
        JfgB14Transform refl_xf;
        Mtx44 inv_mtx;
        Mtx44 refl_mtx;
        Mtx44 mvp_mtx;

        inv_xf.rot_x = (s16)(-obj->rot_x);
        inv_xf.rot_y = (s16)(-obj->rot_y);
        inv_xf.rot_z = (s16)(-obj->rot_z);
        inv_xf.flags_06 = 0;
        inv_xf.scale = 1.0f;
        inv_xf.pos.x = -obj->pos.x;
        inv_xf.pos.y = -obj->pos.y;
        inv_xf.pos.z = -obj->pos.z;
        *need_restore_proj = 1;
        jfgB14BuildXyzYprSclMtx(&inv_xf, &inv_mtx);

        refl_xf.rot_x = (s16)(obj->rot_x + JFG_B14_ROT_FLIP_X);
        refl_xf.rot_y = obj->rot_y;
        refl_xf.rot_z = obj->rot_z;
        refl_xf.flags_06 = 0;
        refl_xf.scale = -1.0f;
        refl_xf.pos.x = obj->pos.x;
        refl_xf.pos.y = plane_y - height_above;
        refl_xf.pos.z = obj->pos.z;
        jfgB14BuildScaleRpyXyzMtx(&refl_xf, &refl_mtx);

        mathMtxCatF(&inv_mtx, &refl_mtx, &mvp_mtx);
        mathMtxCatF(&mvp_mtx, proj_mtx, &mvp_mtx);
        mathMtxF2L(&mvp_mtx, jfgB14MtxFromWord(*mtx_cursor));

        jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_MTX_NOPUSH, jfgB14Seg0Word((u32)*mtx_cursor));
        *mtx_cursor += (s32)sizeof(Mtx44);
        drew_mtx = 1;
    }

    if (drew_mtx == 0) {
        return;
    }

    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_SETENVCOLOR, (u32)obj->alpha | JFG_B14_COLOR_WHITE_NO_ALPHA);
    jfgB14EmitGfxCmd(
        dl_cursor,
        ((jfgB14Seg0Word(draw_inst->vtx_dl[draw_inst->mtx_buf_idx]) & 0x00FFFFFFU) | JFG_B14_GFX_CMD_MODELDL),
        jfgB14Seg0Word(draw_inst->vtx_buf)
    );
    if (has_tex_anim != 0) {
        u32 tex_word = (lod_bias != 0)
            ? jfgB14GetNullTexAddr()
            : jfgB14Seg0Word(base_inst->tex_table[base_inst->mtx_buf_idx]);
        jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_TEXTURE_NULL, tex_word);
    }
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_DL, jfgB14Seg0Word(model_dl));
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_MODELDL, 0U);

    if ((obj->obj_type == JFG_B14_OBJ_TYPE_PLAYER) || (obj->obj_type == JFG_B14_OBJ_TYPE_SQUADDIE)) {
        realReflectDrawWeaponOverlay(dl_cursor, mtx_cursor, vtx_cursor_word, obj);
    }

    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_MOVEWORD_LIGHT, 0U);
    texDPInit(dl_cursor);
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_SETENVCOLOR, JFG_B14_COLOR_WHITE);
}

static void realReflectDrawLaserObj(
    BytePtr *dl_cursor,
    s32 *mtx_cursor,
    JfgB14ReflectObj *obj,
    f32 plane_y,
    f32 height_above,
    Mtx44 *proj_mtx
) {
    JfgB14LaserState *laser_state = obj->state;
    JfgB14Transform xf;
    u32 dl_word;

    xf.rot_x = (s16)(obj->rot_x + JFG_B14_ROT_FLIP_X);
    xf.rot_y = obj->rot_y;
    xf.rot_z = obj->rot_z;
    xf.flags_06 = 0;
    xf.scale = -obj->scale;
    xf.pos.x = obj->pos.x;
    xf.pos.y = plane_y - height_above;
    xf.pos.z = obj->pos.z;

    realReflectEmitReflectedMtx(dl_cursor, mtx_cursor, &xf, proj_mtx, 0, 0);
    texDPInit(dl_cursor);
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_SETENVCOLOR, (u32)obj->alpha | JFG_B14_COLOR_WHITE_NO_ALPHA);
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_SETPRIMCOLOR, JFG_B14_COLOR_WHITE_NO_ALPHA);
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_MODELDL, 0U);
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_TEXTURE_NULL, jfgB14GetNullTexAddr());
    dl_word = (obj->alpha == 0xFFU) ? laser_state->opaque_dl : laser_state->trans_dl;
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_DL, jfgB14Seg0Word(dl_word));
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_MODELDL, 0U);
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_MOVEWORD_LIGHT, 0U);
    texDPInit(dl_cursor);
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_SETENVCOLOR, JFG_B14_COLOR_WHITE);
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_SETPRIMCOLOR, JFG_B14_COLOR_WHITE_NO_ALPHA);
}

static void realReflectDrawTracerObj(
    BytePtr *dl_cursor,
    s32 vtx_cursor_word,
    JfgB14ReflectObj *obj,
    f32 plane_y,
    f32 height_above
) {
    JfgB14TracerState *tracer_state = obj->state;
    JfgB14TracerHitbox *hitbox = obj->hitbox;
    Vec3f start_pos;
    Vec3f end_pos;

    if (tracer_state->mode != 0U) {
        end_pos.x = hitbox->pos_a.x;
        end_pos.y = plane_y - (hitbox->pos_a.y - plane_y);
        end_pos.z = hitbox->pos_a.z;
    } else {
        end_pos.x = hitbox->pos_b.x;
        end_pos.y = plane_y - (hitbox->pos_b.y - plane_y);
        end_pos.z = hitbox->pos_b.z;
    }

    start_pos.x = obj->pos.x;
    start_pos.y = plane_y - height_above;
    start_pos.z = obj->pos.z;

    jfgB14DrawTracer(
        dl_cursor,
        vtx_cursor_word,
        obj->model_insts[obj->lod_idx],
        tracer_state,
        &start_pos,
        &end_pos,
        tracer_state->width,
        obj->color_or_slot | 0xFF
    );
}

static void realReflectDrawFlameObj(
    BytePtr *dl_cursor,
    s32 *mtx_cursor,
    s32 vtx_cursor_word,
    JfgB14ReflectObj *obj,
    f32 plane_y,
    f32 height_above,
    Mtx44 *proj_mtx,
    const JfgMtxFixed44 *proj_mtx_fixed,
    s32 *need_restore_proj
) {
    JfgB14FlameObjState *flame_state = obj->state;
    const JfgB14FlameColorPair *color_pair;
    JfgB14Transform xf;
    f32 refl_y;
    s32 pass;
    const u8 *tri_cursor;
    const u8 *vtx_cursor;

    if (flame_state->active == 0) {
        return;
    }

    refl_y = plane_y - height_above;
    xf.rot_x = (s16)(obj->rot_x + JFG_B14_ROT_FLIP_X);
    xf.rot_y = obj->rot_y;
    xf.rot_z = obj->rot_z;
    xf.flags_06 = 0;
    xf.scale = -obj->scale;
    xf.pos.x = obj->pos.x;
    xf.pos.y = refl_y;
    xf.pos.z = obj->pos.z;

    realReflectEmitReflectedMtx(dl_cursor, mtx_cursor, &xf, proj_mtx, 0, 0);
    texDPTextureX(dl_cursor, obj->def->sprites_AC[0], JFG_B14_TEX_MODE_ALPHA, 0);
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_SETENVCOLOR, 0xFFFFFFC0U);

    color_pair = jfgB14GetFlameColorEntry(flame_state->color_idx);
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_SETPRIMCOLOR, color_pair->prim_a);

    tri_cursor = flame_state->tris;
    vtx_cursor = flame_state->verts;
    for (pass = 0; pass < JFG_B14_FLAME_PASS_COUNT; pass++) {
        u32 vtx_seg0 = jfgB14Seg0Addr(vtx_cursor);
        u32 tri_seg0 = jfgB14Seg0Addr(tri_cursor);

        jfgB14EmitGfxCmd(dl_cursor, ((((vtx_seg0 & 6U) | 0x90U) & 0xFFU) << 16) | JFG_B14_GFX_CMD_VTX | 0xBCU, vtx_seg0);
        jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_TRI_16, tri_seg0);

        vtx_cursor += 0xB4;
        tri_cursor += 0x100;
        vtx_seg0 = jfgB14Seg0Addr(vtx_cursor);
        tri_seg0 = jfgB14Seg0Addr(tri_cursor);

        jfgB14EmitGfxCmd(dl_cursor, ((((vtx_seg0 & 6U) | 0x90U) & 0xFFU) << 16) | JFG_B14_GFX_CMD_VTX | 0xBCU, vtx_seg0);
        jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_TRI_16, tri_seg0);

        vtx_cursor += 0xB4;
        tri_cursor += 0x100;

        if (pass == 0) {
            jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_RDPPIPESYNC, 0U);
            jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_SETPRIMCOLOR, color_pair->prim_b);
        }
    }

    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_MOVEWORD_LIGHT, 0U);

    if (flame_state->draw_sprite != 0U) {
        if (*need_restore_proj != 0) {
            jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_MTX_NOPUSH, jfgB14Seg0Addr(proj_mtx_fixed));
            *need_restore_proj = 0;
        }
        jfgB14DrawSpriteDirect(
            dl_cursor,
            mtx_cursor,
            vtx_cursor_word,
            obj->def->sprites_AC[1],
            (s16)(s32)obj->pos.x,
            (s16)(s32)refl_y,
            (s16)(s32)obj->pos.z,
            flame_state->sprite_rot,
            flame_state->sprite_scale
        );
    }

    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_SETENVCOLOR, JFG_B14_COLOR_WHITE);
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_SETPRIMCOLOR, JFG_B14_COLOR_WHITE_NO_ALPHA);
}

static void realReflectDrawShockwaveObj(
    BytePtr *dl_cursor,
    s32 *mtx_cursor,
    JfgB14ReflectObj *obj,
    f32 plane_y,
    f32 height_above,
    Mtx44 *proj_mtx
) {
    JfgB14SwObjState *sw_state = obj->state;
    JfgB14TextureDesc *sw_tex = sw_state->tex;
    JfgB14Transform xf;
    Mtx44 local_mtx;
    Mtx44 mvp_mtx;
    u32 prim_alpha;
    u32 prim_rgba;
    u32 env_rgba;
    u32 vtx_seg0;

    if (obj->rot_y != 0) {
        return;
    }

    xf.rot_x = (s16)(obj->rot_x + JFG_B14_ROT_FLIP_X);
    xf.rot_y = obj->rot_y;
    xf.rot_z = obj->rot_z;
    xf.flags_06 = 0;
    xf.scale = -obj->scale;
    xf.pos.x = obj->pos.x;
    xf.pos.y = plane_y - height_above;
    xf.pos.z = obj->pos.z;
    jfgB14BuildScaleRpyXyzMtx(&xf, &local_mtx);

    prim_alpha = ((sw_tex->flags_06 & 0x40) != 0) ? ((u32)sw_state->alpha & 0xFFU) : 0xFFU;
    prim_rgba = ((u32)sw_state->prim_rgb[0] << 24) |
                ((u32)sw_state->prim_rgb[1] << 16) |
                ((u32)sw_state->prim_rgb[2] << 8) |
                prim_alpha;
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_SETPRIMCOLOR, prim_rgba);

    env_rgba = ((u32)sw_state->env_rgb[0] << 24) |
               ((u32)sw_state->env_rgb[1] << 16) |
               ((u32)sw_state->env_rgb[2] << 8) |
               (((u32)sw_state->env_alpha >> 8) & 0xFFU);
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_SETENVCOLOR, env_rgba);

    mathMtxCatF(&local_mtx, proj_mtx, &mvp_mtx);
    mathMtxF2L(&mvp_mtx, jfgB14MtxFromWord(*mtx_cursor));
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_MTX_PUSH, jfgB14Seg0Word((u32)*mtx_cursor));
    *mtx_cursor += (s32)sizeof(Mtx44);

    texDPTextureX(dl_cursor, sw_tex, JFG_B14_TEX_MODE_DEFAULT, sw_state->alpha << 8);
    vtx_seg0 = jfgB14Seg0Addr(&sw_state->verts[sw_state->ring_idx * 200]);
    jfgB14EmitGfxCmd(dl_cursor, ((((vtx_seg0 & 6U) | 0xA0U) & 0xFFU) << 16) | JFG_B14_GFX_CMD_VTX | 0xD0U, vtx_seg0);
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_TRI_16, jfgB14GetSwPolygonsAddr());
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_TRI_4, jfgB14GetSwPolygonsExtAddr());
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_MOVEWORD_LIGHT, 0U);
    texDPInit(dl_cursor);
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_SETPRIMCOLOR, JFG_B14_COLOR_WHITE);
    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_SETENVCOLOR, JFG_B14_COLOR_WHITE);
}

void realReflectPrint(BytePtr *dl_cursor, s32 *mtx_cursor, s32 vtx_cursor_word) {
    Mtx44 *proj_mtx = jfgB14Mtx44FromS32Ptr(camGetProjectionMtx());
    JfgMtxFixed44 *proj_mtx_fixed;
    JfgB14ReflectEntry *entries = jfgB14GetReflectEntries();
    s32 need_restore_proj = 0;
    s32 i;

    gMod137_realreflectcreatelist_data_1 ^= 1;
    proj_mtx_fixed = jfgB14GetReflectProjMtx(gMod137_realreflectcreatelist_data_1);
    mathMtxF2L(proj_mtx, proj_mtx_fixed);

    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_SETGEOMETRYMODE, JFG_B14_GEOM_CULL_FRONT);

    for (i = 0; i < gMod137_realreflectcreatelist_bss_3; i++) {
        JfgB14ReflectObj *obj = entries[i].obj;
        f32 plane_y = entries[i].plane_y;
        f32 height_above = obj->pos.y - plane_y;
        s8 render_kind;

        if (height_above < 0.0f) {
            height_above = -height_above;
        }
        if ((obj->flags_06 & JFG_B14_OBJ_FLAG_HIDDEN) != 0) {
            continue;
        }

        render_kind = obj->def->render_kind;
        if (render_kind == JFG_B14_RENDER_KIND_MODEL) {
            realReflectDrawModelObj(dl_cursor, mtx_cursor, vtx_cursor_word, obj, plane_y, height_above, proj_mtx, &need_restore_proj);
        } else if (render_kind == JFG_B14_RENDER_KIND_FX) {
            switch (obj->obj_type) {
            case JFG_B14_OBJ_TYPE_LASER:
                realReflectDrawLaserObj(dl_cursor, mtx_cursor, obj, plane_y, height_above, proj_mtx);
                break;
            case JFG_B14_OBJ_TYPE_TRACER:
                realReflectDrawTracerObj(dl_cursor, vtx_cursor_word, obj, plane_y, height_above);
                break;
            case JFG_B14_OBJ_TYPE_FLAME:
                realReflectDrawFlameObj(dl_cursor, mtx_cursor, vtx_cursor_word, obj, plane_y, height_above, proj_mtx, proj_mtx_fixed, &need_restore_proj);
                break;
            case JFG_B14_OBJ_TYPE_SHOCKWAVE:
                realReflectDrawShockwaveObj(dl_cursor, mtx_cursor, obj, plane_y, height_above, proj_mtx);
                break;
            default:
                break;
            }
        } else if (render_kind == JFG_B14_RENDER_KIND_SIMPLE) {
            f32 saved_y;

            if (need_restore_proj != 0) {
                jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_MTX_NOPUSH, jfgB14Seg0Addr(proj_mtx_fixed));
                need_restore_proj = 0;
            }
            saved_y = obj->pos.y;
            obj->pos.y = plane_y - height_above;
            obj->scale = -obj->scale;
            jfgB14PrintObject(dl_cursor, mtx_cursor, vtx_cursor_word, obj);
            obj->pos.y = saved_y;
        }
    }

    jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_CLRGEOMETRYMODE, JFG_B14_GEOM_CULL_FRONT);
    if (need_restore_proj != 0) {
        jfgB14EmitGfxCmd(dl_cursor, JFG_B14_GFX_CMD_MTX_NOPUSH, jfgB14Seg0Addr(proj_mtx_fixed));
    }
}
