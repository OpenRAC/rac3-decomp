#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00517828 */
/* Stores the tag and the flag byte of a node: the class bits plus the low flag bits, with the
   constructed bit added for the SEQUENCE and SET tags (0x10, 0x11) when there are no class bits.
   The node is marked as changed. Parameters: node the node, class_bits the class, tag the tag,
   flag_bits the flags. */
void ber_node_set_header(u8 *node, u32 class_bits, u32 tag, u32 flag_bits) {
    u32 header = (class_bits & 0xC0) | (flag_bits & 0x2F);
    node[0x14] = header;
    node[0x16] |= 8;
    if ((class_bits & 0xC0) == 0) {
        if ((u32)(tag - 0x10) < 2) {
            node[0x14] = header | 0x20;
        }
    }
    *(u32 *)(node + 0x10) = tag;
}
/* localdecomp:end func_L39_00517828 */

/* localdecomp:start func_L39_00517868 */
typedef struct {
    unsigned long f0;
    s32 f8;
    u8 padC[0xA];
    u8 flags;
} BerNodeContent;

/* Stores the content pointer and the length of a node and marks it as changed. Parameters: node
   the node, content the content pointer, length its length. */
void ber_node_set_content(BerNodeContent *node, s32 content, u32 length) {
    node->f0 = length;
    node->f8 = content;
    node->flags |= 8;
}
/* localdecomp:end func_L39_00517868 */
