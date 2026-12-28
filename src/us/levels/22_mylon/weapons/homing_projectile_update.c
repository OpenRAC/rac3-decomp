#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_22.h"
#include "names/us/levels/shared.h"
#include "pvars/mylon.h"
#include "structs/moby.h"
#include "structs/mylon_records.h"
#include "structs/enemy.h"

#include "vu0.h"
extern u8 D_L22_001D66B0_00343338[8];
extern f32 rand_range_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 rand_below_us(s32);

/* localdecomp:start func_L22_00343338 */

extern u8 *D_L22_001E9858_00343338[];
extern vu0_v4 D_L22_001E9860_00343338[];
extern void projectile_l22_impact_burst_us(vu0_v4 *, s32, s32);
extern struct DamageRecord *moby_damage_record_us(s32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern f32 fast_asin_us(f32);
extern f32 angle_wrap_us(f32);
extern void math_lerp_vec4_us(void *, void *, void *, f32);
extern f32 vec_length_us(void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_short_us(void *);
extern void vec_random_direction_length(void *, f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void moby_remove_us(void *);

/* Steers and moves a homing projectile: in state 0 it turns toward its target (unless dead), sweeps
 * a collision line to the new position with coll_line, and trails flame particles; on a hit or
 * timeout it goes to state 1, which removes it after a countdown. */
void homing_projectile_update_us(struct Moby *p) {
    vu0_v4 np;
    vu0_v4 v10;
    vu0_v4 dir;
    u8 info[0x30];
    vu0_v4 v60;
    struct HomingProjectileVars *st;
    struct Moby *t;
    struct Moby *h;
    void *o;
    struct DamageRecord *r;
    f32 a;
    f32 k;
    f32 sz;
    s32 hit;
    s32 n;
    s32 i;

    st = p->pvar;
    switch (p->state) {
    case 0:
        p->state_time += 1;
        t = st->target;
        if (t != 0) {
            r = moby_damage_record_us((s32)t);
            if (t->state == 0xFE) {
                st->target = 0;
            } else if (t->state == 0xFD) {
                st->target = 0;
            } else if (r != 0 && *(f32 *)r <= 0.0f) {
                st->target = 0;
            } else if (p->state_time >= 6) {
                dir = t->position;
                dir.z += t->bsphere.w * 0.0009765625f;
                vec_sub_ba(&dir, &dir, &p->position);
                vec_set_length_us(&dir, &dir, 1.0f);
                vec_set_length_us(&v10, st, 1.0f);
                a = angle_wrap_us(fast_asin_us(vec3_dot_us(&dir, &v10)) + 1.5707964f);
                k = 1.0f;
                if (st->turn_rate < a) {
                    k = st->turn_rate / a;
                }
                math_lerp_vec4_us(&dir, &v10, &dir, k);
                vec_set_length_us(st, &dir, vec_length_us(st));
            }
        }
        vec_add_ba(&np, &p->position, st);
        if (st->trail_length < 12) {
            st->trail_length++;
        }
        damage_info_fill(info, p, 0x10001, st->damage, D_L22_001D66B0_00343338);
        o = (void *)st->owner;
        moby_list_coll_on();
        hit = coll_line_us(&p->position, &np, 0, o, info);
        if (hit != 0) {
            h = D_L22_001E9858_00343338[0];
            if (h != 0 && h->oclass == 0x186D && h->state != 2 && h->state != 5) {
                h->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit != 0) {
            p->collision = 0;
            p->mode_flags = (p->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(p, 1);
            moby_set_state(p, 1, -1);
            projectile_l22_impact_burst_us(D_L22_001E9860_00343338, 0xA, 1);
        } else if (timer_tick_short_us(&st->timer) != 0) {
            p->collision = 0;
            p->mode_flags = (p->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(p, 1);
            moby_set_state(p, 1, -1);
        } else {
            v10 = p->position;
            vec_scale_us(&dir, st, 0.2f);
            for (i = 0; i < 5; i++) {
                sz = rand_range_us(0.1f, 0.3f) * st->particle_scale;
                n = rand_below_us(0xFF);
                vec_random_direction_length(&v60, 0.0f, 0.1f);
                vec_add_ab(&v60, &v60, &v10);
                particle_spawn_flame(&v60, D_L22_001D66B0_00343338, 0xF, st->color, n, 0x20, 0, sz * 210000.0f, sz * 0.2f * 210000.0f, 0.0f, 0);
                vec_add_ab(&v10, &v10, &dir);
            }
        }
        p->position = np;
        break;
    case 1:
        if (--st->trail_length == -1) {
            moby_remove_us(p);
        }
        break;
    }
}
/* localdecomp:end func_L22_00343338 */
