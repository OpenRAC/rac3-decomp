#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0011B570(StdioFile *, s32, s32);
/* --- end of declarations from other files --- */

typedef long (*SeekFn_11B570)(void *, long, s32);
typedef struct {
    u8 *current;
    s32 available;
    s32 writeSpace;
    s16 flags;
    s16 file;
    u8 *buffer;
    s32 size;
    s32 lineSize;
    void *cookie;
    void *read;
    void *write;
    SeekFn_11B570 seek;
    void *close;
    u8 *ungetBuffer;
    s32 ungetSize;
    u8 *savedCursor;
    s32 savedUnread;
    u8 ungetStorage[4];
    u8 *lineBuffer;
    s32 lineCapacity;
    s32 blockSize;
    s32 offset;
    StdioState *context;
} SeekStream_11B570;
typedef struct {
    s32 device;
    u32 mode;
    s32 pad08[2];
    long size;
    u8 pad18[0x58];
} FileStatus_11B570;
extern void *mp_libc_context[];
extern void stdio_init(void *);
extern s32 func_0011A8A0(StdioFile *);
extern void free_r(void *, void *);
extern void stdio_make_buffer();
extern s32 fstat_r(s32 *, s32, void *);
extern long stdio_seek_cookie(void *, s32, s32);
extern s32 stdio_refill(StdioFile *);

/* localdecomp:start func_0011B570 */
/* fseek: Seek stream by displacement from the origin selected by whence. Reuse buffered input
 * when possible. Return zero on success or -1 on failure. */
s32 func_0011B570(StdioFile *stream, s32 displacement, s32 whence) {
    StdioState *context;
    SeekFn_11B570 seek;
    long offset;
    long target, currentOffset;
    u32 buffered;
    FileStatus_11B570 status;
    s32 havePosition;

    offset = displacement;
    do {
        if (stream->context == 0)
            stream->context = mp_libc_context[0];
        if (!stream->context->initialized)
            stdio_init(stream->context);
    } while (0);
    context = stream->context;

    if (stream->flags & 0x100 && stream->flags & 8) {
        func_0011A8A0(stream);
    }

    if ((seek = (SeekFn_11B570)stream->seek) == 0) {
        context->error = 29;
        return -1;
    }

    switch (whence) {
    case 1:
        func_0011A8A0(stream);
        if (stream->flags & 0x1000)
            currentOffset = stream->offset;
        else {
            currentOffset = seek(stream->cookie, 0, 1);
            if (currentOffset == -1L)
                return -1;
        }
        if (stream->flags & 4) {
            currentOffset -= stream->available;
            if (stream->ungetBuffer != 0)
                currentOffset -= stream->savedUnread;
        } else if (stream->flags & 8 && stream->current != 0)
            currentOffset += stream->current - stream->buffer;

        offset += currentOffset;
        whence = 0;
        havePosition = 1;
        break;

    case 0:
    case 2:
        havePosition = 0;
        break;

    default:
        context->error = 22;
        return -1;
    }

    if (stream->buffer == 0)
        stdio_make_buffer(stream);
    if (stream->flags & (8 | 0x10 | 2 | 0x800))
        goto dumb;
    if ((stream->flags & 0x400) == 0) {
        if ((void *)seek != (void *)stdio_seek_cookie
            || stream->file < 0
            || fstat_r((s32 *)context, stream->file, &status)
            || (status.mode & 0xF000) != 0x8000) {
            stream->flags |= 0x800;
            goto dumb;
        }
        ((SeekStream_11B570 *)stream)->blockSize = 1024;
        stream->flags |= 0x400;
    }

    if (whence == 0)
        target = offset;
    else {
        if (fstat_r((s32 *)context, stream->file, &status))
            goto dumb;
        target = status.size + offset;
    }

    if (!havePosition) {
        if (stream->flags & 0x1000)
            currentOffset = stream->offset;
        else {
            currentOffset = seek(stream->cookie, 0L, 1);
            if (currentOffset == -1L)
                goto dumb;
        }
        currentOffset -= stream->available;
        if (stream->ungetBuffer != 0)
            currentOffset -= stream->savedUnread;
    }

    if (stream->ungetBuffer != 0) {
        currentOffset += stream->available;
        buffered = stream->savedCursor - stream->buffer;
        currentOffset -= buffered;
        buffered += stream->savedUnread;
    } else {
        buffered = stream->current - stream->buffer;
        currentOffset -= buffered;
        buffered += stream->available;
    }

    /* If the buffer has not been modified, a seek inside it needs no descriptor call. */
    if ((stream->flags & 0x2000) == 0 && target >= currentOffset && target < currentOffset + buffered) {
        s32 bufferOffset = target - currentOffset;

        stream->current = stream->buffer + bufferOffset;
        stream->available = buffered - bufferOffset;
        if (stream->ungetBuffer != 0) {
            if (stream->ungetBuffer != stream->ungetStorage)
                free_r(stream->context, stream->ungetBuffer);
            stream->ungetBuffer = 0;
        }
        stream->flags &= ~0x20;
        return 0;
    }

    currentOffset = target & ~(((SeekStream_11B570 *)stream)->blockSize - 1);
    if (seek(stream->cookie, currentOffset, 0) == -1L)
        goto dumb;
    stream->available = 0;
    if (stream->ungetBuffer != 0) {
        if (stream->ungetBuffer != stream->ungetStorage)
            free_r(stream->context, stream->ungetBuffer);
        stream->ungetBuffer = 0;
    }
    stream->flags &= ~0x20;
    buffered = target - currentOffset;
    if (buffered) {
        if (stdio_refill(stream) || stream->available < buffered)
            goto dumb;
        stream->available -= buffered;
        stream->current += buffered;
    }
    return 0;

dumb:
    if (func_0011A8A0(stream) || seek(stream->cookie, offset, whence) == -1L)
        return -1;
    if (stream->ungetBuffer != 0) {
        if (stream->ungetBuffer != stream->ungetStorage)
            free_r(stream->context, stream->ungetBuffer);
        stream->ungetBuffer = 0;
    }
    stream->current = stream->buffer;
    stream->available = 0;
    stream->flags &= ~0x20;
    return 0;
}
/* localdecomp:end func_0011B570 */
TEXT_FILL(1);
