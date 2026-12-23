#include "common.h"

/* localdecomp:start func_L01_003E2BD8 */
#include "vu0.h"
extern f32 D_L01_001DF5AC;
__asm__(".extern D_L01_001DF5AC, 4");
extern f32 D_L01_001DF5B0;
__asm__(".extern D_L01_001DF5B0, 4");
extern f32 D_L01_001DF5B4;
__asm__(".extern D_L01_001DF5B4, 4");
extern f32 D_L01_001DF5B8;
__asm__(".extern D_L01_001DF5B8, 4");
extern f32 D_L01_001DF5BC;
__asm__(".extern D_L01_001DF5BC, 4");
extern s32 D_L01_001DF5C0;
__asm__(".extern D_L01_001DF5C0, 4");
extern s32 D_L01_001DF5C4;
__asm__(".extern D_L01_001DF5C4, 4");
extern s32 D_L01_001DF5C8;
__asm__(".extern D_L01_001DF5C8, 4");
extern s32 D_L01_001DF5CC;
__asm__(".extern D_L01_001DF5CC, 4");
/* Picks this frame's two sparkle colors from the effect's state and progress (color pulses
   inside fixed progress windows) and, unless both are zero, spawns sparkles on the target and
   every extra moby. */
void func_L01_003E2BD8(u8 *moby, u8 *vars)
{
    extern s32 func_0038DBD8(s32, s32, f32);
    extern s32 func_L01_003E25B8(u8 *, u8 *, vu0_q *, s32, s32);
    s32 color1, color2, i;
    vu0_q velocity;
    switch (moby[0x20]) {
    case 2:
        if (*(f32 *)(vars + 8) < D_L01_001DF5AC || D_L01_001DF5B4 < *(f32 *)(vars + 8)) {
            color1 = 0;
        } else {
            if (*(f32 *)(vars + 8) < D_L01_001DF5B0)
                color1 = func_0038DBD8(D_L01_001DF5C4, D_L01_001DF5C0,
                    (*(f32 *)(vars + 8) - D_L01_001DF5AC) / (D_L01_001DF5B0 - D_L01_001DF5AC));
            else
                color1 = func_0038DBD8(D_L01_001DF5C0, D_L01_001DF5C4,
                    (*(f32 *)(vars + 8) - D_L01_001DF5B0) / (D_L01_001DF5B4 - D_L01_001DF5B0));
        }
        if (*(f32 *)(vars + 8) < D_L01_001DF5B8 || D_L01_001DF5BC < *(f32 *)(vars + 8)) {
            color2 = 0;
        } else {
            color2 = func_0038DBD8(D_L01_001DF5CC, D_L01_001DF5C8,
                (*(f32 *)(vars + 8) - D_L01_001DF5B8) / (D_L01_001DF5BC - D_L01_001DF5B8));
        }
        break;
    case 3:
        color1 = 0;
        color2 = func_0038DBD8(D_L01_001DF5C8, D_L01_001DF5CC, *(f32 *)(vars + 8));
        break;
    default:
        return;
    }
    if (color1 == 0 && color2 == 0) return;
    if ((*(u16 *)(*(u8 **)(moby + 0xB8) + 0x34) & 0x20) &&
        *(u8 **)(*(u8 **)(moby + 0x68) + 0x1C)) {
        velocity = *(vu0_q *)(*(u8 **)(*(u8 **)(moby + 0x68) + 0x1C) + 0xA0);
    } else {
        qzero(&velocity);
    }
    func_L01_003E25B8(*(u8 **)(moby + 0xB8), vars, &velocity, color1, color2);
    for (i = 0; i < *(s32 *)(vars + 0xC); i++) {
        func_L01_003E25B8(*(u8 **)(vars + 0x20 + i * 4), vars, &velocity, color1, color2);
    }
}
/* localdecomp:end func_L01_003E2BD8 */
