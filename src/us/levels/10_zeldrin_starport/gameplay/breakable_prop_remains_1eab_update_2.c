#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"

#include "vu0.h"

/* localdecomp:start func_L10_003C3F00 */
__asm__(".extern D_L10_001DE8D0, 4");
extern f32 breakable_1eab_spray_height_us;
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);

/* Emits two random particle effects around the moby's position via `moby_particle_spray_us` and sets the
 * first state word to a random 90..180 timer. */
void breakable_prop_spray_first_axis_us(struct Moby *m) {
    struct BreakablePropSprayFirstAxisVars *v = m->pvar;
    vu0_v4 b;
    vu0_v4 q;
    vu0_v4 c;
    vu0_v4 w;
    f32 s;
    s32 i;
    s32 r;

    *(vu0_q *)&q = 0;
    q.z = breakable_1eab_spray_height_us;
    b = q;
    s = 21.848372f;
    vec_scale_us(&b, &b, s);
    for (i = 0; i < 2; i++) {
        vec_scale_us(&c, m->matrix, rand_range_us(-1.0f, 1.0f) * s);
        vec_add_ab(&q, &c, &b);
        *(vu0_q *)&w = 0;
        w.x = rand_range_us(-1.0f, 1.0f);
        w.y = rand_range_us(-1.0f, 1.0f);
        w.z = rand_range_us(0.0f, 2.0f);
        c = w;
        vec_scale_us(&w, &m->matrix[2], 1.0f);
        vec_add_ab(&c, &w, &c);
        vec_set_length_us(&c, &c, rand_range_us(1.5f, 3.0f) * 0.016666668f);
        r = rand_int_us(3, 6);
        moby_particle_spray_us(m, &q, 0.0f, &c, r, i & 1, 0.033333335f, s * 1.5f * m->scale, 15.0f, 1.0f, 0);
    }
    v->unk_00 = rand_int_us(0x5A, 0xB4);
}
/* localdecomp:end func_L10_003C3F00 */
