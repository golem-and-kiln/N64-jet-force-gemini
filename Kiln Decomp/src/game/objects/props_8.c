/* Track texture UV scrolling animation controller (animControl). */

#include "game_api.h"
#include "subsystems/wave4b_objects_b13.h"

static void wrapTriUvAxis(s16 *c0, s16 *c1, s16 *c2, s32 wrap) {
    if ((s32)*c0 > (wrap * 2)) {
        *c0 = (s16)(*c0 - wrap);
        *c1 = (s16)(*c1 - wrap);
        *c2 = (s16)(*c2 - wrap);
    }
    if (*c0 < 0) {
        *c0 = (s16)(*c0 + wrap);
        *c1 = (s16)(*c1 + wrap);
        *c2 = (s16)(*c2 + wrap);
    }
}

void animControl(OpaquePtr obj_raw, s32 delta_time) {
    JfgB13Object *obj = obj_raw;
    JfgB13TexAnimState *anim = obj->state_ptr;
    s16 u_total = (s16)(anim->u_accum + (s32)(((u32)(s32)anim->u_speed * (u32)delta_time) << JFG_TEXANIM_FRAC_SHIFT));
    s16 v_total = (s16)(anim->v_accum + (s32)(((u32)(s32)anim->v_speed * (u32)delta_time) << JFG_TEXANIM_FRAC_SHIFT));
    s32 du = u_total >> JFG_TEXANIM_FRAC_SHIFT;
    s32 dv = v_total >> JFG_TEXANIM_FRAC_SHIFT;
    const JfgB13TrackHeader *track_hdr;
    const JfgB13TrackBlock *block;
    const JfgB13TrackGroup *group;
    u8 tex_idx;
    s32 uv_wrap;
    s32 tri_idx;
    s32 tri_end;

    anim->u_accum = (s16)(u_total & JFG_TEXANIM_FRAC_MASK);
    anim->v_accum = (s16)(v_total & JFG_TEXANIM_FRAC_MASK);

    if (anim->block_idx == JFG_TEXANIM_INVALID_BLOCK) {
        return;
    }

    track_hdr = jfgB13GetTrack();
    block = &track_hdr->blocks[anim->block_idx];
    group = &block->groups[anim->batch_idx];
    tex_idx = group[0].tex_idx;
    if (tex_idx == JFG_TEXANIM_INVALID_TEX) {
        return;
    }

    uv_wrap = (s32)track_hdr->textures[tex_idx].tex->width_units << JFG_TEXANIM_WRAP_SHIFT;
    tri_end = group[1].tri_start;

    for (tri_idx = group[0].tri_start; tri_idx < tri_end; tri_idx++) {
        JfgB13TrackRenderTri *tri = &block->render_tris[tri_idx];

        if ((tri->flags & JFG_TEXANIM_SKIP_TRI_BIT) != 0U) {
            continue;
        }

        wrapTriUvAxis(&tri->v0, &tri->v1, &tri->v2, uv_wrap);
        wrapTriUvAxis(&tri->u0, &tri->u1, &tri->u2, uv_wrap);

        tri->v0 = (s16)(tri->v0 + dv);
        tri->v1 = (s16)(tri->v1 + dv);
        tri->v2 = (s16)(tri->v2 + dv);
        tri->u0 = (s16)(tri->u0 + du);
        tri->u1 = (s16)(tri->u1 + du);
        tri->u2 = (s16)(tri->u2 + du);
    }
}
