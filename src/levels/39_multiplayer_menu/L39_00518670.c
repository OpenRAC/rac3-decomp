#include "common.h"

/* localdecomp:start func_L39_00518670 */
typedef struct {
    u8 _p0[0x16];
    u8 f16;
} T_00518670;

extern u8 D_L39_00479A98[];
extern void *func_L39_004BEED8(s32);
extern void func_0011D534(void *, s32, s32);
extern void func_L39_005177C0(void *, s32, s32, u8 *, s32, s32, s32);

/* ber_node_set_integer: Sets a node to an INTEGER with the given value: the value is stored in as few big endian bytes as possible (a sign bit for negative values), in the given buffer or in one allocated here (flag marks it as owned). The value 0 uses the constant byte D_L39_00479A98. An allocation failure gives 2.
 * Parameters: a0 the node, v the value, buf an optional 8 byte buffer. Returns 0 or 2. */
s32 func_L39_00518670(T_00518670 *node, long value, u8 *buf) {
    s32 alloc;
    s32 neg;
    u32 u;
    u8 *p;
    s32 n;
    s32 i;

    node->f16 &= ~4;
    if (value == 0) {
        func_L39_005177C0(node, 0, 2, D_L39_00479A98, 1, 0, 0);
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
        buf = func_L39_004BEED8(8);
        if (buf == 0) {
            return 2;
        }
        alloc = 1;
    }
    func_0011D534(buf, 0, 8);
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
    func_L39_005177C0(node, 0, 2, buf, n, 0, alloc);
    return 0;
}
/* localdecomp:end func_L39_00518670 */
