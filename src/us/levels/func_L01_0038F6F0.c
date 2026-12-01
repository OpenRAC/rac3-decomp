/* NTSC-U counterpart of func_L01_00390AB8 (src/levels/shared/L01_0038EB80.c). */
#include "common.h"
#include "vu0.h"
extern s32 D_L01_001D673C;
extern u8 *D_L01_00221118[];
#include "vu0.h"
extern f32 func_0037E250(f32 low, f32 high);


/* localdecomp:start func_L01_0038F6F0 */
typedef struct { f32 f[4]; } __attribute__((aligned(16))) Vec_00390AB8;
typedef struct { f32 pos[4]; u8 pad10[0x10]; f32 strength; s32 pad24; s32 time; s32 mode; } Effect_00390AB8;
extern Effect_00390AB8 D_L01_001E2AC0;
extern u8 *D_L01_00221118[];
extern s32 D_L01_001D673C;
__asm__(".extern D_L01_001D673C, 16");
void func_L01_0038F6F0(u8 *obj, f32 *dir1, f32 *dir2) {
    extern void func_003886E8(f32 *, f32 *, f32);
    extern f32 func_00388770(void *);
    extern f32 func_00388730(void *, void *);
    extern void func_00388830(void *, void *, f32);
    extern f32 func_0037E250(f32, f32);
    extern f32 func_L01_00440918(f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern f32 func_0037E2A8(void);
    extern s32 func_0037E1D8(s32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern f32 func_00388A28(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern void *func_L01_0040C188(void *, void *, f32);
    extern void *func_L01_003DE3A8(void *, void *, s32);
    extern u8 *func_L01_0039C2F8(void *, void *, void *);
    extern u8 *func_L01_0046DCB8(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern u8 *func_L01_00467BD8(void *, u32, u32, f32, f32, s32);
    extern s32 func_L01_004C7670(void);
    Vec_00390AB8 d, e, c, b, ppos, pvel;
    u8 *vars = *(u8 **)(obj + 0x68);
    f32 two = 2.0f;
    f32 dist, yaw;
    s32 m, i, j, k;
    func_003886E8(dir1, dir1, two);
    vec_sub_ab(&d, &D_L01_001E2AC0, obj + 0x10);
    dist = func_00388770(&d);
    obj[0x20] = 0;
    /* five random shots, each flattened against dir2 (remove its component, add a random
     * multiple of it) and sent out from the object */
    for (k = 0; k < 5; k++) {
        f32 dot, k, sc;
        *(vu0_q *)&b = 0;
        b.f[0] = func_0037E250(-1.0f, 1.0f);
        b.f[1] = func_0037E250(-1.0f, 1.0f);
        c = b;
        dot = func_00388730(&c, dir2);
        func_00388830(&e, dir2, dot);
        vec_sub_ab(&c, &c, &e);
        k = func_0037E250(1.0f, 2.0f);
        func_00388830(&e, dir2, k);
        vec_add_ab(&c, &c, &e);
        sc = two * func_0037E250(3.5f, 5.0f);
        func_00388830(&c, &c, sc * 0.0166666675f);
        vec_add_ab(&c, &c, dir1);
        b = *(Vec_00390AB8 *)(obj + 0x10);
        b.f[2] = b.f[2] + 0.5f;
        func_L01_003DE3A8(&b, &c, 0);
    }
    /* one big shot toward D_L01_001E2AC0 */
    *(vu0_q *)&b = 0;
    b.f[0] = func_0037E250(-1.0f, 1.0f);
    b.f[1] = func_0037E250(-1.0f, 1.0f);
    b.f[2] = func_0037E250(-1.0f, 1.0f);
    d.f[2] = d.f[2] + dist * 0.5f;
    c = b;
    func_00388830(&c, &c, (dist / 5.0f) * 0.0166666675f);
    func_00388830(&d, &d, (dist + dist) * 0.0166666675f);
    vec_add_ab(&c, &c, &d);
    func_L01_0040C188(&c, &c, 0.166666672f);
    b = *(Vec_00390AB8 *)(obj + 0x10);
    b.f[2] = b.f[2] + 0.5f;
    func_L01_0039C2F8(obj, &b, &c);
    *(s32 *)vars = 0;
    obj[0xBC] = 0;
    D_L01_001E2AC0.strength = dist < 20.0f ? 0.4f - dist * 0.017500000074505806f : 0.050000011920928955f;
    D_L01_001E2AC0.mode = 0;
    D_L01_001E2AC0.time = 25;
    yaw = func_00388A28(D_L01_001E2AC0.pos[0] - *(f32 *)(obj + 0x10), D_L01_001E2AC0.pos[1] - *(f32 *)(obj + 0x14));
    /* two sprays of 20 particles around the yaw (second with the third asset byte) */
    for (m = 0; m < 20; m++) {
        u8 *p;
        s32 kind = (s32)func_L01_00440918(2.0f, 5.0f);
        f32 size, speed, ang, h, vz;
        ppos.f[0] = *(f32 *)(obj + 0x10) + func_L01_00440918(0.0f, 0.1f);
        ppos.f[1] = *(f32 *)(obj + 0x14) + func_L01_00440918(0.0f, 0.1f);
        ppos.f[2] = *(f32 *)(obj + 0x18) + func_L01_00440918(0.0f, 0.1f);
        size = func_0037E250(0.7f, 1.4f);
        speed = func_0037E250(7.0f, 10.0f);
        ang = func_00389380(yaw, func_L01_00440918(0.0f, 1.3962634f));
        speed = speed * 0.0166666675f;
        pvel.f[0] = func_00388960(ang) * speed;
        pvel.f[1] = func_00388978(ang) * speed;
        pvel.f[2] = 0.0f;
        h = func_0037E250(0.0f, 12.0f);
        vz = h * 0.0166666675f;
        pvel.f[2] = vz;
        p = func_L01_0046DCB8(&ppos, &pvel, (func_0037E208(30, 50)), 0x6C182, kind, 0x30, 0x30, 0,
                size * 210000.0f, (size * 0.1f) * 210000.0f, 0.00444444455f);
        if (p != 0) p[2] = *D_L01_00221118[0x1A4 / 4];
    }
    for (j = 0; j < 20; j++) {
        u8 *p;
        s32 kind = (s32)func_L01_00440918(2.0f, 5.0f);
        f32 size, speed, ang, h, vz;
        ppos.f[0] = *(f32 *)(obj + 0x10) + func_L01_00440918(0.0f, 0.1f);
        ppos.f[1] = *(f32 *)(obj + 0x14) + func_L01_00440918(0.0f, 0.1f);
        ppos.f[2] = *(f32 *)(obj + 0x18) + func_L01_00440918(0.0f, 0.1f);
        size = func_0037E250(0.7f, 1.4f);
        speed = func_0037E250(7.0f, 10.0f);
        ang = func_00389380(yaw, func_L01_00440918(0.0f, 1.3962634f));
        speed = speed * 0.0166666675f;
        pvel.f[0] = func_00388960(ang) * speed;
        pvel.f[1] = func_00388978(ang) * speed;
        pvel.f[2] = 0.0f;
        h = func_0037E250(0.0f, 12.0f);
        vz = h * 0.0166666675f;
        pvel.f[2] = vz;
        p = func_L01_0046DCB8(&ppos, &pvel, (func_0037E208(30, 50)), 0x6C182, kind, 0x30, 0x30, 0,
                size * 210000.0f, (size * 0.05f) * 210000.0f, 0.00444444455f);
        if (p != 0) p[2] = *D_L01_00221118[0x88 / 4];
    }
    if (D_L01_001D673C == 0 && func_L01_004C7670() == 0) {
        for (i = 0; i < 5; i++) {
            u8 *p;
            f32 angle = func_0037E2A8();
            f32 radius = func_0037E250(0.5f, 2.75f);
            f32 size = func_0037E250(0.0f, 1.5f);
            f32 life = func_0037E250(3.0f, 5.0f);
            s32 alpha = func_0037E208(100, 160);
            ppos.f[0] = func_00388960(angle) * radius;
            ppos.f[1] = func_00388978(angle) * radius;
            ppos.f[2] = 0.0f;
            vec_add_ab(&ppos, &ppos, obj + 0x10);
            p = func_L01_00467BD8(&ppos, 0x5005D152, 0x5D152, size, life, alpha);
            if (p != 0) p[3] = func_0037E1D8(3) ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L01_0038F6F0 */
