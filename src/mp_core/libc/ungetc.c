#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *malloc_r(void *, u32);
extern void *realloc_r(void *, void *, u32);
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start stdio_grow_pushback */
/* stdio_grow_pushback: Grow the pushback area of stream, moving pending bytes to the high
 * end. Return zero or -1 on allocation failure. */
s32 stdio_grow_pushback(StdioFile *stream) {
    u8 *buffer;
    s32 oldSize;
    u32 newSize;

    if (stream->ungetBuffer == stream->ungetStorage) {
        buffer = malloc_r(stream->context, 1024);
        if (buffer == 0) {
            return -1;
        }
        stream->ungetBuffer = buffer;
        stream->ungetSize = 1024;
        /* Pushback grows backwards. The three saved bytes go at the end of the new 1024 byte
         * buffer. */
        buffer += 1021;
        for (oldSize = 3; --oldSize >= 0;)
            buffer[oldSize] = stream->ungetStorage[oldSize];
        stream->current = buffer;
        return 0;
    }

    oldSize = stream->ungetSize;
    newSize = (u32)oldSize << 1;
    buffer = realloc_r(stream->context, stream->ungetBuffer, newSize);
    if (buffer == 0) {
        return -1;
    }
    func_0011D380(buffer + oldSize, buffer, oldSize);
    stream->current = buffer + oldSize;
    stream->ungetBuffer = buffer;
    stream->ungetSize = newSize;
    return 0;
}
/* localdecomp:end stdio_grow_pushback */

extern void *mp_libc_context[];
extern void stdio_init(void *);
extern s32 func_0011A8A0(StdioFile *);
extern s32 stdio_grow_pushback(StdioFile *);

/* localdecomp:start func_00122548 */
/* ungetc: Put character back on stream and clear EOF. Return the pushed byte or -1 if it
 * cannot be saved. */
s32 func_00122548(s32 character, StdioFile *stream) {
    if (character == -1)
        return -1;

    do {
        if (stream->context == 0)
            stream->context = mp_libc_context[0];
        if (!stream->context->initialized)
            stdio_init(stream->context);
    } while (0);

    stream->flags &= ~0x20;

    if ((stream->flags & 4) == 0) {
        if ((stream->flags & 0x10) == 0)
            return -1;
        if (stream->flags & 8) {
            if (func_0011A8A0(stream))
                return -1;
            stream->flags &= ~8;
            stream->writeSpace = 0;
            stream->lineSize = 0;
        }
        stream->flags |= 4;
    }
    character = (u8)character;

    if (stream->ungetBuffer != 0) {
        if (stream->available >= stream->ungetSize && stdio_grow_pushback(stream))
            return -1;
        *--stream->current = character;
        stream->available++;
        return character;
    }

    /* A matching byte immediately before the cursor needs no extra storage. */
    if (stream->buffer != 0 && stream->current > stream->buffer && stream->current[-1] == character) {
        stream->current--;
        stream->available++;
        return character;
    }

    stream->savedUnread = stream->available;
    stream->savedCursor = stream->current;
    stream->ungetBuffer = stream->ungetStorage;
    stream->ungetSize = 3;
    stream->ungetStorage[3 - 1] = character;
    stream->current = &stream->ungetStorage[3 - 1];
    stream->available = 1;
    return character;
}
/* localdecomp:end func_00122548 */
