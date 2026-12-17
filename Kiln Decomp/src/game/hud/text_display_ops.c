/* Crash/fault debugger console UI, memory/allocator inspector, watchpoint reporter, and circular debug log. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b14.h"

static void dbgDrawMemoryDumpPage(s32 page, u32 mem_addr) {
    const u32 *dump_ptr;
    s32 col_x;

    hud_helper_36();
    switch (page) {
    case JFG_DBG_PAGE_MEM_VIEW:
        dump_ptr = dbgMemAddrToWordPtr(mem_addr + JFG_DBG_MEM_DUMP_WINDOW_BYTES);
        break;
    case JFG_DBG_PAGE_STATE_504:
        dump_ptr = dbgEngineStateWordEnd(&gEngineStateVar_504);
        break;
    case JFG_DBG_PAGE_STATE_505:
        dump_ptr = dbgEngineStateWordEnd(&gEngineStateVar_505);
        break;
    default:
        dump_ptr = dbgEngineStateWordEnd(&gEngineStateVar_506);
        break;
    }

    for (col_x = JFG_DBG_MEM_COL_RIGHT_X; col_x != JFG_DBG_MEM_COL_STOP_X; col_x -= JFG_DBG_MEM_COL_STEP_X) {
        s32 row = JFG_DBG_MEM_ROW_MAX;

        for (;;) {
            u32 word_val;

            dump_ptr--;
            word_val = *dump_ptr;
            dbgPrintfMemWord(col_x, (row + 3) * JFG_DBG_LINE_HEIGHT, &gEngineDataVar_917, dump_ptr, word_val);
            if ((page == JFG_DBG_PAGE_MEM_VIEW) && (row == 1)) {
                row = 0;
            }
            if (row == 0) {
                break;
            }
            row--;
        }
    }
}

static void dbgDrawMmSlotsPage(s32 mm_bank, s32 mm_scroll) {
    JfgDbgMmSlot *slots_base;
    JfgDbgMmSlot *slot;
    s32 visible_idx = 0;
    s32 draw_y = JFG_DBG_MM_START_Y;

    hud_helper_36();
    gEngineDataVar_410 = 1;
    dbgPrintf1(0x64, 0x18, &gEngineDataVar_918, mm_bank);
    gEngineDataVar_410 = 2;
    dbgPrintf0(0x20, 0x20, &gEngineDataVar_919);
    dbgPrintf0(0x48, 0x20, &gEngineDataVar_920);
    dbgPrintf0(0x98, 0x20, &gEngineDataVar_921);
    dbgPrintf0(0xE0, 0x20, &gEngineDataVar_922);
    gEngineDataVar_410 = 0;

    slots_base = dbgGetMmSlots(mm_bank);
    slot = slots_base;
    do {
        if (slot->state != 0) {
            if ((visible_idx >= mm_scroll) && (visible_idx < (mm_scroll + JFG_DBG_MM_VISIBLE_SLOTS))) {
                u32 tag = slot->tag;
                u32 tag_lo = tag & 0xFFFFFFU;
                u32 tag_hi = (tag >> 24U) & 0xFFU;

                if (tag_hi == JFG_DBG_MM_TAG_ROM) {
                    dbgPrintf1(0x20, draw_y, &gEngineDataVar_923, (s32)tag_lo);
                } else if (tag_hi == JFG_DBG_MM_TAG_SYS) {
                    dbgPrintf1(0x20, draw_y, &gEngineDataVar_924, (s32)tag_lo);
                } else {
                    dbgPrintf1(0x20, draw_y, &gEngineDataVar_925, (s32)tag_hi);
                    dbgPrintf1(0x48, draw_y, &gEngineDataVar_926, (s32)tag_lo);
                }
                dbgPrintf1(0x98, draw_y, &gEngineDataVar_927, slot->size);
                dbgPrintf1(0xE0, draw_y, &gEngineDataVar_928, (s32)slot->addr);
                draw_y += JFG_DBG_LINE_HEIGHT;
            }
            visible_idx += 1;
        }
        slot = &slots_base[slot->next_idx];
    } while (slot->next_idx != -1);
}

static void dbgDrawFaultPhaseInfo(s32 phase_id, const s32 *fmt_name, const s32 *fmt_type, const s32 *fmt_phase) {
    const s32 *phase_names = &gEngineDataVar_249;
    s32 phase_name = phase_names[phase_id];

    if (gEngineDataVar_247 != NULL) {
        dbgPrintfFaultName(0x20, 0x34, fmt_name, phase_name, gEngineDataVar_247);
    } else if (gEngineDataVar_246 != 0U) {
        JfgObject *active_obj = dbgU32ToObject(gEngineDataVar_246);

        dbgPrintf2(0x20, 0x34, fmt_type, phase_name, (s32)active_obj->obj_type);
    } else {
        dbgPrintf1(0x20, 0x34, fmt_phase, phase_name);
    }
}

void hud_helper_31(s32 *thread_raw) {
    s32 cur_page = -1;
    s32 target_page = 0;
    s32 dirty = 1;
    s32 mm_scroll = 0;
    s32 mm_bank = 0;
    s32 log_pages;
    s32 max_page;
    u32 mem_addr;
    s32 nibble_idx;
    s32 clear_i;

    if ((gEngineDataVar_241 == 0) || (gOsCicId != JFG_CIC_ID_EXPECTED)) {
        while (1) {
        }
    }

    if (gEngineDataVar_407 == 0) {
        log_pages = gEngineDataVar_406 / JFG_DBG_LOG_VISIBLE_ROWS;
        if ((gEngineDataVar_406 % JFG_DBG_LOG_VISIBLE_ROWS) != 0) {
            log_pages += 1;
        }
    } else {
        log_pages = JFG_DBG_LOG_MAX_PAGES;
    }

    max_page = log_pages + JFG_DBG_PAGE_HEADER_COUNT;
    gEngineDataVar_409 = (viGetVideoMode() != 0) ? 1 : 0;
    mem_addr = dbgGetMainExtBaseAddr();
    nibble_idx = JFG_DBG_NIBBLE_MIN;

    for (clear_i = 0; clear_i < JFG_DBG_CLEAR_FRAMES; clear_i++) {
        hud_helper_36();
    }

    if (gEngineDataVar_230 == 0) {
        osWritebackDCacheAll(0, NULL);
        while (1) {
        }
    }

    osViSetSpecialFeatures(JFG_DBG_VI_SPECIAL_FEATURES);

    while (1) {
        u16 pressed;

        joyRead(0, 2);
        pressed = joyGetPressed(0);

        if ((pressed & JFG_DBG_BTN_A) != 0U) {
            target_page += 1;
        } else if ((pressed & JFG_DBG_BTN_B) != 0U) {
            target_page -= 1;
        }
        if (target_page < 0) {
            target_page = max_page;
        }
        if (target_page > max_page) {
            target_page = 0;
        }

        if (cur_page == JFG_DBG_PAGE_MEM_VIEW) {
            if ((pressed & JFG_DBG_BTN_C_LEFT) != 0U) {
                dirty = 1;
                nibble_idx += 1;
                if (nibble_idx > JFG_DBG_NIBBLE_MAX) {
                    nibble_idx = JFG_DBG_NIBBLE_MIN;
                }
            }
            if ((pressed & JFG_DBG_BTN_C_RIGHT) != 0U) {
                dirty = 1;
                nibble_idx -= 1;
                if (nibble_idx < JFG_DBG_NIBBLE_MIN) {
                    nibble_idx = JFG_DBG_NIBBLE_MAX;
                }
            }
            if ((pressed & JFG_DBG_BTN_C_VERTICAL) != 0U) {
                s32 shift = nibble_idx * 4;
                u32 mask = 0xFU << shift;
                u32 edited = ((pressed & JFG_DBG_BTN_C_UP) != 0U)
                                 ? (mem_addr + (1U << shift))
                                 : (mem_addr - (1U << shift));
                u32 clamped = (edited & mask) | (mem_addr & ~mask);
                u32 max_addr = dbgGetMaxRdramAddr();
                u32 min_addr = dbgGetMinRdramAddr();

                dirty = 1;
                if (clamped >= max_addr) {
                    clamped = max_addr;
                }
                if (clamped < (min_addr + 1U)) {
                    clamped = min_addr;
                }
                mem_addr = clamped;
            }
        }

        if (cur_page == JFG_DBG_PAGE_MM_SLOTS) {
            if ((pressed & JFG_DBG_BTN_D_UP) != 0U) {
                mm_scroll -= JFG_DBG_MM_VISIBLE_SLOTS;
                dirty = 1;
                if (mm_scroll < 0) {
                    mm_scroll = 0;
                }
            }
            if ((pressed & JFG_DBG_BTN_D_DOWN) != 0U) {
                mm_scroll += JFG_DBG_MM_VISIBLE_SLOTS;
                dirty = 1;
            }
            if (((pressed & JFG_DBG_BTN_C_UP) != 0U) && (mm_scroll > 0)) {
                mm_scroll -= 1;
                dirty = 1;
            }
            if ((pressed & JFG_DBG_BTN_C_DOWN) != 0U) {
                mm_scroll += 1;
                dirty = 1;
            }
            if ((pressed & JFG_DBG_BTN_Z) != 0U) {
                dirty = 1;
                mm_bank ^= 1;
            }
        }

        if ((pressed & JFG_DBG_BTN_R) != 0U) {
            dirty = 1;
            gEngineDataVar_409 += 1;
            if (gEngineDataVar_409 >= 3) {
                gEngineDataVar_409 = 0;
            }
        }

        if ((cur_page != target_page) || (dirty != 0)) {
            s32 line_count;

            switch (target_page) {
            case JFG_DBG_PAGE_FAULT:
                cur_page = target_page;
                dirty = 0;
                hud_helper_33(thread_raw);
                break;
            case JFG_DBG_PAGE_MEM_VIEW:
            case JFG_DBG_PAGE_STATE_504:
            case JFG_DBG_PAGE_STATE_505:
            case JFG_DBG_PAGE_STATE_506:
                dbgDrawMemoryDumpPage(target_page, mem_addr);
                cur_page = target_page;
                dirty = 0;
                break;
            case JFG_DBG_PAGE_MM_SLOTS:
                dbgDrawMmSlotsPage(mm_bank, mm_scroll);
                cur_page = target_page;
                dirty = 0;
                break;
            default:
                cur_page = target_page;
                dirty = 0;
                hud_helper_32((target_page * JFG_DBG_LOG_VISIBLE_ROWS) - 0x50);
                break;
            }

            if (target_page == JFG_DBG_PAGE_MEM_VIEW) {
                s32 sym_addr = 0;
                s32 sym_offset = 0;
                u32 addr_nibbles = mem_addr;
                s32 nibble;

                if (runlinkGetAddressInfo(mem_addr, &sym_addr, &sym_offset, NULL) != 0) {
                    gEngineDataVar_410 = 1;
                    dbgPrintf2(0x14, 0x18, &gEngineDataVar_929, sym_addr, sym_offset);
                    gEngineDataVar_410 = 0;
                }
                for (nibble = 0; nibble < JFG_DBG_NIBBLE_COUNT; nibble++) {
                    if (nibble == nibble_idx) {
                        gEngineDataVar_410 = 1;
                    }
                    dbgPrintf1(0x4C - (nibble * 8), 0x20, &gEngineDataVar_930, (s32)(addr_nibbles & 0xFU));
                    gEngineDataVar_410 = 0;
                    addr_nibbles >>= 4U;
                }
            }

            line_count = (gEngineDataVar_407 == 0) ? gEngineDataVar_406 : JFG_DBG_LOG_CAPACITY;
            dbgPrintf1(0x32, 0xC8, &gEngineDataVar_931, line_count);
            dbgPrintf2(0xDC, 0xC8, &gEngineDataVar_932, target_page + 1, max_page + 1);
        }

        osWritebackDCacheAll(0, NULL);
    }
}

void diCpuReportWatchpoint(s32 *watch_addr_raw) {
    s32 sym_addr = 0;
    s32 sym_offset = 0;
    u32 watch_addr = dbgWatchpointAddress(watch_addr_raw);
    s32 clear_i;

    for (clear_i = 0; clear_i < JFG_DBG_CLEAR_FRAMES; clear_i++) {
        hud_helper_36();
    }
    dbgPrintf1(0x1E, 0x50, &gEngineDataVar_933, (s32)watch_addr);
    if (runlinkGetAddressInfo(watch_addr, &sym_addr, &sym_offset, NULL) != 0) {
        dbgPrintf2(0x1E, 0x64, &gEngineDataVar_934, sym_addr, sym_offset);
    }
    while (1) {
    }
}

void diCpuLogMessage(s32 fmt_addr, s32 va_0, s32 va_1, s32 va_2) {
    u8 msg_buf[0x110];
    s32 va_args[3];
    const u8 *src;
    u8 *dst;
    s32 copied_len = 0;

    va_args[0] = va_0;
    va_args[1] = va_1;
    va_args[2] = va_2;
    dbgFormatBufferVa(msg_buf, fmt_addr, va_args);

    dst = dbgGetLogLine(gEngineDataVar_406);
    src = msg_buf;
    if (msg_buf[0] != 0U) {
        for (;;) {
            u8 ch = src[0];
            u8 next_ch = src[1];

            *dst = ch;
            dst++;
            src++;
            copied_len += 1;
            if ((next_ch == 0U) || (copied_len == JFG_DBG_LOG_MAX_CHARS)) {
                break;
            }
        }
    }
    *dst = 0U;

    gEngineDataVar_406 += 1;
    if (gEngineDataVar_406 >= JFG_DBG_LOG_CAPACITY) {
        gEngineDataVar_407 = 1;
        gEngineDataVar_406 = 0;
    }
    if (gEngineDataVar_407 != 0) {
        gEngineDataVar_405 = gEngineDataVar_406;
    }
}

void hud_helper_32(s32 start_line) {
    s32 done = 0;
    s32 slot_idx;
    s32 draw_y;
    s32 row;

    hud_helper_36();
    slot_idx = start_line + gEngineDataVar_405;
    if (slot_idx >= JFG_DBG_LOG_CAPACITY) {
        slot_idx -= JFG_DBG_LOG_CAPACITY;
    }
    draw_y = JFG_DBG_LOG_START_Y;

    for (row = 0; row < JFG_DBG_LOG_VISIBLE_ROWS; row++) {
        if ((gEngineDataVar_407 == 0) && (slot_idx >= gEngineDataVar_406)) {
            done = 1;
        }
        if (done != 0) {
            break;
        }
        dbgPrintfLogEntry(0x14, draw_y, &gEngineDataVar_935,
                          row + start_line, slot_idx, dbgGetLogLine(slot_idx));
        slot_idx += 1;
        if (slot_idx >= JFG_DBG_LOG_CAPACITY) {
            slot_idx -= JFG_DBG_LOG_CAPACITY;
        }
        draw_y += JFG_DBG_LINE_HEIGHT;
    }
}

void diCpuTraceMallocFault(s32 fault_pc, s32 fault_info_a, s32 fault_info_b) {
    JfgCpuThread fault_thread;

    Jfg_Bzero(&fault_thread, (s32)sizeof(fault_thread));
    fault_thread.ctx.pc = (u32)fault_pc;
    fault_thread.ctx.a0_hi = (fault_info_a < 0) ? 0xFFFFFFFFU : 0U;
    fault_thread.ctx.a0_lo = (u32)fault_info_a;
    fault_thread.ctx.a1_hi = 0U;
    fault_thread.ctx.a1_lo = (u32)fault_info_b;
    fault_thread.ctx.cause = JFG_DBG_FAULT_CAUSE_MALLOC;

    hud_helper_33(dbgThreadToS32Ptr(&fault_thread));
    osWritebackDCacheAll(0, NULL);
    while (1) {
    }
}

s32 diCpuTraceGetFault(void) {
    return 0;
}

void diCpuTraceTick(s32 delta_ticks) {
    gEngineDataVar_404 += delta_ticks;
    if (gEngineDataVar_404 >= JFG_DBG_TICKS_PER_SEC) {
        gEngineDataVar_404 = 0;
        gEngineDataVar_403 += 1;
    }
}

void hud_helper_33(s32 *thread_raw) {
    OpaquePtr raw = thread_raw;
    JfgCpuThread *thread = raw;
    JfgCpuContext *ctx = &thread->ctx;
    s32 sym_addr = 0;
    s32 sym_offset = 0;
    BytePtr sym_name = NULL;
    s32 *level_ptr;
    JfgObject *player_ptr;

    hud_helper_36();
    dbgPrintf2(0x20, 0x18, &gEngineDataVar_936, thread->id, gEngineDataVar_402);

    if (ctx->pc == 0U) {
        dbgPrintf0(0x20, 0x22, &gEngineDataVar_937);
    } else if (runlinkGetAddressInfo(ctx->pc, &sym_addr, &sym_offset, &sym_name) != 0) {
        dbgPrintf2(0x20, 0x22, &gEngineDataVar_938, sym_addr, sym_offset);
    } else {
        dbgPrintf1(0x20, 0x22, &gEngineDataVar_939, (s32)ctx->pc);
    }

    if (ctx->ra_lo == 0U) {
        dbgPrintf0(0x20, 0x28, &gEngineDataVar_940);
    } else if (runlinkGetAddressInfo(ctx->ra_lo, &sym_addr, &sym_offset, &sym_name) != 0) {
        dbgPrintf2(0x20, 0x28, &gEngineDataVar_941, sym_addr, sym_offset);
    } else {
        dbgPrintf1(0x20, 0x28, &gEngineDataVar_942, (s32)ctx->ra_lo);
    }

    if (ctx->cause == JFG_DBG_FAULT_CAUSE_MALLOC) {
        dbgPrintf2(0x20, 0x2E, &gEngineDataVar_943, (s32)ctx->a0_lo, (s32)ctx->a1_lo);
    } else {
        u32 exc_code = (ctx->cause >> JFG_DBG_EXC_CODE_SHIFT) & JFG_DBG_EXC_CODE_MASK;

        if (exc_code < JFG_DBG_EXC_TABLE_LEN) {
            const s32 *exc_names = &gEngineDataVar_408;

            dbgPrintf1(0x20, 0x2E, &gEngineDataVar_944, exc_names[exc_code]);
        } else {
            dbgPrintf1(0x20, 0x2E, &gEngineDataVar_945, (s32)ctx->cause);
        }
    }

    if ((gEngineDataVar_248 != JFG_DBG_PHASE_DONE) && (gEngineDataVar_245 != 0)) {
        switch (gEngineDataVar_248) {
        case 1:
            dbgDrawFaultPhaseInfo(gEngineDataVar_245, &gEngineDataVar_946, &gEngineDataVar_947, &gEngineDataVar_948);
            break;
        case 3:
            dbgDrawFaultPhaseInfo(gEngineDataVar_245, &gEngineDataVar_949, &gEngineDataVar_950, &gEngineDataVar_951);
            break;
        case 2:
            dbgDrawFaultPhaseInfo(gEngineDataVar_245, &gEngineDataVar_952, &gEngineDataVar_953, &gEngineDataVar_954);
            break;
        default:
            break;
        }
    } else {
        dbgPrintf1(0x20, 0x34, &gEngineDataVar_955, (s32)ctx->badvaddr);
    }

    dbgPrintfFreeRam(0x20, 0x3A, &gEngineDataVar_956);
    dbgPrintf2(0x20, 0x44, &gEngineDataVar_957, (s32)ctx->at_lo, (s32)ctx->v0_lo);
    dbgPrintf2(0x20, 0x4A, &gEngineDataVar_958, (s32)ctx->v1_lo, (s32)ctx->a0_lo);
    dbgPrintf2(0x20, 0x50, &gEngineDataVar_959, (s32)ctx->a1_lo, (s32)ctx->a2_lo);
    dbgPrintf2(0x20, 0x56, &gEngineDataVar_960, (s32)ctx->a3_lo, (s32)ctx->t0_lo);
    dbgPrintf2(0x20, 0x5C, &gEngineDataVar_961, (s32)ctx->t1_lo, (s32)ctx->t2_lo);
    dbgPrintf2(0x20, 0x62, &gEngineDataVar_962, (s32)ctx->t3_lo, (s32)ctx->t4_lo);
    dbgPrintf2(0x20, 0x68, &gEngineDataVar_963, (s32)ctx->t5_lo, (s32)ctx->t6_lo);
    dbgPrintf2(0x20, 0x6E, &gEngineDataVar_964, (s32)ctx->t7_lo, (s32)ctx->s0_lo);
    dbgPrintf2(0x20, 0x74, &gEngineDataVar_965, (s32)ctx->s1_lo, (s32)ctx->s2_lo);
    dbgPrintf2(0x20, 0x7A, &gEngineDataVar_966, (s32)ctx->s3_lo, (s32)ctx->s4_lo);
    dbgPrintf2(0x20, 0x80, &gEngineDataVar_967, (s32)ctx->s5_lo, (s32)ctx->s6_lo);
    dbgPrintf2(0x20, 0x86, &gEngineDataVar_968, (s32)ctx->s7_lo, (s32)ctx->t8_lo);
    dbgPrintf2(0x20, 0x8C, &gEngineDataVar_969, (s32)ctx->t9_lo, (s32)ctx->gp_lo);
    dbgPrintf2(0x20, 0x92, &gEngineDataVar_970, (s32)ctx->sp_lo, (s32)ctx->fp_lo);
    dbgPrintf1(0x20, 0x98, &gEngineDataVar_971, (s32)ctx->sr);

    level_ptr = levelGetLevel();
    if (dbgIsKseg0Ptr(level_ptr) != 0) {
        dbgPrintfLevelInfo(0x20, 0xA4, &gEngineDataVar_972, level_ptr);
    }

    player_ptr = dbgGetPlayerObject(0);
    if (dbgIsKseg0Ptr(player_ptr) != 0) {
        dbgPrintfPlayerPos(0x20, 0xAA, &gEngineDataVar_973, &player_ptr->pos);
    }

    if ((cpuTraceTrackBufStatus & JFG_DBG_TRACK_FLAG_0) != 0U) {
        dbgPrintf0(0x20, 0xB0, &gEngineDataVar_974);
    }
    if ((cpuTraceTrackBufStatus & JFG_DBG_TRACK_FLAG_1) != 0U) {
        dbgPrintf0(0x20, 0xB6, &gEngineDataVar_975);
    }
    if ((cpuTraceTrackBufStatus & JFG_DBG_TRACK_FLAG_2) != 0U) {
        dbgPrintf0(0x20, 0xBC, &gEngineDataVar_976);
    }
    if ((cpuTraceTrackBufStatus & JFG_DBG_TRACK_FLAG_3) != 0U) {
        dbgPrintf0(0x20, 0xC2, &gEngineDataVar_977);
    }
}
