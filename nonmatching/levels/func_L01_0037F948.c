/* w8b (2026-12-02): 55 diff at level 01 (was 876), 973 insns as retail, the file's line and its divs row.
 * Store order of the spawn body (E1E80, E1E40, E1E60, E1E70, E1E50, E1DE0), all seven traveller arrays in .sdata,
 * prototypes from matched callers, PAL spark-copy offsets. The remaining spill-slot order needs gcse's table at
 * 435 buckets (433 here): three named-constant locals for the spark/arc arguments (life = 25, white = 0x7F7F7F7F,
 * count = 1) give exactly that and 10 diff (scratch w8b/best2.c), but their only job is the table size, so they
 * count as steering and are left out. Then left: arc colours (the first-stored k gets $a0; retail none) and the
 * update-loop b slot (0x2B0 vs retail's 0x270). */
/* func_L01_0037F948 (Claude wave 14 r54, 2026-11-28; w8b 2026-12-02). */
/* PAL near miss, file line (-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division @ps2as), existing divs
 * row 'func_L01_0037F948 0 2 2 2 2'. w8b: 876 -> 74 diff (973 vs 973 insns, 102 changed lines aligned, was 472).
 * What fixed it (all plain C, no flags):
 *  - spawn body store order (E1E70, E1E40, E1E50, E1E80, E1E60, E1DE0 = *vars): retail's reload regs come from
 *    the round-robin spill set; the old order made reload spill $a2 for `*vars` there, which shifted reload
 *    registers ($a2 vs $v0/$v1) all over the function (876 -> 263 alone).
 *  - `next = i + 1` after the j loop (j = 0 lands in the func_0038CE90 delay slot like retail).
 *  - c0/c1: global-alloc priority c1 2*7/73 just beat sgn 3*14/221; writing c1 before c0 in the level>=4 branch
 *    makes c1 live 74 so sgn gets $s1 (retail). Side effect: that branch's lui/ori order is c1-first (8 rows).
 *  - arc colours declared k0, k2, k1, k3, k4 (k2/k1 regs as retail).
 *  - E1E40 and E1E60 with section(".sdata") (la form): loop.c no longer hoists E1E40's base, so no E1E40 giv
 *    in the update loop (retail recomputes it). E1E50/E1E70 should also be la form (their update-loop rows say
 *    so), but with all four the gcse expression table drops 435 -> 433 buckets and the hoisted sp+N spill slots
 *    0x2d4..0x2e8 rotate (needs 434..436); not solved.
 *  - prototypes of func_L01_0046B458 / func_L01_0046E5A8 from matched callers (floats 3rd/4th): arg-move order.
 *  - spark copies as *(D_L01_0028F660 + 11) / *(D_L01_0028F720 + 11) (retail loads F7D0 direct, not F720+0xB0).
 * Still differs: spawn body local-alloc (k in $t1 vs $t2, E1E40/E1E70 address regs; 720 store orders tried),
 * arc k0 in $a0 (retail $t2), update-loop b at 0x2B0 (retail 0x270 via the 0x2E4 hoisted pseudo; scope moves
 * no help, function-scope b worse), the E1E50/E1E70 la form above. */
#include "common.h"

/* localdecomp:start func_L01_0037F948 */
#include "vu0.h"
#include "structs/weapon.h"
typedef int Q_0037F860 __attribute__((mode(TI)));
typedef struct {f32 x,y,z,w;} __attribute__((aligned(16))) V_0037F860;
typedef struct {
    Q_0037F860 pos;     /* 0x00 */
    u8 *target;         /* 0x10 */
    u8 pad_14[0x48 - 0x14];
    f32 yaw;            /* 0x48 */
    f32 pitch;          /* 0x4C */
} Vars_0037F948;
typedef struct {
    u8 pad_0[0x18];
    u8 *moby;           /* 0x18 */
    u8 pad_1C[4];
    Q_0037F860 pos;     /* 0x20 */
} Hit_0037F948;
typedef struct {
    u8 pad_0[0x25C0];
    u8 *moby;           /* 0x25C0 */
} Hero_0037F948;
extern f32 D_L01_001DDB84;
extern f32 D_L01_001E1DD0_0037F948;
__asm__(".extern D_L01_001E1DD0_0037F948, 16");
extern Q_0037F860 D_L01_0028F5A0[];
extern s32 D_L01_001E1E84;
extern u8 D_L01_001E1E80[3] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1E80, 16");
extern Q_0037F860 D_L01_001E1E10[3] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1E10, 48");
__asm__(".extern D_L01_001DDB84, 4");
__asm__(".extern D_L01_001E1E84, 16");
extern f32 D_L01_001E1E70[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1E70, 12");
extern f32 D_L01_001E1E50[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1E50, 12");
extern Q_0037F860 D_L01_001E1DE0[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1DE0, 48");
extern s32 D_L01_001E1E40[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1E40, 12");
extern f32 D_L01_001E1E60[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1E60, 12");
extern f32 D_L01_001E1DD4_0037F948;
__asm__(".extern D_L01_001E1DD4_0037F948, 16");
extern s8 D_L01_001DDC33;
__asm__(".extern D_L01_001DDC33, 16");
extern Q_0037F860 D_L01_0028F660[];
extern Q_0037F860 D_L01_0028F720[];
extern Q_0037F860 D_L01_0028F7E0[][20];
extern Hit_0037F948 D_L01_001EAA00_0037F948;
extern Hero_0037F948 D_001A4BE0_0037F948;
extern struct WeaponRow D_L01_002C5600[];
extern u8 D_001425C0[];
extern u8 D_001A4EC0[];
extern u8 *D_L01_00221098[];
extern u8 D_L01_001D66B0[8];
extern f32 D_L01_001DDBC0, D_L01_001DDBC8, D_L01_001DDBCC, D_L01_001DDBD4, D_L01_001DDBD8, D_L01_001DDBDC;
extern f32 D_L01_001DDBFC, D_L01_001DDC00, D_L01_001DDC04, D_L01_001DDC0C, D_L01_001DDC10, D_L01_001DDC18;
extern f32 D_L01_001DDC28, D_L01_001DDC2C, D_L01_001DDC38;
extern s32 D_L01_001DDBC4, D_L01_001DDC14, D_L01_001DDC1C, D_L01_001DDC20;
__asm__(".extern D_L01_001DDBC0, 4");
__asm__(".extern D_L01_001DDBC4, 4");
__asm__(".extern D_L01_001DDBC8, 4");
__asm__(".extern D_L01_001DDBCC, 4");
__asm__(".extern D_L01_001DDBD4, 4");
__asm__(".extern D_L01_001DDBD8, 4");
__asm__(".extern D_L01_001DDBDC, 4");
__asm__(".extern D_L01_001DDBFC, 4");
__asm__(".extern D_L01_001DDC00, 4");
__asm__(".extern D_L01_001DDC04, 4");
__asm__(".extern D_L01_001DDC0C, 4");
__asm__(".extern D_L01_001DDC10, 4");
__asm__(".extern D_L01_001DDC14, 4");
__asm__(".extern D_L01_001DDC18, 4");
__asm__(".extern D_L01_001DDC1C, 4");
__asm__(".extern D_L01_001DDC20, 4");
__asm__(".extern D_L01_001DDC28, 4");
__asm__(".extern D_L01_001DDC2C, 4");
__asm__(".extern D_L01_001DDC38, 4");


static __inline__ void vst_0037F948(void *d, vu0_q r) {
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(r));
}
static __inline__ void vadd_ab_0037F948(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    vst_0037F948(d, qr);
}
static __inline__ void vadd_ba_0037F948(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    vst_0037F948(d, qr);
}
static __inline__ void vsubst_0037F948(void *d, vu0_q qa, vu0_q qb) {
    vu0_q qr;
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    vst_0037F948(d, qr);
}
static __inline__ void vsub_ab_0037F948(void *d, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    vsubst_0037F948(d, qa, qb);
}
static __inline__ void vsub_ba_0037F948(void *d, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    vsubst_0037F948(d, qa, qb);
}
void func_L01_0037F948(void *obj) {
    extern void func_L01_0037F860(u8 *);
    extern void func_L01_00380880(u8 *);
    extern f32 func_L01_0044AE78(f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE20(void *, void *, f32);
    extern f32 *func_00382348(s32);
    extern void func_00382760(void *, f32, f32, f32);
    extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
    extern f32 func_0038CE68(void *, void *);
    extern f32 func_0038CEA8(void *);
    extern void func_L01_004CAB30(void *, void *);
    extern void func_0038CDF8(void *, void *, void *, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038D890(void *, void *, void *, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern void func_0038D028(void *, void *, void *);
    extern void func_L01_00404A10(void *, void *);
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382468(s32);
    extern f32 func_L01_00443A18(f32, f32);
    extern u8 *func_L01_0046B458(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
    extern u8 *func_L01_0046E5A8(void *, s32, f32, f32, s32, s32, s32, void *, u8 *);
    extern s32 func_0038CAD0(void *);
    V_0037F860 bend;
    V_0037F860 seg;
    V_0037F860 up;
    V_0037F860 end;
    V_0037F860 tmp;
    u8 *hits[128];
    V_0037F860 dir;
    V_0037F860 a;
    u8 *self = obj;
    Vars_0037F948 *vars = *(Vars_0037F948 **)(self + 0x68);
    f32 *rec;
    f32 dist;
    f32 size;
    s32 n;
    s32 tries;
    s32 i;
    s32 j;
    s32 h;
    s32 k;
    s32 q;
    s32 sgn;
    s32 next;
    s32 c0;
    s32 c1;
    u8 *p;

    up.x = 0.0f;
    up.w = 1.0f;
    func_L01_0037F860(self);
    D_L01_001E1DD4_0037F948 = func_L01_0044AE78(D_L01_001E1DD4_0037F948 + D_L01_001DDBC8);
    func_0038CF68(&bend, self + 0xD0, -D_L01_001E1DD0_0037F948);
    if (vars->target != 0 && (rec = func_00382348((s32)vars->target)) != 0) {
        func_0038CE20(&tmp, vars->target + 0xE0, rec[4]);
        vadd_ba_0037F948(&end, vars->target + 0x10, &tmp);
    } else {
        func_00382760(&end, D_L01_001DDB84, vars->yaw, vars->pitch);
        vadd_ab_0037F948(&end, &end, vars);
    }
    n = 0;
    dist = D_L01_001DDB84;
    tries = 0;
    if (vars->target == 0) {
        *(Q_0037F860 *)&tmp = *(Q_0037F860 *)vars;
        while (func_003D3CB0(&tmp, &end, 20, D_001A4BE0_0037F948.moby, 0) != 0 && ++tries < 7) {
            u8 *m = D_L01_001EAA00_0037F948.moby;
            V_0037F860 b;
            f32 d;

            if (m != 0 && (*(s16 *)(m + 0xAA) == 0x1BC3 || *(s16 *)(m + 0xAA) == 0x189B)) {
                hits[n++] = m;
                *(s32 *)(m + 0x98) = 0;
                if (n < 128) {
                    *(Q_0037F860 *)&tmp = D_L01_001EAA00_0037F948.pos;
                    continue;
                }
            }
            vec_sub_ba(&dir, vars, &D_L01_001EAA00_0037F948.pos);
            d = func_0038CE68(D_001A4BE0_0037F948.moby + 0xE0, &dir);
            func_0038CE20(&a, D_001A4BE0_0037F948.moby + 0xE0, d);
            vec_sub_ab(&b, &dir, &a);
            dist = func_0038CEA8(&b);
            break;
        }
        {
        for (h = 0; h < n; h++) {
            *(s32 *)(hits[h] + 0x98) = *(s32 *)(*(u8 **)(hits[h] + 0x24) + 0x10);
        }
        }
    } else {
        f32 d;

        vec_sub_ba(&tmp, vars, vars->target + 0x10);
        d = func_0038CE68(D_001A4BE0_0037F948.moby + 0xE0, &tmp);
        func_0038CE20(&dir, D_001A4BE0_0037F948.moby + 0xE0, d);
        vec_sub_ab(&a, &tmp, &dir);
        dist = func_0038CEA8(&a);
    }
    D_L01_001E1DD0_0037F948 = dist * D_L01_001DDBC0;
    D_L01_0028F5A0[0] = *(Q_0037F860 *)vars;
    D_L01_0028F660[0] = *(Q_0037F860 *)vars;
    D_L01_0028F720[0] = *(Q_0037F860 *)vars;
    for (i = 1; i < 12; i = next) {
        {
        V_0037F860 b;
        V_0037F860 mat[4];
        f32 t;
        f32 s;
        f32 len;
        f32 r;
        f32 ang;

        func_L01_004CAB30(&D_L01_0028F5A0[i], &D_L01_0028F5A0[i]);
        t = (f32)i * D_L01_001DDBC0;
        s = 0.9f + (0.4f - 0.9f) * t;
        vec_sub_ab(&seg, &D_L01_0028F5A0[i], D_L01_0028F5A0 + i - 1);
        if (i > D_L01_001DDBC4 && vars->target != 0) {
            vec_sub_ab(&tmp, vars->target + 0x10, &D_L01_0028F5A0[i]);
            func_0038CF68(&tmp, &tmp, D_L01_001E1DD0_0037F948);
            func_0038CDF8(&bend, &bend, &tmp, 0.2f);
        }
        func_0038CDF8(&tmp, &seg, &bend, s);
        len = func_0038CEA8(&tmp);
        if (len == 0.0f) {
            D_L01_0028F5A0[i] = *(D_L01_0028F5A0 + i - 1);
        } else {
            func_0038CE20(&tmp, &tmp, D_L01_001E1DD0_0037F948 / len);
            vec_add_ba(&D_L01_0028F5A0[i], D_L01_0028F5A0 + i - 1, &tmp);
        }
        vec_sub_ab(&dir, &D_L01_0028F5A0[i], D_L01_0028F5A0 + i - 1);
        func_0038CE90(&a, &dir, D_001A4EC0);
        func_0038CF68(&a, &a, D_L01_001DDBD8 + (D_L01_001DDBDC - D_L01_001DDBD8) * t);
        for (j = 0; j < 20; j++) {
            func_0038D890(&b, &a, &dir, (f32)j * D_L01_001DDBD4);
            vec_add_ab(&D_L01_0028F7E0[i][j], &b, &D_L01_0028F5A0[i]);
        }
        *(Q_0037F860 *)&mat[3] = D_L01_0028F5A0[i];
        next = i + 1;
        func_0038CF68(&mat[0], &dir, 1.0f);
        func_0038CF68(&mat[1], &a, 1.0f);
        func_0038CE90(&mat[2], &mat[1], &mat[0]);
        r = D_L01_001DDBFC + (D_L01_001DDC00 - D_L01_001DDBFC) * t;
        ang = func_L01_0044AE78(D_L01_001E1DD4_0037F948 + D_L01_001DDBCC * (f32)i);
        up.y = r * func_0038D0B0(ang);
        up.z = r * func_0038D098(ang);
        func_0038D028(&D_L01_0028F660[i], &up, mat);
        up.z = -up.z;
        func_0038D028(&D_L01_0028F720[i], &up, mat);
        }
    }
    func_L01_00404A10(func_L01_00380880, self);
    size = func_003824E0(0.1f, 1.7f);
    c0 = 0x7F7F1010;
    c1 = 0x7FFF4F10;
    sgn = func_00382468(2);
    if (sgn == 0) {
        sgn--;
    }
    if (D_L01_002C5600[D_001425C0[0x8F]].level >= 4) {
        c0 = 0x7F10107F;
        c1 = 0x7F104FFF;
    }
    if (func_00382468(2) == 0) {
        *(Q_0037F860 *)&tmp = *(D_L01_0028F660 + 11);
        p = func_L01_0046B458(&tmp, 25, size * 0.1f, size, c0, 0, sgn, D_L01_001D66B0, 0.003f, 1);
        if (p != 0) {
            p[2] = D_L01_00221098[97][7];
        }
        sgn = -sgn;
        p = func_L01_0046B458(&tmp, 25, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, sgn, D_L01_001D66B0, 0.003f, 1);
        if (p != 0) {
            p[2] = D_L01_00221098[97][7];
        }
    }
    if (func_00382468(2) == 0) {
        *(Q_0037F860 *)&tmp = *(D_L01_0028F720 + 11);
        p = func_L01_0046B458(&tmp, 25, size * 0.1f, size, c1, 0, sgn, D_L01_001D66B0, 0.003f, 1);
        if (p != 0) {
            p[2] = D_L01_00221098[97][7];
        }
        sgn = -sgn;
        p = func_L01_0046B458(&tmp, 25, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, sgn, D_L01_001D66B0, 0.003f, 1);
        if (p != 0) {
            p[2] = D_L01_00221098[97][7];
        }
    }
    vec_sub_ab(&dir, &D_L01_0028F5A0[1], &D_L01_0028F5A0[0]);
    func_0038CF68(&dir, &dir, D_L01_001DDC04 * 1.2f);
    if (func_00382468(2) == 0) {
        s32 cols[5];
        V_0037F860 d;
        V_0037F860 e;
        s32 k0;
        s32 k1;
        s32 k2;
        s32 k3;
        s32 k4;
        s32 sel;
        s32 cnt;
        f32 r1;

        func_0038CF68(&a, self + 0xD0, D_L01_001DDC10);
        vec_add_ab(&tmp, &D_L01_0028F5A0[0], &a);
        k0 = 0x7FFF7F30;
        k1 = 0x7FFF6400;
        k2 = 0x7FFF2020;
        k3 = 0x7FFF7F00;
        k4 = 0x7FFF2020;
        if (D_L01_002C5600[D_001425C0[0x8F]].level >= 4) {
            k0 = 0x7F307FFF;
            k1 = 0x7F0064FF;
            k2 = 0x7F2020FF;
            k3 = 0x7F4080FF;
            k4 = 0x7F204080;
        }
        cols[1] = k1;
        cols[0] = k0;
        cols[2] = k2;
        cols[3] = k3;
        cols[4] = k4;
        sel = cols[func_00382468(5)];
        r1 = func_L01_00443A18(0.0f, D_L01_001DDC0C);
        func_0038D890(&d, &dir, D_001A4EC0, func_L01_00443A18(0.0f, D_L01_001DDC0C));
        func_0038CE90(&e, &dir, D_001A4EC0);
        func_0038D890(&d, &d, &e, r1);
        cnt = (s32)(dist * 1.2f / (D_L01_001DDC04 * 1.2f));
        if (vars->target != 0) {
            cnt *= 3;
        }
        p = func_L01_0046E5A8(&tmp, cnt, size * 0.1f, size, sel, 0, sgn, &d, vars->target);
        if (p != 0) {
            p[2] = D_L01_00221098[97][6];
        }
        p = func_L01_0046E5A8(&tmp, cnt, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, -sgn, &d, vars->target);
        if (p != 0) {
            p[2] = D_L01_00221098[97][6];
        }
    }
    if (func_0038CAD0(&D_L01_001E1E84) != 0) {
        D_L01_001E1E84 = (D_L01_001DDC14 * 5 + 2) / 6;
        for (k = 0; k < 3; k++) {
            if (D_L01_001E1E80[k] == 0) {
                D_L01_001E1E80[k] = 1;
                D_L01_001E1E40[k] = (D_L01_001DDC1C * 5 + 2) / 6;
                D_L01_001E1E60[k] = 0.0f;
                D_L01_001E1E70[k] = D_L01_001DDC2C;
                D_L01_001E1E50[k] = (f32)D_L01_001DDC33;
                D_L01_001E1DE0[k] = *(Q_0037F860 *)vars;
                vec_sub_ba(&a, &D_L01_0028F5A0[1], &D_L01_0028F5A0[0]);
                func_0038CF68(&D_L01_001E1E10[k], &a, 1.0f);
                break;
            }
        }
    }
    for (q = 0; q < 3; q++) {
        if (D_L01_001E1E80[q] != 0) {
            if (func_0038CAD0(&D_L01_001E1E40[q]) != 0) {
                D_L01_001E1E80[q] = 0;
            } else {
                V_0037F860 b;
                f32 step;
                f32 frac;
                f32 rem;
                f32 len;
                s32 at;

                if (D_L01_001E1E40[q] < D_L01_001DDC20) {
                    D_L01_001E1E50[q] -= D_L01_001DDC38;
                }
                step = D_L01_001DDC18 * 0.020000001f;
                D_L01_001E1E60[q] += step;
                frac = D_L01_001E1E60[q] / D_L01_001DDB84;
                if (frac > 1.0f) {
                    frac = 1.0f;
                }
                D_L01_001E1E70[q] = D_L01_001DDC2C + (D_L01_001DDC28 - D_L01_001DDC2C) * frac;
                if (D_L01_001E1E60[q] >= D_L01_001DDB84) {
                    func_0038CE20(&a, &D_L01_001E1E10[q], step);
                    vec_add_ab(&D_L01_001E1DE0[q], &D_L01_001E1DE0[q], &a);
                } else {
                    at = (s32)(D_L01_001E1E60[q] / D_L01_001E1DD0_0037F948);
                    rem = D_L01_001E1E60[q] - (f32)at * D_L01_001E1DD0_0037F948;
                    D_L01_001E1DE0[q] = D_L01_0028F5A0[at];
                    if (at == 11) {
                        vsub_ab_0037F948(&a, &D_L01_0028F5A0[11], &D_L01_0028F5A0[10]);
                    } else {
                        vsub_ba_0037F948(&a, D_L01_0028F5A0 + at + 1, &D_L01_0028F5A0[at]);
                    }
                    len = func_0038CEA8(&a);
                    if (len != 0.0f) {
                        len = 1.0f / len;
                        func_0038CE20(&b, &a, rem * len);
                        vec_add_ba(&D_L01_001E1DE0[q], &D_L01_001E1DE0[q], &b);
                        func_0038CF68(&b, &a, len);
                        func_0038CDF8(&D_L01_001E1E10[q], &D_L01_001E1E10[q], &b, 0.1f);
                        func_0038CF68(&D_L01_001E1E10[q], &D_L01_001E1E10[q], 1.0f);
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L01_0037F948 */
