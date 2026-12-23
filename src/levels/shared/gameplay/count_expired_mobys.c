#include "common.h"

/* localdecomp:start func_L01_00438D40 */
typedef struct {
    unsigned char id;
    unsigned char pad;
} Slot00435C80;

extern Slot00435C80 D_00143B30[];
extern int func_0039F4B0(Slot00435C80 *p);

/* Returns the first non-empty pair in the 96-entry list D_00143B30 whose level byte matches
   `id`, or 0. With id -1 returns the start of the list. */
Slot00435C80 *func_L01_00438D40(int id)
{
    Slot00435C80 *found = 0;
    int i;

    if (id != -1) {
        for (i = 0; i < 96; i++) {
            if (func_0039F4B0(&D_00143B30[i]) == 0 && D_00143B30[i].id - 1 == id) {
                found = &D_00143B30[i];
                break;
            }
        }
    } else {
        found = &D_00143B30[0];
    }
    return found;
}
/* localdecomp:end func_L01_00438D40 */

/* localdecomp:start func_L01_00438DD8 */
extern Slot00435C80 D_00143BF0[];

/* Like func_L01_00438D40, but searches the list at D_00143BF0. */
Slot00435C80 *func_L01_00438DD8(int id)
{
    Slot00435C80 *found = 0;
    Slot00435C80 *entry;
    int i;

    if (id != -1) {
        entry = D_00143BF0;
        for (i = 0; i < 96; i++) {
            if (func_0039F4B0(entry) == 0 && entry->id - 1 == id) {
                found = entry;
                break;
            }
            entry++;
        }
    } else {
        found = D_00143BF0;
    }
    return found;
}
/* localdecomp:end func_L01_00438DD8 */

/* localdecomp:start func_L01_00438E70 */
/* Returns 0. */
s32 func_L01_00438E70(void) {
    return 0;
}
/* localdecomp:end func_L01_00438E70 */

/* localdecomp:start func_L01_00438E78 */
/* Returns 0. */
s32 func_L01_00438E78(void) {
    return 0;
}
/* localdecomp:end func_L01_00438E78 */

/* localdecomp:start func_L01_00438E80 */
/* Returns 0. */
s32 func_L01_00438E80(void) {
    return 0;
}
/* localdecomp:end func_L01_00438E80 */

/* localdecomp:start func_L01_00438E88 */
/* Writes 0 through both pointers and returns -1. */
s32 func_L01_00438E88(s32 a, s32 *b, s32 *c) {
    *b = 0;
    *c = 0;
    return -1;
}
/* localdecomp:end func_L01_00438E88 */

/* localdecomp:start func_L01_00438E98 */
/* Returns 0. */
s32 func_L01_00438E98(void) {
    return 0;
}
/* localdecomp:end func_L01_00438E98 */

/* localdecomp:start func_L01_00438EA0 */
extern unsigned char *D_L01_001E0020;
extern unsigned char *D_L01_001E0024;
extern unsigned int D_L01_001DFB40;
extern unsigned int D_L01_001DFF40;
/* from rac2-decomp's func_L00_00310048 */
void func_L01_00438EA0(void)
{
    unsigned char *moby;
    int past_end = 0;
    D_L01_001DFF40 = 0;
    for (moby = D_L01_001E0020; moby < D_L01_001E0024; moby += 256) {
        if ((moby[32] >= 254 && *(unsigned int *)(moby + 160) <= D_L01_001DFB40) || past_end) {
            D_L01_001DFF40++;
            if (moby[32] == 0xff)
                past_end = 1;
        }
    }
}
/* localdecomp:end func_L01_00438EA0 */
