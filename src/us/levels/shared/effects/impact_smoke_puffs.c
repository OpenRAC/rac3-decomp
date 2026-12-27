#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `impact_smoke_puffs` in src/levels/shared/effects/impact_dust_spray.c: 60 Hz
 * speed scale (1/60).
 */
/* localdecomp:start func_L07_003CA6C0 */
#include "vu0.h"
extern s32 D_L07_001DE6F4_003CA6C0;
extern s32 impact_smoke_green_us;
extern s32 impact_smoke_blue_us;
extern s32 impact_smoke_alpha_us;
extern s32 D_L07_001DE704;
extern s32 D_L07_001DE708;
extern s32 D_L07_001DE70C;
extern f32 impact_smoke_speed_us;
extern s32 impact_smoke_count_us;
extern s32 D_L07_001DE718;
extern f32 impact_smoke_velocity_min_us;
extern f32 impact_smoke_velocity_max_us;
extern f32 impact_smoke_rise_min_us;
extern f32 impact_smoke_rise_max_us;
__asm__(".extern D_L07_001DE6F4_003CA6C0, 4");
__asm__(".extern D_L07_001DE6F8, 4");
__asm__(".extern D_L07_001DE6FC, 4");
__asm__(".extern D_L07_001DE700, 4");
__asm__(".extern D_L07_001DE704, 4");
__asm__(".extern D_L07_001DE708, 4");
__asm__(".extern D_L07_001DE70C, 4");
__asm__(".extern D_L07_001DE710, 4");
__asm__(".extern D_L07_001DE714, 4");
__asm__(".extern D_L07_001DE718, 4");
__asm__(".extern D_L07_001DE71C, 4");
__asm__(".extern D_L07_001DE720, 4");
__asm__(".extern D_L07_001DE724, 4");
__asm__(".extern D_L07_001DE728, 4");
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern u8 *particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);

/* Puts out a tunable number of smoke puffs at pos with random velocities. */
void impact_smoke_puffs_us(void *a0) {
    vu0_v4 w;
    vu0_v4 v;
    s32 i;

    for (i = 0; i < impact_smoke_count_us; i++) {
        *(vu0_q *)&v = 0;
        v.x = rand_range_us(impact_smoke_velocity_min_us, impact_smoke_velocity_max_us);
        v.y = rand_range_us(impact_smoke_velocity_min_us, impact_smoke_velocity_max_us);
        v.z = rand_range_us(impact_smoke_rise_min_us, impact_smoke_rise_max_us);
        w = v;
        vec_set_length_us(&w, &w, impact_smoke_speed_us * 0.016666668f);
        particle_spawn_smoke_puff(a0, &w,
                          (impact_smoke_alpha_us << 24) | (impact_smoke_blue_us << 16) | (impact_smoke_green_us << 8) | D_L07_001DE6F4_003CA6C0,
                          (impact_smoke_blue_us << 16) | (impact_smoke_green_us << 8) | D_L07_001DE6F4_003CA6C0,
                          D_L07_001DE704, D_L07_001DE708, D_L07_001DE70C, D_L07_001DE718);
    }
}
/* localdecomp:end func_L07_003CA6C0 */
