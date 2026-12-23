#include "common.h"

/* localdecomp:start func_L14_0035DA48 */
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern u8 *func_L01_003F79D8(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern f32 D_L14_001E20D8[];
extern void func_L01_002FFF00(void);

/* Breaks part idx off the moby: clears its bit, lowers the count of attached parts and throws it
   out as a spinning drop in a random direction and speed. */
void func_L14_0035DA48(u8 *moby, s32 part_index) {
    f32 velocity[3];
    f32 angle;
    f32 speed;
    u8 *drop;
    s32 part_bit = 1 << part_index;

    *(u16 *)(moby + 0x7C) &= ~part_bit;
    (*(u16 **)(moby + 0x68))[0x36 / 2]--;
    angle = func_0038DAB8(func_L01_00443A18(90.0f, 120.0f) * 0.017453292f, D_L14_001E20D8[0]);
    speed = func_003824E0(2.0f, 4.0f) * 0.020000001f;
    velocity[0] = func_0038D098(angle) * speed;
    velocity[1] = func_0038D0B0(angle) * speed;
    velocity[2] = 0.0f;
    velocity[2] = func_003824E0(5.0f, 8.0f) * 0.020000001f;
    drop = func_L01_003F79D8(moby, 1, *(s16 *)(moby + 0xAA), part_index, moby + 0x10, moby + 0xF0, velocity, 0xFF, 10.0f, 15.0f, 0x50, 0, 0x80);
    if (drop != 0)
        *(void (**)(void))(drop + 0x64) = func_L01_002FFF00;
}
/* localdecomp:end func_L14_0035DA48 */
