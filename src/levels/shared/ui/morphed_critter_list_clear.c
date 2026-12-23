#include "common.h"

/* localdecomp:start func_L39_00557C80 */
extern s32 D_L39_0024D5CC[];

/* from rac4-decomp's func_004F4E58 */
/* Empties the 16-slot list of morphed animals that were not players, from the last slot down. */
void func_L39_00557C80(void) {
    s32 i;
    s32 *slot;
    i = 15;
    slot = D_L39_0024D5CC;
    do {
        *slot = 0;
        i--;
        slot--;
    } while (i >= 0);
}
/* localdecomp:end func_L39_00557C80 */

/* localdecomp:start func_L39_00557CB0 */
extern s32 D_L39_0024D590[];

/* Returns 1 when all 16 slots of the critter list are taken, else 0. */
s32 func_L39_00557CB0(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (D_L39_0024D590[i] == 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_00557CB0 */

/* localdecomp:start func_L39_00557CE8 */
extern int D_L39_0024D590[16];
/* Removes a moby from the critter list, if it is there. */
void func_L39_00557CE8(int moby) {
    int i;
    for (i = 0; i < 16; i++) {
        if (D_L39_0024D590[i] == moby) {
            D_L39_0024D590[i] = 0;
            return;
        }
    }
}
/* localdecomp:end func_L39_00557CE8 */
