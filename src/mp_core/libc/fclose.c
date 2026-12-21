#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *mp_libc_context[];
extern void stdio_init(void *);
extern s32 func_0011A8A0(StdioFile *);
extern void free_r(void *, void *);

/* localdecomp:start func_0011A7A0 */
/* fclose: Flush and close stream. Free its owned buffers and release the slot. Return zero
 * for success or an unused stream, or -1 on a flush or close error. */
s32 func_0011A7A0(StdioFile *stream) {
    s32 result;

    if (stream == 0) {
        return 0;
    }

    if (stream->context == 0)
        stream->context = mp_libc_context[0];
    if (!stream->context->initialized) {
        stdio_init(stream->context);
    }

    if (stream->flags == 0) {
        return 0;
    }

    result = 0;
    if (stream->flags & 8)
        result = func_0011A8A0(stream);

    if (stream->close != 0 && stream->close(stream->cookie) < 0)
        result = -1;

    /* Only free the main buffer when the library owns it. */
    if (stream->flags & 0x80) {
        free_r(stream->context, stream->buffer);
    }

    if (stream->ungetBuffer != 0) {
        if (stream->ungetBuffer != stream->ungetStorage) {
            free_r(stream->context, stream->ungetBuffer);
        }
        stream->ungetBuffer = 0;
    }

    if (stream->lineBuffer != 0) {
        free_r(stream->context, stream->lineBuffer);
        stream->lineBuffer = 0;
    }

    stream->flags = 0;
    return result;
}
/* localdecomp:end func_0011A7A0 */

extern void *mp_libc_context[];
extern void stdio_init(void *);
extern s32 stdio_walk_files(void *, void *);

/* localdecomp:start func_0011A8A0 */
/* fflush: Drain pending output from stream, or flush all streams for a null argument. Return
 * zero on success or -1 on a write failure. */
s32 func_0011A8A0(StdioFile *stream) {
    u8 *cursor;
    s32 remaining;
    s32 flagsOrWritten;

    if (stream == 0) {
        return stdio_walk_files(mp_libc_context[0], func_0011A8A0);
    }
    do {
        if (stream->context == 0)
            stream->context = mp_libc_context[0];
        if (!stream->context->initialized)
            stdio_init(stream->context);
    } while (0);
    flagsOrWritten = stream->flags;
    if ((flagsOrWritten & 8) == 0 || (cursor = stream->buffer) == 0) {
        return 0;
    }
    remaining = stream->current - cursor;
    stream->current = cursor;
    /* Line buffered and unbuffered streams must go through the write path again. */
    stream->writeSpace = (flagsOrWritten & 3) ? 0 : stream->size;
    while (remaining > 0) {
        flagsOrWritten = stream->write(stream->cookie, (char *)cursor, remaining);
        if (flagsOrWritten <= 0) {
            stream->flags |= 0x40;
            return -1;
        }
        cursor += flagsOrWritten;
        remaining -= flagsOrWritten;
    }
    return 0;
}
/* localdecomp:end func_0011A8A0 */
TEXT_FILL(1);
