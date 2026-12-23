#include "common.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { V4 r[3]; } M3;

/* localdecomp:start func_L23_003373D0 */
__asm__(".extern D_L23_001DCCE8, 4");
extern f32 D_L23_001DCCE8;
extern f32 D_L23_001DBCCC;
extern s32 D_001A71A4[];
extern M3 D_L23_001E1DC0;
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(void *, void *);
extern void func_003C48A8(void *, void *);

/* Spawns a class 0x100 moby that follows src, copying its rotation (or a fixed matrix while the
   hero state is 1) and placing it at pos at twice the computed scale, with a 125 timer. Returns
   it or 0. */
u8 *func_L23_003373D0(u8 *parent, V4 *pos, s32 target)
{
    u8 *moby = func_003C24B0(0x100, 0x80);
    u8 *vars;

    if (moby != 0) {
        vars = *(u8 **)(moby + 0x68);
        func_L01_00456160(moby, parent);
        *(f32 *)(moby + 0x2C) *= D_L23_001DCCE8 * D_L23_001DBCCC;
        *(f32 *)(vars + 0x2C) = 0.40000004f;
        *(M3 *)(moby + 0xC0) = *(M3 *)(parent + 0xC0);
        if (D_001A71A4[0] == 1)
            *(M3 *)(moby + 0xC0) = D_L23_001E1DC0;
        func_003C48A8(moby + 0xC0, moby + 0xF0);
        *(u8 **)(vars + 0x20) = parent;
        *(s32 *)(vars + 0x28) = target;
        *(V4 *)(moby + 0x10) = *pos;
        *(s32 *)(vars + 0x24) = 0x7D;
        *(f32 *)(moby + 0x2C) += *(f32 *)(moby + 0x2C);
    }
    return moby;
}
/* localdecomp:end func_L23_003373D0 */
