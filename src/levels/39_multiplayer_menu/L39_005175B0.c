#include "common.h"

/* localdecomp:start func_L39_005175B0 */
typedef struct {
    long f0;
    u8 *f8;
    u8 _pC[0xA];
    u8 f16;
    u8 f17;
} S_005175B0;

extern s32 func_L39_00517780(void *, s32);

/* ber_node_get_integer: Reads the value of an INTEGER node (up to 8 bytes, big endian, sign extended from the top bit) into *out. A node that is not an INTEGER gives 7, one longer than 8 bytes gives 9, and an empty one gives 0.
 * Parameters: p the node, out receives the value. Returns 0 or an error. */
s32 func_L39_005175B0(S_005175B0 *node, long *out) {
    u32 n;
    u8 *src;
    u32 c;
    u32 i;
    long v;
    s32 r;

    r = func_L39_00517780(node, 2);
    if (r != 0) {
        return r;
    }
    i = (node->f16 >> 2) & 1;
    n = (s32)node->f0;
    if (n == 0) {
        *out = 0;
        return 0;
    }
    if (n > 8) {
        return 9;
    }
    src = node->f8;
    if (i) {
        c = node->f17;
    } else {
        c = *src++;
    }
    v = (c & 0x80) ? -0x100 : 0;
    v |= c;
    for (i = 1; i < n; i++) {
        v = *src++ | (v << 8);
    }
    *out = v;
    return 0;
}
/* localdecomp:end func_L39_005175B0 */
