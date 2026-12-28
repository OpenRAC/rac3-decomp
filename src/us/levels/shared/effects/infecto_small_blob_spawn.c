#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/effects_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_0039C2F8 */

extern void *moby_spawn_us(s32 class_id, s32 flags);
extern f32 rand_range_us(f32 low, f32 high);
extern s32 projectile_curve_acquire(void *moby, void *a1, f32 a2, f32 a3, f32 a4);
extern void moby_update_bounds_us(void *moby);

/* Spawns a bomb moby (class 0x1899) at the given position with the given velocity and owner, sets
 * its scale and opacity, gives it random spin rates, and returns it. */
struct Moby *infecto_small_blob_spawn_us(void *owner, vu0_q *position, vu0_q *velocity) {
    struct Moby *bomb = moby_spawn_us(0x1899, 0x80);

    if (bomb != 0) {
        WeaponStatsRow *vars;

        *(s8 *)&bomb->state = 0;
        *(u16 *)&bomb->draw_dist = 0xFF;
        bomb->update_dist = 0xFF;
        vars = *(WeaponStatsRow **)&bomb->pvar;
        *(vu0_q *)&bomb->position = *position;
        vars->velocity = *velocity;
        bomb->opacity = 0x28;
        bomb->scale = 0.0125f;
        /* 2 pi / 120 to 2 pi / 60 radians a frame */
        vars->spin_x = rand_range_us(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        vars->spin_y = rand_range_us(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        vars->owner = owner;
        vars->unk_18 = 0;
        vars->curve = projectile_curve_acquire(bomb, 0, 1.0f, 1.0f, 1.0f);
        moby_update_bounds_us(bomb);
    }
    return bomb;
}
/* localdecomp:end func_L01_0039C2F8 */
