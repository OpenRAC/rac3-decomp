#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_0011F818(StdioFile *);
extern u8 *func_0011D20C(u8 *, s32, u32);
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start func_0011A9B8 */
char *func_0011A9B8(char *buffer, s32 size, StdioFile *stream) {
    u32 len;
    char *dst = buffer;
    u8 *src;
    u8 *newline;

    if (size <= 1) {
        return 0;
    }
    --size;
    do {
        if ((len = stream->available) == 0) {
            if (func_0011F818(stream)) {
                if (dst == buffer) {
                    return 0;
                }
                break;
            }
            len = stream->available;
        }
        src = stream->current;
        if (len > (u32)size)
            len = size;
        newline = func_0011D20C(src, 10, len);
        if (newline != 0) {
            len = ++newline - src;
            stream->available -= len;
            stream->current = newline;
            func_0011D380(dst, src, len);
            dst[len] = 0;
            return buffer;
        }
        stream->available -= len;
        stream->current += len;
        func_0011D380(dst, src, len);
        dst += len;
        size -= len;
    } while (size != 0);
    *dst = 0;
    return buffer;
}
/* localdecomp:end func_0011A9B8 */
