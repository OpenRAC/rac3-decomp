#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    const void *base;
    u32 length;
} WriteVector;
typedef struct {
    WriteVector *vectors;
    s32 count;
    u32 remaining;
} WriteRequest;
extern s32 func_0011BB88(void *, void *);

/* localdecomp:start func_0011C000 */
u32 func_0011C000(const void *data, u32 size, u32 count, void *stream) {
    WriteRequest request;
    WriteVector vector;
    u32 total;

    request.vectors = &vector;
    request.count = 1;
    vector.base = data;
    request.remaining = vector.length = total = count * size;
    if (func_0011BB88(stream, &request) == 0) {
        return count;
    }
    return (total - request.remaining) / size;
}
/* localdecomp:end func_0011C000 */
TEXT_FILL(1);
