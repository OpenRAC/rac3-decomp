#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/effects_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `infecto_bomb_spawn` in src/levels/shared/effects/glow_strands_draw.c.
 * Constants changed from PAL to NTSC-U: 0.0628319 -> 0.0523599; 0.125664 -> 0.10472.
 */
/* localdecomp:start func_L01_0038EE78 */

extern void *moby_spawn_us(s32 class_id, s32 flags);
extern f32 rand_range_us(f32 low, f32 high);
extern s32 projectile_curve_acquire(void *moby, void *a1, f32 a2, f32 a3, f32 a4);
extern void func_003C7C38(void *moby);

/*
 * Spawns the Infecto-Bomb's blob (class 0x188A) at position with velocity: scale 0.0165 where its
 * class's is 0.0588, opacity 0x28, a random spin.
 */
struct Moby *infecto_bomb_spawn_us(void *owner, vu0_q *position, vu0_q *velocity) {
    struct Moby *bomb = moby_spawn_us(0x188A, 0x80);

    if (bomb != 0) {
        WeaponStatsRow *vars;

        *(s8 *)&bomb->state = 0;
        *(u16 *)&bomb->draw_dist = 0xFF;
        bomb->update_dist = 0xFF;
        vars = *(WeaponStatsRow **)&bomb->pvar;
        *(vu0_q *)&bomb->position = *position;
        vars->velocity = *velocity;
        bomb->opacity = 0x28;
        bomb->scale = 0.0165f;
        /* 2 pi / 100 to 2 pi / 50 */
        vars->spin_x = rand_range_us(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        vars->spin_y = rand_range_us(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        vars->owner = owner;
        vars->unk_18 = 0;
        vars->curve = projectile_curve_acquire(bomb, 0, 1.0f, 1.0f, 1.0f);
        func_003C7C38(bomb);
    }
    return bomb;
}
/* localdecomp:end func_L01_0038EE78 */
