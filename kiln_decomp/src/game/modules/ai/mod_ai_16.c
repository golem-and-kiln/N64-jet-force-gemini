/* Jet Force Gemini spider spit procedural texture generator, patrol node blocking, and patrol node queries. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b09.h"

static s16 jfgEncodeSpitTexel(u8 intensity) {
    s16 alpha = (s16)intensity;
    s16 hi_nibble = (s16)(alpha >> JFG_SPIT_ALPHA_HI_SHIFT);

    if (hi_nibble != 0) {
        alpha = (s16)(alpha * hi_nibble);
    }
    if (alpha >= 0x100) {
        alpha = JFG_SPIT_ALPHA_MAX;
    }
    return (s16)(u16)(((u32)intensity << 8) | (u32)(u16)alpha);
}

void GenerateSpitTexture(s32 slot_idx, OpaquePtr tex_desc_raw, s32 is_init) {
    JfgSpitTextureDesc *tex_desc = tex_desc_raw;
    JfgSpitParticle *particles = jfgGetSpitParticles();
    s32 width = (s32)tex_desc->width;
    s32 height = (s32)tex_desc->height;
    u8 *src_buf = (gMod151_spiderspitinit_bss_4 != 0) ? jfgGetCpuTexBufA(slot_idx) : jfgGetCpuTexBufB(slot_idx);
    u8 *dst_buf = NULL;
    s16 *row_dst = NULL;
    u8 *row_src = NULL;
    s32 spawn_timer = 0;
    s32 row_rem = 0;
    s32 i = 0;
    s32 x = 0;
    s32 y = 0;

    if (is_init != 0) {
        gMod151_spiderspitinit_bss_3 = 0;
        for (i = 0; i < JFG_SPIT_INIT_PARTICLE_BURST; i++) {
            spiderspitinit_step_1(width, height);
        }
        gMod151_spiderspitinit_bss_2 = 0;
        gMod151_spiderspitinit_bss_4 = 0;
    }

    spawn_timer = (gMod151_spiderspitinit_bss_2 & 0xFF) + 1;
    gMod151_spiderspitinit_bss_2 = spawn_timer;
    if ((spawn_timer & 0xFF) >= JFG_SPIT_SPAWN_INTERVAL_FRAMES) {
        spiderspitinit_step_1(width, height);
        gMod151_spiderspitinit_bss_2 = 0;
    }

    for (i = 0; i < JFG_SPIT_PARTICLE_COUNT; i++) {
        if (particles[i].lifetime != 0) {
            s32 px = (s32)particles[i].x >> 8;
            s32 py = (s32)particles[i].y >> 8;

            src_buf[(py * width) + px] = (u8)(particles[i].lifetime * JFG_SPIT_INTENSITY_SCALE);
            particles[i].x = (s16)(particles[i].x + particles[i].vx);
            particles[i].y = (s16)(particles[i].y + particles[i].vy);
            particles[i].lifetime = (s16)(particles[i].lifetime - 1);
        }
    }

    gMod151_spiderspitinit_bss_4 ^= 1U;
    dst_buf = (gMod151_spiderspitinit_bss_4 != 0) ? jfgGetCpuTexBufA(slot_idx) : jfgGetCpuTexBufB(slot_idx);

    for (y = 1; y < height - 1; y++) {
        for (x = 1; x < width - 1; x++) {
            s32 idx = (y * width) + x;
            s32 sum = (s32)src_buf[idx + width] + ((s32)src_buf[idx] * 4) +
                      (s32)src_buf[idx - 1] + (s32)src_buf[idx + 1] +
                      (s32)src_buf[idx - width];

            dst_buf[idx] = (u8)(sum >> 3);
        }
    }

    row_src = dst_buf;
    row_dst = tex_desc->pixels;
    for (row_rem = height - 1; row_rem >= 0; row_rem--) {
        if ((row_rem & 1) != 0) {
            for (x = 0; x < width; x++) {
                row_dst[x] = jfgEncodeSpitTexel(*row_src++);
            }
        } else {
            for (x = 0; x < width; x++) {
                s32 swizzle = ((x & JFG_SPIT_TMEM_WORD_SWAP_MASK) != 0) ? -2 : 2;
                row_dst[x + swizzle] = jfgEncodeSpitTexel(*row_src++);
            }
        }
        row_dst += width;
    }
}

void SetBlockedNodes(void) {
    s32 squadron_count = 0;
    JfgObject **squad_list = jfgGetSquadronList(&squadron_count);
    Wave7ModsAiJfgPatrolNode *nodes = jfgGetPatrolNodes();
    s32 i = 0;

    for (i = 0; i < MaxPatrolNodes; i++) {
        nodes[i].blocked_by = 0;
    }

    for (i = squadron_count - 1; i >= 0; i--) {
        Wave7ModsAiJfgSquadMemberState *member_state = squad_list[i]->state_ptr;

        if ((member_state->status_30 < JFG_SQUAD_STATUS_ACTIVE_LIMIT) &&
            ((member_state->mode_32 == JFG_SQUAD_MODE_PATROL) || (member_state->mode_32 == JFG_SQUAD_MODE_ALT))) {
            s16 node_pair = member_state->patrol_node_pair;
            s32 node_lo = node_pair & 0xFF;
            s32 node_hi = (node_pair & 0xFFFF) >> 8;

            if (node_lo != 0) {
                nodes[node_lo].blocked_by = member_state->squad_id_64;
            }
            if (node_hi != 0) {
                nodes[node_hi].blocked_by = member_state->squad_id_64;
            }
        }
    }
}

s16 GetClosestPatrolNode(f32 pos_x, f32 pos_y, u8 pos_z, s32 region_group) {
    f32 best_dist_sq = gMod154_getclosestpatrolnode_data_1;
    Wave7ModsAiJfgPatrolNode *nodes = jfgGetPatrolNodes();
    s16 best_node = 0;
    s32 i = 0;

    if (MaxPatrolNodes == 0) {
        return 0;
    }

    for (i = 1; i < MaxPatrolNodes; i++) {
        if ((region_group == 0) || (region_group == (s32)nodes[i].region_group)) {
            f32 dist_sq = GetRangeSquared(pos_x, pos_y, (f32)pos_z,
                                          nodes[i].pos.x, nodes[i].pos.y, nodes[i].pos.z);

            if (dist_sq < best_dist_sq) {
                best_dist_sq = dist_sq;
                best_node = (s16)(i & 0xFF);
            }
        }
    }

    return best_node;
}

s32 GetFurthestPatrolNode(f32 pos_x, f32 pos_y, u8 pos_z, s32 region_group) {
    f32 best_dist_sq = 0.0f;
    Wave7ModsAiJfgPatrolNode *nodes = jfgGetPatrolNodes();
    s32 best_node = 0;
    s32 i = 0;

    for (i = 1; i < MaxPatrolNodes; i++) {
        if ((region_group == 0) || (region_group == (s32)nodes[i].region_group)) {
            f32 dist_sq = GetRangeSquared(pos_x, pos_y, (f32)pos_z,
                                          nodes[i].pos.x, nodes[i].pos.y, nodes[i].pos.z);

            if (best_dist_sq < dist_sq) {
                best_dist_sq = dist_sq;
                best_node = i & 0xFF;
            }
        }
    }

    return best_node;
}

OpaquePtr getclosestpatrolnode_step_1(void) {
    f32 best_score = gMod154_getclosestpatrolnode_data_2;
    JfgPathQueueEntry *entries = jfgGetPathQueueEntries();
    JfgPathQueueEntry *best_entry = NULL;
    u32 max_cost = (u32)gMod154_getclosestpatrolnode_bss_7;
    s32 i = 0;

    for (i = 0; i < JFG_PATH_QUEUE_CAP; i++) {
        JfgPathQueueEntry *entry = &entries[i];

        if (entry->state == JFG_PATH_QUEUE_STATE_END) {
            break;
        }
        if ((entry->state == JFG_PATH_QUEUE_STATE_OPEN) &&
            ((u32)entry->cost < max_cost) &&
            (entry->depth < JFG_PATH_QUEUE_MAX_DEPTH)) {
            if (entry->score < best_score) {
                best_score = entry->score;
                best_entry = entry;
            }
        }
    }

    return best_entry;
}
