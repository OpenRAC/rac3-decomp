#include "common.h"

/* localdecomp:start func_L19_003AFA68 */
/* Returns 1 when the moby holds its group's firing turn (byte +0xBC is 0) and its shot cooldown
   (pvar +0x38C) has run out. */
s32 func_L19_003AFA68(void *moby, void *pvars) {
    s32 ready;

    ready = 0;
    if ((*(u8 *)((u8 *)moby + 0xBC)) == 0) {
        ready = (*(s32 *)((u8 *)pvars + 0x38C)) == 0;
    }
    return ready;
}
/* localdecomp:end func_L19_003AFA68 */

/* localdecomp:start func_L19_003AFA88 */
extern s32 D_L19_001DF758;
extern void *D_L19_0021C260[];
extern void func_L01_00445BE0(s32, s32);

/* Takes the firing turn for the moby's group: flags every member through func_L01_00445BE0, then
   clears the moby's own byte +0xBC. */
void func_L19_003AFA88(u8 *obj) {
    s32 group = obj[0x21];

    if (group < D_L19_001DF758 && D_L19_0021C260[group] != 0) {
        func_L01_00445BE0(group, 1);
        obj[0xBC] = 0;
    }
}
/* localdecomp:end func_L19_003AFA88 */
