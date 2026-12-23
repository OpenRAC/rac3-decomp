#include "common.h"

/* localdecomp:start func_L11_0039C3D0 */
typedef struct { s32 f0; u8 f4; u8 f5; } V_39C3D0;
extern s32 D_L11_001DE000[2];   /* the next $gp slot read in level 11 is 0x1DE008 */
extern u8 D_001426E0[];
extern u8 D_001A4C60[];
extern void func_003C2880(void *);
extern s32 func_00382380(void *, s32, s32);

/* A one-shot save flag: removes the moby if its flag bit is already set, and sets the bit when
   the hero is inside its cuboid. */
void func_L11_0039C3D0(u8 *moby)
{
    V_39C3D0 *pvars = *(V_39C3D0 **)(moby + 0x68);
    u8 flag_bit = 1 << pvars->f5;

    if (D_001426E0[D_L11_001DE000[pvars->f4]] & flag_bit) {
        func_003C2880(moby);
        return;
    }
    if (func_00382380(D_001A4C60, pvars->f0, 0) != 0) {
        D_001426E0[D_L11_001DE000[pvars->f4]] |= flag_bit;
    }
}
/* localdecomp:end func_L11_0039C3D0 */
