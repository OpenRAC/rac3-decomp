#include "common.h"

/* localdecomp:start func_L01_00518110 */
extern s32 func_003E8630(void *a0, void *a1);

/* Adds three elements to a container's child list. Returns 1 only when all three were added. */
s32 func_L01_00518110(void *container_id, void *child_a, void *child_b, void *child_c) {
    s32 all_added = func_003E8630(container_id, child_a) != 0;
    s32 added = func_003E8630(container_id, child_b) != 0;
    all_added = all_added & added;
    added = func_003E8630(container_id, child_c) != 0;
    return all_added & added;
}
/* localdecomp:end func_L01_00518110 */
