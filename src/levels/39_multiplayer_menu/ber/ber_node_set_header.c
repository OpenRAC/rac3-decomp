#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/ber_types.h"

/* localdecomp:start func_L39_00517828 */
/* Stores the tag and the flag byte of a node: the class bits plus the low flag bits, with the
   constructed bit added for the SEQUENCE and SET tags (0x10, 0x11) when there are no class bits.
   The node is marked as changed. Parameters: node the node, class_bits the class, tag the tag,
   flag_bits the flags. */
void ber_node_set_header(struct BerNodeSetRecord *node, u32 class_bits, u32 tag, u32 flag_bits) {
    u32 header = (class_bits & 0xC0) | (flag_bits & 0x2F);
    node->header = header;
    node->unk_16 |= 8;
    if ((class_bits & 0xC0) == 0) {
        if ((u32)(tag - 0x10) < 2) {
            node->header = header | 0x20;
        }
    }
    node->tag = tag;
}
/* localdecomp:end func_L39_00517828 */

/* localdecomp:start func_L39_00517868 */

/* Stores the content pointer and the length of a node and marks it as changed. Parameters: node
   the node, content the content pointer, length its length. */
void ber_node_set_content(BerNodeContent *node, s32 content, u32 length) {
    node->length = length;
    node->content = content;
    node->flags |= 8;
}
/* localdecomp:end func_L39_00517868 */
