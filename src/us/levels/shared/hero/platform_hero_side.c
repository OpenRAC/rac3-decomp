#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `moving_platform_move_puffs`. Constants changed from PAL to NTSC-U: 0.02 ->
 * 0.0166667.
 */
#include "vu0.h"

/* localdecomp:start func_L05_003601F8 */
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_jitter_us(void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern u8 *particle_spawn_type_56(void *, void *, void *, s32, s32);
extern vu0_v4 D_L05_001E2700_003601F8;
__asm__(".extern D_L05_001DD8E0_003601F8, 8");
extern u8 D_L05_001DD8E0_003601F8[8];
__asm__(".extern D_L05_001DD920, 8");
extern u8 moving_platform_puff_offset_us[8];
__asm__(".extern D_L05_001DD8F8, 4");
extern s32 moving_platform_puff_count_us;
__asm__(".extern D_L05_001DD8FC, 4");
extern f32 moving_platform_puff_jitter_us;
__asm__(".extern D_L05_001DD900, 4");
extern f32 moving_platform_puff_speed_min_us;
__asm__(".extern D_L05_001DD904, 4");
extern f32 moving_platform_puff_speed_max_us;
__asm__(".extern D_L05_001DD908, 4");
extern f32 moving_platform_puff_rise_min_us;
__asm__(".extern D_L05_001DD90C, 4");
extern f32 moving_platform_puff_rise_max_us;
__asm__(".extern D_L05_001DD910_003601F8, 4");
extern f32 D_L05_001DD910_003601F8;

/* Spawns a burst of `particle_spawn_type_56` particles around a point offset from the moby, nudged toward
 * a fixed spot, with jittered position and random velocities. */
void moving_platform_move_puffs_us(u8 *a0) {
    vu0_v4 r;
    vu0_v4 p;
    vu0_v4 d;
    s32 i;

    *(vu0_q *)&r = 0;
    vec_rotate_by_matrix_us(&p, moving_platform_puff_offset_us, a0 + 0xC0);
    vec_add_ba(&p, a0 + 0x10, &p);
    vec_sub_ab(&d, &D_L05_001E2700_003601F8, &p);
    vec_set_length_us(&d, &d, D_L05_001DD910_003601F8);
    vec_add_ab(&p, &p, &d);
    for (i = 0; i < moving_platform_puff_count_us; i++) {
        vec_jitter_us(&p, moving_platform_puff_jitter_us);
        r.x = rand_range_us(moving_platform_puff_speed_min_us, moving_platform_puff_speed_max_us) * 0.0166666675f;
        r.y = rand_range_us(moving_platform_puff_speed_min_us, moving_platform_puff_speed_max_us) * 0.0166666675f;
        r.z = rand_range_us(moving_platform_puff_rise_min_us, moving_platform_puff_rise_max_us) * 0.0166666675f;
        particle_spawn_type_56(&p, &r, D_L05_001DD8E0_003601F8, rand_below_us(2), rand_below_us(3) - 1);
    }
}
/* localdecomp:end func_L05_003601F8 */
