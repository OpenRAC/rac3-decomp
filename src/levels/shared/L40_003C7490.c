#include "common.h"

/* localdecomp:start func_L40_003C7490 */
extern s32 D_L40_00264E00[];
extern void func_L02_00310428(u8 *);
extern void func_L02_00310838();
extern void func_L01_004048D0(void *, u8 *);

/* mp_moby_draw_gated: A moby update that draws its moby only when the pVar +0x50 value matches the current global D_L40_00264E00.
 * In state 0 it first runs func_L02_00310428, then queues func_L02_00310838 as a draw callback.
 * @param moby the moby; its pVar is at +0x68.
 */
void func_L40_003C7490(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 104);
    if (moby[32] == 0) {
        func_L02_00310428(moby);
    }
    if (D_L40_00264E00[0] == *(s32 *)(pvar + 80)) {
        func_L01_004048D0(func_L02_00310838, moby);
    }
}
/* localdecomp:end func_L40_003C7490 */
