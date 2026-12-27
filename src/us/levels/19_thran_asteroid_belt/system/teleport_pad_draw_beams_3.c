#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"

#include "vu0.h"
extern void vec_scale_us(void *, void *, f32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);

/* localdecomp:start func_L19_003D6948 */
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);

/* Spawns two particle pieces near the moby's top with random upward velocities and sizes,
 * decrements a counter in the moby's variables and rolls a new random timer of 90-180. */
void thran_particle_burst_spray_us(struct Moby *m) {
    struct ThranParticleBurstSprayVars *v = m->pvar;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 w;
    f32 s;
    f32 t;
    s32 i;
    s32 r;

    s = 1.0f / m->pclass->scale;
    *(vu0_q *)&b = 0;
    b.z = 0.28f;
    t = s * m->scale;
    vec_scale_us(&b, &b, s);
    for (i = 0; i < 2; i++) {
        *(vu0_q *)&w = 0;
        w.x = rand_range_us(-1.0f, 1.0f);
        w.y = rand_range_us(-1.0f, 1.0f);
        w.z = rand_range_us(0.0f, 2.0f);
        c = w;
        vec_scale_us(&w, &m->matrix[2], -1.0f);
        vec_add_ab(&c, &w, &c);
        vec_set_length_us(&c, &c, rand_range_us(1.5f, 3.0f) * 0.0166666675f);
        r = rand_int_us(3, 6);
        moby_particle_spray_us(m, &b, 0.0f, &c, r, (i & 1) ? 3 : 0, 0.0333333351f, t, 15.0f, 1.0f, 0);
    }
    v->unk_04 = v->unk_04 - 1;
    v->unk_00 = rand_int_us(0x5A, 0xB4);
}
/* localdecomp:end func_L19_003D6948 */
