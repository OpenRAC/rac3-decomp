#include "common.h"

/* localdecomp:start func_L30_00340BA8 */
typedef struct {
    f32 x, y, z, w;
} V_00340BA8;

extern u8 D_L30_001D66B0;
extern u8 *D_L30_0021F16C __attribute__((section(".data")));
extern void func_0038CDF8(void *, void *, void *, f32);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_00445208(f32, void *, void *, void *, void *, void *);
extern s32 func_00382468(s32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Animates a beam from the moby to the point held in its pvars: jitters two control points at
   one and two thirds of the way, stores five points of the curve through them, and spawns two
   glow particles at the end point. */
void func_L30_00340BA8(u8 *moby) {
    V_00340BA8 control1;
    V_00340BA8 control2;
    u8 *pvars;
    V_00340BA8 *points;
    s32 i;
    s32 c;
    u8 *r;

    pvars = *(u8 **)(moby + 0x68);
    points = (V_00340BA8 *)(pvars + 0x30);
    func_0038CDF8(&control1, moby + 0x10, *(void **)(pvars + 0x20), 0.333f);
    func_0038CDF8(&control2, moby + 0x10, *(void **)(pvars + 0x20), 0.6667f);
    control1.x += func_L01_00443A18(0.0f, 0.5f);
    control1.y += func_L01_00443A18(0.0f, 0.5f);
    control1.z += func_L01_00443A18(0.0f, 1.5f);
    control2.x += func_L01_00443A18(0.0f, 0.5f);
    control2.y += func_L01_00443A18(0.0f, 0.5f);
    control2.z += func_L01_00443A18(0.0f, 1.5f);
    for (i = 0; i < 5; i++) {
        func_L01_00445208((f32)i * 0.25f, points, moby + 0x10, *(void **)(pvars + 0x20), &control1, &control2);
        points++;
    }
    c = func_00382468(0xFF);
    r = func_L01_0046FB40(*(void **)(pvars + 0x20), &D_L30_001D66B0, 2, 0x802020, c, 0x60, 0x10, 420000.0f, 420000.0f, 0.0f, 1);
    if (r != 0) {
        r[2] = *D_L30_0021F16C;
    }
    c = (c + 0x80) % 0xFF;
    r = func_L01_0046FB40(*(void **)(pvars + 0x20), &D_L30_001D66B0, 2, 0x802020, c, 0x40, 0x60, 420000.0f, 420000.0f, 0.0f, 1);
    if (r != 0) {
        r[2] = *D_L30_0021F16C;
    }
}
/* localdecomp:end func_L30_00340BA8 */
