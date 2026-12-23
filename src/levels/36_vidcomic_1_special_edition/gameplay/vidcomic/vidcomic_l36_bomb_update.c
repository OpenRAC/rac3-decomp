#include "common.h"

/* localdecomp:start func_L36_0031D5F0 */
/* Ps2EeAs only uses $gp for this if it knows the size before the use. */
__asm__(".extern D_001DC7C4, 4");
extern f32 D_001DC7C4;
extern f32 func_0038DAB8(f32, f32);
extern void func_L36_0031D768(u8 *);
extern void func_L01_0031FC60(u8 *);

/* Update of a thrown bomb: sets its scale and, in state 0, moves it, spins it about two axes and
   runs func_L01_0031FC60 on it. */
void func_L36_0031D5F0(u8 *moby) {
    u8 *moby_class = *(u8 **)(moby + 0x24);
    *(f32 *)(moby + 0x2C) = *(f32 *)(moby_class + 0x24) * D_001DC7C4;
    if (*(u8 *)(moby + 0x20) == 0) {
        func_L36_0031D768(moby);
        *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), 0.0418879058f);
        *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), 0.15707963f);
        func_L01_0031FC60(moby);
    }
}
/* localdecomp:end func_L36_0031D5F0 */
