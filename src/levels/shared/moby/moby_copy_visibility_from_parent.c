#include "common.h"
#include "names/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"

/* localdecomp:start func_L40_003F5F80 */
/* from rac2-decomp's func_L01_00390C60, renamed */
/*
 * Makes a child moby visible exactly when its parent is. The parent is the first word of the
 * child's pVar; parents in state 0xFE or 0xFD are ignored.
 * @param a0 the child moby.
 */
void moby_copy_visibility_from_parent(struct Moby *child)
{
    struct MobyCopyVisibilityFromParentVars *pvar = child->pvar;
    struct Moby *parent;
    unsigned char parent_state;
    if (pvar == 0)
        return;
    parent = pvar->parent;
    if (parent == 0)
        return;
    parent_state = parent->state;
    if (parent_state == 0xFE)
        return;
    if (parent_state == 0xFD)
        return;
    if (parent->mode_flags & 1)
        child->mode_flags |= 0x41;
    else
        child->mode_flags &= 0xFFBE;
}
/* localdecomp:end func_L40_003F5F80 */
