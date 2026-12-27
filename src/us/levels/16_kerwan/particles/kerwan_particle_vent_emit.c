#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L16_003E6400 */

extern f32 D_L16_001DF64C_003E6400;
extern f32 D_L16_001DF650_003E6400;
extern f32 D_L16_001DF654_003E6400;
__asm__(".extern D_L16_001DF64C_003E6400, 4");
__asm__(".extern D_L16_001DF650_003E6400, 4");
__asm__(".extern D_L16_001DF654_003E6400, 4");

extern f32 rand_range_us(f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 rand_int_us(s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);

/* from rac3's `side_jet_emitter_spray` */
void kerwan_particle_vent_emit_us(struct Moby *a0) {
    vu0_v4 b;
    vu0_v4 v;
    vu0_v4 w;
    vu0_q z;
    f32 inv;
    s32 *p;
    s32 r;
    u8 *c;

    inv = 1.0f / D_L16_001DF654_003E6400;
    z = 0;
    *(vu0_q *)&w = z;
    *(vu0_q *)&v = z;
    c = a0->matrix;
    p = a0->pvar;
    w.x = 0.0333333350718f;
    v.y = D_L16_001DF64C_003E6400 * inv;
    v.z = D_L16_001DF650_003E6400 * inv;
    b = v;
    w.y = rand_range_us(-1.0f, 1.0f) * 0.0166666675359f;
    w.z = -0.0333333350718f;
    v = w;
    vec_rotate_by_matrix_us(&v, &v, c);
    r = rand_int_us(3, 6);
    moby_particle_spray_us(a0, &b, 0.0f, &v, r, 0, 0, 0.0333333350718f, 2.5f, 15.0f, 1.0f);
    v.x = 0.0333333350718f;
    v.y = rand_range_us(-1.0f, 1.0f) * 0.0166666675359f;
    v.z = -0.0400000028312f;
    vec_rotate_by_matrix_us(&v, &v, c);
    r = rand_int_us(3, 6);
    moby_particle_spray_us(a0, &b, 0.0f, &v, r, 3, 0, 0.0333333350718f, 2.5f, 15.0f, 1.0f);
    r = rand_int_us(0x5A, 0xB4);
    *p = r;
}
/* localdecomp:end func_L16_003E6400 */
