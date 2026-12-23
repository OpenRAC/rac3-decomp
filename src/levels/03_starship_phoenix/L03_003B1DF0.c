#include "common.h"

/* localdecomp:start func_L03_003B1DF0 */
void func_L01_00445130(s32, s32, s32);
/* Gesture command: changes the moby to state 5. */
void func_L03_003B1DF0(s32 moby) {
    func_L01_00445130(moby, 5, -1);
}
/* localdecomp:end func_L03_003B1DF0 */

/* localdecomp:start func_L03_003B1E10 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { char pad[0x270]; u128_t v; char pad2[0x294-0x280]; s32 flag; } S_003B1E10;
typedef struct { char pad[0x68]; S_003B1E10 *p; } A_003B1E10;
/* Sets the moby's look target (pvars+0x270) to the position of 'src', or clears it when 'src' is
   0. */
void func_L03_003B1E10(A_003B1E10 *moby, u128_t *target) {
    S_003B1E10 *pvars = moby->p;
    if (target == 0) {
        pvars->flag = 0;
    } else {
        pvars->flag = 1;
        pvars->v = target[1];
    }
}
/* localdecomp:end func_L03_003B1E10 */
