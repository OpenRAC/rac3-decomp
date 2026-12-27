#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"

#include "vu0.h"

/* localdecomp:start func_L05_003DAAE8 */
__asm__(".extern D_L05_001DF21C, 4");
extern f32 D_L05_001DF21C;
__asm__(".extern D_L05_001DF218, 4");
extern f32 D_L05_001DF218;
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);

/* Emits two bursts of particles from random points on the moby, thrown against its third axis
   with some scatter, then counts down the remaining bursts at pvars +4 and sets the next delay
   (90 to 180 frames at 60 Hz). */
void burst_jet_emitter_spray_us(struct Moby *m) {
    struct BurstJetEmitterSprayVars *v;
    vu0_v4 b;
    vu0_v4 q;
    vu0_v4 c;
    vu0_v4 w;
    f32 s;
    s32 i;
    s32 r;

    s = m->scale / m->pclass->scale;
    v = m->pvar;
    *(vu0_q *)&q = 0;
    q.z = D_L05_001DF21C;
    b = q;
    vec_scale_us(&b, &b, s);
    for (i = 0; i < 2; i++) {
        vec_scale_us(&c, m->matrix, rand_range_us(-D_L05_001DF218, D_L05_001DF218) * s);
        vec_add_ab(&q, &c, &b);
        vec_scale_us(&c, &m->matrix[1], rand_range_us(-0.6f, 0.6f) * s);
        vec_add_ab(&q, &c, &q);
        *(vu0_q *)&w = 0;
        w.x = rand_range_us(-1.0f, 1.0f);
        w.y = rand_range_us(-1.0f, 1.0f);
        w.z = rand_range_us(-2.0f, 0.0f);
        c = w;
        vec_scale_us(&w, &m->matrix[2], -1.0f);
        vec_add_ab(&c, &w, &c);
        vec_set_length_us(&c, &c, rand_range_us(1.5f, 3.0f) * 0.016666668f);
        r = rand_int_us(3, 6);
        moby_particle_spray_us(m, &q, 0.0f, &c, r, (i & 1) ? 3 : 0, 0.033333335f, s, 15.0f, 1.0f, 0);
    }
    v->timer2--;
    v->timer = rand_int_us(0x5A, 0xB4);
}
/* localdecomp:end func_L05_003DAAE8 */
