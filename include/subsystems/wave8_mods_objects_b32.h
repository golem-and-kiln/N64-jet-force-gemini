#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B32_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B32_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/* Track allocation and geometry setup constants. */
#define JFG_TRACK_MEM_SIZE              0x9F000
#define JFG_TRACK_EDGE_ENTRY_SIZE       0x30
#define JFG_TRACK_TEX_MEM_ALLOC_COLOUR  ((s32)0xFFFF00FFU)
#define JFG_TRACK_TEX_MEM_INIT_COLOUR   0x00FF00FF
#define JFG_TRACK_TEX_MEM_DONE_COLOUR   ((s32)0xFF00FFFFU)
#define JFG_TRACK_FADE_ALLOC_COLOUR     0x7F7F7FFF
#define JFG_TRACK_ROM_TABLE_FILE        0x24U
#define JFG_TRACK_ROM_DATA_FILE         0x25U
#define JFG_TRACK_TEX_RESIDENT_FLAG     0x8000U

#define JFG_TRACK_TRI_FLAG_EDGE_SHIFT   2U
#define JFG_TRACK_TRI_FLAG_LINK_A       0x01U
#define JFG_TRACK_TRI_FLAG_LINK_B       0x02U
#define JFG_TRACK_TRI_FLAG_NO_COLLIDE   0x80U

#define JFG_TRACK_GROUP_FLAG_SKIP_BEVEL 0x0880U
#define JFG_TRACK_GROUP_FLAG_SPECIAL    0x2000U

#define JFG_TRACK_BBOX_SENTINEL         0x7FBC
#define JFG_TRACK_SPECIAL_Y_SENTINEL    (-0x2710)
#define JFG_TRACK_EDGE_BEVEL_OFFSET     5.0f
#define JFG_TRACK_ADJ_FLIP_FLAG         0x8000U

#define JFG_AL_BANK_MAGIC               0x4231

/* Level descriptor slice used by trackinit_step_1. */
typedef struct JfgB32LevelHeader {
    u8 reserved_00[0xEA]; /* TODO: verify level header bytes 0x00..0xE9 */
    s16 max_poly_list;    /* 0xEA */
    s16 max_track_edges;  /* 0xEC */
    u8 reserved_EE[0x17]; /* TODO: verify level header bytes 0xEE..0x104 */
    u8 light_param_105;   /* 0x105 */
    u8 light_param_106;   /* 0x106 */
} JfgB32LevelHeader;

STATIC_ASSERT(offsetof(JfgB32LevelHeader, max_poly_list) == 0xEA, "JfgB32LevelHeader.max_poly_list offset mismatch");
STATIC_ASSERT(offsetof(JfgB32LevelHeader, max_track_edges) == 0xEC, "JfgB32LevelHeader.max_track_edges offset mismatch");
STATIC_ASSERT(offsetof(JfgB32LevelHeader, light_param_105) == 0x105, "JfgB32LevelHeader.light_param_105 offset mismatch");
STATIC_ASSERT(offsetof(JfgB32LevelHeader, light_param_106) == 0x106, "JfgB32LevelHeader.light_param_106 offset mismatch");

/* 10-byte compressed track vertex. */
typedef struct JfgB32TrackVertex {
    s16 x; /* 0x00 */
    s16 y; /* 0x02 */
    s16 z; /* 0x04 */
    u8 r;  /* 0x06 */
    u8 g;  /* 0x07 */
    u8 b;  /* 0x08 */
    u8 a;  /* 0x09 */
} JfgB32TrackVertex;

STATIC_ASSERT(sizeof(JfgB32TrackVertex) == 0x0A, "JfgB32TrackVertex must be 10 bytes");
STATIC_ASSERT(offsetof(JfgB32TrackVertex, r) == 0x06, "JfgB32TrackVertex.r offset mismatch");

/* 16-byte track triangle descriptor. */
typedef struct JfgB32TrackTri {
    u8 flags;             /* 0x00 */
    u8 vtx_idx[3];        /* 0x01..0x03 */
    u8 reserved_04[0x0C]; /* TODO: verify triangle material/plane fields 0x04..0x0F */
} JfgB32TrackTri;

STATIC_ASSERT(sizeof(JfgB32TrackTri) == 0x10, "JfgB32TrackTri must be 16 bytes");

/* 16-byte track collision plane (normal + D). */
typedef struct JfgB32TrackPlane {
    f32 nx; /* 0x00 */
    f32 ny; /* 0x04 */
    f32 nz; /* 0x08 */
    f32 d;  /* 0x0C */
} JfgB32TrackPlane;

STATIC_ASSERT(sizeof(JfgB32TrackPlane) == 0x10, "JfgB32TrackPlane must be 16 bytes");

/* 8-byte per-triangle plane and neighbor edge table entry. */
typedef struct JfgB32TrackTriEdges {
    u16 plane_idx;  /* 0x00 */
    u16 adj_tri[3]; /* 0x02..0x07 */
} JfgB32TrackTriEdges;

STATIC_ASSERT(sizeof(JfgB32TrackTriEdges) == 0x08, "JfgB32TrackTriEdges must be 8 bytes");

/* 12-byte 16-bit axis-aligned bounding box per track block. */
typedef struct JfgB32TrackBlockBBox {
    Vec3s min; /* 0x00..0x05 */
    Vec3s max; /* 0x06..0x0B */
} JfgB32TrackBlockBBox;

STATIC_ASSERT(sizeof(JfgB32TrackBlockBBox) == 0x0C, "JfgB32TrackBlockBBox must be 12 bytes");

/* 8-byte track texture slot (ROM texture ID before load, texture handle after). */
typedef struct JfgB32TrackTexEntry {
    u32 tex_handle;  /* 0x00 */
    u32 reserved_04; /* TODO: verify texture entry flags 0x04..0x07 */
} JfgB32TrackTexEntry;

STATIC_ASSERT(sizeof(JfgB32TrackTexEntry) == 0x08, "JfgB32TrackTexEntry must be 8 bytes");

/* 16-byte track geometry group header (groups[i + 1].start_tri gives end_tri). */
typedef struct JfgB32TrackGroup {
    u8 reserved_00[6]; /* TODO: verify group header bytes 0x00..0x05 */
    s16 base_vtx;      /* 0x06 */
    s16 start_tri;     /* 0x08 */
    u8 reserved_0A[2]; /* TODO: verify group bytes 0x0A..0x0B */
    u32 flags;         /* 0x0C */
} JfgB32TrackGroup;

STATIC_ASSERT(sizeof(JfgB32TrackGroup) == 0x10, "JfgB32TrackGroup must be 16 bytes");
STATIC_ASSERT(offsetof(JfgB32TrackGroup, base_vtx) == 0x06, "JfgB32TrackGroup.base_vtx offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackGroup, start_tri) == 0x08, "JfgB32TrackGroup.start_tri offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackGroup, flags) == 0x0C, "JfgB32TrackGroup.flags offset mismatch");

/* Per-block vertex fade backup header. */
typedef struct JfgB32TrackBlockFade {
    u8 *base_rgb;     /* 0x00 */
    u16 *clear_words; /* 0x04 */
} JfgB32TrackBlockFade;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgB32TrackBlockFade) == 0x08, "JfgB32TrackBlockFade must be 8 bytes");
#endif

/* 72-byte track block record (0x48 bytes per entry on N64). */
typedef struct JfgB32TrackBlock {
    JfgB32TrackVertex *vertices;     /* 0x00 */
    JfgB32TrackTri *tris;            /* 0x04 */
    u8 reserved_08[4];               /* TODO: verify block fields 0x08..0x0B */
    JfgB32TrackGroup *groups;        /* 0x0C */
    u32 *tri_grid_masks;             /* 0x10 */
    u8 *tri_y_masks;                 /* 0x14 */
    JfgB32TrackTriEdges *tri_edges;  /* 0x18 */
    JfgB32TrackPlane *planes;        /* 0x1C */
    u8 *tri_collision_flags;         /* 0x20 */
    s16 vtx_count;                   /* 0x24 */
    s16 tri_count;                   /* 0x26 */
    s16 group_count;                 /* 0x28 */
    u8 reserved_2A[8];               /* TODO: verify block fields 0x2A..0x31 */
    s8 fade_dirty;                   /* 0x32 */
    u8 reserved_33;                  /* TODO: verify block byte 0x33 */
    JfgB32TrackBlockFade *fade_data; /* 0x34 */
    u8 reserved_38[4];               /* TODO: verify block fields 0x38..0x3B */
    s16 portal_count_3C;             /* 0x3C */
    s16 special_group_count;         /* 0x3E */
    s16 *special_groups;             /* 0x40 */
    s16 special_max_y;               /* 0x44 */
    u8 reserved_46[2];               /* TODO: verify block bytes 0x46..0x47 */
} JfgB32TrackBlock;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(JfgB32TrackBlock) == 0x48, "JfgB32TrackBlock must be 72 bytes");
STATIC_ASSERT(offsetof(JfgB32TrackBlock, tris) == 0x04, "JfgB32TrackBlock.tris offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackBlock, groups) == 0x0C, "JfgB32TrackBlock.groups offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackBlock, tri_grid_masks) == 0x10, "JfgB32TrackBlock.tri_grid_masks offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackBlock, tri_y_masks) == 0x14, "JfgB32TrackBlock.tri_y_masks offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackBlock, tri_edges) == 0x18, "JfgB32TrackBlock.tri_edges offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackBlock, planes) == 0x1C, "JfgB32TrackBlock.planes offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackBlock, tri_collision_flags) == 0x20, "JfgB32TrackBlock.tri_collision_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackBlock, vtx_count) == 0x24, "JfgB32TrackBlock.vtx_count offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackBlock, tri_count) == 0x26, "JfgB32TrackBlock.tri_count offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackBlock, group_count) == 0x28, "JfgB32TrackBlock.group_count offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackBlock, fade_dirty) == 0x32, "JfgB32TrackBlock.fade_dirty offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackBlock, fade_data) == 0x34, "JfgB32TrackBlock.fade_data offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackBlock, portal_count_3C) == 0x3C, "JfgB32TrackBlock.portal_count_3C offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackBlock, special_group_count) == 0x3E, "JfgB32TrackBlock.special_group_count offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackBlock, special_groups) == 0x40, "JfgB32TrackBlock.special_groups offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackBlock, special_max_y) == 0x44, "JfgB32TrackBlock.special_max_y offset mismatch");
#endif

/* Decompressed track header at `track`. */
typedef struct JfgB32TrackHeader {
    JfgB32TrackTexEntry *textures;     /* 0x00 */
    JfgB32TrackBlock *blocks;          /* 0x04 */
    JfgB32TrackBlockBBox *block_bboxes; /* 0x08 */
    OpaquePtr section_0C;              /* 0x0C TODO: verify section purpose */
    OpaquePtr section_10;              /* 0x10 TODO: verify section purpose */
    OpaquePtr section_14;              /* 0x14 TODO: verify section purpose */
    s16 texture_count;                 /* 0x18 */
    s16 block_count;                   /* 0x1A */
    u8 reserved_1C[0x10];              /* TODO: verify track header fields 0x1C..0x2B */
    s32 dynamic_buf_offset;            /* 0x2C */
} JfgB32TrackHeader;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB32TrackHeader, blocks) == 0x04, "JfgB32TrackHeader.blocks offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackHeader, block_bboxes) == 0x08, "JfgB32TrackHeader.block_bboxes offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackHeader, texture_count) == 0x18, "JfgB32TrackHeader.texture_count offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackHeader, block_count) == 0x1A, "JfgB32TrackHeader.block_count offset mismatch");
STATIC_ASSERT(offsetof(JfgB32TrackHeader, dynamic_buf_offset) == 0x2C, "JfgB32TrackHeader.dynamic_buf_offset offset mismatch");
#endif

/* 8-byte sequence table entry inside JfgB32SeqFile. */
typedef struct JfgB32SeqEntry {
    s32 offset; /* 0x00 */
    s32 len;    /* 0x04 */
} JfgB32SeqEntry;

STATIC_ASSERT(sizeof(JfgB32SeqEntry) == 0x08, "JfgB32SeqEntry must be 8 bytes");

/* N64 ALSeqFile header relocated by aminit_step_1. */
typedef struct JfgB32SeqFile {
    s16 revision;              /* 0x00 */
    s16 seq_count;             /* 0x02 */
    JfgB32SeqEntry entries[1]; /* 0x04 */
} JfgB32SeqFile;

STATIC_ASSERT(offsetof(JfgB32SeqFile, seq_count) == 0x02, "JfgB32SeqFile.seq_count offset mismatch");
STATIC_ASSERT(offsetof(JfgB32SeqFile, entries) == 0x04, "JfgB32SeqFile.entries offset mismatch");

/* N64 ALBank relocated by aminit_step_3. */
typedef struct JfgB32SoundBank {
    s16 inst_count;           /* 0x00 */
    u8 relocated_flag;        /* 0x02 */
    u8 reserved_03;           /* 0x03 */
    s32 sample_rate;          /* 0x04 */
    OpaquePtr percussion;     /* 0x08 */
    OpaquePtr inst_array[1];  /* 0x0C */
} JfgB32SoundBank;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB32SoundBank, relocated_flag) == 0x02, "JfgB32SoundBank.relocated_flag offset mismatch");
STATIC_ASSERT(offsetof(JfgB32SoundBank, percussion) == 0x08, "JfgB32SoundBank.percussion offset mismatch");
STATIC_ASSERT(offsetof(JfgB32SoundBank, inst_array) == 0x0C, "JfgB32SoundBank.inst_array offset mismatch");
#endif

/* N64 ALBankFile ('B1' magic = 0x4231) relocated by aminit_step_2. */
typedef struct JfgB32BankFile {
    s16 magic;                  /* 0x00 */
    s16 bank_count;             /* 0x02 */
    JfgB32SoundBank *banks[1];  /* 0x04 */
} JfgB32BankFile;

STATIC_ASSERT(offsetof(JfgB32BankFile, bank_count) == 0x02, "JfgB32BankFile.bank_count offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgB32BankFile, banks) == 0x04, "JfgB32BankFile.banks offset mismatch");
#endif

/* Zero-cast ABI adapters for globals, relocations, and game_api.h calls. */

static inline const JfgB32LevelHeader *jfgB32GetLevel(void) {
    return (const JfgB32LevelHeader *)(uintptr_t)level;
}

static inline JfgB32TrackHeader *jfgB32GetTrack(void) {
    OpaquePtr raw = track;
    return raw;
}

static inline void jfgB32SetTrack(OpaquePtr ptr) {
    track = ptr;
}

static inline OpaquePtr jfgB32GetTrackMem(void) {
    return TrackMem;
}

static inline void jfgB32SetTrackMem(OpaquePtr ptr) {
    TrackMem = ptr;
}

static inline void jfgB32SetPLgrps(OpaquePtr ptr) {
    PLgrps = (u32)(uintptr_t)ptr;
}

static inline void jfgB32RecordTrackTable(OpaquePtr track_table) {
    gMod024_trackinit_bss_1 = (s32)(intptr_t)track_table;
}

static inline void jfgB32LoadTrackSection(BytePtr comp_buf, u32 rom_offset) {
    /* TODO: game_api.h omits 4th arg (rom_size) on piRomLoadSection. */
    piRomLoadSection(JFG_TRACK_ROM_DATA_FILE, (s32)(intptr_t)comp_buf, (u32 *)(uintptr_t)rom_offset);
}

static inline void jfgB32DecompressTrack(BytePtr comp_buf, JfgB32TrackHeader *track_hdr) {
    rzipUncompress((s32)(intptr_t)comp_buf, (s32)(intptr_t)track_hdr);
}

static inline void jfgB32ReallocTrackMem(s32 used_size) {
    mmAllocAtAddr(used_size, (u32)(uintptr_t)TrackMem, JFG_TRACK_TEX_MEM_ALLOC_COLOUR);
}

static inline u32 jfgB32LoadTrackTexture(u32 tex_id) {
    return (u32)(uintptr_t)texLoadTexture((s32)tex_id);
}

static inline void jfgB32RelocInstrument(OpaquePtr inst_ptr, OpaquePtr bank_file_raw, s32 wave_base) {
    aminit_step_4(inst_ptr, (s32)(intptr_t)bank_file_raw, wave_base);
}

static inline OpaquePtr jfgB32RelocPtr(OpaquePtr offset_val, OpaquePtr base) {
    return (OpaquePtr)((BytePtr)base + (uintptr_t)offset_val);
}

static inline BytePtr jfgB32TrackBytes(JfgB32TrackHeader *hdr) {
    OpaquePtr raw = hdr;
    return raw;
}

static inline OpaquePtr jfgB32Align4Ptr(BytePtr ptr) {
    return (OpaquePtr)(intptr_t)mmAlign4((s32)(intptr_t)ptr);
}

static inline OpaquePtr jfgB32Align16Ptr(BytePtr ptr) {
    return (OpaquePtr)(intptr_t)mmAlign16((s32)(intptr_t)ptr);
}

static inline BytePtr jfgB32AlignCompBuf(BytePtr track_base, s32 rom_size) {
    s32 raw_addr = (s32)(intptr_t)(track_base + JFG_TRACK_MEM_SIZE - rom_size);
    s32 aligned_addr = raw_addr - (raw_addr % 16);
    return (BytePtr)(intptr_t)aligned_addr;
}

static inline OpaquePtr jfgB32FadeTailBytes(JfgB32TrackBlockFade *fade, s32 offset) {
    OpaquePtr raw = fade;
    BytePtr base = raw;
    return base + offset;
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B32_H */
