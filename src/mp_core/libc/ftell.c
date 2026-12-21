#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *mp_libc_context[];
extern void stdio_init(void *);
extern s32 func_0011A8A0(StdioFile *);

/* localdecomp:start func_0011BA80 */
/* ftell: Return the logical byte position in stream or -1 on failure. Account for pushback,
 * unread data and pending output. */
long func_0011BA80(StdioFile *stream) {
    long position;

    do {
        if (!stream->context)
            stream->context = mp_libc_context[0];
        if (!stream->context->initialized) {
            stdio_init(stream->context);
        }
    } while (0);

    if (stream->seek == 0) {
        stream->context->error = 29;
        return -1L;
    }
    (void)func_0011A8A0(stream);

    if (stream->flags & 0x1000) {
        position = stream->offset;
        goto adjust;
    }
    position = (*stream->seek)(stream->cookie, 0L, 1);
    if (position == -1L) {
        return -1L;
    }

adjust:
    if (stream->flags & 4) {
        position -= stream->available;
        if (stream->ungetBuffer != 0)
            position -= stream->savedUnread;
    } else if ((stream->flags & 8) != 0 && stream->current != 0) {
        position += stream->current - stream->buffer;
    }
    return position;
}
/* localdecomp:end func_0011BA80 */
TEXT_FILL(1);
