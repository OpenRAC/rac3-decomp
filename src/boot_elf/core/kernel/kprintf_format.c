#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 120668.c's earlier functions */
typedef s32 (*Out_00120730)(s32, s32 *, s32);
extern s32 printf_float_exponent(Out_00120730 out, s32 a1, s32 *a2, double value);

/* localdecomp:start func_00120908 */
extern char kprintf_hex_digits_lower[];
extern char kprintf_hex_digits_upper[];

/* Small printf formatter that sends characters to a callback. Handles flags, width, precision
   and the o, x, X, d, i, u, e, f, s, c and p conversions, reading arguments from 8-byte slots.
   Writes a terminating zero and returns the number of characters written. */
s32 kprintf_format(Out_00120730 put_char, s32 cookie, s32 room, const char *format, char *args)
{
    char buf[32];
    char prefix[32];
    char *buf_end = &buf[31];
    s32 flags, width, prec, prefix_length;
    s32 written = 0;
    s32 len, i;
    s32 pad_char;
    u64 value;
    s64 signed_value;
    char *cp, *start, *digit_chars;
    float number;

    while (*format) {
        flags = 0;
        width = 0;
        prec = 0;
        prefix_length = 0;
        if (*format == '%') {
        reswitch:
            switch (*++format) {
            case '-':
                flags |= 1;
                goto reswitch;
            case '+':
                flags |= 2;
                goto reswitch;
            case '0':
                flags |= 4;
                goto reswitch;
            case '1': case '2': case '3': case '4': case '5':
            case '6': case '7': case '8': case '9':
                i = 0;
                do {
                    i = i * 10 + (*format - '0');
                    format++;
                } while (*format >= '0' && *format <= '9');
                width = i;
                if (*format == 0) goto next;
                format--;
                goto reswitch;
            case '.':
                format++;
                flags |= 0x20;
                if (*format == '*') {
                    i = (args += 8, *(s32 *)(args - 8));
                    prec = i >= -1 ? i : -1;
                    goto reswitch;
                }
                i = 0;
                if (*format >= '0' && *format <= '9') {
                    do {
                        i = i * 10 + (*format - '0');
                        format++;
                    } while (*format >= '0' && *format <= '9');
                }
                prec = i >= -1 ? i : -1;
                if (*format == 0) goto next;
                format--;
                goto reswitch;
            case ' ':
                flags |= 8;
                goto reswitch;
            case '#':
                flags |= 0x10;
                goto reswitch;
            case 'l':
                flags |= 0x40;
                goto reswitch;
            case 'h':
                flags |= 0x80;
                goto reswitch;
            case 'o':
                if (flags & 0x40) {
                    value = (args += 8, *(u64 *)(args - 8));
                } else if (flags & 0x80) {
                    value = (u16)(args += 8, *(u32 *)(args - 8));
                } else {
                    value = (args += 8, *(u32 *)(args - 8));
                }
                cp = buf_end;
                if (value == 0) {
                    if (!(flags & 0x20) || prec != 0) {
                        *cp-- = '0';
                    }
                } else {
                    do {
                        *cp-- = (value & 7) + '0';
                        value >>= 3;
                    } while (value);
                    if (flags & 0x10) {
                        *cp-- = '0';
                    }
                }
                start = cp + 1;
                len = buf_end - cp;
                break;
            case 'x':
                digit_chars = kprintf_hex_digits_lower;
                if (flags & 0x10) {
                    prefix[0] = '0';
                    prefix[1] = 'x';
                    prefix_length = 2;
                }
                goto hex;
            case 'X':
                digit_chars = kprintf_hex_digits_upper;
                if (flags & 0x10) {
                    prefix[0] = '0';
                    prefix[1] = 'X';
                    prefix_length = 2;
                }
            hex:
                if (flags & 0x40) {
                    value = (args += 8, *(u64 *)(args - 8));
                } else if (flags & 0x80) {
                    value = (u16)(args += 8, *(u32 *)(args - 8));
                } else {
                    value = (args += 8, *(u32 *)(args - 8));
                }
                cp = buf_end;
                if (value == 0) {
                    prefix_length = 0;
                    if (!(flags & 0x20) || prec != 0) {
                        *cp-- = '0';
                    }
                } else {
                    do {
                        *cp-- = digit_chars[(s32)(value & 0xF)];
                        value >>= 4;
                    } while (value);
                }
                start = cp + 1;
                len = buf_end - cp;
                break;
            case 'd':
            case 'i':
                if (flags & 0x40) {
                    signed_value = (args += 8, *(s64 *)(args - 8));
                } else if (flags & 0x80) {
                    signed_value = (s16)(args += 8, *(s32 *)(args - 8));
                } else {
                    signed_value = (args += 8, *(s32 *)(args - 8));
                }
                cp = buf_end;
                if (signed_value >= 0) {
                    if (flags & 2) {
                        prefix[0] = '+';
                        prefix_length = 1;
                    } else if (flags & 8) {
                        prefix[0] = ' ';
                        prefix_length = 1;
                    }
                } else {
                    prefix[0] = '-';
                    prefix_length = 1;
                }
                if (signed_value == 0) {
                    if (!(flags & 0x20) || prec != 0) {
                        *cp-- = '0';
                    }
                } else {
                    if (signed_value < 0) {
                        signed_value = -signed_value;
                    }
                    while (signed_value) {
                        *cp-- = signed_value % 10 + '0';
                        signed_value = signed_value / 10;
                    }
                }
                start = cp + 1;
                len = buf_end - cp;
                break;
            case 'u':
                if (flags & 0x40) {
                    value = (args += 8, *(u64 *)(args - 8));
                } else if (flags & 0x80) {
                    value = (u16)(args += 8, *(u32 *)(args - 8));
                } else {
                    value = (args += 8, *(u32 *)(args - 8));
                }
                cp = buf_end;
                if (value == 0) {
                    if (!(flags & 0x20) || prec != 0) {
                        *cp-- = '0';
                    }
                } else {
                    do {
                        *cp-- = value % 10 + '0';
                        value = value / 10;
                    } while (value);
                }
                start = cp + 1;
                len = buf_end - cp;
                break;
            case 'e':
            case 'f':
                number = (args += 8, *(double *)(args - 8));
                if (number == 0.0f) {
                    written += put_char(cookie, &room, '0');
                } else {
                    written += printf_float_exponent(put_char, cookie, &room, number);
                }
                goto next;
            case 's': {
                char *str = (args += 8, *(char **)(args - 8));

                if (str == 0) {
                    put_char(cookie, &room, '(');
                    put_char(cookie, &room, 'n');
                    put_char(cookie, &room, 'u');
                    put_char(cookie, &room, 'l');
                    put_char(cookie, &room, 'l');
                    put_char(cookie, &room, ')');
                    goto next;
                }
                cp = str;
                if (flags & 0x20) {
                    for (i = 0; i < prec && *cp++; i++) {
                    }
                    len = i;
                } else {
                    len = 0;
                    while (*cp) {
                        cp++;
                        len++;
                    }
                }
                start = str;
                break;
            }
            case 'c':
                cp = buf_end;
                value = (char)(args += 8, *(s32 *)(args - 8));
                flags |= 0x100;
                prec = 1;
                *cp-- = value;
                start = cp + 1;
                len = buf_end - cp;
                break;
            case 'p':
                value = (args += 8, *(u32 *)(args - 8));
                digit_chars = kprintf_hex_digits_lower;
                cp = buf_end;
                if (value == 0) {
                    if (!(flags & 0x20) || prec != 0) {
                        *cp-- = '0';
                    }
                } else {
                    do {
                        *cp-- = digit_chars[(s32)(value & 0xF)];
                        value >>= 4;
                    } while (value);
                }
                prefix[0] = '0';
                prefix[1] = 'x';
                start = cp + 1;
                len = buf_end - cp;
                prefix_length = 2;
                break;
            default:
                if (*format == 0) goto next;
                cp = buf_end;
                flags |= 0x100;
                prec = 1;
                *cp-- = *format;
                start = cp + 1;
                len = buf_end - cp;
                break;
            }

            if (len < prec) {
                prec -= len;
            } else {
                prec = 0;
            }
            width = width - len - prefix_length - prec;
            /* Digits are built backwards from the end of buf, so start and cp now bound the
               converted text. */
            cp = start + len;
            if (flags & 0x100) {
                pad_char = ((flags & 4) && width > 0) ? '0' : ' ';
            } else {
                pad_char = ((flags & 0x24) == 4 && width > 0) ? '0' : ' ';
            }
            if (flags & 1) {
                for (i = 0; i < prefix_length; i++) written += put_char(cookie, &room, prefix[i]);
                for (i = 0; i < prec; i++) written += put_char(cookie, &room, '0');
                while (start < cp) written += put_char(cookie, &room, *start++);
                for (i = 0; i < width; i++) written += put_char(cookie, &room, ' ');
            } else if (flags & 4) {
                if (pad_char == '0') {
                    for (i = 0; i < prefix_length; i++) written += put_char(cookie, &room, prefix[i]);
                    for (i = 0; i < width; i++) written += put_char(cookie, &room, pad_char);
                } else {
                    for (i = 0; i < width; i++) written += put_char(cookie, &room, pad_char);
                    for (i = 0; i < prefix_length; i++) written += put_char(cookie, &room, prefix[i]);
                }
                for (i = 0; i < prec; i++) written += put_char(cookie, &room, '0');
                while (start < cp) written += put_char(cookie, &room, *start++);
            } else {
                for (i = 0; i < width; i++) written += put_char(cookie, &room, pad_char);
                for (i = 0; i < prefix_length; i++) written += put_char(cookie, &room, prefix[i]);
                for (i = 0; i < prec; i++) written += put_char(cookie, &room, '0');
                while (start < cp) written += put_char(cookie, &room, *start++);
            }
        } else if (*format != 0) {
            written += put_char(cookie, &room, *format);
        }
    next:
        if (*format) format++;
    }
    put_char(cookie, &room, 0);
    return written;
}
/* localdecomp:end func_00120908 */
