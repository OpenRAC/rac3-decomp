/* w17c (2026-12-03): 22 -> 2 at all 15 places (39-53), checked with CHKLINE '-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack
 * -mno-check-zero-division @ps2as' and CHKDIVS 'func_L39_0053E300 2 2 2 2' (gen_divs_nops.counts on the retail words:
 * [2, 2, 2, 2]). NEEDS: a file cut 0x0053E300 to the end of L39_0053DA40.c (0x0053E740, where L39_0053E740.c starts;
 * every place's address is 8-aligned) onto that vu0 line, and the divs row.
 * What changed: (1) uv stores in the order 0,1,2,3,5,6,7,4 (sched1 issues last-use stores first: retail's 1.0f/5.0f
 * last uses are uv[7] then uv[4]; fixes the f0/f1 swap and store order; 0,1,2,3,7,5,6,4 also works). (2) The uv loop as
 * `for (uv = q.uv, i = 3; i >= 0; i--, uv += 2) { *uv -= s->f18; ... *uv += 7.0f; }` (compound ops; the old
 * `*uv = *uv - ...` with `uv += 2` in the body gave the t0/a3 counter). (3) i and uv declared in a block around the loop:
 * i's alloc priority (7 refs / 42, REG_EQUAL doubled) ties pseudo 198 (the c[2]/c[3] colour, 3/9, prefers a0); declared
 * at the top, i has the lower pseudo number, wins the tie and skips a0 (global.c regs_someone_prefers) -> a3; declared
 * in the block, its number is above 198 and it takes a0 as retail. Writing i = 3 first instead also gives a0 but puts
 * `addiu a0,3` before `addiu a1,sp,0x50` (4).
 * Left (2): the first two lqc2 0x10($s2): retail loads e's a0->pos (vf2) before vec_copy's (vf1). sched1 ties them
 * (priority 44 both: copy load -> copy sqc2 -> e's sqc2 (BLKmode "=m" stores conflict) vs e.a -> vsub -> e's sqc2),
 * weight/class/dependents equal, so luid puts the copy first. e before the copy in source makes the copy sqc2 follow
 * e's sqc2 (BLK output dep) and the copy's vf value spills (112-135). Tried: every order of d / d.z / copy / e
 * (spill or worse), vec_sub_ba for e and f, a cam pointer / index local (removes the cam load's alias dep on the copy,
 * still 2/4), pos as a C or vu0_q copy (lq/sq, 115). */
#include "common.h"
#include "vu0.h"
typedef struct { u8 r, g, b; } RGB_0053E300;
extern RGB_0053E300 D_L39_002462A8[1];

/* localdecomp:start func_L39_0053E300 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0053E300;
typedef struct { V_0053E300 v[4]; u32 c[4]; f32 uv[8]; u8 p70[0x20]; } Q_0053E300;
typedef struct { u8 p0[0x10]; V_0053E300 pos; u8 p20[0x48]; u8 *f68; } O_0053E300;
typedef struct { u8 p0[0x18]; f32 f18; s32 f1C; u8 p20[8]; s32 f28; } S_0053E300;
typedef struct { V_0053E300 pos; u8 p10[0x450]; } Cam_0053E300;
typedef struct { u8 p0[0x88]; s32 f88[24]; s32 fE8[8]; } G_0053E300;
extern G_0053E300 *D_L39_00352B4C_0053E300[];
extern Cam_0053E300 D_L39_0024DE80[];
extern s32 D_L39_00241118;
__asm__(".extern D_L39_00241118, 16");
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003D2DA0(void *, s32, s32);

void func_L39_0053E300(O_0053E300 *a0) {
    Q_0053E300 q;
    V_0053E300 d;
    V_0053E300 e;
    V_0053E300 f;
    V_0053E300 c0;
    V_0053E300 pos;
    S_0053E300 *s;
    s32 c;
    s32 lvl;
    s32 r;
    s32 g;
    s32 b;
    s32 r2;

    s = (S_0053E300 *)a0->f68;
    c = D_L39_00352B4C_0053E300[0]->f88[s->f1C];
    lvl = D_L39_00352B4C_0053E300[0]->fE8[s->f1C];
    if (c == -1) {
        r = 0xFF;
        g = 0xFF;
        b = 0xFF;
    } else {
        f32 fl;
        f32 base;
        if (lvl > 0x50) {
            s->f28 = 1;
        }
        fl = (f32)lvl;
        base = (100.0f - fl) * 255.0f / 100.0f;
        r = (s32)((f32)D_L39_002462A8[c].r * fl / 100.0f + base) & 0xFF;
        g = (s32)((f32)D_L39_002462A8[c].g * fl / 100.0f + base) & 0xFF;
        b = (s32)((f32)D_L39_002462A8[c].b * fl / 100.0f + base) & 0xFF;
    }
    func_003D93B0(&q, 0x17, 0, 0x80);
    q.c[0] = q.c[1] = 0x40000000 | (b << 16) | (g << 8) | r;
    q.c[3] = q.c[2] = (b << 16) | (g << 8) | r;
    q.uv[0] = 0.0f;
    q.uv[1] = 0.0f;
    q.uv[2] = 0.0f;
    q.uv[3] = 1.0f;
    q.uv[5] = 0.0f;
    q.uv[6] = 5.0f;
    q.uv[7] = 1.0f;
    q.uv[4] = 5.0f;
    {
        s32 i;
        f32 *uv;

        for (uv = q.uv, i = 3; i >= 0; i--, uv += 2) {
            *uv -= s->f18;
            if (*uv <= 7.0f) {
                *uv += 7.0f;
            }
        }
    }
    s->f18 = s->f18 + 0.1f;
    if (s->f18 >= 4.0f) {
        s->f18 = s->f18 - 4.0f;
    }
    d = a0->pos;
    d.z = 500.0f;
    vec_copy(&pos, &a0->pos);
    vec_sub_ab(&e, &a0->pos, &D_L39_0024DE80[D_L39_00241118].pos);
    vec_sub_ab(&f, &d, &pos);
    func_0038CE90(&c0, &e, &f);
    func_0038CF68(&c0, &c0, 2.0f);
    vec_add_ba(&q.v[0], &a0->pos, &c0);
    vec_sub_ab(&q.v[1], &a0->pos, &c0);
    vec_add_ba(&q.v[2], &d, &c0);
    vec_sub_ab(&q.v[3], &d, &c0);
    func_003D2DA0(&q, 0, 0);
    func_003D93B0(&q, 0xE, 1, 0x80);
    r2 = r + 0x20;
    if (r2 >= 0x100) {
        r2 = 0xFF;
    }
    q.c[0] = q.c[1] = 0x40000000 | (b << 16) | (g << 8) | r2;
    q.c[3] = q.c[2] = (b << 16) | (g << 8) | r2;
    q.uv[0] = 0.0f;
    q.uv[1] = 0.0f;
    q.uv[2] = 0.0f;
    q.uv[3] = 1.0f;
    q.uv[4] = 1.0f;
    q.uv[5] = 0.0f;
    q.uv[6] = 1.0f;
    q.uv[7] = 1.0f;
    func_0038CF68(&c0, &c0, 6.0f);
    vec_add_ba(&q.v[0], &a0->pos, &c0);
    vec_sub_ab(&q.v[1], &a0->pos, &c0);
    vec_add_ba(&q.v[2], &d, &c0);
    vec_sub_ab(&q.v[3], &d, &c0);
    func_003D2DA0(&q, 0, 0);
}
/* localdecomp:end func_L39_0053E300 */
