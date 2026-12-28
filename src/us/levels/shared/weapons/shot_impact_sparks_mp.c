#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `shot_impact_sparks_mp` in src/levels/shared/weapons/shot_tracer_spawn_mp.c.
 * Constants changed from PAL to NTSC-U: 0.02 -> 0.0166667; 25 -> 30.
 */
#include "vu0.h"
extern void shot_impact_sparks_mp_us(void *, u8 *);
#include "vu0.h"
extern s32 sphere_in_view_mp(void *, s32, f32);
#include "vu0.h"

/* localdecomp:start func_L39_0054D478 */
#include "vu0.h"

extern f32 D_L39_0024B1A0 __attribute__((section(".sdata")));
extern f32 D_L39_0024B1A4 __attribute__((section(".sdata")));
extern f32 D_L39_0024B1A8_0054D478 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B1A0, 4");
__asm__(".extern D_L39_0024B1A4, 4");
__asm__(".extern D_L39_0024B1A8_0054D478, 4");
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Spawns up to 15 ember particles (particle_spawn_ember) at a position, aimed away from a target;
 * the count drops to 10 or 5 with distance from a collision test result, and to 0 when none is
 * found. */
void shot_impact_sparks_mp_us(void *pos, u8 *ratchet) {
    vu0_v4 *arg0 = pos;
    vu0_v4 d;
    vu0_v4 s;
    vu0_v4 v;
    vu0_v4 pos;
    f32 res[4];
    f32 ang;
    f32 scale;
    f32 pitch;
    s32 n;
    f32 speed;
    s32 life;
    s32 i;
    f32 yaw;

    n = 15;
    vec_sub_ab(&d, ratchet + 0x23A0, arg0);
    ang = fast_atan2_us(d.x, d.y);
    s = *arg0;
    s.w = 0.5f;
    if (sphere_in_view_mp(&s, (s32)res, D_L39_0024B1A8_0054D478) > 0) {
        if (res[0] < D_L39_0024B1A0 * D_L39_0024B1A0) {
        } else {
            if (res[0] < D_L39_0024B1A4 * D_L39_0024B1A4) {
                n = 10;
            } else {
                n = 5;
            }
        }
    } else {
        n = 0;
    }
    for (i = 0; i < n; i++) {
        scale = rand_range_mp_us(0.5f, 1.0f);
        life = rand_range_signed_mp_us(1.0f, 2.0f);
        speed = rand_range_mp_us(0.05f, 0.2f) * 210000.0f;
        pitch = rand_range_mp_us(0.0f, DEG_TO_RAD(80.0f));
        yaw = angle_add_us(ang, rand_range_signed_mp_us(0.0f, DEG_TO_RAD(80.0f)));
        dir_from_angles_us(&v, scale * NTSC_FRAME_TIME, yaw, pitch);
        pos.x = arg0->x + rand_range_signed_mp_us(0.0f, 0.1f);
        pos.y = arg0->y + rand_range_signed_mp_us(0.0f, 0.1f);
        pos.z = arg0->z + rand_range_signed_mp_us(0.0f, 0.1f);
        speed = rand_range_mp_us(0.05f, 0.2f) * 210000.0f;
        particle_spawn_ember_us(&pos, &v, 0x1E, 0x7F, 0x7F7F7F, life, speed, 500.0f, 1.0f, 0.0f, 0.0f);
    }
}
/* localdecomp:end func_L39_0054D478 */
