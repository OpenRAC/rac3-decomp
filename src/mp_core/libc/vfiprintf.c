#include "common.h"
#include "structs/mp_libc_format.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 stdio_write_vectors(void *, void *);
extern s32 func_00120884();
/* --- end of declarations from other files --- */

/* localdecomp:start integer_format_flush */
/* integer_format_flush: Write the integer formatter's pending vectors to stream and reset
 * batch. Return zero if empty or the vector write status. */
s32 integer_format_flush(OutputStream_118E78 *stream, OutputBatch_118E78 *batch) {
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
/* localdecomp:end integer_format_flush */

/* localdecomp:start integer_format_buffered */
typedef struct StreamFile_00118720 {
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
} StreamFile_00118720;
extern s32 func_0011A8A0(StreamFile_00118720 *);
typedef __builtin_va_list va_list_001226D0;
extern s32 func_001227D0_00122718(FormatFile_118838 *, const char *, va_list_001226D0);
typedef struct FormatBuffer_0011C050 {
    u8 *start;
    int capacity;
} FormatBuffer_0011C050;
typedef struct FormatStream_0011C050 {
    u8 *cursor;
    int unread;
    int space;
    short mode;
    short descriptor;
    FormatBuffer_0011C050 buffer;
    int lineLimit;
    void *userData;
    int (*readFn)();
    int (*writeFn)();
    int (*seekFn)();
    int (*closeFn)();
    FormatBuffer_0011C050 pushback;
    u8 *savedPosition;
    int savedCount;
    u8 pushbackBytes[3];
    u8 singleByte[1];
    FormatBuffer_0011C050 lineBuffer;
    int blockSize;
    int position;
    StreamContext_00118720 *context;
} FormatStream_0011C050;

/* integer_format_buffered: Give unbuffered output a temporary 1024 byte stream while printing
 * format with arguments. Return the character count or -1 on failure. */
s32 integer_format_buffered(FormatFile_118838 *output, const char *format, va_list_001226D0 arguments)
{
    FormatStream_0011C050 *stream = (FormatStream_0011C050 *)output;
    s32 count;
    FormatStream_0011C050 temporary;
    u8 buffer[1024];

    temporary.context = stream->context;
    temporary.mode = stream->mode & ~2;
    temporary.descriptor = stream->descriptor;
    temporary.userData = stream->userData;
    temporary.writeFn = stream->writeFn;
    temporary.buffer.start = temporary.cursor = buffer;
    temporary.buffer.capacity = temporary.space = sizeof(buffer);
    temporary.lineLimit = 0;
    count = func_001227D0_00122718((FormatFile_118838 *)&temporary, format, arguments);
    if (count >= 0 && func_0011A8A0((StreamFile_00118720 *)&temporary)) {
        count = -1;
    }
    if (temporary.mode & 0x40) {
        stream->mode |= 0x40;
    }
    return count;
}
/* localdecomp:end integer_format_buffered */

/* localdecomp:start func_001227D0 */
extern void *mp_libc_context[];
extern void stdio_init(void *);
typedef __builtin_va_list va_list_001227D0;
extern s32 integer_format_r_001227D0(void *, FormatFile_118838 *, const char *, va_list_001227D0);

/* vfiprintf: Initialize stream if needed and apply the integer formatter to format and
 * arguments. Return the character count or -1. */
s32 func_001227D0(FormatFile_118838 *stream, const char *format, va_list_001227D0 arguments)
{
    do {
        if (stream->context == 0) {
            stream->context = mp_libc_context[0];
        }
        if (((StreamContext_00118720 *)stream->context)->cleanup == 0) {
            stdio_init(stream->context);
        }
    } while (0);
    return integer_format_r_001227D0(stream->context, stream, format, arguments);
}
/* localdecomp:end func_001227D0 */

typedef __builtin_va_list va_list_11AF48;
extern void *mp_libc_context[];
extern s32 mp_multibyte_limit[];
extern s32 stdio_prepare_write(OutputStream_118E78 *);
extern u8 *func_0011D20C(u8 *, s32, u32);
extern s32 integer_format_flush(OutputStream_118E78 *, OutputBatch_118E78 *);
extern s32 integer_format_buffered(FormatFile_118838 *, const char *, va_list_001226D0);

/* localdecomp:start integer_format_r */
extern char mp_integer_spaces[];
extern char mp_integer_zeros[];
extern char mp_integer_lower_hex[];
extern char mp_integer_null_text[];
extern char mp_integer_upper_hex[];
extern char mp_integer_base_error[];

/* integer_format_r: Format integers, pointers, characters and strings from arguments onto
 * stream in context. Follow formatString and return the character count or -1 on stream
 * error. */
s32 integer_format_r(void *context, FormatFile_118838 *stream, const char *formatString, va_list_11AF48 arguments)
{
    extern s32 mbtowc_r();
    extern s32 func_00120884();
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
    char sign;
    s32 wideChar;
    s32 state;
    u64 magnitude;
    enum { OCT, DEC, HEX } base;
    s32 digitPrecision;
    s32 fieldSize;
    s32 size;
    char *hexDigits;
    OutputBatch_118E78 batch;
    OutputVector_118E78 vectors[8];
    char buffer[40];
    char prefix[2];

    state = 0;
    if (!(stream->flags & 8) || stream->buffer == 0) {
        if (stdio_prepare_write((OutputStream_118E78 *)stream)) {
            return -1;
        }
    }
    if ((stream->flags & 0x1A) == 0xA && stream->descriptor >= 0) {
        return integer_format_buffered((FormatStream_0011CDC0 *)stream, formatString, arguments);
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
                    if (integer_format_flush((OutputStream_118E78 *)stream, &batch)) {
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
        /* Flags and width return to the format scan until a conversion letter selects the
         * output. */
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
            hexDigits = mp_integer_lower_hex;
            flags |= 2;
            conversion = 'x';
            goto nosign;
        case 's':
            if ((text = __builtin_va_arg(arguments, char *)) == 0) {
                text = mp_integer_null_text;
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
            hexDigits = mp_integer_upper_hex;
            goto hex;
        case 'x':
            hexDigits = mp_integer_lower_hex;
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
            text = buffer + 40;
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
                    text = mp_integer_base_error;
                    size = func_00120884(text);
                    goto skipsize;
                }
            }
            size = buffer + 40 - text;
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
                        nextVector->base = (u8 *)(mp_integer_spaces);
                        nextVector->length = (16);
                        batch.remaining += (16);
                        nextVector++;
                        if (++batch.vectorCount >= 8) {
                            if (integer_format_flush((OutputStream_118E78 *)stream, &batch)) {
                                goto error;
                            }
                            nextVector = vectors;
                        }
                    }
                    length -= 16;
                }
                {
                    nextVector->base = (u8 *)(mp_integer_spaces);
                    nextVector->length = (length);
                    batch.remaining += (length);
                    nextVector++;
                    if (++batch.vectorCount >= 8) {
                        if (integer_format_flush((OutputStream_118E78 *)stream, &batch)) {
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
                    if (integer_format_flush((OutputStream_118E78 *)stream, &batch)) {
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
                    if (integer_format_flush((OutputStream_118E78 *)stream, &batch)) {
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
                        nextVector->base = (u8 *)(mp_integer_zeros);
                        nextVector->length = (16);
                        batch.remaining += (16);
                        nextVector++;
                        if (++batch.vectorCount >= 8) {
                            if (integer_format_flush((OutputStream_118E78 *)stream, &batch)) {
                                goto error;
                            }
                            nextVector = vectors;
                        }
                    }
                    length -= 16;
                }
                {
                    nextVector->base = (u8 *)(mp_integer_zeros);
                    nextVector->length = (length);
                    batch.remaining += (length);
                    nextVector++;
                    if (++batch.vectorCount >= 8) {
                        if (integer_format_flush((OutputStream_118E78 *)stream, &batch)) {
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
                    nextVector->base = (u8 *)(mp_integer_zeros);
                    nextVector->length = (16);
                    batch.remaining += (16);
                    nextVector++;
                    if (++batch.vectorCount >= 8) {
                        if (integer_format_flush((OutputStream_118E78 *)stream, &batch)) {
                            goto error;
                        }
                        nextVector = vectors;
                    }
                }
                length -= 16;
            }
            {
                nextVector->base = (u8 *)(mp_integer_zeros);
                nextVector->length = (length);
                batch.remaining += (length);
                nextVector++;
                if (++batch.vectorCount >= 8) {
                    if (integer_format_flush((OutputStream_118E78 *)stream, &batch)) {
                        goto error;
                    }
                    nextVector = vectors;
                }
            }
        }
        {
            nextVector->base = (u8 *)(text);
            nextVector->length = (size);
            batch.remaining += (size);
            nextVector++;
            if (++batch.vectorCount >= 8) {
                if (integer_format_flush((OutputStream_118E78 *)stream, &batch)) {
                    goto error;
                }
                nextVector = vectors;
            }
        }
        if (flags & 4) {
            if ((length = (width - fieldSize)) > 0) {
                while (length > 16) {
                    {
                        nextVector->base = (u8 *)(mp_integer_spaces);
                        nextVector->length = (16);
                        batch.remaining += (16);
                        nextVector++;
                        if (++batch.vectorCount >= 8) {
                            if (integer_format_flush((OutputStream_118E78 *)stream, &batch)) {
                                goto error;
                            }
                            nextVector = vectors;
                        }
                    }
                    length -= 16;
                }
                {
                    nextVector->base = (u8 *)(mp_integer_spaces);
                    nextVector->length = (length);
                    batch.remaining += (length);
                    nextVector++;
                    if (++batch.vectorCount >= 8) {
                        if (integer_format_flush((OutputStream_118E78 *)stream, &batch)) {
                            goto error;
                        }
                        nextVector = vectors;
                    }
                }
            }
        }
        count += width > fieldSize ? width : fieldSize;
        if (batch.remaining && integer_format_flush((OutputStream_118E78 *)stream, &batch)) {
            goto error;
        }
        batch.vectorCount = 0;
        nextVector = vectors;
    }
done:
    if (batch.remaining && integer_format_flush((OutputStream_118E78 *)stream, &batch)) {
        goto error;
    }
    batch.vectorCount = 0;
    nextVector = vectors;
error:
    return (stream->flags & 0x40) ? -1 : count;
}
/* localdecomp:end integer_format_r */
