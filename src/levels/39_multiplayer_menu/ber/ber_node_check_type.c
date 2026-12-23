#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00517780 */
typedef struct { char _p0[0x10]; s32 tag; u8 flags; } BerTaggedNode;
/* Checks that a node has the given tag and no class bits, and that its constructed bit agrees
   with the tag (tags 0x10 and 0x11, SEQUENCE and SET, must be constructed). Returns 0, or 7 for
   any mismatch. Parameters: node the node, tag the wanted tag. */
s32 ber_node_check_type(BerTaggedNode *node, s32 tag) {
    s32 node_tag = node->tag;
    u8 flags;
    if (node_tag != tag) {
        return 7;
    }
    flags = node->flags;
    if (flags & 0xC0) {
        return 7;
    }
    if (((u32)(node_tag - 0x10) < 2) != ((flags >> 5) & 1)) {
        return 7;
    }
    return 0;
}
/* localdecomp:end func_L39_00517780 */

/* localdecomp:start func_L39_005177C0 */
/* The file defines S_00517868 and `ber_node_set_content` further down: when landing, hoist that typedef
   up to here and drop this copy (the prototype below must agree with that definition). */
typedef struct {
    unsigned long f0;
    s32 f8;
    u8 padC[0xA];
    u8 flags;
} BerNodeContent;
extern void ber_node_set_header(BerNodeContent *descriptor, u32 flags, u32 type, u32 properties);
extern void ber_node_set_content(BerNodeContent *p, s32 a, u32 b);

/* Fills a node: its tag, class and flags (ber_node_set_header), then its content pointer and
   length (ber_node_set_content), then adds extra flag bits. Parameters: node the node,
   class_bits the class, tag the tag, content and length the content, flag_bits more header
   flags, extra_flags further flags to add. */
void ber_node_set(BerNodeContent *node, u32 class_bits, u32 tag, s32 content, u32 length, u32 flag_bits, u32 extra_flags) {
    ber_node_set_header(node, class_bits, tag, flag_bits);
    ber_node_set_content(node, content, length);
    node->flags |= extra_flags;
}
/* localdecomp:end func_L39_005177C0 */
