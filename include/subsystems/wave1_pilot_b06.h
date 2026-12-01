#ifndef SUBSYSTEMS_WAVE1_PILOT_B06_H
#define SUBSYSTEMS_WAVE1_PILOT_B06_H

#include <stddef.h>
#include "common.h"
#include "types/math.h"

/* Stack setup descriptor passed by CreateStaticInstance to objSetupObject. */
typedef struct JfgSquadStaticSetup {
    s16 type_id;        /* 0x00 */
    u8 def_size;        /* 0x02 */
    u8 reserved_03;     /* 0x03 */
    s16 pos_x;          /* 0x04 */
    s16 pos_y;          /* 0x06 */
    s16 pos_z;          /* 0x08 */
    s16 rot_x;          /* 0x0A */
    s16 rot_y;          /* 0x0C */
    s16 rot_z;          /* 0x0E */
    u8 instance_flags;  /* 0x10 */
    u8 reserved_11;     /* 0x11 */
} JfgSquadStaticSetup;

STATIC_ASSERT(offsetof(JfgSquadStaticSetup, type_id) == 0x00, "JfgSquadStaticSetup.type_id offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadStaticSetup, def_size) == 0x02, "JfgSquadStaticSetup.def_size offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadStaticSetup, pos_x) == 0x04, "JfgSquadStaticSetup.pos_x offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadStaticSetup, pos_y) == 0x06, "JfgSquadStaticSetup.pos_y offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadStaticSetup, pos_z) == 0x08, "JfgSquadStaticSetup.pos_z offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadStaticSetup, rot_x) == 0x0A, "JfgSquadStaticSetup.rot_x offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadStaticSetup, rot_y) == 0x0C, "JfgSquadStaticSetup.rot_y offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadStaticSetup, rot_z) == 0x0E, "JfgSquadStaticSetup.rot_z offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadStaticSetup, instance_flags) == 0x10, "JfgSquadStaticSetup.instance_flags offset mismatch");
STATIC_ASSERT(sizeof(JfgSquadStaticSetup) == 0x12, "JfgSquadStaticSetup must be 18 bytes");

/* Romdef entry stored in DisactivatedSquaddies. */
typedef struct JfgSquadRomdef {
    u8 header_bytes[0x11]; /* 0x00..0x10 */
    u8 squaddie_id;        /* 0x11 */
} JfgSquadRomdef;

STATIC_ASSERT(offsetof(JfgSquadRomdef, squaddie_id) == 0x11, "JfgSquadRomdef.squaddie_id offset mismatch");

/* Squad/squaddie object instance matching Rareware's JfgObject layout. */
typedef struct JfgSquadObject {
    s16 rot_x;                          /* 0x00 */
    s16 rot_y;                          /* 0x02 */
    s16 rot_z;                          /* 0x04 */
    s16 flags_06;                       /* 0x06 */
    f32 scale;                          /* 0x08 */
    Vec3f pos;                          /* 0x0C */
    u8 status_18;                       /* 0x18 */
    u8 flags_19;                        /* 0x19 */
    u8 flags_1A;                        /* 0x1A */
    u8 state_1B;                        /* 0x1B */
    f32 vel_x;                          /* 0x1C */
    f32 vel_y;                          /* 0x20 */
    struct JfgSquadObject *parent_obj;  /* 0x24 */
    f32 vel_z;                          /* 0x28 */
    Vec3f prev_pos;                     /* 0x2C */
    u8 body_38[0x04];                   /* 0x38..0x3B */
    s32 link_3C;                        /* 0x3C */
    u8 body_40[0x08];                   /* 0x40..0x47 */
    s16 obj_type;                       /* 0x48 */
    s16 model_id;                       /* 0x4A */
    OpaquePtr mesh_ptr;                 /* 0x4C */
    u8 def_index;                       /* 0x50 */
    s8 owner_id;                        /* 0x51 */
    u8 body_52[0x16];                   /* 0x52..0x67 */
    OpaquePtr state_ptr;                /* 0x68 */
    s32 link_6C;                        /* 0x6C */
    u8 body_70[0x30];                   /* 0x70..0x9F */
    u8 inactive_flag;                   /* 0xA0 */
} JfgSquadObject;

STATIC_ASSERT(offsetof(JfgSquadObject, flags_06) == 0x06, "JfgSquadObject.flags_06 offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadObject, scale) == 0x08, "JfgSquadObject.scale offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadObject, pos) == 0x0C, "JfgSquadObject.pos offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadObject, vel_y) == 0x20, "JfgSquadObject.vel_y offset mismatch");

/* Per-squadron state block pointed to by a squadron object's state_ptr. */
typedef struct JfgSquadronState {
    union {
        u32 flags;                      /* 0x00: bit 0x400000 checked by GetFormationInfo */
        struct {
            u8 flags_b0;                /* 0x00: bit 0x08 set on static instance */
            u8 flags_b1;                /* 0x01 */
            u8 flags_b2;                /* 0x02 */
            u8 normal_formation;        /* 0x03 */
        } bytes;
    } header;                           /* 0x00..0x03 */
    u8 normal_behaviour;                /* 0x04 */
    u8 normal_aux;                      /* 0x05 */
    u8 mode3_formation;                 /* 0x06 */
    u8 mode3_behaviour;                 /* 0x07 */
    u8 mode3_aux;                       /* 0x08 */
    u8 low_health_formation;            /* 0x09 */
    u8 low_health_behaviour;            /* 0x0A */
    u8 low_health_aux;                  /* 0x0B */
    u8 reserved_0C;                     /* 0x0C */
    u8 low_health_threshold_pct;        /* 0x0D */
    u8 body_0E[0x16];                   /* 0x0E..0x23 */
    s32 status_24;                      /* 0x24 */
    u8 body_28[0x02];                   /* 0x28..0x29 */
    s16 max_health;                     /* 0x2A */
    u8 body_2C[0x02];                   /* 0x2C..0x2D */
    s16 behaviour_timer;                /* 0x2E */
    u8 formation_mode;                  /* 0x30 */
    u8 cached_formation;                /* 0x31 */
    u8 cached_behaviour;                /* 0x32 */
    u8 override_behaviour;              /* 0x33 */
    u8 body_34[0x24];                   /* 0x34..0x57 */
    JfgSquadObject *first_squaddie;     /* 0x58 */
    u8 body_5C[0x08];                   /* 0x5C..0x63 */
    u8 squadron_id;                     /* 0x64 */
    u8 body_65[0x41];                   /* 0x65..0xA5 */
    s16 current_health;                 /* 0xA6 */
} JfgSquadronState;

STATIC_ASSERT(offsetof(JfgSquadronState, header) == 0x00, "JfgSquadronState.header offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, normal_behaviour) == 0x04, "JfgSquadronState.normal_behaviour offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, mode3_formation) == 0x06, "JfgSquadronState.mode3_formation offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, low_health_formation) == 0x09, "JfgSquadronState.low_health_formation offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, low_health_threshold_pct) == 0x0D, "JfgSquadronState.low_health_threshold_pct offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, status_24) == 0x24, "JfgSquadronState.status_24 offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, max_health) == 0x2A, "JfgSquadronState.max_health offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, behaviour_timer) == 0x2E, "JfgSquadronState.behaviour_timer offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, formation_mode) == 0x30, "JfgSquadronState.formation_mode offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, override_behaviour) == 0x33, "JfgSquadronState.override_behaviour offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, first_squaddie) == 0x58, "JfgSquadronState.first_squaddie offset mismatch");

/* Per-squaddie state block pointed to by a squaddie object's state_ptr. */
typedef struct JfgSquaddieState {
    u8 body_00[0x15];                   /* 0x00..0x14 */
    u8 squaddie_id;                     /* 0x15 */
    u8 body_16[0x12];                   /* 0x16..0x27 */
    JfgSquadObject *next_squaddie;      /* 0x28 */
    u8 body_2C[0x38];                   /* 0x2C..0x63 */
    s32 enemy_ptr;                      /* 0x64 */
    u8 body_68[0x40];                   /* 0x68..0xA7 */
    s32 grenade_ptr;                    /* 0xA8 */
} JfgSquaddieState;

STATIC_ASSERT(offsetof(JfgSquaddieState, squaddie_id) == 0x15, "JfgSquaddieState.squaddie_id offset mismatch");
STATIC_ASSERT(offsetof(JfgSquaddieState, next_squaddie) == 0x28, "JfgSquaddieState.next_squaddie offset mismatch");

#endif /* SUBSYSTEMS_WAVE1_PILOT_B06_H */
