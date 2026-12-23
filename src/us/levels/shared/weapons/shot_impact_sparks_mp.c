#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0054DD90 (src/levels/shared/L39_0054D5F8.c): 0.02 -> 0.0166667; 25 -> 30 */
#include "vu0.h"
extern void shot_impact_sparks_mp(void *, u8 *);
#include "vu0.h"
extern s32 sphere_in_view_mp(void *, s32, f32);
#include "vu0.h"

/* localdecomp:start func_L39_0054D478 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0054DD90;
typedef int Q_0054DD90 __attribute__((mode(TI)));

extern f32 D_L39_0024B1A0 __attribute__((section(".sdata")));
extern f32 D_L39_0024B1A4 __attribute__((section(".sdata")));
extern f32 D_L39_0024B1A8_0054D478 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B1A0, 4");
__asm__(".extern D_L39_0024B1A4, 4");
__asm__(".extern D_L39_0024B1A8_0054D478, 4");
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern void particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Spawns up to 15 ember particles (particle_spawn_ember) at a position, aimed away from a target;
 * the count drops to 10 or 5 with distance from a collision test result, and to 0 when none is
 * found. */
void shot_impact_sparks_mp(void *pos, u8 *arg1) {
    V4_0054DD90 *arg0 = pos;
    V4_0054DD90 d;
    V4_0054DD90 s;
    V4_0054DD90 v;
    V4_0054DD90 pos;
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
    vec_sub_ab(&d, arg1 + 0x23A0, arg0);
    ang = func_00388A28(d.x, d.y);
    *(Q_0054DD90 *)&s = *(Q_0054DD90 *)arg0;
    s.w = 0.5f;
    if (sphere_in_view_mp(&s, (s32)res, D_L39_0024B1A8_0054D478) > 0) {
        if (!(res[0] < D_L39_0024B1A0 * D_L39_0024B1A0)) {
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
        pitch = rand_range_mp_us(0.0f, 1.3962634f);
        yaw = func_00389380(ang, rand_range_signed_mp_us(0.0f, 1.3962634f));
        func_0037E4B8(&v, scale * 0.0166666675f, yaw, pitch);
        pos.x = arg0->x + rand_range_signed_mp_us(0.0f, 0.1f);
        pos.y = arg0->y + rand_range_signed_mp_us(0.0f, 0.1f);
        pos.z = arg0->z + rand_range_signed_mp_us(0.0f, 0.1f);
        speed = rand_range_mp_us(0.05f, 0.2f) * 210000.0f;
        particle_spawn_ember_us(&pos, &v, 0x1E, 0x7F, 0x7F7F7F, life, speed, 500.0f, 1.0f, 0.0f, 0.0f);
    }
}
/* localdecomp:end func_L39_0054D478 */
