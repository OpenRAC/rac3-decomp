#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);

/* localdecomp:start func_L10_003C4D78 */
__asm__(".extern D_L10_001DE920_003C4D78, 4");
__asm__(".extern D_L10_001DE924_003C4D78, 4");
extern f32 D_L10_001DE920_003C4D78;
extern f32 D_L10_001DE924_003C4D78;
extern s32 rand_int_us(s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);

/* Spawns two debris particles with random velocities from a point offset above the moby (via
 * `moby_particle_spray_us`), then sets a random delay of 90-180 frames in its data. */
void particle_burst_pair_emit_us(struct Moby *m) {
    s32 *v = m->pvar;
    vu0_v4 b;
    vu0_v4 q;
    vu0_v4 w;
    f32 s;
    s32 i;
    s32 r;

    *(vu0_q *)&q = 0;
    q.y = D_L10_001DE920_003C4D78;
    q.z = D_L10_001DE924_003C4D78;
    b = q;
    s = 3.2523499f;
    vec_scale_us(&b, &b, s);
    for (i = 0; i < 2; i++) {
        *(vu0_q *)&w = 0;
        w.x = rand_range_us(-1.0f, 1.0f);
        w.y = rand_range_us(-1.0f, 1.0f);
        w.z = rand_range_us(0.0f, 2.0f);
        q = w;
        vec_add_ba(&q, &q, &m->matrix[0]);
        vec_set_length_us(&q, &q, rand_range_us(1.5f, 3.0f) * 0.016666668f);
        r = rand_int_us(3, 6);
        moby_particle_spray_us(m, &b, 0.0f, &q, r, (i & 1) ? 3 : 0, 0.033333335f, s * 0.5f, 15.0f, 1.0f, 0);
    }
    *v = rand_int_us(0x5A, 0xB4);
}
/* localdecomp:end func_L10_003C4D78 */
