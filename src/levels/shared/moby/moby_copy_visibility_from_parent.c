#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_003F5F80 */
/* from rac2-decomp's func_L01_00390C60, renamed */
/* moby_copy_visibility_from_parent: Makes a child moby visible exactly when its parent is. The parent is the first word of the child's pVar; parents in state 0xFE or 0xFD are ignored.
 * @param a0 the child moby.
 */
void moby_copy_visibility_from_parent(char *child)
{
    char *pvar = *(char **)(child + 0x68);
    char *parent;
    unsigned char parent_state;
    if (pvar == 0)
        return;
    parent = *(char **)pvar;
    if (parent == 0)
        return;
    parent_state = *(unsigned char *)(parent + 0x20);
    if (parent_state == 0xFE)
        return;
    if (parent_state == 0xFD)
        return;
    if (*(unsigned short *)(parent + 0x34) & 1)
        *(unsigned short *)(child + 0x34) |= 0x41;
    else
        *(unsigned short *)(child + 0x34) &= 0xFFBE;
}
/* localdecomp:end func_L40_003F5F80 */
