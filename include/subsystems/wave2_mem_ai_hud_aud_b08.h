#ifndef SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B08_H
#define SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B08_H

#include <stddef.h>
#include "common.h"
#include "game_api.h"

#define JFG_FX_MAX_LINES         0x94
#define JFG_FX_LINE_BUFFER_COUNT 2

#define JFG_RGBA5551_MASK        0x1F
#define JFG_RGBA5551_MAX         0x1F
#define JFG_RGBA5551_LIMIT       0x20

/* Queued 2D screen-space debug line entry (8 bytes per line at gEngineStateVar_542). */
typedef struct JfgFxLineEntry {
    s16 x1;
    s16 x2;
    u32 packed_y_color; /* bits 31..20: y1 (12b), bits 19..8: y2 (12b), bits 7..0: color (8b) */
} JfgFxLineEntry;

STATIC_ASSERT(sizeof(JfgFxLineEntry) == 8, "JfgFxLineEntry must be 8 bytes");
STATIC_ASSERT(offsetof(JfgFxLineEntry, x1) == 0x00, "JfgFxLineEntry.x1 offset mismatch");
STATIC_ASSERT(offsetof(JfgFxLineEntry, x2) == 0x02, "JfgFxLineEntry.x2 offset mismatch");
STATIC_ASSERT(offsetof(JfgFxLineEntry, packed_y_color) == 0x04, "JfgFxLineEntry.packed_y_color offset mismatch");

/* Double-buffered line queue (148 entries = 0x4A0 bytes per frame buffer). */
typedef struct JfgFxLineBuffer {
    JfgFxLineEntry entries[JFG_FX_MAX_LINES];
} JfgFxLineBuffer;

STATIC_ASSERT(sizeof(JfgFxLineBuffer) == 0x4A0, "JfgFxLineBuffer must be 1184 bytes");

static inline JfgFxLineBuffer *fxGetLineBuffers(void) {
    OpaquePtr raw = &gEngineStateVar_542;
    return raw;
}

static inline s32 *fxGetLineCounts(void) {
    OpaquePtr raw = &gEngineStateVar_544;
    return raw;
}

static inline u32 fxPackLineYColor(s16 y1, s16 y2, u8 color) {
    return (((u32)(s32)y1 & 0xFFFU) << 20) | (((u32)(s32)y2 & 0xFFFU) << 8) | (u32)color;
}

/* Full-signature implementation for fxDrawLine3D whose game_api.h prototype drops x1, y1 and mistypes z1..z2. */
void fxDrawLine3DCoords(f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2, u8 color);

#endif /* SUBSYSTEMS_WAVE2_MEM_AI_HUD_AUD_B08_H */
