#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00518440 */
typedef struct BerBitStringNode {
    unsigned long counter;
    char _p8[0x16 - 0x8];
    u8 unk_16;
    u8 unk_17;
} BerBitStringNode;

/* from rac4-decomp's func_L00_00554250 */
/*
 * Marks a node as a bit string with the given unused bit count in its extra byte; the first time
 * it also bumps the content length by one for that byte. Parameters: arg0 the node, arg1 the
 * unused bits.
 */
void ber_node_set_unused_bits(BerBitStringNode *node, s32 value) {
    if ((node->unk_16 & 4) == 0) {
        node->unk_16 |= 4;
        node->counter++;
    }
    node->unk_17 = value;
}
/* localdecomp:end func_L39_00518440 */
