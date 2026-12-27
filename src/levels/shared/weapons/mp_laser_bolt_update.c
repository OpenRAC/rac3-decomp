#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/collision_types.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "pvars/shared_gameplay.h"
#include "structs/aquatos_records.h"

/* localdecomp:start func_L39_00561FF8 */
#include "vu0.h"


extern u8 *mp_player_objects[] __attribute__((section(".sdata")));
extern LineHit coll_hit_moby;
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 mp_local_heroes[];
extern s32 moby_state_entered(void *);
extern s32 timer_tick(void *);
extern void moby_remove(void *);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void player_moby_lists_coll_on(s32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void player_moby_lists_coll_off(void);
extern f32 vec_distance(void *, void *);
extern void laser_bolt_impact_fx(void *);
extern void mp_laser_bolt_impact_embers(void *, void *);
extern void draw_callback_add(void *, void *);
extern void laser_bolt_draw(void *);

/* Writes pos advanced by vel to out, with the step length capped at the speed limit stored at
   vel + 0x20. */
static __inline__ void step_00561FF8(vu0_v4 *out, u8 *pos, struct FluxScopeBeamVars *velocity) {
    if (velocity->unk_20.x < vec_length(velocity)) {
        vec_add_ab(out, pos, velocity);
    } else {
        vec_set_length(out, velocity, velocity->unk_20.x);
        vec_add_ab(out, out, pos);
    }
}

/* Casts a collision line with the player's team moby lists switched on, and returns the result
   of coll_line. */
static __inline__ s32 coll_00561FF8(void *from, void *to, s32 flags, void *ign, void *info, s32 player) {
    struct MpHero *p = mp_player_objects[player];
    s32 hit;

    player = -1;
    if (p != 0) {
        player = p->team;
    }
    player_moby_lists_coll_on(player);
    hit = coll_line(from, to, flags, ign, info);
    player_moby_lists_coll_off();
    return hit;
}

/* Update function of a launched object: moves it by its velocity and, on the first collision,
   marks it as hit, sets a countdown from the distance left and spawns an impact effect. It is
   removed when the countdown ends or it leaves the level bounds. */
void mp_laser_bolt_update(struct Moby *moby) {
    struct MpLaserBoltVars *pvars = moby->pvar;
    vu0_v4 old;
    vu0_v4 v;
    u8 b[0x30] __attribute__((aligned(16)));
    s32 hit;
    s32 n;
    f32 f;

    old = moby->position;
    if (moby->state == 0) {
        if (moby_state_entered(moby) == 0) {
            vec_add_ab(&moby->position, &moby->position, pvars);
        }
        if (timer_tick(&pvars->timer) != 0) {
            moby_remove(moby);
            return;
        }
        if (pvars->unk_30 == 0) {
            step_00561FF8(&v, &moby->position, pvars);
            damage_info_fill(b, moby, 0x10001, pvars->damage, zero_vector);
            ((struct FireballDamage *)b)->skip_source = pvars->skip_source;
            hit = coll_00561FF8(&moby->position, &v, 0x10, moby->parent, b, pvars->player);
            if (hit != 0) {
                pvars->unk_30 = 1;
                pvars->origin = *(vu0_v4 *)&coll_hit_moby.point;
                f = vec_distance(&moby->position, &pvars->origin) / vec_length(pvars);
                n = ((s32)f * 5 + 2) / 6;
                pvars->timer = n;
                pvars->unk_28 = 1.0f / n;
                if (coll_hit_moby.moby == 0) {
                    laser_bolt_impact_fx(moby);
                } else {
                    mp_laser_bolt_impact_embers(&pvars->origin, mp_local_heroes);
                }
            }
        }
        draw_callback_add(laser_bolt_draw, moby);
    }
    if (moby->position.x < 2.0f || 1021.0f < moby->position.x ||
        moby->position.y < 2.0f || 1021.0f < moby->position.y ||
        moby->position.z < 2.0f || 1021.0f < moby->position.z) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L39_00561FF8 */
