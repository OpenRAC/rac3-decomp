#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 stdio_read_cookie();
extern s32 stdio_write_cookie();
extern long stdio_seek_cookie();
extern s32 stdio_close_cookie();
extern s32 stdio_read_cookie(void *, void *, s32);
extern s32 stdio_write_cookie(void *, char *, s32);
extern long stdio_seek_cookie(void *, s32, s32);
extern s32 stdio_close_cookie(void *);
extern s32 func_00120884();
/* --- end of declarations from other files --- */

/* localdecomp:start stdio_read_cookie */
typedef struct {
    u8 pad0[0xC];
    u16 flags;
    s16 descriptor;
    u8 pad10[0x40];
    s32 cachedOffset;
    void *context;
} ReadStream_11B378;
extern long read_r(void *, s32, void *, s32);
/* stdio_read_cookie: Read up to bytes into buffer from the stream in cookie. Return the count
 * or -1. Advance the cached offset or invalidate it on error. */
s32 stdio_read_cookie(void *cookie, void *buffer, s32 bytes) {
    ReadStream_11B378 *stream = cookie;
    s32 result = read_r(stream->context, stream->descriptor, buffer, bytes);
    if (result >= 0) {
        stream->cachedOffset += result;
    } else {
        stream->flags &= ~0x1000;
    }
    return result;
}
/* localdecomp:end stdio_read_cookie */

/* localdecomp:start stdio_write_cookie */
typedef struct {
    u8 pad0[0xC];
    u16 flags;
    s16 descriptor;
    u8 pad10[0x44];
    void *context;
} WriteStream_11B3E0;
extern long lseek_r(void *, s32, s32, s32);
extern long write_r_001201F0(void *, s32, char *, s32);
/* stdio_write_cookie: Write bytes from buffer to the stream in cookie, seeking to the end in
 * append mode. Invalidate the cached offset and return the write result. */
s32 stdio_write_cookie(void *cookie, char *buffer, s32 bytes) {
    register WriteStream_11B3E0 *stream = cookie;
    if (stream->flags & 0x100)
        lseek_r(stream->context, stream->descriptor, 0, 2);
    stream->flags &= ~0x1000;
    return write_r_001201F0(stream->context, stream->descriptor, buffer, bytes);
}
/* localdecomp:end stdio_write_cookie */

/* localdecomp:start stdio_seek_cookie */
extern long lseek_r(void *, s32, s32, s32);
typedef struct SeekStream_0011B460 {
    u8 pad0[0xC];
    u16 flags;
    s16 descriptor;
    u8 pad10[0x50 - 0x10];
    s32 offset;
    void *state;
} SeekStream_0011B460;

/* stdio_seek_cookie: Seek the stream in cookie by displacement from whence. Cache and return
 * the position or clear the valid flag and return -1. */
long stdio_seek_cookie(void *cookie, s32 displacement, s32 whence)
{
    SeekStream_0011B460 *stream = cookie;
    extern long lseek_r(void *, s32, s32, s32);
    long position;

    position = lseek_r(stream->state, stream->descriptor, displacement, whence);
    if (position == -1) {
        stream->flags &= ~0x1000;
    } else {
        stream->flags |= 0x1000;
        stream->offset = position;
    }
    return position;
}
/* localdecomp:end stdio_seek_cookie */

/* localdecomp:start stdio_close_cookie */
typedef struct { u8 *current; s32 available; s32 writeSpace; s16 flags; s16 descriptor; u8 *buffer; s32 size; s32 lineSize; void *cookie; void *read; void *write; void *seek; void *close; u8 pad[0x24]; void *context; } CloseStream_118838;

extern s32 close_r(void *, s32);

/* stdio_close_cookie: Close the descriptor of the stream in cookie and return the underlying
 * close status. */
s32 stdio_close_cookie(void *cookie) {
    CloseStream_118838 *stream = cookie;
    return close_r(stream->context, stream->descriptor);
}
/* localdecomp:end stdio_close_cookie */
/* strcat: Append the source string to the destination and return the destination. The line
 * builder uses this after finding the current end. */
ASM_FUNC("asm/mp_core/handwritten", func_001202F4);
/* MMI byte search using pcpyld, pxor, psubb and packed masks. */
/* strchr: Return the first occurrence of a character in a string or null. The word parser
 * looks for a space. */
ASM_FUNC("asm/mp_core/handwritten", func_00120420);
/* strcmp: Return the ordering of two terminated strings at their first differing byte. */
ASM_FUNC("asm/mp_core/handwritten", func_001205B0);
/* strcpy: Copy the source string including its terminator and return the destination. */
ASM_FUNC("asm/mp_core/handwritten", func_001206F4);
/* localdecomp:start func_00120808 */
/* strcspn: Return the length of the initial span of text containing no character from reject. */
u32 func_00120808(const char *text, const char *reject) {
    const char *start = text;
    const char *candidate;

    while (*text) {
        for (candidate = reject; *candidate; candidate++) {
            if (*text == *candidate)
                break;
        }
        if (*candidate)
            break;
        text++;
    }
    return text - start;
}
/* localdecomp:end func_00120808 */
/* strlen: Return the byte length of a string before its terminator. The string scanner uses
 * it as the readable byte count. */
ASM_FUNC("asm/mp_core/handwritten", func_00120884);
TEXT_FILL(1);
/* MMI string scan using quadword loads, pcpyld, psubb and pnor. */
/* strncat: Append a bounded source string and return the destination. The URL builder
 * supplies the destination, path and limit. */
ASM_FUNC("asm/mp_core/handwritten", func_001209C0);
TEXT_FILL(1);
