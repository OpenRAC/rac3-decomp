/* NTSC-U counterpart of func_L01_0033EF90 (src/levels/shared/L01_0033E0C8.c). */
#include "common.h"

/* localdecomp:start func_L01_0033E828 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0033EF90;
extern V4_0033EF90 D_L01_001E2A40_0033E828;
extern u8 D_L01_001D66B0_0033E828[8];
__asm__(".extern D_L01_001D66B0_0033E828, 16");
extern f32 D_L01_001DD09C;
extern s32 D_L01_001DD0A0;
extern s32 D_L01_001DD0A4;
extern f32 D_L01_001DD0A8;
extern f32 D_L01_001DD0AC;
extern u32 D_L01_001DD0B0;
extern u32 D_L01_001DD0B4;
__asm__(".extern D_L01_001DD09C, 4");
__asm__(".extern D_L01_001DD0A0, 4");
__asm__(".extern D_L01_001DD0A4, 4");
__asm__(".extern D_L01_001DD0A8, 4");
__asm__(".extern D_L01_001DD0AC, 4");
__asm__(".extern D_L01_001DD0B0, 4");
__asm__(".extern D_L01_001DD0B4, 4");
extern f32 func_0037E2A8(void);
extern void func_00389158(void *, void *, void *, f32);
extern s32 func_0037E1D8(s32);
extern void func_00388830(void *, void *, f32);
extern u8 *func_L01_004633E8(void *, f32, f32, f32, f32, s32, void *, u32, s32);

void func_L01_0033E828(u8 *m) {
    V4_0033EF90 axis;
    V4_0033EF90 delta;
    V4_0033EF90 rotated;
    V4_0033EF90 at;
    V4_0033EF90 velocity;
    s32 spin;
    s32 life;
    u8 *p;
    u8 *q;
    u8 *q2;

    *(vu0_q *)&axis = 0;
    axis.z = D_L01_001DD0A8;
    vec_sub_ab(&delta, &D_L01_001E2A40_0033E828, m + 0x10);
    func_00389158(&rotated, &axis, &delta, func_0037E2A8());
    vec_add_ba(&at, m + 0x10, &rotated);
    spin = func_0037E1D8(16);
    if (func_0037E1D8(2)) {
        spin = -spin;
    }
    life = D_L01_001DD0A4;
    func_00388830(&velocity, &rotated, -(D_L01_001DD0A8 / (f32)life));
    p = func_L01_004633E8(&at, 0.5f, 1.0f, 0.99f, D_L01_001DD09C * 210000.0f, spin, &velocity, D_L01_001DD0A0, 0);
    if (p != 0) {
        *(s16 *)(p + 0xA) = life;
        q2 = p + 0x20;
        *(s32 *)(q2 + 4) = 3;
        q2[0xA] = 0x7F;
        q2[0xB] = p[0xA];
    }
    if (func_0037E1D8(3) == 0) {
        func_00388830(&delta, &delta, -0.5f);
        vec_add_ab(&at, m + 0x10, &delta);
        p = func_L01_004633E8(&at, 0.1f, 1.0f, 0.8f, D_L01_001DD0AC * 210000.0f, spin, D_L01_001D66B0_0033E828, (D_L01_001DD0B0 & 0xFFFFFF) | (D_L01_001DD0B4 << 24), 0);
        if (p != 0) {
            *(s16 *)(p + 0xA) = 60;
            p[3] = 0x44;
            q = p + 0x20;
            *(s32 *)(q + 4) = 3;
            q[0xA] = (u8)D_L01_001DD0B4;
            q[0xB] = p[0xA];
        }
    }
}
/* localdecomp:end func_L01_0033E828 */
