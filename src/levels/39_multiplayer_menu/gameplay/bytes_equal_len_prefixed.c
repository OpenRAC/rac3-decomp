#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00509078 */
typedef struct LengthPrefixedBytes {
    /* 0x00 */ void *data;
    /* 0x04 */ s32 len;
} LengthPrefixedBytes;
extern s32 mem_compare_checked(void *, void *, long);
/*
 * Compares two (length, data) records: true when the lengths match and the bytes are equal.
 * Parameters: a, b the records.
 */
s32 bytes_equal_len_prefixed(LengthPrefixedBytes *x, LengthPrefixedBytes *y) {
    s32 r = 0;
    s32 len_x = x->len;
    long len = len_x;
    if (len_x == y->len) {
        r = mem_compare_checked(x->data, y->data, len) == 0;
    }
    return r;
}
/* localdecomp:end func_L39_00509078 */
