#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/variants/levels/shared/weapons/fire_burst_spark_spawn.h"

/* localdecomp:start func_L01_003D8DA0 */
#include "vu0.h"

extern void rand_direction(void *, f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_ash_flake(void *, void *, s32);
extern s32 D_L01_001DF4D0_003D8DA0;
__asm__(".extern D_L01_001DF4D0_003D8DA0, 4");
extern s32 D_L01_001DF4D4_003D8DA0;
__asm__(".extern D_L01_001DF4D4_003D8DA0, 4");
extern f32 D_L01_001DF4D8_003D8DA0;
__asm__(".extern D_L01_001DF4D8_003D8DA0, 4");

/* Spawns one particle (through `particle_spawn_ash_flake`) near a point, moving outward with an extra
   vertical kick and a random life. */
void fire_burst_spark_spawn(void *origin) {
    vu0_v4 position;
    vu0_v4 velocity;
    rand_direction(&position, 0.25f, 0.75f);
    vec_add_ab(&position, &position, origin);
    vec_sub_ba(&velocity, &position, origin);
    vec_scale(&velocity, &velocity, rand_range(2.0f, 3.0f) * 0.020000001f);
    velocity.z += D_L01_001DF4D8_003D8DA0;
    particle_spawn_ash_flake(&position, &velocity, rand_int(D_L01_001DF4D4_003D8DA0, D_L01_001DF4D0_003D8DA0));
}
/* localdecomp:end func_L01_003D8DA0 */

/* localdecomp:start func_L01_003D8E60 */
#include "vu0.h"

extern f32 D_L01_001DF4E0_003D8E60;
__asm__(".extern D_L01_001DF4E0_003D8E60, 4");
extern f32 D_L01_001DF4E4_003D8E60;
__asm__(".extern D_L01_001DF4E4_003D8E60, 4");
extern u8 D_L01_001DF4EC_003D8E60;
__asm__(".extern D_L01_001DF4EC_003D8E60, 1");
extern s32 D_L01_001DF4F0_003D8E60;
__asm__(".extern D_L01_001DF4F0_003D8E60, 4");
extern u8 *particle_type_textures[];
extern s32 sphere_in_view(void *, s32, f32);
extern void rand_direction(void *, f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void fire_burst_spark_spawn_003D8E60(void *);
extern void fire_smoke_puff_spawn(void *);

/* When in view, spawns `count` flames around a point (now and then a spinning sprite instead),
   then, if high enough above the floor, may add a spark and a fire puff at random. */
void fire_burst_spawn(void *centre, void *velocity, s32 life, s32 spark_odds, s32 puff_odds, s32 count, s32 size, s32 sprite_odds, f32 floor_z, f32 radius, f32 spin) {
    vu0_v4 sphere;
    vu0_v4 position;
    vu0_v4 particle_velocity;
    u8 *particle;
    vu0_q qv;
    s32 tag;
    s32 i;
    f32 s;

    *(vu0_q *)&sphere = *(vu0_q *)centre;
    sphere.w = radius + radius;
    s = 128.0f;
    if (size > 0x40) {
        s = size;
    }
    if (sphere_in_view(&sphere, 0, s) < 0) {
        return;
    }
    if (count > 0) {
        tag = (size >> 5) * 16 + 2;
        for (i = count; i != 0; i--) {
            vu0_q qa;

            rand_direction(&position, radius * 0.15f, radius * 0.4f);
            vec_add_ab(&position, &position, centre);
            __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(*(vu0_v4 *)velocity));
            qzero(&particle_velocity);
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(particle_velocity));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qv));
            __asm__("sqc2 %1, %0" : "=m"(particle_velocity) : "j"(qa));
            if (sprite_odds == 0 || rand_below(sprite_odds)) {
                particle = particle_spawn_flame(&position, &particle_velocity, (life * 5 + 2) / 6, 0x808080, rand_int(-5, 5), D_L01_001DF4EC_003D8E60, 0, 0,
                                      D_L01_001DF4E0_003D8E60 * radius * 210000.0f, D_L01_001DF4E4_003D8E60 * radius * 210000.0f,
                                      rand_range(spin * 0.00040000002f, -0.00080000004f));
                if (particle != 0) {
                    particle[9] = tag;
                    if (sprite_odds == 0 && rand_below(D_L01_001DF4F0_003D8E60)) {
                        particle[2] = particle_type_textures[91][0];
                        particle[3] = 0x48;
                    } else {
                        particle[2] = particle_type_textures[91][4];
                        particle[3] = rand_below(4) ? 0x44 : 0x48;
                    }
                }
            } else {
                u8 *e2;

                radius *= 0.8f;
                e2 = particle_spawn_spinning_sprite(&position, &particle_velocity, (life * 5 + 2) / 6, rand_int(-1, 2), 0x7F407FFF, 0x407FFF,
                                      D_L01_001DF4E4_003D8E60 * radius * 210000.0f, D_L01_001DF4E4_003D8E60 * radius * 210000.0f,
                                      rand_range(spin * 1.5f, spin), 0);
                if (e2 != 0) {
                    e2[9] = tag;
                    e2[2] = particle_type_textures[97][3];
                }
            }
        }
    }
    if (floor_z == -100000.0f || floor_z + 2.0f < ((f32 *)centre)[2]) {
        /* The chance is 1 in (10 - spark_odds); the puff's is 1 in (20 - puff_odds). */
        if (spark_odds != 0 && !rand_below(10 - spark_odds)) {
            fire_burst_spark_spawn_003D8E60(centre);
        }
        if (puff_odds != 0 && !rand_below(20 - puff_odds)) {
            fire_smoke_puff_spawn(centre);
        }
    }
}
/* localdecomp:end func_L01_003D8E60 */

/* localdecomp:start func_L01_003D9240 */
typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 flags;
    u8 pad36[0x68 - 0x36];
    void *pvars;
} BurnControllerMoby;

typedef struct {
    BurnControllerMoby *mobys[15];
    s16 count;
    s16 timer;
    f32 radius;
    f32 floor_z;
    u8 pad48[2];
    u8 b4A;
    u8 b4B;
} BurnControllerVars;

extern u16 burn_controller_duration;
__asm__(".extern D_L01_001DF4F4, 2");
extern u8 zero_vector;
extern void moby_set_state(void *, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void moby_pvar_point_position(void *, void *);
extern void fire_burst_spawn(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 timer_tick_short(s16 *);
extern void moby_remove(void *);

/* Updates the burning controller: emits a fire burst on each listed moby that still exists, and
   removes itself when they are all gone or the timer runs out, unless +0x4A asks it to wait for
   +0x4B. */
void burning_mobys_update(BurnControllerMoby *moby) {
    BurnControllerVars *vars = moby->pvars;
    BurnControllerMoby *target;
    s32 i;
    s32 gone;
    u8 point[0x10];

    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        vars->timer = burn_controller_duration;
        if (vars->floor_z == -100000.0f) {
            vars->floor_z = raycast_down_height_front((u8 *)moby + 0x10, 0, 0, 0.5f) + 0.1f;
        }
        break;
    case 1:
        gone = 0;

        for (i = 0; vars != 0 && i < vars->count; i++) {
            target = vars->mobys[i];
            if (target == 0 || target->state == 0xFE || target->state == 0xFD || (target->flags & 2) || target->pvars == 0) {
                gone++;
            } else {
                moby_pvar_point_position(target, point);
                fire_burst_spawn(point, &zero_vector, 30, 7, 6, 2, 0x40, 2, vars->floor_z, vars->radius, -11.0f);
            }
        }
        if ((!vars->b4A && (gone == vars->count || timer_tick_short(&vars->timer))) || (vars->b4A && vars->b4B)) {
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L01_003D9240 */
