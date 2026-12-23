#include "common.h"

/* types of func_L21_003A3F30, from upstream's L21_003A3BA0.c */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_3A25C0;

/* localdecomp:start func_L21_003A3DE8 */
extern u8 D_001D66B0;
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_L01_004450F0(u8 *a0, s32 a1, s32 a2);
extern s32 func_0038CAD0(void *);
extern void func_L21_003A3BA0(u8 *);
extern void func_003C2880(void *);
/* Breakable object: once damaged it throws debris and bolts and hides, then emits 15 timed
   particle bursts and removes itself. */
void func_L21_003A3DE8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        if (func_L01_00447490(moby, -1, 0) != 0) {
            func_003A52A0(0, 0, moby);
            ((void (*)(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32))func_L01_00451FE0)(moby, 0x3F, &D_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 2.0f, 3.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
            func_L01_00451E78(moby, 1, 0.0f);
            *(s32 *)(pvars + 4) = 15;
            moby[0x31] = 0;
            *(u16 *)(moby + 0x34) |= 1;
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 1:
        if (func_0038CAD0(pvars) != 0 && *(s32 *)(pvars + 4) > 0) {
            func_L21_003A3BA0(moby);
        }
        if (*(s32 *)(pvars + 4) == 0) {
            func_003C2880(moby);
        }
        break;
    }
}
/* localdecomp:end func_L21_003A3DE8 */

/* localdecomp:start func_L21_003A3F30 */
/* PAL port of the NTSC-U match src/us/levels/func_L21_003A25C0.c */


extern u8 D_L21_001D66B0[8];
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_L02_00429840(void *, void *, s32, s32, u8 *, u32, s32, s32, f32, f32, f32, f32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern s32 func_L01_003303B8(f32 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Destroys the moby with a sound, debris, glint pieces, sparks, an explosion and dropped bolts,
   then removes it. */
void func_L21_003A3F30(u8 *moby) {
    V4_3A25C0 position;

    func_003A52A0(0, 0, moby);
    func_L01_00451FE0(moby, 0x3F, D_L21_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                      1.0f, 3.0f, 1.0f, 3.0f, -1.0f, -1.0f, 1.0f, 1.0f);
    func_003C2F58(moby, 0, &position);
    func_L02_00429840(moby, &position, 0x14, 0, D_L21_001D66B0, 0x80808080, 0, 75, 1.0f, 3.0f, 0.4f, 0.7f);
    func_L02_003E2E38(moby, &position, 1.0f, D_L21_001D66B0, 0xF, 0, 1, 0.050000004f, 2.5f, 5.0f, 1.0f);
    func_L01_003303B8((f32 *)&position, 0, 0, 0, 0, 2, 5, 0, 0.7f, 0.0f, 0.0f, 0.0f,
                      0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x8080, 0x8040, 0, 0, 0, 0, 0x7F60A0FF, 0x280000FF, 0, 0);
    func_L01_00451E78(moby, 1, 0.0f);
    func_003C2880(moby);
}
/* localdecomp:end func_L21_003A3F30 */

/* localdecomp:start func_L21_003A4148 */
typedef int u128_t __attribute__((mode(TI)));

extern void func_L01_0043A430(u8 *a0, s32 a1, u8 *a2);
extern s32 func_00382468(s32 a0);
extern f32 func_003824E0(f32 a0, f32 a1);
extern void func_L01_004450F0(u8 *a0, s32 a1, s32 a2);

/* Sets up a floating moby: stores a look-at point 1 unit below it, picks a random turning speed
   and moves it to state 1. */
void func_L21_003A4148(u8 *moby, u8 *pvars) {
    f32 height;
    func_L01_0043A430(moby, 0, pvars);
    *(u8 *)(moby + 0x62) = 0xFF;
    *(u128_t *)(pvars + 0x40) = *(u128_t *)(moby + 0x10);
    height = *(f32 *)(pvars + 0x48);
    *(f32 *)(pvars + 0x48) = height - 1.0f;
    *(f32 *)(pvars + 0x54) = func_003824E0(0.05f, 0.001f);
    *(f32 *)(pvars + 0x54) = (f32)(func_00382468(2) + 1) * *(f32 *)(pvars + 0x54);
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L21_003A4148 */
