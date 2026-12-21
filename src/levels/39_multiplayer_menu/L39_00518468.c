#include "common.h"

/* localdecomp:start func_L39_00518468 */
typedef struct {
    unsigned long f0;
    u8 *f8;
    s32 fC;
    u32 f10;
    u8 f14;
    u8 f15;
    u8 f16;
} T_00518468;

/* ber_node_read_header: Reads a BER header from p into a node: the class bits, the tag (with the long form of 0x1F), and the length (short or long form of 1 to 8 bytes, or 0x80 for indefinite length), the content pointer and the header size. Short input gives 2, a tag of more than 32 bits 1 and a length wider than 8 bytes 3.
 * Parameters: o the node, p the data, len the bytes available. Returns 0 or an error. */
s32 func_L39_00518468(T_00518468 *node, u8 *p, unsigned long len) {
    u32 i;
    u32 b, c;
    u32 tag;
    unsigned long v;
    u32 n;

    if (len < 2) {
        return 2;
    }
    b = p[0];
    i = 1;
    node->f14 = b & 0xE0;
    tag = b & 0x1F;
    if (tag == 0x1F) {
        tag = 0;
        n = 0;
        for (;;) {
            tag <<= 7;
            if (i >= len) {
                return 2;
            }
            c = p[i++];
            tag |= c & 0x7F;
            if (c & 0x80) {
                break;
            }
            n += 7;
            if (n > 32) {
                return 1;
            }
        }
    }
    node->f10 = tag;
    if (i >= len) {
        return 2;
    }
    v = p[i++];
    if (v & 0x80) {
        v &= 0x7F;
        if (!v) {
            node->f14 |= 2;
            node->f16 |= 8;
        } else {
            if (v > 8) {
                return 3;
            }
            if (i + v >= len) {
                return 2;
            }
            n = v;
            v = p[i++];
            n--;
            while (n != 0) {
                v = (v << 8) | p[i++];
                n--;
            }
        }
    }
    node->f0 = v;
    node->f8 = p + i;
    node->f15 = i;
    return 0;
}
/* localdecomp:end func_L39_00518468 */

LINKER_REMNANT("asm/levels", func_L39_005185C8);
