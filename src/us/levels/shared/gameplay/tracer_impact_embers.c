#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `tracer_impact_embers`. Constants changed from PAL to NTSC-U: 0.02 ->
 * 0.0166667; 25 -> 30.
 */
/* localdecomp:start func_L05_003C8CC8 */
#include "vu0.h"

extern u8 camera_position_l05_us[];
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Bursts 15 ember particles from a point, thrown in random directions on the side facing
   (probably) the camera. */
void tracer_impact_embers_us(f32 *a0) {
    f32 d[4] __attribute__((aligned(16)));
    f32 vel[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 angle;
    f32 r;
    f32 p;
    f32 t;
    s32 n;
    s32 i;
    f32 size;

    vec_sub_ab(d, camera_position_l05_us, a0);
    angle = fast_atan2_us(d[0], d[1]);
    for (i = 0; i < 15; i++) {
        r = rand_range_us(0.5f, 1.0f);
        n = rand_range_signed_us(1.0f, 2.0f);
        size = rand_range_us(0.05f, 0.2f) * 210000.0f;
        p = rand_range_us(0.0f, DEG_TO_RAD(80.0f));
        t = angle_add_us(angle, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
        dir_from_angles_us(vel, NTSC_FRAME_TIME * r, t, p);
        pos[0] = a0[0] + rand_range_signed_us(0.0f, 0.1f);
        pos[1] = a0[1] + rand_range_signed_us(0.0f, 0.1f);
        pos[2] = a0[2] + rand_range_signed_us(0.0f, 0.1f);
        particle_spawn_ember_us(pos, vel, 30, 127, 0x7F7F7F, n, rand_range_us(0.05f, 0.2f) * 210000.0f, 500.0f, 1.0f, 0.0f, 0.0f);
    }
}
/* localdecomp:end func_L05_003C8CC8 */
