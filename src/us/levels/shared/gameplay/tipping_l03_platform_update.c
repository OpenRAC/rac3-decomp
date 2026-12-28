#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `tipping_l03_platform_update`. Constants changed from PAL to NTSC-U:
 * 0.00251327 -> 0.00174533; 0.146608 -> 0.122173; 0.00125664 -> 0.000872665.
 */
#include "vu0.h"

/* localdecomp:start func_L03_003AF548 */
extern void mat3_from_euler_vu0_us(void *, void *);
extern void moby_set_facing_target(struct Moby *a0);
extern void moby_set_state(void *, s32, s32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void tipping_platform_tilt_us(struct Moby *);

/* Steps a two-state moby: state 0 builds its matrix, sets its scale for class 0x1DD1 and enters
 * state 1; state 1 turns its heading toward a stored point with angle_approach and rebuilds the
 * matrix. */
void tipping_l03_platform_update_us(struct Moby *a0) {
    struct TippingPlatformVars *m;
    vu0_v4 d;
    f32 a;

    m = a0->pvar;
    switch (a0->state) {
    case 0:
        mat3_from_euler_vu0_us(a0->matrix, &a0->rotation);
        m->unk_20 = a0->matrix[0];
        moby_set_facing_target(a0);
        if (a0->oclass == 0x1DD1) {
            a0->scale = a0->pclass->scale * 1.25f;
        }
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        vec_sub_ba(&d, &m->unk_10, &a0->position);
        a = fast_atan2_us(d.x, d.y);
        angle_approach(&a0->rotation.z, a, m, DEG_TO_RAD(3.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(420.0f) * NTSC_FRAME_TIME, 0);
        mat3_from_euler_vu0_us(a0->matrix, &a0->rotation);
        tipping_platform_tilt_us(a0);
        break;
    }
}
/* localdecomp:end func_L03_003AF548 */
