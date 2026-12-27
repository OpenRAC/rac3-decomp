#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/effects_types.h"

/* declared by functions of L40_003DA2D0.c, which this file was cut from */
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);

/* localdecomp:start func_L40_003DA6A8 */
#include "vu0.h"

extern void vec_scale(void *, void *, f32);
extern void offset_down_gravity(void *, void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern s32 rand_int_mp(s32, s32);


/*
 * Starts a trail orb on a target player: stores the target, sets state 3 and a 250 frame timer,
 * and gives each of the four particles a curve end point on a circle around the line to the target
 * and a random life of 20 to 80 ticks (scaled by 5/6). moby_addr is the orb moby passed as an
 * integer; target has its position and its up vector.
 */
void orb_trail_init(s32 moby_addr, u8 *target) {
    struct Moby *moby = (struct Moby *)moby_addr;
    vu0_v4 side;
    vu0_v4 off;
    vu0_v4 dir;
    vu0_v4 aim_point;
    vu0_v4 normal;
    vu0_v4 half;
    vu0_v4 pos;
    struct OrbTrailVars *pvars;
    u8 **particle_slot;
    u8 *particle;
    OrbTrailParticleLife *life;
    Vec3f *particle_pos;
    Vec3f *curve_end;
    Vec3f *curve_start;
    s32 i;
    s32 ticks;

    pvars = moby->pvar;
    pvars->target = target;
    moby->state = 3;
    pvars->timer = 250;
    vec_scale(&aim_point, target + 0x250, -0.75f);
    vec_add_ba(&aim_point, target + 0xA0, &aim_point);
    vec_scale(&side, target + 0x250, -5.0f);
    vec_sub_ab(&dir, &aim_point, &moby->position);
    offset_down_gravity(&moby->position, &dir, &dir, 0.5f);
    vec3_cross(&normal, &dir, &side);
    vec3_cross(&side, &normal, &dir);
    vec_rotate_axis(&side, &side, &dir, -1.5707964f);
    vec_set_length(&side, &side, 5.0f);
    vec_scale(&half, &dir, 0.5f);
    moby->update_dist = 0xFF;
    particle_slot = (u8 **)pvars->slot;
    for (i = 0; i < 4; i++, particle_slot++) {
        particle = *particle_slot;
        if (particle != 0) {
            life = (OrbTrailParticleLife *)(particle + 0x20);
            vec_rotate_axis(&off, &side, &dir, i * 0.44854963f);
            vec_add_ab(&pos, &half, &off);
            curve_end = (Vec3f *)(particle + 0x24);
            curve_end->x = pos.x;
            curve_end->y = pos.y;
            curve_end->z = pos.z;
            curve_start = (Vec3f *)(particle + 0x30);
            particle_pos = (Vec3f *)(*particle_slot + 0x10);
            curve_start->x = particle_pos->x;
            curve_start->y = particle_pos->y;
            curve_start->z = particle_pos->z;
            ticks = (rand_int_mp(20, 80) * 5 + 2) / 6;
            life->ticks = ticks;
            life->ticks2 = ticks;
        }
    }
}
/* localdecomp:end func_L40_003DA6A8 */
