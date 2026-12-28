#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `debris_init`. Constants changed from PAL to NTSC-U: 0.0004 -> 0.000277778;
 * 0.04 -> 0.0333333; 0.015708 -> 0.01309; 0.00251327 -> 0.00174533.
 */
#include "vu0.h"
#include "structs/vector.h"

/* localdecomp:start func_L01_003F5B38 */
extern s32 func_L01_004369B8_003F5B38(struct Moby *self, void *a, void *buf, s32 b);
extern void moby_bangle_sphere(void *, s32, void *);
extern void vec_to_moby_space_us(void *, void *, void *, s32);
extern void vec_scale_us(Vec4f *, Vec4f *, f32);

/* Sets up a debris moby's variables: velocity, spin quaternion, gravity (per second squared),
   lifetime in frames, bounce sound and mode. Also stores the pivot it turns about, in its own
   frame; modes 1 and 2 use bangle index and show only that one. */
void debris_init_us(struct Moby *m, s32 mode, s32 index, vu0_q *a, vu0_q *b, s32 byte, s32 half, f32 f) {
    struct DebrisVars *d = m->pvar;
    vu0_v4 tmp;
    f *= 0.000277777785f;
    m->collision = 0;
    m->mode_flags |= 0x100;
    *(vu0_q *)&d->unk_00 = *a;
    *(vu0_q *)&d->plane = *b;
    d->unk_38 = 0.45f;
    d->unk_3C = 0.0333333351f;
    d->unk_40 = 0.5f;
    d->unk_44 = DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME;
    d->gravity = f;
    d->unk_4C = DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME;
    d->life = half;
    d->sound = byte;
    d->state = mode;
    d->vertex_count = 0;
    d->count = 0;
    d->points = 0;
    switch (mode) {
    case 2:
        d->bangle = index;
        m->bangles = (1 << index) | 0x8000;
        d->vertex_count = func_L01_004369B8_003F5B38(m, &d->offset, d->points, index);
        vec_sub_ab(&d->offset, &d->offset, &m->position);
        vec_to_moby_space_us(m, &d->offset, &d->offset, 0);
        break;
    case 0:
    case 3:
        vec_scale_us(&d->offset, (Vec4f *)m, 0.0009765625f);
        d->offset.w = m->bsphere.w * 0.0009765625f;
        vec_sub_ab(&d->offset, &d->offset, &m->position);
        vec_to_moby_space_us(m, &d->offset, &d->offset, 0);
        break;
    case 1:
        d->bangle = index;
        m->bangles = (1 << index) | 0x8000;
        moby_bangle_sphere(m, index, &tmp);
        vec_sub_ab(&d->offset, &tmp, &m->position);
        vec_to_moby_space_us(m, &d->offset, &d->offset, 0);
        break;
    }
}
/* localdecomp:end func_L01_003F5B38 */
