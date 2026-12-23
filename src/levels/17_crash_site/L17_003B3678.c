#include "common.h"

/* localdecomp:start func_L17_003B3678 */
typedef struct { s32 cuboid; s32 delay_frames; } S_3678_D;
typedef struct { u8 p0[0x20]; u8 state; u8 p21[0x47]; S_3678_D *pvars; u8 p6C[0x50]; u8 delay_ticks; } S_3678_O;
extern u8 D_001A4C60[];
extern void func_L01_003B7C98(void *);
extern s32 func_00382380(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L17_003B3790(void *);
/* Update of a moby that breaks apart when the hero enters the cuboid in its pvars, at once or
   after the delay stored there (in 60 Hz frames). */
void func_L17_003B3678(S_3678_O *moby) {
    S_3678_D *pvars = moby->pvars;
    switch (moby->state) {
    case 0:
        func_L01_003B7C98(moby);
        break;
    case 1:
        if (func_00382380(D_001A4C60, pvars->cuboid, 0) == 0) return;
        if (pvars->delay_frames <= 0) {
            func_L17_003B3790(moby);
        } else {
            func_L01_004450F0(moby, 2, -1);
            moby->delay_ticks = (pvars->delay_frames * 5 + 2) / 6;
        }
        break;
    case 2:
        moby->delay_ticks--;
        if (moby->delay_ticks == 0) func_L17_003B3790(moby);
        break;
    }
}
/* localdecomp:end func_L17_003B3678 */
