#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *func_0011D380(void *, const void *, u32);
extern s32 stdio_refill(StdioFile *);

/* localdecomp:start func_0011AFE8 */
/* fread: Copy up to count elements of size bytes from stream into buffer. Refill as needed
 * and return the number of complete elements. */
u32 func_0011AFE8(void *buffer, u32 size, u32 count, StdioFile *stream) {
    u32 remaining;
    u32 total;
    u32 available;
    u8 *output;

    if ((remaining = count * size) == 0) {
        return 0;
    }
    if (stream->available < 0)
        stream->available = 0;
    total = remaining;
    output = buffer;
    while (remaining > (available = stream->available)) {
        func_0011D380(output, stream->current, available);
        stream->current += available;
        output += available;
        remaining -= available;
        if (stdio_refill(stream)) {
            return (total - remaining) / size;
        }
    }
    func_0011D380(output, stream->current, remaining);
    stream->available -= remaining;
    stream->current += remaining;
    return count;
}
/* localdecomp:end func_0011AFE8 */
TEXT_FILL(1);
