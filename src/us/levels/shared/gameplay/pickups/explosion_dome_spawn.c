#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_002F95A0 */


extern struct Moby *func_003BCFB0_002F95A0(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern void moby_update_bounds_us(u8 *);

/*
 * Spawns the explosions' dome (class 0x70) at place, at its class's scale times factor, turned at
 * random on all three axes, tinted (r, g, b), for life ticks.
 */
struct Moby *explosion_dome_spawn_us(f32 factor, void *owner, vu0_v4 *place, vu0_v4 *origin,
                                   s32 life, u8 r, u8 g, u8 b, u8 opacity)
{
    struct Moby *moby;
    ExplosionDomeSpawnExplosionDomeVars *vars;
    vu0_v4 rotation;

    moby = func_003BCFB0_002F95A0(0x70, 0x80);
    if (moby != 0) {
        vars = *(ExplosionDomeSpawnExplosionDomeVars **)&moby->pvar;
        {
            vu0_v4 turn = { 0 }; /* -pi to pi on each axis */
            turn.x = rand_range_us(-3.1415927f, 3.1415927f);
            turn.y = rand_range_us(-3.1415927f, 3.1415927f);
            turn.z = rand_range_us(-3.1415927f, 3.1415927f);
            rotation = turn;
        }
        moby->state = 0;
        moby->opacity = opacity;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x1FF;
        moby->in_view = 1;
        moby_set_colour((u8 *)moby, r, g, b);
        vars->scale = moby->scale * factor;
        moby->scale = 0.0f;
        vars->owner = owner;
        moby->position = *place;
        vars->origin = *origin;
        moby->rotation = rotation;
        vars->life = life;
        vars->timer = vars->life - 4; /* it starts with 4 ticks gone (NTSC-U) */
        moby->scale = (f32)(life - vars->timer) * vars->scale / (f32)life;
        vars->opacity = opacity;
        moby_update_bounds_us((u8 *)moby);
    }
    return moby;
}
/* localdecomp:end func_L01_002F95A0 */
