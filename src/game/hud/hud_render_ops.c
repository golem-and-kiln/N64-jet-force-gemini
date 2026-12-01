/* Formatted string output helpers and conversion-specifier tail handler for vsprintf. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b12.h"

static void jfgPrintfEmitChar(JfgPrintfCtx *ctx, u8 ch) {
    *ctx->dst++ = ch;
    ctx->written_len++;
}

static void jfgPrintfEmitRepeat(JfgPrintfCtx *ctx, u8 ch, s32 count) {
    while (count > 0) {
        jfgPrintfEmitChar(ctx, ch);
        count--;
    }
}

static void jfgPrintfEmitSign(JfgPrintfCtx *ctx, s32 is_neg) {
    if (is_neg != 0) {
        jfgPrintfEmitChar(ctx, '-');
    } else if (ctx->force_sign != 0) {
        jfgPrintfEmitChar(ctx, '+');
    } else if (ctx->space_sign != 0) {
        jfgPrintfEmitChar(ctx, ' ');
    }
}

static BytePtr jfgFormatU64Digits(u64 value, BytePtr buf_end, s32 base, s32 uppercase) {
    static const u8 sHexDigitsUpper[] = "0123456789ABCDEF";
    static const u8 sHexDigitsLower[] = "0123456789abcdef";
    const u8 *digits = (uppercase != 0) ? sHexDigitsUpper : sHexDigitsLower;
    BytePtr cursor = buf_end;
    u64 ubase = (u64)(u32)base;

    while (value != 0ULL) {
        cursor--;
        *cursor = digits[value % ubase];
        value /= ubase;
    }
    return cursor;
}

static void jfgFormatIntegerTail(
    JfgPrintfCtx *ctx,
    BytePtr digits_start,
    BytePtr digits_end,
    s32 pad_width,
    s32 base
) {
    if ((ctx->alt_form != 0) && (base == 16)) {
        jfgPrintfEmitChar(ctx, '0');
        jfgPrintfEmitChar(ctx, ctx->spec_char);
    }

    if ((ctx->left_align == 0) && (ctx->pad_char == '0')) {
        jfgPrintfEmitRepeat(ctx, '0', pad_width);
    }

    while (digits_start < digits_end) {
        jfgPrintfEmitChar(ctx, *digits_start++);
    }

    if (ctx->left_align != 0) {
        jfgPrintfEmitRepeat(ctx, ' ', pad_width);
    }
}

static void jfgFormatIntegerValue(
    JfgPrintfCtx *ctx,
    u64 value,
    s32 is_neg,
    s32 base,
    s32 uppercase
) {
    u8 digit_buf[JFG_PRINTF_DIGIT_BUF_SIZE];
    BytePtr buf_end = &digit_buf[JFG_PRINTF_DIGIT_BUF_SIZE];
    BytePtr digits_start;
    s32 digit_count;
    s32 rem_width;
    s32 rem_prec;
    s32 precision = ctx->precision;

    if (gEngineDataVar_395 != 0) {
        jfgPrintfEmitChar(ctx, JFG_PRINTF_SPACE_START);
    }

    if (precision >= 0) {
        ctx->pad_char = ' ';
    } else {
        precision = 1;
    }

    digits_start = jfgFormatU64Digits(value, buf_end, base, uppercase);
    digit_count = (s32)(buf_end - digits_start);
    rem_width = ctx->width - digit_count;
    rem_prec = precision - digit_count;

    if ((ctx->alt_form != 0) && (base == 8) && (rem_prec <= 0)) {
        digits_start--;
        *digits_start = '0';
        rem_width--;
    }

    if (rem_prec > 0) {
        rem_width -= rem_prec;
        while (rem_prec > 0) {
            digits_start--;
            *digits_start = '0';
            rem_prec--;
        }
    }

    if ((ctx->alt_form != 0) && (base == 16)) {
        rem_width -= 2;
    }

    if ((is_neg != 0) || (ctx->force_sign != 0) || (ctx->space_sign != 0)) {
        rem_width--;
    }

    if ((ctx->left_align == 0) && (ctx->pad_char == ' ')) {
        jfgPrintfEmitRepeat(ctx, ' ', rem_width);
    }

    jfgPrintfEmitSign(ctx, is_neg);
    jfgFormatIntegerTail(ctx, digits_start, buf_end, rem_width, base);
}

static void jfgFormatIntegerArg(JfgPrintfCtx *ctx, s32 is_signed, s32 base, s32 uppercase) {
    u64 uval = 0ULL;
    s32 is_neg = 0;

    if (is_signed != 0) {
        s64 sval;

        if (ctx->len_long_long != 0) {
            sval = (s64)jfgPrintfReadU64(&ctx->arg_cursor);
        } else if (ctx->len_long != 0) {
            sval = (s64)jfgPrintfReadS32(&ctx->arg_cursor);
        } else if (ctx->len_short != 0) {
            sval = (s64)(s16)jfgPrintfReadS32(&ctx->arg_cursor);
        } else {
            sval = (s64)jfgPrintfReadS32(&ctx->arg_cursor);
        }

        if (sval < 0) {
            is_neg = 1;
            uval = (u64)0ULL - (u64)sval;
        } else {
            uval = (u64)sval;
        }
    } else {
        ctx->force_sign = 0;
        ctx->space_sign = 0;

        if (ctx->len_long_long != 0) {
            uval = jfgPrintfReadU64(&ctx->arg_cursor);
        } else if (ctx->len_long != 0) {
            uval = (u64)jfgPrintfReadU32(&ctx->arg_cursor);
        } else if (ctx->len_short != 0) {
            uval = (u64)(u16)jfgPrintfReadU32(&ctx->arg_cursor);
        } else {
            uval = (u64)jfgPrintfReadU32(&ctx->arg_cursor);
        }
    }

    jfgFormatIntegerValue(ctx, uval, is_neg, base, uppercase);
}

static void jfgFormatSciFloat(JfgPrintfCtx *ctx) {
    OpaquePtr val_ptr_raw;
    const f32 *val_ptr;
    f32 val;
    s32 precision = (ctx->precision < 0) ? JFG_PRINTF_DEFAULT_PREC : ctx->precision;
    s32 has_frac = (precision > 0) ? 1 : 0;
    s32 is_neg = 0;
    s32 exponent = 0;
    f32 scale = 1.0f;
    f32 half_ulp;
    f32 next_scale;
    s32 exp_3digits;
    s32 has_sign_char;
    s32 has_dot;
    s32 min_field_len;
    s32 width = ctx->width;
    u8 lead_digit;
    s32 i;

    if (gEngineDataVar_395 != 0) {
        jfgPrintfEmitChar(ctx, JFG_PRINTF_SPACE_START);
    }

    val_ptr_raw = jfgPrintfReadPtr(&ctx->arg_cursor);
    val_ptr = val_ptr_raw;
    val = *val_ptr;

    if (jfgPrintfFloatIsNegative(val) != 0) {
        is_neg = 1;
        val = -val;
    }

    if (val == 0.0f) {
        exponent = 0;
        scale = 1.0f;
    } else if (val < 1.0f) {
        exponent = 0;
        scale = 1.0f;
        do {
            scale /= 10.0f;
            exponent--;
        } while (val < scale);
    } else {
        exponent = 0;
        scale = 1.0f;
        if (val >= 10.0f) {
            f32 probe = 10.0f;
            do {
                scale = probe;
                probe *= 10.0f;
                exponent++;
            } while (probe <= val);
        }
    }

    half_ulp = scale * 0.5f;
    if (has_frac != 0) {
        for (i = 0; i < precision; i++) {
            half_ulp /= 10.0f;
        }
    }

    next_scale = scale * 10.0f;
    val += half_ulp;
    if (next_scale <= val) {
        scale = next_scale;
        exponent++;
    }

    exp_3digits = (exponent >= 100) ? 1 : 0;
    has_sign_char = ((is_neg != 0) || (ctx->force_sign != 0) || (ctx->space_sign != 0)) ? 1 : 0;
    has_dot = ((has_frac != 0) || (ctx->alt_form != 0)) ? 1 : 0;
    min_field_len = has_dot + has_sign_char + precision + exp_3digits + 5;

    if ((ctx->left_align == 0) && (ctx->pad_char == ' ')) {
        jfgPrintfEmitRepeat(ctx, ctx->pad_char, width - min_field_len);
        if (min_field_len < width) {
            width = min_field_len;
        }
    }

    jfgPrintfEmitSign(ctx, is_neg);

    if ((ctx->left_align == 0) && (ctx->pad_char == '0')) {
        jfgPrintfEmitRepeat(ctx, ctx->pad_char, width - min_field_len);
        if (min_field_len < width) {
            width = min_field_len;
        }
    }

    lead_digit = '0';
    while (scale <= val) {
        lead_digit++;
        val -= scale;
    }
    jfgPrintfEmitChar(ctx, lead_digit);
    scale /= 10.0f;

    if ((has_frac != 0) || (ctx->alt_form != 0)) {
        jfgPrintfEmitChar(ctx, '.');
    }

    if (has_frac != 0) {
        while (precision > 0) {
            u8 frac_digit = '0';

            precision--;
            while (scale <= val) {
                frac_digit++;
                val -= scale;
            }
            jfgPrintfEmitChar(ctx, frac_digit);
            scale /= 10.0f;
        }
    }

    jfgPrintfEmitChar(ctx, ctx->spec_char);
    if (exponent < 0) {
        exponent = -exponent;
        jfgPrintfEmitChar(ctx, '-');
        exp_3digits = (exponent >= 100) ? 1 : 0;
    } else {
        jfgPrintfEmitChar(ctx, '+');
    }

    if (exp_3digits != 0) {
        jfgPrintfEmitChar(ctx, (u8)((exponent / 100) + '0'));
    }
    jfgPrintfEmitChar(ctx, (u8)(((exponent / 10) % 10) + '0'));
    jfgPrintfEmitChar(ctx, (u8)((exponent % 10) + '0'));

    if (ctx->left_align != 0) {
        jfgPrintfEmitRepeat(ctx, ' ', width - min_field_len);
    }

    ctx->last_exp_scale = scale;
    ctx->last_exponent = exponent;
}

static void jfgFormatFixedFloat(JfgPrintfCtx *ctx) {
    OpaquePtr val_ptr_raw;
    const f32 *val_ptr;
    f32 val;
    f32 round_scale = 1.0f;
    f32 scale = 1.0f;
    f32 pow10_next = 10.0f;
    s32 precision = (ctx->precision < 0) ? JFG_PRINTF_DEFAULT_PREC : ctx->precision;
    s32 has_frac = (precision > 0) ? 1 : 0;
    s32 is_neg = 0;
    s32 int_digits = 1;
    s32 has_sign_char;
    s32 has_dot;
    s32 min_field_len;
    s32 width = ctx->width;
    s32 i;

    if (gEngineDataVar_395 != 0) {
        jfgPrintfEmitChar(ctx, JFG_PRINTF_SPACE_START);
    }

    if (has_frac != 0) {
        for (i = 0; i < precision; i++) {
            round_scale /= 10.0f;
        }
    }

    val_ptr_raw = jfgPrintfReadPtr(&ctx->arg_cursor);
    val_ptr = val_ptr_raw;
    val = *val_ptr;

    if (val < 0.0f) {
        is_neg = 1;
        val = -val;
    }

    val += round_scale * 0.5f;
    if (val >= 10.0f) {
        do {
            scale = pow10_next;
            pow10_next *= 10.0f;
            int_digits++;
        } while (pow10_next <= val);
    }

    has_sign_char = ((is_neg != 0) || (ctx->force_sign != 0) || (ctx->space_sign != 0)) ? 1 : 0;
    has_dot = ((has_frac != 0) || (ctx->alt_form != 0)) ? 1 : 0;
    min_field_len = has_dot + has_sign_char + int_digits + precision;

    if ((ctx->left_align == 0) && (ctx->pad_char == ' ')) {
        jfgPrintfEmitRepeat(ctx, ctx->pad_char, width - min_field_len);
        if (min_field_len < width) {
            width = min_field_len;
        }
    }

    jfgPrintfEmitSign(ctx, is_neg);

    if ((ctx->left_align == 0) && (ctx->pad_char == '0')) {
        jfgPrintfEmitRepeat(ctx, ctx->pad_char, width - min_field_len);
        if (min_field_len < width) {
            width = min_field_len;
        }
    }

    do {
        u8 digit = '0';

        while (scale <= val) {
            val -= scale;
            digit++;
        }
        scale /= 10.0f;
        jfgPrintfEmitChar(ctx, digit);
    } while (scale >= 1.0f);

    if ((has_frac != 0) || (ctx->alt_form != 0)) {
        jfgPrintfEmitChar(ctx, '.');
    }

    if (has_frac != 0) {
        while (precision > 0) {
            u8 frac_digit = '0';

            while (scale <= val) {
                val -= scale;
                frac_digit++;
            }
            precision--;
            jfgPrintfEmitChar(ctx, frac_digit);
            scale /= 10.0f;
        }
    }

    if (ctx->left_align != 0) {
        jfgPrintfEmitRepeat(ctx, ' ', width - min_field_len);
    }
}

static void jfgFormatCharArg(JfgPrintfCtx *ctx) {
    u8 ch = (u8)(s8)jfgPrintfReadS32(&ctx->arg_cursor);
    s32 pad_count = ctx->width - 1;

    if (ctx->left_align == 0) {
        jfgPrintfEmitRepeat(ctx, ctx->pad_char, pad_count);
    }
    jfgPrintfEmitChar(ctx, ch);
    if (ctx->left_align != 0) {
        jfgPrintfEmitRepeat(ctx, ' ', pad_count);
    }
}

static void jfgFormatStringArg(JfgPrintfCtx *ctx) {
    BytePtr str = jfgPrintfReadPtr(&ctx->arg_cursor);
    s32 len;
    s32 pad_count;
    s32 i;

    if (str == NULL) {
        if ((ctx->precision == -1) || (ctx->precision >= JFG_PRINTF_NULL_STR_LEN)) {
            str = &gEngineDataVar_844;
            len = JFG_PRINTF_NULL_STR_LEN;
        } else {
            str = &gEngineDataVar_843;
            len = 0;
        }
    } else {
        OpaquePtr str_raw = str;
        len = (s32)strlen(str_raw);
    }

    if ((ctx->precision != -1) && (ctx->precision < len)) {
        len = ctx->precision;
    }

    pad_count = ctx->width - len;
    if (ctx->left_align == 0) {
        jfgPrintfEmitRepeat(ctx, ' ', pad_count);
    }
    for (i = 0; i < len; i++) {
        jfgPrintfEmitChar(ctx, str[i]);
    }
    if (ctx->left_align != 0) {
        jfgPrintfEmitRepeat(ctx, ' ', pad_count);
    }
}

static void jfgFormatPointerArg(JfgPrintfCtx *ctx) {
    u32 ptr_val = jfgPrintfReadU32(&ctx->arg_cursor);

    if (ptr_val != 0U) {
        ctx->alt_form = 1;
        ctx->spec_char = 'x';
        jfgFormatIntegerValue(ctx, (u64)ptr_val, 0, 16, 0);
        return;
    }

    {
        s32 pad_count = ctx->width - 5;
        BytePtr nil_str = &gEngineDataVar_845;

        if (ctx->left_align == 0) {
            jfgPrintfEmitRepeat(ctx, ' ', pad_count);
        }
        while (*nil_str != '\0') {
            jfgPrintfEmitChar(ctx, *nil_str++);
        }
        if (ctx->left_align != 0) {
            jfgPrintfEmitRepeat(ctx, ' ', pad_count);
        }
    }
}

static void jfgStoreWrittenCount(JfgPrintfCtx *ctx) {
    OpaquePtr out_raw = jfgPrintfReadPtr(&ctx->arg_cursor);

    if (ctx->len_long_long != 0) {
        s32 *out_words = out_raw;
        out_words[0] = (ctx->written_len < 0) ? -1 : 0;
        out_words[1] = ctx->written_len;
    } else if ((ctx->len_long != 0) || (ctx->len_short == 0)) {
        s32 *out_s32 = out_raw;
        *out_s32 = ctx->written_len;
    } else {
        s16 *out_s16 = out_raw;
        *out_s16 = (s16)ctx->written_len;
    }
}

static void jfgDispatchSpec(JfgPrintfCtx *ctx) {
    switch (ctx->spec_char) {
        case 'd':
        case 'i':
            jfgFormatIntegerArg(ctx, 1, 10, 0);
            break;
        case 'u':
            jfgFormatIntegerArg(ctx, 0, 10, 0);
            break;
        case 'o':
            jfgFormatIntegerArg(ctx, 0, 8, 0);
            break;
        case 'X':
            jfgFormatIntegerArg(ctx, 0, 16, 1);
            break;
        case 'x':
            jfgFormatIntegerArg(ctx, 0, 16, 0);
            break;
        case 'E':
        case 'e':
            jfgFormatSciFloat(ctx);
            break;
        case 'f':
            jfgFormatFixedFloat(ctx);
            break;
        case 'c':
            jfgFormatCharArg(ctx);
            break;
        case 's':
            jfgFormatStringArg(ctx);
            break;
        case 'p':
            jfgFormatPointerArg(ctx);
            break;
        case 'n':
            jfgStoreWrittenCount(ctx);
            break;
        default:
            break;
    }
}

static void jfgParseAndFormat(JfgPrintfCtx *ctx) {
    while (*ctx->fmt != '\0') {
        u8 ch = *ctx->fmt;

        if (ch != '%') {
            jfgPrintfEmitChar(ctx, ch);
            ctx->fmt++;
            continue;
        }

        ctx->fmt++;
        if (*ctx->fmt == '%') {
            jfgPrintfEmitChar(ctx, '%');
            ctx->fmt++;
            continue;
        }

        ctx->alt_form = 0;
        ctx->left_align = 0;
        ctx->force_sign = 0;
        ctx->space_sign = 0;
        ctx->pad_char = ' ';
        ctx->width = 0;
        ctx->precision = -1;
        ctx->len_long_long = 0;
        ctx->len_long = 0;
        ctx->len_short = 0;

        while ((*ctx->fmt == ' ') || (*ctx->fmt == '+') || (*ctx->fmt == '-') ||
               (*ctx->fmt == '#') || (*ctx->fmt == '0')) {
            u8 flag = *ctx->fmt++;
            if (flag == ' ') {
                ctx->space_sign = 1;
            } else if (flag == '+') {
                ctx->force_sign = 1;
            } else if (flag == '-') {
                ctx->left_align = 1;
            } else if (flag == '#') {
                ctx->alt_form = 1;
            } else if (flag == '0') {
                ctx->pad_char = '0';
            }
        }

        if (ctx->left_align != 0) {
            ctx->pad_char = ' ';
        }

        if (*ctx->fmt == '*') {
            ctx->width = jfgPrintfReadS32(&ctx->arg_cursor);
            ctx->fmt++;
            if (ctx->width < 0) {
                ctx->width = -ctx->width;
                ctx->left_align = 1;
            }
        } else {
            while ((*ctx->fmt >= '0') && (*ctx->fmt <= '9')) {
                ctx->width = (ctx->width * 10) + (s32)(*ctx->fmt - '0');
                ctx->fmt++;
            }
        }

        if (*ctx->fmt == '.') {
            ctx->fmt++;
            if (*ctx->fmt == '*') {
                ctx->precision = jfgPrintfReadS32(&ctx->arg_cursor);
                ctx->fmt++;
                if (ctx->precision < 0) {
                    ctx->precision = -1;
                }
            } else if ((*ctx->fmt >= '0') && (*ctx->fmt <= '9')) {
                ctx->precision = 0;
                while ((*ctx->fmt >= '0') && (*ctx->fmt <= '9')) {
                    ctx->precision = (ctx->precision * 10) + (s32)(*ctx->fmt - '0');
                    ctx->fmt++;
                }
            }
        }

        while ((*ctx->fmt == 'h') || (*ctx->fmt == 'l') || (*ctx->fmt == 'L') ||
               (*ctx->fmt == 'Z') || (*ctx->fmt == 'q')) {
            u8 mod = *ctx->fmt++;
            if (mod == 'h') {
                ctx->len_short = 1;
            } else if (mod == 'l') {
                if (ctx->len_long == 0) {
                    ctx->len_long = 1;
                } else {
                    ctx->len_long_long = 1;
                }
            } else if (mod == 'Z') {
                ctx->len_long = 1;
            } else {
                ctx->len_long_long = 1;
            }
        }

        if (*ctx->fmt == '\0') {
            break;
        }
        ctx->spec_char = *ctx->fmt++;
        jfgDispatchSpec(ctx);

        if (gEngineDataVar_395 != 0) {
            jfgPrintfEmitChar(ctx, JFG_PRINTF_SPACE_END);
        }
    }
}

void vsprintfStepTail(BytePtr out_buf, BytePtr fmt, s32 *args, JfgVsprintfState *st) {
    JfgPrintfCtx ctx = {0};

    ctx.dst = out_buf;
    ctx.fmt = fmt;
    ctx.arg_cursor = args;
    ctx.pad_char = ' ';
    ctx.precision = -1;

    if (st != NULL) {
        if (st->loc_s0 != NULL) {
            ctx.dst = st->loc_s0;
        }
        if (st->loc_t3 != NULL) {
            ctx.fmt = st->loc_t3;
        }
        ctx.written_len = st->loc_t1;
        ctx.width = st->loc_t0;
        ctx.precision = st->loc_t2;
        ctx.left_align = st->loc_s7;
        ctx.force_sign = st->loc_s5;
        ctx.space_sign = st->loc_s6;
        ctx.alt_form = st->loc_fp;
        ctx.pad_char = (st->loc_t4 != 0U) ? st->loc_t4 : (u8)' ';
        ctx.len_long_long = st->loc_a0;
        ctx.len_long = st->loc_a1;
        ctx.len_short = st->loc_a2;
        ctx.spec_char = st->stk_17A;
        ctx.last_exp_scale = st->loc_f16;
        ctx.last_exponent = st->loc_s4;
    }

    if (ctx.dst == NULL) {
        return;
    }

    if (ctx.spec_char != 0U) {
        if ((ctx.spec_char == 'e') || (ctx.spec_char == 'E') ||
            (ctx.spec_char == 'f') || (ctx.spec_char == 'c') ||
            (ctx.spec_char == 's') || (ctx.spec_char == 'p') ||
            (ctx.spec_char == 'n')) {
            jfgDispatchSpec(&ctx);
        }
        if (gEngineDataVar_395 != 0) {
            jfgPrintfEmitChar(&ctx, JFG_PRINTF_SPACE_END);
        }
    }

    if ((ctx.fmt != NULL) && (*ctx.fmt != '\0')) {
        jfgParseAndFormat(&ctx);
    }

    *ctx.dst = '\0';

    if (st != NULL) {
        st->loc_s0 = ctx.dst;
        st->loc_t3 = ctx.fmt;
        st->loc_t1 = ctx.written_len;
        st->loc_f16 = ctx.last_exp_scale;
        st->loc_s4 = ctx.last_exponent;
        st->stk_CC = ctx.last_exp_scale;
        st->stk_BC = ctx.last_exponent;
        st->flow_ret_val = ctx.written_len;
        st->flow_did_ret = 1;
    }
}
