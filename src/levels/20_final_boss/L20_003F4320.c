#include "common.h"
#include "vu0.h"

/* declared by functions of L20_003F1A78.c, which this file was cut from */
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* localdecomp:start func_L20_003F4320 */
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Spawns a moby of class 0x1D91 at the position a0 with radius x and a second value y, and puts
   it in state 0. Returns it, or 0 if none was free. */
u8 *func_L20_003F4320(u8 *position, f32 radius, f32 y) {
    u8 *moby;
    u8 *pvars;

    moby = func_003C24B0(0x1D91, 0xB0);
    if (moby == 0) {
        return 0;
    }
    moby[0x20] = 0;
    moby[0x30] = 0xFF;
    *(s16 *)(moby + 0x32) = 0xFF;
    pvars = *(u8 **)(moby + 0x68);
    *(vu0_q *)(moby + 0x10) = *(vu0_q *)position;
    *(f32 *)(pvars + 0x90) = 10.0f;
    qzero(pvars);
    *(f32 *)(pvars + 0x94) = 10.0f;
    *(f32 *)(pvars + 0x98) = radius;
    *(f32 *)(pvars + 0x9C) = y;
    func_L01_004450F0(moby, 0, -1);
    return moby;
}
/* localdecomp:end func_L20_003F4320 */
