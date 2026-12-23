#include "common.h"

/* localdecomp:start func_L40_00414BE0 */
typedef struct {
    s32 v[24];
    s32 n;
} S_00414BE0;
extern s32 D_001DE038_sda __attribute__((section(".sdata")));
extern s32 D_L40_002496E8[];
extern s32 D_L40_00249718[];
/* id_lists_publish: copies up to n (pVar +0xC0) ids from two lists in the moby's var block (12 each) to the globals D_L40_002496E8 and D_L40_00249718, and the count to D_001DE038.
 * @param moby the moby holding the lists */
void func_L40_00414BE0(u8 *moby) {
    S_00414BE0 *vars = *(S_00414BE0 **)(moby + 0x68);
    s32 index = 0;
    D_001DE038_sda = vars->n;
    if (index < vars->n) {
        s32 *d1 = D_L40_002496E8;
        s32 *d2 = D_L40_00249718;
        do {
            d1[index] = vars->v[index];
            d2[index] = vars->v[index + 12];
            index++;
        } while (index < vars->n);
    }
}
/* localdecomp:end func_L40_00414BE0 */
