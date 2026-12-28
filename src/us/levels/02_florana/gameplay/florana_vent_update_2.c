#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "pvars/florana.h"
#include "structs/moby.h"

#include "vu0.h"
extern void florana_vent_init_us(void *);

/* localdecomp:start func_L02_0039DA50 */
extern void vec_rotate_axis_us(void *, void *, void *, f32);

/* On the first call, places four points on a ring around the moby, rotated with vec_rotate_axis by
 * its angles and offset by its position, then marks the moby active and copies a counter. */
void florana_vent_init_us(void *arg) {
    struct Moby *self = arg;
    struct FloranaVentVars *d;
    vu0_v4 axis;
    vu0_v4 *p;
    s32 i;

    if (self->state != 0) return;
    d = self->pvar;
    *(vu0_q *)&axis = 0;
    for (i = 0; i < 4; i++) {
        p = (vu0_v4 *)(d->unk_10) + i;
        p->y = 0.0f;
        p->w = 0.0f;
        p->x = 1.0f;
        p->z = 3.0f;
        axis.z = 1.0f;
        vec_rotate_axis_us(p, p, &axis, self->rotation.z + -DEG_TO_RAD(45.0f) + (f32)i * DEG_TO_RAD(90.0f));
        axis.z = 0.0f;
        if (self->rotation.y != 0.0f) {
            axis.y = 1.0f;
            vec_rotate_axis_us(p, p, &axis, self->rotation.y);
            axis.y = 0.0f;
            p->x += 0.3f;
            p->y += 0.3f;
        }
        vec_add_ab(p, p, &self->position);
    }
    self->state = d->unk_0B ? 2 : 1;
    self->update_dist = 0xFF;
    d->unk_00 = d->unk_08;
}
/* localdecomp:end func_L02_0039DA50 */
