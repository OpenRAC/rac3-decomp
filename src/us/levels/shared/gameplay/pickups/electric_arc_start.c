#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/enemy.h"

/*
 * NTSC-U version of `electric_arc_start` in
 * src/levels/shared/gameplay/pickups/bolt_coin_spin_init.c: timer 15 frames at 60 Hz, not 12.
 */
/* localdecomp:start func_L01_002FD258 */
extern Effect D_L01_0026EB30_002FD258[];
extern vu0_q D_L01_001E1740_002FD258[1] __attribute__((section(".sdata")));
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern struct DamageRecord *moby_damage_record_us(u8 *);
extern void moby_gravity_up(u8 *, f32 *, s32);
extern void vec_scale_us(f32 *, f32 *, f32);

/* Starts an electric arc from source to target lasting duration frames, in the first free of
   three slots, with random wobble for its two control points. Does nothing if all are busy. */
void electric_arc_start_us(s32 kind, struct Moby *owner, s32 duration) {
    f32 offset[4] __attribute__((aligned(16)));
    Effect *base = D_L01_0026EB30_002FD258;
    s32 i = 0;
    vu0_q *origin = D_L01_001E1740_002FD258;
    Effect *p;
    struct DamageRecord *attachment;
    for (; i < 3; i++) {
        p = &base[i];
        if (p->kind != 0) continue;
        p->kind = kind;
        *(vu0_q *)p->origin = *origin;
        p->angle[0] = rand_range_us(-3.1415927f, 3.1415927f);
        p->angle[1] = rand_range_us(-3.1415927f, 3.1415927f);
        p->angle[2] = rand_range_us(-3.1415927f, 3.1415927f);
        p->angle2[0] = rand_range_us(-3.1415927f, 3.1415927f);
        p->angle2[1] = rand_range_us(-3.1415927f, 3.1415927f);
        p->angle2[2] = rand_range_us(-3.1415927f, 3.1415927f);
        p->velocity[0] = rand_range_signed_us(0.001f, 0.005f);
        p->velocity[1] = rand_range_signed_us(0.001f, 0.005f);
        p->velocity[2] = rand_range_signed_us(0.001f, 0.005f);
        p->velocity2[0] = rand_range_signed_us(0.001f, 0.005f);
        p->velocity2[1] = rand_range_signed_us(0.001f, 0.005f);
        p->velocity2[2] = rand_range_signed_us(0.001f, 0.005f);
        p->scale[0] = rand_range_us(3.25f, 4.75f) * 0.5f;
        p->scale[1] = rand_range_us(3.25f, 4.75f) * 0.5f;
        p->scale[2] = rand_range_us(3.25f, 4.75f) * 0.5f;
        p->scale2[0] = rand_range_us(3.25f, 4.75f) * 0.5f;
        p->scale2[1] = rand_range_us(3.25f, 4.75f) * 0.5f;
        p->scale2[2] = rand_range_us(3.25f, 4.75f) * 0.5f;
        qzero(p->pos);
        qzero(p->second);
        p->remaining = duration;
        p->duration = duration;
        p->timer = 15;
        p->owner = owner;
        p->finished = 0;
        attachment = moby_damage_record_us(owner);
        if (attachment != 0) {
            moby_gravity_up(owner, offset, 1);
            vec_scale_us(offset, offset, attachment->aim_height);
            vec_add_ba(p->attached, offset, &owner->position);
        } else {
            *(vu0_q *)p->attached = *(vu0_q *)&owner->position;
        }
        break;
    }
}
/* localdecomp:end func_L01_002FD258 */
