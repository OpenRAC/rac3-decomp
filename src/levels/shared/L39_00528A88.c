#include "common.h"

/* localdecomp:start func_L39_00528A88 */
extern s32 D_L39_0024D4DC[];

/* from rac4-decomp's func_004F4E58 */
/* Empties the list of 16 morphed creatures. */
void func_L39_00528A88(void) {
    s32 i;
    s32 *slot;
    i = 15;
    slot = D_L39_0024D4DC;
    do {
        *slot = 0;
        i--;
        slot--;
    } while (i >= 0);
}
/* localdecomp:end func_L39_00528A88 */

/* localdecomp:start func_L39_00528AB8 */
extern s32 D_L39_0024D4A0[];

/* Returns 1 when all 16 slots of the creature list are in use, else 0. */
s32 func_L39_00528AB8(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (D_L39_0024D4A0[i] == 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_00528AB8 */

/* localdecomp:start func_L39_00528AF0 */
extern s32 D_L39_0024D4E0[];
extern s32 D_L39_0024D4A0[];
extern s32 D_L39_0024D4E0_b;
/* Removes the creature from the creature list, if it is there, and updates the creature count. */
void func_L39_00528AF0(s32 creature) {
    s32 count = D_L39_0024D4E0[0];
    s32 i = 0;
    s32 *slot = D_L39_0024D4A0;
    do {
        if (*slot == creature) {
            *slot = 0;
            count--;
            break;
        }
        i++;
        slot++;
    } while (i < 16);
    D_L39_0024D4E0_b = count;
}
/* localdecomp:end func_L39_00528AF0 */
