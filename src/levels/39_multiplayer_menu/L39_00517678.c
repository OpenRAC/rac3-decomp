#include "common.h"

/* localdecomp:start func_L39_00517678 */
typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
};

/* from rac4-decomp's func_L00_00553488, renamed */
/* ber_node_table_init: Initialises a node table: stores the node array pointer (arg1), its capacity and count, and marks it as owning its memory when the array is not given.
 * Parameters: arg0 the table, arg1 the node array or 0, arg2 the capacity, arg3 the count. */
void func_L39_00517678(Type1 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0->f0 = arg2;
    arg0->f4 = arg3;
    if (arg1 == 0) {
        arg0->fC = 2;
    } else {
        arg0->fC = 0;
    }
    arg0->f8 = arg1;
}
/* localdecomp:end func_L39_00517678 */
