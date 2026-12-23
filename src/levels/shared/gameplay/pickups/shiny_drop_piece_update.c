#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_003000F8 */
extern s32 func_L01_003F7EE8(u8 *);
extern s32 func_00382468(s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_003C2880(void *);
extern f32 func_0038CE68(void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_L01_0043B9E8(u8 *, s32, s32, s32);
extern f32 D_L01_001DFB50;
extern u8 D_L01_001E29E0[];
/* Update of a shiny loose piece: falls with drop physics and fades out like other pieces, and
   tints itself from the color word at pvar +0x50 toward white by how squarely it faces
   D_L01_001E29E0 (probably a camera axis), with an occasional 20-frame glint (timer at moby
   +0x96). */
void func_L01_003000F8(u8 *moby) {
    u8 *pvars;
    f32 shine;
    s32 tint;
    u32 base_color;
    s32 glint_frames;
    u32 opacity;
    pvars = *(u8 **)(moby + 104);
    switch (moby[32]) {
    case 0:
        if (func_L01_003F7EE8(moby) != 0 || (0.8f < D_L01_001DFB50 && func_00382468(10) == 0)) {
            func_L01_004450F0(moby, 1, -1);
            *(u16 *)(moby + 52) |= 0x2800;
        }
        break;
    case 1:
        func_L01_003F7EE8(moby);
        opacity = moby[35];
        if (opacity < 2) {
            func_003C2880(moby);
            return;
        }
        moby[35] = opacity - 2;
        break;
    }
    shine = fabs_asm(func_0038CE68(moby + 192, D_L01_001E29E0));
    shine = shine * (shine * shine * shine * shine);
    if (*(u16 *)(moby + 150) != 0) {
        glint_frames = *(u16 *)(moby + 150);
        shine = (f32)(10 - abs_asm(glint_frames - 10)) * 0.1f;
        *(u16 *)(moby + 150) -= 1;
    } else if (func_00382468(45) == 0) {
        *(u16 *)(moby + 150) = 20;
    }
    base_color = *(u32 *)(pvars + 80);
    if ((base_color >> 24) != 0)
        shine = shine * 0.8f;
    tint = func_0038DBD8(base_color, -1, shine);
    {
        s32 blue = (tint >> 16) & 255;
        func_L01_0043B9E8(moby, tint & 255, (tint >> 8) & 255, blue);
    }
}
/* localdecomp:end func_L01_003000F8 */
