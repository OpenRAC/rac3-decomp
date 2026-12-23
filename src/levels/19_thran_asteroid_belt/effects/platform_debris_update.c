#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L19_003D6240 */
typedef struct { u8 pad[0x28]; f32 x28; } PlatformDebrisCollHit;
extern PlatformDebrisCollHit coll_hit_result;
extern f32 D_L19_001DF250;
extern void moby_pvar_point_position(u8 *self, void *out);
extern void debris_ball_fly_step(u8 *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 coll_sphere_push(void *, s32, f32, void *);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern u8 *particle_spawn_fading_puff(void *, void *, f32);
extern s32 timer_tick_short(void *);
extern s32 rand_below(s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove(void *);

/* Update of a piece broken off the platform. It runs the shared debris flight, splashes where it
   touches the surface, and after a delay (or at random late on) fades out and is removed. */
void platform_debris_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 scratch;
    vu0_v4 points[2];
    vu0_v4 velocity[2];
    f32 angle;
    f32 speed;
    u8 *particle;
    s32 i;
    u8 *parent;
    u32 alpha;

    moby_pvar_point_position(moby, &scratch);
    debris_ball_fly_step(moby);
    vec_rotate_by_matrix(&points[0], pvars + 0x20, moby + 0xC0);
    vec_add_ab(&points[0], &points[0], moby + 0x10);
    if (coll_sphere_push(&points[0], 2, *(f32 *)(pvars + 0x2C), *(void **)(pvars + 0x54)) != 0) {
        for (i = 0; i < 2; i++) {
            angle = rand_angle();
            points[1].x = fast_cos(angle) * (*(f32 *)(pvars + 0x2C) * 0.5f);
            points[1].y = fast_sin(angle) * (*(f32 *)(pvars + 0x2C) * 0.5f);
            points[1].z = 0.0f;
            vec_add_ab(&points[1], &points[1], moby + 0x10);
            points[1].z = coll_hit_result.x28;
            angle = angle + rand_range(-0.17453292f, 0.17453292f);
            speed = -*(f32 *)(pvars + 8) * rand_range(0.1f, 0.25f);
            velocity[0].x = fast_cos(angle) * speed;
            velocity[0].y = fast_sin(angle) * speed;
            velocity[0].z = 0.0f;
            velocity[0].z = -*(f32 *)(pvars + 8) * rand_range(0.150000006f, 0.300000012f);
            vec_scale(&velocity[0], &velocity[0], 0.5f);
            velocity[0].w = 0.5f;
            vec_scale(&velocity[1], &velocity[0], 0.5f);
            velocity[1].z = 0.0f;
            velocity[1].w = 0.25f;
            particle = particle_spawn_fading_puff(points, velocity, 0.25f);
            if (particle != 0)
                *(s32 *)(particle + 4) = 0x50908080;
        }
    }
    switch (moby[0x20]) {
    case 0:
        parent = *(u8 **)(moby + 0xB8);
        if (parent != 0)
            moby[0x23] = parent[0x23];
        if (timer_tick_short(pvars + 0x34) != 0
            || (0.95f < D_L19_001DF250 && rand_below(10) == 0)) {
            moby_set_state(moby, 1, -1);
            *(u16 *)(moby + 0x34) |= 0x2800;
        }
        break;
    case 1:
        alpha = moby[0x23];
        if (alpha < 2)
            moby_remove(moby);
        else
            moby[0x23] = alpha - 2;
        break;
    }
}
/* localdecomp:end func_L19_003D6240 */
