#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_22.h"
#include "structs/moby.h"

/* localdecomp:start func_L22_003E74B0 */
#include "vu0.h"
extern void vec_set_length_us(void *, void *, f32);
extern void moby_record_motion_us(void *, void *, void *, void *);

/* Computes a point 0.1 units behind the moby along its direction vector and passes the resulting
 * offset and the moby's rotation to `moby_record_motion_us` on its vars. */
void moby_record_backward_motion_mylon_us(struct Moby *self) {
    u8 *p = self->pvar;
    f32 a[4];
    f32 b[4];
    vec_set_length_us(a, &self->matrix[1], -0.10000001f);
    vec_add_ba(a, a, &self->position);
    vec_sub_ba(b, a, &self->position);
    moby_record_motion_us(p + 0x30, b, &self->rotation, &self->rotation);
}
/* localdecomp:end func_L22_003E74B0 */
