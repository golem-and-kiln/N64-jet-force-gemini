/* Renders sprite and 3D model particle lists into the active display list. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b12.h"

void render_helper_25(BytePtr *dl_ptr, s32 mtx_ptr, s32 vtx_ptr, OpaquePtr particle_list_raw) {
    Wave3bMenuRenderJfgParticleList *particle_list = particle_list_raw;
    JfgParticle *particles;
    s32 i;

    if (particle_list == NULL) {
        return;
    }

    particles = particle_list->particles;
    for (i = 0; i < particle_list->count; i++) {
        JfgParticle *part = &particles[i];

        if (part->kind == JFG_PART_KIND_SPRITE) {
            u8 color_mode = part->color_mode;
            JfgPartTexture *tex = part->resource_ptr;
            u8 r1 = part->r1;
            u8 g1 = part->g1;
            u8 b1 = part->b1;
            u8 r2 = 0;
            u8 g2 = 0;
            u8 b2 = 0;
            s32 sprite_mode = JFG_PART_SPR_MODE_DEFAULT;
            s32 alpha;

            if (color_mode != 0) {
                r2 = part->r2;
                g2 = part->g2;
                b2 = part->b2;
            }

            alpha = (part->alpha_fixed >> 8) & 0xFF;
            if ((part->flags_50 & JFG_PART_FLAG_BRIGHTNESS_SCALE) != 0) {
                s32 brightness = (s32)part->brightness;

                r1 = (u8)((brightness * (s32)r1) >> 8);
                g1 = (u8)((brightness * (s32)g1) >> 8);
                b1 = (u8)((brightness * (s32)b1) >> 8);
                if (color_mode != 0) {
                    r2 = (u8)((brightness * (s32)r2) >> 8);
                    g2 = (u8)((brightness * (s32)g2) >> 8);
                    b2 = (u8)((brightness * (s32)b2) >> 8);
                }
            }

            if ((tex->flags_06 & JFG_PART_TEX_FLAG_IA2) != 0) {
                if (color_mode == 0) {
                    r2 = (u8)(((s32)tex->ia2_r2 * (s32)r1) >> 8);
                    g2 = (u8)(((s32)tex->ia2_g2 * (s32)g1) >> 8);
                    b2 = (u8)(((s32)tex->ia2_b2 * (s32)b1) >> 8);
                    r1 = (u8)(((s32)tex->ia2_r1 * (s32)r1) >> 8);
                    g1 = (u8)(((s32)tex->ia2_g1 * (s32)g1) >> 8);
                    b1 = (u8)(((s32)tex->ia2_b1 * (s32)b1) >> 8);
                }

                if (color_mode != JFG_PART_COL_MODE_SWAPPED) {
                    sprSetIA2ColOverride(r1, g1, b1, r2, g2, b2);
                } else {
                    sprSetIA2ColOverride(r2, g2, b2, r1, g1, b1);
                }
            } else {
                u32 prim_rgba = ((u32)r1 << 24) | ((u32)g1 << 16) | ((u32)b1 << 8) | (u32)alpha;

                if (prim_rgba != 0U) {
                    jfgPartEmitGfxCmd(dl_ptr, JFG_GFX_RDPPIPESYNC, 0U);
                    jfgPartEmitGfxCmd(dl_ptr, JFG_PART_GFX_SETPRIMCOLOR, prim_rgba);
                }
            }

            if (alpha != JFG_PART_ALPHA_OPAQUE) {
                sprite_mode = JFG_PART_SPR_MODE_ALPHA;
            }

            camDoSprite(
                dl_ptr,
                jfgPartS32AsS32Ptr(mtx_ptr),
                jfgPartS32AsBytePtrPtr(vtx_ptr),
                part,
                jfgPartPtrAsS32(tex),
                sprite_mode,
                (u8)alpha
            );

            if ((tex->flags_06 & JFG_PART_TEX_FLAG_IA2) != 0) {
                sprClearIA2ColOverride();
            }
        }
    }

    jfgPartEmitGfxCmd(dl_ptr, JFG_GFX_RDPPIPESYNC, 0U);
    jfgPartEmitGfxCmd(dl_ptr, JFG_PART_GFX_SETPRIMCOLOR, JFG_PART_COLOR_WHITE);
    jfgPartEmitGfxCmd(dl_ptr, JFG_PART_GFX_SETENVCOLOR, JFG_PART_COLOR_WHITE);
}

void render_helper_26(BytePtr *dl_ptr, s32 mtx_ptr, s32 vtx_ptr, OpaquePtr particle_list_raw) {
    Wave3bMenuRenderJfgParticleList *particle_list = particle_list_raw;
    JfgParticle *particles;
    s32 i;

    (void)vtx_ptr;

    if (particle_list == NULL) {
        return;
    }

    particles = particle_list->particles;
    jfgPartEmitGfxCmd(dl_ptr, JFG_GFX_RDPPIPESYNC, 0U);

    for (i = 0; i < particle_list->count; i++) {
        JfgParticle *part = &particles[i];

        if (part->kind == JFG_PART_KIND_MODEL) {
            JfgPartModelInst *model_inst = part->resource_ptr;
            JfgPartTransform xform;
            u32 seg_dl;

            xform.rot_x = part->rot_x;
            xform.rot_y = part->rot_y;
            xform.rot_z = part->rot_z;
            xform.pad_06 = 0;
            xform.scale = part->scale;
            xform.pos = part->pos;

            camPushModelMtx(
                dl_ptr,
                jfgPartS32AsS32Ptr(mtx_ptr),
                jfgPartPtrAsS32(&xform),
                1.0f,
                0.0f
            );

            jfgPartEmitGfxCmd(dl_ptr, JFG_GFX_RDPPIPESYNC, 0U);

            if ((part->flags_50 & JFG_PART_FLAG_BRIGHTNESS_SCALE) != 0) {
                s32 brightness = (s32)part->brightness;
                u32 r = ((u32)(((s32)part->r1 * brightness) >> 8) & 0xFFU);
                u32 g = ((u32)(((s32)part->g1 * brightness) >> 8) & 0xFFU);
                u32 b = ((u32)(((s32)part->b1 * brightness) >> 8) & 0xFFU);
                u32 prim_rgba = (r << 24) | (g << 16) | (b << 8) | 0xFFU;

                jfgPartEmitGfxCmd(dl_ptr, JFG_PART_GFX_SETPRIMCOLOR, prim_rgba);
            } else {
                jfgPartEmitGfxCmd(dl_ptr, JFG_PART_GFX_SETPRIMCOLOR, JFG_PART_COLOR_WHITE);
            }

            seg_dl = model_inst->slot_addrs[model_inst->dl_slot_idx] + JFG_PART_KSEG0_WRAP_BASE;
            jfgPartEmitGfxCmd(
                dl_ptr,
                JFG_PART_GFX_MODELDL | (seg_dl & JFG_PART_DL_OFFSET_MASK),
                model_inst->vtx_addr + JFG_PART_KSEG0_WRAP_BASE
            );
            jfgPartEmitGfxCmd(
                dl_ptr,
                JFG_PART_GFX_DL,
                model_inst->def->dl_addr + JFG_PART_KSEG0_WRAP_BASE
            );
            jfgPartEmitGfxCmd(dl_ptr, JFG_PART_GFX_MODELDL, 0U);
        }
    }

    jfgPartEmitGfxCmd(dl_ptr, JFG_GFX_RDPPIPESYNC, 0U);
    jfgPartEmitGfxCmd(dl_ptr, JFG_PART_GFX_SETPRIMCOLOR, JFG_PART_COLOR_WHITE);
    camRestoreModelMtx(dl_ptr);
}
