#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
typedef s32 (*Out_127BC0)(s32, s32 *, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start debug_vformat */
extern s32 debug_format_float(Out_127BC0 out, s32 a1, s32 *a2, double value);
extern char mp_debug_lower_hex[];
extern char mp_debug_upper_hex[];

/* debug_vformat: Decode format and arguments for the debug console or a bounded buffer. Pass
 * characters to emit with cookie and remaining space. Send a final NUL and return the
 * preceding output count. */
s32 debug_vformat(Out_127BC0 emit, s32 cookie, s32 remaining, const char *format, char *arguments)
{
    char buffer[32];
    char prefix[32];
    char *end = &buffer[31];
    s32 flags, width, precision, prefixLength;
    s32 count = 0;
    s32 length, index;
    s32 padding;
    u64 magnitude;
    s64 signedValue;
    char *cursor, *start, *digitTable;
    float number;

    while (*format) {
        flags = 0;
        width = 0;
        precision = 0;
        prefixLength = 0;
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
                index = 0;
                do {
                    index = index * 10 + (*format - '0');
                    format++;
                } while (*format >= '0' && *format <= '9');
                width = index;
                if (*format == 0) goto next;
                format--;
                goto reswitch;
            case '.':
                format++;
                flags |= 0x20;
                if (*format == '*') {
                    index = (arguments += 8, *(s32 *)(arguments - 8));
                    precision = index >= -1 ? index : -1;
                    goto reswitch;
                }
                index = 0;
                if (*format >= '0' && *format <= '9') {
                    do {
                        index = index * 10 + (*format - '0');
                        format++;
                    } while (*format >= '0' && *format <= '9');
                }
                precision = index >= -1 ? index : -1;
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
                    magnitude = (arguments += 8, *(u64 *)(arguments - 8));
                } else if (flags & 0x80) {
                    magnitude = (u16)(arguments += 8, *(u32 *)(arguments - 8));
                } else {
                    magnitude = (arguments += 8, *(u32 *)(arguments - 8));
                }
                cursor = end;
                if (magnitude == 0) {
                    if (!(flags & 0x20) || precision != 0) {
                        *cursor-- = '0';
                    }
                } else {
                    do {
                        *cursor-- = (magnitude & 7) + '0';
                        magnitude >>= 3;
                    } while (magnitude);
                    if (flags & 0x10) {
                        *cursor-- = '0';
                    }
                }
                start = cursor + 1;
                length = end - cursor;
                break;
            /* Select lowercase digits before sharing the hexadecimal conversion. */
            case 'x':
                digitTable = mp_debug_lower_hex;
                if (flags & 0x10) {
                    prefix[0] = '0';
                    prefix[1] = 'x';
                    prefixLength = 2;
                }
                goto hex;
            case 'X':
                digitTable = mp_debug_upper_hex;
                if (flags & 0x10) {
                    prefix[0] = '0';
                    prefix[1] = 'X';
                    prefixLength = 2;
                }
            hex:
                if (flags & 0x40) {
                    magnitude = (arguments += 8, *(u64 *)(arguments - 8));
                } else if (flags & 0x80) {
                    magnitude = (u16)(arguments += 8, *(u32 *)(arguments - 8));
                } else {
                    magnitude = (arguments += 8, *(u32 *)(arguments - 8));
                }
                cursor = end;
                if (magnitude == 0) {
                    prefixLength = 0;
                    if (!(flags & 0x20) || precision != 0) {
                        *cursor-- = '0';
                    }
                } else {
                    do {
                        *cursor-- = digitTable[(s32)(magnitude & 0xF)];
                        magnitude >>= 4;
                    } while (magnitude);
                }
                start = cursor + 1;
                length = end - cursor;
                break;
            case 'd':
            case 'i':
                if (flags & 0x40) {
                    signedValue = (arguments += 8, *(s64 *)(arguments - 8));
                } else if (flags & 0x80) {
                    signedValue = (s16)(arguments += 8, *(s32 *)(arguments - 8));
                } else {
                    signedValue = (arguments += 8, *(s32 *)(arguments - 8));
                }
                cursor = end;
                if (signedValue >= 0) {
                    if (flags & 2) {
                        prefix[0] = '+';
                        prefixLength = 1;
                    } else if (flags & 8) {
                        prefix[0] = ' ';
                        prefixLength = 1;
                    }
                } else {
                    prefix[0] = '-';
                    prefixLength = 1;
                }
                if (signedValue == 0) {
                    if (!(flags & 0x20) || precision != 0) {
                        *cursor-- = '0';
                    }
                } else {
                    if (signedValue < 0) {
                        signedValue = -signedValue;
                    }
                    while (signedValue) {
                        *cursor-- = signedValue % 10 + '0';
                        signedValue = signedValue / 10;
                    }
                }
                start = cursor + 1;
                length = end - cursor;
                break;
            case 'u':
                if (flags & 0x40) {
                    magnitude = (arguments += 8, *(u64 *)(arguments - 8));
                } else if (flags & 0x80) {
                    magnitude = (u16)(arguments += 8, *(u32 *)(arguments - 8));
                } else {
                    magnitude = (arguments += 8, *(u32 *)(arguments - 8));
                }
                cursor = end;
                if (magnitude == 0) {
                    if (!(flags & 0x20) || precision != 0) {
                        *cursor-- = '0';
                    }
                } else {
                    do {
                        *cursor-- = magnitude % 10 + '0';
                        magnitude = magnitude / 10;
                    } while (magnitude);
                }
                start = cursor + 1;
                length = end - cursor;
                break;
            case 'e':
            case 'f':
                number = (arguments += 8, *(double *)(arguments - 8));
                if (number == 0.0f) {
                    count += emit(cookie, &remaining, '0');
                } else {
                    count += debug_format_float(emit, cookie, &remaining, number);
                }
                goto next;
            case 's': {
                char *string = (arguments += 8, *(char **)(arguments - 8));

                if (string == 0) {
                    emit(cookie, &remaining, '(');
                    emit(cookie, &remaining, 'n');
                    emit(cookie, &remaining, 'u');
                    emit(cookie, &remaining, 'l');
                    emit(cookie, &remaining, 'l');
                    emit(cookie, &remaining, ')');
                    goto next;
                }
                cursor = string;
                if (flags & 0x20) {
                    for (index = 0; index < precision && *cursor++; index++) {
                    }
                    length = index;
                } else {
                    length = 0;
                    while (*cursor) {
                        cursor++;
                        length++;
                    }
                }
                start = string;
                break;
            }
            case 'c':
                cursor = end;
                magnitude = (char)(arguments += 8, *(s32 *)(arguments - 8));
                flags |= 0x100;
                precision = 1;
                *cursor-- = magnitude;
                start = cursor + 1;
                length = end - cursor;
                break;
            case 'p':
                magnitude = (arguments += 8, *(u32 *)(arguments - 8));
                digitTable = mp_debug_lower_hex;
                cursor = end;
                if (magnitude == 0) {
                    if (!(flags & 0x20) || precision != 0) {
                        *cursor-- = '0';
                    }
                } else {
                    do {
                        *cursor-- = digitTable[(s32)(magnitude & 0xF)];
                        magnitude >>= 4;
                    } while (magnitude);
                }
                prefix[0] = '0';
                prefix[1] = 'x';
                start = cursor + 1;
                length = end - cursor;
                prefixLength = 2;
                break;
            default:
                if (*format == 0) goto next;
                cursor = end;
                flags |= 0x100;
                precision = 1;
                *cursor-- = *format;
                start = cursor + 1;
                length = end - cursor;
                break;
            }

            if (length < precision) {
                precision -= length;
            } else {
                precision = 0;
            }
            width = width - length - prefixLength - precision;
            cursor = start + length;
            if (flags & 0x100) {
                padding = ((flags & 4) && width > 0) ? '0' : ' ';
            } else {
                padding = ((flags & 0x24) == 4 && width > 0) ? '0' : ' ';
            }
            if (flags & 1) {
                for (index = 0; index < prefixLength; index++) count += emit(cookie, &remaining, prefix[index]);
                for (index = 0; index < precision; index++) count += emit(cookie, &remaining, '0');
                while (start < cursor) count += emit(cookie, &remaining, *start++);
                for (index = 0; index < width; index++) count += emit(cookie, &remaining, ' ');
            } else if (flags & 4) {
                if (padding == '0') {
                    for (index = 0; index < prefixLength; index++) count += emit(cookie, &remaining, prefix[index]);
                    for (index = 0; index < width; index++) count += emit(cookie, &remaining, padding);
                } else {
                    for (index = 0; index < width; index++) count += emit(cookie, &remaining, padding);
                    for (index = 0; index < prefixLength; index++) count += emit(cookie, &remaining, prefix[index]);
                }
                for (index = 0; index < precision; index++) count += emit(cookie, &remaining, '0');
                while (start < cursor) count += emit(cookie, &remaining, *start++);
            } else {
                for (index = 0; index < width; index++) count += emit(cookie, &remaining, padding);
                for (index = 0; index < prefixLength; index++) count += emit(cookie, &remaining, prefix[index]);
                for (index = 0; index < precision; index++) count += emit(cookie, &remaining, '0');
                while (start < cursor) count += emit(cookie, &remaining, *start++);
            }
        } else if (*format != 0) {
            count += emit(cookie, &remaining, *format);
        }
    next:
        if (*format) format++;
    }
    emit(cookie, &remaining, 0);
    return count;
}
/* localdecomp:end debug_vformat */
