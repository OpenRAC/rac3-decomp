#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00518110 */
extern s32 gui_container_add(void *a0, void *a1);

/* Adds three elements to a container's child list. Returns 1 only when all three were added. */
s32 gui_container_add_three(void *container_id, void *child_a, void *child_b, void *child_c) {
    s32 all_added = gui_container_add(container_id, child_a) != 0;
    s32 added = gui_container_add(container_id, child_b) != 0;
    all_added = all_added & added;
    added = gui_container_add(container_id, child_c) != 0;
    return all_added & added;
}
/* localdecomp:end func_L01_00518110 */
