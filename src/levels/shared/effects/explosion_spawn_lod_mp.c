#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vu0.h"

/* localdecomp:start func_L39_00528BF0 */


extern s32 sphere_in_view_mp(void *, void *, f32);
/* argument order as `blast_pieces_spawn` in L24_0034F040.c: the floats come before the integers */
extern void spawn_explosion_effects_mp(struct Moby *, s32, s32 *, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Spawns an explosion at position, or at the moby's position when that is 0, if a sphere of the
   given radius there is in view within 128. Fewer pieces are used the farther it is from the
   view. */
void explosion_spawn_lod_mp(struct Moby *moby, s32 direction, s32 *position, f32 radius, f32 damage) {
    Vec4f sphere;
    Vec4f view_dist;
    s32 *p;
    s32 a3;
    s32 t0;
    s32 t1;

    p = (s32 *)&moby->position;
    if (position != 0) {
        p = position;
    }
    *(vu0_q *)&sphere = *(vu0_q *)p;
    sphere.w = radius;
    if (sphere_in_view_mp(&sphere, &view_dist, 128.0f) >= 0) {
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
        spawn_explosion_effects_mp(moby, direction, p, radius, damage, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, a3, t0, t1, 0, 1, 1, -1, 0, 0x1010001);
    }
}
/* localdecomp:end func_L39_00528BF0 */
