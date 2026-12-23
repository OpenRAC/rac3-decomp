#include "common.h"

/* localdecomp:start func_L30_0034E710 */
#include "vu0.h"
extern s32 D_L30_001DD58C; __asm__(".extern D_L30_001DD58C, 4");
extern s32 D_L30_001DD530; __asm__(".extern D_L30_001DD530, 4");
extern s32 D_L30_001DD534; __asm__(".extern D_L30_001DD534, 4");
extern f32 D_L30_001DD54C; __asm__(".extern D_L30_001DD54C, 4");
extern s32 D_L30_001DD550; __asm__(".extern D_L30_001DD550, 4");
extern s32 D_L30_001DD568; __asm__(".extern D_L30_001DD568, 4");
extern s32 D_L30_001DD56C; __asm__(".extern D_L30_001DD56C, 4");
extern f32 D_L30_001DD574; __asm__(".extern D_L30_001DD574, 4");
extern s32 D_L30_001DD578; __asm__(".extern D_L30_001DD578, 4");
extern f32 D_L30_001DD5C8; __asm__(".extern D_L30_001DD5C8, 4");
extern f32 D_L30_001DD5CC; __asm__(".extern D_L30_001DD5CC, 4");
extern f32 D_L30_001DD5D0; __asm__(".extern D_L30_001DD5D0, 4");
extern f32 D_L30_001DD5D4; __asm__(".extern D_L30_001DD5D4, 4");
extern f32 D_L30_001DD5D8; __asm__(".extern D_L30_001DD5D8, 4");
extern f32 D_L30_001DD5DC; __asm__(".extern D_L30_001DD5DC, 4");
extern f32 D_L30_001DD5E0; __asm__(".extern D_L30_001DD5E0, 4");
typedef struct { s16 a, b; f32 c; s32 d, e, f; void *g; } S_0034E710;
extern S_0034E710 D_L30_001E1240 __attribute__((section(".sdata")));
extern S_0034E710 D_L30_001E1260 __attribute__((section(".sdata")));
extern void func_L30_0034E548(void *, void *);
extern void func_L30_0034E8A8(void *, void *);
extern void func_L03_0034B218(void *, s32, s32, f32, s32, void *);
extern void func_003C2880(void *);
extern s32 func_L01_00445F40(u8 *, s32);
extern void func_003C7DD8(void *);
/* Initialises a weapon pickup: sets up the two particle emitters once, sets model and scale from
   its type (removing it for a bad type or no ammo), scales the respawn time by 5/6 and sets its
   angles. */
void func_L30_0034E710(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 type;
    f32 x, y, z;
    if (D_L30_001DD58C == 0) {
        D_L30_001DD58C = 1;
        func_L03_0034B218(&D_L30_001E1240, D_L30_001DD530, D_L30_001DD534, D_L30_001DD54C, D_L30_001DD550, func_L30_0034E548);
        func_L03_0034B218(&D_L30_001E1260, D_L30_001DD568, D_L30_001DD56C, D_L30_001DD574, D_L30_001DD578, func_L30_0034E8A8);
    }
    qzero(pvars);
    type = *(s32 *)(pvars + 0x14);
    if (type < 1 || type > 5 || *(s32 *)(pvars + 0x18) <= 0) {
        func_003C2880(moby);
        return;
    }
    if (type == 1) {
        func_L01_00445F40(moby, 0x15D5);
        *(f32 *)(moby + 0x2C) = D_L30_001DD5D4 * *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    } else if (type == 2) {
        func_L01_00445F40(moby, 0x1C7C);
        *(f32 *)(moby + 0x2C) = D_L30_001DD5D8 * *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    } else if (type == 3) {
        func_L01_00445F40(moby, 0x1C7D);
        *(f32 *)(moby + 0x2C) = D_L30_001DD5DC * *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    } else if (type == 4) {
        func_L01_00445F40(moby, 0x1C7E);
        *(f32 *)(moby + 0x2C) = D_L30_001DD5E0 * *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    }
    func_003C7DD8(moby);
    moby[0x40] = 0;
    moby[0x41] = 0;
    *(u16 *)(moby + 0x34) &= 0xFFFA;
    if (*(s32 *)(pvars + 0x24) >= 0) {
        *(s32 *)(pvars + 0x24) = (*(s32 *)(pvars + 0x24) * 5 + 2) / 6;
    }
    x = D_L30_001DD5C8;
    y = D_L30_001DD5CC;
    z = D_L30_001DD5D0;
    *(f32 *)(moby + 0xF0) = x;
    *(f32 *)(moby + 0xF4) = y;
    *(f32 *)(moby + 0xF8) = z;
}
/* localdecomp:end func_L30_0034E710 */
