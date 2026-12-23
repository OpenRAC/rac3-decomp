#include "common.h"

/* localdecomp:start func_L39_005D8D18 */
extern u8 D_L39_0024362C;
extern s32 D_L39_00243628;
extern s32 *D_L39_00241120[];
extern f32 D_L39_0024C2A8[];
extern f32 D_L39_0024C2AC[];
extern f32 D_L39_0024C2B0[];
extern f32 D_L39_0024C2B4[];
extern void func_003E82F8(s32);
extern s32 func_L01_00516AA0(s32, s32, s32);

/* While the match HUD is open, stores the two teams' bar fractions and flash amounts for its
   update and shows the screen. */
void func_L39_005D8D18(s32 value, f32 *fractions, f32 *flashes) {
    if (D_L39_0024362C) {
        func_003E82F8(*D_L39_00241120[0] < 2 ? 0 : 4);
        D_L39_00243628 = value;
        D_L39_0024C2A8[0] = fractions[0];
        D_L39_0024C2AC[0] = fractions[1];
        D_L39_0024C2B0[0] = flashes[0];
        D_L39_0024C2B4[0] = flashes[1];
        func_L01_00516AA0(0x70000, 1, 1);
    }
}
/* localdecomp:end func_L39_005D8D18 */
