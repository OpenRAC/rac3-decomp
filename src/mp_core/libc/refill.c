#include "common.h"
#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 stdio_refill(StdioFile *);
typedef struct StreamContext_00118720 {
    u8 pad0[0x38];
    void *cleanup;
} StreamContext_00118720;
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
/* --- end of declarations from other files --- */

extern s32 func_0011A8A0(void *);

/* localdecomp:start stdio_flush_line_output */
/* stdio_flush_line_output: Flush file if open for line buffered output before a blocking
 * read. Return the flush status or zero if skipped. */
s32 stdio_flush_line_output(StreamFile_00118720 *file) {
    if ((file->flags & 9) == 9) {
        return func_0011A8A0(file);
    }
    return 0;
}
/* localdecomp:end stdio_flush_line_output */

extern void *mp_libc_context[];
extern void stdio_init(void *);
extern s32 func_0011A8A0(void *);
extern void free_r(void *, void *);
extern void stdio_make_buffer(void *);
extern s32 stdio_walk_files(void *, void *);
extern s32 stdio_flush_line_output(StreamFile_00118720 *);

/* localdecomp:start stdio_refill */
/* stdio_refill: Prepare stream for reading and restore any saved input after pushback. Return
 * zero with input available or -1 on failure or end of file. */
s32 stdio_refill(StdioFile *stream) {
    do {
        if (stream->context == 0)
            stream->context = mp_libc_context[0];
        if (!stream->context->initialized)
            stdio_init(stream->context);
    } while (0);
    stream->available = 0;
    if (stream->flags & 0x20)
        return -1;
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
    } else {
        if (stream->ungetBuffer != 0) {
            if (stream->ungetBuffer != stream->ungetStorage)
                free_r(stream->context, stream->ungetBuffer);
            stream->ungetBuffer = 0;
            if ((stream->available = stream->savedUnread) != 0) {
                stream->current = stream->savedCursor;
                return 0;
            }
        }
    }
    if (stream->buffer == 0)
        stdio_make_buffer(stream);
    if (stream->flags & 3)
        stdio_walk_files(stream->context, stdio_flush_line_output);
    stream->current = stream->buffer;
    stream->available = stream->read(stream->cookie, stream->current, stream->size);
    stream->flags &= ~0x2000;
    /* A zero length read sets EOF. A negative length sets the error flag. */
    if (stream->available <= 0) {
        if (stream->available == 0)
            stream->flags |= 0x20;
        else {
            stream->available = 0;
            stream->flags |= 0x40;
        }
        return -1;
    }
    return 0;
}
/* localdecomp:end stdio_refill */
TEXT_FILL(1);
/* localdecomp:start func_0011F998 */
typedef union {
    double value;
    struct {
        u32 low;
        u32 high;
    } parts;
} DoubleBits_11F998;

/* copysign: Return the magnitude of the first double with the sign bit of signSource. */
double func_0011F998(double magnitude, double signSource) {
    u32 magnitudeHigh, signHigh;
    do {
        DoubleBits_11F998 input;
        input.value = magnitude;
        magnitudeHigh = input.parts.high;
    } while (0);
    do {
        DoubleBits_11F998 input;
        input.value = signSource;
        signHigh = input.parts.high;
    } while (0);
    do {
        DoubleBits_11F998 result;
        result.value = magnitude;
        result.parts.high = (magnitudeHigh & 0x7fffffff) | (signHigh & 0x80000000);
        magnitude = result.value;
    } while (0);
    return magnitude;
}
/* localdecomp:end func_0011F998 */
TEXT_FILL(1);
