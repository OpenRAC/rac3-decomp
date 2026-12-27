#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L05_003D9EE0 */
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 rand_int_us(s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern f32 D_001DF1BC_sda_003D9EE0;
__asm__(".extern D_001DF1BC_sda_003D9EE0, 4");
extern f32 D_001DF1C0_sda_003D9EE0;
__asm__(".extern D_001DF1C0_sda_003D9EE0, 4");

/* Spawns two effect objects with `moby_particle_spray_us` at mirrored rotated offsets with random counts,
 * and stores a random delay of 90 to 180 in the moby's record. */
void jet_emitter_spray_us(struct Moby *p) {
    vu0_v4 a;
    vu0_v4 b;
    s32 r;
    s32 *q;

    q = p->pvar;
    b = (vu0_v4){0.0f, 0.0f, 0.0f, 0.0f};
    b.z = D_001DF1BC_sda_003D9EE0 * (1.0f / D_001DF1C0_sda_003D9EE0);
    a = b;
    b = (vu0_v4){0.0f, 0.0f, 0.0f, 0.0f};
    b.x = 0.033333335f;
    b.z = 0.033333335f;
    vec_rotate_by_matrix_us(&b, &b, &p->matrix[0]);
    r = rand_int_us(3, 6);
    moby_particle_spray_us(p, &a, 0.0f, &b, r, 0, 0, 0.033333335f, 0.9f, 15.0f, 1.0f);
    b.x = -0.033333335f;
    b.z = 0.040000003f;
    vec_rotate_by_matrix_us(&b, &b, &p->matrix[0]);
    r = rand_int_us(3, 6);
    moby_particle_spray_us(p, &a, 0.0f, &b, r, 1, 0, 0.033333335f, 0.9f, 15.0f, 1.0f);
    *q = rand_int_us(90, 180);
}
/* localdecomp:end func_L05_003D9EE0 */
