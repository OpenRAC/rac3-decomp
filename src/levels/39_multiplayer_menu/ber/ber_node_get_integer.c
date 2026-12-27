#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_005175B0 */
typedef struct {
    long length;
    u8 *content;
    u8 _pC[0xA];
    u8 unk_16;
    u8 extra_byte;
} BerIntegerValueNode;

extern s32 ber_node_check_type(void *, s32);

/* Reads the value of an INTEGER node (up to 8 bytes, big endian, sign-extended from the top bit)
   into *out. A node that is not an INTEGER gives 7, one longer than 8 bytes gives 9, and an
   empty one gives 0 with a value of 0. Parameters: node the node, out receives the value.
   Returns 0 or an error. */
s32 ber_node_get_integer(BerIntegerValueNode *node, long *out) {
    u32 length;
    u8 *source;
    u32 first_byte;
    u32 i;
    long value;
    s32 err;

    err = ber_node_check_type(node, 2);
    if (err != 0) {
        return err;
    }
    i = (node->unk_16 >> 2) & 1;
    length = node->length;
    if (length == 0) {
        *out = 0;
        return 0;
    }
    if (length > 8) {
        return 9;
    }
    source = node->content;
    if (i) {
        first_byte = node->extra_byte;
    } else {
        first_byte = *source++;
    }
    value = (first_byte & 0x80) ? -0x100 : 0;
    value |= first_byte;
    for (i = 1; i < length; i++) {
        value = *source++ | (value << 8);
    }
    *out = value;
    return 0;
}
/* localdecomp:end func_L39_005175B0 */
