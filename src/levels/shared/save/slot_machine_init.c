#include "common.h"

/* localdecomp:start func_L13_003C5430 */
__asm__(".extern D_L13_001DEB58, 4");
extern f32 D_L13_001DEB58;
extern f32 D_L13_001E1B20[];
extern s32 D_L13_001E1B18[];
extern f32 func_003824E0(f32, f32);
extern void func_003C6FB0(s32, u32 *, u32 *, u32 *);

/* Sets up the slot machine: copies the five base prize weights into the working table, picks a
   random color-pulse speed and remembers the moby's color. */
void func_L13_003C5430(u8 *moby) {
    u32 red;
    u32 green;
    u32 blue;
    u8 *pvars;
    f32 *base_weights;
    s32 i;

    pvars = *(u8 **)(moby + 0x68);
    base_weights = &D_L13_001DEB58;
    for (i = 0; i < 5; i++) {
        D_L13_001E1B20[i] = base_weights[i];
    }
    *(f32 *)(pvars + 0x25C) = func_003824E0(0.0628318564f, 0.1675516218f);
    func_003C6FB0((s32)moby, &red, &green, &blue);
    *(u8 *)(pvars + 0x264) = *(u8 *)&red;
    *(u8 *)(pvars + 0x265) = *(u8 *)&green;
    *(u8 *)(pvars + 0x266) = *(u8 *)&blue;
    D_L13_001E1B18[0] = 0;
}
/* localdecomp:end func_L13_003C5430 */
