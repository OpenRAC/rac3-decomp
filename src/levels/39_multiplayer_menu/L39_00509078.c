#include "common.h"

/* localdecomp:start func_L39_00509078 */
typedef struct S_00509078 { void *data; s32 len; } S_00509078;
extern s32 func_L39_004F7560(void *, void *, long);
/* bytes_equal_len_prefixed: Compares two (length, data) records: true when the lengths match and the bytes are equal.
 * Parameters: a, b the records. */
s32 func_L39_00509078(S_00509078 *x, S_00509078 *y) {
    s32 r = 0;
    s32 len_x = x->len;
    long len = len_x;
    if (len_x == y->len) {
        r = func_L39_004F7560(x->data, y->data, len) == 0;
    }
    return r;
}
/* localdecomp:end func_L39_00509078 */
