#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start stdio_parse_mode */
/* stdio_parse_mode: Translate mode into descriptor flags at openFlags and return the stream
 * flags. An invalid initial letter sets error 22 in context and returns zero. */
s32 stdio_parse_mode(StdioState *context, const char *mode, s32 *openFlags)
{
    s32 streamFlags, accessMode, creationFlags;

    switch (mode[0]) {
    case 'r':
        streamFlags = 4;
        accessMode = 0;
        creationFlags = 0;
        break;
    case 'w':
        streamFlags = 8;
        accessMode = 1;
        creationFlags = 0x600;
        break;
    case 'a':
        streamFlags = 0x108;
        accessMode = 1;
        creationFlags = 0x208;
        break;
    default:
        context->error = 0x16;
        return 0;
    }
    if (mode[1] != 0 && (mode[1] == '+' || mode[2] == '+')) {
        streamFlags = 0x10;
        accessMode = 2;
    }
    *openFlags = accessMode | creationFlags;
    return streamFlags;
}
/* localdecomp:end stdio_parse_mode */

extern s32 stdio_parse_mode(StdioState *, const char *, s32 *);
extern StdioFile *stdio_reserve_file(StdioState *);
extern s32 open_r(void *, const char *, s32, s32);
extern s32 stdio_read_cookie(void *, void *, s32);
extern s32 stdio_write_cookie(void *, char *, s32);
extern long stdio_seek_cookie(void *, s32, s32);
extern s32 stdio_close_cookie(void *);
extern s32 func_0011B570(StdioFile *, s32, s32);

/* localdecomp:start fopen_r */
/* fopen_r: Open path with mode in context. Return a stream with descriptor callbacks or null
 * on failure. Append streams start at end of file. */
StdioFile *fopen_r(StdioState *context, const char *path, const char *mode) {
    StdioFile *stream;
    s32 flags;
    s32 openFlags;
    s32 descriptor;

    if ((flags = stdio_parse_mode(context, mode, &openFlags)) == 0) {
        return 0;
    }
    if ((stream = stdio_reserve_file(context)) == 0) {
        return 0;
    }
    if ((descriptor = open_r(stream->context, path, openFlags, 0666)) < 0) {
        stream->flags = 0;
        return 0;
    }
    stream->file = descriptor;
    stream->flags = flags;
    stream->cookie = stream;
    stream->read = stdio_read_cookie;
    stream->write = stdio_write_cookie;
    stream->seek = stdio_seek_cookie;
    stream->close = stdio_close_cookie;
    if (flags & 0x100) {
        func_0011B570(stream, 0, 2);
    }
    return stream;
}
/* localdecomp:end fopen_r */

extern void *mp_libc_context[];
extern StdioFile *fopen_r(StdioState *, const char *, const char *);

/* localdecomp:start func_0011AF68 */
/* fopen: Open path in mode using the current context. Return the new stream or null. */
StdioFile *func_0011AF68(const char *path, const char *mode) {
    return fopen_r(mp_libc_context[0], path, mode);
}
/* localdecomp:end func_0011AF68 */
TEXT_FILL(1);
