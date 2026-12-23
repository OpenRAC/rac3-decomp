#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union Mo_ { u8 b[0x100]; s8 c[0x100]; s16 h[0x80]; u16 uh[0x80]; s32 i[0x40]; u32 u[0x40]; f32 f[0x40]; void *p[0x40]; union Mo_ *mp[0x40]; u128_t q[0x10]; } Mo;
typedef union Pv_ { u8 b[0x400]; s8 c[0x400]; s16 h[0x200]; u16 uh[0x200]; s32 i[0x100]; u32 u[0x100]; f32 f[0x100]; void *p[0x100]; Mo *mp[0x100]; u128_t q[0x40]; } Pv;
typedef union { f32 f[4]; s32 i[4]; u128_t q; } __attribute__((aligned(16))) V4;
typedef struct { V4 pos; V4 dir; f32 f20[16]; } Beam;
typedef union { u8 b[0x3000]; s16 h[0x1800]; s32 i[0xC00]; f32 f[0xC00]; } GBig;
typedef union { u8 *p[0x100]; } PtrTab;
typedef struct { u8 pad[0xD0]; u8 on; u8 pad1[0xB]; union Mo_ *owner; } Chan;

/* localdecomp:start func_L20_003AF880 */
/* func_L20_003AF880: the final boss's per-frame update (Nefarious's ship / its two arm mobys at pvar
   0x2E0/0x2E4): a switch on the boss mode (m+0x95, 0-5) and one on its state (m+0x20, 1-14) with
   particle bursts (func_L01_0046A610 / func_L01_004713C8), the 30-argument explosion call
   func_L01_003303B8 and sound slots in D_001A30B0 (0x80-byte records, owner at +0xDC, live flag at
   +0xD0). Written from retail by hand (Opus, 2026-11-14); m2c had failed on it.
   Near miss: 2421 of 2423 instructions; 2396 (98.9 percent) equal when aligned with registers
   ignored. Needs "-mvu0-use-vf0-vf2 ... @ps2as" on src/levels/20_final_boss/L20_003AF880.c and
   include/vu0.h; the later C functions of the file declare func_0038CAD0/func_0038CB00 as s32 too.
   What mattered:
   - all vectors are function-scope locals (gcc 2.95 never shares stack slots between blocks): 0x90,
     0xA0, a 0x60-byte union at 0xB0 (the beam record copied from D_L20_002C5280 in mode 3, and the
     vectors 0xB0..0x100 of the other states), a 4-row matrix at 0x110 and 0x150; case 1's and
     case 14's vC0/vD0 read uninitialised slots, as retail does;
   - case order 1, 3, 6, 7, 8, 11, 10, 9, 12, 13, 14 (retail's layout; 8 and 11 cross-jump into
     9 and 10);
   - D_001A4BE0, D_001CCFD0, D_001A30B0, D_L20_001E2E80 and D_L20_00220258 as aggregates with
     .extern size hints (lui/addiu base + offset loads);
   - the particle pointer is one u8 * variable: the vector address, then the call's result
     (retail's $s0); the random int argument in a variable before the call; func_L01_0046A610 takes
     (void *, f32, f32, f32, void *, s32, s32, s32, s32, f32, f32);
   - constants retail builds at run time (1680000 * 2.4f is inexact, so not folded) and the
     one-ulp-off ones (0.0200000014f, 1.60000014f, 0.100000009f, 0.140000015f, 1.00000012f).
   Left (about 28 small hunks):
   - mode 3: retail reloads m+0x96 for every test (and again for the subtraction); this C keeps
     it in a register (one instruction short);
   - case 1's loop: retail's vadd has D0 in vf1 and the sum in vf2 (vf1/vf2 swapped here), and a
     nop before the loop head;
   - argument set-up order around func_L01_0046A610 (the D_L20_001D66B0 lui) and
     func_L01_004713C8 (a0 before t0) in cases 13/14. */
#include "vu0.h"
/* Stores a + b in dest for x, y and z (w comes from a), loading b before a. */
static __inline__ void vec_add_bt(void *dest, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(qa) : "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dest) : "j"(qa));
}

extern GBig D_001A4BE0;
extern GBig D_001CCFD0;
__asm__(".extern D_001A4BE0, 16");
__asm__(".extern D_001CCFD0, 16");
extern Mo *D_L20_001E029C;
extern f32 D_L20_001DFB50;
extern GBig D_L20_001E2E80;
__asm__(".extern D_L20_001E2E80, 16");
extern char D_L20_001E9980[];
extern Beam D_L20_002C5280;
extern char D_L20_001D66B0[] __attribute__((section(".sdata")));
extern u8 *D_L20_002203C8[];

extern PtrTab D_L20_00220258;
__asm__(".extern D_L20_00220258, 16");
extern u8 *func_00382348(void *);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_00382580(void *, f32, f32);
extern s32 func_0038CAD0(void *);
extern s32 func_0038CB00(void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_00392B20();
extern s32 func_00392C78(void *);
extern s32 func_003A0EC0(s32, s32, s32, s32, u8 *);
extern void func_003A1798(void);
extern void func_003A2B68(s32, s32);
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003C2880(void *);
extern void func_003C2EC0(void *, s32, void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_003C4098(void *, void *, void *, f32);
extern void func_003C7958(void *, s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00356C90(void *);
extern void func_L01_003B1350(void *);
extern void func_L01_003B84E8(void *);
extern void func_L01_00404808(void *, void *);
extern f32 func_L01_004395E0(void *);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_00443B88(f32 *, f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_L01_00447878(f32 *, f32 *, f32 *, f32, f32);
extern s32 func_L01_0044E1B8(void *, f32);
extern s32 func_L01_00454370(void *, void *);
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_004561E0(void *);
extern s32 func_L01_00456250(void *);
extern s32 func_L01_0045BD10(void *, f32);
extern u8 *func_L01_0046A610(void *, f32, void *, s32, s32, s32, s32, f32, f32, f32, f32);
extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern s32 func_L01_004BA800(void);
extern s32 func_L03_00433C70(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern void func_L07_003E3C90(void *, void *, void *, s32, s32, s32, f32, f32, f32);
extern s32 func_L20_003B1E58();
extern void func_L20_003B24B0(s32);
extern void func_L20_003B24F0(u8 *);
extern void func_L20_003B2618(void *, s32, s32, s32);
extern void func_L20_004026A0(void *);

extern Chan D_001A30B0;
__asm__(".extern D_001A30B0, 16");
extern s32 D_L20_001DFD40;
extern s32 D_L20_001E9BD8[];
extern f32 D_L20_001DE2F8;
extern f32 D_L20_001DE2FC;
extern f32 D_L20_001DE300;
__asm__(".extern D_L20_001DE2F8, 4");
__asm__(".extern D_L20_001DE2FC, 4");
__asm__(".extern D_L20_001DE300, 4");
extern void func_L20_003B2698(void);
extern void func_L20_003B2960(void);
extern void func_L20_003F21A8(void *, void *, void *, void *);
extern void func_L20_003F27E8(void *, void *, void *, s32, f32, f32);
extern void func_L20_003F4320(void *, f32, f32);



#define SND(h) ((Chan *)((u8 *)&D_001A30B0 + (h) * 0x80))


/* Per-frame update of the final boss and its two part mobys (pvars +0x2E0 and +0x2E4): runs the
   phase logic by sub-state, including the defeat sequence, then the current attack by state, and
   queues its glow drawing. */
void func_L20_003AF880(Mo *moby) {
    Pv *pvars = moby->p[0x68 / 4];
    s32 vehicle_hurt;
    V4 v90, vA0;
    union {
        Beam b;
        struct { V4 b0, c0, d0, e0, f0, x100; } s;
    } u;
    V4 v110[4];
    V4 v150;
    s32 spin;
    u8 *particle;

    if (func_L20_003B1E58() != 0) {
        func_003C2880(moby);
        return;
    }
    vehicle_hurt = 0;
    if (D_001A4BE0.i[0x19E0 / 4] != 0) {
        f32 *p = (f32 *)func_00382348((void *)D_001A4BE0.i[0x19E0 / 4]);
        if (p != 0) {
            f32 f = *p;
            if (pvars->f[0x394 / 4] != f) {
                if (f < pvars->f[0x394 / 4]) {
                    vehicle_hurt = 1;
                }
                pvars->f[0x394 / 4] = f;
            }
        }
    } else {
        pvars->f[0x394 / 4] = 0.0f;
    }
    if ((vehicle_hurt != 0) || ((D_001A4BE0.i[0x2808 / 4] != 0) && (D_001A4BE0.i[0x19E0 / 4] == 0))) {
        if ((func_00382468(10) == 0) && (moby->b[0x95] == 2)) {
            func_L01_003B84E8(moby);
        }
    }
    /* Sub-state is the phase: 4 waits to be triggered, 0 to 2 are the fight, 3 is the defeat and
       5 is what follows it. */
    switch (moby->b[0x95]) {
    case 5:
        if (func_L01_004BA800() == 0) {
            func_003A0EC0(9, 1, 0, 0, 0);
        }
        break;
    case 4:
        if (func_L01_00456250(moby) != 0) {
            Mo *c;
            func_L20_003B2618(moby, 2, 0, 0);
            c = moby->mp[0x24 / 4];
            moby->uh[0x34 / 2] &= 0xFFBE;
            moby->uh[0x34 / 2] |= c->uh[0x44 / 2] & 0x1000;
            moby->i[0x98 / 4] = c->i[0x10 / 4];
            pvars->mp[0x2E4 / 4]->uh[0x34 / 2] &= 0xFFBE;
            pvars->mp[0x2E4 / 4]->uh[0x34 / 2] |= pvars->mp[0x2E4 / 4]->mp[0x24 / 4]->uh[0x44 / 2] & 0x1000;
            pvars->mp[0x2E4 / 4]->i[0x98 / 4] = pvars->mp[0x2E4 / 4]->mp[0x24 / 4]->i[0x10 / 4];
            pvars->mp[0x2E0 / 4]->uh[0x34 / 2] &= 0xFFBE;
            pvars->mp[0x2E0 / 4]->uh[0x34 / 2] |= pvars->mp[0x2E0 / 4]->mp[0x24 / 4]->uh[0x44 / 2] & 0x1000;
            pvars->mp[0x2E0 / 4]->i[0x98 / 4] = pvars->mp[0x2E0 / 4]->mp[0x24 / 4]->i[0x10 / 4];
            func_L01_004450F0(moby, 3, 2);
        }
        break;
    case 0:
        func_L01_0045BD10(moby, func_0038D160(D_001A4BE0.f[0x80 / 4] - moby->f[0x10 / 4], D_001A4BE0.f[0x84 / 4] - moby->f[0x14 / 4]));
        if (func_L01_004561E0(moby) != 0) {
            pvars->h[0x2D6 / 2] = (func_00382498(0, 30) * 5 + 2) / 6;
        }
        if ((pvars->h[0x234 / 2] == 1) && (func_0038CB00(pvars->b + 0x2D6) != 0)) {
            func_L01_004450F0(moby, 4, 2);
        } else if ((pvars->i[0x2D8 / 4] != 0) && (func_0038CB00(pvars->b + 0x2D6) != 0)) {
            func_L01_004450F0(moby, 2, 1);
            pvars->i[0x2D8 / 4] = 0;
            if (pvars->i[0x2D0 / 4] < 0xFA) {
                pvars->i[0x2D0 / 4] = (func_00382498(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (pvars->h[0x234 / 2] == 1) {
            func_L01_004450F0(moby, 4, 2);
        } else if (pvars->i[0x2D0 / 4] == 0) {
            func_L01_004450F0(moby, 1, 0);
        }
        break;
    case 2:
        if (func_L01_004561E0(moby) != 0) {
            func_003A2B68((pvars->i[0x364 / 4] & 0x3FFF) + 0x7D0, 0);
            pvars->i[0x398 / 4] = func_00382498(0xB4, 0x168);
        }
        if (D_001CCFD0.i[0x6C / 4] == 0) {
            if ((D_001CCFD0.i[0x24 / 4] == -1) && (D_001CCFD0.i[0x94 / 4] == 0) && (pvars->i[0x390 / 4] == 0) &&
                (D_001A4BE0.i[0x2850 / 4] > 0) && (func_0038CAD0(pvars->b + 0x398) != 0)) {
                func_L01_00356C90(moby);
            }
            if ((D_001CCFD0.i[0x6C / 4] == 0) && (D_001CCFD0.i[0x24 / 4] == -1) && (D_001CCFD0.i[0x94 / 4] == 0) &&
                (pvars->i[0x390 / 4] == 0) && (D_001A4BE0.i[0x2850 / 4] < 0)) {
                func_L01_003B1350(moby);
            }
        }
        if ((D_001CCFD0.h[0x76 / 2] == 0) && (D_001CCFD0.h[0x9E / 2] == 3) && (D_001CCFD0.h[0x98 / 2] < 7000)) {
            func_003A1798();
            pvars->i[0x390 / 4] = 0;
        }
        if (D_001A4BE0.i[0x19E0 / 4] != 0) {
            func_L01_0045BD10(moby, func_0038D160(D_001A4BE0.f[0x80 / 4] - moby->f[0x10 / 4], D_001A4BE0.f[0x84 / 4] - moby->f[0x14 / 4]));
        } else {
            Mo *aim_target = &D_L20_001E029C[pvars->i[0x2DC / 4]];
            func_L01_0045BD10(moby, func_0038D160(aim_target->f[0x10 / 4] - moby->f[0x10 / 4], aim_target->f[0x14 / 4] - moby->f[0x14 / 4]));
        }
        if (pvars->h[0x234 / 2] != 1) {
            func_L01_004561E0(moby);
        }
        break;
    case 3: {
        s32 r = func_L01_00454370(moby, pvars->b + 0x160);
        if ((func_L01_004561E0(moby) != 0) && (pvars->f[0x30 / 4] <= 0.0f)) {
            func_L20_003B2618(moby, 0x11, 0, 0x11);
            moby->f[0x48 / 4] = 0.65f;
            func_003C2F58(moby, 0, &v90);
            func_003C2F58(pvars->mp[0x2E0 / 4], 1, &vA0);
            func_L01_003303B8(&vA0, 1, 10, 10, 10, 10, 0x14, 0, 9.0f, 0.0f, 0.0f, 2.0f,
                              1, 1, 1, 1, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_003A52A0(func_00382498(5, 9), 0, moby);
            D_L20_001E2E80.f[0x40 / 4] = 0.1f;
            D_L20_001E2E80.i[0x48 / 4] = 0x4B;
            D_L20_001E2E80.f[0x20 / 4] = 0.2f;
            D_L20_001E2E80.i[0x28 / 4] = 0x9E;
            D_L20_001E2E80.i[0x2C / 4] = 0;
        }
        /* Health is gone: the frame counter at +0x96 drives the explosions, a fade and, at 184
           frames, the hiding of the boss and its parts. */
        if (pvars->f[0x30 / 4] <= 0.0f) {
            if (*(u16 *)((u8 *)moby + 0x96) == 0x96) {
                moby->f[0x48 / 4] = 0.65f;
            }
            if (*(u16 *)((u8 *)moby + 0x96) >= 0x96) {
                D_L20_001DFB50 = (f32)(*(u16 *)((u8 *)moby + 0x96) - 0x96) / 60.0f;
            }
            if (*(u16 *)((u8 *)moby + 0x96) == 0x7D) {
                func_003C2F58(moby, 0, &v90);
                func_003C2F58(pvars->mp[0x2E0 / 4], 1, &vA0);
                func_003A52A0(10, 0, moby);
                func_L01_003303B8(&vA0, 1, 0, 0, 0, 0, 0, 0, 9.0f, 0.0f, 0.0f, 2.0f,
                                  1, 1, 1, 1, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
            if (*(u16 *)((u8 *)moby + 0x96) >= 0xB8) {
                func_L20_003B24B0((s32)moby);
                moby->i[0x98 / 4] = 0;
                moby->uh[0x34 / 2] = (moby->uh[0x34 / 2] | 0x41) & 0xEFFF;
                func_L01_004AA7E8(moby, 1);
                pvars->mp[0x2E4 / 4]->uh[0x34 / 2] |= 0x41;
                pvars->mp[0x2E4 / 4]->uh[0x34 / 2] &= 0xEFFF;
                pvars->mp[0x2E4 / 4]->i[0x98 / 4] = 0;
                func_L01_004AA7E8(pvars->mp[0x2E4 / 4], 1);
                pvars->mp[0x2E0 / 4]->uh[0x34 / 2] |= 0x41;
                pvars->mp[0x2E0 / 4]->uh[0x34 / 2] &= 0xEFFF;
                pvars->mp[0x2E0 / 4]->i[0x98 / 4] = 0;
                func_L01_004AA7E8(pvars->mp[0x2E0 / 4], 1);
                func_L01_004450F0(moby, 0x12, 5);
                func_00392B20(D_L20_001E9980, 0x16);
                func_00392C78(D_L20_001E9980);
            } else {
                s32 joint_picked;
                f32 sign;
                D_001A4BE0.h[0x1DC / 2] = 3;
                u.b = D_L20_002C5280;
                joint_picked = 0;
                u.b.f20[1] = func_003824E0(2.0f, 5.0f);
                u.b.f20[13] = 1.4f;
                u.b.f20[0] = 1.0f;
                if (func_00382468(25) == 0) {
                    func_003C2EC0(pvars->mp[0x2E0 / 4], 1, v110);
                    joint_picked = 1;
                }
                if (func_00382468(25) == 0) {
                    func_003C2EC0(pvars->mp[0x2E0 / 4], 2, v110);
                    joint_picked = 1;
                }
                if (func_00382468(25) == 0) {
                    func_003C2EC0(pvars->mp[0x2E4 / 4], 2, v110);
                    joint_picked = 1;
                }
                if (func_00382468(25) == 0) {
                    func_003C2EC0(pvars->mp[0x2E4 / 4], 3, v110);
                    joint_picked = 1;
                }
                if (func_00382468(25) == 0) {
                    func_003C2EC0(moby, 1, v110);
                    joint_picked = 1;
                }
                if (func_00382468(25) == 0) {
                    func_003C2EC0(moby, 2, v110);
                    joint_picked = 1;
                }
                if (joint_picked != 0) {
                    u.b.pos = v110[3];
                    func_003C2F58(moby, 0, &v90);
                    sign = -1.0f;
                    if (func_00382468(2) == 0) {
                        sign = 1.0f;
                    }
                    func_0038CF68(&u.b.dir, &v110[func_00382468(3)], sign);
                    vec_sub_ab(&vA0, &u.b.pos, &v90);
                    func_0038CF68(&vA0, &vA0, 1.0f);
                    v150 = u.b.dir;
                    func_003C4098(&u.b.dir, &vA0, &v150, func_003824E0(0.1f, 0.5f));
                    func_L20_004026A0(&u.b);
                    if (func_00382468(3) == 0) {
                        func_003A52A0(func_00382498(5, 9), 0, moby);
                    }
                }
            }
        } else if ((r & 2) && (pvars->f[0x30 / 4] > 0.0f)) {
            if (pvars->h[0x234 / 2] == 1) {
                func_L01_004450F0(moby, 4, 2);
            } else {
                func_L01_004450F0(moby, 2, 1);
                pvars->i[0x2D0 / 4] = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    }
    /* State is the attack: 6 throws shots during its animation, 8 and 9 lob shells, 10 and 11
       fire streams of shots, 13 charges the beam and 14 fires it. */
    switch (moby->b[0x20]) {
    case 1: {
        u8 *particle_ptr;
        s32 i;
        f32 particle_scale = 1680000.0f;
        func_003C2EC0(pvars->mp[0x2E0 / 4], 1, &v90);
        func_0038CF68(&u.s.e0, &v90, 3.0f);
        vec_add_ab(&u.s.d0, &u.s.e0, &u.s.c0);
        if (func_00382468(2) != 0) {
            particle_ptr = (u8 *)&u.s.d0;
            spin = (s32)func_L01_00443A18(1.0f, -1.0f);
            particle_ptr = func_L01_0046A610(particle_ptr, particle_scale * 6.0f, D_L20_001D66B0, 0xC, 6, 0x7C0030, spin, 500.0f, 1.0f, 0.0f, 0.0f);
            if (particle_ptr != 0) {
                particle_ptr[2] = D_L20_002203C8[0][1];
            }
        }
        u.s.f0.f[0] = u.s.d0.f[0] + func_L01_00443A18(0.0f, 0.04f);
        u.s.f0.f[1] = u.s.d0.f[1] + func_L01_00443A18(0.0f, 0.04f);
        u.s.f0.f[2] = u.s.d0.f[2] + func_L01_00443A18(0.0f, 0.04f);
        if (func_00382468(2) != 0) {
            particle_ptr = (u8 *)&u.s.f0;
            spin = (s32)func_L01_00443A18(1.0f, -1.0f);
            particle_ptr = func_L01_0046A610(particle_ptr, particle_scale * 2.4f, D_L20_001D66B0, 0xC, 0x7F, 0x7C0030, spin, 500.0f, 1.0f, 0.0f, 0.0f);
            if (particle_ptr != 0) {
                particle_ptr[3] = func_00382468(2) ? 0x48 : 0x44;
                particle_ptr[2] = D_L20_002203C8[0][0];
            }
        }
        for (i = 0; i < 20; i++) {
            func_00382580(&u.s.x100, 5.0f, 8.0f);
            vec_add_ab(&v110[0], &u.s.x100, &u.s.d0);
            vec_sub_ab(&u.s.x100, &u.s.d0, &v110[0]);
            func_0038CF68(&u.s.x100, &u.s.x100, 0.240000010f);
            particle = func_L01_004713C8(&v110[0], &u.s.x100, 0x19, 0, (s32)func_L01_00443A18(2.0f, 5.0f), 0x7F, 0x7F,
                                  func_003824E0(0.8f, 1.25f) * 210000.0f, 2100.0f, 0.00584f, 6);
            if (particle != 0) {
                particle[3] = 0x44;
                particle[2] = D_L20_00220258.p[0xD4 / 4][0];
            }
            particle = func_L01_004713C8(&v110[0], &u.s.x100, 0x19, 0, (s32)func_L01_00443A18(2.0f, 5.0f), 0x30, 0x30,
                                  func_003824E0(0.8f, 1.25f) * 210000.0f * 3.0f, 4200.0f, 0.00584f, 0);
            if (particle != 0) {
                particle[3] = 0x44;
                particle[2] = D_L20_00220258.p[0xD4 / 4][0];
            }
        }
        break;
    }
    case 3:
        if (moby->b[0x60] & 2) {
            func_L01_004450F0(moby, 6, -1);
            func_L20_003B2618(moby, 0xC, 0, 7);
        }
        break;
    case 6: {
        f32 anim_frame = func_L01_004395E0(moby);
        if ((13.0f < anim_frame) && (anim_frame < 28.0f)) {
            f32 a;
            Mo *aim_target;
            func_003A52A0(2, 0, moby);
            func_003C2F58(pvars->mp[0x2E0 / 4], 1, &v90);
            a = moby->f[0xF8 / 4];
            a = func_0038DAB8(a, func_L01_00443A18(15.0f, 65.0f) * 0.0174532924f);
            vA0.f[0] = func_0038D098(a);
            vA0.f[1] = func_0038D0B0(a);
            vA0.i[2] = 0;
            vA0.f[2] = func_L01_00443A18(vA0.f[2], 45.0f) * 0.0174532924f;
            func_0038CF68(&vA0, &vA0, 1.00000012f);
            if (D_001A4BE0.i[0x19E0 / 4] != 0) {
                aim_target = *(Mo **)&D_001A4BE0.i[0x25C0 / 4];
            } else if (func_00382468(2) != 0) {
                aim_target = *(Mo **)&D_001A4BE0.i[0x25C0 / 4];
            } else {
                aim_target = &D_L20_001E029C[pvars->i[0x2DC / 4]];
            }
            func_L20_003F21A8(pvars->mp[0x2E0 / 4], &v90, &vA0, aim_target);
        }
        if (moby->b[0x60] & 2) {
            func_L20_003B2618(moby, 7, 0, 0xF);
            func_L01_004450F0(moby, 7, -1);
        }
        break;
    }
    case 7:
        if (moby->b[0x60] & 2) {
            func_L20_003B2618(moby, 8, 0, 2);
            func_L01_004450F0(moby, 8, -1);
        }
        break;
    case 8:
        if (moby->b[0x60] & 2) {
            func_L20_003B2618(moby, 9, 0, 4);
            func_L01_004450F0(moby, 9, -1);
        }
        if ((func_L01_0044E1B8(moby, 0.5f) != 0) || (func_L01_0044E1B8(moby, 15.0f) != 0)) {
            f32 speed, r;
            func_003A52A0(0, 0, moby);
            func_L01_00443B88(v90.f, 0.0f, 1.0f);
            func_003C2F58(pvars->mp[0x2E4 / 4], 0, &vA0);
            func_0038CE20(&u.s.b0, &v90, 3.0f);
            u.s.b0.f[2] = 0.0f;
            u.s.c0.q = *(u128_t *)&D_001A4BE0.f[0xD0 / 4];
            if (D_001A4BE0.i[0x19E0 / 4] == 0) {
                u.s.c0.q = *(u128_t *)((u8 *)D_L20_001E029C + (pvars->i[0x2DC / 4] << 8) + 0x10);
            }
            vec_add_ba(&u.s.b0, &u.s.b0, &u.s.c0);
            speed = D_L20_001DE2F8 * 0.0200000014f;
            r = func_003824E0(D_L20_001DE2FC, D_L20_001DE300) * 0.000400000019f;
            vec_sub_ab(&u.s.d0, &u.s.b0, &vA0);
            u.s.d0.f[2] = 0.0f;
            func_0038CF68(&u.s.d0, &u.s.d0, speed);
            u.s.d0.f[2] = func_L01_00447878(vA0.f, u.s.b0.f, 0, D_L20_001DE2F8 * 0.0200000014f, -r);
            func_L01_003303B8(&vA0, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L20_003F27E8(pvars->mp[0x2E4 / 4], &vA0, &u.s.d0, 0, r, 150.0f);
        }
        break;
    case 11:
        if (moby->b[0x60] & 2) {
            func_L20_003B2618(moby, 0xC, 0, 8);
            func_L01_004450F0(moby, 6, -1);
        }
        if ((D_L20_001DFD40 & 5) == (((s32)moby >> 8) & 5)) {
            Mo *h;
            func_003A52A0(0, 0, moby);
            func_L01_00443B88(v90.f, 0.0f, 1.0f);
            func_003C2F58(pvars->mp[0x2E4 / 4], 1, &vA0);
            u.s.c0.q = *(u128_t *)&D_001A4BE0.f[0xD0 / 4];
            if (D_001A4BE0.i[0x19E0 / 4] == 0) {
                u.s.c0.q = *(u128_t *)((u8 *)D_L20_001E029C + (pvars->i[0x2DC / 4] << 8) + 0x10);
            }
            func_0038CE20(&u.s.b0, &v90, 3.0f);
            u.s.b0.f[2] = 0.0f;
            u.s.b0 = u.s.c0;
            h = *(Mo **)&D_001A4BE0.i[0x19E0 / 4];
            if ((h != 0) && (h->h[0xAA / 2] == 0x107E)) {
                func_0038CF68(&u.s.d0, (u8 *)h->p[0x68 / 4] + 0x290, func_003824E0(4.0f, 10.0f));
                vec_add_ab(&u.s.b0, &u.s.d0, &u.s.b0);
            }
            vec_sub_ab(&u.s.d0, &u.s.b0, &vA0);
            func_0038CF68(&u.s.d0, &u.s.d0, 1.60000014f);
            func_L01_003303B8(&vA0, 0, 0, 0, 0, 5, 0, 0, 2.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L07_003E3C90(moby, &vA0, &u.s.d0, 1, 0xC8, 0, 45.0f, 3.0f, 0.0f);
        }
        break;
    case 10:
        if (moby->b[0x60] & 2) {
            func_L20_003B2618(moby, 9, 0, 4);
            func_L01_004450F0(moby, 0xB, -1);
        }
        if ((D_L20_001DFD40 & 5) == (((s32)moby >> 8) & 5)) {
            Mo *h;
            func_003A52A0(0, 0, moby);
            func_L01_00443B88(v90.f, 0.0f, 1.0f);
            func_003C2F58(pvars->mp[0x2E4 / 4], 0, &vA0);
            func_0038CE20(&u.s.b0, &v90, 3.0f);
            u.s.b0.f[2] = 0.0f;
            u.s.c0.q = *(u128_t *)&D_001A4BE0.f[0xD0 / 4];
            h = *(Mo **)&D_001A4BE0.i[0x19E0 / 4];
            if (h == 0) {
                u.s.c0.q = *(u128_t *)((u8 *)D_L20_001E029C + (pvars->i[0x2DC / 4] << 8) + 0x10);
            }
            u.s.b0 = u.s.c0;
            if ((h != 0) && (h->h[0xAA / 2] == 0x107E)) {
                func_0038CF68(&u.s.d0, (u8 *)h->p[0x68 / 4] + 0x290, func_003824E0(14.0f, 24.0f));
                vec_add_ab(&u.s.b0, &u.s.d0, &u.s.b0);
            }
            vec_sub_ab(&u.s.d0, &u.s.b0, &vA0);
            func_0038CF68(&u.s.d0, &u.s.d0, 1.60000014f);
            func_L01_003303B8(&vA0, 0, 0, 0, 0, 5, 0, 0, 2.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L07_003E3C90(pvars->mp[0x2E4 / 4], &vA0, &u.s.d0, 1, 0x96, 0, 45.0f, 3.0f, 0.0f);
        }
        break;
    case 9:
        if (moby->b[0x60] & 2) {
            func_L20_003B2618(moby, 0xA, 0, 7);
            func_L01_004450F0(moby, 0xC, -1);
        }
        if ((func_L01_0044E1B8(moby, 4.0f) != 0) || (func_L01_0044E1B8(moby, 18.0f) != 0)) {
            f32 speed, r;
            func_003A52A0(0, 0, moby);
            func_L01_00443B88(v90.f, 0.0f, 1.0f);
            func_003C2F58(pvars->mp[0x2E4 / 4], 1, &vA0);
            u.s.c0.q = *(u128_t *)&D_001A4BE0.f[0xD0 / 4];
            if (D_001A4BE0.i[0x19E0 / 4] == 0) {
                u.s.c0.q = *(u128_t *)((u8 *)D_L20_001E029C + (pvars->i[0x2DC / 4] << 8) + 0x10);
            }
            func_0038CE20(&u.s.b0, &v90, 3.0f);
            u.s.b0.f[2] = 0.0f;
            vec_add_ba(&u.s.b0, &u.s.b0, &u.s.c0);
            speed = D_L20_001DE2F8 * 0.0200000014f;
            r = func_003824E0(D_L20_001DE2FC, D_L20_001DE300) * 0.000400000019f;
            vec_sub_ab(&u.s.d0, &u.s.b0, &vA0);
            u.s.d0.f[2] = 0.0f;
            func_0038CF68(&u.s.d0, &u.s.d0, speed);
            u.s.d0.f[2] = func_L01_00447878(vA0.f, u.s.b0.f, 0, D_L20_001DE2F8 * 0.0200000014f, -r);
            func_L01_003303B8(&vA0, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L20_003F27E8(pvars->mp[0x2E4 / 4], &vA0, &u.s.d0, 0, r, 150.0f);
        }
        break;
    case 12:
        if (moby->b[0x60] & 2) {
            if (moby->b[0x42] == 10) {
                func_L20_003B2618(moby, 0xB, 0, 7);
            }
            if ((moby->b[0x60] & 2) && (moby->b[0x42] == 11)) {
                func_L20_003B2618(moby, 8, 0, 0xC);
                func_L01_004450F0(moby, 0xA, -1);
            }
        }
        break;
    case 13:
        if (func_L01_004561B8(moby) != 0) {
            pvars->i[0x2F4 / 4] = 0;
            pvars->i[0x2FC / 4] = 0;
            pvars->i[0x2F8 / 4] = 0;
        }
        pvars->f[0x2F4 / 4] += 0.0299999993f;
        if (moby->b[0x60] & 2) {
            func_L20_003B2618(moby, 0xD, 0, 0x11);
            func_L01_004450F0(moby, 0xE, -1);
            func_003C2F58(pvars->mp[0x2E0 / 4], 2, &v90);
            pvars->q[0x310 / 16] = v90.q;
            vA0.q = *(u128_t *)&D_001A4BE0.f[0xD0 / 4];
            if (D_001A4BE0.i[0x19E0 / 4] == 0) {
                vA0.q = *(u128_t *)((u8 *)D_L20_001E029C + (pvars->i[0x2DC / 4] << 8) + 0x10);
            }
            pvars->q[0x300 / 16] = vA0.q;
        } else {
            f32 particle_scale = pvars->f[0x2F4 / 4] * 262500.0f;
            u8 *particle_ptr;
            s32 i;
            func_003C2EC0(pvars->mp[0x2E0 / 4], 1, &u.s.b0);
            func_0038CF68(&u.s.f0, &u.s.b0, 3.0f);
            vec_add_ab(&v90, &u.s.e0, &u.s.f0);
            if (func_00382468(2) != 0) {
            particle_ptr = (u8 *)&v90;
                spin = (s32)func_L01_00443A18(1.0f, -1.0f);
                particle_ptr = func_L01_0046A610(particle_ptr, particle_scale * 6.0f, D_L20_001D66B0, 0xC, 6, 0x7C0030, spin, 500.0f, 1.0f, 0.0f, 0.0f);
                if (particle_ptr != 0) {
                    particle_ptr[2] = D_L20_002203C8[0][1];
                }
            }
            vA0.f[0] = v90.f[0] + func_L01_00443A18(0.0f, 0.04f);
            vA0.f[1] = v90.f[1] + func_L01_00443A18(0.0f, 0.04f);
            vA0.f[2] = v90.f[2] + func_L01_00443A18(0.0f, 0.04f);
            if (func_00382468(2) != 0) {
            particle_ptr = (u8 *)&vA0;
                spin = (s32)func_L01_00443A18(1.0f, -1.0f);
                particle_ptr = func_L01_0046A610(particle_ptr, particle_scale * 2.4f, D_L20_001D66B0, 0xC, 0x7F, 0x7C0030, spin, 500.0f, 1.0f, 0.0f, 0.0f);
                if (particle_ptr != 0) {
                    particle_ptr[3] = func_00382468(2) ? 0x48 : 0x44;
                    particle_ptr[2] = D_L20_002203C8[0][0];
                }
            }
            for (i = 0; i < 6; i++) {
                func_00382580(&u.s.x100, pvars->f[0x2F4 / 4] * 0.100000009f, pvars->f[0x2F4 / 4] * 0.140000015f);
                particle = func_L01_004713C8(&v90, &u.s.x100, 0xC, 0, (s32)func_L01_00443A18(2.0f, 5.0f), 0x7F, 0x7F,
                                      func_003824E0(0.8f, 1.25f) * 210000.0f * pvars->f[0x2F4 / 4],
                                      pvars->f[0x2F4 / 4] * 2100.0f, 0.00584f, 6);
                if (particle != 0) {
                    particle[3] = 0x44;
                    particle[2] = D_L20_00220258.p[0xD4 / 4][0];
                }
                particle = func_L01_004713C8(&v90, &u.s.x100, 0xC, 0, (s32)func_L01_00443A18(2.0f, 5.0f), 0x30, 0x30,
                                      func_003824E0(0.8f, 1.25f) * 210000.0f * 3.0f * pvars->f[0x2F4 / 4],
                                      pvars->f[0x2F4 / 4] * 4200.0f, 0.00584f, 0);
                if (particle != 0) {
                    particle[3] = 0x44;
                    particle[2] = D_L20_00220258.p[0xD4 / 4][0];
                }
            }
        }
        break;
    case 14: {
        u8 *particle_ptr;
        s32 i, h, h2, h3;
        f32 particle_scale;
        func_L01_00404808(func_L20_003B2698, moby);
        pvars->f[0x2FC / 4] += 0.0600000024f;
        if (2.5f < pvars->f[0x2FC / 4]) {
            pvars->f[0x2FC / 4] = 2.5f;
        }
        pvars->f[0x2F8 / 4] += 0.0200000014f;
        if (2.5f < pvars->f[0x2F8 / 4]) {
            pvars->f[0x2F8 / 4] = 2.5f;
        }
        func_003C2EC0(pvars->mp[0x2E0 / 4], 1, &vA0);
        func_0038CF68(&u.s.e0, &vA0, 3.0f);
        vec_add_ba(&v90, &u.s.d0, &u.s.e0);
        pvars->mp[0x2E4 / 4]->i[0x98 / 4] = 0;
        pvars->mp[0x2E0 / 4]->i[0x98 / 4] = 0;
        func_003C7958(pvars->mp[0x2E4 / 4], 0x80807F7F);
        func_003C7958(pvars->mp[0x2E0 / 4], 0x80807F7F);
        func_L03_00433C70(moby, &v90, pvars->b + 0x310, 1, 0, 1, 0, 45.0f, 1.0f);
        pvars->mp[0x2E4 / 4]->i[0x98 / 4] = pvars->mp[0x2E4 / 4]->mp[0x24 / 4]->i[0x10 / 4];
        pvars->mp[0x2E0 / 4]->i[0x98 / 4] = pvars->mp[0x2E0 / 4]->mp[0x24 / 4]->i[0x10 / 4];
        func_003C7958(pvars->mp[0x2E4 / 4], 0x80807F7F);
        func_003C7958(pvars->mp[0x2E0 / 4], 0x80807F7F);
        vec_sub_ba(&u.s.f0, pvars->b + 0x300, &v90);
        func_0038CF68(&u.s.f0, &u.s.f0, pvars->f[0x2F8 / 4] * 120.0f);
        vec_add_ab(&u.s.f0, &u.s.f0, &v90);
        if (func_003D3CB0(&v90, &u.s.f0, 2, moby, 0) != 0) {
            if (D_L20_001E9BD8[0] == 0) {
                h2 = pvars->i[0x2EC / 4];
                if ((h2 == -1) || ((Mo *)SND(h2)->owner != moby) || (SND(h2)->on == 0)) {
                    pvars->i[0x2EC / 4] = func_003A52A0(4, 4, moby);
                }
                func_L20_003F4320(pvars->b + 0x310, 2.0f, 3.0f);
            }
        } else {
            h = pvars->i[0x2EC / 4];
            if ((h != -1) && ((Mo *)SND(h)->owner == moby) && (SND(h)->on != 0)) {
                func_003A4F28(h);
            }
            pvars->i[0x2EC / 4] = -1;
        }
        particle_scale = pvars->f[0x2F4 / 4] * 262500.0f;
        if (func_00382468(2) != 0) {
            spin = (s32)func_L01_00443A18(1.0f, -1.0f);
            particle_ptr = func_L01_0046A610(&v90, particle_scale * 6.0f, D_L20_001D66B0, 0xC, 6, 0x7C0030, spin, 500.0f, 1.0f, 0.0f, 0.0f);
            if (particle_ptr != 0) {
                particle_ptr[2] = D_L20_002203C8[0][1];
            }
        }
        u.s.x100.f[0] = v90.f[0] + func_L01_00443A18(0.0f, 0.04f);
        u.s.x100.f[1] = v90.f[1] + func_L01_00443A18(0.0f, 0.04f);
        u.s.x100.f[2] = v90.f[2] + func_L01_00443A18(0.0f, 0.04f);
        if (func_00382468(2) != 0) {
            particle_ptr = (u8 *)&u.s.x100;
            spin = (s32)func_L01_00443A18(1.0f, -1.0f);
            particle_ptr = func_L01_0046A610(particle_ptr, particle_scale * 2.4f, D_L20_001D66B0, 0xC, 0x7F, 0x7C0030, spin, 500.0f, 1.0f, 0.0f, 0.0f);
            if (particle_ptr != 0) {
                particle_ptr[3] = func_00382468(2) ? 0x48 : 0x44;
                particle_ptr[2] = D_L20_002203C8[0][0];
            }
        }
        for (i = 0; i < 6; i++) {
            func_00382580(&v110[0], pvars->f[0x2F4 / 4] * 0.100000009f, pvars->f[0x2F4 / 4] * 0.140000015f);
            particle = func_L01_004713C8(&v90, &v110[0], 0xC, 0, (s32)func_L01_00443A18(2.0f, 5.0f), 0x7F, 0x7F,
                                  func_003824E0(0.8f, 1.25f) * 210000.0f * pvars->f[0x2F4 / 4],
                                  pvars->f[0x2F4 / 4] * 2100.0f, 0.00584f, 6);
            if (particle != 0) {
                particle[3] = 0x44;
                particle[2] = D_L20_00220258.p[0xD4 / 4][0];
            }
            particle = func_L01_004713C8(&v90, &v110[0], 0xC, 0, (s32)func_L01_00443A18(2.0f, 5.0f), 0x30, 0x30,
                                  func_003824E0(0.8f, 1.25f) * 210000.0f * 3.0f * pvars->f[0x2F4 / 4],
                                  pvars->f[0x2F4 / 4] * 4200.0f, 0.00584f, 0);
            if (particle != 0) {
                particle[3] = 0x44;
                particle[2] = D_L20_00220258.p[0xD4 / 4][0];
            }
        }
        h3 = pvars->i[0x2E8 / 4];
        if ((h3 == -1) || ((Mo *)SND(h3)->owner != moby) || (SND(h3)->on == 0)) {
            pvars->i[0x2E8 / 4] = func_003A52A0(1, 4, moby);
        }
        if (moby->uh[0x96 / 2] > 0x96) {
            h = pvars->i[0x2EC / 4];
            if ((h != -1) && ((Mo *)SND(h)->owner == moby) && (SND(h)->on != 0)) {
                func_003A4F28(h);
            }
            pvars->i[0x2EC / 4] = -1;
            h = pvars->i[0x2E8 / 4];
            if ((h != -1) && ((Mo *)SND(h)->owner == moby) && (SND(h)->on != 0)) {
                func_003A4F28(h);
            }
            pvars->i[0x2F8 / 4] = 0;
            pvars->i[0x2F4 / 4] = 0;
            pvars->i[0x2FC / 4] = 0;
            pvars->i[0x2E8 / 4] = -1;
            func_L20_003B2618(moby, 0xC, 0, 8);
            func_L01_004450F0(moby, 6, -1);
        }
        break;
    }
    }
    func_L20_003B24F0((u8 *)moby);
    if ((u8)(moby->b[0x95] - 4) >= 2) {
        func_L01_00404808(func_L20_003B2960, moby);
    }
}
/* localdecomp:end func_L20_003AF880 */

/* localdecomp:start func_L20_003B1E58 */
#include "vu0.h"

extern s32 func_L20_003B2200(u8 *);
extern void func_L20_003B24B0(s32);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L01_00446A70(void *, s32, s32, f32, void *, void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern s32 func_00382468(s32);
extern void func_L01_003500C0(void *);
extern void func_L02_0034C938(void *);
extern void func_L01_0044FD88(void *, void *, s32, s32);
extern void func_0038D308(void *, void *);
extern void func_003C7C38(void *);
extern s32 func_L01_00452860(void *, void *, s32);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00456C98(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_L02_003FB148(s32, s32, f32);

/* The boss's shared upkeep each frame: initializes it, passes hits on its part mobys on to the
   body, handles damage, keeps the parts attached and reports targeting and the health gauge.
   Returns 1 when the rest of the update must be skipped. */
s32 func_L20_003B1E58(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 body_hit;
    u8 *part2_hit;
    u8 *part1_hit;
    u8 *part;

    if (moby[0x20] == 0 && func_L20_003B2200(moby) != 0) return 1;
    if (pvars[0x3E] == 2) {
        func_L20_003B24B0((s32)moby);
        return 1;
    }
    body_hit = func_L01_00447490(moby, 0x10000, 1);
    part2_hit = (u8 *)func_L01_00447490(*(u8 **)(pvars + 0x2E4), 0x10000, 0);
    part1_hit = (u8 *)func_L01_00447490(*(u8 **)(pvars + 0x2E0), 0x10000, 0);
    if (body_hit == 0) {
        if (part2_hit != 0) {
            func_L01_00446A70(moby, *(s32 *)(part2_hit + 0x20), 0x10000, *(f32 *)(part2_hit + 0x2C), part2_hit, part2_hit + 0x10);
        } else if (part1_hit != 0) {
            func_L01_00446A70(moby, *(s32 *)(part1_hit + 0x20), 0x10000, *(f32 *)(part1_hit + 0x2C), part1_hit, part1_hit + 0x10);
        }
        (*(u8 **)(pvars + 0x2E4))[0xA8] = 0xFF;
        (*(u8 **)(pvars + 0x2E0))[0xA8] = 0xFF;
    }
    if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) {
        if (D_001CCFD0.i[0x6C / 4] == 0 && D_001CCFD0.i[0x24 / 4] == -1
            && D_001CCFD0.i[0x94 / 4] == 0 && *(s32 *)(pvars + 0x390) == 0
            && func_00382468(10) == 0) {
            func_L01_003500C0(moby);
        }
        func_L02_0034C938(moby);
    }
    if (*(u8 **)(pvars + 0x2E0) != 0) func_L01_0044FD88(moby, *(u8 **)(pvars + 0x2E0), 0, 0);
    if (*(u8 **)(pvars + 0x2E4) != 0 && *(u8 **)(pvars + 0x2E0) != 0) {
        if (moby[0x42] != 1 && moby[0x43] != 1) {
            func_L01_0044FD88(*(u8 **)(pvars + 0x2E0), *(u8 **)(pvars + 0x2E4), 0, 0);
            *(unsigned long *)(*(u8 **)(pvars + 0x2E4) + 0x38) = *(unsigned long *)(moby + 0x38);
            *(unsigned long *)(*(u8 **)(pvars + 0x2E0) + 0x38) = *(unsigned long *)(moby + 0x38);
        } else {
            *(vu0_q *)(*(u8 **)(pvars + 0x2E4) + 0x10) = *(vu0_q *)(moby + 0x10);
            *(f32 *)(*(u8 **)(pvars + 0x2E4) + 0x18) += 40.0f;
            *(vu0_q *)(*(u8 **)(pvars + 0x2E4) + 0xF0) = *(vu0_q *)(moby + 0xF0);
            part = *(u8 **)(pvars + 0x2E4);
            func_0038D308(part + 0xC0, part + 0xF0);
            func_003C7C38(*(u8 **)(pvars + 0x2E4));
        }
    }
    func_L01_00452860(moby, pvars + 0x30, 0);
    if (pvars[0x5E] != 0) {
        func_L20_003B24B0((s32)moby);
        return 1;
    }
    if (pvars[0x5F] != 0) {
        func_L01_00456BD0(moby, 5);
        if (moby[0x95] == 0) func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
        else func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
    } else {
        func_L01_00456BD0(moby, 3);
        if (moby[0x95] == 0) func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
        else func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
    }
    if ((u8)(moby[0x95] - 2) < 2) {
        func_L02_003FB148(0, 0, *(f32 *)(pvars + 0x30) / (f32)*(s16 *)(pvars + 0x34));
    }
    return 0;
}
/* localdecomp:end func_L20_003B1E58 */

/* localdecomp:start func_L20_003B2200 */
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(u8 *, u8 *);
extern void func_L01_0045BD78(u8 *, f32, f32, f32, f32);
extern s32 func_L01_0041A4F0(void);
extern void func_L01_004450F0(void *, s32, s32);

/* Sets up the boss: spawns its two part mobys (classes 0x199B and 0x199C), fills in health
   (32000), movement and reaction settings, hides all three and puts the boss in its waiting
   state. Returns 0. */
s32 func_L20_003B2200(u8 *moby) {
    u8 *pvars;
    u8 *part;

    moby[0x30] = 0xFF;
    *(s16 *)(moby + 0x32) = 0xFF;
    pvars = *(u8 **)(moby + 0x68);
    part = func_003C24B0(0x199B, 0x80);
    *(u8 **)(pvars + 0x2E0) = part;
    if (part != 0) func_L01_00456160(part, moby);
    part = func_003C24B0(0x199C, 0x80);
    *(u8 **)(pvars + 0x2E4) = part;
    if (part != 0) func_L01_00456160(part, moby);
    *(s16 *)(moby + 0x32) = 500;
    *(s16 *)(*(u8 **)(pvars + 0x2E4) + 0x32) = 500;
    *(s16 *)(*(u8 **)(pvars + 0x2E0) + 0x32) = 500;
    pvars[0x1DB] = 0xFF;
    pvars[0x1D7] = 1;
    pvars[0x1D8] = 0;
    pvars[0x1D9] = 0;
    pvars[0x1DA] = 0;
    pvars[0x170] = 0x10;
    pvars[0x1A8] = 3;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    *(f32 *)(pvars + 0x70) = 0.7f;
    *(f32 *)(pvars + 0x78) = *(f32 *)(pvars + 0x74) = *(f32 *)(pvars + 0x194) = *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x7C) = 1.0f;
    *(f32 *)(pvars + 0x80) = 0.7853982f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.00392f;
    func_L01_0045BD78(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 32000;
        *(f32 *)(pvars + 0x30) = 32000.0f;
    }
    if (func_L01_0041A4F0() != 0) {
        *(s16 *)(pvars + 0x34) = 32000;
        *(f32 *)(pvars + 0x30) = 32000.0f;
    }
    if (pvars[0x44] == 0) {
        pvars[0x44] = 0x2D;
        pvars[0x45] = 0x2D;
        pvars[0x46] = 0x2D;
    }
    pvars[0x39] = 1;
    *(f32 *)(pvars + 0x40) = 2.0f;
    pvars[0x3E] = 1;
    *(s32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
    func_L01_004AA7E8(moby, 1);
    *(u16 *)(*(u8 **)(pvars + 0x2E4) + 0x34) |= 0x41;
    *(u16 *)(*(u8 **)(pvars + 0x2E4) + 0x34) &= ~0x1000;
    *(s32 *)(*(u8 **)(pvars + 0x2E4) + 0x98) = 0;
    func_L01_004AA7E8(*(u8 **)(pvars + 0x2E4), 1);
    *(u16 *)(*(u8 **)(pvars + 0x2E0) + 0x34) |= 0x41;
    *(u16 *)(*(u8 **)(pvars + 0x2E0) + 0x34) &= ~0x1000;
    *(s32 *)(*(u8 **)(pvars + 0x2E0) + 0x98) = 0;
    func_L01_004AA7E8(*(u8 **)(pvars + 0x2E0), 1);
    func_L01_004450F0(moby, 1, 0);
    func_L20_003B2618(moby, 1, 0, 0);
    func_L01_004450F0(moby, 0x11, 4);
    return 0;
}
/* localdecomp:end func_L20_003B2200 */
