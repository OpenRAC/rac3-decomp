#include "common.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

#include "vu0.h"

/* NTSC-U counterpart of func_L05_003629B8 (src/levels/shared/L05_003629B8.c): each distance step
 * is the speed times 1/60 where PAL's is times 0.02, and the step vector 4/60 of the direction where
 * PAL's is 0.08 (a 60 Hz frame against a 50 Hz one) */
/* localdecomp:start func_L05_00361680 */
typedef int Q_3629B8 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V_3629B8;
typedef struct { V_3629B8 origin, pos, dir; u8 pad30[4]; float distance, age, damage; } SharpshooterBoltVars;
typedef struct { u8 pad[0x68]; SharpshooterBoltVars *p; u8 pad6c[0xaa - 0x6c]; s16 kind; u8 padac[12]; void *owner; } SharpshooterBoltMoby;
typedef struct { u8 pad[0x18]; SharpshooterBoltMoby *obj; u8 gap[4]; V_3629B8 pos; } SharpshooterBoltCollResult;
typedef struct { u8 pad[0x1a]; u16 kind; u8 rest[0x14]; } SharpshooterBoltDamage;
extern float D_L05_001DDA80_00361680, D_L05_001DDA84_00361680, sharpshooter_bolt_extend_frames_us, sharpshooter_bolt_lifetime_frames_us, sharpshooter_bolt_ripple_size_min_us, sharpshooter_bolt_ripple_size_max_us, sharpshooter_bolt_ripple_growth_us;
extern int sharpshooter_bolt_ripple_color_us, sharpshooter_bolt_ripple_chance_us;
__asm__(".extern D_L05_001DDA80_00361680,4");
__asm__(".extern D_L05_001DDA84_00361680,4");
__asm__(".extern D_L05_001DDA88,4");
__asm__(".extern D_L05_001DDA8C,4");
__asm__(".extern D_L05_001DDA90,4");
__asm__(".extern D_L05_001DDA94,4");
__asm__(".extern D_L05_001DDA98,4");
__asm__(".extern D_L05_001DDA9C,4");
__asm__(".extern D_L05_001DDAA0,4");
extern SharpshooterBoltMoby *coll_hit_moby_daxx_us[];
extern SharpshooterBoltCollResult coll_result_daxx_us[];
extern void sharpshooter_bolt_draw(u8 *);
extern void fe_func_0038CF68(void *, void *, float);
extern float fe_func_0038CF38(void *, void *);
extern void damage_info_fill(void *, SharpshooterBoltMoby *, int, float, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern int fe_func_003D3CB0(void *, void *, int, void *, void *);
extern int moby_is_triggered(void *);
extern void func_L05_00361FF8_00361680(void *, int);
extern void moby_set_triggered(void *, int);
extern void fe_func_003C2880(void *);
extern int fe_func_00382468(int);
extern float fe_func_003824E0(float, float);
extern u8 *particle_spawn_ripple(void *, void *, int, float, float);
extern void draw_callback_add(void *, void *);

void sharpshooter_bolt_update(SharpshooterBoltMoby *m) {
    V_3629B8 start;
    V_3629B8 step;
    SharpshooterBoltDamage hit;
    V_3629B8 mid;
    V_3629B8 retreat;
    SharpshooterBoltVars *p = m->p;
    int collided;
    SharpshooterBoltCollResult *g;
    V_3629B8 *point;
    V_3629B8 *dst;
    u8 *particle;
    float damage;
    p->age += 1.0f;
    if (p->age > 2.0f) start = p->pos;
    else start = p->origin;
    damage = p->damage;
    if (p->age < sharpshooter_bolt_extend_frames_us) {
        p->distance += D_L05_001DDA80_00361680 * 0.0166666675f;
        fe_func_0038CF68(&p->pos, &p->dir, p->distance);
        fe_func_0038CF68(&step, &p->dir, 0.0666666701f);
        damage_info_fill(&hit, m, 0x10001, damage, &step);
        hit.kind = m->kind;
        vec_add_ba(&p->pos, &p->origin, &p->pos);
        fe_func_0038CF68(&mid, &p->dir, -(D_L05_001DDA80_00361680 * 0.0166666675f));
        vec_add_ab(&mid, &mid, &p->pos);
        moby_list_coll_on();
        collided = fe_func_003D3CB0(&start, &p->pos, 0, m, &hit);
        if (collided && coll_hit_moby_daxx_us[0] && coll_hit_moby_daxx_us[0]->kind == 0x186d && ((u8 *)coll_hit_moby_daxx_us[0])[0x20] != 2 && ((u8 *)coll_hit_moby_daxx_us[0])[0x20] != 5) ((u8 *)coll_hit_moby_daxx_us[0])[0x20] = 4;
        moby_list_coll_off();
        if (collided && (g = coll_result_daxx_us, g->obj != m->owner) && (!g->obj || g->obj->kind != 0x1625)) goto impact;
    } else if (p->age >= sharpshooter_bolt_extend_frames_us && p->age < sharpshooter_bolt_lifetime_frames_us) {
        if (fe_func_0038CF38(&p->origin, &p->pos) > D_L05_001DDA80_00361680 * 0.0166666675f) {
            p->distance += D_L05_001DDA80_00361680 * 0.0166666675f;
            fe_func_0038CF68(&p->pos, &p->dir, p->distance);
            fe_func_0038CF68(&step, &p->dir, 0.0666666701f);
            damage_info_fill(&hit, m, 0x10001, damage, &step);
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
            moby_list_coll_on();
            collided = fe_func_003D3CB0(&start, point, 0, m, &hit);
            if (collided && coll_hit_moby_daxx_us[0] && coll_hit_moby_daxx_us[0]->kind == 0x186d && ((u8 *)coll_hit_moby_daxx_us[0])[0x20] != 2 && ((u8 *)coll_hit_moby_daxx_us[0])[0x20] != 5) ((u8 *)coll_hit_moby_daxx_us[0])[0x20] = 4;
            moby_list_coll_off();
            if (collided && (g = coll_result_daxx_us, g->obj != m->owner) && (!g->obj || g->obj->kind != 0x1625)) {
impact:
                point = &g->pos;
                p->pos = *point;
                if (!moby_is_triggered(m)) {
                    func_L05_00361FF8_00361680(point, 20);
                    moby_set_triggered(m, 1);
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
    if (!fe_func_00382468(sharpshooter_bolt_ripple_chance_us)) {
        float f = fe_func_003824E0(sharpshooter_bolt_ripple_size_min_us, sharpshooter_bolt_ripple_size_max_us);
        particle = particle_spawn_ripple(&p->pos, 0, sharpshooter_bolt_ripple_color_us, f, sharpshooter_bolt_ripple_growth_us * 210000.0f);
        if (particle) particle[1] = 0;
    }
    draw_callback_add(sharpshooter_bolt_draw, m);
    return;
expired:
    func_L05_00361FF8_00361680(&p->pos, 20);
    fe_func_003C2880(m);
}
/* localdecomp:end func_L05_00361680 */
