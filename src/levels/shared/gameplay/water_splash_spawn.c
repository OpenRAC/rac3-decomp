#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_00306C88 */
#include "vu0.h"

extern f32 water_splash_height;
__asm__(".extern D_L02_001E00A0, 4");
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void fx_ring_spawn_level(void *, s32, f32, f32);
extern f32 rand_range(f32, f32);
extern void *particle_spawn_ripple(void *, void *, s32, f32, f32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_falling(void *, void *, s32, s32);

/* Spawns a water splash below a moby at ground height: a ring, five ripples and forty falling
   drops. */
void water_splash_spawn(struct Moby *moby) {
    vu0_v4 pos;
    vu0_v4 v10;
    vu0_v4 v20;
    s32 scale = 2;
    s32 i;
    s32 mode;
    s32 j;
    f32 angle;
    f32 speed;
    f32 spread;

    pos = moby->position;
    water_splash_height = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
    pos.z = water_splash_height;
    fx_ring_spawn_level(&pos, 3, 4.5f, 1.025f);
    for (i = 4; i >= 0; i--) {
        v10.x = moby->position.x + (f32)scale * rand_range(-0.3f, 0.3f);
        v10.y = moby->position.y + (f32)scale * rand_range(-0.3f, 0.3f);
        v10.z = water_splash_height;
        particle_spawn_ripple(&v10, &water_splash_height, -1, (f32)scale * rand_range(0.3f, 0.6f), 5250.0f);
    }
    for (j = 39; j >= 0; j--) {
        angle = rand_angle();
        speed = (f32)scale * rand_range(0.0f, 0.060000002f);
        v10.x = fast_cos(angle) * speed;
        v10.y = fast_sin(angle) * speed;
        v10.z = (f32)scale * rand_range(0.040000003f, 0.10000001f);
        spread = v10.x * 8.0f;
        v20.x = moby->position.x + spread;
        v20.y = moby->position.y + spread;
        v20.z = water_splash_height - rand_range(0.0f, 0.2f);
        mode = rand_below(2);
        particle_spawn_falling(&v20, &v10, mode, scale * rand_int(0x5A, 0x78));
    }
}
/* localdecomp:end func_L02_00306C88 */
