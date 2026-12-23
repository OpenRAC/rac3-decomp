#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_00518670 */
typedef struct {
    u8 _p0[0x16];
    u8 f16;
} BerIntegerNode;

extern u8 ber_integer_zero_byte[];
extern void *CRYPTO_malloc(s32);
extern void mp_memset(void *, s32, s32);
extern void ber_node_set(void *, s32, s32, u8 *, s32, s32, s32);

/* ber_node_set_integer: Sets a node to an INTEGER with the given value: the value is stored in as few big endian bytes as possible (a sign bit for negative values), in the given buffer or in one allocated here (flag marks it as owned). The value 0 uses the constant byte `ber_integer_zero_byte`. An allocation failure gives 2.
 * Parameters: a0 the node, v the value, buf an optional 8 byte buffer. Returns 0 or 2. */
s32 ber_node_set_integer(BerIntegerNode *node, long value, u8 *buf) {
    s32 alloc;
    s32 neg;
    u32 u;
    u8 *p;
    s32 n;
    s32 i;

    node->f16 &= ~4;
    if (value == 0) {
        ber_node_set(node, 0, 2, ber_integer_zero_byte, 1, 0, 0);
        return 0;
    }
    neg = 0;
    if (value < 0) {
        neg = 1;
        u = -value;
    } else {
        u = value;
    }
    alloc = 0;
    if (buf == 0) {
        buf = CRYPTO_malloc(8);
        if (buf == 0) {
            return 2;
        }
        alloc = 1;
    }
    mp_memset(buf, 0, 8);
    n = 1;
    p = buf + 6;
    *p = u;
    while (u >= 0x80) {
        u >>= 8;
        p--;
        n++;
        *p = u;
    }
    for (i = 0; i < n; i++) {
        buf[i] = p[i];
    }
    if (neg) {
        buf[0] |= 0x80;
    }
    ber_node_set(node, 0, 2, buf, n, 0, alloc);
    return 0;
}
/* localdecomp:end func_L39_00518670 */
