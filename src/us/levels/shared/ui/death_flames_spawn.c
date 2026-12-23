#include "common.h"
#include "vu0.h"

typedef struct { s32 first, second; } Colors_00314158;
typedef struct { vu0_v4 pos; u8 pad10[0x450]; } Cam_00314620;

/* NTSC-U counterpart of func_L01_00314C90. Particle lifetimes and rates use 60 Hz. */
/* localdecomp:start func_L01_003148F0 */
typedef struct { vu0_v4 a, b; } Scratch_00314C90;
typedef struct {
    u8 pad0[0x19];
    u8 b19;
} R_00314C90;
extern u8 D_L01_001D66B0[8];
extern u8 D_L01_00221118[];
extern s32 D_001D52F0;
extern Cam_00314620 D_L01_001E2AC0[];
extern f32 D_L01_001DC7C0;
__asm__(".extern D_L01_001DC7C0, 4");
extern s32 D_L01_001DC7CC;
__asm__(".extern D_L01_001DC7CC, 4");
extern s32 D_L01_001DC7C8;
__asm__(".extern D_L01_001DC7C8, 4");

void func_L01_003148F0(u8 *obj, Colors_00314158 *colors, f32 t) {
    extern R_00314C90 *func_L01_00445EB8(void *);
    extern s32 func_003BD668(void *, s32);
    extern void func_0037E2F0(void *, f32, f32);
    extern f32 func_L01_00440918(f32, f32);
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern u8 *func_L01_0046DCB8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_003886C0(void *, void *, void *, f32);
    extern s32 func_L01_00444800(void *, s32, void *, s32, f32);
    extern f32 func_00388A28(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 pts[16];
    R_00314C90 *r;
    s32 count;
    s32 num;
    s32 k;
    s32 n;
    u8 *g;

    r = func_L01_00445EB8(obj);
    if (r == 0) {
        return;
    }
    count = func_003BD668(obj, 0);
    if (count != 0) {
        Scratch_00314C90 *e = (Scratch_00314C90 *)0x70000000;

        for (k = 0; k < count; k++, e++) {
            f32 size;

            g = D_L01_00221118;
            if (e->b.w == 0.0f) {
                u8 *p;

                *(vu0_q *)&a = *(vu0_q *)&e->a;
                a.w = 1.0f;
                func_0037E2F0(&b, 0.0f, e->a.w);
                vec_add_ab(&a, &a, &b);
                n = func_L01_00440918(2.0f, 5.0f);
                size = func_0037E250(0.7f, 1.0f) * e->a.w;
                func_L01_0046DCB8(&a, D_L01_001D66B0, func_0037E208(10, 15), 0x407FFF, n, 0x7F,
                                  0x7F, size * 210000.0f, 0.01f * 210000.0f, -0.00083333335f, 1);
                n *= -2;
                p = func_L01_0046DCB8(&a, D_L01_001D66B0, func_0037E208(10, 15), 0x20FF, n, 0x30,
                                      0x30, (size *= 6.0f) * 210000.0f, 0.02f * 210000.0f, -0.00083333335f, 0);
                if (p != 0) {
                    p[2] = **(u8 **)(g + 0x198);
                }
            } else {
                u8 *p;

                *(vu0_q *)&a = *(vu0_q *)&e->a;
                *(vu0_q *)&b = *(vu0_q *)&e->b;
                a.w = 1.0f;
                b.w = 1.0f;
                func_003886C0(&c, &a, &b, func_0037E250(0.0f, 1.0f));
                c.x += func_0037E250(-e->a.w * 0.4f, e->a.w * 0.4f);
                c.y += func_0037E250(-e->a.w * 0.4f, e->a.w * 0.4f);
                c.z += func_0037E250(-e->a.w * 0.4f, e->a.w * 0.4f);
                n = func_L01_00440918(2.0f, 5.0f);
                size = func_0037E250(0.7f, 1.0f) * e->a.w;
                p = func_L01_0046DCB8(&c, D_L01_001D66B0, func_0037E208(10, 15), 0, n, 0x4F,
                                      0x4F, size * 210000.0f, 0.01f * 210000.0f, -0.00083333335f, 1);
                n *= -2;
                if (p != 0) {
                    p[2] = **(u8 **)(g + D_L01_001DC7CC * 4);
                    p[3] = 0x44;
                }
                p = func_L01_0046DCB8(&c, D_L01_001D66B0, func_0037E208(10, 15), D_L01_001DC7C8, n, 0x20,
                                      0x10, size * 4.0f * 210000.0f, 0.02f * 210000.0f, -0.00083333335f, 0);
                if (p != 0) {
                    p[2] = **(u8 **)(g + 0xD4);
                }
            }
        }
        return;
    }
    num = func_L01_00444800(obj, 0x10, pts, r->b19, D_L01_001DC7C0);
    {
        f32 ang;
        f32 speed;
        f32 dir;
        s32 j;
        u8 *g2;

        ang = func_00388A28(D_L01_001E2AC0[D_001D52F0].pos.x - ((vu0_v4 *)(obj + 0x10))->x,
                            D_L01_001E2AC0[D_001D52F0].pos.y - ((vu0_v4 *)(obj + 0x10))->y);
        for (j = 0; j < num; j++) {
            f32 size;
            u8 *p;
            n = func_L01_00440918(2.0f, 5.0f);
            size = func_0037E250(0.6f, 1.0f) * 0.1f;
            speed = func_0037E250(9.0f, 12.0f);
            dir = func_00389380(ang, func_L01_00440918(0.0f, 1.3962634f));
            speed *= 0.0166666675f;
            a.x = func_00388960(dir) * speed;
            a.y = func_00388978(dir) * speed;
            a.z = 0.0f;
            a.z = func_0037E250(0.0f, 12.0f) * 0.0166666675f;
            func_L01_0046DCB8(&pts[j], D_L01_001D66B0, func_0037E208(30, 50), 0x407FFF, n, 0x7F,
                              0x7F, size * 210000.0f, 0.01f * 210000.0f, 0.00083333335f, 1);
            g2 = D_L01_00221118;
            n *= -2;
            p = func_L01_0046DCB8(&pts[j], D_L01_001D66B0, func_0037E208(30, 50), 0x20FF, n, 0x30,
                                  0x30, (size *= 6.0f) * 210000.0f, 0.02f * 210000.0f, 0.00083333335f, 0);
            if (p != 0) {
                p[2] = **(u8 **)(g2 + 0xD4);
            }
        }
    }
}
/* localdecomp:end func_L01_003148F0 */
