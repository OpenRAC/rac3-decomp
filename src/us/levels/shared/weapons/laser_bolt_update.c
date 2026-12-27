#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/collision_types.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "pvars/shared_gameplay.h"
#include "structs/aquatos_records.h"
#include "structs/hero.h"

/* localdecomp:start func_L07_003C9548 */
#include "vu0.h"
extern s32 moby_state_entered(void *);
extern s32 timer_tick_us(void *);
extern void moby_remove_us(void *);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern f32 vec_distance_us(void *, void *);
extern void laser_bolt_impact_fx(void *);
extern void tracer_impact_embers_us(void *);
extern void draw_callback_add(void *, void *);
extern void laser_bolt_draw(void *);
extern u8 D_L07_001D66B0_003C9548[8];
extern LineHit D_L07_001E8C18_003C9548;

static __inline__ void step_003CAF20(vu0_v4 *out, u8 *pos, struct FluxScopeBeamVars *vel) {
    if (vel->unk_20.x < vec_length_us(vel)) {
        vec_add_ab(out, pos, vel);
    } else {
        vec_set_length_us(out, vel, vel->unk_20.x);
        vec_add_ab(out, out, pos);
    }
}

/* Update of the bolt: moves it, tests the path ahead for a hit (with damage and impact effects,
   timing its remaining life to the hit point), queues its ribbon draw and removes it when its
   time is up or it leaves the world. */
void laser_bolt_update_us(struct Moby *o) {
    struct LaserBoltVars *st = o->pvar;
    vu0_v4 old;
    vu0_v4 v;
    u8 b[0x30] __attribute__((aligned(16)));
    struct LaserRecord *col;
    struct Moby *g;
    s32 hit;
    s32 n;
    f32 f;

    old = o->position;
    if (o->state == 0) {
        if (moby_state_entered(o) == 0) {
            vec_add_ab(&o->position, &o->position, st);
        }
        if (timer_tick_us(&st->frames_left) != 0) {
            moby_remove_us(o);
            return;
        }
        if (st->has_hit == 0) {
            step_003CAF20(&v, &o->position, st);
            damage_info_fill(b, o, 0x10001, st->damage, D_L07_001D66B0_003C9548);
            ((struct FireballDamage *)b)->skip_source = st->damage_flags;
            col = (struct LaserRecord *)o->parent;
            moby_list_coll_on();
            hit = coll_line_us(&o->position, &v, 0x10, col, b);
            if (hit != 0) {
                g = D_L07_001E8C18_003C9548.moby;
                if (g != 0 && g->oclass == 0x186D && g->state != 2 && g->state != 5) {
                    g->state = 4;
                }
            }
            moby_list_coll_off();
            if (hit != 0) {
                st->has_hit = 1;
                st->hit_point = *(vu0_v4 *)&D_L07_001E8C18_003C9548.point;
                f = vec_distance_us(&o->position, &st->hit_point) / vec_length_us(st);
                n = (s32)f;
                st->frames_left = n;
                st->alpha_per_frame = 1.0f / n;
                if (D_L07_001E8C18_003C9548.moby == 0) {
                    laser_bolt_impact_fx(o);
                } else {
                    tracer_impact_embers_us(&st->hit_point);
                }
            }
        }
        draw_callback_add(laser_bolt_draw, o);
    }
    if (o->position.x < 2.0f || 1021.0f < o->position.x ||
        o->position.y < 2.0f || 1021.0f < o->position.y ||
        o->position.z < 2.0f || 1021.0f < o->position.z) {
        moby_remove_us(o);
    }
}
/* localdecomp:end func_L07_003C9548 */
