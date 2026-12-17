#ifndef SUBSYSTEMS_WAVE3B_MENU_RENDER_B04_H
#define SUBSYSTEMS_WAVE3B_MENU_RENDER_B04_H

#include <stddef.h>
#include <stdint.h>
#include "common.h"
#include "game_api.h"

/* Subtitle system constants (ROM sections, font window, timing, and buffer sizes). */
#define JFG_SUBTITLE_ROM_TEXT_FILE       4U
#define JFG_SUBTITLE_ROM_INDEX_FILE      5U
#define JFG_SUBTITLE_FONT_WINDOW_ID      6
#define JFG_SUBTITLE_ALLOC_BYTES         0x790
#define JFG_SUBTITLE_BUFFER_STRIDE       0x3C0
#define JFG_SUBTITLE_ALLOC_TAG           0x00FF00FF
#define JFG_SUBTITLE_FADE_SPEED          0x20
#define JFG_SUBTITLE_MAX_ALPHA           0x100
#define JFG_SUBTITLE_MAX_LINES           2
#define JFG_SUBTITLE_LINE_HEIGHT         14
#define JFG_SUBTITLE_TIME_SCALE          6
#define JFG_SUBTITLE_WIN_LEFT            0x20
#define JFG_SUBTITLE_WIN_RIGHT           0x120
#define JFG_SUBTITLE_WIN_TOP_NTSC        0xE0
#define JFG_SUBTITLE_WIN_BOTTOM_NTSC     0xF8
#define JFG_SUBTITLE_WIN_TOP_PAL         0xCA
#define JFG_SUBTITLE_WIN_BOTTOM_PAL      0xDE
#define JFG_SUBTITLE_BG_ALPHA_NUM        0x64
#define JFG_SUBTITLE_MARGIN_X            8
#define JFG_SUBTITLE_ALIGN_RIGHT         1U
#define JFG_SUBTITLE_ALIGN_CENTER        4U
#define JFG_SUBTITLE_CTRL_NEWLINE        0x0AU
#define JFG_SUBTITLE_CTRL_PAGE_BREAK     0x0CU
#define JFG_SUBTITLE_ROM_OFFSET_MASK     0x00FFFFFFU
#define JFG_SUBTITLE_LANG_BASE_1         0x2F
#define JFG_SUBTITLE_LANG_BASE_2         0x30
#define JFG_SUBTITLE_LANG_BASE_3         0x31
#define JFG_SUBTITLE_LANG_BASE_4         0x32

/* Refraction framebuffer assembly constants (320x240 RGBA5551). */
#define JFG_REFRACT_BUFFER_BYTES         0x25800
#define JFG_REFRACT_BUFFER_WORDS         (JFG_REFRACT_BUFFER_BYTES / 4)
#define JFG_REFRACT_SCREEN_WIDTH         320
#define JFG_REFRACT_OFFSET_BIAS          16
#define JFG_REFRACT_DY_MASK              0x1FU
#define JFG_REFRACT_TINT_MASK            0x7C0U

/* Bitstream and menu command stream constants. */
#define JFG_BITSTREAM_INIT_MASK          0x80U
#define JFG_MENU_CMD_OPCODE_END          0x7F
#define JFG_MENU_CMD_MAX_STEPS           0x2001

/* Subtitle line header followed inline by NUL-terminated text at offset +0x08. */
typedef struct JfgSubtitleLine {
    u8 slot_id;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 font_id;
    u8 align;
    u8 duration;
    u8 text[1];
} JfgSubtitleLine;

STATIC_ASSERT(offsetof(JfgSubtitleLine, font_id) == 0x05, "JfgSubtitleLine.font_id offset mismatch");
STATIC_ASSERT(offsetof(JfgSubtitleLine, align) == 0x06, "JfgSubtitleLine.align offset mismatch");
STATIC_ASSERT(offsetof(JfgSubtitleLine, duration) == 0x07, "JfgSubtitleLine.duration offset mismatch");
STATIC_ASSERT(offsetof(JfgSubtitleLine, text) == 0x08, "JfgSubtitleLine.text offset mismatch");

/* Packed 32-bit word of two 16-bit refraction entries. */
typedef union JfgRefractWord {
    u32 word;
    s16 half[2];
} JfgRefractWord;

STATIC_ASSERT(sizeof(JfgRefractWord) == 4, "JfgRefractWord must be 4 bytes");

/* Menu command header read by menu_helper_8 and menu_helper_9. */
typedef struct JfgMenuCmd {
    u16 header_word;
    u16 cmd_info;
} JfgMenuCmd;

STATIC_ASSERT(offsetof(JfgMenuCmd, cmd_info) == 0x02, "JfgMenuCmd.cmd_info offset mismatch");

static inline void menuFontWindowAddStringXY(
    s32 window_id,
    s32 x,
    s32 y,
    OpaquePtr text_ptr,
    s32 number,
    s32 flags
) {
    /* TODO: binary passes char* in $a3; game_api.h types parameter 4 as s32. */
    fontWindowAddStringXY(window_id, x, y, (s32)(intptr_t)text_ptr, number, flags);
}

static inline void menuPiRomLoadSection(u32 file_id, OpaquePtr dst_buf, u32 section_offset, u32 size_bytes) {
    /* TODO: binary passes (file_id, dst_buf, section_offset, size); game_api.h types piRomLoadSection(u32, s32, u32 *). */
    (void)size_bytes;
    piRomLoadSection(file_id, (s32)(intptr_t)dst_buf, (u32 *)(uintptr_t)section_offset);
}

static inline void menuBitStreamSaveOutputPtr(BytePtr *cursor_ptr) {
    gEngineStateVar_578 = (u32)(uintptr_t)cursor_ptr;
}

static inline BytePtr *menuBitStreamLoadOutputPtr(void) {
    return (BytePtr *)(uintptr_t)gEngineStateVar_578;
}

static inline JfgMenuCmd *menuGetCmdStreamStart(void) {
    return (JfgMenuCmd *)(uintptr_t)gEngineDataVar_501;
}

static inline void menuSetCmdStream(OpaquePtr stream_ptr) {
    gEngineDataVar_501 = (u32)(uintptr_t)stream_ptr;
    gEngineDataVar_502 = (u16 *)stream_ptr;
}

static inline OpaquePtr refractGetActiveBuffer(void) {
    const u32 *buffers = (const u32 *)&refractBuffers;
    return (OpaquePtr)(uintptr_t)buffers[refractWhichBuffer];
}

static inline JfgMenuCmd *menuAdvanceCmd(JfgMenuCmd *cmd, s32 byte_step) {
    return (JfgMenuCmd *)((u8 *)cmd + byte_step);
}

#endif /* SUBSYSTEMS_WAVE3B_MENU_RENDER_B04_H */
