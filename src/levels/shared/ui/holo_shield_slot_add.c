#include "common.h"

/* localdecomp:start func_L01_0037C6E8 */
extern s32 D_L01_001E10D0[];

/* Records a Holo Shield in the first free of the four shield slots; does nothing when all are
   taken. */
void func_L01_0037C6E8(s32 shield) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_L01_001E10D0[i] == 0) {
            D_L01_001E10D0[i] = shield;
            return;
        }
    }
}
/* localdecomp:end func_L01_0037C6E8 */

/* localdecomp:start func_L01_0037C720 */
extern s32 D_L01_001E10D0[];
/* Returns 1 when all four Holo Shield slots are in use, else 0. */
s32 func_L01_0037C720(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (D_L01_001E10D0[i] == 0) return 0;
    }
    return 1;
}
/* localdecomp:end func_L01_0037C720 */

/* localdecomp:start func_L01_0037C758 */
extern int D_L01_001E10D0[];
/* Removes a Holo Shield from the shield slots. Returns 1 if it was there, else 0. */
int func_L01_0037C758(int shield)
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
/* localdecomp:end func_L01_0037C758 */
