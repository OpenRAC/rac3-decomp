#include "common.h"
#include "structs/mp_libc_format.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 stdio_write_vectors(void *, void *);
extern s32 func_00120884();
/* --- end of declarations from other files --- */

/* localdecomp:start format_flush */
/*
 * Write pending vectors in batch to stream. Reset the byte and vector counts and return the write
 * status or zero for an empty batch.
 */
s32 format_flush(OutputStream_118E78 *stream, OutputBatch_118E78 *batch) {
    s32 status;
    if (batch->remaining == 0) {
        batch->vectorCount = 0;
        return 0;
    }
    status = stdio_write_vectors(stream, batch);
    batch->remaining = 0;
    batch->vectorCount = 0;
    return status;
}
/* localdecomp:end format_flush */

/* localdecomp:start format_buffered */
typedef struct FlushStreamFile {
    u8 *current;
    s32 available;
    s32 writeSpace;
    s16 flags;
    s16 descriptor;
    u8 *buffer;
    s32 size;
    s32 lineSize;
    void *cookie;
    void *read;
    s32 (*write)(void *, u8 *, s32);
    void *seek;
    void *close;
    u8 pad30[0x24];
    StreamContext_00118720 *context;
} FlushStreamFile;
extern s32 func_0011A8A0(FlushStreamFile *);
typedef __builtin_va_list BufferedFormatArgs;
extern s32 func_00123540_00123488(FormatFile_118838 *, const char *, BufferedFormatArgs);
extern s32 func_00123540_00123488();

/*
 * Buffer an unbuffered stream on the stack while printing format with arguments. Flush the
 * temporary stream and return the count or -1 on error.
 */
s32 format_buffered(FormatStream_0011CDC0 *stream, const char *format, BufferedFormatArgs arguments)
{
    s32 count;
    FormatStream_0011CDC0 temporary;
    u8 buffer[1024];

    temporary.context = stream->context;
    temporary.mode = stream->mode & ~2;
    temporary.descriptor = stream->descriptor;
    temporary.userData = stream->userData;
    temporary.writeFn = stream->writeFn;
    temporary.buffer.start = temporary.cursor = buffer;
    temporary.buffer.capacity = temporary.space = sizeof(buffer);
    temporary.lineLimit = 0;
    count = func_00123540_00123488((FormatFile_118838 *)&temporary, format, arguments);
    if (count >= 0 && func_0011A8A0((FlushStreamFile *)&temporary)) {
        count = -1;
    }
    if (temporary.mode & 0x40) {
        stream->mode |= 0x40;
    }
    return count;
}
/* localdecomp:end format_buffered */

/* localdecomp:start func_00123540 */
extern void *mp_libc_context[];
extern void stdio_init(void *);
typedef __builtin_va_list VfprintfArgList;
extern s32 format_r_00123540(void *, FormatFile_118838 *, const char *, VfprintfArgList);

/* vfprintf: Ensure stream has an initialized context and print format using arguments. Return
 * the character count or -1. */
s32 func_00123540(FormatFile_118838 *stream, const char *format, VfprintfArgList arguments)
{
    do {
        if (stream->context == 0) {
            stream->context = mp_libc_context[0];
        }
        if (((StreamContext_00118720 *)stream->context)->cleanup == 0) {
            stdio_init(stream->context);
        }
    } while (0);
    return format_r_00123540(stream->context, stream, format, arguments);
}
/* localdecomp:end func_00123540 */

typedef __builtin_va_list PrintfArgList;
extern s32 mp_multibyte_limit[];
extern s32 stdio_prepare_write(OutputStream_118E78 *);
extern u8 *func_0011D20C(u8 *, s32, u32);
extern s32 format_flush(OutputStream_118E78 *, OutputBatch_118E78 *);
extern s32 format_buffered(FormatStream_0011CDC0 *, const char *, PrintfArgList);

/* localdecomp:start format_r */
extern char mp_format_spaces[];
extern char mp_format_zeros[];
extern char mp_format_infinity[];
extern char mp_format_nan[];
extern char mp_format_lower_hex[];
extern char mp_format_null_text[];
extern char mp_format_upper_hex[];
extern char mp_format_base_error[];
extern char mp_format_zero[];
extern char mp_format_point[];

/*
 * Write formatString to stream using context and arguments. Batch literal spans, converted values
 * and padding in groups of eight vectors. Return the character count or -1 on stream error.
 */
s32 format_r(void *context, FormatFile_118838 *stream, const char *formatString, PrintfArgList arguments)
{
    extern void *func_0011C228(void);
    extern s32 mbtowc_r();
    extern s32 func_00120884();
    extern s32 func_0011F9E0(double);
    extern s32 func_0011FA28(double);
    extern char *format_decimal_digits(void *, double, s32, s32, char *, s32 *, s32, s32 *);
    extern s32 format_exponent(char *, s32, s32);
    extern u64 func_00130D30();
    extern u64 func_00130760();
    char *format;
    s32 conversion;
    s32 length;
    s32 span;
    char *text;
    OutputVector_118E78 *nextVector;
    s32 flags;
    s32 count;
    s32 width;
    s32 precision;
    char numberSign;
    char sign;
    s32 wideChar;
    s32 state;
    char *decimalPoint;
    double floatValue;
    s32 exponent;
    s32 exponentLength;
    s32 digitCount;
    char exponentText[7];
    u64 magnitude;
    enum { OCT, DEC, HEX } base;
    s32 digitPrecision;
    s32 fieldSize;
    s32 size;
    char *hexDigits;
    OutputBatch_118E78 batch;
    OutputVector_118E78 vectors[8];
    char buffer[348];
    char prefix[2];

    decimalPoint = *(char **)func_0011C228();
    state = 0;
    if (!(stream->flags & 8) || stream->buffer == 0) {
        if (stdio_prepare_write((OutputStream_118E78 *)stream)) {
            return -1;
        }
    }
    if ((stream->flags & 0x1A) == 0xA && stream->descriptor >= 0) {
        return format_buffered((FormatStream_0011CDC0 *)stream, formatString, arguments);
    }
    format = (char *)formatString;
    batch.vectors = nextVector = vectors;
    batch.remaining = 0;
    batch.vectorCount = 0;
    count = 0;
    for (;;) {
        text = format;
        while ((length = mbtowc_r(mp_libc_context[0], &wideChar, format, mp_multibyte_limit[0], &state)) > 0) {
            format += length;
            if (wideChar == '%') {
                format--;
                break;
            }
        }
        if ((span = format - text) != 0) {
            {
                nextVector->base = (u8 *)(text);
                nextVector->length = (span);
                batch.remaining += (span);
                nextVector++;
                if (++batch.vectorCount >= 8) {
                    if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                        goto error;
                    }
                    nextVector = vectors;
                }
            }
            count += span;
        }
        if (length <= 0) {
            goto done;
        }
        format++;
        flags = 0;
        digitPrecision = 0;
        width = 0;
        precision = -1;
        sign = '\0';
rflag:
        conversion = *format++;
reswitch:
        switch (conversion) {
        case ' ':
            if (!sign) {
                sign = ' ';
            }
            goto rflag;
        case '#':
            flags |= 1;
            goto rflag;
        case '*':
            width = __builtin_va_arg(arguments, s32);
            if (width >= 0) {
                goto rflag;
            }
            width = -width;
        case '-':
            flags |= 4;
            goto rflag;
        case '+':
            sign = '+';
            goto rflag;
        case '.':
            if ((conversion = *format++) == '*') {
                length = __builtin_va_arg(arguments, s32);
                precision = length < 0 ? -1 : length;
                goto rflag;
            }
            length = 0;
            while ((u32)(conversion - '0') <= 9) {
                length = 10 * length + (conversion - '0');
                conversion = *format++;
            }
            precision = length < 0 ? -1 : length;
            goto reswitch;
        case '0':
            flags |= 0x80;
            goto rflag;
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            length = 0;
            do {
                length = 10 * length + (conversion - '0');
                conversion = *format++;
            } while ((u32)(conversion - '0') <= 9);
            width = length;
            goto reswitch;
        case 'L':
            flags |= 8;
            goto rflag;
        case 'h':
            flags |= 0x40;
            goto rflag;
        case 'l':
            if (*format == 'l') {
                format++;
                flags |= 0x20;
            } else {
                flags |= 0x10;
            }
            goto rflag;
        case 'q':
            flags |= 0x20;
            goto rflag;
        case 'c':
            text = buffer;
            *text = __builtin_va_arg(arguments, s32);
            size = 1;
            sign = '\0';
            break;
        case 'D':
            flags |= 0x10;
        case 'd':
        case 'i':
            if (flags & 0x10) {
                magnitude = __builtin_va_arg(arguments, long);
            } else if (flags & 0x40) {
                magnitude = (short)__builtin_va_arg(arguments, s32);
            } else {
                magnitude = __builtin_va_arg(arguments, s32);
            }
            if ((long)magnitude < 0) {
                magnitude = -magnitude;
                sign = '-';
            }
            base = DEC;
            goto number;
        case 'e':
        case 'E':
        case 'f':
        case 'g':
        case 'G':
            if (precision == -1) {
                precision = 6;
            } else if ((conversion == 'g' || conversion == 'G') && precision == 0) {
                precision = 1;
            }
            if (flags & 8) {
                floatValue = (double)__builtin_va_arg(arguments, long double);
            } else {
                floatValue = __builtin_va_arg(arguments, double);
            }
            if (func_0011F9E0(floatValue)) {
                if (floatValue < 0) {
                    sign = '-';
                }
                text = mp_format_infinity;
                size = 3;
                break;
            }
            if (func_0011FA28(floatValue)) {
                text = mp_format_nan;
                size = 3;
                break;
            }
            /* Floating output places the decimal point and exponent after field padding. */
            flags |= 0x100;
            text = format_decimal_digits(context, floatValue, precision, flags, &numberSign, &exponent, conversion, &digitCount);
            if (conversion == 'g' || conversion == 'G') {
                if (exponent <= -4 || exponent > precision) {
                    conversion = (conversion == 'g') ? 'e' : 'E';
                } else {
                    conversion = 'g';
                }
            }
            if (conversion <= 'e') {
                --exponent;
                exponentLength = format_exponent(exponentText, exponent, conversion);
                size = exponentLength + digitCount;
                if (digitCount > 1 || flags & 1) {
                    ++size;
                }
            } else if (conversion == 'f') {
                if (exponent > 0) {
                    size = exponent;
                    if (precision || flags & 1) {
                        size += precision + 1;
                    }
                } else {
                    /* BUG: with a precision of 0 only "0" is written, so the size and the returned count are one too high. */
                    size = precision + 2;
                }
            } else if (exponent >= digitCount) {
                size = exponent;
                if (flags & 1) {
                    ++size;
                }
            } else {
                size = digitCount + (exponent > 0 ? 1 : 2 - exponent);
            }
            if (numberSign) {
                sign = '-';
            }
            break;
        case 'n':
            if (flags & 0x10) {
                *__builtin_va_arg(arguments, long *) = count;
            } else if (flags & 0x40) {
                *__builtin_va_arg(arguments, short *) = count;
            } else {
                *__builtin_va_arg(arguments, s32 *) = count;
            }
            continue;
        case 'O':
            flags |= 0x10;
        case 'o':
            if (flags & 0x10) {
                magnitude = __builtin_va_arg(arguments, u64);
            } else if (flags & 0x40) {
                magnitude = (u16)__builtin_va_arg(arguments, s32);
            } else {
                magnitude = __builtin_va_arg(arguments, u32);
            }
            base = OCT;
            goto nosign;
        case 'p':
            magnitude = (u64)(long)__builtin_va_arg(arguments, void *);
            base = HEX;
            hexDigits = mp_format_lower_hex;
            flags |= 2;
            conversion = 'x';
            goto nosign;
        case 's':
            if ((text = __builtin_va_arg(arguments, char *)) == 0) {
                text = mp_format_null_text;
            }
            if (precision >= 0) {
                char *terminator = (char *)func_0011D20C((u8 *)text, 0, precision);
                if (terminator != 0) {
                    size = terminator - text;
                    if (size > precision) {
                        size = precision;
                    }
                } else {
                    size = precision;
                }
            } else {
                size = func_00120884(text);
            }
            sign = '\0';
            break;
        case 'U':
            flags |= 0x10;
        case 'u':
            if (flags & 0x10) {
                magnitude = __builtin_va_arg(arguments, u64);
            } else if (flags & 0x40) {
                magnitude = (u16)__builtin_va_arg(arguments, s32);
            } else {
                magnitude = __builtin_va_arg(arguments, u32);
            }
            base = DEC;
            goto nosign;
        case 'X':
            hexDigits = mp_format_upper_hex;
            goto hex;
        case 'x':
            hexDigits = mp_format_lower_hex;
hex:
            if (flags & 0x10) {
                magnitude = __builtin_va_arg(arguments, u64);
            } else if (flags & 0x40) {
                magnitude = (u16)__builtin_va_arg(arguments, s32);
            } else {
                magnitude = __builtin_va_arg(arguments, u32);
            }
            base = HEX;
            if (flags & 1 && magnitude != 0) {
                flags |= 2;
            }
nosign:
            sign = '\0';
number:
            if ((digitPrecision = precision) >= 0) {
                flags &= ~0x80;
            }
            text = buffer + 348;
            if (magnitude != 0 || precision != 0) {
                switch (base) {
                case OCT:
                    do {
                        *--text = (magnitude & 7) + '0';
                        magnitude >>= 3;
                    } while (magnitude);
                    if (flags & 1 && *text != '0') {
                        *--text = '0';
                    }
                    break;
                case DEC:
                    while (magnitude >= 10) {
                        *--text = func_00130D30(magnitude, 10) + '0';
                        magnitude = func_00130760(magnitude, 10);
                    }
                    *--text = magnitude + '0';
                    break;
                case HEX:
                    do {
                        *--text = hexDigits[magnitude & 15];
                        magnitude >>= 4;
                    } while (magnitude);
                    break;
                default:
                    text = mp_format_base_error;
                    size = func_00120884(text);
                    goto skipsize;
                }
            }
            size = buffer + 348 - text;
skipsize:
            break;
        default:
            if (conversion == '\0') {
                goto done;
            }
            text = buffer;
            *text = conversion;
            size = 1;
            sign = '\0';
            break;
        }
        fieldSize = digitPrecision > size ? digitPrecision : size;
        if (sign) {
            fieldSize++;
        } else if (flags & 2) {
            fieldSize += 2;
        }
        if ((flags & 0x84) == 0) {
            if ((length = (width - fieldSize)) > 0) {
                while (length > 16) {
                    {
                        nextVector->base = (u8 *)(mp_format_spaces);
                        nextVector->length = (16);
                        batch.remaining += (16);
                        nextVector++;
                        if (++batch.vectorCount >= 8) {
                            if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                goto error;
                            }
                            nextVector = vectors;
                        }
                    }
                    length -= 16;
                }
                {
                    nextVector->base = (u8 *)(mp_format_spaces);
                    nextVector->length = (length);
                    batch.remaining += (length);
                    nextVector++;
                    if (++batch.vectorCount >= 8) {
                        if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                            goto error;
                        }
                        nextVector = vectors;
                    }
                }
            }
        }
        if (sign) {
            {
                nextVector->base = (u8 *)(&sign);
                nextVector->length = (1);
                batch.remaining += (1);
                nextVector++;
                if (++batch.vectorCount >= 8) {
                    if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                        goto error;
                    }
                    nextVector = vectors;
                }
            }
        } else if (flags & 2) {
            prefix[0] = '0';
            prefix[1] = conversion;
            {
                nextVector->base = (u8 *)(prefix);
                nextVector->length = (2);
                batch.remaining += (2);
                nextVector++;
                if (++batch.vectorCount >= 8) {
                    if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                        goto error;
                    }
                    nextVector = vectors;
                }
            }
        }
        if ((flags & 0x84) == 0x80) {
            if ((length = (width - fieldSize)) > 0) {
                while (length > 16) {
                    {
                        nextVector->base = (u8 *)(mp_format_zeros);
                        nextVector->length = (16);
                        batch.remaining += (16);
                        nextVector++;
                        if (++batch.vectorCount >= 8) {
                            if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                goto error;
                            }
                            nextVector = vectors;
                        }
                    }
                    length -= 16;
                }
                {
                    nextVector->base = (u8 *)(mp_format_zeros);
                    nextVector->length = (length);
                    batch.remaining += (length);
                    nextVector++;
                    if (++batch.vectorCount >= 8) {
                        if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                            goto error;
                        }
                        nextVector = vectors;
                    }
                }
            }
        }
        if ((length = (digitPrecision - size)) > 0) {
            while (length > 16) {
                {
                    nextVector->base = (u8 *)(mp_format_zeros);
                    nextVector->length = (16);
                    batch.remaining += (16);
                    nextVector++;
                    if (++batch.vectorCount >= 8) {
                        if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                            goto error;
                        }
                        nextVector = vectors;
                    }
                }
                length -= 16;
            }
            {
                nextVector->base = (u8 *)(mp_format_zeros);
                nextVector->length = (length);
                batch.remaining += (length);
                nextVector++;
                if (++batch.vectorCount >= 8) {
                    if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                        goto error;
                    }
                    nextVector = vectors;
                }
            }
        }
        if ((flags & 0x100) == 0) {
            {
                nextVector->base = (u8 *)(text);
                nextVector->length = (size);
                batch.remaining += (size);
                nextVector++;
                if (++batch.vectorCount >= 8) {
                    if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                        goto error;
                    }
                    nextVector = vectors;
                }
            }
        } else {
            if (conversion >= 'f') {
                if (floatValue == 0) {
                    {
                        nextVector->base = (u8 *)(mp_format_zero);
                        nextVector->length = (1);
                        batch.remaining += (1);
                        nextVector++;
                        if (++batch.vectorCount >= 8) {
                            if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                goto error;
                            }
                            nextVector = vectors;
                        }
                    }
                    if (exponent < digitCount || (flags & 1) != 0) {
                        {
                            nextVector->base = (u8 *)(decimalPoint);
                            nextVector->length = (1);
                            batch.remaining += (1);
                            nextVector++;
                            if (++batch.vectorCount >= 8) {
                                if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                    goto error;
                                }
                                nextVector = vectors;
                            }
                        }
                        if ((length = (digitCount - 1)) > 0) {
                            while (length > 16) {
                                {
                                    nextVector->base = (u8 *)(mp_format_zeros);
                                    nextVector->length = (16);
                                    batch.remaining += (16);
                                    nextVector++;
                                    if (++batch.vectorCount >= 8) {
                                        if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                            goto error;
                                        }
                                        nextVector = vectors;
                                    }
                                }
                                length -= 16;
                            }
                            {
                                nextVector->base = (u8 *)(mp_format_zeros);
                                nextVector->length = (length);
                                batch.remaining += (length);
                                nextVector++;
                                if (++batch.vectorCount >= 8) {
                                    if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                        goto error;
                                    }
                                    nextVector = vectors;
                                }
                            }
                        }
                    }
                } else if (exponent <= 0) {
                    {
                        nextVector->base = (u8 *)(mp_format_zero);
                        nextVector->length = (1);
                        batch.remaining += (1);
                        nextVector++;
                        if (++batch.vectorCount >= 8) {
                            if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                goto error;
                            }
                            nextVector = vectors;
                        }
                    }
                    if (exponent || digitCount) {
                        {
                            nextVector->base = (u8 *)(decimalPoint);
                            nextVector->length = (1);
                            batch.remaining += (1);
                            nextVector++;
                            if (++batch.vectorCount >= 8) {
                                if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                    goto error;
                                }
                                nextVector = vectors;
                            }
                        }
                        if ((length = (-exponent)) > 0) {
                            while (length > 16) {
                                {
                                    nextVector->base = (u8 *)(mp_format_zeros);
                                    nextVector->length = (16);
                                    batch.remaining += (16);
                                    nextVector++;
                                    if (++batch.vectorCount >= 8) {
                                        if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                            goto error;
                                        }
                                        nextVector = vectors;
                                    }
                                }
                                length -= 16;
                            }
                            {
                                nextVector->base = (u8 *)(mp_format_zeros);
                                nextVector->length = (length);
                                batch.remaining += (length);
                                nextVector++;
                                if (++batch.vectorCount >= 8) {
                                    if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                        goto error;
                                    }
                                    nextVector = vectors;
                                }
                            }
                        }
                        {
                            nextVector->base = (u8 *)(text);
                            nextVector->length = (digitCount);
                            batch.remaining += (digitCount);
                            nextVector++;
                            if (++batch.vectorCount >= 8) {
                                if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                    goto error;
                                }
                                nextVector = vectors;
                            }
                        }
                    }
                } else if (exponent >= digitCount) {
                    {
                        nextVector->base = (u8 *)(text);
                        nextVector->length = (digitCount);
                        batch.remaining += (digitCount);
                        nextVector++;
                        if (++batch.vectorCount >= 8) {
                            if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                goto error;
                            }
                            nextVector = vectors;
                        }
                    }
                    if ((length = (exponent - digitCount)) > 0) {
                        while (length > 16) {
                            {
                                nextVector->base = (u8 *)(mp_format_zeros);
                                nextVector->length = (16);
                                batch.remaining += (16);
                                nextVector++;
                                if (++batch.vectorCount >= 8) {
                                    if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                        goto error;
                                    }
                                    nextVector = vectors;
                                }
                            }
                            length -= 16;
                        }
                        {
                            nextVector->base = (u8 *)(mp_format_zeros);
                            nextVector->length = (length);
                            batch.remaining += (length);
                            nextVector++;
                            if (++batch.vectorCount >= 8) {
                                if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                    goto error;
                                }
                                nextVector = vectors;
                            }
                        }
                    }
                    if (flags & 1) {
                        {
                            nextVector->base = (u8 *)(mp_format_point);
                            nextVector->length = (1);
                            batch.remaining += (1);
                            nextVector++;
                            if (++batch.vectorCount >= 8) {
                                if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                    goto error;
                                }
                                nextVector = vectors;
                            }
                        }
                    }
                } else {
                    {
                        nextVector->base = (u8 *)(text);
                        nextVector->length = (exponent);
                        batch.remaining += (exponent);
                        nextVector++;
                        if (++batch.vectorCount >= 8) {
                            if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                goto error;
                            }
                            nextVector = vectors;
                        }
                    }
                    text += exponent;
                    {
                        nextVector->base = (u8 *)(mp_format_point);
                        nextVector->length = (1);
                        batch.remaining += (1);
                        nextVector++;
                        if (++batch.vectorCount >= 8) {
                            if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                goto error;
                            }
                            nextVector = vectors;
                        }
                    }
                    {
                        nextVector->base = (u8 *)(text);
                        nextVector->length = (digitCount - exponent);
                        batch.remaining += (digitCount - exponent);
                        nextVector++;
                        if (++batch.vectorCount >= 8) {
                            if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                goto error;
                            }
                            nextVector = vectors;
                        }
                    }
                }
            } else {
                if (digitCount > 1 || flags & 1) {
                    prefix[0] = *text++;
                    prefix[1] = '.';
                    {
                        nextVector->base = (u8 *)(prefix);
                        nextVector->length = (2);
                        batch.remaining += (2);
                        nextVector++;
                        if (++batch.vectorCount >= 8) {
                            if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                goto error;
                            }
                            nextVector = vectors;
                        }
                    }
                    if (floatValue || flags & 1 == 0) {
                        {
                            nextVector->base = (u8 *)(text);
                            nextVector->length = (digitCount - 1);
                            batch.remaining += (digitCount - 1);
                            nextVector++;
                            if (++batch.vectorCount >= 8) {
                                if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                    goto error;
                                }
                                nextVector = vectors;
                            }
                        }
                    } else {
                        if ((length = (digitCount - 1)) > 0) {
                            while (length > 16) {
                                {
                                    nextVector->base = (u8 *)(mp_format_zeros);
                                    nextVector->length = (16);
                                    batch.remaining += (16);
                                    nextVector++;
                                    if (++batch.vectorCount >= 8) {
                                        if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                            goto error;
                                        }
                                        nextVector = vectors;
                                    }
                                }
                                length -= 16;
                            }
                            {
                                nextVector->base = (u8 *)(mp_format_zeros);
                                nextVector->length = (length);
                                batch.remaining += (length);
                                nextVector++;
                                if (++batch.vectorCount >= 8) {
                                    if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                        goto error;
                                    }
                                    nextVector = vectors;
                                }
                            }
                        }
                    }
                } else {
                    {
                        nextVector->base = (u8 *)(text);
                        nextVector->length = (1);
                        batch.remaining += (1);
                        nextVector++;
                        if (++batch.vectorCount >= 8) {
                            if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                goto error;
                            }
                            nextVector = vectors;
                        }
                    }
                }
                {
                    nextVector->base = (u8 *)(exponentText);
                    nextVector->length = (exponentLength);
                    batch.remaining += (exponentLength);
                    nextVector++;
                    if (++batch.vectorCount >= 8) {
                        if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                            goto error;
                        }
                        nextVector = vectors;
                    }
                }
            }
        }
        if (flags & 4) {
            if ((length = (width - fieldSize)) > 0) {
                while (length > 16) {
                    {
                        nextVector->base = (u8 *)(mp_format_spaces);
                        nextVector->length = (16);
                        batch.remaining += (16);
                        nextVector++;
                        if (++batch.vectorCount >= 8) {
                            if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                                goto error;
                            }
                            nextVector = vectors;
                        }
                    }
                    length -= 16;
                }
                {
                    nextVector->base = (u8 *)(mp_format_spaces);
                    nextVector->length = (length);
                    batch.remaining += (length);
                    nextVector++;
                    if (++batch.vectorCount >= 8) {
                        if (format_flush((OutputStream_118E78 *)stream, &batch)) {
                            goto error;
                        }
                        nextVector = vectors;
                    }
                }
            }
        }
        count += width > fieldSize ? width : fieldSize;
        if (batch.remaining && format_flush((OutputStream_118E78 *)stream, &batch)) {
            goto error;
        }
        batch.vectorCount = 0;
        nextVector = vectors;
    }
done:
    if (batch.remaining && format_flush((OutputStream_118E78 *)stream, &batch)) {
        goto error;
    }
    batch.vectorCount = 0;
    nextVector = vectors;
error:
    return (stream->flags & 0x40) ? -1 : count;
}
/* localdecomp:end format_r */

/* localdecomp:start format_decimal_digits */
typedef union {
    double value;
    struct {
        s32 low;
        s32 high;
    } writeSpace;
} DoubleBits_11E560;
extern char *dtoa_r();

/*
 * Convert value for the requested floating conversion in context. Use precision and flags to
 * restore required trailing zeros. Return the digits and report sign, decimalPoint and length.
 */
char *format_decimal_digits(void *context, double value, s32 precision, s32 flags, char *sign, s32 *decimalPoint, s32 conversion, s32 *length)
{
    DoubleBits_11E560 parts;
    s32 mode;
    s32 negative;
    char *digits;
    char *requiredEnd;
    char *end;

    if (conversion == 'f') {
        mode = 3;
    } else {
        if (conversion == 'e' || conversion == 'E') {
            precision++;
        }
        mode = 2;
    }
    parts.value = value;
    /* Test the sign bit before conversion so negative zero keeps its sign. */
    if (parts.writeSpace.high < 0) {
        value = -value;
        *sign = '-';
    } else {
        *sign = 0;
    }
    digits = dtoa_r(context, value, mode, precision, decimalPoint, &negative, &end);
    if ((conversion != 'g' && conversion != 'G') || (flags & 1)) {
        requiredEnd = digits + precision;
        if (conversion == 'f') {
            if (*digits == '0' && value) {
                *decimalPoint = -precision + 1;
            }
            requiredEnd += *decimalPoint;
        }
        if (value == 0) {
            end = requiredEnd;
        }
        while (end < requiredEnd) {
            *end++ = '0';
        }
    }
    *length = end - digits;
    return digits;
}
/* localdecomp:end format_decimal_digits */

/* localdecomp:start format_exponent */
/*
 * Append letter, the sign of exponent and at least two decimal digits to destination. Return the
 * number of bytes written.
 */
s32 format_exponent(char *destination, s32 exponent, s32 letter)
{
    char *cursor;
    char *start;
    char digits[308];

    cursor = destination;
    *cursor++ = letter;
    if (exponent < 0) {
        exponent = -exponent;
        *cursor++ = '-';
    } else {
        *cursor++ = '+';
    }
    start = digits + 308;
    if (exponent > 9) {
        do {
            *--start = exponent % 10 + '0';
        } while ((exponent /= 10) > 9);
        *--start = exponent + '0';
        for (; start < digits + 308; *cursor++ = *start++) {
        }
    } else {
        *cursor++ = '0';
        *cursor++ = exponent + '0';
    }
    return cursor - destination;
}
/* localdecomp:end format_exponent */
TEXT_FILL(1);
