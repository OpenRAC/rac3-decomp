#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *D_0019D880[];
extern void func_0011ACE8(void *);
extern s32 func_0011A8A0(StdioFile *);
extern void func_0011B108(void *, void *);

/* localdecomp:start func_0011A7A0 */
s32 func_0011A7A0(StdioFile *stream) {
    s32 result;

    if (stream == 0) {
        return 0;
    }

    if (stream->context == 0)
        stream->context = D_0019D880[0];
    if (!stream->context->initialized) {
        func_0011ACE8(stream->context);
    }

    if (stream->flags == 0) {
        return 0;
    }

    result = 0;
    if (stream->flags & 8)
        result = func_0011A8A0(stream);

    if (stream->close != 0 && stream->close(stream->cookie) < 0)
        result = -1;

    if (stream->flags & 0x80) {
        func_0011B108(stream->context, stream->buffer);
    }

    if (stream->ungetBuffer != 0) {
        if (stream->ungetBuffer != stream->ungetStorage) {
            func_0011B108(stream->context, stream->ungetBuffer);
        }
        stream->ungetBuffer = 0;
    }

    if (stream->lineBuffer != 0) {
        func_0011B108(stream->context, stream->lineBuffer);
        stream->lineBuffer = 0;
    }

    stream->flags = 0;
    return result;
}
/* localdecomp:end func_0011A7A0 */
