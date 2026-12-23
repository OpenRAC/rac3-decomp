#include "common.h"

/* localdecomp:start func_L39_00556C10 */
extern s32 D_L39_0024D548[];

/* from rac4-decomp's func_004F4E58 */
/* Empties the 16-slot list of player animals. */
void func_L39_00556C10(void) {
    s32 i;
    for (i = 15; i >= 0; i--) {
        D_L39_0024D548[i] = 0;
    }
}
/* localdecomp:end func_L39_00556C10 */

/* localdecomp:start func_L39_00556C40 */
extern s32 D_L39_0024D548[];

/* Returns 1 when all 16 slots of the player animal list are taken, else 0. */
s32 func_L39_00556C40(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (D_L39_0024D548[i] == 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_00556C40 */

/* localdecomp:start func_L39_00556C78 */
extern s32 D_L39_0024D588[];
extern s32 D_L39_0024D548[];
extern s32 D_L39_0024D588_b;
/* Removes a moby from the player animal list and stores the count, one lower if it was found. */
void func_L39_00556C78(s32 moby) {
    s32 count = D_L39_0024D588[0];
    s32 i = 0;
    s32 *slot = D_L39_0024D548;
    do {
        if (*slot == moby) {
            *slot = 0;
            count--;
            break;
        }
        i++;
        slot++;
    } while (i < 16);
    D_L39_0024D588_b = count;
}
/* localdecomp:end func_L39_00556C78 */
