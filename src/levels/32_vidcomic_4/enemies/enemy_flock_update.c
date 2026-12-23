#include "common.h"

/* localdecomp:start func_L32_003B8160 */
void func_003C2880(void *);
void func_L32_003B8230(void *);

/* Update of an enemy flock controller: forgets members that have been removed and counts the
   rest, removes itself once it is empty and no longer being fed, and otherwise pulls the members
   together. */
void func_L32_003B8160(void *moby) {
    u8 *pvars;
    s32 *member;
    s32 i;

    pvars = *(u8 **)((u8 *)moby + 0x68);
    *(s32 *)(pvars + 0x8C) = 0;
    member = (s32 *)pvars;
    i = 31;
    do {
        if (*member != 0) {
            if (*(u8 *)(*(u8 **)member + 0x20) >= 0xFD) {
                *member = 0;
            } else {
                *(s32 *)(pvars + 0x8C) = *(s32 *)(pvars + 0x8C) + 1;
            }
        }
        i--;
        member++;
    } while (i >= 0);
    if (*(s32 *)(pvars + 0x88) == 0 && *(s32 *)(pvars + 0x8C) == 0) {
        func_003C2880(moby);
    } else {
        func_L32_003B8230(moby);
    }
}
/* localdecomp:end func_L32_003B8160 */

/* localdecomp:start func_L32_003B81F0 */
/* Adds a member to the flock in its first free slot of 32; nothing happens if the flock is full. */
void func_L32_003B81F0(u8 *flock, s32 member) {
    s32 i;
    s32 added;
    s32 *slot;

    slot = *(s32 **)(flock + 0x68);
    added = 0;
    i = 0;
    do {
        if (*slot == 0) {
            *slot = member;
            added = 1;
        }
        i++;
        slot++;
    } while (i < 32 && added == 0);
}
/* localdecomp:end func_L32_003B81F0 */
