#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/effects_types.h"
#include "structs/particle.h"


/* localdecomp:start func_L01_0039BE00 */
extern u8 *D_L01_00221174_0039BE00[], *particle_glob_textures_us[], *D_L01_002211A0_0039BE00[];
/*
 * Spawns the particles a flying Infecto blob sheds: three kinds of sprite and a spark, each with a
 * one in three chance per frame. NTSC-U particle lifetimes are passed through in 60 Hz frames.
 */
void infecto_small_blob_trail_us(u8 *self)
{
    extern s32 rand_below_us(s32);
    extern s32 rand_int_us(s32, s32);
    extern void rand_direction_us(void *, f32, f32);
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern void gravity_up(void *, void *);
    extern f32 rand_range_us(f32, f32);
    extern void vec_set_length_us(Vec4 *, Vec4 *, f32);
    extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
    vu0_v4 position;
    vu0_v4 velocity;
    vu0_v4 offset;
    s32 spin;
    struct Particle *p;
    vu0_v4 direction;
    if (rand_below_us(3) == 0) {
        s32 life;
        rand_direction_us(&velocity, 0.035f, 0.05f);
        vec_scale_us((f32 *)&offset, (f32 *)&velocity, 10.0f);
        vec_add_ab(&position, &offset, self + 0x10);
        life = rand_int_us(10, 30);
        /* BUG: the limits are the wrong way round, so this is always -1; 3 times in this
           function. */
        spin = rand_int_us(-1, -3);
        p = particle_spawn_sprite_us(&position, &velocity, life, 0x5A182, spin, 64, 0, 84000.0f, 189000.0f, 0.006666666828f, 0);
        if (p) {
            p->blend = rand_below_us(2) ? 0x48 : 0x44;
            p->texture = *D_L01_00221174_0039BE00[0];
        }
    }
    if (rand_below_us(3) == 0) {
        s32 life;
        rand_direction_us(&velocity, 0.01f, 0.04f);
        vec_scale_us((f32 *)&offset, (f32 *)&velocity, 10.0f);
        vec_add_ab(&position, &offset, self + 0x10);
        life = rand_int_us(10, 30);
        spin = rand_int_us(-1, -3);
        p = particle_spawn_sprite_us(&position, &velocity, life, 0x5A182, spin, 64, 0, 63000.00390625f, 42000.0f, 0.006666666828f, 0);
        if (p) {
            p->blend = rand_below_us(2) ? 0x48 : 0x44;
            p->texture = *particle_glob_textures_us[0];
        }
    }
    if (rand_below_us(3) == 0) {
        s32 life;
        rand_direction_us(&velocity, 0.01f, 0.03f);
        vec_scale_us((f32 *)&offset, (f32 *)&velocity, 10.0f);
        vec_add_ab(&position, &offset, self + 0x10);
        life = rand_int_us(10, 30);
        spin = rand_int_us(-1, -3);
        p = particle_spawn_sprite_us(&position, &velocity, life, 0x5A182, spin, 64, 0, 63000.00390625f, 21000.0f, 0.006666666828f, 0);
        if (p) {
            p->blend = rand_below_us(2) ? 0x48 : 0x44;
            p->texture = *D_L01_002211A0_0039BE00[0];
        }
    }
    if (rand_below_us(3) == 0) {
        s32 life;
        rand_direction_us(&velocity, 0.01f, 0.03f);
        vec_scale_us((f32 *)&offset, (f32 *)&velocity, 20.0f);
        vec_add_ab(&position, &offset, self + 0x10);
        gravity_up(self + 0x10, &direction);
        vec_set_length_us((Vec4 *)&direction, (Vec4 *)&direction, -rand_range_us(0.01f, 0.05f));
        particle_spawn_spark_us(&position, &direction, 0x4005A182, -1.0f, -0.004166666884f);
    }
}
/* localdecomp:end func_L01_0039BE00 */
