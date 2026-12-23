#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_00348240 */
#include "vu0.h"
extern f32 D_L30_001DD198;
__asm__(".extern D_L30_001DD198, 4");
extern f32 vidcomic_crawler_flame_jitter;
__asm__(".extern D_L30_001DD19C, 4");
extern f32 vidcomic_crawler_flame_speed_x;
__asm__(".extern D_L30_001DD1A0, 4");
extern f32 vidcomic_crawler_flame_speed_y __attribute__((section(".data")));
extern f32 vidcomic_crawler_flame_speed_z __attribute__((section(".data")));
extern f32 D_L30_001DD1B0;
__asm__(".extern D_L30_001DD1B0, 4");
extern f32 vidcomic_crawler_flame_jitter_state3;
__asm__(".extern D_L30_001DD1B4, 4");
extern f32 vidcomic_crawler_flame_speed_x_state3;
__asm__(".extern D_L30_001DD1C0, 4");
extern f32 vidcomic_crawler_flame_speed_y_state3 __attribute__((section(".data")));
extern f32 vidcomic_crawler_flame_speed_z_state3 __attribute__((section(".data")));
extern void vec_jitter(f32 *, f32);
extern f32 rand_range(f32, f32);
extern int rand_int(int, int);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Emits two flame particles at the crawler with jittered positions and random velocities, using
   a second set of tuning values when it is in state 3. */
void vidcomic_crawler_spawn_flames(u8 *moby) {
    vu0_v4 pos;
    vu0_v4 velocity;
    s32 variant;
    f32 size;
    s32 i;

    for (i = 1; i >= 0; i--) {
        pos = *(vu0_v4 *)(moby + 0x10);
        vec_jitter(&pos.x, *(u8 *)(moby + 0x20) == 3 ? vidcomic_crawler_flame_jitter_state3 : vidcomic_crawler_flame_jitter);
        velocity.x = rand_range(0.0f, *(u8 *)(moby + 0x20) == 3 ? vidcomic_crawler_flame_speed_x_state3 : vidcomic_crawler_flame_speed_x);
        velocity.y = rand_range(0.0f, *(u8 *)(moby + 0x20) == 3 ? vidcomic_crawler_flame_speed_y_state3 : vidcomic_crawler_flame_speed_y);
        velocity.z = rand_range(0.040000003f, *(u8 *)(moby + 0x20) == 3 ? vidcomic_crawler_flame_speed_z_state3 : vidcomic_crawler_flame_speed_z);
        variant = rand_int(0, 2) - 1;
        size = rand_range(0.25f, 1.25f) * 210000.0f;
        particle_spawn_flame(&pos, &velocity, 0x25, 0x808080, variant, 0x60, 0, 0, size, size * 0.1f,
                          *(u8 *)(moby + 0x20) == 3 ? D_L30_001DD1B0 : D_L30_001DD198);
    }
}
/* localdecomp:end func_L30_00348240 */
