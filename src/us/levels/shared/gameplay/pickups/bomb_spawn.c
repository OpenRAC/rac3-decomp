#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

extern struct Moby *moby_spawn_us(s32 class, s32 vars_size);
extern s32 projectile_curve_acquire(struct Moby *moby, s32 a1, f32 x, f32 y, f32 z);

/* localdecomp:start func_L01_002F9920 */

extern f32 rand_range_us(f32 low, f32 high);
extern void moby_update_bounds_us(struct Moby *moby);

/* Spawns a pod moby (class 0x79) at the given position with the given velocity, a random rotation,
 * 30 bounces and a 300 countdown, and attaches a shadow. Returns the moby or 0. */
struct Moby *bomb_spawn_us(vu0_q *pos, vu0_q *velocity)
{
    struct Moby *pod = moby_spawn_us(0x79, 0x80);
    struct BombVars *vars;

    if (pod != 0) {
        pod->update_dist = 0xFF;
        pod->draw_dist = 0x1FF;
        pod->in_view = 1;
        pod->state = 0;
        vars = pod->pvar;
        *(vu0_q *)&pod->position = *pos;
        *(vu0_q *)&vars->velocity = *velocity;
        vars->landed = 0;
        vars->bounces = 30;
        vars->countdown = 300;
        pod->rotation.x = rand_range_us(-3.1415927f, 3.1415927f);
        pod->rotation.y = rand_range_us(-3.1415927f, 3.1415927f);
        pod->rotation.z = rand_range_us(-3.1415927f, 3.1415927f);
        *(s32 *)&pod->rotation.w = 0;
        moby_update_bounds_us(pod);
        vars->shadow = projectile_curve_acquire(pod, 0, 1.0f, 1.0f, 1.0f);
    }
    return pod;
}
/* localdecomp:end func_L01_002F9920 */
