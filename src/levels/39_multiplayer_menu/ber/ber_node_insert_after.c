#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x16];
    /* 0x16 */ u8 unk_16;
} BerNodeInsertAfterParent;


/* localdecomp:start func_L39_005181D8 */
/* Links a node into a sibling chain right after another one: the new node gets the same parent
   (which is marked changed) and takes over the next-sibling link, and the existing node then
   points to it. Parameters: node the existing node, new_node the node inserted. */
void ber_node_insert_after(struct BerNodeInsertAfterNewNode *node, struct BerNodeInsertAfterNewNode *new_node) {
    BerNodeInsertAfterParent *parent;

    parent = node->parent;
    new_node->parent = parent;
    if (parent != 0) {
        parent->unk_16 = (u8) ((parent->unk_16) | 8);
    }
    new_node->node = (node->node);
    node->node = new_node;
}
/* localdecomp:end func_L39_005181D8 */

/* localdecomp:start func_L39_00518200 */
/* Adds a node as the first child of another and marks the parent changed. The parent must have
   the constructed bit or flag bit 0x04 set in its flag byte, otherwise the result is 4.
   Parameters: parent the parent, child the child. Returns 0 or 4. */
s32 ber_node_add_child(struct BerNodeAddParent *parent, struct BerNodeAddChild *child) {
    unsigned long header = parent->header;
    unsigned long mask = 0x9000;
    mask <<= 22;
    if (header & mask) {
        child->parent = parent;
        child->child = parent->child;
        parent->child = child;
        ((u8 *)parent)[0x16] |= 8;
        return 0;
    }
    return 4;
}
/* localdecomp:end func_L39_00518200 */
