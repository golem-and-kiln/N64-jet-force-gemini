/* Line-trail and point-stream particle emitter frame update helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b15.h"

void render_helper_41(s32 *line_raw, s32 dt, s32 unused_flags) {
    OpaquePtr raw = line_raw;
    JfgPartLine *line = raw;
    JfgPartLineSeg *rotated_segs[JFG_PART_LINE_MAX_SEGS];
    s32 count = line->count;
    s32 expired = 0;
    s32 i;

    (void)unused_flags;

    while ((expired < count) && ((s32)line->segments[expired]->life < dt)) {
        expired++;
    }

    if (expired > 0) {
        s32 dst_idx;

        line->count = count - expired;
        for (i = 0; i < expired; i++) {
            rotated_segs[i] = line->segments[i];
        }
        for (dst_idx = 0; (dst_idx + expired) < JFG_PART_LINE_MAX_SEGS; dst_idx++) {
            line->segments[dst_idx] = line->segments[dst_idx + expired];
        }
        for (i = 0; i < expired; i++) {
            line->segments[dst_idx + i] = rotated_segs[i];
        }
    }

    if ((line->active == JFG_PART_STATE_DYING) && (line->count == 0)) {
        line->active = JFG_PART_STATE_FREE;
        if (line->tex != NULL) {
            texFreeTexture(line->tex);
        }
        return;
    }

    for (i = 0; i < line->count; i++) {
        JfgPartLineSeg *seg = line->segments[i];

        seg->life = (s16)(seg->life - dt);
        if (line->color_table != NULL) {
            if (seg->color_delay == 0) {
                ColorRGBA8 color;

                seg->color_idx = (s16)(seg->color_idx + dt);
                if (seg->color_idx >= line->color_count) {
                    seg->color_idx = (s16)(seg->color_idx - line->color_count);
                }
                color = line->color_table[seg->color_idx];
                seg->r = color.r;
                seg->g = color.g;
                seg->b = color.b;
            } else {
                seg->color_delay = (s16)(seg->color_delay - dt);
                if (seg->color_delay < 0) {
                    seg->color_idx = (s16)(seg->color_idx - seg->color_delay);
                }
            }
        }

        if (seg->alpha_delay == 0) {
            seg->alpha_fixed = (s16)(seg->alpha_fixed + (dt * seg->alpha_vel));
        } else {
            seg->alpha_delay = (s16)(seg->alpha_delay - dt);
            if (seg->alpha_delay < 0) {
                s16 overrun = seg->alpha_delay;

                seg->alpha_delay = 0;
                seg->alpha_fixed = (s16)(seg->alpha_fixed - (overrun * seg->alpha_vel));
            }
        }
    }

    if (line->active != JFG_PART_STATE_FREE) {
        if (line->trigger_flags & JFG_PART_TRIG_FLAG_RND_FRAME) {
            JfgPartTexHeader *tex = line->tex;
            s32 max_frame = ((s32)tex->anim_info >> 8) - 1;

            line->anim_frame = (f32)mathRnd(0, max_frame);
        } else {
            texAnimateTexSprite(line->tex, &line->type_flags);
        }
    }
}

void render_helper_42(BytePtr *stream_raw, s32 dt) {
    OpaquePtr raw = stream_raw;
    Wave3bMenuRenderJfgPartPointStream *stream = raw;
    s32 compacted = 0;
    s32 i;

    for (i = 0; i < stream->count; i++) {
        if (render_helper_39(stream->particles[i], dt) != 0) {
            stream->particles[i] = NULL;
            compacted = 1;
        }
    }

    if (compacted != 0) {
        s32 dst_idx;

        stream->count = 0;
        for (dst_idx = 0; dst_idx < JFG_PART_STREAM_MAX_PARTS; dst_idx++) {
            s32 found = 0;
            s32 src_idx;

            for (src_idx = dst_idx; src_idx < JFG_PART_STREAM_MAX_PARTS; src_idx++) {
                Wave3bMenuRenderJfgParticleV2 *particle = stream->particles[src_idx];

                if (particle != NULL) {
                    found = 1;
                    if (dst_idx != src_idx) {
                        stream->particles[dst_idx] = particle;
                        stream->particles[src_idx] = NULL;
                    }
                    stream->count++;
                    break;
                }
            }

            if (found == 0) {
                stream->particles[dst_idx] = NULL;
            }
        }
    }

    if ((stream->active == JFG_PART_STATE_DYING) && (stream->count == 0)) {
        stream->active = JFG_PART_STATE_FREE;
        if (stream->tex != NULL) {
            texFreeTexture(stream->tex);
            stream->tex = NULL;
        }
    }

    if (stream->active != JFG_PART_STATE_FREE) {
        JfgPartTexHeader *tex = stream->tex;

        if (stream->trigger_flags & JFG_PART_TRIG_FLAG_RND_FRAME) {
            s32 max_frame = ((s32)tex->anim_info >> 8) - 1;

            stream->anim_frame = (f32)mathRnd(0, max_frame);
        } else {
            texAnimateTexSprite(tex, &stream->type_flags);
        }
    }
}
