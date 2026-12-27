#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00518468 */
typedef struct {
    unsigned long length;
    u8 *content;
    s32 unk_0C;
    u32 tag;
    u8 flags;
    u8 header_len;
    u8 unk_16;
} BerNodeHeader;

/* Reads a BER header into a node: the class bits, the tag (with the long form of 0x1F) and the
   length (short form, long form of 1 to 8 bytes, or 0x80 for indefinite length), then the
   content pointer and the header size. Short input gives 2, a tag of more than 32 bits 1 and a
   length wider than 8 bytes 3. Parameters: node the node, data the input, len the bytes
   available. Returns 0 or an error. */
s32 ber_node_read_header(BerNodeHeader *node, u8 *data, unsigned long len) {
    u32 i;
    u32 first_byte, tag_byte;
    u32 tag;
    unsigned long length;
    u32 counter;

    if (len < 2) {
        return 2;
    }
    first_byte = data[0];
    i = 1;
    node->flags = first_byte & 0xE0;
    tag = first_byte & 0x1F;
    if (tag == 0x1F) {
        tag = 0;
        counter = 0;
        for (;;) {
            tag <<= 7;
            if (i >= len) {
                return 2;
            }
            tag_byte = data[i++];
            tag |= tag_byte & 0x7F;
            /* BUG: the test is the wrong way round. In BER bit 7 means that another byte follows. */
            if (tag_byte & 0x80) {
                break;
            }
            counter += 7;
            if (counter > 32) {
                return 1;
            }
        }
    }
    node->tag = tag;
    if (i >= len) {
        return 2;
    }
    length = data[i++];
    if (length & 0x80) {
        length &= 0x7F;
        if (!length) {
            node->flags |= 2;
            node->unk_16 |= 8;
        } else {
            if (length > 8) {
                return 3;
            }
            if (i + length >= len) {
                return 2;
            }
            counter = length;
            length = data[i++];
            counter--;
            while (counter != 0) {
                length = (length << 8) | data[i++];
                counter--;
            }
        }
    }
    node->length = length;
    node->content = data + i;
    node->header_len = i;
    return 0;
}
/* localdecomp:end func_L39_00518468 */

LINKER_REMNANT("asm/levels", func_L39_005185C8);
