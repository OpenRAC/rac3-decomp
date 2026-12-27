#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"


#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"

/*
 * NTSC-U version of `sharpshooter_bolt_update`: each distance step is the speed times 1/60 where
 * PAL's is times 0.02, and the step vector 4/60 of the direction where PAL's is 0.08 (a 60 Hz
 * frame against a 50 Hz one).
 */
/* localdecomp:start func_L05_00361680 */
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
extern struct Moby *coll_hit_moby_daxx_us[];
extern struct CollResult coll_result_daxx_us[];
extern void sharpshooter_bolt_draw(u8 *);
extern void vec_set_length_us(void *, void *, float);
extern float vec_distance_xy_us(void *, void *);
extern void damage_info_fill(void *, struct Moby *, int, float, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern int coll_line_us(void *, void *, int, void *, void *);
extern int moby_is_triggered(void *);
extern void func_L05_00361FF8_00361680(void *, int);
extern void moby_set_triggered(void *, int);
extern void moby_remove_us(void *);
extern int fe_func_00382468(int);
extern float rand_range_us(float, float);
extern struct Particle *particle_spawn_ripple(void *, void *, int, float, float);
extern void draw_callback_add(void *, void *);

/* Update for the Sharpshooter's bolt. The head flies out for a while, then the tail catches up,
   damaging what the line between them hits; on a hit or when its time is up it explodes and is
   removed. */
void sharpshooter_bolt_update_us(struct Moby *m) {
    vu0_v4 start;
    vu0_v4 step;
    SharpshooterBoltDamage hit;
    vu0_v4 mid;
    vu0_v4 retreat;
    SharpshooterBoltVars *p = m->pvar;
    int collided;
    struct CollResult *g;
    vu0_v4 *point;
    vu0_v4 *dst;
    struct Particle *particle;
    float damage;
    p->age += 1.0f;
    if (p->age > 2.0f) start = p->pos;
    else start = p->origin;
    damage = p->damage;
    if (p->age < sharpshooter_bolt_extend_frames_us) {
        p->distance += D_L05_001DDA80_00361680 * 0.0166666675f;
        vec_set_length_us(&p->pos, &p->dir, p->distance);
        vec_set_length_us(&step, &p->dir, 0.0666666701f);
        damage_info_fill(&hit, m, 0x10001, damage, &step);
        hit.kind = m->oclass;
        vec_add_ba(&p->pos, &p->origin, &p->pos);
        vec_set_length_us(&mid, &p->dir, -(D_L05_001DDA80_00361680 * 0.0166666675f));
        vec_add_ab(&mid, &mid, &p->pos);
        moby_list_coll_on();
        collided = coll_line_us(&start, &p->pos, 0, m, &hit);
        if (collided && coll_hit_moby_daxx_us[0] && coll_hit_moby_daxx_us[0]->oclass == 0x186d && ((u8 *)coll_hit_moby_daxx_us[0])[0x20] != 2 && ((u8 *)coll_hit_moby_daxx_us[0])[0x20] != 5) ((u8 *)coll_hit_moby_daxx_us[0])[0x20] = 4;
        moby_list_coll_off();
        if (collided && (g = coll_result_daxx_us, g->moby != m->parent) && (!g->moby || g->moby->oclass != 0x1625)) goto impact;
    } else if (p->age >= sharpshooter_bolt_extend_frames_us && p->age < sharpshooter_bolt_lifetime_frames_us) {
        if (vec_distance_xy_us(&p->origin, &p->pos) > D_L05_001DDA80_00361680 * 0.0166666675f) {
            p->distance += D_L05_001DDA80_00361680 * 0.0166666675f;
            vec_set_length_us(&p->pos, &p->dir, p->distance);
            vec_set_length_us(&step, &p->dir, 0.0666666701f);
            damage_info_fill(&hit, m, 0x10001, damage, &step);
            hit.kind = m->oclass;
            vec_add_ba(&p->pos, &p->origin, &p->pos);
            /* KEPT: a dead store: the first `point = &retreat` is overwritten at
             * once, but it puts the frame address (fp + 96) into cse's table in this extended block, so
             * `dst = &retreat` gets a REG_EQUAL note and local-alloc folds it back into the call's
             * addiu $a0,$sp,0x60 (update_equiv_regs), which gives retail's argument order. No live form
             * exists: retail computes &retreat nowhere else, and without the earlier copy dst is 3 off. */
            point = &retreat;
            point = &p->pos;
            dst = &retreat;
            vec_set_length_us(&mid, &p->dir, -(D_L05_001DDA80_00361680 * 0.0166666675f));
            vec_add_ab(&mid, &mid, point);
            moby_list_coll_on();
            collided = coll_line_us(&start, point, 0, m, &hit);
            if (collided && coll_hit_moby_daxx_us[0] && coll_hit_moby_daxx_us[0]->oclass == 0x186d && ((u8 *)coll_hit_moby_daxx_us[0])[0x20] != 2 && ((u8 *)coll_hit_moby_daxx_us[0])[0x20] != 5) ((u8 *)coll_hit_moby_daxx_us[0])[0x20] = 4;
            moby_list_coll_off();
            if (collided && (g = coll_result_daxx_us, g->moby != m->parent) && (!g->moby || g->moby->oclass != 0x1625)) {
impact:
                point = &g->pos;
                p->pos = *point;
                if (!moby_is_triggered(m)) {
                    func_L05_00361FF8_00361680(point, 20);
                    moby_set_triggered(m, 1);
                }
                moby_remove_us(m);
                return;
            }
            vec_set_length_us(dst, &p->dir, D_L05_001DDA84_00361680 * 0.0166666675f);
            vec_add_ab(&p->origin, &p->origin, &retreat);
        } else return;
    } else {
        goto expired;
    }
    if (!fe_func_00382468(sharpshooter_bolt_ripple_chance_us)) {
        float f = rand_range_us(sharpshooter_bolt_ripple_size_min_us, sharpshooter_bolt_ripple_size_max_us);
        particle = particle_spawn_ripple(&p->pos, 0, sharpshooter_bolt_ripple_color_us, f, sharpshooter_bolt_ripple_growth_us * 210000.0f);
        if (particle) particle->shape = 0;
    }
    draw_callback_add(sharpshooter_bolt_draw, m);
    return;
expired:
    func_L05_00361FF8_00361680(&p->pos, 20);
    moby_remove_us(m);
}
/* localdecomp:end func_L05_00361680 */
