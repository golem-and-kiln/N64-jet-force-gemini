/* Clone blob shadow scanline rasterizer/blur helpers and FMV streaming lifecycle. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b04.h"

void cloneblobsetup_step_1(void) {
    JfgCloneBlobSpan *spans = jfgGetCloneBlobSpans();
    s32 row;

    for (row = 0; row < JFG_CLONE_BLOB_MAX_SPANS; row++) {
        spans[row].min_x = 0U;
        spans[row].max_x = 0U;
    }
}

void cloneblobsetup_step_2(s32 center_x, s32 center_y, s32 radius) {
    s32 x = 0;
    s32 y = radius;
    s32 dx_step = 3;
    s32 diag_step = (-radius * 2) + 5;
    s32 decision = 1 - radius;

    cloneblobsetup_step_1();
    cloneblobsetup_step_3(center_x, center_y, 0, radius);

    if (radius > 0) {
        do {
            x += 1;
            if (decision < 0) {
                decision += dx_step;
                dx_step += 2;
                diag_step += 2;
            } else {
                decision += diag_step;
                dx_step += 2;
                diag_step += 4;
                y -= 1;
            }
            cloneblobsetup_step_3(center_x, center_y, x, y);
        } while (x < y);
    }

    cloneblobsetup_step_5();
}

void cloneblobsetup_step_3(s32 center_x, s32 center_y, s32 dx, s32 dy) {
    s32 neg_dx = -dx;
    s32 neg_dy = -dy;

    cloneblobsetup_step_4(center_x, center_y, dx, dy);
    cloneblobsetup_step_4(center_x, center_y, dy, dx);
    cloneblobsetup_step_4(center_x, center_y, dy, neg_dx);
    cloneblobsetup_step_4(center_x, center_y, dx, neg_dy);
    cloneblobsetup_step_4(center_x, center_y, neg_dx, neg_dy);
    cloneblobsetup_step_4(center_x, center_y, neg_dy, neg_dx);
    cloneblobsetup_step_4(center_x, center_y, neg_dy, dx);
    cloneblobsetup_step_4(center_x, center_y, neg_dx, dy);
}

void cloneblobsetup_step_4(s32 center_x, s32 center_y, s32 off_x, s32 off_y) {
    s32 px = center_x + off_x + gMod049_cloneblobsetup_bss_2;
    s32 py = center_y + off_y + gMod049_cloneblobsetup_bss_4;
    s32 width = gMod049_cloneblobsetup_bss_1;
    s32 height = gMod049_cloneblobsetup_bss_3;
    JfgCloneBlobSpan *spans = jfgGetCloneBlobSpans();
    JfgCloneBlobSpan *span = NULL;
    u8 encoded_x = 0U;
    u8 cur_min = 0U;
    u8 cur_max = 0U;

    if (px < 0) {
        px = 0;
    } else if (px >= width) {
        px = width - 1;
    }

    encoded_x = (u8)((u32)px | JFG_CLONE_BLOB_SPAN_VALID_BIT);

    if (py < 0) {
        py = 0;
    } else if (py >= height) {
        py = height - 1;
    }

    span = &spans[py];
    cur_min = span->min_x;

    if (((cur_min & JFG_CLONE_BLOB_SPAN_VALID_BIT) == 0U) &&
        ((span->max_x & JFG_CLONE_BLOB_SPAN_VALID_BIT) == 0U)) {
        span->min_x = encoded_x;
        return;
    }

    if (((cur_min & JFG_CLONE_BLOB_SPAN_VALID_BIT) != 0U) &&
        ((span->max_x & JFG_CLONE_BLOB_SPAN_VALID_BIT) == 0U)) {
        if (encoded_x < cur_min) {
            span->max_x = cur_min;
            span->min_x = encoded_x;
        } else {
            span->max_x = encoded_x;
        }
        return;
    }

    if (((cur_min & JFG_CLONE_BLOB_SPAN_VALID_BIT) != 0U) &&
        ((span->max_x & JFG_CLONE_BLOB_SPAN_VALID_BIT) != 0U)) {
        cur_max = span->max_x;
        if (encoded_x < cur_min) {
            span->min_x = encoded_x;
        } else if (cur_max < encoded_x) {
            span->max_x = encoded_x;
        }
    }
}

void cloneblobsetup_step_5(void) {
    JfgCloneBlobSpan *spans = jfgGetCloneBlobSpans();
    BytePtr row_ptr = gMod049_cloneblobsetup_bss_5;
    s32 row = 0;

    for (row = 0; row < gMod049_cloneblobsetup_bss_3; row++) {
        u8 start_raw = spans[row].min_x;

        if ((start_raw & JFG_CLONE_BLOB_SPAN_VALID_BIT) != 0U) {
            u8 end_raw = spans[row].max_x;
            s32 x = (s32)(start_raw & (u8)~JFG_CLONE_BLOB_SPAN_VALID_BIT);

            if ((end_raw & JFG_CLONE_BLOB_SPAN_VALID_BIT) != 0U) {
                s32 end_x = (s32)(end_raw & (u8)~JFG_CLONE_BLOB_SPAN_VALID_BIT);

                while (x <= end_x) {
                    if ((x & 1) != 0) {
                        row_ptr[x >> 1] |= JFG_CLONE_BLOB_PIXEL_ODD_BIT;
                    } else {
                        row_ptr[x >> 1] |= JFG_CLONE_BLOB_PIXEL_EVEN_BIT;
                    }
                    x += 1;
                }
            }
        }

        row_ptr += gMod049_cloneblobsetup_bss_1 >> 1;
    }
}

void cloneblobsetup_step_6(void) {
    s32 row_count = gMod049_cloneblobsetup_bss_3 - 2;
    BytePtr pix = gMod049_cloneblobsetup_bss_5;
    s32 row = 0;

    if (row_count <= 0) {
        return;
    }

    for (row = 0; row < row_count; row++) {
        s32 col_count = (gMod049_cloneblobsetup_bss_1 >> 1) - 1;
        s32 col = 0;

        for (col = 0; col < col_count; col++) {
            u8 r0c0 = pix[0];
            u8 r0c1 = pix[1];
            u8 r1c0 = pix[JFG_CLONE_BLOB_BLUR_STRIDE];
            u8 r1c1 = pix[JFG_CLONE_BLOB_BLUR_STRIDE + 1];
            u8 r2c0 = pix[JFG_CLONE_BLOB_BLUR_STRIDE * 2];
            u8 r2c1 = pix[(JFG_CLONE_BLOB_BLUR_STRIDE * 2) + 1];

            s32 r0c0_hi = r0c0 >> 4;
            s32 r0c0_lo = r0c0 & 0x0F;
            s32 r0c1_hi = r0c1 >> 4;
            s32 r1c0_hi = r1c0 >> 4;
            s32 r1c1_hi = r1c1 >> 4;
            s32 r2c0_hi = r2c0 >> 4;
            s32 r2c0_lo = r2c0 & 0x0F;
            s32 r2c1_hi = r2c1 >> 4;

            s32 sum_lo = r0c0_hi + r0c0_lo + r0c1_hi + r1c0_hi + r1c1_hi + r2c0_hi + r2c0_lo + r2c1_hi;
            u8 new_r1c0 = (u8)((r1c0 & 0xF0U) | (((u32)sum_lo >> 3) & 0x0FU));
            u8 r1c1_lo = (u8)(r1c1 & 0x0FU);
            s32 sum_hi = r0c0_lo + r0c1_hi + (r0c1 & 0x0F) + (new_r1c0 & 0x0F) +
                         r1c1_lo + r2c0_lo + r2c1_hi + (r2c1 & 0x0F);

            pix[JFG_CLONE_BLOB_BLUR_STRIDE] = new_r1c0;
            pix[JFG_CLONE_BLOB_BLUR_STRIDE + 1] = (u8)(r1c1_lo | (((u32)sum_hi << 1) & 0xF0U));
            pix += 1;
        }

        pix += 1;
    }
}

OpaquePtr fmvStart(s8 fmv_id, s16 screen_x, s16 screen_y, s8 alpha, s32 flags) {
    JfgFmvStream *players = jfgGetFmvPlayers();
    JfgFmvStream *stream = NULL;
    JfgFmvTableEntry *entry = NULL;
    s32 bpp = 0;
    s32 buf_size = 0;
    s32 slot = 0;

    for (slot = 0; slot < JFG_FMV_MAX_PLAYERS; slot++) {
        if (players[slot].fmv_id < 0) {
            stream = &players[slot];
            break;
        }
    }

    if (stream == NULL) {
        return NULL;
    }

    entry = &jfgGetFmvTable()[fmv_id];
    switch (entry->bpp_mode) {
    case 0:
        bpp = 32;
        stream->tex_fmt = 0;
        break;
    case 1:
        bpp = 4;
        stream->tex_fmt = 3;
        break;
    case 2:
        bpp = 8;
        stream->tex_fmt = 2;
        break;
    case 3:
        bpp = 16;
        stream->tex_fmt = 1;
        break;
    default:
        bpp = 0;
        stream->tex_fmt = 0;
        break;
    }

    buf_size = ((s32)entry->width * bpp * (s32)entry->height) >> 3;
    if (buf_size == 0) {
        return stream;
    }

    stream->fmv_id = fmv_id;
    stream->alpha = (u8)alpha;
    stream->flags = (u8)((u32)flags | JFG_FMV_FLAG_FIRST_FRAME);
    stream->frame_pos = 0;
    stream->screen_x = screen_x;
    stream->screen_y = screen_y;
    stream->cur_slot = -1;
    stream->next_slot = -1;

    for (slot = 0; slot < JFG_FMV_NUM_BUFFERS; slot++) {
        stream->slot_frames[slot] = -1;
        stream->buffers[slot] = mmAlloc(buf_size, JFG_FMV_ALLOC_TAG);
    }

    if ((stream->buffers[0] == NULL) ||
        (stream->buffers[1] == NULL) ||
        (stream->buffers[2] == NULL) ||
        (stream->buffers[3] == NULL)) {
        fmvStop(jfgFmvStreamAsBytes(stream));
        return NULL;
    }

    stream->slot_frames[0] = 0;
    jfgFmvLoadFrame(stream->buffers[0], entry->rom_offset, entry->frame_size);

    stream->slot_frames[1] = 1;
    jfgFmvLoadFrame(stream->buffers[1], entry->rom_offset + entry->frame_size, entry->frame_size);

    viFrameRateReset();
    return stream;
}

void fmvStop(BytePtr stream_raw) {
    OpaquePtr raw = stream_raw;
    JfgFmvStream *stream = raw;
    s32 slot = 0;

    if ((stream == NULL) || (stream->fmv_id == -1)) {
        return;
    }

    stream->fmv_id = -1;
    for (slot = 0; slot < JFG_FMV_NUM_BUFFERS; slot++) {
        if (stream->buffers[slot] != NULL) {
            jfgFmvFreeBuffer(stream->buffers[slot]);
            stream->buffers[slot] = NULL;
        }
    }
}

void fmvUpdate(OpaquePtr stream_raw, s32 dt) {
    JfgFmvStream *stream = stream_raw;
    JfgFmvTableEntry *entry = NULL;
    s32 max_pos = 0;
    s32 frame_pos = 0;
    s32 step = 0;
    s32 cur_frame = 0;
    s32 next_frame = 0;
    s32 cur_slot = -1;
    s32 next_slot = -1;
    s32 slot = 0;

    if ((stream == NULL) || (stream->fmv_id == -1)) {
        return;
    }

    entry = &jfgGetFmvTable()[stream->fmv_id];
    if ((stream->flags & JFG_FMV_FLAG_LOOP) != 0U) {
        max_pos = ((s32)entry->frame_count << 8) - 1;
    } else {
        max_pos = ((s32)entry->frame_count - 1) << 8;
    }

    if ((stream->flags & JFG_FMV_FLAG_FIRST_FRAME) != 0U) {
        frame_pos = stream->frame_pos;
        stream->flags &= (u8)~JFG_FMV_FLAG_FIRST_FRAME;
    } else {
        frame_pos = stream->frame_pos;
        step = (((s32)entry->fps << 8) / JFG_FMV_FPS_BASE) * dt;

        do {
            u8 flags = stream->flags;

            if ((flags & JFG_FMV_FLAG_REVERSE) != 0U) {
                frame_pos -= step;
                stream->frame_pos = frame_pos;
                if (frame_pos < 0) {
                    if ((flags & JFG_FMV_FLAG_LOOP) != 0U) {
                        if ((flags & JFG_FMV_FLAG_PINGPONG) != 0U) {
                            frame_pos = -frame_pos;
                            stream->frame_pos = frame_pos;
                            stream->flags = (u8)(flags & ~JFG_FMV_FLAG_REVERSE);
                        } else {
                            frame_pos += max_pos;
                            stream->frame_pos = frame_pos;
                        }
                    } else {
                        frame_pos = 0;
                        stream->frame_pos = 0;
                    }
                }
            } else {
                frame_pos += step;
                stream->frame_pos = frame_pos;
                if (max_pos < frame_pos) {
                    if ((flags & JFG_FMV_FLAG_PINGPONG) != 0U) {
                        frame_pos = (max_pos - frame_pos) + max_pos;
                        stream->frame_pos = frame_pos;
                        stream->flags = (u8)(flags | JFG_FMV_FLAG_REVERSE);
                    } else if ((flags & JFG_FMV_FLAG_LOOP) != 0U) {
                        frame_pos -= max_pos;
                        stream->frame_pos = frame_pos;
                    } else {
                        frame_pos = max_pos;
                        stream->frame_pos = max_pos;
                    }
                }
            }
        } while ((frame_pos < 0) || (max_pos < frame_pos));
    }

    cur_frame = frame_pos >> 8;
    next_frame = cur_frame + 1;
    if (next_frame >= (s32)entry->frame_count) {
        next_frame = 0;
    }

    for (slot = JFG_FMV_NUM_BUFFERS - 1; slot >= 0; slot--) {
        s8 cached = stream->slot_frames[slot];

        if (cur_frame == (s32)cached) {
            cur_slot = slot;
        }
        if (next_frame == (s32)cached) {
            next_slot = slot;
        }
    }

    if (cur_slot < 0) {
        for (slot = JFG_FMV_NUM_BUFFERS - 1; slot >= 0; slot--) {
            if ((slot != next_slot) &&
                (slot != (s32)stream->cur_slot) &&
                (slot != (s32)stream->next_slot)) {
                stream->slot_frames[slot] = (s8)cur_frame;
                jfgFmvLoadFrame(
                    stream->buffers[slot],
                    entry->rom_offset + ((u32)cur_frame * entry->frame_size),
                    entry->frame_size
                );
                cur_slot = slot;
                break;
            }
        }
    }

    if (next_slot < 0) {
        for (slot = JFG_FMV_NUM_BUFFERS - 1; slot >= 0; slot--) {
            if ((slot != cur_slot) &&
                (slot != (s32)stream->cur_slot) &&
                (slot != (s32)stream->next_slot)) {
                stream->slot_frames[slot] = (s8)next_frame;
                jfgFmvLoadFrame(
                    stream->buffers[slot],
                    entry->rom_offset + ((u32)next_frame * entry->frame_size),
                    entry->frame_size
                );
                next_slot = slot;
                break;
            }
        }
    }

    stream->cur_slot = (s8)cur_slot;
    stream->next_slot = (s8)next_slot;
}
