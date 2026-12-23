#include "common.h"

/* localdecomp:start func_L10_003C67C0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C67C0;
typedef struct {
    V4_3C67C0 v;
    void *owner;
    s32 flags;
    s32 pad28;
    f32 f2c;
    s32 f30;
} S_3C67C0;

extern u8 D_L10_001D66B0[8];
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003D4D00(void *, s32, void *, S_3C67C0 *, f32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Update for an explosive prop: on damage it throws debris, damages everything within 1.4 units,
   drops bolts and removes itself. */
void func_L10_003C67C0(u8 *moby) {
    S_3C67C0 blast;

    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0x1F, D_L10_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        blast.owner = moby;
        blast.f2c = 2.0f;
        blast.v = *(V4_3C67C0 *)(moby + 0xC0);
        blast.flags = 0x8000000;
        blast.f30 = 0;
        func_003D4D00(moby + 0x10, 0x10, moby, &blast, 1.4f);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L10_003C67C0 */
