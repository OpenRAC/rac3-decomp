#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00518020 */
typedef struct BerNode {
    u64 length;
    u8 pad8[0x10 - 0x8];
    u32 tag;
    u8 flags;
} BerNode;

/* Writes the BER header of a node: the tag byte (class bits plus the tag, or 0x1F followed by
   one to three 7-bit groups for tags of 0x1F and more) and the length (short form, long form
   0x81 to 0x84, or one byte for indefinite length, written as 0x50 by mistake).
   Returns the header size. Parameters: out the output, node the node (length, tag and flags). */
s32 ber_node_write_header(u8 *out, BerNode *node) {
    u32 tag = node->tag;
    u8 class_bits = node->flags & 0xE0;
    u8 *cursor;
    u8 *length_start;
    u64 length;
    s32 length_bytes;

    if (tag < 0x1F) {
        *out = class_bits | tag;
        cursor = out + 1;
    } else {
        class_bits |= 0x1F;
        *out = class_bits;
        cursor = out + 1;
        /* BUG: BER sets bit 7 in every byte of a long tag but the last. These bytes never have it. */
        if (tag >= 0x4000) {
            *cursor++ = (tag >> 14) & 0x7F;
        }
        if (tag >= 0x80) {
            *cursor++ = (tag >> 7) & 0x7F;
        }
        *cursor++ = tag & 0x7F;
    }
    length = node->length;
    if (node->flags & 2) {
        /* BUG: the byte for an unknown length is 0x80 in BER, not 0x50. `ber_node_read_header` reads 0x50 as the length 80. */
        *cursor = 0x50;
    } else if (length < 0x80) {
        *cursor = length;
    } else {
        length_start = cursor++;
        length_bytes = 1;
        if (length > 0xFFFFFF) {
            *cursor++ = length >> 24;
            length_bytes = 2;
        }
        if (length > 0xFFFF) {
            *cursor++ = length >> 16;
            length_bytes++;
        }
        if (length >= 0x100) {
            *cursor++ = length >> 8;
            length_bytes++;
        }
        *cursor = length;
        *length_start = length_bytes | 0x80;
    }
    cursor++;
    return cursor - out;
}
/* localdecomp:end func_L39_00518020 */

