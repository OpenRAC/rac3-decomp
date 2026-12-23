#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00517678 */
typedef struct Type1 Type1;
struct Type1 {
    s32 count;
    s32 capacity;
    s32 nodes;
    s32 flags;
};

/* Initializes a node table: stores the node array pointer, the node count and the capacity, and
   marks the table as owning its memory when no array is given. Parameters: table the table,
   nodes the node array or 0, count the nodes in use, capacity the array size. */
void ber_node_table_init(Type1 *table, s32 nodes, s32 count, s32 capacity) {
    table->count = count;
    table->capacity = capacity;
    if (nodes == 0) {
        table->flags = 2;
    } else {
        table->flags = 0;
    }
    table->nodes = nodes;
}
/* localdecomp:end func_L39_00517678 */
