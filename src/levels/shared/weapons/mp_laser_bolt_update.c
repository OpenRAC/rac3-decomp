#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00561FF8 */
#include "vu0.h"

typedef struct { u8 *g; s32 pad; f32 v[4]; } MpLaserBoltHit;

extern u8 *mp_player_objects[] __attribute__((section(".sdata")));
extern MpLaserBoltHit coll_hit_moby;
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
static __inline__ void step_00561FF8(vu0_v4 *out, u8 *pos, u8 *velocity) {
    if (*(f32 *)(velocity + 0x20) < vec_length(velocity)) {
        vec_add_ab(out, pos, velocity);
    } else {
        vec_set_length(out, velocity, *(f32 *)(velocity + 0x20));
        vec_add_ab(out, out, pos);
    }
}

/* Casts a collision line with the player's team moby lists switched on, and returns the result
   of coll_line. */
static __inline__ s32 coll_00561FF8(void *from, void *to, s32 flags, void *ign, void *info, s32 player) {
    u8 *p = mp_player_objects[player];
    s32 hit;

    player = -1;
    if (p != 0) {
        player = *(s32 *)(p + 0x2548);
    }
    player_moby_lists_coll_on(player);
    hit = coll_line(from, to, flags, ign, info);
    player_moby_lists_coll_off();
    return hit;
}

/* Update function of a launched object: moves it by its velocity and, on the first collision,
   marks it as hit, sets a countdown from the distance left and spawns an impact effect. It is
   removed when the countdown ends or it leaves the level bounds. */
void mp_laser_bolt_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 old;
    vu0_v4 v;
    u8 b[0x30] __attribute__((aligned(16)));
    s32 hit;
    s32 n;
    f32 f;

    old = *(vu0_v4 *)(moby + 0x10);
    if (moby[0x20] == 0) {
        if (moby_state_entered(moby) == 0) {
            vec_add_ab(moby + 0x10, moby + 0x10, pvars);
        }
        if (timer_tick(pvars + 0x24) != 0) {
            moby_remove(moby);
            return;
        }
        if (*(s32 *)(pvars + 0x30) == 0) {
            step_00561FF8(&v, moby + 0x10, pvars);
            damage_info_fill(b, moby, 0x10001, *(f32 *)(pvars + 0x34), zero_vector);
            *(s32 *)(b + 0x28) = *(s32 *)(pvars + 0x44);
            hit = coll_00561FF8(moby + 0x10, &v, 0x10, *(void **)(moby + 0xB8), b, *(s32 *)(pvars + 0x40));
            if (hit != 0) {
                *(s32 *)(pvars + 0x30) = 1;
                *(vu0_v4 *)(pvars + 0x10) = *(vu0_v4 *)coll_hit_moby.v;
                f = vec_distance(moby + 0x10, pvars + 0x10) / vec_length(pvars);
                n = ((s32)f * 5 + 2) / 6;
                *(s32 *)(pvars + 0x24) = n;
                *(f32 *)(pvars + 0x28) = 1.0f / n;
                if (coll_hit_moby.g == 0) {
                    laser_bolt_impact_fx(moby);
                } else {
                    mp_laser_bolt_impact_embers(pvars + 0x10, mp_local_heroes);
                }
            }
        }
        draw_callback_add(laser_bolt_draw, moby);
    }
    if (*(f32 *)(moby + 0x10) < 2.0f || 1021.0f < *(f32 *)(moby + 0x10) ||
        *(f32 *)(moby + 0x14) < 2.0f || 1021.0f < *(f32 *)(moby + 0x14) ||
        *(f32 *)(moby + 0x18) < 2.0f || 1021.0f < *(f32 *)(moby + 0x18)) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L39_00561FF8 */
