/* Water wake/ripple simulation, display-list emission, and screen-fade/clear FX helpers. */

#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b04.h"

void ai_helper_3(OpaquePtr trail_raw, f32 pos_x, f32 pos_y, f32 pos_z, s16 angle, s32 dt) {
    Wave2MemAiJfgWakeTrail *trail = trail_raw;
    u8 head_idx = trail->head_idx;
    u8 node_count = trail->node_count;
    s32 is_new_segment = 0;
    u8 buf_idx;

    if (node_count != 0U) {
        u8 scan_idx = head_idx;
        s32 remaining = (s32)node_count - 1;

        while (1) {
            Wave2MemAiJfgWakeNode *node = &trail->nodes[scan_idx];

            scan_idx++;
            if ((s32)scan_idx >= (s32)trail->max_nodes) {
                scan_idx = 0U;
            }
            if (dt >= (s32)node->lifetime) {
                trail->head_idx = scan_idx;
                trail->node_count--;
            } else {
                break;
            }
            if (remaining == 0) {
                break;
            }
            remaining--;
        }
        head_idx = trail->head_idx;
    }

    trail->nodes[head_idx].alpha_flags |= JFG_WAKE_NODE_FLAG_SEG_START;

    if ((trail->flags & JFG_WAKE_TRAIL_FLAG_SPAWNING) != 0U) {
        s32 next_global_alpha = gEngineDataVar_442 + (dt * 0x10);

        if (trail->intensity == 0) {
            is_new_segment = 1;
        }
        trail->intensity = (s16)(trail->intensity + 0x40);
        if (trail->intensity >= 0x100) {
            trail->intensity = 0xFF;
        }
        gEngineDataVar_442 = (next_global_alpha >= 0x100) ? 0xFF : next_global_alpha;
    } else {
        s32 next_global_alpha = gEngineDataVar_442 - (dt * 0x10);

        trail->intensity = (s16)(trail->intensity - 0x40);
        if (trail->intensity < 0) {
            trail->intensity = 0;
        }
        gEngineDataVar_442 = (next_global_alpha < 0) ? 0 : next_global_alpha;
    }

    if ((trail->intensity != 0) && ((s32)trail->node_count < (s32)trail->max_nodes)) {
        Wave2MemAiJfgWakeNode *tail_node = &trail->nodes[trail->tail_idx];
        u8 alpha_flags = (u8)(trail->intensity >> 1);

        tail_node->lifetime = trail->node_lifetime;
        if (is_new_segment != 0) {
            alpha_flags |= JFG_WAKE_NODE_FLAG_SEG_START;
        }
        tail_node->alpha_flags = alpha_flags;
        tail_node->angle = angle;
        tail_node->t_coord = (s16)(((s32)trail->texture->height - 1) << 8);
        tail_node->pos_x = pos_x;
        tail_node->pos_z = pos_z;
        tail_node->pos_y = (s16)(s32)pos_y;
        tail_node->width = trail->initial_width;

        trail->tail_idx++;
        if ((s32)trail->tail_idx >= (s32)trail->max_nodes) {
            trail->tail_idx = 0U;
        }
        trail->node_count++;
    }

    buf_idx = (u8)(1U - trail->buf_idx);
    trail->buf_idx = buf_idx;
    trail->segment_count = 0U;

    if (trail->node_count != 0U) {
        JfgWakeVertex *vtx_main = trail->vtx_main_bufs[buf_idx];
        JfgWakeVertex *vtx_center = trail->vtx_center_bufs[buf_idx];
        Wave2MemAiJfgWakeTri *tris = trail->tri_bufs[buf_idx];
        s16 tex_u_max = (s16)(((s32)trail->texture->width - 1) << 5);
        u8 cur_idx = trail->head_idx;
        s8 tri_vtx_idx = 0;
        s16 vtx_count = 0;
        s16 tri_count = 0;
        s32 has_segment = 0;

        if (cur_idx != trail->tail_idx) {
            f32 dt_f = (f32)dt;

            do {
                Wave2MemAiJfgWakeNode *node = &trail->nodes[cur_idx];
                f32 sin_offset;
                f32 cos_offset;
                s8 vtx_alpha;
                s16 t_coord;

                cur_idx++;
                if ((s32)cur_idx >= (s32)trail->max_nodes) {
                    cur_idx = 0U;
                }

                if ((node->alpha_flags & JFG_WAKE_NODE_FLAG_SEG_START) != 0U) {
                    tri_vtx_idx = 0;
                    if (has_segment != 0) {
                        trail->segments[trail->segment_count].vtx_count = vtx_count;
                        trail->segments[trail->segment_count].tri_count = tri_count;
                        trail->segment_count++;
                    }
                    has_segment = 1;
                    trail->segments[trail->segment_count].vtx_main = vtx_main;
                    trail->segments[trail->segment_count].vtx_center = vtx_center;
                    trail->segments[trail->segment_count].tris = tris;
                    tri_count = 0;
                    vtx_count = 0;
                }

                node->lifetime = (u8)(node->lifetime - (u8)dt);
                node->width += trail->width_growth * dt_f;
                node->t_coord = (s16)(node->t_coord - (trail->t_scroll_speed * dt));

                sin_offset = Sinf((u32)(s32)node->angle) * node->width;
                cos_offset = Cosf((s32)node->angle) * node->width;
                vtx_alpha = (s8)((((s32)(node->alpha_flags & JFG_WAKE_NODE_ALPHA_MASK)) * gEngineDataVar_442) >> 7);

                vtx_main[0].x = (s16)(s32)(node->pos_x - cos_offset);
                vtx_main[0].y = node->pos_y;
                vtx_main[0].z = (s16)(s32)(node->pos_z + sin_offset);
                vtx_main[0].alpha = vtx_alpha;

                if (vtx_center == NULL) {
                    vtx_main[1].x = (s16)(s32)(node->pos_x + cos_offset);
                    vtx_main[1].z = (s16)(s32)(node->pos_z - sin_offset);
                } else {
                    vtx_main[1].x = (s16)(s32)node->pos_x;
                    vtx_main[1].z = (s16)(s32)node->pos_z;

                    vtx_center[0].x = (s16)(s32)(node->pos_x + cos_offset);
                    vtx_center[0].y = node->pos_y;
                    vtx_center[0].z = (s16)(s32)(node->pos_z - sin_offset);
                    vtx_center[0].alpha = vtx_alpha;

                    vtx_center[1].x = vtx_main[1].x;
                    vtx_center[1].y = node->pos_y;
                    vtx_center[1].z = vtx_main[1].z;
                    vtx_center[1].alpha = vtx_alpha;
                    vtx_center += 2;
                }

                vtx_main[1].y = node->pos_y;
                vtx_main[1].alpha = vtx_alpha;
                vtx_main += 2;
                vtx_count = (s16)(vtx_count + 2);

                t_coord = (s16)(node->t_coord >> 3);
                if (tri_vtx_idx != 0) {
                    tris[0].v2 = tri_vtx_idx;
                    tris[0].s2 = 0;
                    tris[0].t2 = t_coord;

                    tris[1].v1 = tri_vtx_idx;
                    tris[1].s1 = 0;
                    tris[1].t1 = t_coord;
                    tris[1].v2 = (s8)(tri_vtx_idx + 1);
                    tris[1].s2 = tex_u_max;
                    tris[1].t2 = t_coord;

                    tris += 2;
                    tri_count = (s16)(tri_count + 2);
                    if (((s32)tri_vtx_idx + 2) >= JFG_WAKE_MAX_CACHE_VERTS) {
                        tri_vtx_idx = 0;
                    }
                }

                tris[0].v0 = tri_vtx_idx;
                tris[0].s0 = 0;
                tris[0].t0 = t_coord;
                tris[0].v1 = (s8)(tri_vtx_idx + 1);
                tris[0].s1 = tex_u_max;
                tris[0].t1 = t_coord;

                tris[1].v0 = (s8)(tri_vtx_idx + 1);
                tris[1].s0 = tex_u_max;
                tris[1].t0 = t_coord;

                tri_vtx_idx = (s8)(tri_vtx_idx + 2);
            } while (cur_idx != trail->tail_idx);
        }

        trail->segments[trail->segment_count].vtx_count = vtx_count;
        trail->segments[trail->segment_count].tri_count = tri_count;
        trail->segment_count++;

        trail->anim_timer = (s16)(trail->anim_timer + (trail->anim_speed * dt));
        while ((s32)trail->anim_timer >= (s32)trail->texture->frame_limit) {
            trail->anim_timer = (s16)(trail->anim_timer - (s16)trail->texture->frame_limit);
        }
    }
}

void wakeUpdateRipple(OpaquePtr obj_raw, s32 dt) {
    JfgObject *obj = obj_raw;
    Wave2MemAiJfgWakeRipple *ripple = obj->state_ptr;
    s16 heading;

    if (ripple == NULL) {
        return;
    }

    if (ripple->active != 0U) {
        ripple->intensity = (s16)(ripple->intensity + 0x20);
        if (ripple->intensity >= 0x100) {
            ripple->intensity = 0xFF;
        }
    } else {
        ripple->intensity = (s16)(ripple->intensity - 0x20);
        if (ripple->intensity < 0) {
            ripple->intensity = 0;
        }
    }

    if ((ripple->anim_speed != 0) && (ripple->texture != NULL)) {
        ripple->anim_timer = (s16)(ripple->anim_timer + (ripple->anim_speed * dt));
        while ((s32)ripple->anim_timer >= (s32)ripple->texture->frame_limit) {
            ripple->anim_timer = (s16)(ripple->anim_timer - (s16)ripple->texture->frame_limit);
        }
    }

    if (ripple->intensity != 0) {
        u8 buf_idx = (u8)(1U - ripple->buf_idx);
        JfgWakeVertex *verts = ripple->quad_verts[buf_idx];
        s16 quad_y = (s16)(s32)ripple->height_y;
        f32 radius = ripple->radius;

        ripple->buf_idx = buf_idx;

        verts[0].x = (s16)(s32)(obj->pos.x + radius);
        verts[0].y = quad_y;
        verts[0].z = (s16)(s32)(obj->pos.z - radius);

        verts[1].x = (s16)(s32)(obj->pos.x - radius);
        verts[1].y = quad_y;
        verts[1].z = (s16)(s32)(obj->pos.z - radius);

        verts[2].x = (s16)(s32)(obj->pos.x + radius);
        verts[2].y = quad_y;
        verts[2].z = (s16)(s32)(obj->pos.z + radius);

        verts[3].x = (s16)(s32)(obj->pos.x - radius);
        verts[3].y = quad_y;
        verts[3].z = (s16)(s32)(obj->pos.z + radius);
    }

    heading = (s16)Arctanf(obj->vel_x, obj->vel_z);
    if (ripple->trail != NULL) {
        ai_helper_3(ripple->trail, obj->pos.x, ripple->height_y, obj->pos.z, heading, dt);
    }
}

void ai_helper_4(OpaquePtr trail_raw, BytePtr *dl_cursor) {
    Wave2MemAiJfgWakeTrail *trail = trail_raw;
    u32 env_byte;
    u32 env_rgba;
    s32 seg_idx;

    if ((s32)trail->segment_count <= 0) {
        return;
    }

    texDPTextureX(dl_cursor, trail->texture, 0x1F, (s32)trail->anim_timer << 8);
    if ((trail->texture->flags & JFG_WAKE_TEX_FLAG_ALPHA_FRAME) != 0) {
        env_byte = (u32)trail->anim_timer & 0xFFU;
    } else {
        env_byte = 0xFFU;
    }

    env_rgba = (env_byte << 24) | (env_byte << 16) | (env_byte << 8) | env_byte;
    fxEmitGfxCmd(dl_cursor, JFG_GFX_SETENVCOLOR, env_rgba);
    fxEmitGfxCmd(dl_cursor, JFG_GFX_SETPRIMCOLOR, 0xFFFFFFFFU);

    for (seg_idx = 0; seg_idx < (s32)trail->segment_count; seg_idx++) {
        Wave2MemAiJfgWakeSegment *seg = &trail->segments[seg_idx];
        s16 rem_tris = seg->tri_count;
        JfgWakeVertex *vtx_main = seg->vtx_main;
        JfgWakeVertex *vtx_center = seg->vtx_center;
        Wave2MemAiJfgWakeTri *tris = seg->tris;

        while (rem_tris != 0) {
            s16 batch_tris = (rem_tris < (JFG_WAKE_MAX_VTX_CHUNK_TRIS + 1)) ? rem_tris : JFG_WAKE_MAX_VTX_CHUNK_TRIS;
            s32 vtx_count = (s32)batch_tris + 2;
            u32 vtx_cmd_base = JFG_GFX_CMD_VTX | ((u32)((vtx_count * 10) + 8) & 0xFFFFU);
            u32 vtx_slot_bits = (u32)(vtx_count * 8);
            u32 vtx_main_addr = gfxSeg0Addr(vtx_main);
            u32 tris_addr = gfxSeg0Addr(tris);
            u32 tri_cmd_word0 = (((((u32)(batch_tris - 1) * 16U) | 1U) & 0xFFU) << 16) |
                                JFG_GFX_CMD_TRI | (((u32)batch_tris * 16U) & 0xFFFFU);

            rem_tris = (s16)(rem_tris - batch_tris);

            fxEmitGfxCmd(dl_cursor, vtx_cmd_base | (((vtx_slot_bits | (vtx_main_addr & 6U)) & 0xFFU) << 16), vtx_main_addr);
            fxEmitGfxCmd(dl_cursor, tri_cmd_word0, tris_addr);
            vtx_main += batch_tris;

            if (vtx_center != NULL) {
                u32 vtx_center_addr = gfxSeg0Addr(vtx_center);
                fxEmitGfxCmd(dl_cursor, vtx_cmd_base | (((vtx_slot_bits | (vtx_center_addr & 6U)) & 0xFFU) << 16), vtx_center_addr);
                fxEmitGfxCmd(dl_cursor, tri_cmd_word0, tris_addr);
                vtx_center += batch_tris;
            }

            tris += batch_tris;
        }
    }

    if (env_byte != 0xFFU) {
        fxEmitGfxCmd(dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);
        fxEmitGfxCmd(dl_cursor, JFG_GFX_SETENVCOLOR, 0xFFFFFFFFU);
    }
}

void wakeDrawRipple(OpaquePtr ripple_raw, BytePtr *dl_cursor) {
    Wave2MemAiJfgWakeRipple *ripple = ripple_raw;

    if ((ripple == NULL) || (ripple->texture == NULL)) {
        return;
    }

    if (ripple->intensity != 0) {
        u32 env_byte = 0xFFU;
        u32 prim_alpha;
        u32 env_rgba;
        u32 vtx_addr;
        u32 tri_addr;

        texDPTextureX(dl_cursor, ripple->texture, 0x0F, (s32)ripple->anim_timer << 8);
        fxEmitGfxCmd(dl_cursor, JFG_GFX_WAKE_RIPPLE_DL_CMD, JFG_WAKE_RIPPLE_DL_SEG_ADDR);

        if ((ripple->texture->flags & JFG_WAKE_TEX_FLAG_ALPHA_FRAME) != 0) {
            env_byte = (u32)ripple->anim_timer & 0xFFU;
        }

        prim_alpha = (u32)((((0xFF - (gEngineDataVar_442 >> 1)) * (s32)ripple->intensity) >> 8) & 0xFF);
        fxEmitGfxCmd(dl_cursor, JFG_GFX_SETPRIMCOLOR, 0xFFFFFF00U | prim_alpha);

        env_rgba = (env_byte << 24) | (env_byte << 16) | (env_byte << 8) | env_byte;
        fxEmitGfxCmd(dl_cursor, JFG_GFX_SETENVCOLOR, env_rgba);

        vtx_addr = gfxSeg0Addr(ripple->quad_verts[ripple->buf_idx]);
        fxEmitGfxCmd(dl_cursor, JFG_GFX_CMD_VTX | ((((0x20U | (vtx_addr & 6U)) & 0xFFU) << 16) | 0x0030U), vtx_addr);

        tri_addr = gfxSeg0Addr(ripple->quad_tris);
        fxEmitGfxCmd(dl_cursor, JFG_GFX_WAKE_RIPPLE_TRI_CMD, tri_addr);

        texDPInit(dl_cursor);
    }

    if (ripple->trail != NULL) {
        ai_helper_4(ripple->trail, dl_cursor);
    }

    fxEmitGfxCmd(dl_cursor, JFG_GFX_RDPPIPESYNC, 0U);
    fxEmitGfxCmd(dl_cursor, JFG_GFX_SETPRIMCOLOR, 0xFFFFFFFFU);
    fxEmitGfxCmd(dl_cursor, JFG_GFX_SETENVCOLOR, 0xFFFFFFFFU);
}

void fxInit(void) {
    s32 fx_buf = fxOpaqueToAddr(mmAlloc(JFG_FX_ALLOC_SIZE, (s32)JFG_FX_ALLOC_TAG));

    gEngineDataVar_426 = fx_buf;
    gEngineDataVar_427 = fx_buf + JFG_FX_STRIDE_TRAIL_A;
    gEngineDataVar_424 = gEngineDataVar_427 + JFG_FX_STRIDE_TRAIL_A;
    gEngineDataVar_425 = gEngineDataVar_424 + JFG_FX_STRIDE_TRAIL_B;
    gEngineStateVar_538 = gEngineDataVar_425 + JFG_FX_STRIDE_TRAIL_B;
    gEngineStateVar_539 = gEngineStateVar_538 + JFG_FX_STRIDE_PARTICLE;
    gEngineStateVar_540 = gEngineStateVar_539 + JFG_FX_STRIDE_PARTICLE;
    ai_helper_21();
}

void enableClearScreen(void) {
    gEngineDataVar_415 = 0;
}

s32 fxFadeOn(void) {
    if ((gEngineDataVar_416 != 0) &&
        ((gEngineDataVar_420 != 0U) ||
         ((gEngineDataVar_421 != 0U) && (gEngineDataVar_423 != 0)))) {
        return 1;
    }
    return 0;
}
