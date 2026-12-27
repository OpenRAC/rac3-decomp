#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L16_003E3840 */
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 rand_int_us(s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern f32 twin_side_spray_height_us;
__asm__(".extern D_L16_001DF4C4, 4");
extern f32 twin_side_spray_reference_scale_us;
__asm__(".extern D_L16_001DF4C8, 4");

/* Fires two particle sprays, one to each side of the moby, then sets the timer in its pvars to a
   random delay (75 to 150 frames) before the next. */
void twin_side_spray_emit_us(struct Moby *p) {
    vu0_v4 a;
    vu0_v4 b;
    s32 r;
    s32 *q;

    q = p->pvar;
    b = (vu0_v4){0.0f, 0.0f, 0.0f, 0.0f};
    b.z = twin_side_spray_height_us * (1.0f / twin_side_spray_reference_scale_us);
    a = b;
    b = (vu0_v4){0.0f, 0.0f, 0.0f, 0.0f};
    b.x = 0.033333335f;
    b.z = 0.033333335f;
    vec_rotate_by_matrix_us(&b, &b, &p->matrix[0]);
    r = rand_int_us(3, 6);
    moby_particle_spray_us(p, &a, 0.0f, &b, r, 0, 0, 0.033333335f, 0.7f, 15.0f, 1.0f);
    b.x = -0.033333335f;
    b.z = 0.040000003f;
    vec_rotate_by_matrix_us(&b, &b, &p->matrix[0]);
    r = rand_int_us(3, 6);
    moby_particle_spray_us(p, &a, 0.0f, &b, r, 1, 0, 0.033333335f, 0.7f, 15.0f, 1.0f);
    *q = rand_int_us(90, 180);
}
/* localdecomp:end func_L16_003E3840 */
