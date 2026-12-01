#ifndef SUBSYSTEMS_WAVE1_PILOT_B07_H
#define SUBSYSTEMS_WAVE1_PILOT_B07_H

#include <stddef.h>
#include "common.h"
#include "types/math.h"
#include "types/runlink.h"

/* CIC6105 boot RAM self-test addresses and expected instruction signatures (KSEG1). */
#define JFG_BOOT_CIC6105_RAM_TEST1_REG (*(volatile u32 *)0xA02FB1F4U)
#define JFG_BOOT_CIC6105_RAM_TEST2_REG (*(volatile u32 *)0xA02FE1C0U)
#define JFG_BOOT_CIC6105_MAGIC1 0xAD090010U
#define JFG_BOOT_CIC6105_MAGIC2 0xAD170014U

/* ROM symbol table offsets used by GetSymbolName for debug symbol lookups. */
#define JFG_SYMTAB_OFFSETS_ROM 0x01FEB040U
#define JFG_SYMTAB_STRINGS_ROM 0x01FED550U

/* Runlink overlay module IDs and object/romdef type constants. */
#define JFG_MODULE_SQUADS 3
#define JFG_OBJ_TYPE_SQUADRON 0x17
#define JFG_OBJ_TYPE_PATH_LINKER 0x1B
#define JFG_SQUAD_SUBTYPE_SKIP 0x2CE
#define JFG_CTRL_SQUADDIE 0x18

typedef enum JfgRelocMode {
    JFG_RELOC_MODE_EXTERNAL = 0,
    JFG_RELOC_MODE_SECTION = 1,
    JFG_RELOC_MODE_JUMP = 2,
    JFG_RELOC_MODE_DATA = 3
} JfgRelocMode;

typedef enum JfgRelocKind {
    JFG_RELOC_KIND_WORD32 = 2,
    JFG_RELOC_KIND_JUMP26 = 4,
    JFG_RELOC_KIND_HI16 = 5,
    JFG_RELOC_KIND_LO16 = 6
} JfgRelocKind;

typedef enum JfgMainSectionTag {
    JFG_SEG_MAIN_DATA_ALT = 4093,
    JFG_SEG_MAIN_DATA = 4094,
    JFG_SEG_MAIN_BSS = 4095
} JfgMainSectionTag;

/* Patrol node descriptor (0x34 bytes per node in PatrolNodes). */
typedef struct JfgPatrolNode {
    Vec3f pos;
    s32 link_0C;
    s32 config_10;
    union {
        u32 flags;
        struct {
            u16 flags_hi;
            u8 link_node;
            u8 flags_lo;
        } parts;
    } info;
    u8 node_type;
    u8 chance;
    u8 body_1A[0x15];
    s8 reset_flag;
    u8 tail_30[0x04];
} JfgPatrolNode;

STATIC_ASSERT(sizeof(JfgPatrolNode) == 0x34, "JfgPatrolNode must be 52 bytes");
STATIC_ASSERT(offsetof(JfgPatrolNode, info) == 0x14, "JfgPatrolNode.info offset mismatch");
STATIC_ASSERT(offsetof(JfgPatrolNode, node_type) == 0x18, "JfgPatrolNode.node_type offset mismatch");
STATIC_ASSERT(offsetof(JfgPatrolNode, chance) == 0x19, "JfgPatrolNode.chance offset mismatch");
STATIC_ASSERT(offsetof(JfgPatrolNode, reset_flag) == 0x2F, "JfgPatrolNode.reset_flag offset mismatch");

/* Parent transform/position reference pointed to by JfgSquadronState::parent_obj. */
typedef struct JfgSquadronParent {
    u8 header_00[0x0C];
    Vec3f pos;
} JfgSquadronParent;

STATIC_ASSERT(offsetof(JfgSquadronParent, pos) == 0x0C, "JfgSquadronParent.pos offset mismatch");

/* Squadron runtime state block (pointed to by JfgSquadronObj::state_ptr and gEngineStateVar_335). */
typedef struct JfgSquadronState {
    u8 active_level;
    u8 group_id;
    u8 body_02[0x18];
    u8 behavior_flags_1A;
    u8 body_1B[0x09];
    s8 speed;
    u8 body_25[0x03];
    u16 flags_28;
    u16 flags_2A;
    u16 subtype_2C;
    s16 turn_steps;
    u8 mode_30;
    u8 body_31[0x02];
    u8 behaviour;
    u8 sub_flags_34;
    u8 body_35[0x07];
    s16 node_pair;
    s16 heading;
    s16 target_x;
    s16 target_y;
    s16 target_z;
    u8 body_46[0x12];
    OpaquePtr parent_obj;
    u8 body_5C[0x07];
    u8 count_63;
    u8 squad_id;
    u8 body_65;
    s16 start_x;
    s16 start_y;
    s16 start_z;
    f32 lerp_t;
    f32 lerp_step;
    u8 body_74;
    u8 door_id;
    u8 body_76[0x12];
    s32 flag_id_base;
    s32 next_flag_id;
} JfgSquadronState;

STATIC_ASSERT(offsetof(JfgSquadronState, group_id) == 0x01, "JfgSquadronState.group_id offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, behavior_flags_1A) == 0x1A, "JfgSquadronState.behavior_flags_1A offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, speed) == 0x24, "JfgSquadronState.speed offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, flags_28) == 0x28, "JfgSquadronState.flags_28 offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, subtype_2C) == 0x2C, "JfgSquadronState.subtype_2C offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, turn_steps) == 0x2E, "JfgSquadronState.turn_steps offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, mode_30) == 0x30, "JfgSquadronState.mode_30 offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, behaviour) == 0x33, "JfgSquadronState.behaviour offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, sub_flags_34) == 0x34, "JfgSquadronState.sub_flags_34 offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, node_pair) == 0x3C, "JfgSquadronState.node_pair offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, heading) == 0x3E, "JfgSquadronState.heading offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, target_x) == 0x40, "JfgSquadronState.target_x offset mismatch");
STATIC_ASSERT(offsetof(JfgSquadronState, parent_obj) == 0x58, "JfgSquadronState.parent_obj offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgSquadronState, count_63) == 0x63, "JfgSquadronState.count_63 offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgSquadronState, squad_id) == 0x64, "JfgSquadronState.squad_id offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgSquadronState, start_x) == 0x66, "JfgSquadronState.start_x offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgSquadronState, lerp_t) == 0x6C, "JfgSquadronState.lerp_t offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgSquadronState, door_id) == 0x75, "JfgSquadronState.door_id offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgSquadronState, flag_id_base) == 0x88, "JfgSquadronState.flag_id_base offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgSquadronState, next_flag_id) == 0x8C, "JfgSquadronState.next_flag_id offset mismatch");

/* Object instance view covering squadron and path-linker fields up to queued_for_removal (0xA0). */
typedef struct JfgSquadronObj {
    union {
        s16 rot_x;
        s32 header_word;
    } head;
    s16 rot_z;
    s16 flags_06;
    f32 scale;
    Vec3f pos;
    u8 body_18[0x24];
    s32 *link_3C;
    u8 body_40[0x08];
    s16 obj_type;
    s16 model_id;
    u8 body_4C[0x1C];
    OpaquePtr state_ptr;
    u8 body_6C[0x34];
    u8 queued_for_removal;
} JfgSquadronObj;

STATIC_ASSERT(offsetof(JfgSquadronObj, pos) == 0x0C, "JfgSquadronObj.pos offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgSquadronObj, link_3C) == 0x3C, "JfgSquadronObj.link_3C offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgSquadronObj, obj_type) == 0x48, "JfgSquadronObj.obj_type offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgSquadronObj, state_ptr) == 0x68, "JfgSquadronObj.state_ptr offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgSquadronObj, queued_for_removal) == 0xA0, "JfgSquadronObj.queued_for_removal offset mismatch");

/* Path-linker object state (obj_type == 0x1B). */
typedef struct JfgPathLinkerState {
    s16 path_ids[4];
    u8 reserved_08[0x04];
    u8 node_steps[4];
    u8 reserved_10;
    u8 link_tag;
} JfgPathLinkerState;

STATIC_ASSERT(offsetof(JfgPathLinkerState, path_ids) == 0x00, "JfgPathLinkerState.path_ids offset mismatch");
STATIC_ASSERT(offsetof(JfgPathLinkerState, node_steps) == 0x0C, "JfgPathLinkerState.node_steps offset mismatch");
STATIC_ASSERT(offsetof(JfgPathLinkerState, link_tag) == 0x11, "JfgPathLinkerState.link_tag offset mismatch");

/* Linked animation path node and path header referenced via animpath[id]. */
typedef struct JfgAnimPathNode {
    u8 body_00[0x1E];
    u8 link_tag;
    u8 body_1F[0x09];
    struct JfgAnimPathNode *next;
} JfgAnimPathNode;

STATIC_ASSERT(offsetof(JfgAnimPathNode, link_tag) == 0x1E, "JfgAnimPathNode.link_tag offset mismatch");
STATIC_ASSERT(sizeof(OpaquePtr) != 4 || offsetof(JfgAnimPathNode, next) == 0x28, "JfgAnimPathNode.next offset mismatch");

typedef struct JfgAnimPathEntry {
    u8 header_00[0x20];
    JfgAnimPathNode *head;
} JfgAnimPathEntry;

STATIC_ASSERT(offsetof(JfgAnimPathEntry, head) == 0x20, "JfgAnimPathEntry.head offset mismatch");

/* Variable-length ROM definition entry in level romlists. */
typedef struct JfgRomdefEntry {
    union {
        struct {
            s16 obj_def_id;
            u8 entry_size;
            u8 flags_03;
        } fields;
        s32 header_word;
    } head;
    u8 body_04[0x0D];
    u8 squad_id;
    u8 body_12[0x06];
    s8 flag_slot;
} JfgRomdefEntry;

STATIC_ASSERT(offsetof(JfgRomdefEntry, squad_id) == 0x11, "JfgRomdefEntry.squad_id offset mismatch");
STATIC_ASSERT(offsetof(JfgRomdefEntry, flag_slot) == 0x18, "JfgRomdefEntry.flag_slot offset mismatch");

/* 32-bit MIPS instruction word and immediate halfword view for relocation patching. */
typedef union JfgMipsInsn {
    u32 word;
    s32 s32_word;
    struct {
        u16 opcode_hi;
        u16 imm16;
    } parts;
} JfgMipsInsn;

STATIC_ASSERT(sizeof(JfgMipsInsn) == 4, "JfgMipsInsn must be 4 bytes");

/* Runlink relocation entry with big-endian byte view of encoded_site[3] (offset 0x07). */
typedef struct JfgRunlinkRelocItem {
    u32 symbol_or_offset;
    union {
        u32 encoded_site;
        struct {
            u8 site_hi[3];
            u8 flags_byte;
        } parts;
    } site;
} JfgRunlinkRelocItem;

STATIC_ASSERT(sizeof(JfgRunlinkRelocItem) == 8, "JfgRunlinkRelocItem must be 8 bytes");

/* DMA scratch buffer for GetSymbolName (96 bytes, 4-byte aligned). */
typedef union JfgSymNameBuffer {
    u32 words[24];
    u8 bytes[96];
} JfgSymNameBuffer;

STATIC_ASSERT(sizeof(JfgSymNameBuffer) == 0x60, "JfgSymNameBuffer must be 96 bytes");

/* Typed adapters bridging game_api.h integer-typed pointer globals without casts in .c files. */
static inline OpaquePtr jfgBytePtrToOpaque(BytePtr ptr) {
    return ptr;
}

static inline OpaquePtr jfgS16PtrToOpaque(s16 *ptr) {
    return ptr;
}

static inline OpaquePtr jfgU32ToOpaque(u32 addr_val) {
    return (OpaquePtr)(uintptr_t)addr_val;
}

static inline OpaquePtr jfgS32ToOpaque(s32 addr_val) {
    return (OpaquePtr)(uintptr_t)(u32)addr_val;
}

static inline u32 jfgOpaqueToU32(OpaquePtr ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline s32 squadsEncodeTableAddr(OpaquePtr ptr) {
    return (s32)(uintptr_t)ptr;
}

static inline OpaquePtr jfgRomdefNext(OpaquePtr cur, u8 entry_size) {
    u8 *byte_ptr = cur;
    return byte_ptr + entry_size;
}

static inline JfgAnimPathEntry *squadsGetAnimPath(s16 path_id) {
    return (JfgAnimPathEntry *)(uintptr_t)animpath[path_id];
}

static inline JfgRunlinkModuleDesc *runlinkGetModuleDescTable(void) {
    return (JfgRunlinkModuleDesc *)(uintptr_t)gEngineStateVar_337;
}

static inline u8 *runlinkGetModuleBase(const JfgRunlinkModuleDesc *desc) {
    return desc->loaded_addr;
}

static inline JfgMipsInsn *runlinkRelocSiteText(u32 byte_offset) {
    return (JfgMipsInsn *)((u8 *)(uintptr_t)(u32)gEngineStateVar_343 + byte_offset);
}

static inline JfgMipsInsn *runlinkRelocSiteData(u32 byte_offset) {
    return (JfgMipsInsn *)((u8 *)(uintptr_t)(u32)gEngineStateVar_344 + byte_offset);
}

static inline s32 runlinkMainDataSectionOffset(void) {
    return (s32)((uintptr_t)&tuneSeqPlayer - (uintptr_t)&amSetMuteMode);
}

static inline s32 runlinkMainBssSectionOffset(void) {
    return (s32)((uintptr_t)&gEngineStateVar_1 - (uintptr_t)&amSetMuteMode);
}

static inline OpaquePtr runlinkTrapJumpOpaque(void) {
    return (OpaquePtr)(uintptr_t)&TrapDanglingJump;
}

#endif /* SUBSYSTEMS_WAVE1_PILOT_B07_H */
