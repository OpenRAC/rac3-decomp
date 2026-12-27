#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

extern struct Hero hero_us;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero_types.h"
extern f32 rand_range_us(f32, f32);

/* localdecomp:start func_L01_004E1E40 */
/* Spawns count particles at the hero with a share of his velocity plus jitter: around his
   position (source 0), or alternately at two points of his moby (source 1 or 2). use_sparks picks
   a warm-tinted spark instead of a bubble. */
void hero_spawn_motion_particles_us(s32 count, s32 kind, s32 special)
{
    extern f32 rand_range_us(f32, f32);
    extern void moby_point_position_us(u8 *, s32, vu0_q *);
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern void particle_spawn_warm_spark_us(f32 *, void *, f32);
    extern void particle_spawn_bubble_us(f32 *, f32 *, f32, f32, s32);
    f32 pos[4];
    f32 vel[4];
    s32 i = 0;
    HeroMotionParticles *hero;
    f32 *v;
    for (; i < count; i++) {
        hero = (HeroMotionParticles *)&hero_us;
        if (kind == 0) {
            pos[0] = hero->pos[0] + rand_range_us(-0.1f, 0.1f);
            pos[1] = hero->pos[1] + rand_range_us(-0.1f, 0.1f);
            pos[2] = hero->pos[2] + rand_range_us(-0.5f, 0.1f);
        } else if (kind == 1) {
            if ((i & 1) == 0) moby_point_position_us(hero->moby, 0, (vu0_q *)pos);
            else moby_point_position_us(hero->moby, 14, (vu0_q *)pos);
        } else if (kind == 2) {
            if ((i & 1) == 0) moby_point_position_us(hero->moby, 23, (vu0_q *)pos);
            else moby_point_position_us(hero->moby, 22, (vu0_q *)pos);
        }
        *(vu0_q *)vel = *(vu0_q *)&hero_us.vel;
        if (hero->state == 51) vec_scale_us(vel, vel, 1.15f);
        else vec_scale_us(vel, vel, 0.7f);
        v = vel;
        vel[0] += rand_range_us(-0.0066666673f, 0.0066666673f);
        vel[1] += rand_range_us(-0.0066666673f, 0.0066666673f);
        vel[2] += rand_range_us(-0.016666668f, 0.0f);
        if (special) {
            void *matrix = hero->moby + 0xC0;
            f32 r = rand_range_us(0.7f, 1.1f);
            particle_spawn_warm_spark_us(pos, matrix, hero->speed * r);
        } else {
            f32 r = rand_range_us(4200.0f, 7350.0f);
            particle_spawn_bubble_us(pos, v, r, -1.0f, 0x88A0A0A0);
        }
    }
}
/* localdecomp:end func_L01_004E1E40 */
