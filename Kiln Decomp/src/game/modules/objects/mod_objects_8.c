/* Audio manager initialization, sound/sequence bank relocation, and particle library setup. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b33.h"

void aminit_step_4(OpaquePtr inst_raw, s32 bank_base_word, s32 sample_base_word) {
    JfgAmInstrument *inst = inst_raw;
    s32 sound_idx;

    (void)sample_base_word;
    if (inst->relocated != 0U) {
        return;
    }

    inst->relocated = 1U;
    for (sound_idx = 0; sound_idx < (s32)inst->sound_count; sound_idx++) {
        OpaquePtr sound = jfgAmRelocatePtr(inst->sounds[sound_idx], bank_base_word);
        inst->sounds[sound_idx] = sound;
        aminit_step_5(sound, bank_base_word);
    }
}

void aminit_step_5(OpaquePtr sound_raw, s32 bank_base_word) {
    JfgAmSound *sound = sound_raw;
    OpaquePtr wavetable;

    if (sound->relocated != 0U) {
        return;
    }

    wavetable = jfgAmRelocatePtr(sound->wavetable, bank_base_word);
    sound->relocated = 1U;
    sound->envelope_offset += bank_base_word;
    sound->keymap_offset += bank_base_word;
    sound->wavetable = wavetable;
    aminit_step_6(wavetable, 0, 0);
}

void aminit_step_6(OpaquePtr wave_raw, s32 wave_base_offset, s32 sample_base_offset) {
    JfgAmWaveTable *wave = wave_raw;
    u8 wave_type;

    if (wave->relocated != 0U) {
        return;
    }

    wave_type = wave->type;
    wave->relocated = 1U;
    wave->base_offset += sample_base_offset;

    if (wave_type == JFG_AM_WAVE_TYPE_ADPCM) {
        wave->book_offset += wave_base_offset;
        if (wave->loop_offset != 0) {
            wave->loop_offset += wave_base_offset;
        }
    } else if (wave_type == JFG_AM_WAVE_TYPE_RAW16) {
        if (wave->loop_offset != 0) {
            wave->loop_offset += wave_base_offset;
        }
    }
}

void aminit_step_7(s32 *seqp_raw, s32 bank_ptr_word) {
    JfgAmSeqPlayer *seqp = jfgAmSeqPlayerFromS32Ptr(seqp_raw);
    JfgAmBankEvent evt;

    evt.type = JFG_AM_EVT_SEQP_BANK;
    evt.reserved_02 = 0U;
    evt.bank_word = bank_ptr_word;
    jfgAmPostEvent(seqp->evtq, &evt, 0);
}

void amInit(s32 sched_word) {
    JfgAmRomTable *rom_table;
    JfgAmSeqFile *seq_header;
    JfgAmSynConfig syn_cfg;
    JfgAmSndpConfig sndp_cfg;
    u32 *seq_lens;
    u32 seq_file_size;
    u32 max_seq_len;
    s32 sfx_bank_size;
    s32 seq_idx;

    max_seq_len = 0U;
    tuneCSeqp = &tuneCSeqs;
    alHeapInit(&hp, &audioHeap, JFG_AM_HEAP_SIZE);

    rom_table = jfgAmLoadRomTable(JFG_AM_ROM_TABLE_FILE);
    sfx_bank_size = (s32)(rom_table->sfx_bank_end - rom_table->sfx_bank_start);
    sfxBankPtr = mmAlloc(sfx_bank_size, JFG_AM_ALLOC_TAG);
    jfgAmRomLoadSection(JFG_AM_ROM_DATA_FILE, sfxBankPtr, rom_table->sfx_bank_start, (u32)sfx_bank_size);
    aminit_step_2(sfxBankPtr, piRomGetSectionPtr(JFG_AM_ROM_DATA_FILE, (s32)rom_table->sfx_bank_end));

    sfxIndexSize = (s32)(rom_table->sfx_index_end - rom_table->sfx_index_start);
    sfxIndex = mmAlloc(sfxIndexSize, JFG_AM_ALLOC_TAG);
    jfgAmRomLoadSection(JFG_AM_ROM_DATA_FILE, sfxIndex, rom_table->sfx_index_start, (u32)sfxIndexSize);
    maxSound = (s32)((u32)sfxIndexSize / JFG_AM_SFX_INDEX_STRIDE);

    seqIndexSize = rom_table->sfx_index_start - rom_table->seq_index_start;
    seqIndex = mmAlloc((s32)seqIndexSize, JFG_AM_ALLOC_TAG);
    jfgAmRomLoadSection(JFG_AM_ROM_DATA_FILE, seqIndex, rom_table->seq_index_start, seqIndexSize);
    maxSequence = seqIndexSize / JFG_AM_SEQ_INDEX_STRIDE;

    seqBankPtr = mmAlloc((s32)rom_table->seq_bank_size, JFG_AM_ALLOC_TAG);
    jfgAmRomLoadSection(JFG_AM_ROM_DATA_FILE, seqBankPtr, 0U, rom_table->seq_bank_size);
    aminit_step_2(seqBankPtr, piRomGetSectionPtr(JFG_AM_ROM_DATA_FILE, (s32)rom_table->seq_bank_size));

    seqFile = alHeapDBAlloc(0, 0, &hp, 1, 4);
    jfgAmRomLoadSection(JFG_AM_ROM_DATA_FILE, seqFile, rom_table->seq_file_offset, 4U);

    seq_header = jfgAmSeqFileFromS32Ptr(seqFile);
    seq_file_size = (u32)((seq_header->seq_count * 8) + 4);
    seqFile = mmAlloc((s32)seq_file_size, JFG_AM_ALLOC_TAG);
    jfgAmRomLoadSection(JFG_AM_ROM_DATA_FILE, seqFile, rom_table->seq_file_offset, seq_file_size);
    aminit_step_1(seqFile, piRomGetSectionPtr(JFG_AM_ROM_DATA_FILE, (s32)rom_table->seq_file_offset));

    seq_header = jfgAmSeqFileFromS32Ptr(seqFile);
    seqLen = mmAlloc((s32)seq_header->seq_count * 4, JFG_AM_ALLOC_TAG);
    seq_lens = jfgAmU32FromS32Ptr(seqLen);

    for (seq_idx = 0; seq_idx < (s32)seq_header->seq_count; seq_idx++) {
        u32 len = (u32)seq_header->seq_array[seq_idx].len;

        seq_lens[seq_idx] = len;
        if ((len & 1U) != 0U) {
            len += 1U;
            seq_lens[seq_idx] = len;
        }
        if (max_seq_len < len) {
            max_seq_len = len;
        }
    }
    (void)max_seq_len;

    syn_cfg.max_vvoices = JFG_AM_SYN_MAX_VVOICES;
    syn_cfg.max_pvoices = JFG_AM_SYN_MAX_PVOICES;
    syn_cfg.max_updates = JFG_AM_SYN_MAX_UPDATES;
    syn_cfg.max_fx_busses = JFG_AM_SYN_MAX_FX_BUSSES;
    syn_cfg.dma_proc = NULL;
    syn_cfg.heap = &hp;
    syn_cfg.output_rate = 0;
    syn_cfg.fx_type = JFG_AM_SYN_FX_TYPE_CUSTOM;
    amCreateAudioMgr(&syn_cfg, JFG_AM_THREAD_PRI, sched_word);

    tuneSeqPlayer = jfgAmS32PtrToWord(aminit_step_8(JFG_AM_TUNE_VOICES, JFG_AM_TUNE_EVENTS));
    ambientSeqPlayer = aminit_step_8(JFG_AM_AMBIENT_VOICES, JFG_AM_AMBIENT_EVENTS);

    sndp_cfg.max_sounds = JFG_AM_SNDP_MAX_SOUNDS;
    sndp_cfg.max_events = JFG_AM_SNDP_MAX_EVENTS;
    sndp_cfg.max_channels = JFG_AM_SNDP_MAX_CHANNELS;
    sndp_cfg.heap = &hp;
    sndp_cfg.priority = JFG_AM_SNDP_PRIORITY;
    gsSndpNew(&sndp_cfg);

    amGo();
    amSetMuteMode(0);
    jfgAmFree(rom_table);
    amVibratoInit();
    alSurround_OutputType(JFG_AM_SURROUND_OUT_TYPE);
    alSurround_ReverbSetup(JFG_AM_SURROUND_REVERB_BUS, JFG_AM_SURROUND_REVERB_PRESET);
    osCreateMesgQueue(&animCtrlQueue, &animCtrlMesgBuf, 1);
    n_alCSPSetMessageQ(jfgAmWordToS32Ptr(tuneSeqPlayer), &animCtrlQueue);
}

s32 * aminit_step_8(s32 max_voices, s32 max_events) {
    JfgAmSeqpConfig seqp_cfg;
    s32 *seqp;

    seqp_cfg.max_voices = max_voices;
    seqp_cfg.max_events = max_events;
    seqp_cfg.max_channels = JFG_AM_SEQP_CHANNELS;
    seqp_cfg.heap = &hp;
    seqp_cfg.init_osc = jfgAmGetInitOscFn();
    seqp_cfg.update_osc = jfgAmGetUpdateOscFn();
    seqp_cfg.stop_osc = jfgAmGetStopOscFn();
    seqp_cfg.voice_limit = (u8)max_voices;

    seqp = alHeapDBAlloc(0, 0, &hp, 1, JFG_AM_SEQP_ALLOC_SIZE);
    n_alCSPNew(seqp, jfgAmSeqpCfgToS32Ptr(&seqp_cfg));
    aminit_step_7(seqp, seqBankPtr[1]);
    return seqp;
}

void partsetuplib_step_1(void) {
    JfgAmPointPolyPair *poly_pairs = jfgGetPointPolyPairs();
    JfgAmPointPolyTri *even_tri = mmAlloc(JFG_PART_POINTPOLYS_BYTES, JFG_PART_ALLOC_TAG);
    JfgAmPointPolyTri *odd_tri;
    Vec2f *ring_verts;
    Vec2f **vtx_init_table;
    s32 sides;
    s32 seg;

    pointpolys = jfgPtrToWord(even_tri);
    odd_tri = jfgPointPolyByteOffset(even_tri, JFG_PART_POINTPOLYS_ODD_OFFSET);

    for (sides = JFG_PART_POLY_MIN_SIDES; sides < JFG_PART_POLY_MAX_SIDES; sides++) {
        poly_pairs[sides - JFG_PART_POLY_MIN_SIDES].even_tris = jfgPtrToWord(even_tri);
        poly_pairs[sides - JFG_PART_POLY_MIN_SIDES].odd_tris = jfgPtrToWord(odd_tri);

        for (seg = 0; seg < sides - 1; seg++) {
            u8 cur_bot = (u8)seg;
            u8 next_bot = (u8)(seg + 1);
            u8 cur_top = (u8)(sides + seg);
            u8 next_top = (u8)(sides + seg + 1);

            jfgSetPointPolyQuad(even_tri, cur_bot, next_bot, next_top, cur_bot, next_top, cur_top);
            jfgSetPointPolyQuad(odd_tri, cur_top, next_top, next_bot, cur_top, next_bot, cur_bot);
            even_tri += 2;
            odd_tri += 2;
        }

        if (sides >= 3) {
            u8 last_bot = (u8)(sides - 1);
            u8 wrap_top = (u8)(last_bot + sides);

            jfgSetPointPolyQuad(even_tri, last_bot, 0U, (u8)sides, last_bot, (u8)sides, wrap_top);
            jfgSetPointPolyQuad(odd_tri, wrap_top, (u8)sides, 0U, wrap_top, 0U, last_bot);
            even_tri += 2;
            odd_tri += 2;
        }
    }

    ring_verts = mmAlloc(JFG_PART_POINTVTX_BYTES, JFG_PART_ALLOC_TAG);
    vtx_init_table = jfgGetPointVtxInitTable();

    for (sides = JFG_PART_POLY_MIN_SIDES; sides < JFG_PART_POLY_MAX_SIDES; sides++) {
        s16 angle = 0;
        s16 angle_step = (s16)(0xFFFF / sides);

        vtx_init_table[sides - JFG_PART_POLY_MIN_SIDES] = ring_verts;
        for (seg = 0; seg < sides; seg++) {
            f32 cos_scaled = 2.0f * Cosf((s32)angle);
            f32 sin_scaled = 2.0f * Sinf((u32)(s32)angle);

            ring_verts->x = cos_scaled + sin_scaled;
            ring_verts->y = cos_scaled - sin_scaled;
            ring_verts++;
            angle = (s16)(angle + angle_step);
        }
    }
}

void partInitLib(void) {
    OpaquePtr *lists = jfgGetPartListArray();
    s32 *part_words;
    s32 *trig_words;
    s32 part_types_base;
    s32 part_trigs_base;
    s32 idx;

    for (idx = 0; idx < JFG_PART_LIST_SLOT_COUNT; idx++) {
        lists[idx] = NULL;
    }

    PartTab = jfgLoadPartTab(JFG_PART_ROM_PARTTAB);
    part_words = jfgS16PtrToS32Ptr(PartTab);
    while (part_words[noparttypes + 1] != -1) {
        noparttypes++;
    }

    PartTypes = jfgLoadPartTypes(JFG_PART_ROM_PARTTYPES);
    part_types_base = jfgPtrToS32Word(PartTypes);
    for (idx = 0; idx < noparttypes; idx++) {
        part_words[idx] += part_types_base;
    }

    partBuildCCTables();

    PartTrigTab = jfgLoadPartTab(JFG_PART_ROM_TRIGTAB);
    trig_words = jfgS16PtrToS32Ptr(PartTrigTab);
    while (trig_words[notrigtypes + 1] != -1) {
        notrigtypes++;
    }

    PartTrigs = jfgLoadPartTypes(JFG_PART_ROM_TRIGS);
    part_trigs_base = jfgPtrToS32Word(PartTrigs);
    for (idx = 0; idx < notrigtypes; idx++) {
        JfgAmPartTrigDef *trig;

        trig_words[idx] += part_trigs_base;
        trig = jfgPartTrigDefFromWord(trig_words[idx]);
        if (trig->table_id != -1) {
            trig->table_id = objGetTable(trig->table_id);
        } else {
            trig->table_id = 0;
        }
    }
}

void partBuildCCTables(void) {
    JfgAmPartType **part_tab = jfgGetPartTypeTable();
    JfgAmColourCycleTable fallback_table;
    JfgAmColourCycle cc;
    s32 part_idx;

    memset(&fallback_table, 0, sizeof(fallback_table));
    memset(&cc, 0, sizeof(cc));
    cc.table = &fallback_table;

    for (part_idx = 0; part_idx < noparttypes; part_idx++) {
        JfgAmPartType *part = part_tab[part_idx];
        s32 prev_idx;

        if ((part->flags & JFG_PART_FLAG_COLOR_CYCLE) == 0) {
            continue;
        }

        for (prev_idx = 0; prev_idx < part_idx; prev_idx++) {
            JfgAmPartType *prev = part_tab[prev_idx];

            if (part->cc_id == prev->cc_id) {
                s32 total_dur = cc.table->total_duration;

                part->color_table = prev->color_table;
                part->color_count = (u8)total_dur;
                if ((total_dur & 0xFF) == 0) {
                    part->color_count = 1U;
                }
                break;
            }
        }

        if (part->color_table == NULL) {
            ColorRGBA8 *color_table;
            s32 frame_count;
            s32 frame_idx;

            initColourCycle(&cc, (s32)part->cc_id);
            frame_count = cc.table->total_duration;
            if (frame_count == 0) {
                frame_count = 1;
            }
            if (frame_count >= 0x100) {
                frame_count = JFG_PART_CC_MAX_FRAMES;
            }

            color_table = mmAlloc(frame_count * 4, JFG_PART_ALLOC_TAG);
            part->color_table = color_table;
            part->color_count = (u8)frame_count;

            for (frame_idx = 0; frame_idx < frame_count; frame_idx++) {
                color_table[frame_idx].r = cc.rgba[0];
                color_table[frame_idx].g = cc.rgba[1];
                color_table[frame_idx].b = cc.rgba[2];
                color_table[frame_idx].a = cc.rgba[3];
                updateColourCycle(&cc, 1);
            }
        }
    }
}
