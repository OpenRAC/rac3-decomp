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
extern s32 stdio_write_vectors(void *, void *);

/* localdecomp:start func_0011C000 */
/* fwrite: Submit count elements of size bytes from data as one vector to stream. Return the
 * number of whole elements written. */
u32 func_0011C000(const void *data, u32 size, u32 count, void *stream) {
    WriteRequest request;
    WriteVector vector;
    u32 total;

    request.vectors = &vector;
    request.count = 1;
    vector.base = data;
    request.remaining = vector.length = total = count * size;
    if (stdio_write_vectors(stream, &request) == 0) {
        return count;
    }
    return (total - request.remaining) / size;
}
/* localdecomp:end func_0011C000 */
TEXT_FILL(1);
