#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef __builtin_va_list va_list_124EC8;
extern const char mp_character_classes[];
extern const s16 mp_scan_radix_table[];
extern char mp_scan_exponent_format[];
extern s32 stdio_refill(StdioFile *);
extern u32 func_0011AFE8(void *, u32, u32, StdioFile *);
extern s32 func_00122548(s32, StdioFile *);
extern s32 func_00120048(char *, const char *, ...);
extern f64 func_00118F70(const char *);
extern long func_00118FB0(s32);
extern long func_001221D0(s32, s32, s32);
extern unsigned long func_00122430(const char *, char **, s32);
char *scan_character_set(char *tab, char *fmt);

/* localdecomp:start func_00124EC8 */
/* vfscanf: Match stream against formatString and store conversions through arguments. Return
 * the number assigned, or -1 for input failure before any assignment. */
s32 func_00124EC8(StdioFile *stream, const char *formatString, va_list_124EC8 arguments)
{
    char *format = (char *)formatString;
    s32 conversion;
    u32 width;
    char *cursor;
    s32 length;
    s32 flags;
    char *start;
    s32 assigned;
    s32 consumed;
    s32 base = 0;
    s32 charBytes = 1;
    s32 wideChar;
    unsigned long (*convert)() = 0;
    char scanSet[256];
    char buffer[350];
    char *literal;

    short *shortOut;
    s32 *intOut;
    float *floatOut;
    double *longDoubleOut;
    double *doubleOut;
    long *longOut;

    assigned = 0;
    consumed = 0;
    for (;;) {
        wideChar = *format;
        format += charBytes;
        if (wideChar == 0)
            return assigned;
        /* Whitespace in the format consumes any run of whitespace in the input. */
        if (charBytes == 1 && ((mp_character_classes + 1)[(u32)(wideChar)] & 8)) {
            for (;;) {
                if (stream->available <= 0 && stdio_refill(stream))
                    return assigned;
                if (!((mp_character_classes + 1)[(u32)(*stream->current)] & 8))
                    break;
                consumed++, stream->available--, stream->current++;
            }
            continue;
        }
        if (wideChar != '%')
            goto literal;
        width = 0;
        flags = 0;

    again:
        conversion = *format++;

        switch (conversion) {
        case '%':
        literal:
            literal = format - charBytes;
            for (length = 0; length < charBytes; ++length) {
                if (stream->available <= 0 && stdio_refill(stream))
                    goto input_failure;
                if (*stream->current != *literal)
                    goto match_failure;
                stream->available--, stream->current++;
                consumed++;
                ++literal;
            }
            continue;

        case '*':
            flags |= 0x08;
            goto again;
        case 'l':
            flags |= 0x01;
            goto again;
        case 'L':
            flags |= 0x02;
            goto again;
        case 'h':
            flags |= 0x04;
            goto again;

        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            width = width * 10 + conversion - '0';
            goto again;

        case 'D':
            flags |= 0x01;
        case 'd':
            conversion = 3;
            convert = (unsigned long (*)())func_001221D0;
            base = 10;
            break;

        case 'i':
            conversion = 3;
            convert = (unsigned long (*)())func_001221D0;
            base = 0;
            break;

        case 'O':
            flags |= 0x01;
        case 'o':
            conversion = 3;
            convert = (unsigned long (*)())func_00122430;
            base = 8;
            break;

        case 'u':
            conversion = 3;
            convert = (unsigned long (*)())func_00122430;
            base = 10;
            break;

        case 'X':
        case 'x':
            flags |= 0x100;
            conversion = 3;
            convert = (unsigned long (*)())func_00122430;
            base = 16;
            break;

        case 'E':
        case 'G':
        case 'e':
        case 'f':
        case 'g':
            conversion = 4;
            break;

        case 's':
            conversion = 2;
            break;

        case '[':
            format = scan_character_set(scanSet, format);
            flags |= 0x20;
            conversion = 1;
            break;

        case 'c':
            flags |= 0x20;
            conversion = 0;
            break;

        case 'p':
            flags |= 0x10 | 0x100;
            conversion = 3;
            convert = (unsigned long (*)())func_00122430;
            base = 16;
            break;

        case 'n':
            if (flags & 0x08)
                continue;
            if (flags & 0x04) {
                shortOut = __builtin_va_arg(arguments, short *);
                *shortOut = consumed;
            } else if (flags & 0x01) {
                longOut = __builtin_va_arg(arguments, long *);
                *longOut = consumed;
            } else {
                intOut = __builtin_va_arg(arguments, s32 *);
                *intOut = consumed;
            }
            continue;

        case '\0':
            return -1;

        default:
            if ((mp_character_classes + 1)[(u32)(conversion)] & 1)
                flags |= 0x01;
            conversion = 3;
            convert = (unsigned long (*)())func_001221D0;
            base = 10;
            break;
        }

        if (stream->available <= 0 && stdio_refill(stream))
            goto input_failure;

        if ((flags & 0x20) == 0) {
            while ((mp_character_classes + 1)[(u32)(*stream->current)] & 8) {
                consumed++;
                if (--stream->available > 0)
                    stream->current++;
                else if (stdio_refill(stream))
                    goto input_failure;
            }
        }

        switch (conversion) {

        case 0:
            if (width == 0)
                width = 1;
            if (flags & 0x08) {
                u32 skipped = 0;

                for (;;) {
                    if ((length = stream->available) < width) {
                        skipped += length;
                        width -= length;
                        stream->current += length;
                        if (stdio_refill(stream)) {
                            if (skipped == 0)
                                goto input_failure;
                            break;
                        }
                    } else {
                        skipped += width;
                        stream->available -= width;
                        stream->current += width;
                        break;
                    }
                }
                consumed += skipped;
            } else {
                u32 readCount = func_0011AFE8((void *)__builtin_va_arg(arguments, char *), 1, width, stream);

                if (readCount == 0)
                    goto input_failure;
                consumed += readCount;
                assigned++;
            }
            break;

        case 1:
            if (width == 0)
                width = ~0;
            if (flags & 0x08) {
                length = 0;
                while (scanSet[*stream->current]) {
                    length++, stream->available--, stream->current++;
                    if (--width == 0)
                        break;
                    if (stream->available <= 0 && stdio_refill(stream)) {
                        if (length == 0)
                            goto input_failure;
                        break;
                    }
                }
                if (length == 0)
                    goto match_failure;
            } else {
                start = cursor = __builtin_va_arg(arguments, char *);
                while (scanSet[*stream->current]) {
                    stream->available--;
                    *cursor++ = *stream->current++;
                    if (--width == 0)
                        break;
                    if (stream->available <= 0 && stdio_refill(stream)) {
                        if (cursor == start)
                            goto input_failure;
                        break;
                    }
                }
                length = cursor - start;
                if (length == 0)
                    goto match_failure;
                *cursor = 0;
                assigned++;
            }
            consumed += length;
            break;

        case 2:
            if (width == 0)
                width = ~0;
            if (flags & 0x08) {
                length = 0;
                while (!((mp_character_classes + 1)[(u32)(*stream->current)] & 8)) {
                    length++, stream->available--, stream->current++;
                    if (--width == 0)
                        break;
                    if (stream->available <= 0 && stdio_refill(stream))
                        break;
                }
                consumed += length;
            } else {
                start = cursor = __builtin_va_arg(arguments, char *);
                while (!((mp_character_classes + 1)[(u32)(*stream->current)] & 8)) {
                    stream->available--;
                    *cursor++ = *stream->current++;
                    if (--width == 0)
                        break;
                    if (stream->available <= 0 && stdio_refill(stream))
                        break;
                }
                *cursor = 0;
                consumed += cursor - start;
                assigned++;
            }
            continue;

        case 3:
            if (--width > sizeof(buffer) - 2)
                width = sizeof(buffer) - 2;
            width++;
            flags |= 0x40 | 0x80 | 0x200;
            for (cursor = buffer; width; width--) {
                conversion = *stream->current;
                switch (conversion) {
                case '0':
                    if (base == 0) {
                        base = 8;
                        flags |= 0x100;
                    }
                    if (flags & 0x200)
                        flags &= ~(0x40 | 0x200 | 0x80);
                    else
                        flags &= ~(0x40 | 0x100 | 0x80);
                    goto ok;

                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                    base = mp_scan_radix_table[base];
                    flags &= ~(0x40 | 0x100 | 0x80);
                    goto ok;

                case '8':
                case '9':
                    base = mp_scan_radix_table[base];
                    if (base <= 8)
                        break;
                    flags &= ~(0x40 | 0x100 | 0x80);
                    goto ok;

                case 'A':
                case 'B':
                case 'C':
                case 'D':
                case 'E':
                case 'F':
                case 'a':
                case 'b':
                case 'c':
                case 'd':
                case 'e':
                case 'f':
                    if (base <= 10)
                        break;
                    flags &= ~(0x40 | 0x100 | 0x80);
                    goto ok;

                case '+':
                case '-':
                    if (flags & 0x40) {
                        flags &= ~0x40;
                        goto ok;
                    }
                    break;

                case 'x':
                case 'X':
                    if (flags & 0x100 && cursor == buffer + 1) {
                        base = 16;
                        flags &= ~0x100;
                        goto ok;
                    }
                    break;
                }

                break;
            ok:
                *cursor++ = conversion;
                if (--stream->available > 0)
                    stream->current++;
                else if (stdio_refill(stream))
                    break;
            }
            if (flags & 0x80) {
                if (cursor > buffer)
                    func_00122548(*(char *)--cursor, stream);
                goto match_failure;
            }
            conversion = ((char *)cursor)[-1];
            if (conversion == 'x' || conversion == 'X') {
                --cursor;
                func_00122548(conversion, stream);
            }
            if ((flags & 0x08) == 0) {
                unsigned long value;

                *cursor = 0;
                value = (*convert)(buffer, (char **)0, base);
                if (flags & 0x10)
                    *(__builtin_va_arg(arguments, void **)) = (void *)value;
                else if (flags & 0x04) {
                    shortOut = __builtin_va_arg(arguments, short *);
                    *shortOut = value;
                } else if (flags & 0x01) {
                    longOut = __builtin_va_arg(arguments, long *);
                    *longOut = value;
                } else {
                    intOut = __builtin_va_arg(arguments, s32 *);
                    *intOut = value;
                }
                assigned++;
            }
            consumed += cursor - buffer;
            break;

        case 4: {
            long leadingZeros;
            long zeros, exponentShift;
            char *exponentStart;

            if (--width > sizeof(buffer) - 2)
                width = sizeof(buffer) - 2;
            width++;
            flags |= 0x40 | 0x80 | 0x100 | 0x200;
            zeros = 0;
            exponentShift = 0;
            for (cursor = buffer; width;) {
                conversion = *stream->current;
                switch (conversion) {

                case '0':
                    if (flags & 0x80) {
                        flags &= ~0x40;
                        zeros++;
                        goto fskip;
                    }
                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                case '8':
                case '9':
                    flags &= ~(0x40 | 0x80);
                    goto fok;

                case '+':
                case '-':
                    if (flags & 0x40) {
                        flags &= ~0x40;
                        goto fok;
                    }
                    break;
                case '.':
                    if (flags & 0x100) {
                        flags &= ~(0x40 | 0x100);
                        leadingZeros = zeros;
                        goto fok;
                    }
                    break;
                case 'e':
                case 'E':
                    if ((flags & (0x80 | 0x200)) == 0x200 || ((flags & 0x200) && zeros)) {
                        if (!(flags & 0x100)) {
                            exponentShift = zeros - leadingZeros;
                            exponentStart = cursor;
                        }
                        flags = (flags & ~(0x200 | 0x100)) | 0x40 | 0x80;
                        zeros = 0;
                        goto fok;
                    }
                    break;
                }
                break;
            fok:
                *cursor++ = conversion;
                width--;
            fskip:
                ++consumed;
                if (--stream->available > 0)
                    stream->current++;
                else if (stdio_refill(stream))
                    break;
            }
            if (zeros)
                flags &= ~0x80;
            if (flags & 0x80) {
                if (flags & 0x200) {
                    while (cursor > buffer) {
                        func_00122548(*(char *)--cursor, stream);
                        --consumed;
                    }
                    goto match_failure;
                }
                conversion = *(char *)--cursor;
                --consumed;
                if (conversion != 'e' && conversion != 'E') {
                    func_00122548(conversion, stream);
                    conversion = *(char *)--cursor;
                    --consumed;
                }
                func_00122548(conversion, stream);
            }
            if ((flags & 0x08) == 0) {
                double value;
                long adjustedExponent;

                *cursor = 0;
                if ((flags & (0x100 | 0x200)) == 0x200) {
                    exponentShift = zeros - leadingZeros;
                    adjustedExponent = -exponentShift;
                    exponentStart = cursor;
                } else if (exponentShift)
                    adjustedExponent = func_00118FB0((s32)(exponentStart + 1)) - exponentShift;
                if (exponentShift) {
                    if (exponentStart >= buffer + sizeof(buffer) - ((8 * sizeof(long) - 1) * 4 / 13 + 2))
                        exponentStart = buffer + sizeof(buffer) - ((8 * sizeof(long) - 1) * 4 / 13 + 2) - 1;
                    /* Compensate for zeros omitted from the bounded conversion buffer. */
                    func_00120048(exponentStart, mp_scan_exponent_format, adjustedExponent);
                }
                value = func_00118F70(buffer);
                if (flags & 0x01) {
                    doubleOut = __builtin_va_arg(arguments, double *);
                    *doubleOut = value;
                } else if (flags & 0x02) {
                    longDoubleOut = __builtin_va_arg(arguments, double *);
                    *longDoubleOut = value;
                } else {
                    floatOut = __builtin_va_arg(arguments, float *);
                    *floatOut = value;
                }
                assigned++;
            }
            break;
        }
        }
    }
input_failure:
    return assigned ? assigned : -1;
match_failure:
    return assigned;
}
/* localdecomp:end func_00124EC8 */
/* localdecomp:start scan_character_set */
/* scan_character_set: Build a 256 byte membership table for a bracket conversion in format.
 * Handle negation and ranges. Return the position after the closing bracket or at the
 * terminator. */
char *scan_character_set(char *table, char *format) {
    s32 character, next, membership;

    character = *format++;
    if (character == '^') {
        membership = 1;
        character = *format++;
    } else
        membership = 0;
    for (next = 0; next < 256; next++)
        table[next] = membership;
    if (character == 0)
        return format - 1;

    membership = 1 - membership;
    for (;;) {
        table[character] = membership;
    doswitch:
        next = *format++;
        switch (next) {
        case 0:
            return format - 1;

        case '-':
            next = *format;
            if (next == ']' || next < character) {
                character = '-';
                break;
            }
            format++;
            do {
                table[++character] = membership;
            } while (character < next);
            goto doswitch;

        case ']':
            return format;

        default:
            character = next;
            break;
        }
    }
}
/* localdecomp:end scan_character_set */
