#include "common.h"

/* declared by functions of L39_0055B418.c, which this file was cut from */
extern s32 D_L39_00242914[];

/* localdecomp:start func_L39_0055D790 */
extern s32 D_L39_00242914[];
extern s32 D_L39_00241118;
extern void func_003C2880(void *);

/* Draw callback of the hero marker: when D_L39_00242914 is set and the current view
   (D_L39_00241118) is its owner's own, calls the moby removal routine on it; otherwise clears
   its flags 0x41 so that it shows. */
void func_L39_0055D790(u8 *marker) {
    u8 **owner_slot = *(u8 ***)(marker + 104);
    if (D_L39_00242914[0] != 0 && owner_slot != 0 && (*owner_slot)[9417] == D_L39_00241118) {
        func_003C2880(marker);
        return;
    }
    *(u16 *)(marker + 52) &= 0xFFBE;
}
/* localdecomp:end func_L39_0055D790 */
