/* HUD line cursor stepping, RCP display-list fault trace ring buffer, and F3DEX command disassembler. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b13.h"

void hud_helper_9(void) {
    gEngineStateVar_484 = (u16)gEngineStateVar_489;
    gEngineStateVar_485 = (u16)(gEngineStateVar_485 + 0xB);
}

void diRcpTraceInit(void) {
    jfgRcpTraceSetBuf(0, mmAlloc(JFG_RCP_TRACE_ALLOC_SIZE, JFG_RCP_TRACE_ALLOC_TAG));
    jfgRcpTraceSetBuf(1, mmAlloc(JFG_RCP_TRACE_ALLOC_SIZE, JFG_RCP_TRACE_ALLOC_TAG));
}

void diRcpTraceReset(void) {
    s32 *counts = jfgRcpTraceCounts();
    s32 next_buf = 1 - gEngineDataVar_401;

    gEngineDataVar_401 = next_buf;
    counts[next_buf] = 0;
}

void diRcpTrace(s32 dl_addr, s32 file_addr, s32 line) {
    s32 buf_idx = gEngineDataVar_401;
    JfgRcpTraceEntry *entries = jfgRcpTraceGetBuf(buf_idx);

    if (entries != NULL) {
        s32 *counts = jfgRcpTraceCounts();
        s32 count = counts[buf_idx];

        if (count < JFG_RCP_TRACE_MAX_ENTRIES) {
            entries[count].dl_addr = (u32)dl_addr;
            entries[count].file_addr = file_addr;
            entries[count].line = line;
            counts[buf_idx] = count + 1;
        }
    }
}

void diRcpTraceGetInfo(u32 dl_addr, s32 *before_file, s32 *before_line, s32 *before_dl, s32 *after_file, s32 *after_line, s32 *after_dl) {
    s32 prev_buf = 1 - gEngineDataVar_401;
    s32 *counts = jfgRcpTraceCounts();
    s32 entry_count = counts[prev_buf];
    u32 best_before_dl = 0U;
    u32 best_after_dl = 0xFFFFFFFFU;
    JfgRcpTraceEntry *best_before = NULL;
    JfgRcpTraceEntry *best_after = NULL;

    if (entry_count > 0) {
        JfgRcpTraceEntry *entries = jfgRcpTraceGetBuf(prev_buf);
        s32 i;

        for (i = 0; i < entry_count; i++) {
            JfgRcpTraceEntry *entry = &entries[i];
            u32 entry_dl = entry->dl_addr;

            if ((entry_dl <= dl_addr) && (best_before_dl < entry_dl)) {
                best_before_dl = entry_dl;
                best_before = entry;
            }
            if ((dl_addr < entry_dl) && (entry_dl < best_after_dl)) {
                best_after_dl = entry_dl;
                best_after = entry;
            }
        }
    }

    if (best_before != NULL) {
        *before_file = best_before->file_addr;
        *before_line = best_before->line;
        *before_dl = (s32)best_before->dl_addr;
    } else {
        *before_file = 0;
    }

    if (best_after != NULL) {
        *after_file = best_after->file_addr;
        *after_line = best_after->line;
        *after_dl = (s32)best_after->dl_addr;
    } else {
        *after_file = 0;
    }
}

void diRcpPrintDL(BytePtr dl_bytes, s32 target_dl_addr, s32 cmd_count) {
    BytePtr dl_cur = dl_bytes;
    s32 i;

    (void)target_dl_addr;

    for (i = 0; i < cmd_count; i++) {
        u8 opcode = *dl_cur;
        s32 step_bytes = JFG_DL_PRINT_CMD_STRIDE;

        switch (opcode) {
        case JFG_DL_OP_SPNOOP:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_850);
            break;
        case JFG_DL_OP_MTX:
            step_bytes = hud_helper_14();
            break;
        case JFG_DL_OP_RESERVED0:
            step_bytes = hud_helper_15(dl_cur, &gEngineDataVar_851);
            break;
        case JFG_DL_OP_MOVEMEM:
            step_bytes = hud_helper_17();
            break;
        case JFG_DL_OP_VTX:
            step_bytes = hud_helper_12();
            break;
        case JFG_DL_OP_RESERVED1:
            step_bytes = hud_helper_13();
            break;
        case JFG_DL_OP_DL:
            step_bytes = hud_helper_18();
            break;
        case JFG_DL_OP_RESERVED2:
            step_bytes = hud_helper_16();
            break;
        case JFG_DL_OP_RESERVED3:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_852);
            break;
        case JFG_DL_OP_SPRITE2D_BASE:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_853);
            break;
        case JFG_DL_OP_TRI4:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_905);
            break;
        case JFG_DL_OP_RDPHALF_2:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_904);
            break;
        case JFG_DL_OP_RDPHALF_1:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_903);
            break;
        case JFG_DL_OP_RDPHALF_CONT:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_902);
            break;
        case JFG_DL_OP_LINE3D:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_901);
            break;
        case JFG_DL_OP_CLEARGEOMETRYMODE:
            step_bytes = jfgDlPrintGeomFlags(dl_cur, &gEngineDataVar_899, &gEngineDataVar_900);
            break;
        case JFG_DL_OP_SETGEOMETRYMODE:
            step_bytes = jfgDlPrintGeomFlags(dl_cur, &gEngineDataVar_897, &gEngineDataVar_898);
            break;
        case JFG_DL_OP_ENDDL:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_896);
            break;
        case JFG_DL_OP_SETOTHERMODE_L:
            step_bytes = jfgDlPrintOtherModeL(dl_cur, &gEngineDataVar_895);
            break;
        case JFG_DL_OP_SETOTHERMODE_H:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_894);
            break;
        case JFG_DL_OP_TEXTURE:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_893);
            break;
        case JFG_DL_OP_MOVEWORD:
            step_bytes = hud_helper_23();
            break;
        case JFG_DL_OP_POPMTX:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_892);
            break;
        case JFG_DL_OP_CULLDL:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_891);
            break;
        case JFG_DL_OP_TRI1:
            step_bytes = jfgDlPrintTri1(dl_cur);
            break;
        case JFG_DL_OP_NOOP:
            step_bytes = hud_helper_19(dl_cur, &gEngineDataVar_854, &gEngineDataVar_855);
            break;
        case JFG_DL_OP_TEXRECT:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_889);
            break;
        case JFG_DL_OP_TEXRECTFLIP:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_888);
            break;
        case JFG_DL_OP_RDPLOADSYNC:
            step_bytes = hud_helper_19(dl_cur, &gEngineDataVar_886, &gEngineDataVar_887);
            break;
        case JFG_DL_OP_RDPPIPESYNC:
            step_bytes = hud_helper_19(dl_cur, &gEngineDataVar_884, &gEngineDataVar_885);
            break;
        case JFG_DL_OP_RDPTILESYNC:
            step_bytes = hud_helper_19(dl_cur, &gEngineDataVar_882, &gEngineDataVar_883);
            break;
        case JFG_DL_OP_RDPFULLSYNC:
            step_bytes = hud_helper_19(dl_cur, &gEngineDataVar_880, &gEngineDataVar_881);
            break;
        case JFG_DL_OP_SETKEYGB:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_879);
            break;
        case JFG_DL_OP_SETKEYR:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_878);
            break;
        case JFG_DL_OP_SETCONVERT:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_877);
            break;
        case JFG_DL_OP_SETSCISSOR:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_876);
            break;
        case JFG_DL_OP_SETPRIMDEPTH:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_875);
            break;
        case JFG_DL_OP_RDPSETOTHERMODE:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_874);
            break;
        case JFG_DL_OP_LOADTLUT:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_873);
            break;
        case JFG_DL_OP_SETTILESIZE:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_872);
            break;
        case JFG_DL_OP_LOADBLOCK:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_871);
            break;
        case JFG_DL_OP_LOADTILE:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_870);
            break;
        case JFG_DL_OP_SETTILE:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_869);
            break;
        case JFG_DL_OP_FILLRECT:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_868);
            break;
        case JFG_DL_OP_SETFILLCOLOR:
            step_bytes = hud_helper_21(dl_cur, &gEngineDataVar_866, &gEngineDataVar_867);
            break;
        case JFG_DL_OP_SETFOGCOLOR:
            step_bytes = hud_helper_21(dl_cur, &gEngineDataVar_864, &gEngineDataVar_865);
            break;
        case JFG_DL_OP_SETBLENDCOLOR:
            step_bytes = hud_helper_21(dl_cur, &gEngineDataVar_862, &gEngineDataVar_863);
            break;
        case JFG_DL_OP_SETPRIMCOLOR:
            step_bytes = hud_helper_20(dl_cur);
            break;
        case JFG_DL_OP_SETENVCOLOR:
            step_bytes = hud_helper_21(dl_cur, &gEngineDataVar_860, &gEngineDataVar_861);
            break;
        case JFG_DL_OP_SETCOMBINE:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_859);
            break;
        case JFG_DL_OP_SETIMG:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_858);
            break;
        case JFG_DL_OP_SETZIMG:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_857);
            break;
        case JFG_DL_OP_SETCIMG:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_856);
            break;
        default:
            step_bytes = jfgDlPrintSimple(dl_cur, &gEngineDataVar_906);
            break;
        }

        dl_cur += step_bytes;
    }
}

void hud_helper_10(s32 *cmd_words_raw, s32 *out_op, s32 *out_word1, s32 *out_imm16, s32 *out_byte2) {
    OpaquePtr cmd_raw = cmd_words_raw;
    JfgGfxCommand *cmd = cmd_raw;

    *out_op = (s32)((cmd->word0 >> 24) & 0xFFU);
    *out_byte2 = (s32)((cmd->word0 >> 16) & 0xFFU);
    *out_imm16 = (s32)(cmd->word0 & 0xFFFFU);
    *out_word1 = (s32)cmd->word1;
}

void hud_helper_11(OpaquePtr cmd_raw, s32 *out_op, s32 *out_mid16, s32 *out_low8, s32 *out_word1) {
    JfgGfxCommand *cmd = cmd_raw;

    *out_op = (s32)((cmd->word0 >> 24) & 0xFFU);
    *out_mid16 = (s32)((cmd->word0 >> 8) & 0xFFFFU);
    *out_low8 = (s32)(cmd->word0 & 0xFFU);
    *out_word1 = (s32)cmd->word1;
}

s32 hud_helper_12(void) {
    s32 cmd_words[2] = {0, 0};
    s32 op = 0;
    s32 word1 = 0;
    s32 imm16 = 0;
    s32 byte2 = 0;

    hud_helper_10(cmd_words, &op, &word1, &imm16, &byte2);
    return JFG_DL_PRINT_CMD_STRIDE;
}

s32 hud_helper_13(void) {
    s32 cmd_words[2] = {0, 0};
    s32 op = 0;
    s32 word1 = 0;
    s32 imm16 = 0;
    s32 byte2 = 0;

    hud_helper_10(cmd_words, &op, &word1, &imm16, &byte2);
    return JFG_DL_PRINT_CMD_STRIDE;
}

s32 hud_helper_14(void) {
    s32 cmd_words[2] = {0, 0};
    s32 op = 0;
    s32 word1 = 0;
    s32 imm16 = 0;
    s32 byte2 = 0;

    hud_helper_10(cmd_words, &op, &word1, &imm16, &byte2);
    return JFG_DL_PRINT_CMD_STRIDE;
}

s32 hud_helper_15(BytePtr dl_cmd, s32 *label_sym) {
    (void)dl_cmd;
    (void)label_sym;
    return JFG_DL_PRINT_CMD_STRIDE;
}

s32 hud_helper_16(void) {
    s32 cmd_words[2] = {0, 0};
    s32 op = 0;
    s32 word1 = 0;
    s32 imm16 = 0;
    s32 byte2 = 0;

    hud_helper_10(cmd_words, &op, &word1, &imm16, &byte2);
    return JFG_DL_PRINT_CMD_STRIDE;
}

s32 hud_helper_17(void) {
    s32 cmd_words[2] = {0, 0};
    s32 op = 0;
    s32 word1 = 0;
    s32 imm16 = 0;
    s32 byte2 = 0;

    hud_helper_10(cmd_words, &op, &word1, &imm16, &byte2);
    return JFG_DL_PRINT_CMD_STRIDE;
}

s32 hud_helper_18(void) {
    s32 cmd_words[2] = {0, 0};
    s32 op = 0;
    s32 word1 = 0;
    s32 imm16 = 0;
    s32 byte2 = 0;

    hud_helper_10(cmd_words, &op, &word1, &imm16, &byte2);
    return JFG_DL_PRINT_CMD_STRIDE;
}

s32 hud_helper_19(BytePtr dl_cmd, s32 *fmt_a, s32 *fmt_b) {
    (void)dl_cmd;
    (void)fmt_a;
    (void)fmt_b;
    return JFG_DL_PRINT_CMD_STRIDE;
}

s32 hud_helper_20(BytePtr dl_cmd) {
    (void)dl_cmd;
    return JFG_DL_PRINT_CMD_STRIDE;
}

s32 hud_helper_21(BytePtr dl_cmd, s32 *fmt_a, s32 *fmt_b) {
    (void)dl_cmd;
    (void)fmt_a;
    (void)fmt_b;
    return JFG_DL_PRINT_CMD_STRIDE;
}
