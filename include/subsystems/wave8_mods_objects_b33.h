#ifndef SUBSYSTEMS_WAVE8_MODS_OBJECTS_B33_H
#define SUBSYSTEMS_WAVE8_MODS_OBJECTS_B33_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "types/math.h"
#include "game_api.h"

/*
 * Typed structures, constants, and zero-cast ABI adapters for
 * src/game/modules/objects/mod_objects_8.c and
 * src/game/modules/objects/mod_objects_8_ext.c
 * (batch wave8_mods_objects_b33).
 */

/* Audio manager & sequence/sound player initialization constants. */
#define JFG_AM_HEAP_SIZE                0x2F990
#define JFG_AM_ALLOC_TAG                0xFFFFFF
#define JFG_AM_ROM_TABLE_FILE           0x33U
#define JFG_AM_ROM_DATA_FILE            0x34U
#define JFG_AM_SFX_INDEX_STRIDE         10U
#define JFG_AM_SEQ_INDEX_STRIDE         3U
#define JFG_AM_SYN_MAX_VVOICES          0x2C
#define JFG_AM_SYN_MAX_PVOICES          0x28
#define JFG_AM_SYN_MAX_UPDATES          0x80
#define JFG_AM_SYN_MAX_FX_BUSSES        1
#define JFG_AM_SYN_FX_TYPE_CUSTOM       6
#define JFG_AM_THREAD_PRI               0x0C
#define JFG_AM_TUNE_VOICES              0x20
#define JFG_AM_TUNE_EVENTS              0x96
#define JFG_AM_AMBIENT_VOICES           0x10
#define JFG_AM_AMBIENT_EVENTS           0x32
#define JFG_AM_SNDP_MAX_SOUNDS          0x20
#define JFG_AM_SNDP_MAX_EVENTS          0xC8
#define JFG_AM_SNDP_MAX_CHANNELS        0x10
#define JFG_AM_SNDP_PRIORITY            5
#define JFG_AM_SEQP_CHANNELS            0x10U
#define JFG_AM_SEQP_ALLOC_SIZE          0x90
#define JFG_AM_SURROUND_OUT_TYPE        4
#define JFG_AM_SURROUND_REVERB_BUS      0
#define JFG_AM_SURROUND_REVERB_PRESET   3
#define JFG_AM_EVT_SEQP_BANK            0x0E
#define JFG_AM_WAVE_TYPE_ADPCM          0U
#define JFG_AM_WAVE_TYPE_RAW16          1U

/* Particle library initialization constants. */
#define JFG_PART_ALLOC_TAG              ((s32)0x80808080U)
#define JFG_PART_POINTPOLYS_BYTES       0x880
#define JFG_PART_POINTPOLYS_ODD_OFFSET  0x440
#define JFG_PART_POINTVTX_BYTES         0x118
#define JFG_PART_POLY_MIN_SIDES         2
#define JFG_PART_POLY_MAX_SIDES         9
#define JFG_PART_POLY_CMD_FLAGS         0x40U
#define JFG_PART_POLY_UV_MAX            0x200
#define JFG_PART_LIST_SLOT_COUNT        5
#define JFG_PART_ROM_PARTTAB            0x35U
#define JFG_PART_ROM_PARTTYPES          0x36U
#define JFG_PART_ROM_TRIGTAB            0x37U
#define JFG_PART_ROM_TRIGS              0x38U
#define JFG_PART_FLAG_COLOR_CYCLE       0x400
#define JFG_PART_CC_MAX_FRAMES          0xFF

/* Model hit-geometry preprocessing constants. */
#define JFG_MODHIT_BATCH_SKIP_FLAGS     0x880
#define JFG_MODHIT_TRI_FLAG_MATCH_A     0x01U
#define JFG_MODHIT_TRI_FLAG_MATCH_B     0x02U
#define JFG_MODHIT_TRI_FLAG_DISABLED    0x80U
#define JFG_MODHIT_EDGE_LINK_SHARED     0x8000U
#define JFG_MODHIT_EDGE_FLAG_BASE_BIT   3
#define JFG_MODHIT_VERTICES_EXACT       1
#define JFG_MODHIT_VERTICES_COINCIDENT  2

/* Audio bank instrument entry relocated by aminit_step_4. */
typedef struct JfgAmInstrument {
    u8 volume;              /* 0x00 */
    u8 pan;                 /* 0x01 */
    u8 priority;            /* 0x02 */
    u8 relocated;           /* 0x03 */
    u8 trem_type;           /* 0x04 */
    u8 trem_rate;           /* 0x05 */
    u8 trem_depth;          /* 0x06 */
    u8 trem_delay;          /* 0x07 */
    u8 vib_type;            /* 0x08 */
    u8 vib_rate;            /* 0x09 */
    u8 vib_depth;           /* 0x0A */
    u8 vib_delay;           /* 0x0B */
    s16 bend_range;         /* 0x0C */
    s16 sound_count;        /* 0x0E */
    OpaquePtr sounds[1];    /* 0x10 */
} JfgAmInstrument;

STATIC_ASSERT(offsetof(JfgAmInstrument, relocated) == 0x03, "JfgAmInstrument.relocated offset mismatch");
STATIC_ASSERT(offsetof(JfgAmInstrument, sound_count) == 0x0E, "JfgAmInstrument.sound_count offset mismatch");
STATIC_ASSERT(offsetof(JfgAmInstrument, sounds) == 0x10, "JfgAmInstrument.sounds offset mismatch");

/* Audio bank sound entry relocated by aminit_step_5. */
typedef struct JfgAmSound {
    s32 envelope_offset;    /* 0x00 */
    s32 keymap_offset;      /* 0x04 */
    OpaquePtr wavetable;    /* 0x08 */
    u8 sample_pan;          /* 0x0C */
    u8 sample_volume;       /* 0x0D */
    u8 relocated;           /* 0x0E */
    u8 flags_0F;            /* 0x0F */
} JfgAmSound;

STATIC_ASSERT(offsetof(JfgAmSound, wavetable) == 0x08, "JfgAmSound.wavetable offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAmSound, relocated) == 0x0E, "JfgAmSound.relocated offset mismatch");
STATIC_ASSERT(sizeof(JfgAmSound) == 0x10, "JfgAmSound must be 16 bytes");
#endif

/* Audio bank wavetable entry relocated by aminit_step_6. */
typedef struct JfgAmWaveTable {
    s32 base_offset;        /* 0x00 */
    s32 len;                /* 0x04 */
    u8 type;                /* 0x08 */
    u8 relocated;           /* 0x09 */
    u16 reserved_0A;        /* 0x0A */
    s32 loop_offset;        /* 0x0C */
    s32 book_offset;        /* 0x10 */
} JfgAmWaveTable;

STATIC_ASSERT(offsetof(JfgAmWaveTable, type) == 0x08, "JfgAmWaveTable.type offset mismatch");
STATIC_ASSERT(offsetof(JfgAmWaveTable, relocated) == 0x09, "JfgAmWaveTable.relocated offset mismatch");
STATIC_ASSERT(offsetof(JfgAmWaveTable, loop_offset) == 0x0C, "JfgAmWaveTable.loop_offset offset mismatch");
STATIC_ASSERT(offsetof(JfgAmWaveTable, book_offset) == 0x10, "JfgAmWaveTable.book_offset offset mismatch");

/* Event posted to seqp->evtq by aminit_step_7. */
typedef struct JfgAmBankEvent {
    s16 type;               /* 0x00 */
    u16 reserved_02;        /* 0x02 */
    s32 bank_word;          /* 0x04 */
    s32 reserved_08[2];     /* 0x08..0x0F */
} JfgAmBankEvent;

STATIC_ASSERT(offsetof(JfgAmBankEvent, bank_word) == 0x04, "JfgAmBankEvent.bank_word offset mismatch");
STATIC_ASSERT(sizeof(JfgAmBankEvent) == 0x10, "JfgAmBankEvent must be 16 bytes");

/* Compact sequence player slice exposing the embedded event queue at +0x48. */
typedef struct JfgAmSeqPlayer {
    u8 reserved_00[0x48];   /* 0x00..0x47 */
    u8 evtq[0x14];          /* 0x48..0x5B */
} JfgAmSeqPlayer;

STATIC_ASSERT(offsetof(JfgAmSeqPlayer, evtq) == 0x48, "JfgAmSeqPlayer.evtq offset mismatch");

/* Audio ROM table loaded from ROM file 0x33 in amInit. */
typedef struct JfgAmRomTable {
    u32 seq_bank_size;      /* 0x00 */
    u32 sfx_bank_start;     /* 0x04 */
    u32 sfx_bank_end;       /* 0x08 */
    u32 seq_file_offset;    /* 0x0C */
    u32 seq_index_start;    /* 0x10 */
    u32 sfx_index_start;    /* 0x14 */
    u32 sfx_index_end;      /* 0x18 */
} JfgAmRomTable;

STATIC_ASSERT(sizeof(JfgAmRomTable) == 0x1C, "JfgAmRomTable must be 28 bytes");

/* Sequence directory entry inside ALSeqFile. */
typedef struct JfgAmSeqEntry {
    s32 offset;             /* 0x00 */
    s32 len;                /* 0x04 */
} JfgAmSeqEntry;

STATIC_ASSERT(sizeof(JfgAmSeqEntry) == 0x08, "JfgAmSeqEntry must be 8 bytes");

typedef struct JfgAmSeqFile {
    s16 revision;               /* 0x00 */
    s16 seq_count;              /* 0x02 */
    JfgAmSeqEntry seq_array[1]; /* 0x04 */
} JfgAmSeqFile;

STATIC_ASSERT(offsetof(JfgAmSeqFile, seq_count) == 0x02, "JfgAmSeqFile.seq_count offset mismatch");
STATIC_ASSERT(offsetof(JfgAmSeqFile, seq_array) == 0x04, "JfgAmSeqFile.seq_array offset mismatch");

/* ALSynConfig passed to amCreateAudioMgr. */
typedef struct JfgAmSynConfig {
    s32 max_vvoices;        /* 0x00 */
    s32 max_pvoices;        /* 0x04 */
    s32 max_updates;        /* 0x08 */
    s32 max_fx_busses;      /* 0x0C */
    OpaquePtr dma_proc;     /* 0x10 */
    s32 *heap;              /* 0x14 */
    s32 output_rate;        /* 0x18 */
    u8 fx_type;             /* 0x1C */
    u8 reserved_1D[3];      /* 0x1D..0x1F */
} JfgAmSynConfig;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAmSynConfig, heap) == 0x14, "JfgAmSynConfig.heap offset mismatch");
STATIC_ASSERT(offsetof(JfgAmSynConfig, fx_type) == 0x1C, "JfgAmSynConfig.fx_type offset mismatch");
STATIC_ASSERT(sizeof(JfgAmSynConfig) == 0x20, "JfgAmSynConfig must be 32 bytes");
#endif

/* Sound player config passed to gsSndpNew. */
typedef struct JfgAmSndpConfig {
    s32 max_sounds;         /* 0x00 */
    s32 max_events;         /* 0x04 */
    s32 max_channels;       /* 0x08 */
    s32 *heap;              /* 0x0C */
    s16 priority;           /* 0x10 */
    s16 reserved_12;        /* 0x12 */
} JfgAmSndpConfig;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAmSndpConfig, heap) == 0x0C, "JfgAmSndpConfig.heap offset mismatch");
STATIC_ASSERT(offsetof(JfgAmSndpConfig, priority) == 0x10, "JfgAmSndpConfig.priority offset mismatch");
#endif

/* ALSeqpConfig passed to n_alCSPNew. */
typedef struct JfgAmSeqpConfig {
    s32 max_voices;         /* 0x00 */
    s32 max_events;         /* 0x04 */
    u8 max_channels;        /* 0x08 */
    u8 reserved_09[3];      /* 0x09..0x0B */
    s32 *heap;              /* 0x0C */
    OpaquePtr init_osc;     /* 0x10 */
    OpaquePtr update_osc;   /* 0x14 */
    OpaquePtr stop_osc;     /* 0x18 */
    u8 voice_limit;         /* 0x1C */
    u8 reserved_1D[3];      /* 0x1D..0x1F */
} JfgAmSeqpConfig;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAmSeqpConfig, heap) == 0x0C, "JfgAmSeqpConfig.heap offset mismatch");
STATIC_ASSERT(offsetof(JfgAmSeqpConfig, init_osc) == 0x10, "JfgAmSeqpConfig.init_osc offset mismatch");
STATIC_ASSERT(offsetof(JfgAmSeqpConfig, voice_limit) == 0x1C, "JfgAmSeqpConfig.voice_limit offset mismatch");
#endif

/* 16-byte particle point-stream polygon command entry. */
typedef struct JfgAmPointPolyTri {
    u8 cmd_flags;           /* 0x00 */
    u8 v0;                  /* 0x01 */
    u8 v1;                  /* 0x02 */
    u8 v2;                  /* 0x03 */
    s16 u0;                 /* 0x04 */
    s16 v0_uv;              /* 0x06 */
    s16 u1;                 /* 0x08 */
    s16 v1_uv;              /* 0x0A */
    s16 u2;                 /* 0x0C */
    s16 v2_uv;              /* 0x0E */
} JfgAmPointPolyTri;

STATIC_ASSERT(sizeof(JfgAmPointPolyTri) == 0x10, "JfgAmPointPolyTri must be 16 bytes");

/* Double-buffered polygon strip address pair stored in pointpolys[0..6]. */
typedef struct JfgAmPointPolyPair {
    u32 even_tris;          /* 0x00 */
    u32 odd_tris;           /* 0x04 */
} JfgAmPointPolyPair;

STATIC_ASSERT(sizeof(JfgAmPointPolyPair) == 0x08, "JfgAmPointPolyPair must be 8 bytes");

/* Colour-cycle header and runtime state used by partBuildCCTables. */
typedef struct JfgAmColourCycleTable {
    s32 count;              /* 0x00 */
    s32 total_duration;     /* 0x04 */
} JfgAmColourCycleTable;

STATIC_ASSERT(offsetof(JfgAmColourCycleTable, total_duration) == 0x04, "JfgAmColourCycleTable.total_duration offset mismatch");

typedef struct JfgAmColourCycle {
    s32 step_idx;                   /* 0x00 */
    s32 timer;                      /* 0x04 */
    u8 rgba[4];                     /* 0x08..0x0B */
    JfgAmColourCycleTable *table;   /* 0x0C */
} JfgAmColourCycle;

STATIC_ASSERT(offsetof(JfgAmColourCycle, rgba) == 0x08, "JfgAmColourCycle.rgba offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAmColourCycle, table) == 0x0C, "JfgAmColourCycle.table offset mismatch");
STATIC_ASSERT(sizeof(JfgAmColourCycle) == 0x10, "JfgAmColourCycle must be 16 bytes");
#endif

/* Particle type template entry stored in PartTab[i]. */
typedef struct JfgAmPartType {
    s32 flags;                  /* 0x00 */
    u8 reserved_04[0x1B];       /* 0x04..0x1E */
    u8 color_count;             /* 0x1F */
    ColorRGBA8 *color_table;    /* 0x20 */
    u16 cc_id;                  /* 0x24 */
    u16 reserved_26;            /* 0x26 */
} JfgAmPartType;

STATIC_ASSERT(offsetof(JfgAmPartType, color_count) == 0x1F, "JfgAmPartType.color_count offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgAmPartType, color_table) == 0x20, "JfgAmPartType.color_table offset mismatch");
STATIC_ASSERT(offsetof(JfgAmPartType, cc_id) == 0x24, "JfgAmPartType.cc_id offset mismatch");
#endif

/* Particle trigger definition entry stored in PartTrigTab[i]. */
typedef struct JfgAmPartTrigDef {
    u8 reserved_00[0x9C];       /* 0x00..0x9B */
    s32 table_id;               /* 0x9C */
} JfgAmPartTrigDef;

STATIC_ASSERT(offsetof(JfgAmPartTrigDef, table_id) == 0x9C, "JfgAmPartTrigDef.table_id offset mismatch");

/* Model hit-geometry vertex (10 bytes). */
typedef struct JfgModHitVertex {
    s16 x;                      /* 0x00 */
    s16 y;                      /* 0x02 */
    s16 z;                      /* 0x04 */
    u8 rgba[4];                 /* 0x06..0x09 */
} JfgModHitVertex;

STATIC_ASSERT(sizeof(JfgModHitVertex) == 0x0A, "JfgModHitVertex must be 10 bytes");

/* Model hit-geometry triangle record (16 bytes). */
typedef struct JfgModHitTri {
    u8 flags;                   /* 0x00 */
    u8 v_idx[3];                /* 0x01..0x03 */
    u8 reserved_04[0x0C];       /* 0x04..0x0F */
} JfgModHitTri;

STATIC_ASSERT(sizeof(JfgModHitTri) == 0x10, "JfgModHitTri must be 16 bytes");

/* Model hit-geometry mesh batch descriptor (16 bytes). */
typedef struct JfgModHitBatch {
    u8 reserved_00[0x06];       /* 0x00..0x05 */
    s16 vtx_base;               /* 0x06 */
    s16 tri_start;              /* 0x08 */
    u8 reserved_0A[0x02];       /* 0x0A..0x0B */
    s32 flags;                  /* 0x0C */
} JfgModHitBatch;

STATIC_ASSERT(offsetof(JfgModHitBatch, vtx_base) == 0x06, "JfgModHitBatch.vtx_base offset mismatch");
STATIC_ASSERT(offsetof(JfgModHitBatch, tri_start) == 0x08, "JfgModHitBatch.tri_start offset mismatch");
STATIC_ASSERT(offsetof(JfgModHitBatch, flags) == 0x0C, "JfgModHitBatch.flags offset mismatch");
STATIC_ASSERT(sizeof(JfgModHitBatch) == 0x10, "JfgModHitBatch must be 16 bytes");

/* Model definition header slice used by modphitinit_step_3 / step_4. */
typedef struct JfgModHitModelDef {
    u8 reserved_00[0x16];           /* 0x00..0x15 */
    s16 batch_count;                /* 0x16 */
    u8 reserved_18[0x04];           /* 0x18..0x1B */
    JfgModHitVertex *base_vertices; /* 0x1C */
    JfgModHitTri *tris;             /* 0x20 */
    JfgModHitBatch *batches;        /* 0x24 */
} JfgModHitModelDef;

STATIC_ASSERT(offsetof(JfgModHitModelDef, batch_count) == 0x16, "JfgModHitModelDef.batch_count offset mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgModHitModelDef, base_vertices) == 0x1C, "JfgModHitModelDef.base_vertices offset mismatch");
STATIC_ASSERT(offsetof(JfgModHitModelDef, tris) == 0x20, "JfgModHitModelDef.tris offset mismatch");
STATIC_ASSERT(offsetof(JfgModHitModelDef, batches) == 0x24, "JfgModHitModelDef.batches offset mismatch");
#endif

/* Model instance slice passed as BytePtr * in modphitinit_step_3 / step_4. */
typedef struct JfgModHitModelInst {
    BytePtr header_00;          /* 0x00 */
    s32 vertices_word;          /* 0x04 */
} JfgModHitModelInst;

/* 14-byte hit polygon adjacency entry in hit_data->polys[]. */
typedef struct JfgModHitPoly {
    s16 tri_id;                 /* 0x00 */
    u16 edge_links[3];          /* 0x02..0x07 */
    u16 adj_tris[3];            /* 0x08..0x0D */
} JfgModHitPoly;

STATIC_ASSERT(offsetof(JfgModHitPoly, edge_links) == 0x02, "JfgModHitPoly.edge_links offset mismatch");
STATIC_ASSERT(offsetof(JfgModHitPoly, adj_tris) == 0x08, "JfgModHitPoly.adj_tris offset mismatch");
STATIC_ASSERT(sizeof(JfgModHitPoly) == 0x0E, "JfgModHitPoly must be 14 bytes");

/* Model hit-data header populated by modphitinit_step_1..step_3. */
typedef struct JfgModHitData {
    JfgModHitPoly *polys;       /* 0x00 */
    OpaquePtr tri_normals;      /* 0x04 */
    u8 *tri_edge_flags;         /* 0x08 */
    OpaquePtr edges;            /* 0x0C */
    s16 primary_edge_count;     /* 0x10 */
    s16 extra_edge_count;       /* 0x12 */
} JfgModHitData;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(JfgModHitData, tri_edge_flags) == 0x08, "JfgModHitData.tri_edge_flags offset mismatch");
STATIC_ASSERT(offsetof(JfgModHitData, primary_edge_count) == 0x10, "JfgModHitData.primary_edge_count offset mismatch");
STATIC_ASSERT(offsetof(JfgModHitData, extra_edge_count) == 0x12, "JfgModHitData.extra_edge_count offset mismatch");
STATIC_ASSERT(sizeof(JfgModHitData) == 0x14, "JfgModHitData must be 20 bytes");
#endif

/* Zero-cast ABI adapters for mod_objects_8.c. */
static inline OpaquePtr jfgAmRelocatePtr(OpaquePtr offset_ptr, s32 base_word) {
    BytePtr base = (BytePtr)(intptr_t)base_word;
    return base + (uintptr_t)offset_ptr;
}

static inline JfgAmSeqPlayer *jfgAmSeqPlayerFromS32Ptr(s32 *seqp_raw) {
    OpaquePtr raw = seqp_raw;
    return raw;
}

static inline void jfgAmPostEvent(OpaquePtr evtq_raw, JfgAmBankEvent *evt, s32 delta) {
    /* TODO: game_api.h types n_alEvtqPostEvent arg 0 as s32 and arg 1 as s16 *. */
    OpaquePtr evt_opaque = evt;
    n_alEvtqPostEvent((s32)(intptr_t)evtq_raw, evt_opaque, delta);
}

static inline JfgAmRomTable *jfgAmLoadRomTable(u32 file_id) {
    OpaquePtr raw = piRomLoad(file_id);
    return raw;
}

static inline void jfgAmRomLoadSection(u32 file_id, OpaquePtr dst_buf, u32 rom_offset, u32 size) {
    /* TODO: binary passes (file_id, dst_buf, rom_offset, size); game_api.h types piRomLoadSection(u32, s32, u32 *). */
    (void)size;
    piRomLoadSection(file_id, (s32)(intptr_t)dst_buf, (u32 *)(uintptr_t)rom_offset);
}

static inline void jfgAmFree(OpaquePtr ptr) {
    /* TODO: binary passes ptr in $a0; game_api.h types mmFree(void). */
    (void)ptr;
    mmFree();
}

static inline JfgAmSeqFile *jfgAmSeqFileFromS32Ptr(s32 *seq_file_raw) {
    OpaquePtr raw = seq_file_raw;
    return raw;
}

static inline u32 *jfgAmU32FromS32Ptr(s32 *raw_ptr) {
    OpaquePtr raw = raw_ptr;
    return raw;
}

static inline u32 jfgAmS32PtrToWord(const s32 *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline s32 *jfgAmWordToS32Ptr(u32 addr_word) {
    return (s32 *)(uintptr_t)addr_word;
}

static inline s32 *jfgAmSeqpCfgToS32Ptr(JfgAmSeqpConfig *cfg) {
    OpaquePtr raw = cfg;
    return raw;
}

static inline OpaquePtr jfgAmGetInitOscFn(void) {
    return (OpaquePtr)(uintptr_t)&amInitOsc;
}

static inline OpaquePtr jfgAmGetUpdateOscFn(void) {
    return (OpaquePtr)(uintptr_t)&amUpdateOsc;
}

static inline OpaquePtr jfgAmGetStopOscFn(void) {
    return (OpaquePtr)(uintptr_t)&amStopOsc;
}

static inline JfgAmPointPolyPair *jfgGetPointPolyPairs(void) {
    OpaquePtr raw = &pointpolys;
    return raw;
}

static inline JfgAmPointPolyTri *jfgPointPolyByteOffset(JfgAmPointPolyTri *base, s32 byte_offset) {
    BytePtr bytes = (BytePtr)base;
    return (JfgAmPointPolyTri *)(bytes + byte_offset);
}

static inline u32 jfgPtrToWord(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline Vec2f **jfgGetPointVtxInitTable(void) {
    OpaquePtr raw = &pointvtxinit;
    return raw;
}

static inline void jfgSetPointPolyQuad(
    JfgAmPointPolyTri *pair,
    u8 a0, u8 a1, u8 a2,
    u8 b0, u8 b1, u8 b2
) {
    pair[0].cmd_flags = JFG_PART_POLY_CMD_FLAGS;
    pair[0].v0 = a0;
    pair[0].v1 = a1;
    pair[0].v2 = a2;
    pair[0].u0 = 0;
    pair[0].v0_uv = 0;
    pair[0].u1 = JFG_PART_POLY_UV_MAX;
    pair[0].v1_uv = 0;
    pair[0].u2 = JFG_PART_POLY_UV_MAX;
    pair[0].v2_uv = JFG_PART_POLY_UV_MAX;

    pair[1].cmd_flags = JFG_PART_POLY_CMD_FLAGS;
    pair[1].v0 = b0;
    pair[1].v1 = b1;
    pair[1].v2 = b2;
    pair[1].u0 = 0;
    pair[1].v0_uv = 0;
    pair[1].u1 = JFG_PART_POLY_UV_MAX;
    pair[1].v1_uv = JFG_PART_POLY_UV_MAX;
    pair[1].u2 = 0;
    pair[1].v2_uv = JFG_PART_POLY_UV_MAX;
}

static inline OpaquePtr *jfgGetPartListArray(void) {
    OpaquePtr raw = &partlists;
    return raw;
}

static inline s16 *jfgLoadPartTab(u32 file_id) {
    OpaquePtr raw = piRomLoad(file_id);
    return raw;
}

static inline s16 *jfgLoadPartTypes(u32 file_id) {
    OpaquePtr raw = piRomLoad(file_id);
    return raw;
}

static inline s32 *jfgS16PtrToS32Ptr(s16 *ptr) {
    OpaquePtr raw = ptr;
    return raw;
}

static inline s32 jfgPtrToS32Word(const void *ptr) {
    return (s32)(intptr_t)ptr;
}

static inline JfgAmPartType **jfgGetPartTypeTable(void) {
    OpaquePtr raw = PartTab;
    return raw;
}

static inline JfgAmPartTrigDef *jfgPartTrigDefFromWord(s32 word) {
    return (JfgAmPartTrigDef *)(intptr_t)word;
}

/* Zero-cast ABI adapters for mod_objects_8_ext.c. */
static inline JfgModHitModelInst *jfgModHitModelInstFromArg(BytePtr *model_inst_raw) {
    OpaquePtr raw = model_inst_raw;
    return raw;
}

static inline JfgModHitData *jfgModHitDataFromArg(s16 *hit_data_raw) {
    OpaquePtr raw = hit_data_raw;
    return raw;
}

static inline const JfgModHitVertex *jfgModHitVertsFromWord(s32 verts_word) {
    return (const JfgModHitVertex *)(uintptr_t)(u32)verts_word;
}

static inline s32 jfgModHitMatchEdge(s32 verts_word, s32 a0, s32 a1, s32 b0, s32 b1) {
    return modphitinit_step_5(verts_word, a0, a1, b0, b1);
}

#endif /* SUBSYSTEMS_WAVE8_MODS_OBJECTS_B33_H */
