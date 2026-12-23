#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_005181D8 */
/* Links a node into a sibling chain right after another one: the new node gets the same parent
   (which is marked changed) and takes over the next-sibling link, and the existing node then
   points to it. Parameters: node the existing node, new_node the node inserted. */
void ber_node_insert_after(void *node, void *new_node) {
    void *parent;

    parent = *(void **)((u8 *)node + 0x18);
    *(void **)((u8 *)new_node + 0x18) = parent;
    if (parent != 0) {
        *(u8 *)((u8 *)parent + 0x16) = (u8) ((*(u8 *)((u8 *)parent + 0x16)) | 8);
    }
    *(void **)((u8 *)new_node + 0x1C) = (void *) (*(void **)((u8 *)node + 0x1C));
    *(void **)((u8 *)node + 0x1C) = new_node;
}
/* localdecomp:end func_L39_005181D8 */

/* localdecomp:start func_L39_00518200 */
/* Adds a node as the first child of another and marks the parent changed. The parent must have
   the constructed bit or flag bit 0x04 set in its flag byte, otherwise the result is 4.
   Parameters: parent the parent, child the child. Returns 0 or 4. */
s32 ber_node_add_child(u8 *parent, u8 *child) {
    unsigned long header = *(unsigned long *)(parent + 0x10);
    unsigned long mask = 0x9000;
    mask <<= 22;
    if (header & mask) {
        *(u8 **)(child + 0x18) = parent;
        *(u32 *)(child + 0x1C) = *(u32 *)(parent + 0x20);
        *(u8 **)(parent + 0x20) = child;
        parent[0x16] |= 8;
        return 0;
    }
    return 4;
}
/* localdecomp:end func_L39_00518200 */
