#include "common.h"

/* localdecomp:start func_L39_0051E200 */
extern s32 D_L39_0024D48C[];

/* Clears the 16 slots of the live morph creature list (D_L39_0024D450). Carried over from
   rac4-decomp's func_004F4E58. */
void func_L39_0051E200(void) {
    s32 i;
    s32 *p;
    i = 0xF;
    p = &D_L39_0024D48C[0];
    do {
        *p = 0;
        i -= 1;
        p -= 1;
    } while (i >= 0);
}
/* localdecomp:end func_L39_0051E200 */

/* localdecomp:start func_L39_0051E230 */
extern s32 D_L39_0024D450[];

/* Returns 1 if all 16 slots of the live morph creature list are taken, else 0. */
s32 func_L39_0051E230(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (D_L39_0024D450[i] == 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_0051E230 */

/* localdecomp:start func_L39_0051E268 */
extern s32 D_L39_0024D490[];
extern s32 D_L39_0024D450[];
extern s32 D_L39_0024D490_b;
/* Removes moby a0 from the live morph creature list and stores the new count. */
void func_L39_0051E268(s32 moby) {
    s32 count = D_L39_0024D490[0];
    s32 i = 0;
    s32 *slot = D_L39_0024D450;
    do {
        if (*slot == moby) {
            *slot = 0;
            count--;
            break;
        }
        i++;
        slot++;
    } while (i < 16);
    D_L39_0024D490_b = count;
}
/* localdecomp:end func_L39_0051E268 */
