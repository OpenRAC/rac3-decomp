#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00518480 */
extern s32 gui_container_add(s32, s32);
/* Adds one child to a container element; 1 if it was added. */
static inline s32 chk(s32 container_id, s32 child_id) { return gui_container_add(container_id, child_id) != 0; }
/* Adds eight elements to a container's child list. Returns 1 only when all eight were added. */
s32 gui_container_add_eight(s32 container_id, s32 child1, s32 child2, s32 child3, s32 child4, s32 child5, s32 child6, s32 child7, s32 child8) {
    s32 all_added = chk(container_id, child1);
    all_added = all_added & chk(container_id, child2);
    all_added = all_added & chk(container_id, child3);
    all_added = all_added & chk(container_id, child4);
    all_added = all_added & chk(container_id, child5);
    all_added = all_added & chk(container_id, child6);
    all_added = all_added & chk(container_id, child7);
    all_added = all_added & chk(container_id, child8);
    return all_added;
}
/* localdecomp:end func_L01_00518480 */
