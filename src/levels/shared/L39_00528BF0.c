#include "common.h"

/* localdecomp:start func_L39_00528BF0 */
typedef int u128_t_00528BF0 __attribute__((mode(TI)));

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} V_00528BF0;

extern s32 func_L39_005BE900(void *, void *, f32);
/* argument order as func_L01_0044AF78 in L24_0034F040.c: the floats come before the integers */
extern void func_L39_005B8978(u8 *, s32, s32 *, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Spawns an explosion at position, or at the moby's position when that is 0, if a sphere of the
   given radius there is in view within 128. Fewer pieces are used the farther it is from the
   view. */
void func_L39_00528BF0(u8 *moby, s32 direction, s32 *position, f32 radius, f32 damage) {
    V_00528BF0 sphere;
    V_00528BF0 view_dist;
    s32 *p;
    s32 a3;
    s32 t0;
    s32 t1;

    p = (s32 *)(moby + 0x10);
    if (position != 0) {
        p = position;
    }
    *(u128_t_00528BF0 *)&sphere = *(u128_t_00528BF0 *)p;
    sphere.w = radius;
    if (func_L39_005BE900(&sphere, &view_dist, 128.0f) >= 0) {
        a3 = 10;
        t0 = 3;
        t1 = 9;
        if (view_dist.x > 64.0f) {
            a3 = 0;
            t0 = 1;
            t1 = 1;
        } else if (view_dist.x > 32.0f) {
            a3 = 5;
            t1 = 1;
        }
        func_L39_005B8978(moby, direction, p, radius, damage, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, a3, t0, t1, 0, 1, 1, -1, 0, 0x1010001);
    }
}
/* localdecomp:end func_L39_00528BF0 */
