#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

extern void sparking_breakable_throw_sparks_us(void *);

/* localdecomp:start func_L04_00365FD8 */
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 rand_int_us(s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);

/* Fires two volleys through `moby_particle_spray_us` from the moby, each with a rotated direction vector
 * and a random 3 to 6 count, then stores a random 0x5A to 0xB4 timer in its vars. */
void sparking_breakable_throw_sparks_us(void *a0) {
    struct Moby *p = a0;
    vu0_v4 a;
    vu0_v4 b;
    s32 r;
    s32 *q;

    q = p->pvar;
    b = (vu0_v4){0.0f, 0.0f, 0.0f, 0.0f};
    a = (vu0_v4){0.0f, 0.0f, 5.0f, 0.0f};
    b.x = 0.0333333351f;
    b.z = 0.0333333351f;
    vec_rotate_by_matrix_us(&b, &b, &p->matrix[0]);
    r = rand_int_us(3, 6);
    moby_particle_spray_us(p, &a, 0.0f, &b, r, 0, 0, 0.0333333351f, 0.5f, 15.0f, 1.0f);
    b.x = -0.0333333351f;
    b.z = 0.040000003f;
    vec_rotate_by_matrix_us(&b, &b, &p->matrix[0]);
    r = rand_int_us(3, 6);
    moby_particle_spray_us(p, &a, 0.0f, &b, r, 1, 0, 0.0333333351f, 0.5f, 15.0f, 1.0f);
    r = rand_int_us(0x5A, 0xB4);
    *q = r;
}
/* localdecomp:end func_L04_00365FD8 */
