#include "common.h"

typedef struct {
    u8 *obj;
    s32 col;
    s32 pad8;
    f32 t;
    u8 pad10[16];
} Ent_003153D8;
typedef struct {
    f32 v[4][4];
    u8 pad40[0x10];
    f32 w[4][2];
    unsigned long d70;
    u8 pad78[8];
    unsigned long d80;
} Obj317488;
typedef struct {
    u8 pad0[56];
    s32 w56;
    s32 w60;
} S_00142660;
typedef struct {
    u8 pad[8];
    s32 x8;
} S_142660;
typedef struct { u8 pad[20]; s32 id; u8 pad2[8]; } E_31ABE0;
typedef int u128_t __attribute__((mode(TI)));

typedef struct { u8 pad[0x1C]; s32 active; u8 pad20[0x10]; } E_L01_00272540_00318408;
typedef struct { u8 pad[0x44]; s32 active; u8 pad48[8]; } E_L01_00272780_00318408;
typedef struct { u8 pad0[0x25C0]; s32 x25C0; u8 pad25C4[0x2850 - 0x25C4]; s32 x2850; } G_00318408;

/* localdecomp:start func_L01_00314158 */
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_00314158;
typedef struct { s32 first, second; } Colors_00314158; /* two colours (0x00BBGGRR) */
extern Ent_003153D8 D_L01_00271B40[];
extern s32 D_L01_001E1740;
extern f32 D_L01_001DC778;
__asm__(".extern D_L01_001DC778, 4");
extern Colors_00314158 D_L01_001DC750;
__asm__(".extern D_L01_001DC750, 8");
extern Colors_00314158 D_L01_001DC758;
__asm__(".extern D_L01_001DC758, 8");
extern Colors_00314158 D_L01_001DC760;
__asm__(".extern D_L01_001DC760, 8");
extern Colors_00314158 D_L01_001DC768;
__asm__(".extern D_L01_001DC768, 8");
extern Colors_00314158 D_L01_001DC770;
__asm__(".extern D_L01_001DC770, 8");
extern void func_003C4138(f32 *, f32, f32);
extern s32 func_L01_00459590(void *, s32, f32);
extern void func_L01_00314620(u8 *, Colors_00314158 *, s32, f32, s32);
extern u8 **func_L01_00448FB8(u8 *);
extern void func_L01_0043B9E8(u8 *, s32, s32, s32);
extern void func_L01_00314C90(u8 *, Colors_00314158 *, f32);
extern void func_L01_00315350(u8 *);
extern void func_L01_003155A8(u8 *);
extern void func_L01_00315800(s32, s32);
extern void func_003C2880(u8 *);
/* the effect on obj is over: hand obj back to the effect's callback (restoring its colour and
   flag 2) or destroy it, then move the last entry into slot i */
static __inline__ void finish_00314158(s32 i, u8 *obj) {
    if (*(void (**)(u8 *))D_L01_00271B40[i].pad10 != 0) {
        s32 c = D_L01_00271B40[i].col;
        func_L01_0043B9E8(obj, c & 0xFF, (c >> 8) & 0xFF, (c >> 16) & 0xFF);
        obj[0x23] = 0x80;
        *(u16 *)(obj + 0x34) &= ~2;
        (*(void (**)(u8 *))D_L01_00271B40[i].pad10)(obj);
    } else {
        func_003C2880(obj);
    }
    {
        s32 n = D_L01_001E1740;
        D_L01_001E1740 = n - 1;
        D_L01_00271B40[i] = *(D_L01_00271B40 + n - 1);
    }
}

void func_L01_00314158(void) {
    s32 i;
    u8 *obj;
    f32 *phase;
    Colors_00314158 *colors;
    V_00314158 sphere;
    u8 **twin;

    for (i = 0; i < D_L01_001E1740; i++) {
        switch (D_L01_00271B40[i].pad8) {
        case 0: case 1: case 2: case 6: case 7:
            obj = D_L01_00271B40[i].obj;
            if (D_L01_00271B40[i].t != 0.0f) {
                colors = 0;
                func_003C4138(&D_L01_00271B40[i].t, 0.0f, D_L01_001DC778 * 0.020000001f /* 0x3CA3D70B */);
                sphere = *(V_00314158 *)(obj + 0x10);
                sphere.w = 5.0f;
                switch (D_L01_00271B40[i].pad8) {
                case 0: colors = &D_L01_001DC760; break;
                case 1: colors = &D_L01_001DC758; break;
                case 2: colors = &D_L01_001DC768; break;
                case 6: colors = &D_L01_001DC770; break;
                case 7: colors = &D_L01_001DC750; break;
                }
                if (func_L01_00459590(&sphere, 0, 96.0f) >= 0) {
                    func_L01_00314620(obj, colors, 0, D_L01_00271B40[i].t, D_L01_00271B40[i].pad8);
                    twin = func_L01_00448FB8(obj);
                    if (twin != 0 && *twin != 0) {
                        func_L01_00314620(*twin, colors, 0, D_L01_00271B40[i].t, D_L01_00271B40[i].pad8);
                    }
                }
                func_L01_00315800(i, colors[1].first);
                break;
            }
            finish_00314158(i, obj);
            break;
        case 3:
            obj = D_L01_00271B40[i].obj;
            phase = &D_L01_00271B40[i].t;
            if (*phase != 0.0f) {
                func_003C4138(phase, 0.0f, D_L01_001DC778 * 0.020000001f);
                func_L01_00314C90(obj, &D_L01_001DC758, *phase);
                func_L01_00315800(i, D_L01_001DC758.second);
                break;
            }
            finish_00314158(i, obj);
            break;
        case 4:
            obj = D_L01_00271B40[i].obj;
            phase = &D_L01_00271B40[i].t;
            if (*phase != 0.0f) {
                func_003C4138(phase, 0.0f, D_L01_001DC778 * 0.020000001f);
                if (0.9f <= *phase) {
                    ((void (*)(u8 *, Colors_00314158 *, f32))func_L01_00315350)(obj, &D_L01_001DC758, *phase);
                    twin = func_L01_00448FB8(obj);
                    if (twin != 0 && *twin != 0) {
                        ((void (*)(u8 *, Colors_00314158 *, f32))func_L01_00315350)(*twin, &D_L01_001DC758, *phase);
                    }
                }
                func_L01_00315800(i, D_L01_001DC758.second);
                break;
            }
            finish_00314158(i, obj);
            break;
        case 5:
            obj = D_L01_00271B40[i].obj;
            phase = &D_L01_00271B40[i].t;
            if (*phase != 0.0f) {
                func_003C4138(phase, 0.0f, D_L01_001DC778 * 0.020000001f);
                if (0.9f <= *phase) {
                    ((void (*)(u8 *, Colors_00314158 *, f32))func_L01_003155A8)(obj, &D_L01_001DC758, *phase);
                    twin = func_L01_00448FB8(obj);
                    if (twin != 0 && *twin != 0) {
                        ((void (*)(u8 *, Colors_00314158 *, f32))func_L01_003155A8)(*twin, &D_L01_001DC758, *phase);
                    }
                }
                func_L01_00315800(i, D_L01_001DC758.second);
                break;
            }
            finish_00314158(i, obj);
            break;
        }
    }
}
/* localdecomp:end func_L01_00314158 */

/* localdecomp:start func_L01_00314620 */
#include "vu0.h"
typedef struct { vu0_v4 a, b; } Scratch_00314620;
typedef struct { u8 pad0[0x19]; u8 b19; } R_00314620;
typedef struct { vu0_v4 pos; u8 pad10[0x450]; } Cam_00314620;
extern u8 D_L01_001D66B0[8];
extern u8 D_L01_00221098[];
extern Cam_00314620 D_L01_001E2A40[];
extern s32 D_001D52F0;
extern f32 D_L01_001DC780;
__asm__(".extern D_L01_001DC780, 4");
void func_L01_00314620(u8 *obj, Colors_00314158 *colors, s32 c, f32 t, s32 kind) {
    extern s32 func_003C2B88(void *, s32);
    extern void func_00382580(void *, f32, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382498(s32, s32);
    extern u8 *func_L01_004713C8(void *, void *, s32, f32, s32, s32, s32, s32, f32, f32, s32);
    extern void func_0038CDF8(void *, void *, void *, f32);
    extern s32 func_00382468(s32);
    extern R_00314620 *func_L01_00448FF0(void *);
    extern s32 func_L01_00447938(void *, s32, void *, s32, f32);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 d;
    vu0_v4 pts[16];
    R_00314620 *r;
    s32 count;
    s32 num;
    s32 k;
    s32 n;
    s32 v;
    u8 *g;

    count = func_003C2B88(obj, 0);
    if (count != 0) {
        Scratch_00314620 *e = (Scratch_00314620 *)0x70000000;

        for (k = 0; k < count; k++, e++) {
            g = D_L01_00221098;
            if (e->b.w == 0.0f) {
                u8 *p;
                f32 size;

                *(vu0_q *)&a = *(vu0_q *)&e->a;
                a.w = 1.0f;
                func_00382580(&b, 0.0f, e->a.w);
                vec_add_ab(&a, &a, &b);
                n = func_L01_00443A18(2.0f, 5.0f);
                size = func_003824E0(0.7f, 1.0f) * e->a.w;
                func_L01_004713C8(&a, D_L01_001D66B0, (func_00382498(10, 15) * 5 + 2) / 6, size * 210000.0f, colors->first, n, 0x7F, 0x7F,
                                  0.01f * 210000.0f, -0.0012f, 1);
                n *= -2;
                p = func_L01_004713C8(&a, D_L01_001D66B0, (func_00382498(10, 15) * 5 + 2) / 6, size * 6.0f * 210000.0f, colors->second, n, 0x30, 0x30,
                                  0.02f * 210000.0f, -0.0012f, 0);
                if (p != 0) {
                    p[2] = **(u8 **)(g + 0xD4);
                    if (kind == 7) p[3] = func_00382468(5) ? 0x44 : 0x48;
                }
            } else {
                u8 *p;
                f32 size;

                *(vu0_q *)&a = *(vu0_q *)&e->a;
                *(vu0_q *)&b = *(vu0_q *)&e->b;
                a.w = 1.0f;
                b.w = 1.0f;
                func_0038CDF8(&d, &a, &b, func_003824E0(0.0f, 1.0f));
                d.x += func_003824E0(-e->a.w * 0.4f, e->a.w * 0.4f);
                d.y += func_003824E0(-e->a.w * 0.4f, e->a.w * 0.4f);
                d.z += func_003824E0(-e->a.w * 0.4f, e->a.w * 0.4f);
                n = func_L01_00443A18(2.0f, 5.0f);
                size = func_003824E0(0.7f, 1.0f) * e->a.w;
                func_L01_004713C8(&d, D_L01_001D66B0, (func_00382498(10, 15) * 5 + 2) / 6, size * 210000.0f, colors->first, n, 0x7F, 0x7F,
                                  0.01f * 210000.0f, -0.0012f, 1);
                n *= -2;
                p = func_L01_004713C8(&d, D_L01_001D66B0, (func_00382498(10, 15) * 5 + 2) / 6, size * 6.0f * 210000.0f, colors->second, n, 0x30, 0x30,
                                  0.02f * 210000.0f, -0.0012f, 0);
                if (p != 0) {
                    p[2] = **(u8 **)(g + 0xD4);
                    if (kind == 7) p[3] = func_00382468(5) ? 0x44 : 0x48;
                }
            }
        }
        return;
    }
    r = func_L01_00448FF0(obj);
    v = c;
    if (r != 0 && v == 0) v = r->b19;
    num = func_L01_00447938(obj, 0x10, pts, v, D_L01_001DC780);
    {
        f32 ang;
        f32 speed;
        f32 dir;
        s32 j;
        u8 *g2;

        ang = func_0038D160(D_L01_001E2A40[D_001D52F0].pos.x - ((vu0_v4 *)(obj + 0x10))->x,
                            D_L01_001E2A40[D_001D52F0].pos.y - ((vu0_v4 *)(obj + 0x10))->y);
        for (j = 0; j < num; j++) {
            f32 size;
            u8 *p;
            n = func_L01_00443A18(2.0f, 5.0f);
            size = func_003824E0(0.6f, 1.0f) * 0.1f;
            speed = func_003824E0(9.0f, 12.0f);
            dir = func_0038DAB8(ang, func_L01_00443A18(0.0f, 1.3962634f));
            speed *= 0.020000001f;
            a.x = func_0038D098(dir) * speed;
            a.y = func_0038D0B0(dir) * speed;
            a.z = 0.0f;
            a.z = func_003824E0(0.0f, 12.0f) * 0.020000001f;
            func_L01_004713C8(&pts[j], D_L01_001D66B0, (func_00382498(30, 50) * 5 + 2) / 6, size * 210000.0f, colors->first, n, 0x7F, 0x7F,
                                  0.01f * 210000.0f, 0.0012f, 1);
            g2 = D_L01_00221098;
            n *= -2;
            p = func_L01_004713C8(&pts[j], D_L01_001D66B0, (func_00382498(30, 50) * 5 + 2) / 6, (size *= 6.0f) * 210000.0f, colors->second, n, 0x30, 0x30,
                                  0.02f * 210000.0f, 0.0012f, 0);
            if (p != 0) {
                p[2] = **(u8 **)(g2 + 0xD4);
            }
        }
    }
}
/* localdecomp:end func_L01_00314620 */

/* localdecomp:start func_L01_00314C90 */
#include "vu0.h"
typedef struct { vu0_v4 a, b; } Scratch_00314C90;
typedef struct {
    u8 pad0[0x19];
    u8 b19;
} R_00314C90;
extern u8 D_L01_001D66B0[8];
extern u8 D_L01_00221098[];
extern s32 D_001D52F0;
extern Cam_00314620 D_L01_001E2A40[];
extern f32 D_L01_001DC780;
__asm__(".extern D_L01_001DC780, 4");
extern s32 D_L01_001DC78C;
__asm__(".extern D_L01_001DC78C, 4");
extern s32 D_L01_001DC788;
__asm__(".extern D_L01_001DC788, 4");

void func_L01_00314C90(u8 *obj, Colors_00314158 *colors, f32 t) {
    extern R_00314C90 *func_L01_00448FF0(void *);
    extern s32 func_003C2B88(void *, s32);
    extern void func_00382580(void *, f32, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382498(s32, s32);
    extern u8 *func_L01_004713C8(void *, void *, s32, f32, s32, s32, s32, s32, f32, f32, s32);
    extern void func_0038CDF8(void *, void *, void *, f32);
    extern s32 func_L01_00447938(void *, s32, void *, s32, f32);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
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

    r = func_L01_00448FF0(obj);
    if (r == 0) {
        return;
    }
    count = func_003C2B88(obj, 0);
    if (count != 0) {
        Scratch_00314C90 *e = (Scratch_00314C90 *)0x70000000;

        for (k = 0; k < count; k++, e++) {
            f32 size;

            g = D_L01_00221098;
            if (e->b.w == 0.0f) {
                u8 *p;

                *(vu0_q *)&a = *(vu0_q *)&e->a;
                a.w = 1.0f;
                func_00382580(&b, 0.0f, e->a.w);
                vec_add_ab(&a, &a, &b);
                n = func_L01_00443A18(2.0f, 5.0f);
                size = func_003824E0(0.7f, 1.0f) * e->a.w;
                func_L01_004713C8(&a, D_L01_001D66B0, (func_00382498(10, 15) * 5 + 2) / 6, size * 210000.0f, 0x407FFF, n,
                                  0x7F, 0x7F, 0.01f * 210000.0f, -0.0012f, 1);
                n *= -2;
                p = func_L01_004713C8(&a, D_L01_001D66B0, (func_00382498(10, 15) * 5 + 2) / 6, (size *= 6.0f) * 210000.0f, 0x20FF, n,
                                      0x30, 0x30, 0.02f * 210000.0f, -0.0012f, 0);
                if (p != 0) {
                    p[2] = **(u8 **)(g + 0x198);
                }
            } else {
                u8 *p;

                *(vu0_q *)&a = *(vu0_q *)&e->a;
                *(vu0_q *)&b = *(vu0_q *)&e->b;
                a.w = 1.0f;
                b.w = 1.0f;
                func_0038CDF8(&c, &a, &b, func_003824E0(0.0f, 1.0f));
                c.x += func_003824E0(-e->a.w * 0.4f, e->a.w * 0.4f);
                c.y += func_003824E0(-e->a.w * 0.4f, e->a.w * 0.4f);
                c.z += func_003824E0(-e->a.w * 0.4f, e->a.w * 0.4f);
                n = func_L01_00443A18(2.0f, 5.0f);
                size = func_003824E0(0.7f, 1.0f) * e->a.w;
                p = func_L01_004713C8(&c, D_L01_001D66B0, (func_00382498(10, 15) * 5 + 2) / 6, size * 210000.0f, 0, n,
                                      0x4F, 0x4F, 0.01f * 210000.0f, -0.0012f, 1);
                n *= -2;
                if (p != 0) {
                    p[2] = **(u8 **)(g + D_L01_001DC78C * 4);
                    p[3] = 0x44;
                }
                p = func_L01_004713C8(&c, D_L01_001D66B0, (func_00382498(10, 15) * 5 + 2) / 6, size * 4.0f * 210000.0f, D_L01_001DC788, n,
                                      0x20, 0x10, 0.02f * 210000.0f, -0.0012f, 0);
                if (p != 0) {
                    p[2] = **(u8 **)(g + 0xD4);
                }
            }
        }
        return;
    }
    num = func_L01_00447938(obj, 0x10, pts, r->b19, D_L01_001DC780);
    {
        f32 ang;
        f32 speed;
        f32 dir;
        s32 j;
        u8 *g2;

        ang = func_0038D160(D_L01_001E2A40[D_001D52F0].pos.x - ((vu0_v4 *)(obj + 0x10))->x,
                            D_L01_001E2A40[D_001D52F0].pos.y - ((vu0_v4 *)(obj + 0x10))->y);
        for (j = 0; j < num; j++) {
            f32 size;
            u8 *p;
            n = func_L01_00443A18(2.0f, 5.0f);
            size = func_003824E0(0.6f, 1.0f) * 0.1f;
            speed = func_003824E0(9.0f, 12.0f);
            dir = func_0038DAB8(ang, func_L01_00443A18(0.0f, 1.3962634f));
            speed *= 0.020000001f;
            a.x = func_0038D098(dir) * speed;
            a.y = func_0038D0B0(dir) * speed;
            a.z = 0.0f;
            a.z = func_003824E0(0.0f, 12.0f) * 0.020000001f;
            func_L01_004713C8(&pts[j], D_L01_001D66B0, (func_00382498(30, 50) * 5 + 2) / 6, size * 210000.0f, 0x407FFF, n,
                              0x7F, 0x7F, 0.01f * 210000.0f, 0.0012f, 1);
            g2 = D_L01_00221098;
            n *= -2;
            p = func_L01_004713C8(&pts[j], D_L01_001D66B0, (func_00382498(30, 50) * 5 + 2) / 6, (size *= 6.0f) * 210000.0f, 0x20FF, n,
                                  0x30, 0x30, 0.02f * 210000.0f, 0.0012f, 0);
            if (p != 0) {
                p[2] = **(u8 **)(g2 + 0xD4);
            }
        }
    }
}
/* localdecomp:end func_L01_00314C90 */

/* localdecomp:start func_L01_00315350 */
#include "vu0.h"
typedef union { vu0_q q; f32 f[4]; } V_00315350;
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
void func_L01_00315350(u8 *m) {
    extern f32 func_003C3D30(u8 *, s32, s32, f32);
    extern s32 func_003C2B88(u8 *, s32);
    extern void func_00382580(f32 *, f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382468(s32);
    extern void func_0038CDF8(f32 *, f32 *, f32 *, f32);
    extern void func_L01_00475770(f32 *, u8 *, s32, u8, f32, f32);
    V_00315350 a, b, c;
    f32 light = func_003C3D30(m + 0x10, 0, 0, 0.5f);
    s32 count = func_003C2B88(m, 0);
    s32 pass, left;
    f32 size;
    V_00315350 *scratch;
    for (pass = 0; pass < 5; pass++) {
        if (count != 0) {
            scratch = (V_00315350 *)0x70000000; /* EE scratchpad results. */
            for (left = 0; left < count; left++, scratch += 2) {
                if (scratch[1].f[3] == 0.0f) {
                    a.q = scratch[0].q;
                    a.f[3] = 1.0f;
                    func_00382580(b.f, 0.0f, scratch[0].f[3]);
                    vec_add_ab(&a, &a, &b);
                    size = func_003824E0(0.7f, 1.0f) * scratch[0].f[3];
                    func_L01_00475770(a.f, D_L01_001D66B0, 125, (u8)func_00382468(2), size, light);
                } else {
                    a.q = scratch[0].q;
                    b.q = scratch[1].q;
                    a.f[3] = 1.0f;
                    b.f[3] = 1.0f;
                    func_0038CDF8(c.f, a.f, b.f, func_003824E0(0.0f, 1.0f));
                    c.f[0] += func_003824E0(-scratch[0].f[3] * 0.4f, scratch[0].f[3] * 0.4f);
                    c.f[1] += func_003824E0(-scratch[0].f[3] * 0.4f, scratch[0].f[3] * 0.4f);
                    c.f[2] += func_003824E0(-scratch[0].f[3] * 0.4f, scratch[0].f[3] * 0.4f);
                    size = func_003824E0(0.7f, 1.0f) * scratch[0].f[3];
                    func_L01_00475770(c.f, D_L01_001D66B0, 125, (u8)func_00382468(2), size, light);
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00315350 */

/* localdecomp:start func_L01_003155A8 */
#include "vu0.h"
typedef struct { vu0_v4 a,b; } Scratch_003155A8;
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
void func_L01_003155A8(u8 *m) {
    extern f32 func_003C3D30(void *, s32, s32, f32);
    extern s32 func_003C2B88(void *, s32);
    extern void func_00382580(void *, f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382468(s32);
    extern void func_0038CDF8(void *, void *, void *, f32);
    extern void func_L01_00475F28(void *, void *, s32, u8, f32, f32);
    vu0_v4 a,b,c;
    f32 f=func_003C3D30(m+0x10,0,0,0.5f);
    s32 count=func_003C2B88(m,0);
    s32 i,n;
    Scratch_003155A8 *p;
    for(i=0;i<5;i++) {
        if(count) {
            p=(Scratch_003155A8 *)0x70000000;
            for(n=0;n<count;n++,p++) {
                f32 size;
                if(p->b.w==0.0f) {
                    *(vu0_q *)&a=*(vu0_q *)&p->a;
                    a.w=1.0f;
                    func_00382580(&b,0.0f,p->a.w);
                    vec_add_ab(&a,&a,&b);
                    size=func_003824E0(0.7f,1.0f)*p->a.w;
                    func_L01_00475F28(&a,D_L01_001D66B0,125,(u8)func_00382468(2),size,f);
                } else {
                    *(vu0_q *)&a=*(vu0_q *)&p->a;
                    *(vu0_q *)&b=*(vu0_q *)&p->b;
                    a.w=1.0f;
                    b.w=1.0f;
                    func_0038CDF8(&c,&a,&b,func_003824E0(0.0f,1.0f));
                    c.x+=func_003824E0(-p->a.w*0.4f,p->a.w*0.4f);
                    c.y+=func_003824E0(-p->a.w*0.4f,p->a.w*0.4f);
                    c.z+=func_003824E0(-p->a.w*0.4f,p->a.w*0.4f);
                    size=func_003824E0(0.7f,1.0f)*p->a.w;
                    func_L01_00475F28(&c,D_L01_001D66B0,125,(u8)func_00382468(2),size,f);
                }
            }
        }
    }
}
/* localdecomp:end func_L01_003155A8 */

/* localdecomp:start func_L01_00315800 */

extern Ent_003153D8 D_L01_00271B40[];
extern u8 **func_L01_00448FB8(u8 *);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_L01_0043B9E8(u8 *, s32, s32, s32);

void func_L01_00315800(s32 i, s32 a1) {
    s32 a;
    u8 **v;
    s32 c;
    s32 g;
    s32 b;

    a = (s32)(D_L01_00271B40[i].t * 96.0f);
    D_L01_00271B40[i].obj[35] = a;
    v = func_L01_00448FB8(D_L01_00271B40[i].obj);
    if (v != 0 && *v != 0) {
        (*v)[35] = a;
    }
    c = func_0038DBD8(a1, D_L01_00271B40[i].col, D_L01_00271B40[i].t);
    b = (c >> 16) & 0xFF;
    g = (c >> 8) & 0xFF;
    func_L01_0043B9E8(D_L01_00271B40[i].obj, c & 0xFF, g, b);
}
/* localdecomp:end func_L01_00315800 */

/* localdecomp:start func_L01_003158D0 */
extern Ent_003153D8 D_L01_00271B40[];
extern s32 D_L01_001E1740;
extern void func_0038CBA0(void *, s32);

void func_L01_003158D0(void) {
    func_0038CBA0(((u8 *)&D_L01_00271B40), 2048);
    D_L01_001E1740 = 0;
}
/* localdecomp:end func_L01_003158D0 */

/* localdecomp:start func_L01_00315900 */
extern u8 *D_L01_001E173C;
extern s32 D_L01_001E1740;
extern u8 *func_003C24B0(s32, s32);
extern void func_003C2880(u8 *);
extern void func_003C6FB0(u8 *, s32 *, s32 *, s32 *);

void func_L01_00315900(u8 *a0, s32 a1, void (*a2)(u8 *)) {
    u8 *p = D_L01_001E173C;
    s32 x;
    s32 y;
    s32 z;
    s32 n;
    s32 count;

    if (p == 0 || *(s16 *)(p + 0xAA) != 0xC41 || p[0x20] == 0xFE || p[0x20] == 0xFD) {
        u8 *q = func_003C24B0(0xC41, 0x80);
        D_L01_001E173C = q;
        if (q != 0) {
            q[0x30] = 0xFF;
        } else {
            func_003C2880(a0);
        }
    }
    count = D_L01_001E1740;
    *(u16 *)(a0 + 0x34) |= 2;
    *(s32 *)(a0 + 0x98) = 0;
    *(s32 *)(a0 + 0x48) = 0;
    *(s32 *)(a0 + 0x44) = 0;
    if (count < 0x40) {
        func_003C6FB0(a0, &x, &y, &z);
        n = D_L01_001E1740;
        D_L01_00271B40[n].obj = a0;
        D_L01_00271B40[n].col =(z << 16) | (y << 8) | x;
        D_L01_00271B40[n].pad8 = a1;
        D_L01_00271B40[n].t = 1.0f;
        *(void (**)(u8 *))D_L01_00271B40[n].pad10 = a2;
        D_L01_001E1740 = n + 1;
    } else if (a2 != 0) {
        a2(a0);
    } else {
        func_003C2880(a0);
    }
}
/* localdecomp:end func_L01_00315900 */

/* localdecomp:start func_L01_00315A60 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_315A60;
typedef int s128_315A60 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x4C];
    f32 f4C;
    u8 pad50[0xF0 - 0x50];
} Tbl_315A60;
typedef struct {
    u8 pad0[1];
    u8 b1;
    u8 pad2[0x4C - 2];
    f32 f4C;
    u8 pad50[0xF0 - 0x50];
} Ent_315A60;
typedef struct {
    f32 f0;
    s32 w4, w8, wC;
    f32 f10;
    f32 f14;
    u8 pad18[0x20 - 0x18];
    u8 pad20[0x14];
    f32 f34;
    u8 pad38[4];
    f32 f3C;
} Vars_315A60;
typedef struct {
    u8 pad0[0x6F0];
    u8 a6F0[0xBD8 - 0x6F0];
    s32 wBD8;
    u8 padBDC[0x1210 - 0xBDC];
    s32 w1210;
    u8 pad1214[0x1220 - 0x1214];
    s32 w1220;
    u8 pad1224[0x1430 - 0x1224];
    s32 w1430;
    u8 pad1434[0x16B0 - 0x1434];
    s32 w16B0;
    u8 pad16B4[0x16D4 - 0x16B4];
    s32 w16D4;
    s32 w16D8;
    u8 pad16DC[0x25C0 - 0x16DC];
    u8 *p25C0;
    s32 w25C4;
    u8 pad25C8[0x25ED - 0x25C8];
    u8 b25ED;
    u8 pad25EE[0x2874 - 0x25EE];
    s16 h2874;
    u8 pad2876[0x28BC - 0x2876];
    s32 w28BC;
} Hero_315A60;
typedef struct {
    u8 pad0[0x1A0];
    s32 w1A0;
    s32 w1A4;
} Ctl_315A60;
typedef struct {
    f32 angle0[3], speed0[3], scale0[3];
    f32 angle1[3], speed1[3], scale1[3];
    f32 padding[2];
    s128_315A60 output0, output1;
    u8 tail[16];
} Osc_315A60;
extern u8 D_001425D0[];
extern u8 D_00142A60[];
extern Ent_315A60 D_L01_002C5600_00315A60[];
extern Hero_315A60 D_001A4BE0_00315A60;
extern Ctl_315A60 *D_001D52FC;
typedef struct { s32 mode; u8 pad[0x18]; f32 time; } BeamCtl_315A60;
extern BeamCtl_315A60 D_L01_001E1750 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1750, 32");
extern vu0_v4 D_L01_001E29C0;
extern V_315A60 D_L01_001E29E0;
extern u8 *D_L01_001EEA80[];
extern Osc_315A60 D_L01_00272340[4];
extern s32 D_L01_001DC798;
__asm__(".extern D_L01_001DC798, 4");
extern f32 D_L01_001DC79C;
__asm__(".extern D_L01_001DC79C, 4");
extern f32 D_L01_001DC7A0;
__asm__(".extern D_L01_001DC7A0, 4");
extern f32 D_L01_001DC7A4;
__asm__(".extern D_L01_001DC7A4, 4");
extern f32 D_L01_001DC7A8;
__asm__(".extern D_L01_001DC7A8, 4");
extern f32 D_L01_001DC7AC;
__asm__(".extern D_L01_001DC7AC, 4");
extern s32 D_L01_001DC7B0;
__asm__(".extern D_L01_001DC7B0, 4");
extern void *D_L01_001DC7B4;
__asm__(".extern D_L01_001DC7B4, 4");
extern s32 D_L01_001DC7B8;
__asm__(".extern D_L01_001DC7B8, 4");
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_0043A430(void *, s32, void *);
extern s32 func_L01_004572B0(void *, s32, void *);
extern s32 func_L01_00457480(s32, s32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_0030D688(void);
extern void func_L01_005003D0(s32, s32);
extern s32 func_0038CAD0(void *);
extern s32 func_L01_004CB1F0(f32, f32);
extern void func_L01_003F6F20(s32, void *, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_L01_00457588(u8 *, void *, void *, f32);
extern u8 *func_L01_00450D20(void *, s32, f32, f32, f32, f32, f32);
extern s32 func_L01_005119E0(s32);
extern f32 func_0038CF00(void *, void *);
extern f32 *func_00382348(u8 *);
extern void func_003C5180(void *, void *, s32);
extern void func_0038CE20(f32 *, f32 *, f32);
extern void func_0038CF68(f32 *, f32 *, f32);
extern s32 func_L01_0040E050(void *);
extern s32 func_L01_0030D678(void);
extern s32 func_L01_005118D0(s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern void func_L01_00451290(void *, void *, s32);
extern void *func_L01_0030D408(void *, s32, void *, void *);
extern void func_L01_00404A10(void (*)(u8 *), u8 *);
extern void func_L01_003163D0(u8 *);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);


/* rac3's charged beam weapon update: rac2's PAL charged_l00_beam_weapon_update_pal
 * (rac2 src/pal/levels/shared/L00_003A44FC-eye.c) with rac3's hero target pick, the target
 * marker and the moby scan for the beam's aim. */
void func_L01_00315A60(u8 *obj) {
    V_315A60 velocity, origin, aim, tmp, pos;
    u8 query[16];
    Ent_315A60 *weapon;
    f32 speed;
    Vars_315A60 *state;
    u8 *target;

    weapon = &D_L01_002C5600_00315A60[D_001425D0[0]];
    speed = weapon->f4C * 0.020000001f;
    state = *(Vars_315A60 **)(obj + 0x68);
    if (weapon->b1 >= 2) {
        D_00142A60[0x10] |= 0x20;
    }
    switch (obj[0x20]) {
    case 0: {
        s32 i, handle;
        if (obj[0x43] != 0 || (obj[0x60] & 2) != 0) {
            func_003C3A10(obj, 1, 0, 0);
        }
        func_L01_0043A430(obj, 0, (u8 *)state + 0x20);
        state->wC = -1;
        state->f0 = 0.36666667f;
        state->f10 = 0;
        state->f14 = 0;
        obj[0x20] = 1;
        D_L01_001E1750.time = -1.0f;
        D_L01_001DC7B0 = 0;
        D_L01_001DC798 = 0;
        handle = func_L01_004572B0(obj, 0, query);
        state->w4 = handle;
        state->w8 = func_L01_00457480(*(s16 *)(obj + 0xAA), handle);
        for (i = 0; i < 4; i++) {
            Osc_315A60 *entry = &D_L01_00272340[i];
            entry->angle0[0] = 0.0f; entry->angle0[1] = 0.0f; entry->angle0[2] = 0.0f;
            entry->speed0[0] = func_L01_00443A18(0.05f, 0.3f);
            entry->speed0[1] = func_L01_00443A18(0.05f, 0.3f);
            entry->speed0[2] = func_L01_00443A18(0.05f, 0.3f);
            entry->scale0[0] = func_003824E0(0.25f, 0.75f);
            entry->scale0[1] = func_003824E0(0.25f, 0.75f);
            entry->scale0[2] = func_003824E0(0.25f, 0.75f);
            entry->angle1[0] = 0.0f; entry->angle1[1] = 0.0f; entry->angle1[2] = 0.0f;
            entry->speed1[0] = func_L01_00443A18(0.05f, 0.3f);
            entry->speed1[1] = func_L01_00443A18(0.05f, 0.3f);
            entry->speed1[2] = func_L01_00443A18(0.05f, 0.3f);
            entry->scale1[0] = func_003824E0(0.25f, 0.75f);
            entry->scale1[1] = func_003824E0(0.25f, 0.75f);
            entry->scale1[2] = func_003824E0(0.25f, 0.75f);
            qzero(&D_L01_00272340[i].output0);
            qzero(&D_L01_00272340[i].output1);
        }
        func_L01_0030D688();
        return;
    }
    case 1: {
        s32 ready;
        D_L01_001E1750.time = -1.0f;
        if (D_001A4BE0_00315A60.w1430 != 0) {
            D_001A4BE0_00315A60.wBD8 = D_001A4BE0_00315A60.w1430;
        }
        if (D_L01_001DC798 == 0) {
            D_L01_001DC798 = 1;
        }
        if (D_001A4BE0_00315A60.w25C4 == 1) {
            func_L01_005003D0(0x1D, 1);
        }
        ready = 1;
        if (D_001A4BE0_00315A60.w25C4 == 0x1D || D_001A4BE0_00315A60.w16B0 != 0) {
            if (func_0038CAD0(&D_001A4BE0_00315A60.w28BC) == 0) {
                ready = 0;
            }
            func_L01_003F6F20(0, obj, func_L01_004CB1F0(1.0f, 150.0f), 0, 0x21, -1, 4,
                              0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            D_001A4BE0_00315A60.w16D4 = 0;
            D_001A4BE0_00315A60.w16D8 = 0;
            D_001A4BE0_00315A60.w28BC = 0x21;
        }
        func_003C2F58(obj, 0, &origin);
        if (D_001A4BE0_00315A60.wBD8 != 0) {
            func_L01_00457588((u8 *)D_001A4BE0_00315A60.wBD8, &origin, &velocity, speed);
            target = (u8 *)D_001A4BE0_00315A60.wBD8;
        } else {
            target = func_L01_00450D20(D_001A4BE0_00315A60.a6F0, 0, 0.17453292f, 0.17453292f, 20.0f, 0.7853982f, 0.7853982f);
        }
        if (state->f0 == 0.0f && target != 0 && func_L01_005119E0(-1) != 0) {
            f32 *sub;
            u8 *at = target + 0x10;
            f32 d;
            aim = *(V_315A60 *)at;
            sub = func_00382348(target);
            if (sub != 0) {
                func_003C5180(at, &tmp, 1);
                func_0038CE20(&tmp.x, &tmp.x, sub[4]);
                vec_add_ab(&aim, &tmp, at);
            }
            d = func_0038CF00(&D_L01_001E29C0, &aim);
            func_L01_003F6F20(0, obj, (s32)0xFF0FFF0F, &aim, 0x26, -1, 4,
                              fabs_asm(0.9f - d / 150.0f * 0.65f), 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
        if (func_L01_0040E050(state) != 0 && D_001A4BE0_00315A60.b25ED == 0 && (D_001D52FC->w1A0 & D_001A4BE0_00315A60.w1210) != 0
            && ready != 0 && func_L01_0030D678() == 0 && D_001A4BE0_00315A60.w1220 > 18) {
            if (func_L01_005118D0(-1, 1) != 0) {
                D_L01_001E1750.mode = 1;
                func_003A52A0(2, 0, obj);
                switch (D_L01_001DC7B0) {
                case 0:
                    D_L01_001DC7B0 = 1;
                    state->f10 = D_L01_001DC7A4;
                    state->f0 = 0.5f;
                    break;
                case 2:
                    D_L01_001DC7B0 = 1;
                    state->f0 = 0.5f;
                    break;
                }
            } else if ((D_001D52FC->w1A4 & D_001A4BE0_00315A60.w1210) != 0 || D_L01_001E1750.mode == 1) {
                func_003A52A0(7, 0, obj);
                D_L01_001E1750.mode = 0;
            }
        }
        switch (D_L01_001DC7B0) {
        case 0: {
            f32 charge = state->f10;
            f32 minimum = D_L01_001DC7A4;
            if (charge < minimum) {
                f32 next = charge + D_L01_001DC7A8;
                state->f10 = next;
                if (next > minimum) {
                    state->f10 = minimum;
                }
            }
            break;
        }
        case 1: {
            f32 charge = state->f10 + D_L01_001DC79C;
            f32 limit = D_L01_001DC7AC;
            state->f10 = charge;
            if (charge > limit) {
                s32 i, n;
                func_003C2F58(obj, 0, &aim);
                if (D_001A4BE0_00315A60.h2874 == 1) {
                    func_0038CF68(&velocity.x, (f32 *)(obj + 0xD0), -speed);
                } else if (D_001A4BE0_00315A60.w16B0 == 1) {
                    func_0038CF68(&velocity.x, &D_L01_001E29E0.x, speed);
                } else {
                    func_0038CF68(&velocity.x, (f32 *)D_001A4BE0_00315A60.a6F0, speed);
                }
                n = func_003D4D00(&aim, 0, obj, 0, 1.0f);
                for (i = 0; i < n; i++) {
                    u8 *m = D_L01_001EEA80[i];
                    f32 *sub = func_00382348(m);
                    if (m == D_001A4BE0_00315A60.p25C0) {
                        continue;
                    }
                    if ((*(u16 *)(m + 0x34) & 0x1000) == 0) {
                        continue;
                    }
                    if (*(s16 *)(m + 0xAA) == 0xC87 || *(s16 *)(m + 0xAA) == 0xECC) {
                        continue;
                    }
                    pos = *(V_315A60 *)(m + 0x10);
                    if (sub != 0) {
                        func_L01_00451290(m, &tmp, 1);
                        func_0038CE20(&tmp.x, &tmp.x, sub[4]);
                        vec_add_ab(&pos, &tmp, &pos);
                    }
                    vec_sub_ab(&velocity, &pos, &aim);
                    func_0038CF68(&velocity.x, &velocity.x, speed);
                    break;
                }
                if (target != 0) {
                    f32 *sub;
                    u8 *at = target + 0x10;
                    tmp = *(V_315A60 *)at;
                    sub = func_00382348(target);
                    if (sub != 0) {
                        func_003C5180(at, &pos, 1);
                        func_0038CE20(&pos.x, &pos.x, sub[4]);
                        vec_add_ba(&tmp, &pos, at);
                    }
                    vec_sub_ab(&velocity, &tmp, &aim);
                    func_0038CF68(&velocity.x, &velocity.x, speed);
                }
                D_L01_001DC7B4 = func_L01_0030D408(obj, state->w4, &aim, &velocity);
                if (D_L01_001DC7B4 != 0) {
                    *(u8 **)((u8 *)D_L01_001DC7B4 + 0xB8) = obj;
                }
                D_L01_001DC7B8 = 0x2A;
                D_L01_001DC7B0 = 2;
            }
            break;
        }
        case 2: {
            f32 charge = state->f10 - D_L01_001DC7A0;
            f32 minimum = D_L01_001DC7A4;
            state->f10 = charge;
            if (charge <= minimum) {
                state->f10 = minimum;
                D_L01_001DC7B0 = 0;
            }
        }
        }
        if (obj[0x31] != 0) {
            func_L01_00404A10(func_L01_003163D0, obj);
        }
        state->f14 = func_0038DB00(state->f14, state->f10 * 0.37699115f);
        state->f34 = func_0038D0B0(state->f14 * 0.5f);
        state->f3C = func_0038D098(state->f14 * 0.5f);
    }
    }
}
/* localdecomp:end func_L01_00315A60 */

/* localdecomp:start func_L01_003163D0 */
extern vu0_v4 D_L01_002AC1F0[];
extern vu0_v4 D_L01_001E1760 __attribute__((section(".sdata")));
extern f32 D_L01_001DC7BC;
__asm__(".extern D_L01_001DC7BC, 4");
extern f32 D_L01_001DC7C0;
__asm__(".extern D_L01_001DC7C0, 4");
extern f32 D_L01_001DC7A4;
__asm__(".extern D_L01_001DC7A4, 4");
typedef struct {
    u8 pad0[0x10];
    f32 f10;
} Vars_003163D0;
extern void func_003A9440(s32, unsigned long);
extern void func_L01_00448340(void *, void *, s32 *, f32, f32, f32);
extern s32 func_0013D3E0(void);
extern f32 func_0038DAB8(f32, f32);
extern void func_003CA4A0(u8 *, s32, s32 *, void *);
void func_L01_00316F50(s32 a0, f32 *e, s32 n);
void func_L01_00317070(s32 owner, vu0_v4 *start, vu0_v4 *end, u8 *controls);
void func_L01_00317238(u8 *object, vu0_v4 *center, f32 *out, f32 scale);
void func_L01_003173B0(s32 unused, s32 target, u32 color, s32 n, f32 scale);
void func_L01_00317948(u8 *obj, s32 a1, f32 *out, void *offs);
void func_L01_003179F0(vu0_v4 *position, s32 count, f32 scale);

void func_L01_003163D0(u8 *obj) {
    extern void func_0038D028(void *, void *, void *);
    extern void func_0038CE90(void *, void *, void *);
    Vars_003163D0 *vars;
    vu0_v4 q[5];
    vu0_v4 o[5];
    vu0_v4 mat[4];
    vu0_v4 vE0, vF0, v100, v110;
    s32 a120;
    s32 a124;
    s32 i;

    func_003A9440(0x47, 0x53001);
    vars = *(Vars_003163D0 **)(obj + 0x68);
    func_L01_00316F50((s32)obj, (f32 *)D_L01_00272340, 4);
    a120 = 0;
    func_003CA4A0(obj, 1, &a120, &mat[0]);
    mat[3].w = 1.0f;
    mat[3].x = 0.0f;
    mat[3].y = 0.0f;
    mat[3].z = 0.0f;
    D_L01_002AC1F0[1].x = -func_0038D098(D_L01_001DC7C0) * 0.01510000042617321f;
    D_L01_002AC1F0[1].z = func_0038D098(D_L01_001DC7BC) * 0.01489999983459711f;
    D_L01_002AC1F0[1].y = -(func_0038D0B0(D_L01_001DC7BC) * 0.014999999664723873f + 0.4000000059604645f);
    D_L01_001DC7BC = func_0038DAB8(D_L01_001DC7BC, 0.5026548504829407f);
    D_L01_001DC7C0 = func_0038DAB8(D_L01_001DC7C0, 0.4956735074520111f);
    for (i = 0; i < 5; i++) {
        func_0038D028(&o[i], &D_L01_002AC1F0[i], &mat[0]);
    }
    func_L01_00317948(obj, 0, (f32 *)&q[0], &o[0]);
    func_L01_003173B0((s32)obj, (s32)&q[0], 0x7F7F2020, 0x40, 0.10999999940395355f);
    func_L01_003173B0((s32)obj, (s32)&q[0], 0x7FFF4040, 0x78, 0.05000000074505806f);
    func_L01_00317948(obj, 0, (f32 *)&q[1], &o[1]);
    if (D_L01_001E1760.w == -1.0f) {
        D_L01_001E1760 = q[1];
        D_L01_001E1760.w = 0.0f;
    } else {
        a124 = 0;
        func_L01_00448340(&D_L01_001E1760, &q[1], &a124, 0.30000001192092896f, 0.24000000953674316f, 0.6000000238418579f);
    }
    func_L01_003173B0((s32)obj, (s32)&D_L01_001E1760, 0x7F00397F, 0x40, vars->f10 * 2.0f * 0.08249999582767487f);
    func_L01_003173B0((s32)obj, (s32)&D_L01_001E1760, 0x7F0072FF, 0x78, vars->f10 * 2.0f * 0.03750000149011612f);
    func_L01_00317948(obj, 1, (f32 *)&q[2], &o[2]);
    func_L01_003173B0((s32)obj, (s32)&q[2], 0x7F7F2020, 0x40, 0.054999999701976776f);
    func_L01_003173B0((s32)obj, (s32)&q[2], 0x7FFF4040, 0x78, 0.02500000037252903f);
    func_L01_00317948(obj, 2, (f32 *)&q[3], &o[3]);
    func_L01_003173B0((s32)obj, (s32)&q[3], 0x7F7F2020, 0x40, 0.054999999701976776f);
    func_L01_003173B0((s32)obj, (s32)&q[3], 0x7FFF4040, 0x78, 0.02500000037252903f);
    func_L01_00317948(obj, 3, (f32 *)&q[4], &o[4]);
    func_L01_003173B0((s32)obj, (s32)&q[4], 0x7F7F2020, 0x40, 0.054999999701976776f);
    func_L01_003173B0((s32)obj, (s32)&q[4], 0x7FFF4040, 0x78, 0.02500000037252903f);
    func_L01_00317070((s32)obj, &q[0], &D_L01_001E1760, (u8 *)&D_L01_00272340[0]);
    func_L01_00317238(obj, &D_L01_001E1760, (f32 *)&vE0, vars->f10 * 0.3499999940395355f);

    vec_sub_ba(&vF0, &D_L01_001E1760, &q[2]);
    func_0038CF68((f32 *)&vF0, (f32 *)&vF0, 1.0f);
    func_0038CE90(&vF0, &vF0, &vE0);
    func_0038CF68((f32 *)&vF0, (f32 *)&vF0, 1.0f);
    func_0038CE90(&vF0, &vF0, &vE0);
    func_0038CF68((f32 *)&vF0, (f32 *)&vF0, vars->f10 * 0.44999998807907104f);
    vec_add_ab(&v100, &vF0, &D_L01_001E1760);
    func_L01_00317070((s32)obj, &q[2], &v100, (u8 *)&D_L01_00272340[1]);
    func_L01_003173B0((s32)obj, (s32)&v100, 0x7F7F2020, 0x40, 0.054999999701976776f);
    func_L01_003173B0((s32)obj, (s32)&v100, 0x7FFF4040, 0x78, 0.02500000037252903f);
    if (func_0013D3E0() % 11 == 0 && vars->f10 > D_L01_001DC7A4) {
        func_L01_003179F0(&v100, 1, 0.0f);
    }

    vec_sub_ba(&vF0, &D_L01_001E1760, &q[3]);
    func_0038CF68((f32 *)&vF0, (f32 *)&vF0, 1.0f);
    func_0038CE90(&vF0, &vF0, &vE0);
    func_0038CF68((f32 *)&vF0, (f32 *)&vF0, 1.0f);
    func_0038CE90(&vF0, &vF0, &vE0);
    func_0038CF68((f32 *)&vF0, (f32 *)&vF0, vars->f10 * 0.44999998807907104f);
    vec_add_ab(&v100, &vF0, &D_L01_001E1760);
    func_L01_00317070((s32)obj, &q[3], &v100, (u8 *)&D_L01_00272340[2]);
    func_L01_003173B0((s32)obj, (s32)&v100, 0x7F7F2020, 0x40, 0.054999999701976776f);
    func_L01_003173B0((s32)obj, (s32)&v100, 0x7FFF4040, 0x78, 0.02500000037252903f);
    if (func_0013D3E0() % 11 == 0 && vars->f10 > D_L01_001DC7A4) {
        func_L01_003179F0(&v100, 1, 0.0f);
    }

    vec_sub_ba(&vF0, &D_L01_001E1760, &q[4]);
    func_0038CF68((f32 *)&vF0, (f32 *)&vF0, 1.0f);
    func_0038CE90(&vF0, &vF0, &vE0);
    func_0038CF68((f32 *)&vF0, (f32 *)&vF0, 1.0f);
    func_0038CE90(&vF0, &vF0, &vE0);
    func_0038CF68((f32 *)&vF0, (f32 *)&vF0, vars->f10 * 0.44999998807907104f);
    vec_add_ab(&v100, &vF0, &D_L01_001E1760);
    func_L01_00317070((s32)obj, &q[4], &v100, (u8 *)&D_L01_00272340[3]);
    func_L01_003173B0((s32)obj, (s32)&v100, 0x7F7F2020, 0x40, 0.054999999701976776f);
    func_L01_003173B0((s32)obj, (s32)&v100, 0x7FFF4040, 0x78, 0.02500000037252903f);
    if (func_0013D3E0() % 11 == 0 && vars->f10 > D_L01_001DC7A4) {
        func_L01_003179F0(&v100, 1, 0.0f);
    }

    func_003C2F58(obj, 1, &v110);
    func_L01_00317070((s32)obj, &v110, &q[2], (u8 *)&D_L01_00272340[3]);
    func_L01_003173B0((s32)obj, (s32)&v110, 0x7F7F2020, 0x40, 0.054999999701976776f);
    func_L01_003173B0((s32)obj, (s32)&v110, 0x7FFF4040, 0x78, 0.02500000037252903f);
    func_003C2F58(obj, 2, &v110);
    func_L01_00317070((s32)obj, &v110, &q[3], (u8 *)&D_L01_00272340[2]);
    func_L01_003173B0((s32)obj, (s32)&v110, 0x7F7F2020, 0x40, 0.054999999701976776f);
    func_L01_003173B0((s32)obj, (s32)&v110, 0x7FFF4040, 0x78, 0.02500000037252903f);
    func_003C2F58(obj, 3, &v110);
    func_L01_00317070((s32)obj, &v110, &q[4], (u8 *)&D_L01_00272340[1]);
    func_L01_003173B0((s32)obj, (s32)&v110, 0x7F7F2020, 0x40, 0.054999999701976776f);
    func_L01_003173B0((s32)obj, (s32)&v110, 0x7FFF4040, 0x78, 0.02500000037252903f);
    if (func_0013D3E0() % 11 == 0) {
        func_L01_003179F0(&q[1 + func_0013D3E0() % 4], 1, 0.0010000000474974513f);
    }
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L01_003163D0 */

/* localdecomp:start func_L01_00316DA0 */
#include "vu0.h"
extern void func_0038CE20(f32 *, f32 *, f32);

void func_L01_00316DA0(vu0_v4 *a0, vu0_v4 *a1, vu0_v4 *a2, f32 t) {
    vu0_v4 d;

    if (t == 0.0f) {
        *(vu0_q *)a0 = *(vu0_q *)a1;
    } else if (t == 1.0f) {
        *(vu0_q *)a0 = *(vu0_q *)a2;
    } else {
        vec_sub_ba(&d, a2, a1);
        func_0038CE20((f32 *)&d, (f32 *)&d, t);
        vec_add_ab(a0, a1, &d);
    }
}
/* localdecomp:end func_L01_00316DA0 */

/* localdecomp:start func_L01_00316E38 */
#include "vu0.h"
void func_L01_00316E38(vu0_v4 *out, vu0_v4 *p, vu0_v4 *q, vu0_v4 *r, vu0_v4 *s, f32 t) {
    f32 t2,t3,a,b,c;
    if(t==0.0f) { *(vu0_q *)out=*(vu0_q *)p; return; }
    if(t==1.0f) { *(vu0_q *)out=*(vu0_q *)q; return; }
    t2=t*t;
    t3=t2*t;
    a=(s->x-q->x)-(r->x-p->x);
    b=(r->x-p->x)-a;
    c=q->x-r->x;
    out->x=a*t3+b*t2+c*t+p->x;
    a=(s->y-q->y)-(r->y-p->y);
    b=(r->y-p->y)-a;
    c=q->y-r->y;
    out->y=a*t3+b*t2+c*t+p->y;
    a=(s->z-q->z)-(r->z-p->z);
    b=(r->z-p->z)-a;
    c=q->z-r->z;
    out->z=a*t3+b*t2+c*t+p->z;
    out->w=0.0f;
}
/* localdecomp:end func_L01_00316E38 */

/* localdecomp:start func_L01_00316F50 */
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

void func_L01_00316F50(s32 a0, f32 *e, s32 n)
{
    s32 i;
    f32 *p;

    for (i = 0; i < n; i++) {
        p = &e[i * 32];
        p[0] = func_0038DAB8(p[0], p[3]);
        p[1] = func_0038DAB8(p[1], p[4]);
        p[2] = func_0038DAB8(p[2], p[5]);
        p[9] = func_0038DAB8(p[9], p[12]);
        p[10] = func_0038DAB8(p[10], p[13]);
        p[11] = func_0038DAB8(p[11], p[14]);
        p[20] = func_0038D098(p[0]) * p[6];
        p[21] = func_0038D0B0(p[1]) * p[7];
        p[22] = -func_0038D0B0(p[2]) * p[8];
        p[24] = func_0038D098(p[9]) * p[15];
        p[25] = func_0038D0B0(p[10]) * p[16];
        p[26] = -func_0038D0B0(p[11]) * p[17];
    }
}
/* localdecomp:end func_L01_00316F50 */

/* localdecomp:start func_L01_00317070 */
#include "vu0.h"
/* An arc of 10 points along the Bezier curve from start to end (controls+0x50 and controls+0x60,
   each relative to its end), each jittered by up to 0.04 u, drawn as an 11-point strip at alpha 0x80. */
void func_L01_00317070(s32 owner, vu0_v4 *start, vu0_v4 *end, u8 *controls) {
    extern void func_L01_00316DA0_00317070(void *, void *, void *, f32);
    extern void func_L01_00316E38_00317070(f32 *, f32 *, f32 *, f32 *, f32 *, f32);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern void func_L01_00317440_00317070(s32, s32, void *, s32);
    vu0_v4 points[11];
    vu0_v4 control0, control1, jitter;
    s32 i;
    f32 t;
    for (i = 0; i < 10; i++) {
        t = (f32)i / 9.0f;
        func_L01_00316DA0_00317070(&points[i], start, end, t);
        *(vu0_q *)&control0 = *(vu0_q *)(controls + 0x50);
        *(vu0_q *)&control1 = *(vu0_q *)(controls + 0x60);
        vec_add_ba(&control0, &control0, start);
        vec_add_ba(&control1, &control1, end);
        func_L01_00316E38_00317070((f32 *)&points[i], (f32 *)start, (f32 *)end, (f32 *)&control0, (f32 *)&control1, t);
        jitter.w = 0.0f;
        jitter.x = func_003824E0(-1.0f, 1.0f);
        jitter.y = func_003824E0(-1.0f, 1.0f);
        jitter.z = func_003824E0(-1.0f, 1.0f);
        func_0038CF68((f32 *)&jitter, (f32 *)&jitter, 0.04f);
        vec_add_ab(&points[i], &points[i], &jitter);
    }
    func_L01_00317440_00317070(owner, 0x80, points, 11);
}
/* localdecomp:end func_L01_00317070 */

LINKER_REMNANT("asm/levels", func_L01_00317230);

/* localdecomp:start func_L01_00317238 */
#include "vu0.h"
void func_L01_00317238(u8 *object, vu0_v4 *center, f32 *out, f32 scale) {
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern void func_0038D000(void *, void *, void *);
    extern void func_0038CE90(f32 *, f32 *, f32 *);
    extern void func_0038CF68(f32 *, f32 *, f32);
    /* Retail reserves 0xD0 bytes for this scratch buffer, using its first two vectors. */
    vu0_v4 points[13];
    vu0_v4 a, b;
    vu0_v4 *p = points;
    s32 i;
    f32 angle = 0.0f;
    for (i = 1; i >= 0; i--) {
        angle = func_0038DAB8(angle, 0.5711987018585205f);
        p->w = 0.0f;
        p->y = func_0038D098(angle) * scale;
        p->x = 0.0f;
        p->z = -func_0038D0B0(angle) * scale;
        func_0038D000(p, p, object + 0xC0);
        vec_add_ab(p, p, center);
        p++;
    }
    vec_sub_ba(&a, &points[0], center);
    vec_sub_ba(&b, &points[1], center);
    func_0038CE90(out, (f32 *)&a, (f32 *)&b);
    func_0038CF68(out, out, 1.0f);
}
/* localdecomp:end func_L01_00317238 */

/* localdecomp:start func_L01_00317370 */
void func_L01_00317370(vu0_v4 *p, s32 i) {
    vu0_v4 d;

    vec_sub_ab(&d, &p[i - 2], &p[i - 3]);
    vec_add_ab(&p[i - 1], &p[i - 2], &d);
}
/* localdecomp:end func_L01_00317370 */

/* localdecomp:start func_L01_003173B0 */
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern void func_003D9508(s32, s32, s32, s32, f32, f32, f32);

void func_L01_003173B0(s32 unused, s32 target, u32 color, s32 n, f32 scale) {
    f32 size;
    color |= func_00382498(n >> 1, n) << 24;
    size = func_003824E0(scale * 0.75f, scale);
    size = size + size;
    func_003D9508(target, 44, color, 1, size, 0.08f, func_00382538());
}
/* localdecomp:end func_L01_003173B0 */

/* localdecomp:start func_L01_00317440 */
extern vu0_v4 D_L01_001E29C0;
void func_L01_00317440(s32 unused, s32 colour, f32 (*pts)[4], s32 count) {
    extern long func_00389598(s32);
    extern void func_L01_00317370_00317440(f32 (*)[4], s32);
    extern void func_L01_003178B8_00317440(f32 *);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern void func_0038CE90(f32 *, f32 *, f32 *);
    extern void func_0038D028(f32 *, f32 *, f32 *);
    extern void func_003D2DA0();
    f32 a[36] __attribute__((aligned(16)));
    f32 b[36] __attribute__((aligned(16)));
    f32 axis[4] __attribute__((aligned(16)));
    f32 eye[4] __attribute__((aligned(16)));
    f32 side[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 inner[4] __attribute__((aligned(16)));
    f32 outer[4] __attribute__((aligned(16)));
    s32 i;
    s32 edgeColour = 0x7FFF0000;
    unsigned long texture;
    f32 u, v;
    f32 k;
    texture = func_00389598(43);
    *(unsigned long *)(a + 28) = 0;
    *(unsigned long *)(a + 32) = 0x0000FF9000000260UL;
    *(unsigned long *)(a + 34) = ((unsigned long)(u32)colour << 32) | 104;
    *(s32 *)(a + 17) = 0x7F7F7F7F;
    *(s32 *)(a + 16) = 0x7F7F7F7F;
    *(unsigned long *)(a + 30) = texture;
    texture = func_00389598(14);
    *(unsigned long *)(b + 28) = 0;
    *(unsigned long *)(b + 32) = 0x0000FF9000000260UL;
    *(unsigned long *)(b + 34) = ((unsigned long)(u32)(colour / 3) << 32) | 104;
    *(unsigned long *)(b + 30) = texture;
    *(vu0_q *)inner = 0;
    *(vu0_q *)outer = 0;
    inner[2] = 0.0125f;
    outer[2] = 0.053125f;
    *(s32 *)(a + 17) = edgeColour;
    *(s32 *)(b + 16) = edgeColour;
    inner[3] = 1.0f; outer[3] = 1.0f;
    func_L01_00317370_00317440(pts, count);
    func_L01_003178B8_00317440(a);
    func_L01_003178B8_00317440(b);
    a[20]=0.0f; a[21]=0.0f; a[22]=0.0f; a[23]=1.0f;
    a[24]=1.0f; a[25]=0.0f; a[26]=1.0f; a[27]=1.0f;
    b[20]=0.0f; b[21]=0.0f; b[22]=0.0f; b[23]=1.0f;
    b[24]=0.33f; b[25]=0.0f; b[26]=0.33f; b[27]=1.0f;
    vec_sub_ba(axis, pts[1], pts[0]);
    func_0038CF68(axis, axis, 1.0f);
    vec_sub_ab(eye, (f32 *)&D_L01_001E29C0, pts[0]);
    func_0038CE90(side, eye, axis);
    func_0038CF68(side, side, 1.0f);
    func_0038CE90(eye, axis, side);
    *(vu0_q *)pos = *(vu0_q *)pts[0];
    *(vu0_q *)a = *(vu0_q *)inner;
    func_0038CE20(a + 4, a, -1.0f);
    func_0038D028(a, a, axis);
    func_0038D028(a + 4, a + 4, axis);
    *(vu0_q *)b = *(vu0_q *)outer;
    func_0038CE20(b + 4, b, -1.0f);
    func_0038D028(b, b, axis);
    func_0038D028(b + 4, b + 4, axis);
    for (i = 1; i < count - 1; i++) {
        *(vu0_q *)(a + 8) = *(vu0_q *)inner;
        func_0038CE20(a + 12, a + 8, -1.0f);
        *(vu0_q *)(b + 8) = *(vu0_q *)outer;
        func_0038CE20(b + 12, b + 8, -1.0f);
        vec_sub_ab(axis, pts[i + 1], pts[i]);
        func_0038CF68(axis, axis, 1.0f);
        vec_sub_ab(eye, (f32 *)&D_L01_001E29C0, pts[i]);
        func_0038CE90(side, eye, axis);
        func_0038CF68(side, side, 1.0f);
        func_0038CE90(eye, axis, side);
        *(vu0_q *)pos = *(vu0_q *)pts[i];
        func_0038D028(a + 8, a + 8, axis);
        func_0038D028(a + 12, a + 12, axis);
        func_0038D028(b + 8, b + 8, axis);
        k = 0.33f;
        func_0038D028(b + 12, b + 12, axis);
        *(s32 *)(a + 19) = 0x7F7F7F7F;
        *(s32 *)(a + 18) = 0x7F7F7F7F;
        *(s32 *)(b + 19) = edgeColour;
        *(s32 *)(b + 18) = edgeColour;
        func_003D2DA0(a, 0, 0);
        func_003D2DA0(b, 0, 0);
        u = i * k;
        v = u + k;
        if (u >= 1.0f) { u -= 1.0f; v -= 1.0f; }
        b[20] = u; b[24] = v; b[22] = u; b[26] = v;
        *(vu0_q *)a = *(vu0_q *)(a + 8);
        *(vu0_q *)(a + 4) = *(vu0_q *)(a + 12);
        *(vu0_q *)b = *(vu0_q *)(b + 8);
        *(vu0_q *)(b + 4) = *(vu0_q *)(b + 12);
    }
}
/* localdecomp:end func_L01_00317440 */

/* localdecomp:start func_L01_003178B8 */

void func_L01_003178B8(Obj317488 *o) {
    o->d80 = 0xFF9000000260;
    o->d70 = 0;
    o->w[0][0] = 0;
    o->w[1][0] = 0;
    o->w[2][0] = 1.0f;
    o->w[3][0] = 1.0f;
    o->w[0][1] = 0;
    o->w[1][1] = 1.0f;
    o->w[2][1] = 0;
    o->w[3][1] = 1.0f;
    o->v[0][2] = -2.0f;
    o->v[1][2] = 2.0f;
    o->v[2][2] = -2.0f;
    o->v[3][2] = 2.0f;
    o->v[0][1] = -2.0f;
    o->v[1][1] = -2.0f;
    o->v[2][1] = 2.0f;
    o->v[3][1] = 2.0f;
    o->v[0][0] = 0;
    o->v[1][0] = 0;
    o->v[2][0] = 0;
    o->v[3][0] = 0;
    o->v[0][3] = 1.0f;
    o->v[1][3] = 1.0f;
    o->v[2][3] = 1.0f;
    o->v[3][3] = 1.0f;
}
/* localdecomp:end func_L01_003178B8 */

/* localdecomp:start func_L01_00317948 */
typedef struct {
    u8 pad0[0x30];
    vu0_v4 v30;
} R_00317948;

extern void func_003CA4A0(u8 *, s32, s32 *, void *);
extern void func_0038CE20(f32 *, f32 *, f32);
extern void func_0038D000(void *, void *, void *);

void func_L01_00317948(u8 *obj, s32 a1, f32 *out, void *offs) {
    R_00317948 r;
    s32 a = a1;
    f32 s = *(f32 *)(obj + 0x2C) * 0.0009765625f;

    func_003CA4A0(obj, 1, &a, &r);
    func_0038CE20(out, &r.v30.x, s);
    vec_add_ba(out, out, offs);
    func_0038D000(out, out, obj + 0xC0);
    vec_add_ba(out, out, obj + 0x10);
}
/* localdecomp:end func_L01_00317948 */

/* localdecomp:start func_L01_003179F0 */
#include "vu0.h"
extern vu0_v4 D_L01_001E29C0;
extern vu0_v4 D_001A4C90;
extern s32 D_L01_001D673C;
extern f32 D_L01_001DC7C4,D_L01_001DC7C8,D_L01_001DC7CC,D_L01_001DC7D0,D_L01_001DC7D4,D_L01_001DC7D8;
__asm__(".extern D_L01_001DC7C4, 4");
__asm__(".extern D_L01_001DC7C8, 4");
__asm__(".extern D_L01_001DC7CC, 4");
__asm__(".extern D_L01_001DC7D0, 4");
__asm__(".extern D_L01_001DC7D4, 4");
__asm__(".extern D_L01_001DC7D8, 4");
void func_L01_003179F0(vu0_v4 *position, s32 count, f32 scale) {
    extern void func_0038CF68(f32 *,f32 *,f32);
    extern f32 func_0038CE68(void *,void *);
    extern void func_0038CE20(f32 *,f32 *,f32);
    extern f32 func_003824E0(f32,f32);
    extern s32 func_00382468(s32);
    extern void func_0038D890(void *,void *,void *,f32);
    extern u8 *func_L01_0046B458(void *,s32,f32,f32,u32,s32,s32,void *,f32,s32);
    vu0_v4 velocity, direction, axis, temp;
    f32 size, angle, brightness;
    s32 sign;
    s32 i;
    u8 *particle;
    vec_sub_ab(&direction,&D_L01_001E29C0,position);
    if (!D_L01_001D673C) {
        direction.z=0;
        axis.x=0;
        axis.y=0;
        axis.z=1;
        axis.w=1;
    } else {
        vec_sub_ab(&temp,position,&D_001A4C90);
        func_0038CF68((f32 *)&axis,(f32 *)&temp,1.0f);
        func_0038CE20((f32 *)&temp,(f32 *)&axis,func_0038CE68(&axis,&direction));
        vec_sub_ab(&direction,&direction,&temp);
    }
    for (i=0;i<count;i++) {
        size=func_003824E0(D_L01_001DC7D4,D_L01_001DC7D8);
        sign=func_00382468(2);
        if (!sign) sign--;
        angle=func_003824E0(-1.0471976f,1.0471976f);
        func_0038D890(&velocity,&direction,&axis,angle);
        func_0038CF68((f32 *)&velocity,(f32 *)&velocity,func_003824E0(D_L01_001DC7C4,D_L01_001DC7C8)*0.020000001415610313f);
        velocity.z=func_003824E0(D_L01_001DC7CC,D_L01_001DC7D0)*0.020000001415610313f;
        qzero(&velocity);
        brightness=scale*1.44f;
        particle=func_L01_0046B458(position,50,size*0.1f,size,0x7F7F2020,0,sign,&velocity,brightness,1);
        if(particle) particle[9]=116;
        particle=func_L01_0046B458(position,50,size*0.07f,size*0.7f,0x7FFF4040,1,-sign,&velocity,brightness,1);
        if(particle) particle[9]=116;
    }
}
/* localdecomp:end func_L01_003179F0 */

/* localdecomp:start func_L01_00317C48 */

extern u8 D_001A4C60[];
extern s32 D_001D545C;
extern u8 D_001BBC40[];
extern s32 D_L01_001EFC80[][3];
extern s32 D_L01_001EFD40[][3];
extern S_00142660 D_00142660;
extern s32 func_00382380(void *, s32, s32);
extern s32 func_L01_00400430(s32);

void func_L01_00317C48(u8 *a0) {
    s32 *p = *(s32 **)(a0 + 104);
    u8 *q;
    s32 r;
    s32 sh;
    u8 v;

    if (a0[32] == 0) {
        a0[48] = 255;
        a0[32]++;
    }
    if (func_00382380(D_001A4C60, p[1], 0) == 0) {
        return;
    }
    D_001A4C60[9591] = a0[176];
    if (p[2] != 0) {
        return;
    }
    if ((D_001BBC40[a0[176] + D_001D545C * 16] >> (a0[177] * 2)) & 3) {
        return;
    }
    p[2] = 1;
    r = func_L01_00400430(a0[176]);
    q = &D_001BBC40[(a0[176] & 15) + D_001D545C * 16];
    sh = (a0[177] & 3) * 2;
    v = *q;
    if ((v >> sh) & 3) {
        return;
    }
    *q = (v & ~(3 << sh)) | (r << sh);
    D_00142660.w56 += D_L01_001EFC80[a0[176] & 15][a0[177] & 3];
    D_00142660.w60 += D_L01_001EFD40[a0[176] & 15][a0[177] & 3];
}
/* localdecomp:end func_L01_00317C48 */

/* localdecomp:start func_L01_00317DF0 */
#include "vu0.h"
typedef struct {
    vu0_q vector;
    u8 pad10[8];
    u8 type, mode;
    u16 class_id;
    s32 pad1C, flags;
    u8 pad24[12];
} Hit_00317DF0;
typedef struct { s32 f0, f4; f32 alpha; s32 fC; vu0_q pos; } Particle_00317DF0;
extern G_00318408 D_001A4BE0;
extern u8 D_001A4CC0[];
extern f32 D_L01_00274130[][2];
extern vu0_q D_L01_001EAA20[];
extern u8 *D_L01_001EEA80[];
extern s32 D_L01_001DC7DC;
extern u8 D_001A4EA0[];
extern Particle_00317DF0 D_L01_001F1B40[];
extern vu0_v4 D_L01_001E29C0;
extern f32 func_00382538(void);
extern f32 func_L01_004451A0(f32);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern void func_L01_00319258(void *, void *, s32);
extern s32 func_0038CAD0(void *);
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern void func_0038CF68(f32 *, f32 *, f32);
extern void func_L01_00446760(void *, void *, s32, void *, f32);
extern void func_L01_00446978(void *, void *);
extern void func_L01_003185F0(void);
extern void func_L01_00318878(s32);
extern void func_L01_003186A8(u8 *);
extern void func_003C2880(u8 *);
extern void func_L01_00424D88(s32);
extern f32 func_0038D098(f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_0038D308(void *, void *);
extern void func_L01_003189B0(u8 *);
extern void func_L01_00318C30(u8 *);
extern void func_L01_00319480(void *);
extern void func_L01_00318E68(u8 *);
extern void func_L01_00404A10_00317DF0(void (*)(u8 *), u8 *);

void func_L01_00317DF0(u8 *obj)
{
    vu0_v4 v;
    Hit_00317DF0 hit;
    u8 *vars = *(u8 **)(obj + 0x68);
    f32 t;
    s32 i, j, count;
    Particle_00317DF0 *particle;

    *(vu0_q *)(obj + 0x10) = *(vu0_q *)((u8 *)D_001A4BE0.x25C0 + 0x10);
    switch (obj[0x20]) {
    case 0:
        obj[0x20] = 1;
        *(s32 *)(vars + 4) = 50;
        *(s32 *)(vars + 20) = 0;
        for (i = 0; i < 137; i++) {
            D_L01_00274130[i][0] = func_00382538();
            D_L01_00274130[i][1] = func_00382538();
        }
    case 1:
        obj[0x20] = 2;
    case 2:
        *(f32 *)(vars + 20) = func_L01_004451A0(1.0f - (f32)*(s32 *)(vars + 4) / 50.0f) * 15.0f;
        if (*(s32 *)(vars + 4) % 3 == 0 && *(s32 *)(vars + 24) == 0) {
            f32 a = func_00382538();
            f32 b = func_00382538();
            func_00382760(&v, *(f32 *)(vars + 20), a, b);
            vec_add_ab(&v, &v, D_001A4CC0);
            if (func_003D3CB0(D_001A4CC0, &v, 0, *(void **)(D_001A4CC0 + 0x24E0), 0))
                *(vu0_q *)&v = D_L01_001EAA20[0];
            func_L01_00319258(obj, &v, 8);
        }
        if (*(s32 *)(vars + 4) < 8 && (*(s32 *)(vars + 4) & 7) == 0)
            func_L01_00318878((s32)obj);
        if (func_0038CAD0(vars + 4)) {
            *(s32 *)(vars + 4) = 100;
            obj[0x20] = 3;
            if (*(s32 *)(vars + 24) == 0) {
                count = func_003D4D00(D_001A4CC0, 0, obj, 0, 10.0f);
                for (j = 0; j < count; j++) {
                    u8 *moby = D_L01_001EEA80[j];
                    if ((*(unsigned long *)(moby + 0x30) & 0x500000000000UL) &&
                        moby != (u8 *)D_001A4BE0.x25C0 &&
                        *(s16 *)(moby + 0xAA) != 0xCE7 &&
                        *(s16 *)(moby + 0xAA) != 0x107E &&
                        *(s16 *)(moby + 0xAA) != 0x1A17 &&
                        *(s16 *)(moby + 0xAA) != 0xBB8) {
                        vec_sub_ba(&v, moby + 0x10, (u8 *)&D_001A4BE0 + 0xE0);
                        func_0038CF68((f32 *)&v, (f32 *)&v, 1.0f);
                        func_0038CF68((f32 *)&hit, (f32 *)&hit, 1.0f);
                        func_L01_00446760(&hit, obj, 0x1030000, &v, 30.0f);
                        hit.vector = *(vu0_q *)&v;
                        hit.flags = 1;
                        ((f32 *)&hit.vector)[3] = 5627.9248046875f;
                        hit.type = 5;
                        hit.mode = 3;
                        hit.class_id = *(u16 *)(D_L01_001EEA80[j] + 0xAA);
                        func_L01_00446978(D_L01_001EEA80[j], &hit);
                    }
                }
            }
            ((void (*)(u8 *))func_L01_003185F0)(obj);
        }
        break;
    case 3:
        if ((*(s32 *)(vars + 4) & 7) == 0)
            func_L01_00318878((s32)obj);
        func_0038CAD0(vars + 4);
        func_L01_003186A8(obj);
        if (*(s32 *)(vars + 4) == 33)
            obj[0x20] = 4;
        break;
    case 4:
        if (func_0038CAD0(vars + 4) && *(s32 *)vars == 0) {
            if (*(u8 **)(vars + 8))
                func_003C2880(*(u8 **)(vars + 8));
            if (*(u8 **)(vars + 12))
                func_003C2880(*(u8 **)(vars + 12));
            if (*(s32 *)(vars + 16) != -1)
                func_L01_00424D88(*(s32 *)(vars + 16));
            D_L01_001DC7DC = 0;
            func_003C2880(obj);
            return;
        }
        break;
    }
    t = (func_0038D098((1.0f - (f32)*(s32 *)(vars + 4) / 100.0f) * 6.2831855f - 3.1415927f) + 1.0f) * 0.5f;
    if (*(u8 **)(vars + 8)) {
        u8 *moby = *(u8 **)(vars + 8);
        **(s32 **)(moby + 0x68) = (s32)(t * 32.0f);
        *(f32 *)(*(u8 **)(vars + 8) + 0xF8) = func_0038DAB8(*(f32 *)(*(u8 **)(vars + 8) + 0xF8), 0.062831856f);
        moby = *(u8 **)(vars + 8);
        func_0038D308(moby + 0xC0, moby + 0xF0);
        *(f32 *)(*(u8 **)(vars + 8) + 0xC0) *= 0.5f;
        *(f32 *)(*(u8 **)(vars + 8) + 0xD4) *= 0.5f;
        *(f32 *)(*(u8 **)(vars + 8) + 0xE8) = t * 1.5f;
        *(vu0_q *)(*(u8 **)(vars + 8) + 0x10) = *(vu0_q *)((u8 *)D_001A4BE0.x25C0 + 0x10);
    }
    if (*(u8 **)(vars + 12)) {
        u8 *moby = *(u8 **)(vars + 12);
        **(s32 **)(moby + 0x68) = (s32)(t * 32.0f);
        *(f32 *)(*(u8 **)(vars + 12) + 0xF8) = func_0038DB00(*(f32 *)(*(u8 **)(vars + 12) + 0xF8), 0.062831856f);
        moby = *(u8 **)(vars + 12);
        func_0038D308(moby + 0xC0, moby + 0xF0);
        *(f32 *)(*(u8 **)(vars + 12) + 0xE8) = t;
        *(vu0_q *)(*(u8 **)(vars + 12) + 0x10) = *(vu0_q *)((u8 *)D_001A4BE0.x25C0 + 0x10);
    }
    if (*(s32 *)(vars + 16) != -1) {
        particle = &D_L01_001F1B40[*(s32 *)(vars + 16)];
        func_0038CF68((f32 *)&v, (f32 *)D_001A4EA0, 0.5f);
        vec_add_ba(&particle->pos, *(u8 **)(D_001A4EA0 + 0x2300) + 0x10, &v);
        vec_sub_ab(&v, &D_L01_001E29C0, &particle->pos);
        func_0038CF68((f32 *)&v, (f32 *)&v, 0.15f);
        vec_add_ab(&particle->pos, &particle->pos, &v);
        ((f32 *)&particle->pos)[3] = 5.0f;
        particle->alpha = t;
        particle->fC = 0;
    }
    func_L01_003189B0(obj);
    func_L01_00318C30(obj);
    func_L01_00319480(obj);
    func_L01_00404A10_00317DF0(func_L01_00318E68, obj);
}
/* localdecomp:end func_L01_00317DF0 */

/* localdecomp:start func_L01_00318408 */
__asm__(".extern D_L01_001DC7DC, 4");

extern G_00318408 D_001A4BE0;
extern s32 D_L01_001DC7DC;
extern E_L01_00272540_00318408 D_L01_00272540[];
extern E_L01_00272780_00318408 D_L01_00272780[];
extern s32 func_L01_00318818(void);
extern u8 *func_003C24B0(s32, s32);
extern s32 func_L01_00424CB0(s32, f32, f32, f32, f32, f32);

void func_L01_00318408(void) {
    u8 *object;
    u8 *state;
    s32 flag;
    s32 a;
    s32 t;
    s32 i;

    flag = 0;
    if (func_L01_00318818() == 0) {
        s32 x = ((S_142660 *)&D_00142660)->x8;
        a = x + 1;
        flag = 1;
        D_001A4BE0.x2850 += (s32)((f32)a * 0.33333334f);
        if (a < D_001A4BE0.x2850)
            D_001A4BE0.x2850 = a;
    } else {
        D_001A4BE0.x2850 = ((S_142660 *)&D_00142660)->x8 + 1;
    }
    if (D_L01_001DC7DC)
        return;
    object = func_003C24B0(0xCE7, 0x80);
    if (!object)
        return;
    state = *(u8 **)(object + 0x68);
    object[0x30] = 0xFF;
    *(u16 *)(object + 0x32) = 0xFF;
    *(s32 *)(state + 0x18) = flag;
    object[0x20] = 0;
    for (i = 11; i >= 0; i--)
        D_L01_00272540[i].active = 0;
    for (i = 63; i >= 0; i--)
        D_L01_00272780[i].active = 0;
    *(s32 *)(state + 0x10) = func_L01_00424CB0(D_001A4BE0.x25C0 + 0x10, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    *(u8 **)(state + 8) = func_003C24B0(0xCEB, 0x80);
    *(u8 **)(state + 12) = func_003C24B0(0xCEC, 0x80);
    if (*(u8 **)(state + 8)) {
        **(s32 **)(*(u8 **)(state + 8) + 0x68) = 0;
        (*(u8 **)(state + 8))[0x30] = 0xFF;
        *(s16 *)(*(u8 **)(state + 8) + 0x32) = 0xFF;
    }
    if (*(u8 **)(state + 12)) {
        **(s32 **)(*(u8 **)(state + 12) + 0x68) = 0;
        (*(u8 **)(state + 12))[0x30] = 0xFF;
        *(s16 *)(*(u8 **)(state + 12) + 0x32) = 0xFF;
    }
    D_L01_001DC7DC = (s32)object;
}
/* localdecomp:end func_L01_00318408 */

/* localdecomp:start func_L01_003185E8 */
extern s32 D_L01_001DC7DC;

void func_L01_003185E8(void) { D_L01_001DC7DC = 0; }
/* localdecomp:end func_L01_003185E8 */

/* localdecomp:start func_L01_003185F0 */
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern void func_00382760(void *, f32, f32, f32);
extern vu0_v4 D_L01_00273FA0[];
extern u8 D_001A4CC0[];

void func_L01_003185F0(void) {
    s32 i;
    f32 speed;
    f32 yaw;
    f32 tilt;
    vu0_v4 *p = D_L01_00273FA0;

    for (i = 24; i >= 0; i--) {
        speed = func_003824E0(0.01f, 7.0f);
        yaw = func_00382538();
        tilt = func_003824E0(0.0f, 3.1415927f);
        func_00382760(p, speed, yaw, tilt);
        vec_add_ab(p, p, D_001A4CC0);
        p++;
    }
}
/* localdecomp:end func_L01_003185F0 */

/* localdecomp:start func_L01_003186A8 */
extern f32 D_L01_001DC7E0, D_L01_001DC7E4;
__asm__(".extern D_L01_001DC7E0, 4");
__asm__(".extern D_L01_001DC7E4, 4");
void func_L01_003186A8(u8 *object) {
    extern s32 func_00382498(s32, s32);
    extern u8 *func_L01_0046B458_003186A8(void *, s32, u32, s32, s32, void *, s32, f32, f32, f32);
    extern void func_L01_004C7D98_003186A8(s32, void *);
    extern void func_0038CF68(f32 *, f32 *, f32);
    vu0_v4 zero;
    vu0_v4 delta;
    s32 color1 = 0x7F2020;
    s32 color2 = 0xFF4040;
    vu0_v4 *p;
    s32 i;
    s32 next;
    s32 alpha;
    u8 *particle;
    qzero(&zero);
    if (*(s32 *)(*(u8 **)(object+0x68)+0x18)) {
        color1=0x204060;
        color2=0x4080FF;
    }
    for (i = 0; i < 25; i++) {
        p=&D_L01_00273FA0[i];
        alpha=func_00382498(0,111)<<24;

        particle=func_L01_0046B458_003186A8(p,10,color1|alpha,0,1,&zero,0,D_L01_001DC7E0*0.5f,D_L01_001DC7E0,0.0f);
        if(particle) particle[9]=116;
        particle=func_L01_0046B458_003186A8(p,10,color2|alpha,1,1,&zero,0,D_L01_001DC7E4*0.5f,D_L01_001DC7E4,0.0f);
        if(particle) particle[9]=116;
        func_L01_004C7D98_003186A8(D_001A4BE0.x25C0+16,&delta);
        func_0038CF68((f32 *)&delta,(f32 *)&delta,-0.004f);
        vec_add_ba(p,p,&delta);
    }
}
/* localdecomp:end func_L01_003186A8 */

/* localdecomp:start func_L01_00318818 */
extern S_00142660 D_00142660;

extern s32 D_L01_002AC240[];

s32 func_L01_00318818(void) {
    S_142660 *g = &(*(S_142660 *)&D_00142660);
    s32 *t;
    s32 r = 0;
    s32 i = 0;

    for (t = D_L01_002AC240; i < 19; i++, t++) {
        if (g->x8 < *t) break;
        if (g->x8 == *t) {
            r = 1;
            break;
        }
    }
    return r;
}
/* localdecomp:end func_L01_00318818 */

/* localdecomp:start func_L01_00318878 */
#include "vu0.h"
extern G_00318408 D_001A4BE0;
extern E_L01_00272540_00318408 D_L01_00272540[];
void func_L01_00318878(s32 owner) {
    extern f32 func_00382538(void);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern void func_L01_004C7D98(void *, void *);
    extern void func_0038CE90(f32 *, f32 *, f32 *);
    extern void func_0038CF68(f32 *, f32 *, f32);
    vu0_v4 offset, position, end;
    E_L01_00272540_00318408 *p;
    p = D_L01_00272540;
    do {
        if (p->active == 0) {
            p->active = owner;
            *(f32 *)((u8 *)p + 0x10) = func_00382538();
            *(f32 *)((u8 *)p + 0x14) = func_L01_00443A18(1200.0f, 1400.0f) * 0.017453292f * 0.020000001415610313f;
            *(s32 *)((u8 *)p + 0x18) = 31;
            *(f32 *)((u8 *)p + 0x20) = func_003824E0(0.3f, 0.4f);
            func_L01_004C7D98((void *)(D_001A4BE0.x25C0 + 0x10), &offset);
            *(vu0_q *)&position = *(vu0_q *)(D_001A4BE0.x25C0 + 0x10);
            vec_add_ab(&end, &position, &offset);
            func_0038CE90((f32 *)&position, (f32 *)&position, (f32 *)&end);
            func_0038CF68((f32 *)p, (f32 *)&position, *(f32 *)((u8 *)p + 0x20));
            break;
        }
        p++;
    } while ((s32)p < (s32)(D_L01_00272540 + 12));
}
/* localdecomp:end func_L01_00318878 */

/* localdecomp:start func_L01_003189B0 */
typedef struct {
    f32 pos[4];
    f32 phase, rate;
    s32 timer, active;
    u8 pad[16];
} Effect_003189B0;
void func_L01_003189B0(u8 *kind) {
    extern void func_L01_004C7D98(s32, f32 *);
    extern void func_0038D890(f32 *, f32 *, f32 *, f32);
    extern void func_L01_00318AF8(s32, f32 *, s32);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern s32 func_0038CAD0(void *);
    f32 delta[4] __attribute__((aligned(16)));
    f32 out[4] __attribute__((aligned(16)));
    Effect_003189B0 *p;
    s32 i;
    for (i = 0; i < 12; i++) {
        p = (Effect_003189B0 *)&D_L01_00272540[i];
        if (p->active == (s32)kind) {
            f32 alpha;
            func_L01_004C7D98(D_001A4BE0.x25C0 + 0x10, delta);
            alpha = (f32)p->timer / 37.0f;
            func_0038D890(out, p->pos, delta, p->phase);
            func_L01_00318AF8((s32)kind, out, (s32)(alpha * 128.0f));
            p->phase = func_0038DAB8(p->phase, p->rate);
            func_0038CF68(delta, delta, 0.04f);
            vec_add_ba(p->pos, p->pos, delta);
            if (func_0038CAD0(&p->timer)) p->active = 0;
        }
    }
}
/* localdecomp:end func_L01_003189B0 */

/* localdecomp:start func_L01_00318AF8 */
#include "vu0.h"
typedef struct {
    vu0_q pos;
    vu0_q vel;
    f32 f20, f24, f28, f2C;
    s32 value;
    s32 pad34;
    s32 color;
    s32 time, duration;
    s32 owner;
    u8 pad48[8];
} Spark_00318AF8;
extern E_L01_00272780_00318408 D_L01_00272780[];
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern f32 func_00382538(void);
extern f32 func_L01_00443A18(f32, f32);

void func_L01_00318AF8(u8 *obj, vu0_q *position, s32 value)
{
    s32 *vars = *(s32 **)(obj + 0x68);
    s32 i;

    for (i = 0; i < 64; i++) {
        if (((Spark_00318AF8 *)D_L01_00272780)[i].owner == 0) {
            Spark_00318AF8 *p = &((Spark_00318AF8 *)D_L01_00272780)[i];
            p->owner = (s32)obj;
            p->value = value;
            p->pos = *position;
            qzero(&p->vel);
            if (vars[6] != 0)
                p->color = 0x204060;
            else
                p->color = 0x800000;
            p->f20 = func_003824E0(0.1f, 0.3f);
            p->f24 = func_003824E0(0.4f, 0.5f);
            p->duration = p->time = (func_00382498(25, 40) * 5 + 2) / 6;
            p->f2C = func_00382538();
            p->f28 = func_L01_00443A18(180.0f, 360.0f) * 0.017453292f * 0.020000001415610313f;
            vars[0]++;
            return;
        }
    }
}
/* localdecomp:end func_L01_00318AF8 */

/* localdecomp:start func_L01_00318C30 */
typedef struct {
    vu0_v4 position, velocity;
    u8 pad20[8];
    f32 step, angle;
    s32 base_size, size, unused, life, full_life;
    u8 *owner;
    u8 pad48[8];
} Particle_00318C30;
void func_L01_00318C30(u8 *moby)
{
    extern f32 func_0038DAB8(f32, f32);
    extern void func_L01_004C7D98(void *, void *);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern s32 func_0038CAD0(void *);
    Particle_00318C30 *p;
    s32 *vars = *(s32 **)(moby + 0x68);
    vu0_v4 v;
    s32 i;
    for (i = 0; i < 64; i++) {
        p = (Particle_00318C30 *)&D_L01_00272780[i];
        if (p->owner == moby) {
            p->size = (s32)((f32)p->base_size * ((f32)p->life / (f32)p->full_life));
            p->angle = func_0038DAB8(p->angle, p->step);
            vec_add_ba(&p->position, &p->position, &p->velocity);
            func_L01_004C7D98((u8 *)D_001A4BE0.x25C0 + 0x10, &v);
            func_0038CE20((f32 *)&v, (f32 *)&v, -0.0009f);
            vec_add_ba(&p->velocity, &p->velocity, &v);
            if (func_0038CAD0(&p->life)) {
                if (p->size > 0) {
                    p->size--;
                } else {
                    p->owner = 0;
                    vars[0]--;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00318C30 */

/* localdecomp:start func_L01_00318D80 */
void func_L01_00318D80(u8 *owner) {
    extern void func_L01_003190A8_00318D80(void *, f32, s32, s32, s32, s32, f32, f32);
    vu0_v4 pos;
    E_L01_00272780_00318408 *p;
    s32 i;
    for (i = 0; i < 64; i++) {
        p = &D_L01_00272780[i];
        if (p->active == (s32)owner) {
            vec_add_ab(&pos, p, (u8 *)D_001A4BE0.x25C0 + 0x10);
            func_L01_003190A8_00318D80(&pos, *(f32 *)((u8 *)p + 0x20), 0x7F7F7F, *(s32 *)((u8 *)p + 0x34), 0x31, 2, *(f32 *)((u8 *)p + 0x2C), 0.001f);
            func_L01_003190A8_00318D80(&pos, *(f32 *)((u8 *)p + 0x24), *(s32 *)((u8 *)p + 0x38), *(s32 *)((u8 *)p + 0x34) >> 1, 0x31, 2, *(f32 *)((u8 *)p + 0x2C), 0.001f);
        }
    }
}
/* localdecomp:end func_L01_00318D80 */

/* localdecomp:start func_L01_00318E68 */
extern unsigned long D_L01_001E1770;
typedef struct { u8 pad[0x150]; s16 height, width; } Screen_00318E68;
extern Screen_00318E68 D_001CFEC0;
extern long func_00389598(s32);
extern f32 func_L01_004451A0(f32);
extern f32 func_L01_004451A8(f32);
extern void func_0038AF30(s32, s32, s32, s32, unsigned long);
extern void func_L01_00319718(void *);
extern void func_L01_00318D80(u8 *);

void func_L01_00318E68(u8 *object) {
    u8 *state = *(u8 **)(object + 0x68);
    if (*(s32 *)(state + 0x18) == 0) {
        D_L01_001E1770 = func_00389598(-1);
        if (object[0x20] == 2) {
            f32 fade = func_L01_004451A0(1.0f - (f32)*(s32 *)(state + 4) / 50.0f);
            s32 color = fade * 128.0f;
            color = (color << 24) | 0xFFFFFF;
            func_0038AF30(0, D_001CFEC0.width, 0, D_001CFEC0.height, color);
            func_L01_00319718(object);
        } else if (*(s32 *)(state + 4) >= 88) {
            f32 fade = func_L01_004451A8((f32)(*(s32 *)(state + 4) - 87) / 12.0f);
            s32 color = fade * 128.0f;
            color = (color << 24) | 0xFFFFFF;
            func_0038AF30(0, D_001CFEC0.width, 0, D_001CFEC0.height, color);
        }
    }
    func_L01_00318D80(object);
}
/* localdecomp:end func_L01_00318E68 */

/* localdecomp:start func_L01_00318FB8 */
void func_L01_00318FB8(u8 *p)
{
    *(unsigned long *)(p + 128) = 0xFF9000000260;
    *(unsigned long *)(p + 112) = 0;
    *(f32 *)(p + 80) = 0.0f;
    *(f32 *)(p + 84) = 0.0f;
    *(f32 *)(p + 88) = 1.0f;
    *(f32 *)(p + 92) = 0.0f;
    *(f32 *)(p + 96) = 0.0f;
    *(f32 *)(p + 100) = 1.0f;
    *(f32 *)(p + 104) = 1.0f;
    *(f32 *)(p + 108) = 1.0f;
    *(f32 *)(p + 8) = -1.0f;
    *(f32 *)(p + 24) = 1.0f;
    *(f32 *)(p + 40) = -1.0f;
    *(f32 *)(p + 56) = 1.0f;
    *(f32 *)(p + 4) = -1.0f;
    *(f32 *)(p + 36) = 1.0f;
    *(f32 *)(p + 52) = 1.0f;
    *(f32 *)(p + 0) = 0.0f;
    *(f32 *)(p + 16) = 0.0f;
    *(f32 *)(p + 32) = 0.0f;
    *(f32 *)(p + 48) = 0.0f;
    *(f32 *)(p + 12) = 1.0f;
    *(f32 *)(p + 28) = 1.0f;
    *(f32 *)(p + 20) = -1.0f;
    *(f32 *)(p + 44) = 1.0f;
    *(f32 *)(p + 60) = 1.0f;
}
/* localdecomp:end func_L01_00318FB8 */

/* localdecomp:start func_L01_00319040 */
extern void func_0038CE20(f32 *, f32 *, f32);
void func_L01_00319040(f32 *m, f32 s) {
    func_0038CE20(m, m, s);
    func_0038CE20(m + 4, m + 4, s);
    func_0038CE20(m + 8, m + 8, s);
    func_0038CE20(m + 12, m + 12, s);
}
/* localdecomp:end func_L01_00319040 */

/* localdecomp:start func_L01_003190A8 */
#include "vu0.h"
typedef struct {
    f32 m[16];
    s32 c[4];
    u8 pad50[0x70 - 0x50];
    long q70;
    long q78;
    long q80;
    long q88;
} S_003190A8;
typedef struct {
    u8 pad0[0x140];
    f32 v[3];
} G_003190A8;
extern G_003190A8 D_L01_001E2880_003190A8;
extern void func_L01_00319040_003190A8(f32 *, f32);
extern void func_L01_00318FB8_003190A8(S_003190A8 *);
extern long func_00389598(s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(f32 *, f32 *, f32);
extern void func_0038D328(f32 *, f32 *);
extern void func_003D2DA0(S_003190A8 *, f32 *, s32);
void func_L01_003190A8(f32 *pos, s32 a1, s32 a2, s32 a3, s32 a4, f32 f1, f32 f2, f32 f3) {
    S_003190A8 s;
    f32 m90[16];
    f32 vD0[4];
    f32 vE0[4];
    s32 color;
    f32 d;
    func_L01_00318FB8_003190A8(&s);
    s.q78 = func_00389598(a3);
    color = a1 + (a2 << 24);
    s.q88 = ((long)a4 << 2) | 0x8000000040UL;
    s.q80 = 0xFF9000000260UL;
    s.c[3] = color;
    s.c[2] = color;
    s.c[1] = color;
    s.c[0] = color;
    s.q70 = 0;
    vD0[3] = 0.0f;
    vD0[2] = func_0038D160(D_L01_001E2880_003190A8.v[0] - pos[0], D_L01_001E2880_003190A8.v[1] - pos[1]);
    d = func_0038CF38(pos, D_L01_001E2880_003190A8.v);
    vD0[1] = -func_0038D160(d, D_L01_001E2880_003190A8.v[2] - pos[2]);
    vD0[0] = f2;
    func_0038D328(m90, vD0);
    vec_sub_ba(vE0, D_L01_001E2880_003190A8.v, pos);
    func_0038CF68(vE0, vE0, f3);
    m90[12] = pos[0] + vE0[0];
    m90[13] = pos[1] + vE0[1];
    m90[14] = pos[2] + vE0[2];
    m90[15] = 1.0f;
    func_L01_00319040_003190A8((f32 *)&s, f1);
    func_003D2DA0(&s, m90, 0);
}
/* localdecomp:end func_L01_003190A8 */

/* localdecomp:start func_L01_00319258 */
#include "vu0.h"
typedef struct {
    u128_t q0, q10, q20, q30, q40;
    f32 f50, f54, f58, f5C, f60, f64, f68, f6C, f70, f74, f78, f7C, f80, f84, f88, f8C, f90, f94;
    s32 s98, s9C, sA0, sA4, sA8;
    u8 padAC[4];
} P_00319258;
extern P_00319258 D_L01_00273B80_00319258[];
extern u128_t D_L01_001A4CC0;
extern f32 func_003824E0(f32 a, f32 b);
extern f32 func_L01_00443A18(f32 a, f32 b);
void func_L01_00319258(void *a, void *bb, s32 c) {
    s32 i;
    P_00319258 *tbl = D_L01_00273B80_00319258;
    u128_t *src = &D_L01_001A4CC0;
    u128_t *b = bb;
    for (i = 0; i < 6; i++) {
        P_00319258 *p = &tbl[i];
        if (p->s9C == 0) {
            p->s9C = (s32)a;
            p->q20 = *src;
            p->q40 = *b;
            p->f50 = func_003824E0(-3.14159274101f, 3.14159274101f);
            p->f54 = func_003824E0(-3.14159274101f, 3.14159274101f);
            p->f58 = func_003824E0(-3.14159274101f, 3.14159274101f);
            p->f74 = func_003824E0(-3.14159274101f, 3.14159274101f);
            p->f78 = func_003824E0(-3.14159274101f, 3.14159274101f);
            p->f7C = func_003824E0(-3.14159274101f, 3.14159274101f);
            p->f5C = func_L01_00443A18(0.001f, 0.005f);
            p->f60 = func_L01_00443A18(0.001f, 0.005f);
            p->f64 = func_L01_00443A18(0.001f, 0.005f);
            p->f80 = func_L01_00443A18(0.001f, 0.005f);
            p->f84 = func_L01_00443A18(0.001f, 0.005f);
            p->f88 = func_L01_00443A18(0.001f, 0.005f);
            p->f68 = func_003824E0(3.25f, 4.75f);
            p->f6C = func_003824E0(3.25f, 4.75f);
            p->f70 = func_003824E0(3.25f, 4.75f);
            p->f8C = func_003824E0(3.25f, 4.75f);
            p->f90 = func_003824E0(3.25f, 4.75f);
            p->f94 = func_003824E0(3.25f, 4.75f);
            p->sA0 = c;
            p->s98 = 17;
            qzero(&p->q0);
            p->sA4 = c;
            qzero(&p->q10);
            p->sA8 = 0;
            break;
        }
    }
}
/* localdecomp:end func_L01_00319258 */

/* localdecomp:start func_L01_00319480 */
#include "vu0.h"
typedef struct {
    vu0_v4 first, second, origin, current, end;
    f32 phase[3], rate[3], scale[3];
    f32 phase2[3], rate2[3], scale2[3];
    s32 delay;
    void *owner;
    s32 timer, duration, finished, pad;
} Arc_00319480;
extern u8 D_L01_00273B80[0x420];
static __inline__ Arc_00319480 *entry_00319480(u32 base, s32 index) {
    return (Arc_00319480 *)(index * sizeof(Arc_00319480) + base);
}
void func_L01_00319480(void *owner) {
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern void func_0038CDF8(void *, void *, void *, f32);
    extern s32 func_0038CAD0(void *);
    s32 i;
    Arc_00319480 *e;
    vu0_v4 delta;
    for (i = 0; i < 6; i++) {
        e = entry_00319480((u32)D_L01_00273B80, i);
        if (e->owner != owner) continue;
        vec_sub_ba(&delta, &e->end, &e->origin);
        *(vu0_q *)&e->origin = *(vu0_q *)D_001A4CC0;
        vec_add_ba(&e->end, &e->origin, &delta);
        if (e->timer) {
            e->phase[0] = func_0038DAB8(e->phase[0], e->rate[0] * 100.0f);
            e->phase[1] = func_0038DAB8(e->phase[1], e->rate[1] * 100.0f);
            e->phase[2] = func_0038DAB8(e->phase[2], e->rate[2] * 100.0f);
            e->phase2[0] = func_0038DAB8(e->phase2[0], e->rate2[0] * 100.0f);
            e->phase2[1] = func_0038DAB8(e->phase2[1], e->rate2[1] * 100.0f);
            e->phase2[2] = func_0038DAB8(e->phase2[2], e->rate2[2] * 100.0f);
        } else {
            e->phase[0] = func_0038DAB8(e->phase[0], e->rate[0] * 50.0f);
            e->phase[1] = func_0038DAB8(e->phase[1], e->rate[1] * 50.0f);
            e->phase[2] = func_0038DAB8(e->phase[2], e->rate[2] * 50.0f);
            e->phase2[0] = func_0038DAB8(e->phase2[0], e->rate2[0] * 50.0f);
            e->phase2[1] = func_0038DAB8(e->phase2[1], e->rate2[1] * 50.0f);
            e->phase2[2] = func_0038DAB8(e->phase2[2], e->rate2[2] * 50.0f);
        }
        e->first.x = func_0038D098(e->phase[0]) * e->scale[0];
        e->first.y = func_0038D0B0(e->phase[1]) * e->scale[1];
        e->first.z = -func_0038D0B0(e->phase[2]) * e->scale[2];
        e->second.x = func_0038D098(e->phase2[0]) * e->scale2[0];
        e->second.y = func_0038D0B0(e->phase2[1]) * e->scale2[1];
        e->second.z = -func_0038D0B0(e->phase2[2]) * e->scale2[2];
        func_0038CDF8(&e->current, &e->origin, &e->end, 1.0f - (f32)e->timer / (f32)e->duration);
        if (func_0038CAD0(&e->timer)) {
            if (!e->finished) e->finished = 1;
            if (func_0038CAD0(&e->delay)) e->owner = 0;
        }
    }
}
/* localdecomp:end func_L01_00319480 */

/* localdecomp:start func_L01_00319718 */
extern void func_L01_00319880(void *, Arc_00319480 *);
static __inline__ Arc_00319480 *entry_00319718(u32 base, s32 index) { return (Arc_00319480 *)(index * sizeof(Arc_00319480) + base); }
void func_L01_00319718(void *owner) {
    s32 i;
    for (i = 0; i < 6; i++) {
        Arc_00319480 *e = entry_00319718((u32)D_L01_00273B80, i);
        if (e->owner == owner) {
            func_L01_00319880(owner, e);
            if (e->timer == 0) {
                func_003D9508((s32)&e->current, 0x31, 0x3F7F0000, 1, func_003824E0(0.125f, 0.25f) * 5.0f, 1.25f, 0.0f);
                func_003D9508((s32)&e->current, 0x31, 0x5F7F7F7F, 1, func_003824E0(0.0625f, 0.125f) * 5.0f, 1.24f, 0.0f);
                func_003D9508((s32)&e->current, 0xB, 0x103F0000, 1, func_003824E0(0.15f, 0.35f) * 5.0f, 1.23f, 0.0f);
            }
        }
    }
}
/* localdecomp:end func_L01_00319718 */

/* localdecomp:start func_L01_00319880 */
typedef struct {
    f32 pos[4], second[4], origin[4], attached[4];
    f32 angle[3], velocity[3], scale[3];
    f32 angle2[3], velocity2[3], scale2[3];
    s32 timer, kind;
    u8 *owner;
    s32 remaining, duration, finished;
} Effect_00319880;
#include "vu0.h"
void func_L01_00319880(void *owner_, Arc_00319480 *in_) {
    u8 *owner = (u8 *)owner_;
    void *in = in_;
    extern void func_L01_00445208_0033E0C8(void *, void *, void *, void *, void *, f32);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern s32 func_00382498(s32, s32);
    extern void func_L01_00319A88_00319880(void *, s32, void *, s32);
    Effect_00319880 *input = (Effect_00319880 *)in;
    vu0_q points[13];
    vu0_v4 a, b, random;
    vu0_q *out = points;
    s32 i;
    for (i = 0; i < 12; i++, out++) {
        /* both ends go into VU0 registers first; the "j" class has only vf1 and vf2, so the second
           is spilled to the stack around the first sum (retail's sqc2/lqc2 at sp+0x1C0) */
        vu0_q qo, qe, qa, qb;
        __asm__("lqc2 %0, %1" : "=j"(qo) : "m"(*(vu0_v4 *)input->origin));
        __asm__("lqc2 %0, %1" : "=j"(qe) : "m"(*(vu0_v4 *)input->attached));
        *(vu0_q *)&a = *(vu0_q *)input->pos;
        *(vu0_q *)&b = *(vu0_q *)input->second;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&a));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qo));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&a) : "j"(qa));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)&b));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qb) : "j"(qb), "j"(qe));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&b) : "j"(qb));
        func_L01_00445208_0033E0C8(out, input->origin, input->attached, &a, &b, (f32)i / 11.0f);
        random.w = 0.0f;
        random.x = func_003824E0(-1.0f, 1.0f);
        random.y = func_003824E0(-1.0f, 1.0f);
        random.z = func_003824E0(-1.0f, 1.0f);
        func_0038CF68((f32 *)&random, (f32 *)&random, 0.075f);
        vec_add_ab(out, out, &random);
    }
    if (*(s32 *)((u8 *)input + 0x98) >= 8) func_L01_00319A88_00319880(owner, func_00382498(64, 128), points, 13);
    else func_L01_00319A88_00319880(owner, func_00382498(0, 64), points, 13);
}
/* localdecomp:end func_L01_00319880 */

/* localdecomp:start func_L01_00319A48 */
void func_L01_00319A48(vu0_v4 *base, s32 i) {
    vu0_v4 tmp;
    vec_sub_ab(&tmp, &base[i - 2], &base[i - 3]);
    vec_add_ab(&base[i - 1], &base[i - 2], &tmp);
}
/* localdecomp:end func_L01_00319A48 */

/* localdecomp:start func_L01_00319A88 */
#include "vu0.h"
void func_L01_00319A88(s32 unused, s32 colour, f32 (*pts)[4], s32 count) {
    extern long func_00389598(s32);
    extern void func_L01_00319A48_00319A88(f32 (*)[4], s32);
    extern void func_L01_00318FB8_00319A88(f32 *);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern void func_0038CE90(f32 *, f32 *, f32 *);
    extern void func_0038D028(f32 *, f32 *, f32 *);
    f32 a[36] __attribute__((aligned(16)));
    f32 b[36] __attribute__((aligned(16)));
    f32 axis[4] __attribute__((aligned(16)));
    f32 eye[4] __attribute__((aligned(16)));
    f32 side[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 inner[4] __attribute__((aligned(16)));
    f32 outer[4] __attribute__((aligned(16)));
    s32 i;
    s32 edgeColour = 0x80FF0000;
    unsigned long texture;
    f32 u, v;
    f32 k;
    texture = func_00389598(43);
    *(unsigned long *)(a + 28) = 0;
    *(unsigned long *)(a + 32) = 0x0000FF9000000260UL;
    *(unsigned long *)(a + 34) = ((unsigned long)(u32)colour << 32) | 104;
    *(s32 *)(a + 17) = 0x7FFFFFFF;
    *(s32 *)(a + 16) = 0x7FFFFFFF;
    *(unsigned long *)(a + 30) = texture;
    texture = func_00389598(43);
    *(unsigned long *)(b + 28) = 0;
    *(unsigned long *)(b + 32) = 0x0000FF9000000260UL;
    *(unsigned long *)(b + 34) = ((unsigned long)(u32)(colour / 3) << 32) | 104;
    *(unsigned long *)(b + 30) = texture;
    *(vu0_q *)inner = 0;
    *(vu0_q *)outer = 0;
    inner[2] = 0.04f;
    outer[2] = 0.16f;
    *(s32 *)(a + 17) = edgeColour;
    *(s32 *)(b + 16) = edgeColour;
    inner[3] = 1.0f; outer[3] = 1.0f;
    func_L01_00319A48_00319A88(pts, count);
    func_L01_00318FB8_00319A88(a);
    func_L01_00318FB8_00319A88(b);
    a[20]=0.0f; a[21]=0.0f; a[22]=0.0f; a[23]=1.0f;
    a[24]=1.0f; a[25]=0.0f; a[26]=1.0f; a[27]=1.0f;
    b[20]=0.0f; b[21]=0.0f; b[22]=0.0f; b[23]=1.0f;
    b[24]=0.33f; b[25]=0.0f; b[26]=0.33f; b[27]=1.0f;
    vec_sub_ba(axis, pts[1], pts[0]);
    func_0038CF68(axis, axis, 1.0f);
    vec_sub_ab(eye, (f32 *)&D_L01_001E29C0, pts[0]);
    func_0038CE90(side, eye, axis);
    func_0038CF68(side, side, 1.0f);
    func_0038CE90(eye, axis, side);
    *(vu0_q *)pos = *(vu0_q *)pts[0];
    *(vu0_q *)a = *(vu0_q *)inner;
    func_0038CE20(a + 4, a, -1.0f);
    func_0038D028(a, a, axis);
    func_0038D028(a + 4, a + 4, axis);
    *(vu0_q *)b = *(vu0_q *)outer;
    func_0038CE20(b + 4, b, -1.0f);
    func_0038D028(b, b, axis);
    func_0038D028(b + 4, b + 4, axis);
    for (i = 1; i < count - 1; i++) {
        *(vu0_q *)(a + 8) = *(vu0_q *)inner;
        func_0038CE20(a + 12, a + 8, -1.0f);
        *(vu0_q *)(b + 8) = *(vu0_q *)outer;
        func_0038CE20(b + 12, b + 8, -1.0f);
        vec_sub_ab(axis, pts[i + 1], pts[i]);
        func_0038CF68(axis, axis, 1.0f);
        vec_sub_ab(eye, (f32 *)&D_L01_001E29C0, pts[i]);
        func_0038CE90(side, eye, axis);
        func_0038CF68(side, side, 1.0f);
        func_0038CE90(eye, axis, side);
        *(vu0_q *)pos = *(vu0_q *)pts[i];
        func_0038D028(a + 8, a + 8, axis);
        func_0038D028(a + 12, a + 12, axis);
        func_0038D028(b + 8, b + 8, axis);
        k = 0.33f;
        func_0038D028(b + 12, b + 12, axis);
        *(s32 *)(a + 19) = 0x7F7F7F7F;
        *(s32 *)(a + 18) = 0x7F7F7F7F;
        *(s32 *)(b + 19) = edgeColour;
        *(s32 *)(b + 18) = edgeColour;
        func_003D2DA0((S_003190A8 *)a, 0, 0);
        func_003D2DA0((S_003190A8 *)b, 0, 0);
        u = i * k;
        v = u + k;
        if (u >= 1.0f) { u -= 1.0f; v -= 1.0f; }
        b[20] = u; b[24] = v; b[22] = u; b[26] = v;
        *(vu0_q *)a = *(vu0_q *)(a + 8);
        *(vu0_q *)(a + 4) = *(vu0_q *)(a + 12);
        *(vu0_q *)b = *(vu0_q *)(b + 8);
        *(vu0_q *)(b + 4) = *(vu0_q *)(b + 12);
    }
}
/* localdecomp:end func_L01_00319A88 */

/* localdecomp:start func_L01_00319F00 */
#include "vu0.h"
extern s32 D_001D545C;
extern s32 D_L01_001D6694;
__asm__(".extern D_L01_001D6694, 4");
extern f32 D_L01_001DFB50;
__asm__(".extern D_L01_001DFB50, 4");
extern f32 D_L01_001DFB4C;
extern s32 D_L01_001D6768;
extern s16 **D_L01_001D6764_00319F00;
__asm__(".extern D_L01_001D6764_00319F00, 4");
extern s16 **D_L01_001D6764;
typedef struct { u8 bytes[0x20]; } Instance_00319F00;
typedef struct { u8 bytes[0x30]; vu0_v4 position; } Geometry_00319F00;
extern Instance_00319F00 *D_L01_001E0ED4_00319F00;
extern Geometry_00319F00 *D_L01_001E0EDC_00319F00;
__asm__(".extern D_L01_001E0EDC_00319F00, 4");
extern vu0_v4 D_L01_001E29C0;
extern void func_L01_0031A560(u8 *self);

void func_L01_00319F00(u8 *obj) {
    extern s32 func_L01_0044C108(void *);
    extern void func_003C2880(u8 *);
    extern f32 func_0038DB48(f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_0038DBD8(s32, s32, f32);
    extern void func_L01_00404A10(void (*)(u8 *), u8 *);
    extern s32 func_00382380(void *, s32, s32);
    extern void func_L01_004B7FE8(void *, s32, s32, s32);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern f32 func_0038CE68(f32 *, f32 *);
    u8 *p = *(u8 **)(obj + 0x68);
    vu0_v4 direction;

    if (D_001D545C == 7 && !func_L01_0044C108(obj + 0x10)) return;
    if (*(s32 *)(p + 0x80)) return;
    if (*(s32 *)(p + 0x84) && D_L01_001D6694) return;
    if (obj[0x20] && (D_L01_001DFB50 > 0.98f || D_L01_001DFB4C > 0.98f)) return;
    switch (obj[0x20]) {
    case 0:
        if (*(s32 *)p >= D_L01_001D6768 || !D_L01_001D6764_00319F00[*(s32 *)p] || *(s32 *)p == -1) {
            func_003C2880(obj);
            return;
        }
        *(f32 *)(p + 8) = func_0038DB48(*(f32 *)(p + 8) * 0.017453292f);
        *(f32 *)(p + 4) = *(f32 *)(p + 4) * 0.017453292f * 0.020000001f;
        *(s32 *)(p + 0x14) = (p[0x22] << 16) | (p[0x21] << 8) | p[0x20];
        *(s32 *)(p + 0x18) = (p[0x25] << 16) | (p[0x24] << 8) | p[0x23];
        if (*(s32 *)(p + 0x68)) obj[0x30] = p[0x68];
        else obj[0x30] = 255;
        if (*(s32 *)(p + 0x1C)) {
            if (*(f32 *)(p + 0x7C) == 0.0f) obj[0x20] = 1;
            else obj[0x20] = 2;
            return;
        }
        *(s32 *)(p + 0x30) = (p[0x29] << 24) | (p[0x28] << 16) | (p[0x27] << 8) | p[0x26];
        *(s32 *)(p + 0x34) = (p[0x2D] << 24) | (p[0x2C] << 16) | (p[0x2B] << 8) | p[0x2A];
        if (*(f32 *)(p + 0x40) == 0.0f && *(f32 *)(p + 0x44) == 0.0f && *(f32 *)(p + 0x48) == 0.0f) {
            *(s32 *)(p + 0x6C) = 1;
        }
        func_L01_00404A10(func_L01_0031A560, obj);
        obj[0x20] = 3;
        return;
    case 1: {
        s16 *item;
        s32 old, red, green, blue;
        Instance_00319F00 *target;
        f32 phase;
        if (*(s32 *)(p + 0x64) != -1 && !func_00382380(&D_L01_001E29C0, *(s32 *)(p + 0x64), 0)) break;
        phase = func_0038DAB8(*(f32 *)(p + 0xC), *(f32 *)(p + 4));
        *(f32 *)(p + 0xC) = phase;
        old = *(s32 *)(p + 0x10);
        if (*(f32 *)(p + 8) != 0.0f) {
            s32 selected = *(s32 *)(p + 0x14);
            if (phase > *(f32 *)(p + 8)) selected = *(s32 *)(p + 0x18);
            *(s32 *)(p + 0x10) = func_0038DBD8(old, selected, 0.120000005f);
        } else {
            *(s32 *)(p + 0x10) = func_0038DBD8(*(s32 *)(p + 0x14), *(s32 *)(p + 0x18), func_0038D0B0(phase) * 0.5f + 0.5f);
        }
        if (*(s32 *)(p + 0x10) != old) {
            red = *(s32 *)(p + 0x10) & 255;
            green = (*(s32 *)(p + 0x10) >> 8) & 255;
            blue = (*(s32 *)(p + 0x10) >> 16) & 255;
            for (item = D_L01_001D6764[*(s32 *)p]; item; item++) {
                if (item[-1] < 0 && item != D_L01_001D6764[*(s32 *)p]) break;
                target = &D_L01_001E0ED4_00319F00[*item & 0x7FFF];
                if (!target) break;
                func_L01_004B7FE8(target, red, green, blue);
            }
        }
        return;
    }
    case 2: {
        s16 *item;
        Instance_00319F00 *target;
        Geometry_00319F00 *source;
        u16 index;
        f32 angle, blend;
        if (*(s32 *)(p + 0x64) != -1 && !func_00382380(&D_L01_001E29C0, *(s32 *)(p + 0x64), 0)) break;
        *(vu0_q *)&direction = *(vu0_q *)(p + 0x70);
        func_0038CF68(&direction.x, &direction.x, 1.0f / direction.w);
        angle = func_0038DAB8(*(f32 *)(p + 0xC), *(f32 *)(p + 4));
        {
            s32 group = *(s32 *)p;
            s16 **groups = D_L01_001D6764;
            *(f32 *)(p + 0xC) = angle;
            item = groups[group];
        }
        for (;;) {
            goto test_item;
        next_item:
            index = *item;
            source = &D_L01_001E0EDC_00319F00[index & 0x7FFF];
            if (!source) return;
            angle = func_0038DB48(*(f32 *)(p + 0xC) - func_0038CE68(&source->position.x, &direction.x) * 6.2831855f);
            if (*(f32 *)(p + 8) != 0.0f) {
                blend = angle - *(f32 *)(p + 8) + 1.0f;
                if (angle > 2.1415927f) blend = 3.1415927f - angle;
                if (blend > 1.0f) blend = 1.0f;
                else if (blend < 0.0f) blend = 0.0f;
                *(s32 *)(p + 0x10) = func_0038DBD8(*(s32 *)(p + 0x18), *(s32 *)(p + 0x14), blend);
            } else {
                *(s32 *)(p + 0x10) = func_0038DBD8(*(s32 *)(p + 0x14), *(s32 *)(p + 0x18), func_0038D0B0(angle) * 0.5f + 0.5f);
            }
            func_L01_004B7FE8(target, p[0x10], p[0x11], p[0x12]);
            item++;
        test_item:
            if (!item) return;
            if (item[-1] < 0 && item != D_L01_001D6764[*(s32 *)p]) return;
            index = *item;
            target = &D_L01_001E0ED4_00319F00[index & 0x7FFF];
            if (!target) return;
            goto next_item;
        }
    }
    case 3:
        if (*(s32 *)(p + 0x64) != -1 && !func_00382380(&D_L01_001E29C0, *(s32 *)(p + 0x64), 0)) break;
        func_L01_00404A10(func_L01_0031A560, obj);
        return;
    }
}
/* localdecomp:end func_L01_00319F00 */

/* localdecomp:start func_L01_0031A518 */
void func_L01_0031A518(u128_t *v, s32 *w, u128_t *dv, s32 *dw, s32 *n) {
    if (*n < 70) {
        dv[*n] = *v;
        dw[*n] = *w;
        (*n)++;
    }
}
/* localdecomp:end func_L01_0031A518 */

/* localdecomp:start func_L01_0031A560 */
#include "vu0.h"
extern s16 **D_L01_001D6764;
extern u8 *D_L01_001E0EDC;
typedef struct { u128_t sphere; u128_t other; } Bound_0031A560;
extern Bound_0031A560 *D_L01_001E0ED4;
extern vu0_v4 D_L01_001E29C0;
__asm__(".extern D_L01_001D6764, 16");
__asm__(".extern D_L01_001E0EDC, 16");
__asm__(".extern D_L01_001E0ED4, 4");
void func_L01_0031A560(u8 *self) {
    extern void func_L01_0031A518_0031A560(u128_t *, s32 *, u128_t *, s32 *, s32 *);
    extern s32 func_0038DC20(void *, f32);
    extern void func_0038D000(void *, void *, void *);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern f32 func_0038CE68(void *, void *);
    extern s32 func_L01_00447470_0031A560(s32, s32, f32);
    extern void func_L01_00451A68(s32, void *, void *, f32, f32);
    u128_t positions[70];
    s32 colors[70];
    vu0_v4 sphere, position, offset, temp, direction, temp2;
    s32 count;
    s32 color;
    u8 *p = *(u8 **)(self + 0x68);
    s16 *it;
    u8 *matrix;
    s32 index;
    s32 first;
    f32 dot;
    first = *(s32 *)p;
    count = 0;
    it = D_L01_001D6764[first];
    while (it && (it[-1] >= 0 || it == D_L01_001D6764[*(s32 *)p])) {
        index = *(u16 *)it & 0x7FFF;
        matrix = D_L01_001E0EDC + index * 64;
        if (!matrix) break;
        *(u128_t *)&sphere = *(u128_t *)((s32)D_L01_001E0ED4 + (index << 5));
        sphere.w += *(f32 *)(p + 0x4C);
        if (func_0038DC20(&sphere, *(f32 *)(p + 0x60)) >= 0) {
            *(u128_t *)&position = *(u128_t *)(matrix + 0x30);
            *(u128_t *)&temp = 0;
            temp.x = *(f32 *)(p + 0x50);
            temp.y = *(f32 *)(p + 0x54);
            temp.z = *(f32 *)(p + 0x58);
            *(u128_t *)&offset = *(u128_t *)&temp;
            func_0038D000(&offset, &offset, matrix);
            vec_add_ab(&position, &position, &offset);
            if (*(s32 *)(p + 0x6C)) {
                func_L01_0031A518_0031A560((u128_t *)&position, (s32 *)(p + 0x30), positions, colors, &count);
            } else {
                vec_sub_ba(&temp, &D_L01_001E29C0, &position);
                func_0038CF68((f32 *)&temp, (f32 *)&temp, 1.0f);
                *(u128_t *)&temp2 = 0;
                temp2.x = *(f32 *)(p + 0x40);
                temp2.y = *(f32 *)(p + 0x44);
                temp2.z = *(f32 *)(p + 0x48);
                *(u128_t *)&direction = *(u128_t *)&temp2;
                func_0038D000(&direction, &direction, matrix);
                func_0038CF68((f32 *)&direction, (f32 *)&direction, 1.0f);
                dot = func_0038CE68(&temp, &direction);
                if (*(f32 *)(p + 0x3C) < dot) {
                    dot = dot * 0.5f + 0.5f;
                    if (*(s32 *)(p + 0x38)) dot *= dot;
                    color = func_L01_00447470_0031A560(*(s32 *)(p + 0x34), *(s32 *)(p + 0x30), dot);
                    func_L01_0031A518_0031A560((u128_t *)&position, &color, positions, colors, &count);
                }
            }
        }
        it++;
    }
    func_L01_00451A68(count, positions, colors, *(f32 *)(p + 0x4C), *(f32 *)(p + 0x5C));
}
/* localdecomp:end func_L01_0031A560 */

/* localdecomp:start func_L01_0031A7D8 */
extern u8 func_L01_0031A820_0031A7D8[];
extern void func_L01_00404A10_0031A7D8(void *a0, u8 *a1);
void func_L01_0031A7D8(u8 *a0) {
    if (a0[32] == 0) {
        a0[32] = 1;
        *(f32 *)(a0 + 192) = 1.0f;
        *(f32 *)(a0 + 212) = 1.0f;
        *(f32 *)(a0 + 232) = 1.0f;
    }
    func_L01_00404A10_0031A7D8(func_L01_0031A820_0031A7D8, a0);
}
/* localdecomp:end func_L01_0031A7D8 */

/* localdecomp:start func_L01_0031A820 */
#include "vu0.h"
typedef struct {
    vu0_v4 vert[4];
    u32 color[4];
    f32 uv[4][2];
    unsigned long zero, texture, prim, flags;
} Packet_0031A820;
extern vu0_v4 D_L01_002AD250[];
typedef struct { s16 a, b; } Index_0031A820;
extern Index_0031A820 D_L01_002AC8E0[][4];
extern vu0_v4 D_L01_001E29C0;
extern vu0_v4 D_L01_002ACF30[];
extern vu0_v4 D_L01_002AC2A0[];
extern f32 D_L01_002ACC00[][2];
extern f32 D_L01_002ACC04[][2];
void func_L01_0031A820(u8 *obj) {
    extern long func_00389598(s32);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_0038D028(void *, void *, void *);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern void func_0038D000(void *, void *, void *);
    extern void func_0038CE68_0031A820(void *, void *);
    extern void func_003D2DA0(S_003190A8 *, f32 *, s32);
    Packet_0031A820 packet;
    vu0_v4 mat[4];
    vu0_v4 dir, pos;
    vu0_v4 *m;
    s32 i,j;
    s32 *vars=*(s32 **)(obj+0x68);
    packet.texture=func_00389598(5);
    packet.prim=0xFF9000000260;
    packet.flags=0x8000000048;
    *(vu0_q *)&mat[0]=*(vu0_q *)(obj+0xC0);
    *(vu0_q *)&mat[1]=*(vu0_q *)(obj+0xD0);
    *(vu0_q *)&mat[2]=*(vu0_q *)(obj+0xE0);
    mat[3].x=*(f32 *)(obj+0x10);
    mat[3].y=*(f32 *)(obj+0x14);
    mat[3].z=*(f32 *)(obj+0x18);
    packet.zero=0;
    mat[3].w=1.0f;
    packet.color[0]=packet.color[1]=packet.color[2]=packet.color[3]=(*vars<<24)|0xFF0000;
    m=mat;
    for(i=0;i<50;i++) {
        func_0038CE20((f32 *)&pos,(f32 *)&D_L01_002AD250[i],1.0f);
        func_0038D028(&pos,&pos,mat);
        vec_sub_ab(&dir,&pos,&D_L01_001E29C0);
        func_0038CF68((f32 *)&dir,(f32 *)&dir,1.0f);
        func_0038D000(&pos,&D_L01_002ACF30[i],m);
        func_0038CE68_0031A820(&dir,&pos);
        for(j=0;j<4;j++) {
            s32 a=D_L01_002AC8E0[i][j].a;
            s32 b=D_L01_002AC8E0[i][j].b;
            vu0_v4 *v=&D_L01_002AC2A0[a];
            func_0038CE20((f32 *)&packet.vert[j],(f32 *)v,1.0f);
            packet.uv[j][0]=D_L01_002ACC00[b][0];
            packet.uv[j][1]=D_L01_002ACC04[b][0];
            if(v->z==-0.002112f) packet.color[j]=0xFF0000;
        }
        func_003D2DA0((S_003190A8 *)&packet,(f32 *)mat,0);
    }
}
/* localdecomp:end func_L01_0031A820 */

/* localdecomp:start func_L01_0031AAA8 */
extern u8 func_L01_0031AAF0_0031AAA8[];
extern void func_L01_00404A10_0031AAA8(void *a0, u8 *a1);
void func_L01_0031AAA8(u8 *a0) {
    if (a0[32] == 0) {
        a0[32] = 1;
        *(f32 *)(a0 + 192) = 1.0f;
        *(f32 *)(a0 + 212) = 1.0f;
        *(f32 *)(a0 + 232) = 1.0f;
    }
    func_L01_00404A10_0031AAA8(func_L01_0031AAF0_0031AAA8, a0);
}
/* localdecomp:end func_L01_0031AAA8 */

/* localdecomp:start func_L01_0031AAF0 */
#include "vu0.h"
typedef struct {
    vu0_v4 vert[4];
    u32 color[4];
    f32 uv[4][2];
    unsigned long zero, texture, prim, flags;
} Packet_0031AAF0;
extern vu0_v4 D_L01_002AE520[];
typedef struct { s16 a, b; } Index_0031AAF0;
extern Index_0031AAF0 D_L01_002ADBB0[][4];
extern vu0_v4 D_L01_001E29C0;
extern vu0_v4 D_L01_002AE200[];
extern vu0_v4 D_L01_002AD570[];
extern f32 D_L01_002ADED0[][2];
extern f32 D_L01_002ADED4[][2];
void func_L01_0031AAF0(u8 *obj) {
    extern long func_00389598(s32);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_0038D028(void *, void *, void *);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern void func_0038D000(void *, void *, void *);
    extern void func_0038CE68_0031AAF0(void *, void *);
    extern void func_003D2DA0(S_003190A8 *, f32 *, s32);
    Packet_0031AAF0 packet;
    vu0_v4 mat[4];
    vu0_v4 dir, pos;
    vu0_v4 *m;
    s32 i,j;
    s32 *vars=*(s32 **)(obj+0x68);
    packet.texture=func_00389598(5);
    packet.prim=0xFF9000000260;
    packet.flags=0x8000000048;
    *(vu0_q *)&mat[0]=*(vu0_q *)(obj+0xC0);
    *(vu0_q *)&mat[1]=*(vu0_q *)(obj+0xD0);
    *(vu0_q *)&mat[2]=*(vu0_q *)(obj+0xE0);
    mat[3].x=*(f32 *)(obj+0x10);
    mat[3].y=*(f32 *)(obj+0x14);
    mat[3].z=*(f32 *)(obj+0x18);
    packet.zero=0;
    mat[3].w=1.0f;
    packet.color[0]=packet.color[1]=packet.color[2]=packet.color[3]=(*vars<<24)|0xFF0000;
    m=mat;
    for(i=0;i<50;i++) {
        func_0038CE20((f32 *)&pos,(f32 *)&D_L01_002AE520[i],1.0f);
        func_0038D028(&pos,&pos,mat);
        vec_sub_ab(&dir,&pos,&D_L01_001E29C0);
        func_0038CF68((f32 *)&dir,(f32 *)&dir,1.0f);
        func_0038D000(&pos,&D_L01_002AE200[i],m);
        func_0038CE68_0031AAF0(&dir,&pos);
        for(j=0;j<4;j++) {
            s32 a=D_L01_002ADBB0[i][j].a;
            s32 b=D_L01_002ADBB0[i][j].b;
            vu0_v4 *v=&D_L01_002AD570[a];
            func_0038CE20((f32 *)&packet.vert[j],(f32 *)v,1.0f);
            packet.uv[j][0]=D_L01_002ADED0[b][0];
            packet.uv[j][1]=D_L01_002ADED4[b][0];
            if(v->z==0.0014319999609142542f) packet.color[j]=0xFF0000;
        }
        func_003D2DA0((S_003190A8 *)&packet,(f32 *)mat,0);
    }
}
/* localdecomp:end func_L01_0031AAF0 */

/* localdecomp:start func_L01_0031AD78 */
typedef struct {
    f32 pos[4]; u8 pad10[8]; u8 kind, flag; u16 target; s32 pad1C; s32 active; u8 pad24[12];
} __attribute__((aligned(16))) Damage_0031AD78;
typedef struct { s32 timer; s32 color; s32 color2; f32 phase; f32 amount; u8 *owner; u8 *source; s32 delay; } Acid_0031AD78;
extern G_00318408 D_001A4BE0;
extern E_31ABE0 D_L01_00274580[];
extern f32 func_0038DAB8(f32, f32);
extern f32 *func_00382348(u8 *);
extern void func_0038CE20(f32 *, f32 *, f32);
extern void func_0038CF68(f32 *, f32 *, f32);
extern s32 func_0038CAD0(void *);
extern void func_L01_0031AFB8_0031AD78(u8 *);
extern f32 func_0038D098(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_L01_0043B9E8(u8 *, s32, s32, s32);
extern void func_L01_00404A10_0031AD78(void *, u8 *);
extern u8 func_L01_0031B4F8_0031AD78[];
void func_L01_0031AD78(u8 *m) {
    f32 direction[4] __attribute__((aligned(16)));
    Damage_0031AD78 damage;
    s32 i;
    Acid_0031AD78 *a;
    u8 *obj;
    f32 *health;
    s32 dead, color;
    *(u128_t *)(m + 0x10) = *(u128_t *)&D_001A4BE0;
    for (i = 0; i < 30; i++) {
        if (!D_L01_00274580[i].id) continue;
        a = (Acid_0031AD78 *)&D_L01_00274580[i];
        dead = 1;
        a->phase = func_0038DAB8(a->phase, 0.25132742524147034f);
        obj = a->owner;
        if (*(s8 *)(obj + 0x20) < 0) dead = 1; else dead = 0;
        if (*(s32 *)(obj + 0x98) == 0) dead = 1;
        health = func_00382348(obj);
        if (health) {
            *health -= a->amount;
            if (*health <= 0.0f) {
                func_0038CE20(direction, (f32 *)(a->owner + 0xC0), -1.0f);
                func_0038CF68(damage.pos, damage.pos, 0.002f);
                {
                    u8 *src = a->source;
                    *(u8 **)(m + 0xB8) = src;
                    func_L01_00446760(damage.pos, src, 0x1010000, direction, 0.001f);
                }
                *(u128_t *)damage.pos = *(u128_t *)direction;
                damage.pos[3] = 5627.9248046875f;
                damage.kind = 5;
                damage.active = 1;
                damage.flag = 1;
                damage.target = *(u16 *)(a->owner + 0xAA);
                func_L01_00446978(a->owner, &damage);
                dead = 1;
            }
        } else dead = 1;
        if (func_0038CAD0(a)) dead = 1;
        if (dead) {
            func_L01_0031AFB8_0031AD78((u8 *)a);
            a->owner = 0;
        } else if (a->delay == 0) {
            color = func_0038DBD8(a->color, a->color2, (func_0038D098(a->phase) + 1.0f) * 0.5f);
            func_L01_0043B9E8(a->owner, color & 255, (color >> 8) & 255, (color >> 16) & 255);
        } else {
            a->delay--;
        }
    }
    func_L01_00404A10_0031AD78(func_L01_0031B4F8_0031AD78, m);
}
/* localdecomp:end func_L01_0031AD78 */

/* localdecomp:start func_L01_0031AFB8 */
extern void func_L01_0043B9E8(u8 *, s32, s32, s32);

void func_L01_0031AFB8(u8 *s) {
    u8 *m;
    u8 *q;

    func_L01_0043B9E8(*(u8 **)(s + 20), s[4], s[5], s[6]);
    m = *(u8 **)(s + 20);
    if (*(u16 *)(m + 52) & 0x20) {
        q = *(u8 **)(*(u8 **)(m + 104) + 16);
        if (q != 0 && *(s16 *)q != 0) {
            q[4] = s[4];
            q[5] = *(s32 *)(s + 4) >> 8;
            q[6] = *(s32 *)(s + 4) >> 16;
        }
    }
}
/* localdecomp:end func_L01_0031AFB8 */

/* localdecomp:start func_L01_0031B038 */
extern E_31ABE0 D_L01_00274580[];
s32 func_L01_0031B038(s32 a0) {
    s32 r = -1;
    s32 i;
    for (i = 0; i < 30; i++) {
        if (D_L01_00274580[i].id == a0) {
            r = i;
            break;
        }
    }
    return r;
}
/* localdecomp:end func_L01_0031B038 */

/* localdecomp:start func_L01_0031B090 */
typedef struct { u8 active, level; u8 pad2[0x46]; s16 replacement; u8 pad4A[0xA6]; } Weapon_0031B090;
typedef struct { s32 timer, color, amount, zero; f32 speed; u8 *owner; s32 arg, active; } Entry_0031B090;
typedef struct { f32 per_second; s32 seconds; u8 pad8[8]; } AcidRow_0031B090;
extern Weapon_0031B090 D_L01_002C5600[];
extern u8 D_00142A60[];
extern u8 D_001425C0[];
extern AcidRow_0031B090 D_L01_00274940_0031B090[][204];
extern f32 *func_00382348(u8 *);
extern s32 func_L01_0031B038(s32);
extern E_31ABE0 D_L01_00274580[];
extern void func_003C6FB0(u8 *, s32 *, s32 *, s32 *);

/* the item (through the D_001425C0 map) is owned and at level 2 */
static __inline__ u8 isV2_0031B090(s32 n) {
    if (D_L01_002C5600[D_001425C0[n]].active) {
        if (D_L01_002C5600[D_001425C0[n]].level == 2) return 1;
        return 0;
    }
    return 0;
}
/* the item (through the D_001425C0 map) is owned and at level 3; the u8 flag gives retail's andi */
static __inline__ u8 isV3_0031B090(s32 n) {
    u8 v3;
    return v3 = D_L01_002C5600[D_001425C0[n]].active && D_L01_002C5600[D_001425C0[n]].level == 3;
}
s32 func_L01_0031B090(u8 *m, s32 weapon, s32 arg) {
    s32 result = 1;
    s32 mode;
    s32 effective = ((Weapon_0031B090 *)(weapon * 240 + (u8 *)D_L01_002C5600))->replacement;
    unsigned long flags;
    f32 *health;
    s32 i;
    s32 r, g, b;
    Entry_0031B090 *entry;
    if (effective == 0) effective = weapon;
    flags = D_00142A60[effective];
    if (((flags >> 3) & 1) == 0) return 1;
    mode = 0;
    if (isV2_0031B090(effective) || isV3_0031B090(effective)) mode = 1;
    if ((*(u8 **)(m + 0x24))[0x46] != 5) return 1;
    if ((*(u16 *)(m + 0x34) & 0x1000) == 0) return 1;
    if (*(s8 *)(m + 0x20) < 0) return 1;
    if (*(s32 *)(m + 0x98) == 0) return 1;
    health = func_00382348(m);
    if (health == 0) return 1;
    if (*health <= 0.0f) return 1;
    if (func_L01_0031B038((s32)m) != -1) return 1;
    for (i = 0; i < 30; i++) {
        if (D_L01_00274580[i].id == 0) {
            u8 *q;
            s32 got = 0;
            entry = (Entry_0031B090 *)&D_L01_00274580[i];
            entry->owner = m;
            entry->timer = D_L01_00274940_0031B090[mode][weapon].seconds * 50;
            entry->speed = D_L01_00274940_0031B090[mode][weapon].per_second * 0.01666667f;
            if (*(u16 *)(m + 0x34) & 0x20) {
                q = *(u8 **)(*(u8 **)(m + 0x68) + 0x10);
                if (q != 0 && *(s16 *)q != 0) {
                    r = q[4]; g = q[5]; b = q[6];
                    got = 1;
                }
            }
            if (!got) func_003C6FB0(entry->owner, &r, &g, &b);
            entry->color = (b << 16) + (g << 8) + r;
            entry->amount = 0x8000;
            entry->arg = arg;
            entry->zero = 0;
            entry->active = 1;
            result = 0;
            break;
        }
    }
    return result;
}
/* localdecomp:end func_L01_0031B090 */

/* localdecomp:start func_L01_0031B358 */
__asm__(".extern D_L01_001DC7F8, 4");
extern s32 D_L01_001DC7F8;
extern u8 *func_003C24B0(s32, s32);

u8 *func_L01_0031B358(void)
{
    u8 *p = func_003C24B0(0xD04, 0x80);

    if (p != 0) {
        s32 v = 0xFF;

        D_L01_001DC7F8 = (s32)p;
        p[0x20] = 1;
        *(u16 *)(p + 0x32) = v;
        p[0x30] = v;
    }
    return p;
}
/* localdecomp:end func_L01_0031B358 */

/* localdecomp:start func_L01_0031B3A0 */
typedef struct {
    f32 per_second; /* damage a second */
    s32 seconds;    /* how long it lasts */
    u8 pad8[8];
} AcidRow_0031B3A0;

__asm__(".extern D_L01_001DC7F8, 4");
__asm__(".extern D_L01_001DC800, 8");
__asm__(".extern D_L01_001DC810, 8");
__asm__(".extern D_L01_001DC818, 8");
extern s32 D_L01_001DC7F8;
extern u8 D_L01_001DC800[8];
extern u8 D_L01_001DC810[8];
extern u8 D_L01_001DC818[8];
extern E_31ABE0 D_L01_00274580[];
/* the per-item tables: bank 0, then bank 1 (the gun at V3 or V4) */
extern AcidRow_0031B3A0 D_L01_00274940[][204];
extern u8 *D_L01_001E1778;
extern u8 *D_L01_001E177C;
extern u8 *D_L01_001E1780;
extern s16 D_L01_001E1784;
extern s32 D_L01_001E1788;
extern f32 D_L01_001E178C;
extern u8 *func_L01_0031B358(void);

/* acid_mod_tables_init: at the level start, empties the acid slots and fills the acid mod's
   per-item tables (damage per second, seconds) in two banks; only the Plasma Coil (0x10,
   0xA0), Lava Gun (0x11, 0xA1) and Bouncer (0x13, 0xA6) have numbers. */
void func_L01_0031B3A0(void)
{
    s32 i;

    /* the 30 slots: none has a target */
    for (i = 0; i < 30; i++) {
        D_L01_00274580[i].id = 0;
    }
    D_L01_001DC7F8 = 0;
    /* its moby (class 0xD04), which D_L01_001DC7F8 keeps; called with a 0 it ignores */
    ((u8 *(*)(s32))func_L01_0031B358)(0);
    /* the acid's look (0x1E1778-0x1E178C): three tables, a count of 3, 30 (the slot count
       the loop leaves in i) and 0.96 */
    D_L01_001E1784 = 3;
    D_L01_001E1788 = i;
    D_L01_001E178C = 0.96f;
    D_L01_001E1778 = D_L01_001DC800;
    D_L01_001E177C = D_L01_001DC810;
    D_L01_001E1780 = D_L01_001DC818;
    for (i = 0; i < 204; i++) {
        D_L01_00274940[0][i].per_second = 0;
        D_L01_00274940[0][i].seconds = 0;
        D_L01_00274940[1][i].per_second = 0;
        D_L01_00274940[1][i].seconds = 0;
    }
    /* bank 0: the Lava Gun (0x11, 0xA1), Bouncer (0x13, 0xA6) and Plasma Coil (0x10, 0xA0),
       each 2 a second for 4 s */
    D_L01_00274940[0][0x11].per_second = 2.0f;
    D_L01_00274940[0][0x11].seconds = 4;
    D_L01_00274940[0][0xA1].per_second = 2.0f;
    D_L01_00274940[0][0xA1].seconds = 4;
    D_L01_00274940[0][0x13].per_second = 2.0f;
    D_L01_00274940[0][0x13].seconds = 4;
    D_L01_00274940[0][0xA6].per_second = 2.0f;
    D_L01_00274940[0][0xA6].seconds = 4;
    D_L01_00274940[0][0x10].per_second = 2.0f;
    D_L01_00274940[0][0x10].seconds = 4;
    D_L01_00274940[0][0xA0].per_second = 2.0f;
    D_L01_00274940[0][0xA0].seconds = 4;
    /* bank 1: the Lava Gun and Bouncer 3 a second for 6 s, the Plasma Coil 5 for 4 s */
    D_L01_00274940[1][0x11].per_second = 3.0f;
    D_L01_00274940[1][0x11].seconds = 6;
    D_L01_00274940[1][0xA1].per_second = 3.0f;
    D_L01_00274940[1][0xA1].seconds = 6;
    D_L01_00274940[1][0x13].per_second = 3.0f;
    D_L01_00274940[1][0x13].seconds = 6;
    D_L01_00274940[1][0xA6].per_second = 3.0f;
    D_L01_00274940[1][0xA6].seconds = 6;
    D_L01_00274940[1][0x10].per_second = 5.0f;
    D_L01_00274940[1][0x10].seconds = 4;
    D_L01_00274940[1][0xA0].per_second = 5.0f;
    D_L01_00274940[1][0xA0].seconds = 4;
}
/* localdecomp:end func_L01_0031B3A0 */

/* localdecomp:start func_L01_0031B4F8 */
/* localdecomp:start func_L01_0031B4F8 */
#include "vu0.h"
typedef struct { u8 c[8]; } Colors_0031B4F8;
extern u8 D_L01_001DC820[];
extern void func_L01_004511C0(void *, void *, s32);
extern void func_L01_0040E3C0(void *, void *, f32);
extern f32 func_L01_004439C0(f32, f32);
extern f32 func_L01_00443A78(void);
extern void func_L01_00443E10(void *, f32, f32, f32);
extern s32 func_L01_00443978(s32, s32);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern int func_13D3E0(void);
typedef struct { u8 pad[20]; f32 *owner; u8 pad2[8]; } Acid_0031B4F8;
extern E_31ABE0 D_L01_00274580[];

void func_L01_0031B4F8(void) {
    s32 i;
    for (i = 0; i < 30; i++) {
        if (D_L01_00274580[i].id != 0) {
            Acid_0031B4F8 *e = (Acid_0031B4F8 *)&D_L01_00274580[i];
            vu0_v4 pos;
            vu0_v4 p;
            vu0_v4 vel;
            s32 j;
            f32 *o;
            func_L01_004511C0((u8 *)e->owner + 0x10, &pos, 1);
            func_L01_0040E3C0(&pos, &pos, e->owner[3] * 0.00097649999f * 0.8f);
            o = e->owner;
            pos.x += o[0] * 0.00097649999f;
            pos.y += o[1] * 0.00097649999f;
            pos.z += o[2] * 0.00097649999f;
            for (j = 0; j < 3; j++) {
                f32 s, a, b;
                s32 n;
                u8 *r;
                Colors_0031B4F8 cols;
                qzero(&vel);
                vel.z = func_L01_004439C0(0.0200000014f, 0.030000001f);
                s = e->owner[3] * 0.00097649999f * func_L01_004439C0(0.5f, 0.75f);
                a = func_L01_00443A78();
                b = func_L01_00443A78();
                func_L01_00443E10(&p, s, a, b);
                o = e->owner;
                p.x += o[0] * 0.00097649999f;
                p.y += o[1] * 0.00097649999f;
                p.z += o[2] * 0.00097649999f;
                n = func_L01_00443978(1, 5);
                r = func_L01_004669B0(&p, 0.0f, 1.0f, 1.01f, func_L01_004439C0(0.25f, 1.0f) * 210000.0f, n, &vel, 0x802040, 1);
                cols = *(Colors_0031B4F8 *)D_L01_001DC820;
                if (r != 0) {
                    u8 *q = r + 0x20;
                    s32 k = func_13D3E0() % 2;
                    u8 c = cols.c[k * 4];
                    *(s16 *)(r + 0xA) = 0x1D;
                    r[3] = c;
                    r[9] = 0x44;
                    *(f32 *)(q + 0x1C) = 4.0f;
                    *(s32 *)(q + 4) = 3;
                    q[0xA] = func_L01_00443978(0x40, 0x80);
                    q[0xB] = r[0xA];
                }
            }
        }
    }
}
/* localdecomp:end func_L01_0031B4F8 */
/* localdecomp:end func_L01_0031B4F8 */

/* localdecomp:start func_L01_0031B810 */
#include "vu0.h"
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
extern u8 *D_L01_001EAA18[];
typedef struct { u8 pad0[0x18]; u8 *object; u8 pad1C[4]; vu0_v4 position; } Hit_0031B810;
extern Hit_0031B810 D_L01_001EAA00;
void func_L01_0031B810(u8 *obj) {
    extern f32 func_00382538(void);
    extern void func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern f32 func_0038CF38(void *, void *);
    extern void func_L01_00446760(void *, void *, s32, void *, f32);
    extern void func_L01_004CB320(void);
    extern void func_L01_004CB358(void);
    extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
    extern void func_L01_0031BC78(u8 *);
    extern void func_L01_00404A10_0031B810(void (*)(u8 *), u8 *);
    extern s32 func_L01_00456250(void *);
    extern void func_L01_0031C100(void *, s32);
    extern void func_L01_00456230(void *, s32);
    extern void func_003C2880(u8 *);
    vu0_v4 old, velocity;
    u8 info[0x30];
    vu0_v4 back, acceleration;
    u8 *state = *(u8 **)(obj + 0x68);
    f32 power = *(f32 *)(state + 0x3C);
    vu0_v4 *point;
    s32 hit;
    s32 rotation;
    u8 *owner;
    *(f32 *)(state + 0x38) += 1.0f;
    if (*(f32 *)(state + 0x38) > 2.0f) old = *(vu0_v4 *)(state + 0x10);
    else old = *(vu0_v4 *)state;
    rotation = (s32)func_00382538();
    func_L01_0046A610(state + 0x10, D_L01_001D66B0, 3, 96, 0x406080, rotation, 168000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    if (*(f32 *)(state + 0x38) < 50.0f) {
        *(f32 *)(state + 0x34) += *(f32 *)(state + 0x44);
        func_0038CF68((f32 *)(state + 0x10), (f32 *)(state + 0x20), *(f32 *)(state + 0x34));
        func_0038CF68((f32 *)&velocity, (f32 *)(state + 0x20), 0.08000000566244125f);
        func_L01_00446760(info, obj, 0x10001, &velocity, power);
        *(u16 *)(info + 0x1A) = *(u16 *)(obj + 0xAA);
        vec_add_ba(state + 0x10, state, state + 0x10);
        func_0038CF68((f32 *)&back, (f32 *)(state + 0x20), -*(f32 *)(state + 0x44));
        vec_add_ab(&back, &back, state + 0x10);
        owner = *(u8 **)(obj + 0xB8);
        func_L01_004CB320();
        hit = func_003D3CB0(state + 0x10, &old, 16, owner, info);
        if (hit) {
            u8 *contact = D_L01_001EAA18[0];
            if (contact && *(s16 *)(contact + 0xAA) == 0x186D && contact[0x20] != 2 && contact[0x20] != 5) contact[0x20] = 4;
        }
        func_L01_004CB358();
        if (hit) {
            Hit_0031B810 *collision = &D_L01_001EAA00;
            if (collision->object == *(void **)(obj + 0xB8)) goto first_continue;
            {
                point = &collision->position;
                *(vu0_q *)(state + 0x10) = *(vu0_q *)point;
                if (!func_L01_00456250(obj)) {
                    func_L01_0031C100(point, 20);
                    func_L01_00456230(obj, 1);
                }
                func_003C2880(obj);
                return;
            }
        }
    first_continue:
        func_L01_00404A10_0031B810(func_L01_0031BC78, obj);
    } else if (*(f32 *)(state + 0x38) >= 50.0f && *(f32 *)(state + 0x38) < 180.0f) {
        if (*(f32 *)(state + 0x44) < func_0038CF38(state, state + 0x10)) {
            *(f32 *)(state + 0x34) += *(f32 *)(state + 0x44);
            func_0038CF68((f32 *)(state + 0x10), (f32 *)(state + 0x20), *(f32 *)(state + 0x34));
            func_0038CF68((f32 *)&velocity, (f32 *)(state + 0x20), 0.08000000566244125f);
            func_L01_00446760(info, obj, 0x10001, &velocity, power);
            *(u16 *)(info + 0x1A) = *(u16 *)(obj + 0xAA);
            vec_add_ba(state + 0x10, state, state + 0x10);
            func_0038CF68((f32 *)&back, (f32 *)(state + 0x20), -*(f32 *)(state + 0x44));
            vec_add_ab(&back, &back, state + 0x10);
            func_L01_004CB320();
            hit = func_003D3CB0(state + 0x10, &old, 16, obj, info);
            if (hit) {
                u8 *contact = D_L01_001EAA18[0];
                if (contact && *(s16 *)(contact + 0xAA) == 0x186D && contact[0x20] != 2 && contact[0x20] != 5) contact[0x20] = 4;
            }
            func_L01_004CB358();
            {
                u8 *other;
                if (hit) {
                    Hit_0031B810 *collision = &D_L01_001EAA00;
                    other = collision->object;
                    if (other != *(u8 **)(obj + 0xB8) && (other == 0 || *(s16 *)(other + 0xAA) != 0x1625)) {
                        point = &collision->position;
                        *(vu0_q *)(state + 0x10) = *(vu0_q *)point;
                        {
                            if (!func_L01_00456250(obj)) {
                                func_L01_0031C100(point, 20);
                                func_L01_00456230(obj, 1);
                            }
                            func_003C2880(obj);
                            return;
                        }
                    }
                }
            }
            func_0038CF68((f32 *)&acceleration, (f32 *)(state + 0x20), *(f32 *)(state + 0x44));
            vec_add_ab(state, state, &acceleration);
            func_L01_00404A10_0031B810(func_L01_0031BC78, obj);
        }
    } else {
        func_L01_0031C100(state + 0x10, 20);
        func_003C2880(obj);
    }
    return;
}
/* localdecomp:end func_L01_0031B810 */

LINKER_REMNANT("asm/levels", func_L01_0031BC68);

/* localdecomp:start func_L01_0031BC78 */

extern void func_L01_0031BCA0(u8 *, u128_t *);

void func_L01_0031BC78(u8 *obj) {
    u128_t v;
    v = **(u128_t **)(obj + 104);
    func_L01_0031BCA0(obj, &v);
}
/* localdecomp:end func_L01_0031BC78 */

/* localdecomp:start func_L01_0031BCA0 */
#include "vu0.h"
typedef struct {
    vu0_v4 vertices[4];
    u32 colours[4];
    f32 uv[4][2];
    unsigned long zero;
    unsigned long texture;
    unsigned long clamp;
    unsigned long primitive;
} Quad_0031BCA0;
extern vu0_v4 D_L01_001E29C0;
extern s32 D_L01_001DC828;
extern u32 D_L01_001DC830;
extern const f32 billboardUV_0031BCA0[4][2] __asm__("D_L01_001DC838") __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DC828, 4");
__asm__(".extern D_L01_001DC830, 4");
/* Draw two textured camera-facing strips along the effect axis. */
void func_L01_0031BCA0(u8 *moby, u128_t *position) {
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern f32 func_L01_00443A18(f32, f32);
    extern long func_00389598(s32);
    extern void func_003D2DA0(S_003190A8 *, f32 *, s32);
    vu0_v4 localPosition;
    Quad_0031BCA0 quad;
    vu0_v4 endSide, startSide, direction, start, end;
    vu0_v4 vertex, offsetVertex;

    u8 *vars;
    s32 i;
    s32 j;
    /* The renderer copies the supplied quadword to its stack on entry. */
    *(u128_t *)&localPosition = *position;
    vars = *(u8 **)(moby + 0x68);
    start = *(vu0_v4 *)(vars + 0x10);
    func_0038CF68((f32 *)&end, (f32 *)(vars + 0x20), -8.0f);
    vec_add_ab(&end, &end, &start);
    vec_sub_ba(&direction, &end, &start);
    vec_sub_ab(&endSide, &end, &D_L01_001E29C0);
    vec_sub_ab(&startSide, &start, &D_L01_001E29C0);
    func_0038CE90(&endSide, &endSide, &direction);
    func_0038CF68((f32 *)&endSide, (f32 *)&endSide, func_L01_00443A18(0.1f, 0.2f) + 0.5f);
    func_0038CE90(&startSide, &startSide, &direction);
    func_0038CF68((f32 *)&startSide, (f32 *)&startSide, func_L01_00443A18(0.1f, 0.2f) + 0.5f);
    quad.texture = func_00389598(62);
    quad.clamp = 0xFF9000000260;
    quad.primitive = ((unsigned long)D_L01_001DC828 << 32) | 0x48;
    quad.zero = 0;
    quad.colours[0] = quad.colours[1] = quad.colours[2] = quad.colours[3] = D_L01_001DC830;
    for (i = 0; i < 4; i++) {
        quad.uv[i][0] = billboardUV_0031BCA0[i][0];
        quad.uv[i][1] = billboardUV_0031BCA0[i][1];
    }
    /* The VU result passes through a stack vertex before the packet store. */
    vec_sub_ba(&offsetVertex, &end, &endSide);
    vertex = offsetVertex;
    quad.vertices[0] = vertex;
    vec_add_ba(&offsetVertex, &end, &endSide);
    vertex = offsetVertex;
    quad.vertices[1] = vertex;
    vec_sub_ba(&offsetVertex, &start, &startSide);
    vertex = offsetVertex;
    quad.vertices[2] = vertex;
    vec_add_ba(&offsetVertex, &start, &startSide);
    vertex = offsetVertex;
    quad.vertices[3] = vertex;
    func_003D2DA0((S_003190A8 *)&quad, 0, 0);
    vec_sub_ba(&direction, &end, &start);

    vec_sub_ba(&endSide, &end, &D_L01_001E29C0);
    vec_sub_ab(&startSide, &start, &D_L01_001E29C0);
    func_0038CE90(&endSide, &endSide, &direction);
    func_0038CF68((f32 *)&endSide, (f32 *)&endSide, func_L01_00443A18(0.05f, 0.15f) + 0.25f);
    func_0038CE90(&startSide, &startSide, &direction);
    func_0038CF68((f32 *)&startSide, (f32 *)&startSide, func_L01_00443A18(0.05f, 0.15f) + 0.25f);
    quad.texture = func_00389598(63);
    quad.clamp = 0xFF9000000260;
    quad.primitive = ((unsigned long)D_L01_001DC828 << 32) | 0x48;
    quad.zero = 0;
    quad.colours[0] = quad.colours[1] = quad.colours[2] = quad.colours[3] = 0x60DDDDDD;
    for (j = 0; j < 4; j++) {
        quad.uv[j][0] = billboardUV_0031BCA0[j][0];
        quad.uv[j][1] = billboardUV_0031BCA0[j][1];
    }
    vec_sub_ba(&offsetVertex, &end, &endSide);
    vertex = offsetVertex;
    quad.vertices[0] = vertex;
    vec_add_ba(&offsetVertex, &end, &endSide);
    vertex = offsetVertex;
    quad.vertices[1] = vertex;
    vec_sub_ba(&offsetVertex, &start, &startSide);
    vertex = offsetVertex;
    quad.vertices[2] = vertex;
    vec_add_ab(&offsetVertex, &start, &startSide);
    vertex = offsetVertex;
    quad.vertices[3] = vertex;
    func_003D2DA0((S_003190A8 *)&quad, 0, 0);
}
/* localdecomp:end func_L01_0031BCA0 */

/* localdecomp:start func_L01_0031C100 */
void func_L01_0031C100(void *arg0, s32 arg1) {
    extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32,
        f32, f32, f32, f32,
        s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    func_L01_003303B8(arg0, 0, 5, 5, 5, 5, 10, 0,
        0.3f, 0.0f, 0.0f, 0.0f,
        0, 0, 0, 0, 0, 0, 0x10000, 0, 0x388EF7, 0x63F7,
        0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
}
/* localdecomp:end func_L01_0031C100 */
