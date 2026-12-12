/* 2026-12-12: 12 differences at all 5 PAL places (levels 09, 18, 20, 24, 29; was 1139 with divs_nops, 1145 without)
 * with the file's line and `divs_nops.txt` row `func_L09_003C92E0 1 2` (checked with `--no-context`; 1254/1266
 * instructions match). Changes from k9 a3: (1) reorder the four hero/global loads before func_0038D5B0 to
 * `vel, m, a, yawp`: this keeps `lw $s2, D_001D52FC` out of the jal delay slot (so ps2as expands it to retail's
 * lui/lw) and also settles the GCSE spill-slot order (`0xe4($sp)` / `0xe8($sp)`). (2) use `__builtin_fabsf(c->f138)`
 * in the fourth func_L09_003C8740 call: this puts `lw $t2, 0xf0($sp)` into the jal delay slot as in retail.
 * Left (12 diffs, both the same sched1 REG_DEAD tie-breaker):
 * (1) 7 rows before func_0038D5B0: in VMAY `lw $s2` schedules before `lq $v1` and `lwc1 $f20` lands in the delay slot
 *     (retail puts `sq $v1, 0x40($sp)` in the delay slot after `lui/lw $s2`; in VYAM/VAYM sched1 prefers `sq` over
 *     `lw $s2` because `$v1` dies in `sq`).
 * (2) 5 rows in the fourth func_L09_003C8740 call: `move $a0, $s4` still schedules after `a1/a2/f13/f14` because
 *     `$s6/$s7/$f20/$f21` carry REG_DEAD there while `$s4` lives on into `vec_add_ab` (the matched sibling
 *     func_L39_0052EE60 also schedules `move $a0` after `$f14` under ee-gcc2953). */
/* k9 a3 (2026-12-10): rewritten after the matched sibling func_L39_0052EE60 (src/levels/shared/L39_0052DF20.c,
 * same flags). 1266/1266 instructions, 17 opcode rows and 25 aligned rows left (adiff), the same at all
 * five places (levels 09, 18, 20, 24, 29). Fixed against the w6b draft: frame 0x190 with `neg` spilled to
 * 0xD8, yaw pointer in $fp (related-value CSE from hero+0x2260, needs `yawp = 0;` as in the sibling), both
 * 0x7B0 blocks, the clamp, probe-call argument order for calls 1-3, func_003D4D00's arguments, and the
 * gcse spill-slot order (needs the expression hash table at 581 buckets with g's pseudo at or below 119:
 * g is declared first, and o/c/s/yaw0 carry dead initialisers in the sibling's style only to reach that
 * count -- replace them if a natural source of those 4 RTL insns turns up).
 * Left: (1) `m = D_001D52FC` lands in the delay slot of jal func_0038D5B0 here (lw -0x75b4($gp)); retail
 * loads it with lui/lw before the call and puts `sq $v1,0x40($sp)` (the vel copy) in the slot. sched1's
 * REG_DEAD weight orders them; all 24 orders of the four hero loads and the struct-assign spelling were
 * tried. The one-insn shift costs the alignment nops at rows ~121/446/1051 and the branch offsets.
 * (2) Fourth probe call: retail moves a0 first; here `move $a0,$s4` comes last because a1/a2's sources
 * die there while o lives on (tried: (u8 *)o, a typed parameter, vec_add_ba, a void * typedef).
 * Needs s32 func_0038CB00(void *) in the file (retail tests its return; the file declares it void in the
 * blocks of func_L09_003C6D50 and func_L09_003C7928). The `.extern D_L09_001DE950` hint is this draft's. */
/* w6b (2026-12-02): 682 naive diff (was 1158), 1266/1266 instructions, aligned 141/141 rows (adiffl).
 * Changes: (1) p, body, prm, moby accessed through struct types (VehT/BodyT/PrmT/MobyT) instead of
 * *(T *)(x + off): MEM_IN_STRUCT stores no longer alias the addressable t, so t is CSE'd as retail
 * (the lim block's mov.s $f14,$f0) -- 1137 -> 683. (2) cam = D_001A4BE0 + 0x2260 set before the
 * 0x7B0 block: yaw's set loses its REG_EQUAL (no live-length doubling), so yaw beats reverse for $fp,
 * reverse is spilled to 0xD8 and the frame is 0x190 like retail. Side effect: cam sits in $s2/$s0
 * where retail rematerializes it after the moby[0x20]==3 block. (3) the 0x138 test reads the field
 * three times and sets sp after (retail's mov.s $f2,$f0); one temp per use of the old `k`.
 * Left: retail loads *yaw three times in the heading==*yaw block (cse2 merges the compare's load with
 * the else-arm call's here; a volatile read there -- not honest -- also gives retail's allocation);
 * spill-slot order (retail: reverse, speed, &probe[0], turn, &probe[1..3], &contact, list, &hit, sp+0x30);
 * the qzero loop's pointer counts down here; heading/gravity temp is $f20 in retail (same variable as
 * lim/steer: w10b reuses lim there, 132 aligned rows). Still needs s32 func_0038CB00(void *) in the file. */
/* Wave 13 (r27, 2026-11-28) replaces the earlier draft of this function (Opus draft (2026-11-14): about 208 aligned rows left; retail keeps yaw in $fp). */
/* w7c (2026-11-30), diagnosis only: retail's extra word at 0xD8 is `reverse` (spilled, stored 0 in the prologue and read back with lw 0xD8 after the probe calls), so here reverse sits in $fp where retail keeps yaw; retail's four &probe[i] spill slots are 0xE0/0xE8/0xEC/0xF0 against 0xEC..0xF8 here, the frame's extra 0x10. No C change found in the time box. */
#include "common.h"

/* localdecomp:start func_L09_003C92E0 */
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
    A_003C92E0 *o = 0;
    C_003C92E0 *c = 0;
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
    f32 yaw0 = 0.0f;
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
    *(vu0_q *)&vel = *(vu0_q *)&((H_003C92E0 *)D_001A4BE0)->vel;
    m = (M_003C92E0 *)D_001D52FC;
    a = ((H_003C92E0 *)D_001A4BE0)->f2838;
    yawp = &((H_003C92E0 *)D_001A4BE0)->yaw;
    func_0038D5B0(c, o->mtx);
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
                    if (func_0038CB00(&g->f71E) != 0) {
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
    g->f7AF |= ((Probe_003C92E0)func_L09_003C8740)(a0, &o->pos, &c->vel, &v10, __builtin_fabsf(c->f138), 0.2f, &out, 1.5f, 3, &outv[3]) << 3;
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
