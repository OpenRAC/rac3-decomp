#include "common.h"

/* localdecomp:start func_L36_00382150 */
extern u32 D_L36_001E0BD0[4];

/* Records a value (probably a moby) in the first empty one of the four slots at D_L36_001E0BD0;
   does nothing when all are taken. */
void func_L36_00382150(u32 moby)
{
    u32 *slot;
    s32 i;

    i = 0;
    slot = D_L36_001E0BD0;
    for (; i < 4; i++, slot++) {
        if (*slot == 0) {
            *slot = moby;
            return;
        }
    }
}
/* localdecomp:end func_L36_00382150 */

/* localdecomp:start func_L36_00382188 */
extern u32 D_L36_001E0BD0[4];

/* Returns 1 when all four slots at D_L36_001E0BD0 are in use, else 0. */
s32 func_L36_00382188(void)
{
    u32 *slot;
    s32 i;

    i = 0;
    slot = D_L36_001E0BD0;
    for (; i < 4; i++, slot++) {
        if (*slot == 0)
            return 0;
    }
    return 1;
}
/* localdecomp:end func_L36_00382188 */

/* localdecomp:start func_L36_003821C0 */
extern int D_L01_001E10D0[];
/* Removes a Holo Shield from the four shield slots. Returns 1 if it was there, else 0. */
int func_L36_003821C0(int shield)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (D_L01_001E10D0[i] == shield) {
            D_L01_001E10D0[i] = 0;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L36_003821C0 */
