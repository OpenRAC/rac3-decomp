#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/collision_types.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "pvars/shared_gameplay.h"
#include "structs/aquatos_records.h"

/* localdecomp:start func_L39_00561500 */
#include "vu0.h"


extern u8 *mp_player_objects_us[] __attribute__((section(".sdata")));
extern LineHit coll_hit_moby_mp_us;
extern u8 zero_vector_mp_us[] __attribute__((section(".sdata")));
extern u8 mp_local_heroes_us[];
extern s32 moby_state_entered(void *);
extern s32 timer_tick_us(void *);
extern void moby_remove_us(void *);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void player_moby_lists_coll_on(s32);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern void player_moby_lists_coll_off(void);
extern f32 vec_distance_us(void *, void *);
extern void laser_bolt_impact_fx(void *);
extern void mp_laser_bolt_impact_embers_us(void *, void *);
extern void draw_callback_add(void *, void *);
extern void laser_bolt_draw(void *);

/* Writes pos advanced by vel to out, with the step length capped at the speed limit stored at vel
   + 0x20. */
static __inline__ void step_00561FF8(vu0_v4 *out, u8 *pos, struct FluxScopeBeamVars *vel) {
    if (vel->unk_20.x < vec_length_us(vel)) {
        vec_add_ab(out, pos, vel);
    } else {
        vec_set_length_us(out, vel, vel->unk_20.x);
        vec_add_ab(out, out, pos);
    }
}

/* Casts a collision line with the player's team moby lists switched on, and returns the result of
   coll_line. */
static __inline__ s32 coll_00561FF8(void *from, void *to, s32 flags, void *ign, void *info, s32 player) {
    struct MpHero *p = mp_player_objects_us[player];
    s32 hit;

    player = -1;
    if (p != 0) {
        player = p->team;
    }
    player_moby_lists_coll_on(player);
    hit = coll_line_us(from, to, flags, ign, info);
    player_moby_lists_coll_off();
    return hit;
}

/* Update function of a launched object: moves it by its velocity and, on the first collision,
   marks it as hit, sets a countdown from the distance left and spawns an impact effect. It is
   removed when the countdown ends or it leaves the level bounds. */
void mp_laser_bolt_update_us(struct Moby *o) {
    struct MpLaserBoltVars *st = o->pvar;
    vu0_v4 old;
    vu0_v4 v;
    u8 b[0x30] __attribute__((aligned(16)));
    s32 hit;
    s32 n;
    f32 f;

    old = o->position;
    if (o->state == 0) {
        if (moby_state_entered(o) == 0) {
            vec_add_ab(&o->position, &o->position, st);
        }
        if (timer_tick_us(&st->timer) != 0) {
            moby_remove_us(o);
            return;
        }
        if (st->unk_30 == 0) {
            step_00561FF8(&v, &o->position, st);
            damage_info_fill(b, o, 0x10001, st->damage, zero_vector_mp_us);
            ((struct FireballDamage *)b)->skip_source = st->skip_source;
            hit = coll_00561FF8(&o->position, &v, 0x10, o->parent, b, st->player);
            if (hit != 0) {
                st->unk_30 = 1;
                st->origin = *(vu0_v4 *)&coll_hit_moby_mp_us.point;
                f = vec_distance_us(&o->position, &st->origin) / vec_length_us(st);
                n = (s32)f;
                st->timer = n;
                st->unk_28 = 1.0f / n;
                if (coll_hit_moby_mp_us.moby == 0) {
                    laser_bolt_impact_fx(o);
                } else {
                    mp_laser_bolt_impact_embers_us(&st->origin, mp_local_heroes_us);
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
/* localdecomp:end func_L39_00561500 */
