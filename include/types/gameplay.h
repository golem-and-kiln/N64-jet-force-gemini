#ifndef TYPES_GAMEPLAY_H
#define TYPES_GAMEPLAY_H

#include "common.h"
#include "types/math.h"

typedef struct JfgPlayerState {
    Vec3f position;
    Vec3f velocity;
    Vec3s rotation;
    s16 character_id;
    s32 health;
    s32 max_health;
    s32 active_weapon;
    u32 status_flags;
} JfgPlayerState;

typedef struct JfgCameraState {
    Vec3f eye_pos;
    Vec3f target_pos;
    f32 fov_deg;
    f32 near_plane;
    f32 far_plane;
    s32 mode_id;
} JfgCameraState;

typedef struct JfgAudioChannelSlot {
    u32 handle_value;
    u32 channel_words[7];
} JfgAudioChannelSlot;
STATIC_ASSERT(sizeof(JfgAudioChannelSlot) == 0x20, "JfgAudioChannelSlot must be 32 bytes");

typedef struct JfgSaveSlotHeader {
    u32 magic;
    u16 checksum;
    u8 character_flags;
    u8 planet_mask;
} JfgSaveSlotHeader;
STATIC_ASSERT(sizeof(JfgSaveSlotHeader) == 8, "JfgSaveSlotHeader must be 8 bytes");

#endif /* TYPES_GAMEPLAY_H */
