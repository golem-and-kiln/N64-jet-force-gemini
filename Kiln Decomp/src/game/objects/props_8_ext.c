/* Shockwave display-list renderer (objDrawShockWave) and animation path object initializer (animseqInitPath). */

#include "game_api.h"
#include "subsystems/wave4b_objects_b13.h"

static u32 packRgba8(u8 r, u8 g, u8 b, u8 a) {
    return ((u32)r << 24) | ((u32)g << 16) | ((u32)b << 8) | (u32)a;
}

s32 objDrawShockWave(BytePtr *dlist_ptr, s32 *mtx_ptr, OpaquePtr obj_raw) {
    JfgB13Object *obj = obj_raw;
    JfgGfxCommand *dl = jfgB13BeginGfxList(*dlist_ptr);
    s32 mtx = *mtx_ptr;
    JfgB13ShockwaveState *state;
    u8 env_alpha;
    u8 prim_alpha;
    const JfgB13ShockwaveSegPair *ring_verts;
    u32 vtx_seg_addr;
    u32 vtx_flags;
    BytePtr dl_bytes;

    dl->word0 = JFG_GFX_RDPPIPESYNC;
    dl->word1 = 0U;
    dl++;

    if (obj->rot_y != 0) {
        const JfgB13Camera *cam = camGetPtr();

        obj->rot_x = (s16)(-cam->rot_x);
    }

    state = obj->state_ptr;
    if ((state->texture->flags_06 & JFG_SW_TEX_FLAG_ENV_ALPHA) != 0) {
        env_alpha = (u8)(state->tex_anim_timer & 0xFF);
    } else {
        env_alpha = 0xFFU;
    }

    dl->word0 = JFG_SW_GFX_SETENVCOLOR;
    dl->word1 = packRgba8(state->cycle_inner.r, state->cycle_inner.g, state->cycle_inner.b, env_alpha);
    dl++;

    prim_alpha = (u8)(((s32)state->alpha_fixed >> 8) & 0xFF);
    dl->word0 = JFG_SW_GFX_SETPRIMCOLOR;
    dl->word1 = packRgba8(state->cycle_outer.r, state->cycle_outer.g, state->cycle_outer.b, prim_alpha);
    dl++;

    dl_bytes = jfgB13EndGfxList(dl);
    camPushModelMtx(&dl_bytes, &mtx, jfgB13ObjToS32(obj_raw), 1.0f, 0.0f);
    texDPTextureX(&dl_bytes, state->texture, JFG_SW_TEX_MODE, state->tex_anim_timer << 8);
    dl = jfgB13BeginGfxList(dl_bytes);

    ring_verts = state->mesh.rings[state->buf_index];
    vtx_seg_addr = jfgB13Kseg0ToSeg0(ring_verts);
    vtx_flags = ((vtx_seg_addr & JFG_SW_GFX_VTX_ALIGN_MASK) | JFG_SW_GFX_VTX_FLAG_BASE) & 0xFFU;
    dl->word0 = (vtx_flags << 16) | JFG_SW_GFX_VTX_CMD_BASE;
    dl->word1 = vtx_seg_addr;
    dl++;

    dl->word0 = JFG_SW_GFX_TRI_BATCH1_CMD;
    dl->word1 = jfgB13GetShockwavePolysSeg0(0U);
    dl++;

    dl->word0 = JFG_SW_GFX_TRI_BATCH2_CMD;
    dl->word1 = jfgB13GetShockwavePolysSeg0(JFG_SW_GFX_TRI_BATCH2_OFFSET);
    dl++;

    dl_bytes = jfgB13EndGfxList(dl);
    camPopModelMtx(&dl_bytes);
    dl = jfgB13BeginGfxList(dl_bytes);

    dl->word0 = JFG_SW_GFX_SETENVCOLOR;
    dl->word1 = 0xFFFFFFFFU;
    dl++;

    dl->word0 = JFG_SW_GFX_SETPRIMCOLOR;
    dl->word1 = 0xFFFFFFFFU;
    dl++;

    *dlist_ptr = jfgB13EndGfxList(dl);
    *mtx_ptr = mtx;
    return 0;
}

void animseqInitPath(s32 path_id) {
    JfgB13AnimPathEntry *path = jfgB13GetAnimPathEntry(path_id);

    if (path == NULL) {
        return;
    }

    if ((path->head != NULL) && (path->obj == NULL) && (path->obj_type != -1)) {
        JfgB13AnimPathSetupDesc setup_desc;
        JfgB13Object *spawned;
        s16 obj_type = path->obj_type;

        if ((obj_type == JFG_ANIMPATH_TYPE_CHAR_A) || (obj_type == JFG_ANIMPATH_TYPE_CHAR_B)) {
            s32 char_slot = mainGetPlayerCharacter(0);

            if (mainGetGameFlag(JFG_ANIMPATH_CHAR_FLAG_ALT) != 0) {
                char_slot |= 4;
            }
            path->obj_type = jfgB13GetCharTable510()[char_slot & 7];
            obj_type = path->obj_type;
        }

        if ((obj_type == JFG_ANIMPATH_TYPE_MULTI_B) ||
            (obj_type == JFG_ANIMPATH_TYPE_MULTI_A) ||
            (obj_type == JFG_ANIMPATH_TYPE_MULTI_C)) {
            const JfgB13LevelHeader *lvl = jfgB13GetLevelHeader();
            s32 next_char = mainGetNextCharacter() & 3;

            if ((lvl->level_type == JFG_ANIMPATH_LEVEL_TYPE_1) ||
                (lvl->level_type == JFG_ANIMPATH_LEVEL_TYPE_2)) {
                path->obj_type = jfgB13GetCharTable511()[next_char];
            } else {
                path->obj_type = jfgB13GetCharTable512()[next_char];
            }
        }

        setup_desc.type_id = path->obj_type;
        setup_desc.entry_size = JFG_ANIMPATH_SETUP_SIZE;
        setup_desc.reserved_03 = 0U;
        setup_desc.pos_x = (s16)(s32)path->head->pos.x;
        setup_desc.pos_y = (s16)(s32)path->head->pos.y;
        setup_desc.pos_z = (s16)(s32)path->head->pos.z;

        spawned = jfgB13SetupObject(&setup_desc, 1);
        path->obj = spawned;
        if (spawned != NULL) {
            spawned->flags_06 = (s16)(spawned->flags_06 | JFG_ANIMPATH_OBJ_FLAG_ACTIVE);
            spawned->anim_timer = 0;

            if (spawned->obj_type == JFG_ANIMPATH_OBJ_ANIMPLAYER) {
                objAddAnimPlayer(jfgB13ObjToS32(path->obj));
            }

            obj_type = path->obj_type;
            path->state_24 = -1;
            path->state_25 = -1;
            path->state_26 = 0;
            path->state_27 = 0;
            path->state_2A = 0;
            path->speed_2C = 1.0f;
            path->progress_30 = 0.0f;

            if ((obj_type == JFG_ANIMPATH_TYPE_RACER_A) ||
                (obj_type == JFG_ANIMPATH_TYPE_RACER_B) ||
                (obj_type == JFG_ANIMPATH_TYPE_RACER_C)) {
                spawned->model_idx = (s8)(mainGetNextCharacter() & 3);
                if (spawned->model_idx == 3) {
                    spawned->model_idx = (s8)(racingCharacter & 3);
                }
                if (spawned->model_idx >= spawned->def->part_count) {
                    spawned->model_idx = 0;
                }
            }

            if (path->obj->subpart_5C != NULL) {
                JfgB13ObjHitState *hit_state = path->obj->hit_state;

                hit_state->flags_0A = (u16)(hit_state->flags_0A & JFG_ANIMPATH_HIT_FLAG_CLEAR);
            }
        }
    }

    path->state_28 = JFG_ANIMPATH_STATE_READY;
    path->state_29 = 0;
}
