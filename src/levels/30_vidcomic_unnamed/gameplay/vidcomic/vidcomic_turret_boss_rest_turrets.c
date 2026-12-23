#include "common.h"

/* localdecomp:start func_L30_00349280 */
__asm__(".extern D_001DF71C, 16");
extern u8 *D_001DF71C;
extern s32 func_0038CAD0(void *);
extern void func_L30_0034BC90(void *, f32, s32, s32);

/* For each pair of the boss's turrets whose attack timer has run out, puts both back into turret
   state 4. */
void func_L30_00349280(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (func_0038CAD0(pvars + 0x110)) {
        func_L30_0034BC90(D_001DF71C + (*(s32 *)(pvars + 0x104) << 8), -0.77f, 4, 0x3C);
        func_L30_0034BC90(D_001DF71C + (*(s32 *)(pvars + 0x108) << 8), -0.77f, 4, 0x3C);
    }
    if (func_0038CAD0(pvars + 0x120)) {
        func_L30_0034BC90(D_001DF71C + (*(s32 *)(pvars + 0x114) << 8), -0.77f, 4, 0x3C);
        func_L30_0034BC90(D_001DF71C + (*(s32 *)(pvars + 0x118) << 8), -0.77f, 4, 0x3C);
    }
}
/* localdecomp:end func_L30_00349280 */
