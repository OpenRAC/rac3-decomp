#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 stdio_refill(StdioFile *);
extern u8 *func_0011D20C(u8 *, s32, u32);
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start func_0011A9B8 */
/* fgets: Read through a newline or up to size minus one bytes from stream. Terminate buffer
 * and return it, or return null for size below two or no input. */
char *func_0011A9B8(char *buffer, s32 size, StdioFile *stream) {
    u32 length;
    char *output = buffer;
    u8 *input;
    u8 *newline;

    if (size <= 1) {
        return 0;
    }
    --size;
    do {
        if ((length = stream->available) == 0) {
            if (stdio_refill(stream)) {
                if (output == buffer) {
                    return 0;
                }
                break;
            }
            length = stream->available;
        }
        input = stream->current;
        if (length > (u32)size)
            length = size;
        newline = func_0011D20C(input, 10, length);
        if (newline != 0) {
            length = ++newline - input;
            stream->available -= length;
            stream->current = newline;
            func_0011D380(output, input, length);
            output[length] = 0;
            return buffer;
        }
        stream->available -= length;
        stream->current += length;
        func_0011D380(output, input, length);
        output += length;
        size -= length;
    } while (size != 0);
    *output = 0;
    return buffer;
}
/* localdecomp:end func_0011A9B8 */
