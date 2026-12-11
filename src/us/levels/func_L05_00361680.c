#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

#include "vu0.h"

/* NTSC-U counterpart of func_L05_003629B8 (src/levels/shared/L05_003629B8.c): each distance step
 * is the speed times 1/60 where PAL's is times 0.02, and the step vector 4/60 of the direction where
 * PAL's is 0.08 (a 60 Hz frame against a 50 Hz one) */
/* localdecomp:start func_L05_00361680 */
typedef int Q_3629B8 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V_3629B8;
typedef struct { V_3629B8 origin, pos, dir; u8 pad30[4]; float distance, age, damage; } P_3629B8;
typedef struct { u8 pad[0x68]; P_3629B8 *p; u8 pad6c[0xaa - 0x6c]; s16 kind; u8 padac[12]; void *owner; } M_3629B8;
typedef struct { u8 pad[0x18]; M_3629B8 *obj; u8 gap[4]; V_3629B8 pos; } HitGlobal_3629B8;
typedef struct { u8 pad[0x1a]; u16 kind; u8 rest[0x14]; } Hit_3629B8;
extern float D_L05_001DDA80_00361680, D_L05_001DDA84_00361680, D_L05_001DDA88, D_L05_001DDA8C, D_L05_001DDA90, D_L05_001DDA94, D_L05_001DDA98;
extern int D_L05_001DDA9C, D_L05_001DDAA0;
__asm__(".extern D_L05_001DDA80_00361680,4");
__asm__(".extern D_L05_001DDA84_00361680,4");
__asm__(".extern D_L05_001DDA88,4");
__asm__(".extern D_L05_001DDA8C,4");
__asm__(".extern D_L05_001DDA90,4");
__asm__(".extern D_L05_001DDA94,4");
__asm__(".extern D_L05_001DDA98,4");
__asm__(".extern D_L05_001DDA9C,4");
__asm__(".extern D_L05_001DDAA0,4");
extern M_3629B8 *D_L05_001EA758[];
extern HitGlobal_3629B8 D_L05_001EA740[];
extern void func_L05_00361BA8(u8 *);
extern void fe_func_0038CF68(void *, void *, float);
extern float fe_func_0038CF38(void *, void *);
extern void func_L01_00443628(void *, M_3629B8 *, int, float, void *);
extern void func_L01_004C76B8(void);
extern void func_L01_004C76F0(void);
extern int fe_func_003D3CB0(void *, void *, int, void *, void *);
extern int func_L01_00452F60(void *);
extern void func_L05_00361FF8_00361680(void *, int);
extern void func_L01_00452F40(void *, int);
extern void fe_func_003C2880(void *);
extern int fe_func_00382468(int);
extern float fe_func_003824E0(float, float);
extern u8 *func_L01_00467288(void *, void *, int, float, float);
extern void func_L01_004026A0(void *, void *);

void func_L05_00361680(M_3629B8 *m) {
    V_3629B8 start;
    V_3629B8 step;
    Hit_3629B8 hit;
    V_3629B8 mid;
    V_3629B8 retreat;
    P_3629B8 *p = m->p;
    int collided;
    HitGlobal_3629B8 *g;
    V_3629B8 *point;
    V_3629B8 *dst;
    u8 *particle;
    float damage;
    p->age += 1.0f;
    if (p->age > 2.0f) start = p->pos;
    else start = p->origin;
    damage = p->damage;
    if (p->age < D_L05_001DDA88) {
        p->distance += D_L05_001DDA80_00361680 * 0.0166666675f;
        fe_func_0038CF68(&p->pos, &p->dir, p->distance);
        fe_func_0038CF68(&step, &p->dir, 0.0666666701f);
        func_L01_00443628(&hit, m, 0x10001, damage, &step);
        hit.kind = m->kind;
        vec_add_ba(&p->pos, &p->origin, &p->pos);
        fe_func_0038CF68(&mid, &p->dir, -(D_L05_001DDA80_00361680 * 0.0166666675f));
        vec_add_ab(&mid, &mid, &p->pos);
        func_L01_004C76B8();
        collided = fe_func_003D3CB0(&start, &p->pos, 0, m, &hit);
        if (collided && D_L05_001EA758[0] && D_L05_001EA758[0]->kind == 0x186d && ((u8 *)D_L05_001EA758[0])[0x20] != 2 && ((u8 *)D_L05_001EA758[0])[0x20] != 5) ((u8 *)D_L05_001EA758[0])[0x20] = 4;
        func_L01_004C76F0();
        if (collided && (g = D_L05_001EA740, g->obj != m->owner) && (!g->obj || g->obj->kind != 0x1625)) goto impact;
    } else if (p->age >= D_L05_001DDA88 && p->age < D_L05_001DDA8C) {
        if (fe_func_0038CF38(&p->origin, &p->pos) > D_L05_001DDA80_00361680 * 0.0166666675f) {
            p->distance += D_L05_001DDA80_00361680 * 0.0166666675f;
            fe_func_0038CF68(&p->pos, &p->dir, p->distance);
            fe_func_0038CF68(&step, &p->dir, 0.0666666701f);
            func_L01_00443628(&hit, m, 0x10001, damage, &step);
            hit.kind = m->kind;
            vec_add_ba(&p->pos, &p->origin, &p->pos);
            /* Dead store kept by user ruling (2026-12-10): the first `point = &retreat` is overwritten at
             * once, but it puts the frame address (fp + 96) into cse's table in this extended block, so
             * `dst = &retreat` gets a REG_EQUAL note and local-alloc folds it back into the call's
             * addiu $a0,$sp,0x60 (update_equiv_regs), which gives retail's argument order. No live form
             * exists: retail computes &retreat nowhere else, and without the earlier copy dst is 3 off. */
            point = &retreat;
            point = &p->pos;
            dst = &retreat;
            fe_func_0038CF68(&mid, &p->dir, -(D_L05_001DDA80_00361680 * 0.0166666675f));
            vec_add_ab(&mid, &mid, point);
            func_L01_004C76B8();
            collided = fe_func_003D3CB0(&start, point, 0, m, &hit);
            if (collided && D_L05_001EA758[0] && D_L05_001EA758[0]->kind == 0x186d && ((u8 *)D_L05_001EA758[0])[0x20] != 2 && ((u8 *)D_L05_001EA758[0])[0x20] != 5) ((u8 *)D_L05_001EA758[0])[0x20] = 4;
            func_L01_004C76F0();
            if (collided && (g = D_L05_001EA740, g->obj != m->owner) && (!g->obj || g->obj->kind != 0x1625)) {
impact:
                point = &g->pos;
                p->pos = *point;
                if (!func_L01_00452F60(m)) {
                    func_L05_00361FF8_00361680(point, 20);
                    func_L01_00452F40(m, 1);
                }
                fe_func_003C2880(m);
                return;
            }
            fe_func_0038CF68(dst, &p->dir, D_L05_001DDA84_00361680 * 0.0166666675f);
            vec_add_ab(&p->origin, &p->origin, &retreat);
        } else return;
    } else {
        goto expired;
    }
    if (!fe_func_00382468(D_L05_001DDAA0)) {
        float f = fe_func_003824E0(D_L05_001DDA90, D_L05_001DDA94);
        particle = func_L01_00467288(&p->pos, 0, D_L05_001DDA9C, f, D_L05_001DDA98 * 210000.0f);
        if (particle) particle[1] = 0;
    }
    func_L01_004026A0(func_L05_00361BA8, m);
    return;
expired:
    func_L05_00361FF8_00361680(&p->pos, 20);
    fe_func_003C2880(m);
}
/* localdecomp:end func_L05_00361680 */
