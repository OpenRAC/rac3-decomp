#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L05_003D95D0 */


extern f32 D_001DF19C_sda;
__asm__(".extern D_001DF19C_sda, 4");

extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 rand_int_us(s32, s32);
extern void moby_particle_spray_us(struct Moby *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);

/* Spawns two particle bursts from the moby's side offsets using velocities rotated by its matrix,
 * with random life 3 to 6 and mirrored flags, then sets the moby's data timer to a random 90 to
 * 180. */
void side_jet_emitter_spray_us(struct Moby *a0) {
    vu0_v4 b;
    vu0_v4 v;
    vu0_q z;
    s32 *p;
    s32 r;
    u8 *c;

    p = a0->pvar;
    c = a0->matrix;
    z = 0;
    *(vu0_q *)&v = z;
    v.z = D_001DF19C_sda;
    b = v;
    *(vu0_q *)&v = z;
    v.x = 0.033333335f;
    v.z = -0.033333335f;
    vec_rotate_by_matrix_us(&v, &v, c);
    r = rand_int_us(3, 6);
    moby_particle_spray_us(a0, &b, 0.0f, &v, r, 0, 0, 0.033333335f, 1.5f, 15.0f, 1.0f);
    v.x = -0.033333335f;
    v.z = -0.040000003f;
    vec_rotate_by_matrix_us(&v, &v, c);
    r = rand_int_us(3, 6);
    moby_particle_spray_us(a0, &b, 0.0f, &v, r, 1, 0, 0.033333335f, 1.5f, 15.0f, 1.0f);
    r = rand_int_us(0x5A, 0xB4);
    *p = r;
}
/* localdecomp:end func_L05_003D95D0 */
