#include "common.h"

typedef void (*fn_3C5D58)(u8 *);

typedef struct HrugisEffectCamera {
    char pad00[0x140];
    float position[4];
} HrugisEffectCamera;

typedef struct {
    f32 m[16];
} M_003CA6A8;
typedef struct {
    u8 pad0[0x1F0];
    M_003CA6A8 j[19];
    f32 a[4];
    f32 c[4];
} S_003CA6A8;

typedef struct {
    u8 p0[0x10];
    u8 f10[0x10];
    f32 f20;
    f32 f24;
    f32 f28;
    u8 p2C[0x14];
} M_003CA7E8;
typedef struct {
    u8 pad[0x1E0];
    M_003CA7E8 m[4];
    u8 pad2[0x3D0];
    f32 a[4];
    f32 b[4];
} S_003CA7E8;

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003C7568;

typedef int u128_t_003C7DF8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003C7DF8;
typedef struct { u8 pad00[0x8C]; u8 *f8C; } S_003C7DF8;

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003CA998;
typedef struct {
    u8 pad0[0xC0];
    V_003CA998 f270;
    u8 pad280[0x110 - 0xD0];
    s32 f2E8;
    u8 pad2EC[0x138 - 0x114];
    f32 f310;
} G_003CA998;
typedef struct {
    u8 pad0[0x2B0];
    u8 f2B0[0x100];
    u8 f3B0[0x6D0 - 0x3B0];
    G_003CA998 *f6D0;
    u8 pad6D4[0x6F0 - 0x6D4];
    f32 f6F0;
    f32 f6F4;
    u8 pad6F8[0x74C - 0x6F8];
    f32 f74C;
    f32 f750;
} P_003CA998;
typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x20 - 0x1C];
    u8 f20;
    u8 pad21[0x68 - 0x21];
    P_003CA998 *f68;
    u8 pad6C[0xBC - 0x6C];
    u8 fBC;
    u8 padBD[3];
    V_003CA998 fC0;
    V_003CA998 fD0;
    V_003CA998 fE0;
    f32 fF0;
    f32 fF4;
} M_003CA998;

typedef struct {u8 a[0x19E0];int f19E0;short f19E4;u8 b[0x25C0-0x19E6];u8 *f25C0;int f25C4;u8 c[0x280C-0x25C8];int f280C;} Hero;
typedef struct {int a,b,c;} Other;

typedef int Q_003C5F38 __attribute__((mode(TI)));

/* localdecomp:start func_L09_003C5E78 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003C5E78;

extern u8 *D_L09_001E009C;
extern V_003C5E78 D_L09_001DE9E0 __attribute__((section(".sdata")));
extern void func_L01_004AA7E8(void *, s32);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038D810(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_0038D000(void *, void *, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, int, int);
extern int func_00382498(int, int);
extern f32 func_L01_004395E0(void *);

void func_L09_003C5E78(u8 *m) {
    V_003C5E78 joints[4];
    f32 matrix[12] __attribute__((aligned(16)));
    V_003C5E78 point;
    u8 *v = *(u8 **)(m + 0x68);
    u8 *a;
    s32 active;

    if (*(s32 *)(v + 0x758) == -1) return;
    a = D_L09_001E009C + (*(s32 *)(v + 0x758) << 8);
    if (*(f32 *)(v + 0x30) <= 0.0f && m[0xBC] != 9) {
        *(s32 *)(a + 0x98) = 0;
        *(u16 *)(a + 0x34) = (*(u16 *)(a + 0x34) | 0x41) & 0xEFFF;
        func_L01_004AA7E8(a, 1);
    }
    func_003C2EC0(m, 14, joints);
    func_0038D810(v + 0x570, matrix);
    func_0038D5F0(a + 0xC0, m + 0xC0, matrix);
    func_0038D000(&point, &D_L09_001DE9E0, a + 0xC0);
    vec_add_ab(a + 0x10, &joints[3], &point);
    active = (a[0x20] == 7 || a[0x20] == 8);
    if (a[0x20] != 6 && *(u16 *)(a + 0x96) > 17 && *(s16 *)(v + 0x78E) >= 2) {
        if (*(s16 *)(v + 0x78E) >= 4) {
            func_003C3A10(a, 8, 0, 2);
            func_L01_004450F0(a, 8, -1);
        } else {
            func_003C3A10(a, 7, 0, 2);
            func_L01_004450F0(a, 7, -1);
        }
        *(s16 *)(v + 0x78E) = 0;
        active = 1;
    }
    if (!active && v[0x7AE] && a[0x20] != 6) {
        func_003C3A10(a, 6, 0, 2);
        func_L01_004450F0(a, 6, -1);
    }
    if (!active && v[0x7AF] && *(f32 *)(*(u8 **)(v + 0x6D0) + 0x138) > 0.0400000028f &&
        (*(unsigned long *)(v + 0x7A8) & 0xF00000000000000UL)) {
        func_003C3A10(a, 3, 0, 2);
        active = 1;
        func_L01_004450F0(a, 3, -1);
    }
    if (!active && *(f32 *)(*(u8 **)(v + 0x6D0) + 0xD8) > 0.0244346112f) {
        func_003C3A10(a, 4, 0, 5);
        active = 1;
        func_L01_004450F0(a, 4, -1);
    }
    if (!active && *(f32 *)(*(u8 **)(v + 0x6D0) + 0xD8) < -0.0244346112f) {
        func_003C3A10(a, 5, 0, 5);
        active = 1;
        func_L01_004450F0(a, 5, -1);
    }
    if (!active && a[0x20] != 9 && *(s16 *)(*(u8 **)(v + 0x6D0) + 0x12A) >= 13) {
        func_003C3A10(a, 9, 0, 2);
        func_L01_004450F0(a, 9, -1);
    }
    v[0x7AE] = 0;
    switch (a[0x20]) {
    case 1:
        if (*(u16 *)(a + 0x96) > (*(s16 *)(v + 0x7AC) * 5 + 2) / 6) {
            func_003C3A10(a, 2, 0, 8);
            *(s16 *)(v + 0x7AC) = func_00382498(170, 300);
            func_L01_004450F0(a, 2, -1);
        }
        break;
    case 2:
        if (*(u16 *)(a + 0x96) > (*(s16 *)(v + 0x7AC) * 5 + 2) / 6) {
            func_003C3A10(a, 1, 0, 8);
            *(s16 *)(v + 0x7AC) = func_00382498(150, 300);
            func_L01_004450F0(a, 1, -1);
        }
        break;
    case 6:
        *(f32 *)(a + 0x48) = 1.5f;
        if (a[0x60] & 2) {
            *(f32 *)(a + 0x48) = 1.0f;
            func_003C3A10(a, 1, 0, 8);
            func_L01_004450F0(a, 1, -1);
        }
        break;
    case 9:
        if (*(s16 *)(*(u8 **)(v + 0x6D0) + 0x128)) {
            if (func_L01_004395E0(a) >= 4.0f) *(f32 *)(a + 0x48) = 0.0f;
            else *(f32 *)(a + 0x48) = 0.15f;
        } else {
            *(f32 *)(a + 0x48) = 1.0f;
        }
    case 7:
    case 8:
        if (a[0x60] & 2) {
            func_003C3A10(a, 1, 0, 8);
            func_L01_004450F0(a, 1, -1);
        }
        break;
    case 3:
    case 4:
    case 5:
        if (*(u16 *)(a + 0x96) > 25) {
            func_003C3A10(a, 1, 0, 8);
            func_L01_004450F0(a, 1, -1);
        }
        break;
    }
    ++*(u16 *)(a + 0x96);
}
/* localdecomp:end func_L09_003C5E78 */

/* localdecomp:start func_L09_003C6388 */
/* functional: high. Rewritten from the PAL assembly (NTSC draft differs: frame counter % 37, cooldown 8, scale 0.6f, other globals/callees); VU0 xyz subs as plain float ops. Compiles at level 09, same stack (0xA0); diffs are scheduling. Switch-free; D_001A4CC0+0x24E4 is the game-mode word the draft names as .state. */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003C6388;
extern s32 D_L09_001DFBC0;
extern s32 D_001D545C;
extern f32 D_L09_001DA9F0;
extern u8 D_0014275B[];
extern f32 D_L09_002F1D50[];
extern V4_003C6388 D_001A4CC0;
extern void func_003C2F58(void *, s32, void *);
extern u8 *func_L01_004E9980(void *, f32, f32, f32, f32, s32, s32);
extern f32 func_L01_0040E570(void *, void *);
extern void func_0038CB00(void *);
extern f32 *func_00382348(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038D098(f32);
extern s32 func_00382498(s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L01_0041A4F0(void);
extern void func_003A52A0(s32, s32, void *);
extern u8 *func_L09_003DF890(void *, void *, void *, s32, f32);
extern f32 func_L01_00448728(void *, f32, void *, f32, f32, f32, s32);
extern void func_0038D750(void *, s32, f32);

void func_L09_003C6388(u8 *m) {
    V4_003C6388 temp, direction, origin, target;
    V4_003C6388 *po;
    u8 *p = *(u8 **)(m + 0x68);
    u8 *a, *b;
    f32 *extra, *extra2;
    f32 yaw, accel, speed, limit, shot, turn, da, db;

    if (*(s32 *)(p + 0x758) == -1) {
        return;
    }
    if (D_L09_001DFBC0 % 37 == 0) {
        temp = D_001A4CC0;
        func_003C2F58(m, *(s16 *)(p + 0x762) ? 18 : 17, &origin);
        po = &origin;
        D_001A4CC0 = origin;
        if (*(s32 *)((u8 *)&D_001A4CC0 + 0x24E4) == 49) {
            a = func_L01_004E9980(&target, 18.0f, *(f32 *)(m + 0xF8), 2.3561945f, 0.5f, 5, 1);
            b = func_L01_004E9980(&target, 30.0f, *(f32 *)(p + 0x724), 2.3561945f, 0.5f, 5, 1);
            if (a == 0) {
                *(u8 **)(p + 0x75C) = b;
            } else if (b == 0) {
                *(u8 **)(p + 0x75C) = a;
            } else {
                /* FAKEMATCH: do { } while (0) group; the group's loop notes make flow count these two reads of po at loop depth 2
                   (8 refs), so global alloc gives po $s3 before m, as retail; rac2 precedent for the
                   same effect: src/game/0034CEA0-menu-g8.c (do { } while (0) so a register's refs
                   count deeper) */
                do {
                    db = func_L01_0040E570(po, b + 0x10);
                    da = func_L01_0040E570(po, a + 0x10);
                } while (0);
                if (da < db) {
                    *(u8 **)(p + 0x75C) = a;
                } else {
                    *(u8 **)(p + 0x75C) = b;
                }
            }
        } else {
            *(u8 **)(p + 0x75C) = func_L01_004E9980(&target, 30.0f, *(f32 *)(p + 0x724), 2.3561945f, 0.5f, 5, 1);
        }
        D_001A4CC0 = temp;
    }
    func_0038CB00(p + 0x716);
    if (*(u8 **)(p + 0x75C) != 0) {
        u8 *o = *(u8 **)(p + 0x75C);
        vec_sub_ab(&temp, o + 0x10, m + 0x10);
        extra = func_00382348(*(u8 **)(p + 0x75C));
        if (extra != 0) {
            temp.z += extra[4];
        }
        yaw = func_0038D160(temp.x, temp.y);
        if (func_0038CEA8(&temp) > 30.0f) {
            *(u8 **)(p + 0x75C) = 0;
        }
        accel = 2000.0f;
        speed = 3000.0f;
        limit = 300.0f;
        *(f32 *)(p + 0x764) = yaw;
        if (*(s16 *)(p + 0x716) <= 0 && *(u8 **)(p + 0x75C) != 0) {
            {
                /* FAKEMATCH: register pins and an empty asm barrier; plain C ties a0/a2 in sched1 and moves a0 first (retail a2 first, a0 in the jal slot) */
                register void *r6 __asm__("$6") = po = &origin;
                register s32 r5 __asm__("$5") = *(s16 *)(p + 0x762) ? 18 : 17;
                __asm__ volatile("" : "+r"(r6), "+r"(r5));
                func_003C2F58(m, r5, r6);
            }
            extra2 = func_00382348(*(u8 **)(p + 0x75C));
            target = *(V4_003C6388 *)(*(u8 **)(p + 0x75C) + 0x10);
            if (extra2 != 0) {
                target.z += extra2[4];
            }
            vec_sub_ab(&direction, &target, po);
            func_0038CF68(&direction, &direction, 0.6f);
            shot = 10.0f;
            if (func_L01_0041A4F0() != 0) {
                shot = (D_001D545C == 7 && D_0014275B[0] != 0 ? D_L09_001DA9F0 : D_L09_002F1D50[D_001D545C]) * shot;
            }
            func_003A52A0(3, 0, m);
            func_L09_003DF890(m, po, &direction, 0x10000, shot);
            *(s16 *)(p + 0x716) = 8;
            *(u8 *)(p + 0x7AE) = 1;
            *(u16 *)(p + 0x762) ^= 1;
        }
    } else {
        accel = 200.0f;
        speed = 5000.0f;
        limit = 60.0f;
        *(s16 *)(p + 0x760) = *(s16 *)(p + 0x760) - 1;
        if (*(s16 *)(p + 0x760) <= 0) {
            turn = func_003824E0(-1.5707964f, 1.5707964f);
            if (turn > -0.5f && turn <= 0.0f) {
                turn = -0.5f;
            } else if (turn < 0.5f && turn > 0.0f) {
                turn = 0.5f;
            }
            *(f32 *)(p + 0x764) = func_0038DAB8(*(f32 *)(p + 0x764), turn);
            *(s16 *)(p + 0x760) = (func_00382498(30, 300) * 5 + 2) / 6;
        }
        *(f32 *)(p + 0x770) = func_0038DAB8(*(f32 *)(p + 0x770), 0.06981318f);
        turn = func_0038D098(*(f32 *)(p + 0x770)) * 0.019f;
        *(f32 *)(p + 0x764) += turn;
    }
    func_L01_00448728(p + 0x724, *(f32 *)(p + 0x764), p + 0x76C,
                      (accel * 0.017453292f) * 0.00040000002f,
                      (speed * 0.017453292f) * 0.00040000002f,
                      (limit * 0.017453292f) * 0.020000001f, 0);
    yaw = func_0038DB00(*(f32 *)(p + 0x724), *(f32 *)(m + 0xF8));
    func_0038D750(p + 0x570, 2, yaw);
}
/* localdecomp:end func_L09_003C6388 */

/* localdecomp:start func_L09_003C6890 */
typedef struct {
    u8 p0[0x20];
    f32 f20;
    u8 p24[4];
    s32 f28;
    s32 f2C;
    f32 f30;
    u8 p34[4];
    s32 f38;
    u8 p3C[4];
    f32 f40;
    u8 p44[4];
    s32 f48;
} G_003C6890;
extern G_003C6890 D_L09_001E2B80;
extern void func_L01_003F1F20(s32, s32);

void func_L09_003C6890(void *a0) {
    ((s32 (*)(s32, s32))func_L01_003F1F20)(0x12, 0);
    D_L09_001E2B80.f20 = 0.3f;
    D_L09_001E2B80.f30 = 0.1f;
    D_L09_001E2B80.f40 = 0.01f;
    D_L09_001E2B80.f28 = 0x14;
    D_L09_001E2B80.f38 = 0x14;
    D_L09_001E2B80.f48 = 0x14;
    D_L09_001E2B80.f2C = 0;
}
/* localdecomp:end func_L09_003C6890 */

/* localdecomp:start func_L09_003C6900 */
#include "vu0.h"

typedef union { vu0_q q; f32 f[4]; } V_003C6900;
typedef struct { u8 p0[0xAA]; s16 hAA; } M_003C6900;
typedef struct { u8 p0[0x18]; M_003C6900 *p18; } G_003C6900;
extern u8 D_001A4BE0[];
extern G_003C6900 D_L09_001E98C0_003C6900;
extern V_003C6900 D_L09_001E98E0[];
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_L01_00446E38(void *, void *, f32, s32, void *);
extern s32 func_L01_003FC480(void *, f32, f32, s32, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

/* from func_L39_00668660 (src/levels/shared/L39_00668660.c), the multiplayer version */
void func_L09_003C6900(void *a0, void *a1) {
    u8 *m = a0;
    V_003C6900 *out = a1;
    V_003C6900 c;
    V_003C6900 t;
    V_003C6900 d;
    V_003C6900 best;
    V_003C6900 start;
    s32 i;
    s32 again;
    s32 hit;
    f32 rad;
    f32 h;
    f32 ang;
    f32 f;
    vu0_q q1, q2;
    u8 *hero;

    hero = D_001A4BE0;
    again = 1;
    i = 0;
    ang = 1.5707964f;
    start.q = *(vu0_q *)(m + 0x10);
    start.f[2] += 1.5f;
    rad = *(f32 *)(hero + 0x284);
    h = *(f32 *)(hero + 0x270) - *(f32 *)(hero + 0x274);
    best.q = start.q;
    do {
        c.q = start.q;
        hit = 0;
        f = func_0038DAB8(ang, *(f32 *)(m + 0xF8));
        d.f[0] = func_0038D098(f) * 3.5f;
        d.f[1] = func_0038D0B0(f) * 3.5f;
        d.f[2] = 0.0f;
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&d));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&c));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&t) : "j"(q1));
        f = func_L01_00446E38(&c, &t, rad, 0x84, m);
        if (f > 0.9f) {
            func_0038CE20(&d, &d, f);
            __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&c));
            __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&d));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&t) : "j"(q2));
            c.q = t.q;
            c.f[2] -= 2.5f;
            if (func_003D3CB0(&t, &c, 4, 0, 0)) {
                f = func_L01_00446E38(&t, &c, rad, 0x84, 0);
                if (f > 0.0f) {
                    __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&t));
                    __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&c));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&d) : "j"(q2));
                    func_0038CE20(&d, &d, f);
                    __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&t));
                    __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&d));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&c) : "j"(q1));
                    if (f >= 1.0f) {
                        best.q = c.q;
                    } else {
                        if (h < 0.05f) h = 0.05f;
                        if (func_L01_003FC480(&c, rad, h, 4, 0)) {
                            M_003C6900 *o = D_L09_001E98C0_003C6900.p18;
                            V_003C6900 *n;
                            if (o == 0 || o->hAA == 0x1981) hit = 1;
                            n = &D_L09_001E98E0[1];
                            best.q = n->q;
                            t.q = n->q;
                            c.q = n->q;
                            c.f[2] -= rad + 0.05f;
                            if (!func_003D3CB0(&t, &c, 4, 0, 0)) goto next;
                            if (hit) again = 0;
                            out->q = best.q = D_L09_001E98E0[0].q;
                        } else {
                            out->q = best.q = c.q;
                        }
                    }
                }
            }
        }
    next:
        if (++i >= 12) {
            out->q = best.q;
            again = 0;
        }
        ang = func_0038DB00(ang, 0.5235988f);
    } while (again);
}
/* localdecomp:end func_L09_003C6900 */

/* localdecomp:start func_L09_003C6C38 */
/* PAL port of the NTSC-U match src/us/levels/func_L09_003C52C0.c */
#include "vu0.h"
extern void func_L09_003C6900(void *,void *);
extern void func_L01_004F50C8(void *,void *,int,int);
extern void func_L01_004450F0(void *,int,int);

extern Hero D_1A4BE0[];

extern Other D_L09_002D1E30[];
void func_L09_003C6C38(u8 *m) {
    vu0_v4 a,b;
    u8 *p=*(u8 **)(m+0x68);
    u8 *v;
    u8 *v2;
    *(vu0_q *)&b=*(vu0_q *)(m+0xF0);
    b.x=0.0f;b.y=0.0f;
    func_L09_003C6900(m,&a);
    if(D_1A4BE0[0].f25C4==49)func_L01_004F50C8(&a,&b,0,1);
    else func_L01_004F50C8(&a,&b,D_1A4BE0[0].f25C4,1);
    D_1A4BE0[0].f280C=0;
    D_1A4BE0[0].f19E0=0;
    D_1A4BE0[0].f19E4=-1;
    D_L09_002D1E30[0].a=5;
    D_L09_002D1E30[0].c=10;
    v=*(u8 **)(p+0x6D0);
    if(*(float *)(v+0x138)<=0.080000006f && *(short *)(v+0x128)==0) {
        qzero(v+0xC0);*(int *)(*(u8 **)(p+0x6D0)+0x138)=0;
    }
    v2=D_1A4BE0[0].f25C0;
    *(int *)(v2+0x98)=*(int *)(*(u8 **)(v2+0x24)+0x10);
    func_L01_004450F0(m,3,-1);
}
/* localdecomp:end func_L09_003C6C38 */

/* localdecomp:start func_L09_003C6D50 */
#include "vu0.h"
extern void func_0038CE20(void *, void *, f32);
extern u8 *func_L01_004501E8(void *, void *, f32, f32, f32, f32, f32, void *, s32, s32, s32, s32, void *, s32, s32, s32);
extern void func_003C2F58(void *, int, void *);
extern f32 func_0038CF00(void *, void *);
extern f32 *func_00382348(void *);
extern void func_L01_003F6F20(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_00382760(void *, float, float, float);
extern s32 func_L01_0041A4F0(void);
extern u8 *func_L09_003DF890(void *, void *, void *, s32, f32);
extern void func_003A52A0(s32, s32, void *);
extern void func_0038CB00(void *);
extern u8 *D_001D52FC;
extern s32 D_001D545C;
extern u8 D_0014275B[];
extern f32 D_L09_002F1D50[];
extern f32 D_L09_001DA9F0;
__asm__(".extern D_L09_001DA9F0, 4");
extern s32 D_L09_001DE97C;
__asm__(".extern D_L09_001DE97C, 4");
extern f32 D_L09_001DE980;
__asm__(".extern D_L09_001DE980, 4");
extern s32 D_L09_001DE8C0;
__asm__(".extern D_L09_001DE8C0, 4");

typedef struct {
    u8 pad0[0x6D0];
    u8 *f6D0;
    u8 pad6D4[0x716 - 0x6D4];
    s16 f716;
    u8 pad718[0x762 - 0x718];
    s16 f762;
} P_003C6D50;

void func_L09_003C6D50(u8 *obj) {
    vu0_v4 from;
    vu0_v4 dir;
    vu0_v4 aim;
    vu0_v4 end;
    vu0_v4 at;
    P_003C6D50 *p;
    u8 *q;
    u8 *t;
    f32 *r;
    f32 d;
    f32 k;
    f32 f;

    p = *(P_003C6D50 **)(obj + 0x68);
    q = p->f6D0;
    *(vu0_q *)&aim = *(vu0_q *)(obj + 0xC0);
    *(s32 *)(obj + 0x98) = 0;
    func_0038CE20(&from, obj + 0xE0, 0.5f);
    vec_add_ab(&from, &from, obj + 0x10);
    t = func_L01_004501E8(&from, &aim, 0.12217305f, 0.08726646f, 40.0f, 0.17453292f, 0.2617994f, &at,
                          0, 0, 0, 1, 0, 1, -1, 0);
    *(s32 *)(obj + 0x98) = *(s32 *)(*(u8 **)(obj + 0x24) + 0x10);
    func_003C2F58(obj, p->f762 ? 0x12 : 0x11, &from);
    if (t != 0) {
        d = func_0038CF00(&D_L09_001E2B80, t + 0x10) / 150.0f;
        r = func_00382348(t);
        k = r ? r[4] : 0.1f;
        func_0038CE20(&end, t + 0xE0, k);
        vec_add_ba(&end, t + 0x10, &end);
        func_L01_003F6F20(0, obj, 0xFF0FFF0F, &end, 0x26, -1, 4, fabs_asm(0.9f - d * 0.65f), 0.0f, 90.0f,
                          0.5f, 0.5f, 40.0f, 40.0f);
        vec_sub_ab(&dir, &end, &from);
        func_0038CF68(&dir, &dir, *(f32 *)(q + 0x138) + 1.8000001f);
    } else {
        func_00382760(&dir, *(f32 *)(q + 0x138) + 1.8000001f, *(f32 *)(obj + 0xF8), *(f32 *)(obj + 0xF4) + 0.03f);
    }
    if ((*(s32 *)(D_001D52FC + 0x1A0) & 0x28) && p->f716 <= 0) {
        p->f762 ^= 1;
        p->f716 = (D_L09_001DE97C * 5 + 2) / 6;
        f = 12.0f;
        if (D_001D545C != 0x12) {
            f = D_L09_001DE980;
        }
        if (func_L01_0041A4F0()) {
            if (D_001D545C == 7 && D_0014275B[0] != 0) {
                f *= D_L09_001DA9F0;
            } else {
                f *= D_L09_002F1D50[D_001D545C];
            }
        }
        func_L09_003DF890(obj, &from, &dir, 0x10001, f);
        func_003A52A0(3, 0, obj);
        func_L01_003F1F20(D_L09_001DE8C0, 0);
    }
    func_0038CB00(&p->f716);
}
/* localdecomp:end func_L09_003C6D50 */

/* localdecomp:start func_L09_003C70C0 */
extern HrugisEffectCamera D_L09_001E29C0;
extern void func_003C2F58(void *, int, void *);
extern float func_0038D160(float, float);
extern float func_L01_00443A18(float, float);
extern float func_003824E0(float, float);
extern float func_0038DAB8(float, float);
extern void func_00382760(void *, float, float, float);
extern unsigned char *func_L01_004669B0(float, float, float, float,
                                    void *, int, void *, int, int);
extern int func_00382498(int, int);

void func_L09_003C70C0(char *object, int a1, int joint, float radius) {
    float initial[4], point[4], velocity[4];
    float heading, speed, tilt, yaw;
    unsigned char *particle;
    unsigned char *data;
    int one = 1;
    int r;
    func_003C2F58(object, a1, initial);
    heading = func_0038D160(D_L09_001E29C0.position[0] - *(float *)(object + 0x10),
                            D_L09_001E29C0.position[1] - *(float *)(object + 0x14));
    point[0] = initial[0] + func_L01_00443A18(0, radius);
    point[1] = initial[1] + func_L01_00443A18(0, radius);
    point[2] = initial[2] + func_L01_00443A18(0, radius);
    if (joint != 0) {
        speed = func_003824E0(radius * 0.020000001f, radius * 2 * 0.020000001f);
        tilt = func_L01_00443A18(0, 1.3962634f);
    } else {
        speed = func_003824E0(radius * 2 * 0.020000001f, radius * 4.0f * 0.020000001f);
        tilt = func_L01_00443A18(0.69813168f, 0.87266463f);
    }
    yaw = func_0038DAB8(heading, func_L01_00443A18(0, 1.5707964f));
    func_00382760(velocity, speed, yaw, tilt);
    particle = func_L01_004669B0(0, 1.0f, 1.01f, radius * 210000.0f,
                             point, -one, velocity, 0x101010, 0);
    if (particle != 0) {
        particle[3] = 0x44;
        *(short *)(particle + 0xA) = (func_00382498(40, 70) * 5 + 2) / 6;
        particle[9] = 0x64;
        data = particle + 0x20;
        r = func_00382498(1, 10);
        *(int *)(data + 4) = 3;
        data[0xA] = 0x7F;
        *(float *)(data + 0x1C) = (r * 5 + 2) / 6;
        data[0xB] = particle[0xA];
    }
}
/* localdecomp:end func_L09_003C70C0 */

/* localdecomp:start func_L09_003C7338 */
extern HrugisEffectCamera D_L09_001E29C0;
extern void func_003C2F58(void *, int, void *);
extern float func_0038D160(float, float);
extern float func_L01_00443A18(float, float);
extern float func_003824E0(float, float);
extern float func_0038DAB8(float, float);
extern void func_00382760(void *, float, float, float);
extern unsigned char *func_L01_004669B0(float, float, float, float,
                                    void *, int, void *, int, int);
extern int func_00382498(int, int);
extern u8 *D_L09_00220184[];

void func_L09_003C7338(char *object, int a1, int joint, float radius) {
    float initial[4], point[4], velocity[4];
    float heading, speed, tilt, yaw;
    unsigned char *particle;
    unsigned char *data;
    int r;

    func_003C2F58(object, a1, initial);
    heading = func_0038D160(D_L09_001E29C0.position[0] - *(float *)(object + 0x10),
                            D_L09_001E29C0.position[1] - *(float *)(object + 0x14));
    point[0] = initial[0] + func_L01_00443A18(0, radius);
    point[1] = initial[1] + func_L01_00443A18(0, radius);
    point[2] = initial[2] + func_L01_00443A18(0, radius);
    speed = func_003824E0(radius * 0.5f * 0.020000001f, radius * 0.020000001f);
    tilt = func_L01_00443A18(0, 1.3962634f);
    yaw = func_0038DAB8(heading, func_L01_00443A18(0, 1.5707964f));
    func_00382760(velocity, speed, yaw, tilt);
    particle = func_L01_004669B0(0, 1.0f, 1.01f, radius * 210000.0f,
                             point, -1, velocity, 0x306F6FAF, 0);
    if (particle != 0) {
        particle[3] = 0x48;
        *(short *)(particle + 0xA) = (func_00382498(40, 70) * 5 + 2) / 6;
        particle[9] = 100;
        data = particle + 0x20;
        r = func_00382498(1, 10);
        *(int *)(data + 4) = 3;
        data[0xA] = 0x7F;
        *(float *)(data + 0x1C) = (r * 5 + 2) / 6;
        data[0xB] = particle[0xA];
        particle[2] = *D_L09_00220184[0];
    }
}
/* localdecomp:end func_L09_003C7338 */

/* localdecomp:start func_L09_003C7568 */
extern s32 D_L09_001DFBC0;
extern s32 func_L01_003303B8(void*, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_00382468(s32 a);
extern float func_003824E0(float, float);
extern void func_003C2F58(void *a, int b, void *c);
extern void func_L09_003C70C0(char *object, int a1, int joint, float radius);
extern void func_L09_003C7338(char *object, int a1, int joint, float radius);

void func_L09_003C7568(u8 *o, s32 n, s32 *arr) {
    V4_003C7568 v;
    s32 i;
    if (o[0xBC] == 9) {
    for (i = 0; i < n; i++) {
        if (func_00382468(2) != 0) {
            func_L09_003C70C0(o, arr[i], 0, func_003824E0(0.3f, 0.7f));
            func_L09_003C7338(o, arr[i], 0, func_003824E0(0.2f, 0.4f));
        }
    }
    if (D_L09_001DFBC0 % 30 == 0) {
        func_003C2F58(o, arr[func_00382468(n)], &v.x);
        func_L01_003303B8(&v, 0, 5, 0, 5, 10, 0, 0, 0.5f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    }
    }
}
/* localdecomp:end func_L09_003C7568 */

/* localdecomp:start func_L09_003C7748 */

extern fn_3C5D58 *func_L01_0043B548(s32, s32);
extern void func_L09_003C6C38(u8 *);
extern void func_003C2880(u8 *);
extern u8 *D_001A65C0[];

void func_L09_003C7748(u8 *a0, s32 a1) {
    u8 *pv = *(u8 **)(a0 + 104);
    fn_3C5D58 *tbl;
    if (*(s32 *)(pv + 464) != 0) {
        tbl = func_L01_0043B548(6625, 108);
        if (a1 == 0 && D_001A65C0[0] == a0) {
            func_L09_003C6C38(a0);
        }
        tbl[0](a0);
        if (a1 != 0) {
            tbl[1](a0);
        }
    } else {
        func_003C2880(a0);
    }
}
/* localdecomp:end func_L09_003C7748 */

/* localdecomp:start func_L09_003C77E8 */
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00452310(void *, s32, void *, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32);
extern u8 D_L09_001D66B0[8];

void func_L09_003C77E8(u8 *a0) {
    func_L01_003303B8(a0 + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.5f, 10.0f, 0.0f, 2.0f,
                      0, 0, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                      0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    func_L01_00452310(a0, 0x3FF, D_L09_001D66B0, 1, 0x23, -1.0f, 3.0f, 6.0f, 5.0f, 15.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
}
/* localdecomp:end func_L09_003C77E8 */

/* localdecomp:start func_L09_003C7928 */
/* PAL port of the NTSC-U match src/us/levels/func_L09_003C5F38.c */
#include "vu0.h"

extern u8 *D_L09_001E009C;
extern u8 D_L09_001DE890[8];
__asm__(".extern D_L09_001DE890, 8");
extern Hero D_1A4BE0[];
extern u8 *func_L01_00447490(void *, s32, s32);
extern void func_003E4D10(s32);
extern void func_0038CB00(void *);
extern void func_L09_003C6890(void *);
extern void func_L09_003C7748(u8 *, s32);
extern void func_L01_004450F0(void *,int,int);
extern void func_L09_003C7568(u8 *, s32, s32 *);
extern void func_L01_003F1F20(s32, s32);
extern void func_L09_003C77E8(u8 *);

void func_L09_003C7928(u8 *obj) {
    u8 *vars = *(u8 **)(obj + 0x68);
    u8 *hit = func_L01_00447490(obj, 1, 0);
    Q_003C5F38 v;
    func_003E4D10(25);
    func_0038CB00(vars + 0x36);
    if (hit != 0) {
        if (*(s16 *)(vars + 0x36) <= 0) {
            if (obj[0xBC] != 9 && obj[0xBC] != 11 && obj[0xBC] != 10) {
                *(f32 *)(vars + 0x30) -= *(f32 *)(hit + 0x2C);
                func_L09_003C6890(obj);
                *(s16 *)(vars + 0x36) = 50;
                if (*(f32 *)(vars + 0x30) < 0.0f) *(f32 *)(vars + 0x30) = 0.0f;
                if (*(f32 *)(vars + 0x30) <= 0.0f) {
                    obj[0xBC] = 9;
                    *(s16 *)(obj + 0x96) = 0;
                }
            }
        }
        obj[0xA8] = 255;
    }
    if (obj[0xBC] == 10) {
        if (*(u16 *)(obj + 0x96) >= 168) {
            s32 idx;
            u8 *q;
            if (*(s32 *)(vars + 0x7D4)) func_L09_003C7748(obj, 1);
            *(s32 *)(obj + 0x98) = *(s32 *)(*(u8 **)(obj + 0x24) + 0x10);
            *(u16 *)(obj + 0x34) &= 0xFFBE;
            obj[0xBC] = 0;
            func_L01_004450F0(obj, 1, -1);
            *(Q_003C5F38 *)(obj + 0x10) = *(Q_003C5F38 *)(*(u8 **)(vars + 0x6D0) + 0xE0);
            *(Q_003C5F38 *)(obj + 0xF0) = *(Q_003C5F38 *)(*(u8 **)(vars + 0x6D0) + 0xF0);
            *(f32 *)(vars + 0x30) = (f32)*(s16 *)(vars + 0x34);
            idx = *(s32 *)(vars + 0x758);
            if (idx != -1) {
                q = D_L09_001E009C + (idx << 8);
                *(u16 *)(q + 0x34) &= 0xFFBE;
                *(u16 *)(q + 0x34) |= *(u16 *)(*(u8 **)(q + 0x24) + 0x44) & 0x1000;
                *(s32 *)(q + 0x98) = *(s32 *)(*(u8 **)(q + 0x24) + 0x10);
            }
        }
    } else if (obj[0xBC] == 9) {
        func_L09_003C7568(obj, 6, D_L09_001DE890);
        if (*(u16 *)(obj + 0x96) >= 76) {
            u8 *hero;
            obj[0xBC] = 10;
            func_L01_004450F0(obj, 4, -1);
            *(s32 *)(obj + 0x98) = 0;
            *(u16 *)(obj + 0x34) |= 0x41;
            hero = D_1A4BE0;
            if (*(u8 **)(hero + 0x19E0) == obj) {
                qzero(&v);
                func_L09_003C6C38(obj);
                *(s32 *)(hero + 0x2850) = 0;
                *(s32 *)(vars + 0x7D4) = 1;
                func_L01_003F1F20(0x1C, 0);
            } else {
                *(s32 *)(vars + 0x7D4) = 0;
            }
            func_L09_003C77E8(obj);
        }
    }
}
/* localdecomp:end func_L09_003C7928 */

/* localdecomp:start func_L09_003C7B78 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003C7B78;

extern s32 D_001D545C;
__asm__(".extern D_L09_001DE8B0, 4");
extern f32 D_L09_001DE8B0;
__asm__(".extern D_L09_001DE8B4, 4");
extern f32 D_L09_001DE8B4;
__asm__(".extern D_L09_001DA9F8, 4");
extern f32 D_L09_001DA9F8;
extern u8 D_0014275B[];
extern f32 D_L09_002F1F30[];
extern f32 D_L09_001E22B8[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001E22B8, 16");
extern const f32 D_L09_001DE9C8_003C7B78[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE9C8_003C7B78, 16");
extern const f32 D_L09_001DE9B8_003C7B78[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE9B8_003C7B78, 16");
extern s32 func_L01_0041A4F0(void);
extern void func_L09_003CA6A8(S_003CA6A8 *, s32);
extern void func_L09_003CA7E8(S_003CA7E8 *, s32);
extern void func_003C3FC0(void *, void *);


typedef struct {
    u8 pad0[0xC0];
    V_003C7B78 fC0;
    u8 padD0[0x130 - 0xD0];
    f32 f130;
    f32 f134;
    f32 f138;
} G_003C7B78;

typedef struct {
    u8 pad0[0x2B0];
    u8 f2B0[0x100];
    u8 f3B0[0x10];
    u8 pad3C0[0x260];
    V_003C7B78 f620;
    V_003C7B78 f630;
    V_003C7B78 f640;
    V_003C7B78 f650;
    u8 pad660[0x40];
    V_003C7B78 f6A0;
    s32 f6B0[4];
    f32 f6C0[4];
    G_003C7B78 * f6D0;
    s32 f6D4;
    f32 f6D8;
    s32 f6DC;
    s32 f6E0;
    u8 pad6E4[0x4];
    s32 f6E8;
    u8 pad6EC[0x4];
    f32 f6F0;
    f32 f6F4;
    s32 f6F8;
    u8 pad6FC[0x4];
    f32 f700;
    s32 f704;
    s32 f708;
    s32 f70C;
    u16 f710;
    u8 pad712[0x1];
    u8 f713;
    u8 f714;
    u8 pad715[0x3];
    s16 f718;
    s16 f71A;
    s16 f71C;
    s16 f71E;
    u8 * f720;
    f32 f724;
    s32 f728;
    s32 f72C;
    s32 f730;
    u8 pad734[0x18];
    f32 f74C;
    f32 f750;
    u8 pad754[0x50];
    s32 f7A4;
    s32 f7A8;
} P_003C7B78;

void func_L09_003C7B78(void *a0) {
    u8 *m = a0;
    V_003C7B78 t;
    P_003C7B78 *v = *(P_003C7B78 **)(m + 0x68);
    G_003C7B78 *g = v->f6D0;
    u8 *h;
    f32 f;
    s32 i;
    s32 *z;
    f32 *n;

    qzero(&g->fC0);
    g->f138 = 0.0f;
    if (D_001D545C == 0x12) f = D_L09_001DE8B4;
    else if (D_001D545C == 0x14) f = 200.0f;
    else f = D_L09_001DE8B0;
    g->f130 = f;
    g->f134 = f;
    if (func_L01_0041A4F0()) {
        g->f130 = g->f130 *
            ((D_001D545C == 7 && D_0014275B[0]) ? D_L09_001DA9F8 : D_L09_002F1F30[D_001D545C]);
        g->f134 = g->f134 *
            ((D_001D545C == 7 && D_0014275B[0]) ? D_L09_001DA9F8 : D_L09_002F1F30[D_001D545C]);
    }
    h = v->f720;
    v->f700 = *(f32 *)(h + 0x80);
    v->f6F8 = 0;
    qzero(&v->f620);
    qzero(&v->f6A0);
    v->f704 = 0;
    qzero(&v->f630);
    v->f708 = 0;
    qzero(&v->f640);
    v->f718 = 0;
    qzero(&v->f650);
    v->f71A = 0;
    v->f6DC = 0;
    v->f6D4 = 0;
    v->f6D8 = *(f32 *)(h + 0x70);
    v->f710 &= 4;
    v->f714 = 0;
    v->f713 = 0;
    v->f7A4 = 0;
    v->f7A8 = 0;
    v->f6F0 = 0.0f;
    v->f6F4 = 0.0f;
    v->f74C = 0.0f;
    v->f750 = 0.0f;
    v->f70C = 0;
    v->f71C = 0;
    v->f71E = 0;
    v->f724 = *(f32 *)(m + 0xF8);
    v->f728 = 0;
    v->f730 = 0;
    v->f72C = -1;
    v->f6E8 = 0;
    v->f6E0 = 0;
    z = v->f6B0;
    n = v->f6C0;
    for (i = 0; i < 4; i++) {
        z[i] = 0;
        n[i] = -1.0f;
        D_L09_001E22B8[i] = D_L09_001DE9C8_003C7B78[i] + fabs_asm(D_L09_001DE9B8_003C7B78[i]);
    }
    func_L09_003CA6A8((S_003CA6A8 *)v, 0);
    func_L09_003CA6A8((S_003CA6A8 *)v, 1);
    func_L09_003CA7E8((S_003CA7E8 *)v, 2);
    func_L09_003CA7E8((S_003CA7E8 *)v, 3);
    qzero(&t);
    t.x = v->f6F0;
    t.y = v->f74C;
    func_003C3FC0(v->f2B0, &t);
    qzero(&t);
    t.x = v->f6F0;
    t.y = -v->f74C;
    func_003C3FC0(v->f3B0, &t);
}
/* localdecomp:end func_L09_003C7B78 */

/* localdecomp:start func_L09_003C7DF8 */
#include "vu0.h"

__asm__(".extern D_L09_001DE994, 4");
__asm__(".extern D_L09_001DE998, 4");
extern f32 D_L09_001DE994;
extern f32 D_L09_001DE998;

extern S_003C7DF8 D_L09_00220018;
extern s32 func_L01_00459590(void *, s32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_003016B0(void *, s32, f32, f32);
extern void func_L01_0046A938(void *, void *, s32, f32, f32);
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);

void func_L09_003C7DF8(u8 *a0, f32 *a1, s32 n2, s32 n3, s32 n1) {
    V4_003C7DF8 q;
    V4_003C7DF8 v;
    V4_003C7DF8 vel;
    V4_003C7DF8 pos;
    f32 r, ang, spd;
    s32 i, j;
    u8 *e;
    V4_003C7DF8 *pv;

    *(u128_t_003C7DF8 *)&q = *(u128_t_003C7DF8 *)(a0 + 0x10);
    q.w = 5.0f;
    if (func_L01_00459590(&q, 0, 32.0f) > 0) {
        for (i = 0; i < n1; i++) {
            vec_add_ab(&v, a1, a0 + 0x10);
            func_L01_003016B0(&v, 3, func_003824E0(D_L09_001DE994 * 0.75f, D_L09_001DE994 * 1.25f), 1.025f);
        }
        for (i = 0; i < n2; i++) {
            pv = &v;
            v.x = *(f32 *)(a0 + 0x10) + a1[0] + func_003824E0(-0.3f, 0.3f);
            v.y = *(f32 *)(a0 + 0x14) + a1[1] + func_003824E0(-0.3f, 0.3f);
            v.z = *(f32 *)(a0 + 0x18) + a1[2];
            r = func_003824E0(0.3f, 0.6f);
            func_L01_0046A938(pv, a1 + 2, -1, r * D_L09_001DE994 * 0.5f, 5250.0f);
        }
        for (j = 0; j < n3; j++) {
            ang = func_00382538();
            spd = func_003824E0(0.040000003f, 0.120000005f);
            vel.x = func_0038D098(ang) * spd;
            vel.y = func_0038D0B0(ang) * spd;
            vel.z = func_003824E0(0.10000001f, 0.16000001f);
            pos.x = *(f32 *)(a0 + 0x10) + a1[0] + vel.x * 8.0f;
            pos.y = *(f32 *)(a0 + 0x14) + a1[1] + vel.x * 8.0f;
            pos.z = *(f32 *)(a0 + 0x18) + a1[2] - func_003824E0(0.0f, 0.2f);
            e = func_L01_00475C60(&pos, &vel, (func_00382498(60, 120) * 5 + 2) / 6, 2, 0x80808080, 0x808080, 0,
                                  D_L09_001DE998 * 210000.0f,
                                  func_003824E0(D_L09_001DE998 * 0.5f, D_L09_001DE998) * 210000.0f, 10.0f);
            if (e != 0) {
                e[3] = 0x44;
                e[2] = *D_L09_00220018.f8C;
            }
        }
    }
}
/* localdecomp:end func_L09_003C7DF8 */

/* localdecomp:start func_L09_003C8158 */
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003D5630(void);
extern void func_L01_00446A70(void *, void *, s32, void *, void *, f32);
extern void func_L01_004EDE10(void);
extern void func_L09_003C7B78(void *);
extern void func_0038D308(void *, void *);
extern void func_L01_004450F0(void *, int, int);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038D028(void *, void *, void *);
extern f32 func_003C4138(f32 *, f32, f32);
extern vu0_v4 D_L09_001D9B60 __attribute__((section(".sdata")));
__asm__(".extern D_L09_001D9B60, 16");
extern f32 D_L09_001E22B8[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001E22B8, 16");
extern vu0_v4 D_L09_001DE8D0[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE8D0, 4");
extern u8 D_L09_001E98C0[];
extern f32 D_L09_001DE9C8[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE9C8, 16");
extern f32 D_L09_001DE9B8[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE9B8, 16");
extern Hero D_1A4BE0[];

/* the vehicle's four probe offsets */
static __inline__ vu0_v4 *probe_003C8158(s32 i) {
    return &D_L09_001DE8D0[i];
}

/* the last collision query's result */
static __inline__ u8 *coll_003C8158(void) {
    return D_L09_001E98C0;
}

/* the probes' ground depths in the vehicle's state */
static __inline__ f32 *depth_003C8158(u8 *h) {
    return (f32 *)(h + 0x6B0);
}

void func_L09_003C8158(u8 *h) {
    vu0_v4 start, end, force, sample, gravity, local;
    s32 i;
    s32 offset;
    s32 was;
    u8 *params;
    u8 *body;
    f32 total;

    total = 0.0f;
    params = *(u8 **)(h + 0x6D0);
    was = h[0x713];
    body = *(u8 **)(params + 0x100);
    func_0038CE20(&gravity, &D_L09_001D9B60, -0.002f);
    qzero(&force);
    if (*(s32 *)(h + 0x7A8)) {
        *(f32 *)(body + 0x18) += *(f32 *)(h + 0x7A4);
        *(s32 *)(h + 0x7A8) = 0;
    }
    h[0x713] = 0;
    *(s16 *)(params + 0x128) = 1;
    for (i = 0, offset = 0; i < 4; offset += 4, i++) {
        s32 material, type;
        f32 distance, depth, fraction, strength;
        u8 *obj;
        u8 *coll;
        *(vu0_q *)&sample = *(vu0_q *)probe_003C8158(i);
        func_0038D000(&start, &sample, body + 0xC0);
        vec_add_ab(&start, &start, body + 0x10);
        *(vu0_q *)&end = *(vu0_q *)&start;
        start.z += 1.5f;
        end.z -= D_L09_001E22B8[i];
        if (func_003D3CB0(&start, &end, 0xC24, body, 0)) {
            material = func_003D5630();
            type = -1;
            coll = coll_003C8158();
            obj = *(u8 **)(coll + 0x18);
            if (obj) {
                type = *(s16 *)(obj + 0xAA);
            }
            if (type >= 0) {
                if (type == 0x1ADE) {
                    goto missed;
                }
                if (type == 0x1BAE) {
                    func_L01_00446A70(obj, body, 1, coll + 0x20, params + 0xC0,
                                      *(f32 *)(params + 0x138) / *(f32 *)(*(u8 **)(h + 0x720) + 0xC) * 40.0f + 60.0f);
                }
            }
            if (!*(u8 **)(coll_003C8158() + 0x18) || type != 0x10C4) {
                if (material == 1 || material == 13 || material == 3 || material == 11) {
                    if (*(f32 *)(params + 0x130) > 0.0f) {
                        *(u16 *)(h + 0x710) |= 8;
                        if (D_1A4BE0[0].f19E0 == (s32)body) {
                            u8 *p;
                            D_1A4BE0[0].f280C = 0;
                            D_1A4BE0[0].f19E4 = -1;
                            D_1A4BE0[0].f19E0 = 0;
                            p = D_1A4BE0[0].f25C0;
                            *(s32 *)(p + 0x98) = *(s32 *)(*(u8 **)(p + 0x24) + 0x10);
                            func_L01_004EDE10();
                        }
                        func_L09_003C7B78(body);
                        *(vu0_q *)(body + 0x10) = *(vu0_q *)(params + 0xE0);
                        *(vu0_q *)(body + 0xF0) = *(vu0_q *)(params + 0xF0);
                        func_0038D308(body + 0xC0, body + 0xF0);
                        func_L01_004450F0(body, 1, -1);
                        return;
                    }
                }
            }
            *(vu0_q *)&sample = *(vu0_q *)(D_L09_001E98C0 + 0x40);
            func_0038CF68(&force, &sample, 1.0f);
            if (force.z < 0.707f) {
                continue;
            }
            if (h[0x715] == 1 && *(s16 *)(h + 0x71A) >= 0x26 && material == 5) {
                h[0x713] = 1;
            }
            *(s16 *)(params + 0x128) = 0;
            vec_sub_ba(&sample, D_L09_001E98C0 + 0x20, &start);
            distance = func_0038CEA8(&sample) - 1.5f;
            if (distance < 0.0f) {
                *(f32 *)(body + 0x18) -= distance;
                distance = 0.0f;
            }
            depth = *(f32 *)((u8 *)D_L09_001DE9C8 + offset) - distance;
            func_0038D028(&local, &force, params);
            strength = D_L09_001E22B8[i] - distance;
            fraction = strength / D_L09_001E22B8[i];
            strength *= 0.025f;
            if (h[0x713] && i >= 2 && *(s16 *)(h + 0x71A) >= 0x26) {
                strength *= 0.5f;
            }
            func_0038CE20(&sample, &local, strength);
            vec_add_ba(h + 0x660 + i * 16, h + 0x660 + i * 16, &sample);
            func_0038CE20(&sample, &D_L09_001D9B60, strength * (fraction * 0.275f * fraction));
            vec_add_ab(h + 0x6A0, h + 0x6A0, &sample);
            *(f32 *)((u8 *)depth_003C8158(h) + offset) = depth;
        } else {
        missed:
            if (!was || *(s16 *)(params + 0x12A) >= 9) {
                vec_add_ab(h + 0x660 + i * 16, h + 0x660 + i * 16, &gravity);
            }
            func_003C4138((f32 *)(h + 0x6B0) + i, *(f32 *)((u8 *)D_L09_001DE9B8 + offset), 0.040000003f);
        }
        total += D_L09_001E22B8[i] - *(f32 *)((u8 *)depth_003C8158(h) + offset);
    }
    if (was && *(s16 *)(params + 0x128) && *(s16 *)(params + 0x12A) < 0x25) {
        h[0x713] = 1;
    }
    if (*(s16 *)(h + 0x754) == 0) {
        *(s32 *)(h + 0x7A8) = 1;
        func_003C4138((f32 *)(h + 0x7A4), (1.0f - total * 0.25f / D_L09_001E22B8[0]) * -0.8f, 0.040000003f);
        *(f32 *)(body + 0x18) -= *(f32 *)(h + 0x7A4);
    }
}
/* localdecomp:end func_L09_003C8158 */

/* localdecomp:start func_L09_003C8740 */
#include "vu0.h"
#define COLL_3C8740 ({ u8 *c_ = D_L09_001E98C0; c_; })

extern vu0_v4 D_L09_001DE910[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE910, 4");
extern vu0_v4 D_L09_001DE920[] __attribute__((section(".sdata")));
extern vu0_v4 D_L09_001DE930[] __attribute__((section(".sdata")));
extern vu0_v4 D_L09_001DE940[] __attribute__((section(".sdata")));
extern f32 D_L09_001DA9F0;
__asm__(".extern D_L09_001DA9F0, 4");
extern s32 D_001D545C;
extern u8 D_0014275B[];
extern void *D_001A71A0[];
extern u8 D_L09_001E98C0[];
extern vu0_v4 D_L09_001E98F0;
extern f32 D_L09_002F1D50[];
extern u8 D_L09_001D66B0[8];

extern void func_0038D000(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern f32 func_L01_00446E38(void *, void *, f32, s32, void *);
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern s32 func_003C4B50(void *);
extern void func_L01_00446A70(void *, void *, s32, void *, void *, f32);
extern s32 func_L01_0041A4F0(void);
extern f32 *func_00382348(void *);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_00446978(void *, void *);

s32 func_L09_003C8740(u8 *m, vu0_v4 *result, vu0_v4 *velocity, vu0_v4 *hit, s32 *unused, s32 side, vu0_v4 *origin,
                      f32 speed, f32 unusedf, f32 radius) {
    vu0_v4 delta, pos, end, tmp, normal, nearpos;
    u8 record[0x30] __attribute__((aligned(16)));
    u8 *d = *(u8 **)(m + 0x68);
    u8 *aux = *(u8 **)(d + 0x6D0);
    u8 *object;
    s32 touched = 0, pass = 0, damaged;
    s32 mode = 0;
    f32 frac, damage, dotx, doty, dotz, length;
    f32 *hp;

    func_0038D000(&tmp, &D_L09_001DE910[side], m + 0xC0);
    vec_add_ba(&pos, &tmp, m + 0x10);
    *(vu0_q *)origin = *(vu0_q *)&pos;
    vec_add_ab(&tmp, &pos, velocity);
    *unused = 0;
    *(vu0_q *)&delta = *(vu0_q *)velocity;
    damaged = 0;
    vec_add_ab(&end, &pos, &delta);
    frac = func_L01_00446E38(&pos, &end, 1.0f, 0x84, m);
    if (frac <= 0.0f) {
        if (func_L01_003FB640(&pos, 4, m, 1.0f)) {
            vec_sub_ab(&tmp, &D_L09_001E98F0, &pos);
            vec_add_ba(result, result, &tmp);
        }
        goto final;
    }
    if (!(frac < 1.0f)) {
        goto final;
    }
again:
    if (m[0x20] == 3) {
        qzero(aux + 0xC0);
        *(s32 *)(aux + 0x138) = 0;
    }
    touched = 1;
    *(vu0_q *)hit = *(vu0_q *)(D_L09_001E98C0 + 0x20);
    d[0x714] = touched;
    object = *(u8 **)(COLL_3C8740 + 0x18);
    if (object) {
        if (func_003C4B50(object)) {
            func_L01_00446A70(*(void **)(D_L09_001E98C0 + 0x18), m, 0x10000, D_L09_001E98C0 + 0x20, D_L09_001D66B0, 5.0f);
            damaged = 1;
        } else if (!pass) {
            object = *(u8 **)(COLL_3C8740 + 0x18);
            if (*(s16 *)(object + 0xAA) == 0x1BAE || *(s16 *)(object + 0xAA) == 0x1E58) {
                damage = speed / *(f32 *)(*(u8 **)(d + 0x720) + 0xC) * 40.0f + 60.0f;
                if (func_L01_0041A4F0()) {
                    if (D_001D545C == 7 && D_0014275B[0] != 0) {
                        damage *= D_L09_001DA9F0;
                    } else {
                        damage *= D_L09_002F1D50[D_001D545C];
                    }
                }
                func_L01_00446A70(*(void **)(COLL_3C8740 + 0x18), m, 1, D_L09_001E98C0 + 0x20, velocity, damage);
                damaged = 1;
            } else if (*(u8 **)(object + 0x24) && (*(u8 **)(object + 0x24))[0x46] == 5) {
                hp = func_00382348(object);
                if (hp && *hp > 0.0f) {
                    damage = 3.0f;
                    if (D_001D545C == 9) {
                        damage = speed / (*(f32 *)(*(u8 **)(d + 0x720) + 0xC) * 0.020000001f) * 17.0f + damage;
                    } else {
                        damage = speed / (*(f32 *)(*(u8 **)(d + 0x720) + 0xC) * 0.020000001f) * 80.0f + 20.0f;
                    }
                    if (func_L01_0041A4F0()) {
                        if (D_001D545C == 7 && D_0014275B[0] != 0) {
                            damage *= D_L09_001DA9F0;
                        } else {
                            damage *= D_L09_002F1D50[D_001D545C];
                        }
                    }
                    *(vu0_q *)&tmp = *(vu0_q *)velocity;
                    tmp.z = 0.0f;
                    func_0038CE20(&tmp, &tmp, 5.0f);
                    vec_sub_ba(&nearpos, *(u8 **)(COLL_3C8740 + 0x18) + 0x10, m + 0x10);
                    func_0038CF68(&nearpos, &nearpos, 1.0f);
                    if (func_0038CE68(m + 0xD0, &nearpos) > 0.0f) {
                        func_0038CE20(&nearpos, m + 0xD0, 0.5f);
                    } else {
                        func_0038CE20(&nearpos, m + 0xD0, -0.5f);
                    }
                    vec_add_ab(&tmp, &tmp, &nearpos);
                    tmp.w = 5627.9248f;
                    func_L01_00446760(record, D_001A71A0[0], 0x10000, damage, &tmp);
                    damaged = 1;
                    record[0x18] = 10;
                    record[0x19] = 2;
                    *(u16 *)(record + 0x1A) = *(u16 *)(m + 0xAA);
                    func_L01_00446978(*(void **)(COLL_3C8740 + 0x18), record);
                    *hp -= damage;
                    if (*hp < 0.0f) {
                        *hp = 0.0f;
                    }
                }
            }
        }
        *(f32 *)(COLL_3C8740 + 0x48) = 0.0f;
    }
    if (*(f32 *)(COLL_3C8740 + 0x48) > 0.0f && D_001D545C != 24) {
        *(f32 *)(D_L09_001E98C0 + 0x48) = 0.0f;
    }
    func_0038CF68(&normal, D_L09_001E98C0 + 0x40, 1.0f);
    dotx = func_0038CE68(&normal, m + 0xC0);
    doty = func_0038CE68(&normal, m + 0xD0);
    dotz = func_0038CE68(&normal, m + 0xE0);
    if (side == 0) {
        if (dotx < 0.0f && doty > 0.0f && *(f32 *)(m + 0xE8) < 0.707f) {
            func_0038CE20(&normal, m + 0xC0, -1.0f);
        } else if (dotx > 0.0f && doty < 0.0f) {
            func_0038CE20(&normal, m + 0xD0, -1.0f);
        } else if (dotz > 0.5f && doty > 0.0f) {
            *(vu0_q *)&normal = *(vu0_q *)(m + 0xE0);
        }
    } else if (side == 2) {
        if (dotx > 0.0f && doty > 0.0f) {
            func_0038CE20(&normal, m + 0xC0, 1.0f);
        } else if (dotx < 0.0f && doty < 0.0f) {
            func_0038CE20(&normal, m + 0xD0, -1.0f);
        } else if (dotz > 0.5f && doty > 0.0f) {
            *(vu0_q *)&normal = *(vu0_q *)(m + 0xE0);
        }
    } else if (side == 1) {
        if (dotx < 0.0f && doty < 0.0f && *(f32 *)(m + 0xE8) < 0.707f) {
            func_0038CE20(&normal, m + 0xC0, -1.0f);
        } else if (dotx > 0.0f && doty > 0.0f) {
            func_0038CE20(&normal, m + 0xD0, 1.0f);
        } else if (dotz > 0.5f && doty < 0.0f) {
            *(vu0_q *)&normal = *(vu0_q *)(m + 0xE0);
        }
    } else if (side == 3) {
        if (dotx > 0.0f && doty < 0.0f) {
            func_0038CE20(&normal, m + 0xC0, 1.0f);
        } else if (dotx < 0.0f && doty > 0.0f) {
            func_0038CE20(&normal, m + 0xD0, 1.0f);
        } else if (dotz > 0.5f && doty < 0.0f) {
            *(vu0_q *)&normal = *(vu0_q *)(m + 0xE0);
        }
    }
    damage = func_0038CE68(&delta, &normal) * -1.01f;
    func_0038CE20(&end, &delta, frac);
    vec_add_ba(&pos, &pos, &end);
    func_0038CE20(&tmp, &normal, damage * (1.0f - frac));
    vec_add_ba(result, result, &tmp);
    func_0038CE20(&tmp, &normal, damage);
    if (!damaged) {
        vec_add_ab(velocity, velocity, &tmp);
    }
    if (mode == 12 && velocity->z > 0.0f) {
        velocity->z = 0.0f;
    }
    length = func_0038CEA8(velocity);
    if (speed < length) {
        func_0038CE20(velocity, velocity, speed / length);
        length = speed;
    } else if (length < speed) {
        speed = length;
    }
    if (*(f32 *)(aux + 0x138) > 0.0f) {
        *(f32 *)(aux + 0x138) = length;
    } else if (length < speed) {
        *(f32 *)(aux + 0x138) = -length;
    }
    func_0038D028(&tmp, &normal, aux);
    func_0038CE20(&tmp, &tmp, length * 0.01f);
    vec_add_ba(d + 0x660 + side * 16, d + 0x660 + side * 16, &tmp);
    if (!pass) {
        func_0038CE20(&delta, velocity, 1.0f - frac);
        vec_add_ab(&end, &pos, &delta);
        frac = func_L01_00446E38(&pos, &end, radius, 0x84, m);
        if (frac < 1.0f && frac >= 0.0f) {
            pass = 1;
            goto again;
        }
    }
final:
    *(vu0_q *)record = *(vu0_q *)&pos;
    switch (side) {
    case 0:
        func_0038D000(&tmp, D_L09_001DE940, m + 0xC0);
        break;
    case 1:
        func_0038D000(&tmp, D_L09_001DE930, m + 0xC0);
        break;
    case 2:
        func_0038D000(&tmp, D_L09_001DE920, m + 0xC0);
        break;
    case 3:
        func_0038D000(&tmp, &D_L09_001DE910[0], m + 0xC0);
        break;
    }
    vec_add_ab(&nearpos, &tmp, m + 0x10);
    frac = func_L01_00446E38(&nearpos, record, 1.0f, 0x84, m);
    if (frac > 0.0f) {
        vec_sub_ba(&tmp, &nearpos, record);
        func_0038CE20(&tmp, &tmp, 1.0f - frac);
        vec_add_ba(result, result, &tmp);
    }
    return touched;
}
/* localdecomp:end func_L09_003C8740 */

/* localdecomp:start func_L09_003C92E0 */
extern s32 func_0038CB00_003C92E0(void *);
#include "vu0.h"

/* func_L09_003C92E0: the hover vehicle's per-frame physics (the player's vehicle). Same routine as
 * the multiplayer menu's func_L39_0052EE60 (src/levels/shared/L39_0052DF20.c), with the player
 * (hero globals) where that one has a rider pointer. */

extern u8 *D_L09_001E009C;
extern u8 *D_001D52FC;
extern s32 D_001D545C;
extern u8 D_001A4BE0[];
extern u8 *D_L09_001ED940[];
extern vu0_v4 D_L09_001D9B60 __attribute__((section(".sdata")));
__asm__(".extern D_L09_001D9B60, 16");
extern vu0_v4 D_L09_001DE8D0[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE8D0, 4");
__asm__(".extern D_L09_001DE950, 8");
extern vu0_v4 D_L09_001DE950 __attribute__((section(".sdata")));

extern void func_0038D5B0(void *, void *);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_004482A0(f32 *, f32 *, f32, f32, f32, f32);
extern f32 func_L01_004451A8(f32);
extern f32 func_003C4088(f32, f32, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_L01_00448728(void *, f32, void *, f32, f32, f32, s32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_L01_0040E728(void *, void *, f32);
extern void func_L01_0040E6B8(void *, void *, f32);
extern s32 func_003D4D00(void *, f32, s32, void *, s32);
extern s32 func_003C4B50(void *);
extern f32 func_L01_0040E548(void *, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_00446A70(void *, void *, s32, void *, void *, f32);
extern void func_L09_003C8158(u8 *);
extern void func_0038CE90(void *, void *, void *);
extern void func_003C7C38(void *);
extern f32 func_003C4138(f32 *, f32, f32);
extern s32 func_L09_003C8740(u8 *m, vu0_v4 *result, vu0_v4 *velocity, vu0_v4 *hit, s32 *unused, s32 side, vu0_v4 *origin,
                             f32 speed, f32 unusedf, f32 radius);

typedef struct E_003C92E0 {
    u8 pad0[0x24];
    u8 *f24;
    u8 pad28[0x2C];
    struct E_003C92E0 *f54;
    u8 pad58[0x10];
    struct E_003C92E0 *f68;
    u8 pad6C[0x2C];
    s32 f98;
    s32 f9C;
    u8 padA0[0x60];
} E_003C92E0;
typedef struct M_003C92E0 {
    u8 pad0[0x1A0];
    s32 f1A0;
} M_003C92E0;
typedef struct H_003C92E0 {
    u8 pad0[0x80];
    vu0_v4 pos;
    vu0_v4 rot;
    u8 padA0[0x30];
    vu0_v4 campos;
    u8 padE0[0xC0];
    f32 yaw;
    u8 pad1A4[0x20BC];
    vu0_v4 vel;
    u8 pad2270[0x350];
    E_003C92E0 *f25C0;
    u8 pad25C4[0x274];
    f32 f2838;
} H_003C92E0;
typedef struct C_003C92E0 {
    u8 pad0[0xC0];
    vu0_v4 vel;
    u8 padD0[0x8];
    f32 fD8;
    u8 padDC[0x4C];
    s16 f128;
    s16 f12A;
    u8 pad12C[0xC];
    f32 f138;
} C_003C92E0;
typedef struct S_003C92E0 {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    f32 f60;
    f32 f64;
    f32 f68;
    f32 f6C;
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    f32 f80;
    f32 f84;
    f32 f88;
} S_003C92E0;
typedef struct G_003C92E0 {
    u8 pad0[0x620];
    vu0_v4 v620;
    u8 pad630[0x20];
    f32 f650;
    f32 f654;
    f32 f658;
    u8 pad65C[0x4];
    vu0_v4 v660[4];
    f32 f6A0;
    f32 f6A4;
    f32 f6A8;
    u8 pad6AC[0x24];
    C_003C92E0 *c;
    f32 f6D4;
    f32 f6D8;
    f32 f6DC;
    u8 pad6E0[0x18];
    f32 f6F8;
    u8 pad6FC[0x4];
    f32 f700;
    u8 pad704[0x8];
    f32 f70C;
    u16 f710;
    u8 pad712[0x1];
    u8 f713;
    u8 f714;
    u8 pad715[0x5];
    s16 f71A;
    s16 f71C;
    s16 f71E;
    S_003C92E0 *s;
    u8 pad724[0x68];
    u16 f78C;
    u8 pad78E[0x21];
    u8 f7AF;
    s32 f7B0;
    s32 f7B4[7];
} G_003C92E0;
typedef struct A_003C92E0 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 f20;
    u8 pad21[0x47];
    G_003C92E0 *g;
    u8 pad6C[0x50];
    u8 fBC;
    u8 padBD[0x3];
    vu0_v4 mtx[3];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} A_003C92E0;

typedef s32 (*Probe_003C92E0)(u8 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, f32, f32, s32 *, f32, s32, vu0_v4 *);

static __inline__ void vzero_003C92E0(vu0_v4 *v) {
    qzero(v);
}

void func_L09_003C92E0(u8 *a0) {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 oldpos;
    vu0_v4 v30;
    vu0_v4 vel;
    u8 *list[12];
    vu0_v4 v80;
    vu0_v4 outv[4];
    f32 tmp;
    s32 out;
    G_003C92E0 *g;
    /* FAKEMATCH: dead initialisers of o/c/yaw0 dropped so the extra pin insns keep the gcse hash bucket count (spill-slot order). */
    A_003C92E0 *o;
    C_003C92E0 *c;
    S_003C92E0 *s = 0;
    M_003C92E0 *m;
    E_003C92E0 *u = 0;
    u8 *e = 0;
    u8 *r = 0;
    u8 *base = 0;
    f32 *yawp;
    s32 neg;
    s32 i;
    s32 j = 0;
    s32 n = 0;
    f32 yaw0;
    f32 spd = 0.0f;
    f32 ratio = 0.0f;
    f32 accel = 0.0f;
    f32 a = 0.0f;
    f32 b = 0.0f;
    f32 turn = 0.0f;
    f32 lim = 0.0f;

    o = (A_003C92E0 *)a0;
    neg = 0;
    m = 0;
    yawp = 0;
    g = o->g;
    yaw0 = o->fF8;
    c = g->c;
    out = 0;
    if (g->s == 0) {
        return;
    }
    s = g->s;
    if (o->fBC == 0xB && (g->f710 & 8)) {
        return;
    }
    base = (u8 *)D_L09_001E009C;
    for (i = 0; i < 7; i++) {
        if (g->f7B4[i] != -1) {
            e = base + (g->f7B4[i] << 8);
            *(s32 *)(e + 0x98) = *(s32 *)(*(u8 **)(e + 0x24) + 0x10);
        }
    }
    if (g->f7B0 != -1) {
        u = ((E_003C92E0 *)(D_L09_001E009C + (g->f7B0 << 8)))->f68;
        if (u->f54 != 0) {
            u->f54->f98 = *(s32 *)(u->f54->f24 + 0x10);
            func_003C7C38(u->f54);
        }
    }
    if (o->f20 == 3) {
        ((H_003C92E0 *)D_001A4BE0)->f25C0->f9C = -1;
        func_003C7C38(((H_003C92E0 *)D_001A4BE0)->f25C0);
    }
    /* FAKEMATCH: c/o->mtx pinned to $4/$5 and the vel copy through a $3 temp, with a volatile barrier before the
     * store, so retail's order (move a0; lq; addiu fp; lwc1 f20; lui/lw s2; jal; sq in the delay slot) comes out. */
    {
        register void *r4 __asm__("$4") = c;
        register void *r5 __asm__("$5") = o->mtx;
        register vu0_q t __asm__("$3") = *(vu0_q *)&((H_003C92E0 *)D_001A4BE0)->vel;
    a = ((H_003C92E0 *)D_001A4BE0)->f2838;
    yawp = &((H_003C92E0 *)D_001A4BE0)->yaw;
    m = (M_003C92E0 *)D_001D52FC;
        __asm__ volatile(""); /* FAKEMATCH: barrier, sq after the m load */
        *(vu0_q *)&vel = t;
        func_0038D5B0(r4, r5);
    }
    if (c->f138 < 0.0f) {
        neg = 1;
    }
    *(vu0_q *)&oldpos = *(vu0_q *)&o->pos;
    for (j = 0; j < 4; j++) {
        vzero_003C92E0(&g->v660[j]);
    }
    accel = s->f0C;
    if (o->f20 == 2) {
        yaw0 = *yawp;
        tmp = vel.x * a * s->f18;
        if (c->f128) {
            tmp = tmp * 0.15f;
        }
        if (neg) {
            *yawp = func_0038DB00(o->fF8, tmp * 0.017453292f * 0.020000001f);
        } else {
            *yawp = func_0038DAB8(o->fF8, tmp * 0.017453292f * 0.020000001f);
        }
        if ((m->f1A0 & 0x40) && !(g->f710 & 8)) {
            g->f78C += 1;
            a = s->f30;
            b = s->f34;
            if (D_001D545C == 0x15CC || D_001D545C == 0xBC2 || D_001D545C == 0x18) {
                if ((m->f1A0 & 4) || (g->f710 & 2)) {
                    if (func_0038CB00_003C92E0(&g->f71E) != 0) { /* per-caller name: the file declares func_0038CB00 void, retail tests its return */
                        g->f710 &= ~2;
                    }
                    a = a + a;
                    accel = s->f10;
                }
            }
            if (m->f1A0 & 4) {
                accel = accel * 0.8f;
            }
            if (g->f713) {
                a = 0.12f;
                b = 0.1f;
                accel = 23.5f;
            }
            func_L01_004482A0(&c->f138, &g->f6D4, accel * 0.020000001f, a * 1.44f, b * 1.44f, s->f2C * 0.00040000002f);
        } else {
            g->f78C -= 2;
        }
        if (!(g->f710 & 1) && (m->f1A0 & 4) && 0.05f < fabs_asm(vel.x)) {
            g->f710 |= 1;
            g->f70C = o->fF8;
            g->f71C = 0;
        }
        if ((((m->f1A0 & 0x80) && !(g->f710 & 8)) || ((g->f710 & 8) && 0.0f < c->f138)) && c->f128 == 0) {
            if (c->f138 <= 0.0f) {
                func_L01_004482A0(&c->f138, &g->f6D4, s->f14 * 0.020000001f, s->f3C * 1.44f, s->f40 * 1.44f, s->f38 * 0.00040000002f);
            } else if ((m->f1A0 & 0x40) && !(g->f710 & 8)) {
                func_L01_004482A0(&c->f138, &g->f6D4, s->f0C * 0.6f * 0.020000001f, s->f30 * 1.44f, s->f34 * 1.44f, s->f2C * 0.00040000002f);
            } else {
                func_L01_004482A0(&c->f138, &g->f6D4, 0.0f, s->f54 * 1.44f, s->f58 * 1.44f, s->f50 * 0.00040000002f);
            }
        }
        if (!(m->f1A0 & 0xC0)) {
            func_L01_004482A0(&c->f138, &g->f6D4, 0.0f, s->f48 * 1.44f, s->f4C * 1.44f, s->f44 * 0.00040000002f);
        }
    } else if (c->f128 == 0) {
        func_L01_004482A0(&c->f138, &g->f6D4, 0.0f, s->f54 * 1.44f, s->f58 * 1.44f, s->f50 * 0.00040000002f);
    }
    if (c->f138 < 0.0f) {
        neg = 1;
        spd = -c->f138;
    } else {
        spd = c->f138;
    }
    if ((neg == 0 && c->f138 < 0.0015f) || (o->f20 != 2 && fabs_asm(c->f138) < 0.0025f)) {
        spd = 0.0f;
        c->f138 = spd;
    }
    ratio = spd / (accel * 0.020000001f);
    if (1.0f < ratio) {
        ratio = 1.0f;
    }
    if (o->f20 != 2) {
        a = s->f70;
    } else if (c->f128) {
        a = s->f74;
    } else {
        tmp = func_L01_004451A8(fabs_asm(vel.x));
        if (g->f710 & 1) {
            g->f71C += 1;
            a = func_003C4088(s->f70, s->f74, tmp);
        } else if (g->f71A < 0x11 && g->f700 < s->f80) {
            a = s->f7C;
        } else if (0.5f < ratio) {
            a = func_003C4088(s->f70, s->f78, tmp);
        } else {
            a = s->f70;
        }
    }
    tmp = func_0038DBA0(o->fF8, func_0038D160(c->vel.x, c->vel.y));
    if (a < g->f6D8) {
        func_003C4138(&g->f6D8, a, g->f700 * 5.0f * 1.44f);
    } else {
        func_003C4138(&g->f6D8, a, g->f700 * 1.44f);
    }
    a = s->f1C * 1.44f;
    b = s->f20 * 1.44f;
    if ((g->f710 & 1) && 17.0f < (f32)g->f71C) {
        if (c->f12A >= 0x16 || ratio < 0.5f || s->f70 * 0.15f <= g->f6D8) {
            tmp = func_0038DBA0(o->fF8, g->f70C);
            g->f710 &= ~1;
            if (g->f71C >= 9 && 0.43633232f < tmp) {
                g->f710 |= 2;
                g->f71E = 0x19;
            }
        }
    }
    turn = func_003C4088(s->f04 * 0.017453292f * 0.020000001f, s->f00 * 0.017453292f * 0.020000001f, ratio);
    lim = (1.0f - ratio) + 1.0f;
    if (1.9f < lim) {
        lim = 1.9f;
    }
    a = a * lim;
    if (neg) {
        a = a * 0.5f;
        turn = turn * 0.5f;
    }
    if (spd < s->f08 * 0.020000001f) {
        tmp = spd / (s->f08 * 0.020000001f);

        if (g->f714) {
            if (tmp < 0.7f) {
                tmp = 0.7f;
            }
        } else {
            if (tmp < 0.25f) {
                tmp = 0.25f;
            }
        }
        tmp = tmp * tmp;
        turn = turn * tmp;
    }
    if (g->f710 & 1) {
        a = a * 1.15f;
        turn = turn * 1.15f;
    }
    if (turn < 0.00034906587f) {
        turn = 0.00034906587f;
    }
    func_003C4138(&g->f6F8, turn, 0.0069813174f);
    if (o->f20 == 2) {
        if (c->f128) {
            if (yaw0 == *yawp) {
                c->fD8 -= c->fD8 * 0.020000001f;
                if (fabs_asm(c->fD8) < 0.001f) {
                    c->fD8 = 0.0f;
                }
                o->fF8 = func_0038DAB8(o->fF8, c->fD8);
            } else {
                tmp = c->fD8;
                func_L01_00448728(&o->fF8, *yawp, &tmp, a, b, g->f6F8, 0);
                if (tmp != 0.0f) {
                    c->fD8 = tmp;
                }
            }
        } else {
            func_L01_00448728(&o->fF8, *yawp, &c->fD8, a, b, g->f6F8, 0);
        }
    } else {
        c->fD8 -= c->fD8 * 0.020000001f;
        if (fabs_asm(c->fD8) < 0.005f) {
            c->fD8 = 0.0f;
        }
        o->fF8 = func_0038DAB8(o->fF8, c->fD8);
    }
    vec_sub_ab(&c->vel, &c->vel, &g->f6A0);
    tmp = 0.0f;
    if (c->f128) {
        a = func_0038D160(c->vel.x, c->vel.y);
    } else {
        tmp = -o->fF4;
        if (neg) {
            a = func_0038DAB8(o->fF8, 3.1415927f);
        } else {
            a = o->fF8;
        }
    }
    func_00382760(&v0, spd, a, tmp);
    func_0038CE20(&v0, &v0, g->f6D8);
    vec_add_ab(&c->vel, &c->vel, &v0);
    if (c->f128) {
        a = 9.0f;
        if (g->f713 == 0) {
            a = s->f24;
        }
        c->vel.z -= a * 0.00040000002f;
        func_L01_0040E728(&c->vel, &c->vel, spd);
    } else {
        c->vel.z -= s->f28 * 0.00040000002f;
        if (c->vel.z < s->f28 * -3.0f * 0.020000001f) {
            c->vel.z = s->f28 * -3.0f * 0.020000001f;
        }
        func_L01_0040E6B8(&c->vel, &c->vel, spd);
    }
    *(vu0_q *)&g->v620 = *(vu0_q *)&c->vel;
    g->f6A0 -= g->f6A0 * 0.07000001f;
    if (fabs_asm(g->f6A0) < 0.001f) {
        g->f6A0 = 0.0f;
    }
    g->f6A4 -= g->f6A4 * 0.07000001f;
    if (fabs_asm(g->f6A4) < 0.001f) {
        g->f6A4 = 0.0f;
    }
    g->f6A8 -= g->f6A8 * 0.07000001f;
    if (fabs_asm(g->f6A8) < 0.001f) {
        g->f6A8 = 0.0f;
    }
    vec_add_ab(&c->vel, &c->vel, &g->f6A0);
    n = func_003D4D00(&o->pos, 4.0f, 0, a0, 0);
    for (i = 0; i < n; i++) {
        if (func_003C4B50(D_L09_001ED940[i]) != 0) {
            if (func_L01_0040E548(D_L09_001ED940[i] + 0x10, &o->pos) < 4.0f) {
                v80.x = func_0038D098(o->fF8) * 0.2f;
                v80.y = func_0038D0B0(o->fF8) * 0.2f;
                v80.z = 0.0f;
                func_L01_00446A70(D_L09_001ED940[i], a0, 0x10000, &o->pos, &v80, 1.0f);
            }
        }
    }
    g->f714 = 0;
    g->f7AF = 0;
    g->f7AF |= ((Probe_003C92E0)func_L09_003C8740)(a0, &o->pos, &c->vel, &v10, fabs_asm(c->f138), 0.2f, &out, 1.5f, 0, &outv[0]);
    g->f7AF |= ((Probe_003C92E0)func_L09_003C8740)(a0, &o->pos, &c->vel, &v10, fabs_asm(c->f138), 0.2f, &out, 1.5f, 1, &outv[1]) << 1;
    g->f7AF |= ((Probe_003C92E0)func_L09_003C8740)(a0, &o->pos, &c->vel, &v10, fabs_asm(c->f138), 0.2f, &out, 1.5f, 2, &outv[2]) << 2;
    /* FAKEMATCH: a0, &v10 and the raw c->f138 pinned to $4/$7/$f12 and tied in one empty asm, so the fourth
     * probe call sets up lw a3; move a0; ...; lwc1 f12; addiu t1; lw t0; abs.s; jal; lw t2 as in retail. */
    {
        register u8 *r4 __asm__("$4") = a0;
        register vu0_v4 *r7 __asm__("$7") = &v10;
        register f32 f12 __asm__("$f12") = c->f138;
        __asm__("" : "+r"(r4), "+r"(r7), "+f"(f12));
        g->f7AF |= ((Probe_003C92E0)func_L09_003C8740)(r4, &o->pos, &c->vel, r7, __builtin_fabsf(f12), 0.2f, &out, 1.5f, 3, &outv[3]) << 3;
    }
    vec_add_ab(&o->pos, &o->pos, &c->vel);
    func_L09_003C8158((u8 *)g);
    if (c->f128) {
        if (!neg) {
            func_0038CE20(&v0, &D_L09_001D9B60, -0.0015f);
            vec_add_ba(&g->v660[0], &g->v660[0], &v0);
            vec_add_ab(&g->v660[1], &g->v660[1], &v0);
        }
        c->f12A += 1;
        if (c->f12A >= 0x12) {
            g->f71A = 0;
        }
    } else {
        g->f71A += 1;
        if (g->f71A > 1000) {
            g->f71A = 1000;
        }
        if (c->f12A >= 0x1A) {
            g->f700 = s->f84;
        }
        func_003C4138(&g->f700, s->f80, s->f88 * 0.020000001f);
        c->f12A = 0;
        g->f6DC = o->pos.z;
    }
    for (j = 0; j < 4; j++) {
        vec_sub_ba(&v0, &D_L09_001DE8D0[j], &D_L09_001DE950);
        func_0038CE90(&v30, &g->v660[j], &v0);
        g->f650 = func_0038DAB8(g->f650, v30.x);
        g->f654 = func_0038DAB8(g->f654, v30.y);
        g->f658 = func_0038DAB8(g->f658, v30.z);
    }
    g->f650 -= g->f650 * 0.40000004f;
    if (fabs_asm(g->f650) < 0.0005f) {
        g->f650 = 0.0f;
    }
    g->f654 -= g->f654 * 0.40000004f;
    if (fabs_asm(g->f654) < 0.0005f) {
        g->f654 = 0.0f;
    }
    g->f658 -= g->f658 * 0.20000002f;
    if (fabs_asm(g->f658) < 0.0005f) {
        g->f658 = 0.0f;
    }
    o->fF0 = func_0038DAB8(o->fF0, g->f650);
    if (0.9f < fabs_asm(o->fF0)) {
        if (o->fF0 < -0.9f) {
            o->fF0 = -0.9f;
            if (g->f650 < 0.0f) {
                g->f650 = 0.0f;
            }
        } else if (0.9f < o->fF0) {
            o->fF0 = 0.9f;
            if (0.0f < g->f650) {
                g->f650 = 0.0f;
            }
        }
    }
    o->fF4 = func_0038DAB8(o->fF4, g->f654);
    if (0.9f < fabs_asm(o->fF4)) {
        if (o->fF4 < -0.9f) {
            o->fF4 = -0.9f;
            if (g->f654 < 0.0f) {
                g->f654 = 0.0f;
            }
        } else if (0.9f < o->fF4) {
            o->fF4 = 0.9f;
            if (0.0f < g->f654) {
                g->f654 = 0.0f;
            }
        }
    }
    o->fF8 = func_0038DAB8(o->fF8, g->f658);
    if (o->f20 == 2) {
        *(vu0_q *)&((H_003C92E0 *)D_001A4BE0)->pos = *(vu0_q *)&o->pos;
        *(vu0_q *)&((H_003C92E0 *)D_001A4BE0)->rot = *(vu0_q *)&o->fF0;
        *(vu0_q *)((u8 *)((H_003C92E0 *)D_001A4BE0)->f25C0 + 0x10) = *(vu0_q *)&o->pos;
        *(vu0_q *)((u8 *)((H_003C92E0 *)D_001A4BE0)->f25C0 + 0xF0) = *(vu0_q *)&o->fF0;
        *(vu0_q *)&((H_003C92E0 *)D_001A4BE0)->campos = *(vu0_q *)&o->pos;
        ((H_003C92E0 *)D_001A4BE0)->campos.z += 0.5f;
    }
    if (g->f7B0 != -1) {
        r = *(u8 **)(D_L09_001E009C + (g->f7B0 << 8) + 0x68);
        if (*(u8 **)(r + 0x54) != 0) {
            *(s32 *)(*(u8 **)(r + 0x54) + 0x98) = 0;
        }
    }
    if (o->f20 == 3) {
        ((H_003C92E0 *)D_001A4BE0)->f25C0->f9C = 0;
        func_003C7C38(((H_003C92E0 *)D_001A4BE0)->f25C0);
    }
    for (i = 0; i < 7; i++) {
        if (g->f7B4[i] != -1) {
            ((E_003C92E0 *)(D_L09_001E009C + (g->f7B4[i] << 8)))->f98 = 0;
        }
    }
}
/* localdecomp:end func_L09_003C92E0 */

/* localdecomp:start func_L09_003CA6A8 */
extern void func_0038D750(void *, s32, f32);


void func_L09_003CA6A8(S_003CA6A8 *p, s32 i) {
    f32 a;
    f32 sign;
    s32 s;
    s32 t;
    f32 v;
    s32 o;
    s32 q;
    s32 r;

    a = p->a[i];
    if (__builtin_fabsf(a - p->c[i]) < 0.0005f) {
        return;
    }
    sign = 1.0f;
    s = 0;
    if (i == 0) {
        s = 8;
    } else if (i == 1) {
        sign = -1.0f;
        s = 0xB;
    }
    v = a * sign;
    p->c[i] = p->a[i];
    o = s << 6;
    q = o + (s32)p;
    q += 0x1F0;
    func_0038D750((void *)q, 0, v);
    q = o + (s32)p;
    q += 0x230;
    func_0038D750((void *)q, 0, -v);
    r = o + (s32)p;
    r += 0x270;
    func_0038D750((void *)r, 0, a * 0.42f);
    t = s + 2;
    *(f32 *)((s32)p + (t << 6) + 0x200) = 1.0f;
    *(f32 *)((s32)p + (t << 6) + 0x204) = 1.0f;
    *(f32 *)((s32)p + (t << 6) + 0x208) = 1.0f - a * 1.15f;
}
/* localdecomp:end func_L09_003CA6A8 */

/* localdecomp:start func_L09_003CA7E8 */
extern void func_0038D750(void *, s32, f32);
extern f32 func_L01_00448728(void *, f32, void *, f32, f32, f32, s32);


void func_L09_003CA7E8(S_003CA7E8 *s0, s32 idx) {
    u8 *s = (u8 *)s0;
    f32 ang;
    f32 sign;
    f32 w;
    s32 k;
    f32 *p;
    f32 *q;
    u8 *t;

    ang = s0->a[idx];
    if (__builtin_fabsf(ang - s0->b[idx]) < 0.001f) {
        return;
    }
    sign = 1.0f;
    k = 0;
    p = 0;
    q = 0;
    if (idx == 2) {
        p = (f32 *)(s + 0x6E0);
        q = (f32 *)(s + 0x6E4);
    } else if (idx == 3) {
        sign = -1.0f;
        k = 4;
        p = (f32 *)(s + 0x6E8);
        q = (f32 *)(s + 0x6EC);
    }
    w = ang * sign;
    s0->b[idx] = s0->a[idx];
    func_0038D750(s0->m[k].f10, 0, w);
    func_L01_00448728(p, w * sign, q, 0.050400004f, 0.072000004f, 0.0f, 0);
    func_0038D750(s0->m[k + 1].f10, 2, *p);
    func_0038D750(s0->m[k + 2].f10, 1, ang * 0.32f);
    t = s + (k + 2) * 64;
    *(f32 *)(t + 0x200) = 1.0f;
    *(f32 *)(t + 0x204) = 1.0f;
    *(f32 *)(t + 0x208) = 1.0f - ang * 1.15f;
}
/* localdecomp:end func_L09_003CA7E8 */

/* localdecomp:start func_L09_003CA998 */
#include "vu0.h"

__asm__(".extern D_L09_001DE9A0, 4");
extern f32 D_L09_001DE9A0;
__asm__(".extern D_L09_001DE9A4, 4");
extern f32 D_L09_001DE9A4;
__asm__(".extern D_L09_001DE9A8, 4");
extern f32 D_L09_001DE9A8;
__asm__(".extern D_L09_001DE9B0, 4");
extern f32 D_L09_001DE9B0;
__asm__(".extern D_L09_001DE9B4, 4");
extern f32 D_L09_001DE9B4;
extern f32 D_L09_001A6E40[];
extern void func_003A52A0(s32, s32, void *);
extern float func_003824E0(float, float);
extern void func_0038CE20(void *, void *, f32);
extern int func_00382498(int, int);
extern void func_L09_003C7DF8(u8*a0, f32*a1, s32 n2, s32 n3, s32 n1);
extern s32 func_0038CAD0(void *);
extern float func_0038DAB8(float, float);
extern f32 func_L01_00448728(void*, f32, void*, f32, f32, f32, s32);
extern void func_003C3FC0(void *, void *);
extern void func_L09_003CA6A8(S_003CA6A8*p, s32 i);
extern void func_L09_003CA7E8(S_003CA7E8*s0, s32 idx);
void func_L09_003CA998(M_003CA998 *m) {
    V_003CA998 v0;
    V_003CA998 v1;
    P_003CA998 *p = m->f68;
    G_003CA998 *g = p->f6D0;

    if (m->fBC == 11) {
        if (g->f2E8 >= 0x94) {
            if (g->f2E8 == 0x96) {
                func_003A52A0(10, 0, m);
            }
            func_0038CE20(&v0, &m->fC0, func_003824E0(-1.5f, 1.5f));
            func_0038CE20(&v1, &m->fD0, func_003824E0(-1.5f, 1.5f));
            vec_add_ba(&v0, &v0, &v1);
            func_0038CE20(&v1, &m->fE0, func_003824E0(-1.0f, 0.0f));
            vec_add_ab(&v0, &v0, &v1);
            func_L09_003C7DF8(m, &v0, 5, func_00382498(0x14, 0x23), 2);
        }
        m->fF0 += 0.003f;
        m->fF4 += 0.003f;
        m->f18 -= 0.01f;
        g->f310 = 0.0f;
        qzero(&g->f270);
        func_0038CAD0(&g->f2E8);
    }
    p->f6F4 = g->f310 * D_L09_001DE9A0;
    p->f6F0 = func_0038DAB8(p->f6F0, p->f6F4);
    if (m->f20 == 2) {
        func_L01_00448728((s32)&p->f74C, D_L09_001A6E40[0] * D_L09_001DE9A8, (s32)&p->f750,
                          D_L09_001DE9B0 * 0.017453292f * 0.00040000002f, D_L09_001DE9B4 * 0.017453292f * 0.00040000002f, 0.0f, 0);
        if (D_L09_001DE9A4 < p->f74C) {
            p->f74C = D_L09_001DE9A4;
        }
        if (p->f74C < -D_L09_001DE9A4) {
            p->f74C = -D_L09_001DE9A4;
        }
    }
    qzero(&v0);
    v0.x = p->f6F0;
    v0.y = p->f74C;
    func_003C3FC0(p->f2B0, &v0);
    qzero(&v0);
    v0.x = p->f6F0;
    v0.y = -p->f74C;
    func_003C3FC0(p->f3B0, &v0);
    func_L09_003CA6A8(p, 0);
    func_L09_003CA6A8(p, 1);
    func_L09_003CA7E8(p, 2);
    func_L09_003CA7E8(p, 3);
}
/* localdecomp:end func_L09_003CA998 */
