#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/*
 * NTSC-U version of `vehicle_dying_effects` in src/levels/shared/vehicles/vehicle_is_ridden.c: 60
 * Hz step 1/60.0f.
 */
/* localdecomp:start func_L18_00353350 */
extern f32 vehicle_dying_smoke_size_us;
__asm__(".extern D_L18_001DD3F4, 4");
extern f32 D_L18_001DD3F8;
__asm__(".extern D_L18_001DD3F8, 4");
extern f32 vehicle_dying_smoke_rise_speed_us;
__asm__(".extern D_L18_001DD3FC, 4");
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern void fire_burst_spawn_us(void *, void *, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* While the vehicle is dying (state 9), emits particles at three of its joints and, on about one
   frame in 15, may set off an explosion at one of them. */
void vehicle_dying_effects_us(void *o, s32 n, void *a) {
    u8 *obj = o;
    s32 *arr = a;
    vu0_v4 v;
    vu0_v4 dir;
    s32 pick;
    s32 i;
    f32 r;

    if (obj[0xBC] == 9) {
        if (rand_below_us(15) == 0) {
            pick = rand_below_us(n);
        } else {
            pick = -1;
        }
        dir = (vu0_v4){0.0f, 0.0f, vehicle_dying_smoke_rise_speed_us * 0.016666668f, 0.0f};
        for (i = 0; i < 3; i++) {
            r = rand_range_us(vehicle_dying_smoke_size_us, vehicle_dying_smoke_size_us + 0.3f);
            moby_point_position_us(obj, arr[i], &v);
            fire_burst_spawn_us(&v, &dir, -100000.0f, r, D_L18_001DD3F8, 10, 2, 0, 2, 0x40, 0);
            fire_burst_spawn_us(&v, &dir, -100000.0f, r, D_L18_001DD3F8, 20, 2, 0, 2, 0x40, 0);
            if (pick == i) {
                explosion_spawn_us(&v, 0, 5, 0, 5, 10, 0, 0, 0.5f, 0.0f, 0.0f, 2.0f,
                    0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
        }
    }
}
/* localdecomp:end func_L18_00353350 */
