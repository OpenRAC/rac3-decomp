#include "common.h"
#include "vu0.h"

typedef struct {
    u8 p0[0xE];
    u8 b14;
} T_44F090;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
} E_0044F2E8;
typedef int s128_44FB80 __attribute__((mode(TI)));
typedef union {
    s128_44FB80 q;
    f32 f[4];
} Vec_0044FB80;


/* localdecomp:start func_L01_00452310 */

extern T_44F090 *func_00382348(void *m);
extern void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                          f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                          s32 h, s32 k);

void func_L01_00452310(void *m, s32 a, void *b, s32 c, s32 d, f32 x0, f32 x1, f32 x2,
                   f32 x3, f32 x4, u8 e, f32 x5, f32 x6, s32 f, s32 g) {
    T_44F090 *t = func_00382348(m);

    if (t != 0 && t->b14 == 2) {
        return;
    }
    func_L01_00451FE0(m, a, b, x1, x2, x3, x4, e, x5, x6, f, g, c, d, x0, 1.0f, 0, 3);
}
/* localdecomp:end func_L01_00452310 */

LINKER_REMNANT("asm/levels", func_L01_00452448);

/* localdecomp:start func_L01_00452460 */

extern u8 *func_003C24B0(s32, s32);
extern void func_003C7C38(u8 *);

u8 *func_L01_00452460(u8 *src, s32 id, s32 type) {
    u8 *m;
    long t;

    m = func_003C24B0(id, 128);
    if (m != 0) {
        *(s16 *)(m + 50) = 255;
        m[49] = 1;
        *(f32 *)(m + 44) *= *(f32 *)(src + 44) / *(f32 *)(*(u8 **)(src + 36) + 36);
        *(u128_t *)(m + 16) = *(u128_t *)(src + 16);
        *(u128_t *)(m + 240) = *(u128_t *)(src + 240);
        t = *(long *)(src + 56);
        m[48] = type;
        *(s16 *)(m + 52) = 0;
        *(long *)(m + 56) = t;
        func_003C7C38(m);
        return m;
    }
    return 0;
}
/* localdecomp:end func_L01_00452460 */

/* localdecomp:start func_L01_00452508 */
extern E_0044F2E8 D_L01_002D15F0[];

void func_L01_00452508(void) {
    E_0044F2E8 *e = D_L01_002D15F0;
    if (e->x0 == 0) {
        e->xC += 1;
        if (e->xC > 10) {
            e->xC = 10;
        }
    } else {
        e->xC = 0;
    }
    if (e->x8 != 0) {
        e->x8 -= 1;
        if (e->x8 == 0) {
            e->x0 = 0;
        }
    }
}
/* localdecomp:end func_L01_00452508 */

/* localdecomp:start func_L01_00452560 */

extern E_0044F2E8 D_L01_002D15F0[];

extern s32 func_00381FF0(s32);
extern void func_L01_004366A0(s32, s32);

s32 func_L01_00452560(s32 i, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2) {
    E_0044F2E8 *e = &D_L01_002D15F0[i];

    if (e->x0 == a1 && e->x14 == t1 && e->x18 == t2 && e->x4 == a2) {
        if (a2 != 0) {
            func_L01_004366A0(func_00381FF0(a2), a3);
        }
        e->x8 = a3;
        e->x4 = a2;
        e->x14 = t1;
        e->x18 = t2;
        return 2;
    }
    if (e->x0 == 0) {
        if (a2 != 0) {
            func_L01_004366A0(func_00381FF0(a2), a3);
        }
        e->x8 = a3;
        e->x0 = a1;
        e->x4 = a2;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00452560 */

/* localdecomp:start func_L01_00452658 */
extern E_0044F2E8 D_L01_002D15F0[];
extern void func_L01_004366E0(void);

s32 func_L01_00452658(s32 a0, s32 a1) {
    E_0044F2E8 *e = &D_L01_002D15F0[a0];
    if (e->x0 == a1) {
        e->x8 = 0;
        e->x0 = 0;
        func_L01_004366E0();
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00452658 */

/* localdecomp:start func_L01_004526A0 */
extern u8 D_001426E0[];
extern s32 func_L01_00452740(void);

s32 func_L01_004526A0(s32 n) {
    s32 max = func_L01_00452740();
    s32 v = D_001426E0[69] + n;
    if (max < v) {
        return 0;
    }
    D_001426E0[69] = v;
    return 1;
}
/* localdecomp:end func_L01_004526A0 */

/* localdecomp:start func_L01_004526E8 */
extern u8 D_00142725 __attribute__((section(".data")));

/* from rac2-decomp's func_002B0D60, renamed */
s32 func_L01_004526E8(void) { return D_00142725; }
/* localdecomp:end func_L01_004526E8 */

/* localdecomp:start func_L01_004526F8 */
extern s32 func_L01_00452740(void);
extern s32 func_L01_004526E8(void);

s32 func_L01_004526F8(void) {
    s32 v = func_L01_00452740();
    v -= func_L01_004526E8();
    if (v < 0) {
        v = 0;
    }
    if (v > 40) {
        v = 40;
    }
    return v;
}
/* localdecomp:end func_L01_004526F8 */

/* localdecomp:start func_L01_00452740 */
extern s32 func_L01_004527A0(s32);

s32 func_L01_00452740(void) {
    s32 i;
    s32 sum = 0;
    for (i = 0; i < 37; i++) {
        sum += func_L01_004527A0(i);
    }
    if (sum < 0) {
        sum = 0;
    }
    if (sum > 40) {
        sum = 40;
    }
    return sum;
}
/* localdecomp:end func_L01_00452740 */

/* localdecomp:start func_L01_004527A0 */
extern u8 D_001BBB18[][8];
s32 func_L01_004527A0(s32 a0) {
    u8 *p = D_001BBB18[a0];
    s32 n = 0;
    s32 i;
    for (i = 7; i >= 0; i--) {
        if (*p++) n++;
    }
    if (n < 0) n = 0;
    if (n > 40) n = 40;
    return n;
}
/* localdecomp:end func_L01_004527A0 */

/* localdecomp:start func_L01_004527F0 */
extern s32 D_L01_002E9D30[];

s32 func_L01_004527F0(u32 a0) {
    if (a0 < 36) {
        return D_L01_002E9D30[a0];
    }
    return 0;
}
/* localdecomp:end func_L01_004527F0 */

/* localdecomp:start func_L01_00452818 */
extern u8 D_001D54B0[] __attribute__((section(".sdata")));

/* from rac2-decomp's func_002B0E90, renamed */
int func_L01_00452818(void)
{
    int count = 0;
    int i;
    for (i = 0; i < 32; i++) {
        if (D_001D54B0[i] != 0) {
            count++;
        }
    }
    if (count < 0) {
        count = 0;
    }
    if (count > 30) {
        count = 30;
    }
    return count;
}
/* localdecomp:end func_L01_00452818 */

/* localdecomp:start func_L01_00452860 */
typedef union { u8 b[0x1B0]; u8 *ptr[0x6C]; } T_00452860;
extern T_00452860 D_L01_00221098;
extern s32 D_L01_001D66B0[2];
extern u8 *func_L01_00449020(void *);
extern s32 func_0038CAD0(void *);
extern f32 func_003824E0(f32, f32);
extern void func_L01_00446748(void *, void *, s32, f32);
extern void func_L01_00446978(void *, void *);
extern s32 func_003C2B88(void *, s32);
extern s32 func_00382468(s32);
extern void func_00382580(void *, f32, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_004637C8(void *, void *, u32, u32, s32, s32, s32, s32);
extern s32 func_L01_00447938(void *, s32, void *, s32, f32);
extern void func_L01_004C7D98(void *, void *);
extern void func_0038CDF8(void *, void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);

s32 func_L01_00452860(u8 *self, u8 *e, u8 *o) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 arr[10];
    u8 *p;
    u8 *sc;
    u8 *r;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    f32 f;

    if (e == 0) {
        return 0;
    }
    if (self == 0) {
        return 0;
    }
    p = func_L01_00449020(self);
    if (p == 0 && o == 0) {
        return 0;
    }
    if (o != 0) {
        p = o;
    }
    if (e[0x2F] == 0) {
        return 1;
    }
    *(u16 *)(p + 0x1E) = *(u16 *)(p + 0x1E) + 1;
    if (func_0038CAD0(e + 0x38) != 0) {
        *(u16 *)(p + 0x1E) = 0;
        e[0x35] = 1;
        e[0x2F] = 0;
    }
    if (*(u8 **)(p + 0x10) != 0 && *(s16 *)(*(u8 **)(p + 0x10) + 0xAA) != 0 && *(s16 *)(p + 0x16) == 0) {
        *(s16 *)(p + 0x16) = 1;
    }
    if (*(s16 *)(p + 0x16) > 0 || (*(u8 **)(p + 0x10) != 0 && *(s16 *)(*(u8 **)(p + 0x10) + 0xAA) == 0)) {
        *(u16 *)(p + 0x16) = *(u16 *)(p + 0x16) + 1;
    }
    if (0.0f < *(f32 *)e) {
        if (*(u8 **)(p + 0x10) != 0 && *(s16 *)(*(u8 **)(p + 0x10) + 0xAA) == 0) {
            f = (f32)*(s16 *)(p + 0x16);
            if ((func_003824E0(90.0f, 150.0f) * 5.0f + 2.0f) / 6.0f < f) {
                func_L01_00446748(&a, self, 0x10000, 1500.0f);
                func_L01_00446978(self, &a);
            }
        }
        if (*(f32 *)e <= 1.0f) {
            func_L01_00446748(&a, self, 0x10000, 1500.0f);
            func_L01_00446978(self, &a);
        }
        if (*(s16 *)(p + 0x1E) >= 0xFB) {
            *(f32 *)e = *(f32 *)e - (f32)*(s16 *)(e + 4) * 0.002f;
        }
    } else {
        func_L01_00446748(&a, self, 0x10000, 1500.0f);
        func_L01_00446978(self, &a);
    }
    n = func_003C2B88(self, 0);
    if (n != 0) {
        sc = (u8 *)0x70000000;
        for (i = 0; i < n; i++, sc += 0x20) {
            if (func_00382468(2) == 0) {
                continue;
            }
            if (*(f32 *)(sc + 0x1C) == 0.0f) {
                a = *(vu0_v4 *)sc;
                a.w = 1.0f;
                func_00382580(&b, 0.0f, *(f32 *)(sc + 0xC));
                vec_add_ab(&a, &a, &b);
                r = func_L01_004637C8(&a, D_L01_001D66B0, 0x3005A182, 0x5A182, (func_00382498(10, 0x12) * 5 + 2) / 6, 0x4B, 0x78, 1);
                if (r != 0) {
                    r[3] = 0x44;
                    k = func_00382468(4);
                    if (k == 0) {
                        r[2] = *D_L01_00221098.ptr[0x5C / 4];
                    } else if (k == 1) {
                        r[2] = *D_L01_00221098.ptr[0x1A4 / 4];
                    } else {
                        r[2] = *D_L01_00221098.ptr[0x88 / 4];
                    }
                }
            } else {
                a = *(vu0_v4 *)sc;
                b = *(vu0_v4 *)(sc + 0x10);
                a.w = 1.0f;
                b.w = 1.0f;
                func_0038CDF8(&c, &a, &b, func_003824E0(0.0f, 1.0f));
                c.x = c.x + func_003824E0(-*(f32 *)(sc + 0xC) * 0.4f, *(f32 *)(sc + 0xC) * 0.4f);
                c.y = c.y + func_003824E0(-*(f32 *)(sc + 0xC) * 0.4f, *(f32 *)(sc + 0xC) * 0.4f);
                c.z = c.z + func_003824E0(-*(f32 *)(sc + 0xC) * 0.4f, *(f32 *)(sc + 0xC) * 0.4f);
                r = func_L01_004637C8(&c, D_L01_001D66B0, 0x3005A182, 0x5A182, (func_00382498(10, 0x12) * 5 + 2) / 6, 0x4B, 0x78, 1);
                if (r != 0) {
                    r[3] = 0x44;
                    k = func_00382468(4);
                    if (k == 0) {
                        r[2] = *D_L01_00221098.ptr[0x5C / 4];
                    } else if (k == 1) {
                        r[2] = *D_L01_00221098.ptr[0x1A4 / 4];
                    } else {
                        r[2] = *D_L01_00221098.ptr[0x88 / 4];
                    }
                }
            }
        }
        return 1;
    }
    n = func_L01_00447938(self, 10, arr, 0xFFFF, 7.0f);
    if (n != 0) {
        for (j = 0; j < n; j++) {
            func_L01_004C7D98(self + 0x10, &a);
            func_0038CE20(&a, &a, func_003824E0(-0.05f, 0.05f));
            r = func_L01_004637C8(&arr[j], &a, 0x3005A182, 0x5A182, (func_00382498(10, 0x19) * 5 + 2) / 6, 0x2D, 0x5A, 1);
            if (r != 0) {
                r[3] = 0x44;
                k = func_00382468(4);
                if (k == 0) {
                    r[2] = *D_L01_00221098.ptr[0x5C / 4];
                } else if (k == 1) {
                    r[2] = *D_L01_00221098.ptr[0x1A4 / 4];
                } else {
                    r[2] = *D_L01_00221098.ptr[0x88 / 4];
                }
            }
        }
    }
    return 1;
}
/* localdecomp:end func_L01_00452860 */

/* localdecomp:start func_L01_00452E60 */


extern s32 func_003D3CB0(Vec_0044FB80 *, Vec_0044FB80 *, s32, u8 *, s32);
extern u16 func_003D5630(void);

void func_L01_00452E60(u8 *m, u8 *o) {
    Vec_0044FB80 top;
    Vec_0044FB80 bot;
    u8 *p;

    *(s16 *)(o + 58) = -1;
    if (o[73] == 0) {
        return;
    }
    p = *(u8 **)(*(u8 **)(m + 104) + 28);
    if (p != 0) {
        if (*(f32 *)(m + 24) - *(f32 *)(p + 144) < 0.5f) {
            *(s16 *)(o + 58) = *(u16 *)(p + 216);
        }
        return;
    }
    bot.q = top.q = *(s128_44FB80 *)(m + 16);
    top.f[2] += 1.0f;
    bot.f[2] -= 0.5f;
    if (func_003D3CB0(&top, &bot, 31, m, 0) != 0) {
        *(s16 *)(o + 58) = func_003D5630();
    }
}
/* localdecomp:end func_L01_00452E60 */

/* localdecomp:start func_L01_00452F30 */
s32 func_L01_00452F30(s32 a0, u8 *a1) {
    s32 s;
    if (a1[0x49] != 0 && *(u16 *)(a1 + 0x4A) != 0) {
        s = *(s16 *)(a1 + 0x3A);
        if (s != -1 && ((*(u16 *)(a1 + 0x4A) >> s) & 1)) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00452F30 */

/* localdecomp:start func_L01_00452F78 */
extern s32 func_L01_00452FB0();

void func_L01_00452F78(char *a0, int a1, int a2, int a3) {
    func_L01_00452FB0(a0, *(int *)(*(char **)(a0 + 104) + 16), a1, a2, a3);
}
/* localdecomp:end func_L01_00452F78 */

/* localdecomp:start func_L01_00452FB0 */
/* Applies a hit to an object: subtracts the damage from its health, grades the hit and starts the
 * hit reaction. rac2's moby_apply_damage_to_object_pal (src/pal/game/002B1A50-cc-g8.c) plus rac3's
 * extras (the 0xA hit type, the 0x1B39/0x19DB/0x1843 special cases, the record 0x37 check,
 * func_L01_00459BE8, the 0xB4/0xBC/delayed gate). */
typedef struct { u8 pad0; u8 active; u8 pad2[0x4E]; f32 scale; u8 pad54[0x9C]; } Weapon_00452FB0;

extern u8 D_001425C0[];
extern Weapon_00452FB0 D_L01_002C5600[];
extern u8 D_001A4C60[];
extern s32 D_L01_001DFB40;
extern s32 D_L01_001DFB40_00452FB0;
__asm__(".extern D_L01_001DFB40_00452FB0, 16");
extern u8 *D_L01_001E001C __attribute__((section(".sdata")));
extern void func_L01_0044ABD0(void *, void *);
extern u8 *func_L01_00447490(void *, s32, s32);
extern s32 func_0038CB00(void *);
extern s32 func_0038CAD0(void *);
extern f32 func_L01_004474E8(void *, void *);
extern void func_L01_00455E18(void *, void *, void *);
extern void func_L01_00459BE8(void *, f32, s32);
extern f32 func_L01_004510F8(void *, void *, s32);
extern void func_L01_00451048(void *, void *, void *, s32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003C56E0(void *, void *, void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00454370(void *, void *);
extern void func_003C4A40(void *, void *);

#define F(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define I(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define P(p, o) (*(u8 **)((u8 *)(p) + (o)))
#define H(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define UH(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define U(p, o) (*(u8 *)((u8 *)(p) + (o)))

s32 func_L01_00452FB0(u8 *object, u8 *state, s32 special, s32 flag, s32 delayed) {
    f32 vector[4] __attribute__((aligned(16)));
    u8 *health, *callback, *hit;
    f32 original, damage;
    s32 result = 0;
    s32 timeout;
    s32 fatal;
    s32 apply;

    if (!(UH(object, 0x34) & 0x20)) return 0;
    health = P(P(object, 0x68), 0);
    callback = P(P(object, 0x68), 0x20);
    if (!state || !health) return 0;
    func_L01_0044ABD0(object, state);
    func_L01_00452E60(object, state);
    original = 0.0f;
    hit = func_L01_00447490(object, flag ? 1 : 0x10000, 0);
    if (!func_0038CB00(health + 6)) hit = 0;
    func_0038CAD0(state + 0xBC);
    fatal = 0;
    if (hit) {
        original = F(hit, 0x2C);
        if (U(hit, 0x28) == 0xA) fatal = 1;
        if (fatal && H(object, 0xAA) == 0x1B39 && F(health, 0) <= 0.0f) fatal = 0;
        if (F(state, 0xA8) != 0.0f && P(hit, 0x20) && H(object, 0xAA) == H(P(hit, 0x20), 0xAA))
            F(hit, 0x2C) *= F(state, 0xA8);
        if (special) F(hit, 0x2C) *= F(state, 0xAC);
    }
    damage = func_L01_004474E8(object, hit);
    U(object, 0xA8) = 255;
    if (func_L01_00452F30((s32)object, state) || F(object, 0x18) < F(state, 0x40)) {
        damage = F(health, 0);
        hit = 0;
    }
    if (!fatal) F(health, 0) -= damage;
    if ((D_L01_002C5600 + D_001425C0[0x37])->active && hit) {
        u8 *attacker = P(hit, 0x20);
        if (attacker && (UH(attacker, 0x34) & 0x20) && P(attacker, 0x68)) {
            u8 *other = P(P(attacker, 0x68), 0);
            if (other && U(other, 0x2F) && F(health, 0) <= H(health, 4) * 0.75f) U(health, 0x2F) = 1;
        }
    }
    if (callback) func_L01_00455E18(object, callback, health);
    if (damage == 0.0f) return 0;
    func_L01_00459BE8(object, damage, U(health, 0x17));
    H(state, 0x70) = -1;
    if (hit && P(hit, 0x20)) H(state, 0x70) = (P(hit, 0x20) - D_L01_001E001C) >> 8;
    if (damage * (D_L01_002C5600 + D_001425C0[U(health, 0x17)])->scale >= H(health, 4) * F(state, 0x58)) timeout = 90;
    else timeout = 300;
    if (!U(state, 0x77) && abs_asm(D_L01_001DFB40_00452FB0 - I(state, 0x44)) > (timeout * 5 + 2) / 6) {
        if (damage < H(health, 4) * F(state, 0x58)) damage = H(health, 4) * F(state, 0x58);
    }
    if (fatal) {
        result = 3;
    } else {
        if (F(health, 0) <= 0.0f) result = 4;
        else if (damage >= H(health, 4) * F(state, 0x5C)) result = 3;
        else if (damage >= H(health, 4) * F(state, 0x58)) result = 2;
        else if (damage != 0.0f && !U(state, 0x77) && hit && P(hit, 0x20) && H(P(hit, 0x20), 0xAA) == 0x47) result = 2;
        else if (original != 0.0f) result = 1;
        if (F(health, 0) <= 0.0f && H(object, 0xAA) == 0x19DB) result = 5;
        if (hit && P(hit, 0x20) && H(P(hit, 0x20), 0xAA) == 0x1843 && !I(state, 0xB8)) {
            if (F(health, 0) <= 0.0f) result = 4;
            else result = 2;
        }
        if (special && (u32)(result - 1) <= 2) result = 6;
    }
    if (result >= 2 && hit && U(health, 0x17) == 9) {
        damage = func_L01_004510F8(object, hit + 0x10, 0);
        vec_sub_ab(hit + 0x10, object + 0x10, D_001A4C60);
        func_L01_00451048(object, hit + 0x10, hit + 0x10, 0, damage);
    }
    if (!result || (UH(state, 0x38) & 3)) return 0;
    if (U(object, 0x95) == U(state, 0x48) && result < 4) {
        if (U(state, 0x75)) return 0;
        if (U(state, 0x1A) < 2) return 0;
    }
    if (hit && (I(hit, 0x30) & 1)) {
        *(vu0_q *)vector = *(vu0_q *)(hit + 0x10);
    } else {
        func_0038CE20(vector, object + 0xC0, -1.0f);
        vector[2] = 1.0f;
        vector[3] = 5627.925f;
    }
    apply = 1;
    if (I(state, 0xB4) & 1) {
        if ((U(state, 0x10) == 255 || U(object, 0x20) == U(state, 0x10)) &&
            (U(state, 0x48) == 255 || U(object, 0x95) == U(state, 0x48))) {
            if (result != 4) apply = 0;
        }
    }
    if ((I(state, 0xBC) || delayed) && !(F(health, 0) <= 0.0f)) goto rejected;
    if (apply) {
        if (func_003C56E0(object, state, vector, result, -1)) {
            I(state, 0x44) = D_L01_001DFB40;
            if (U(state, 0x48) != 255 && U(state, 0x48) != 0) {
                func_L01_004450F0(object, U(state, 0x10), U(state, 0x48));
            } else if (U(state, 0x10) != 255 && U(state, 0x10) != 0) {
                func_L01_004450F0(object, U(state, 0x10), -1);
            }
            U(state, 0x1A) = 0;
            func_L01_00454370(object, state);
        }
    } else {
    rejected:
        U(state, 7) = 255;
        func_003C4A40(object, state);
    }
    return result;
}
#undef F
#undef I
#undef P
#undef H
#undef UH
#undef U
/* localdecomp:end func_L01_00452FB0 */

LINKER_REMNANT("asm/levels", func_L01_004536E8);
