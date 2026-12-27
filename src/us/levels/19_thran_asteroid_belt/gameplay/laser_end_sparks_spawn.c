#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
extern f32 rand_range_us(f32, f32);

/* localdecomp:start func_L19_003CD630 */
extern s32 sphere_frustum_classify_us(void *, f32);
extern s32 rand_below_us(s32);
extern u8 D_L19_001D66F0_003CD630[8];
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);

/* Spawns one or two sparkle particles at the given position if `sphere_frustum_classify_us` passes: a large one of
 * random size with colour b, and an optional smaller counter-spinning one with colour c, using
 * lives n and m. */
void laser_end_sparks_spawn_us(void *pos, s32 n, f32 x, f32 y, s32 b, s32 m, s32 c) {
    vu0_q q[2];
    f32 t;
    f32 z;
    s32 k;
    s32 r;
    q[0] = *(vu0_q *)pos;
    q[1] = *(vu0_q *)pos;
    ((f32 *)&q[1])[3] = 0.1f;
    if (sphere_frustum_classify_us(&q[1], 32.0f) > 0) {
        t = rand_range_us(x, y);
        k = rand_below_us(2);
        z = 0.0f;
        if (k == 0)
            k--;
        particle_spawn_sparkle((u8 *)&q[0], n, t * 0.3f, t, b, 0, k, D_L19_001D66F0_003CD630, z, 0);
        if (m != 0 && c != 0) {
            particle_spawn_sparkle((u8 *)&q[0], m, t * 0.04f, t * 0.4f, c, 1, -k, D_L19_001D66F0_003CD630, z, 0);
        }
    }
}
/* localdecomp:end func_L19_003CD630 */
