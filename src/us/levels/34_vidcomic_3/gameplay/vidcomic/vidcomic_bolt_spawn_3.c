#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_3.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L34_00350F48 */
extern void joint_layer_hook(void *, s32, void *);
extern f32 angle_add_us(f32, f32);
extern void matrix_from_angles_xyz_us(void *, void *);

/* Per-frame update of a moby with three joints: advances two angles by fixed steps, builds rotation
 * matrices for the joints with matrix_from_angles_xyz, and sets up each joint with
 * `joint_layer_hook` if it is missing. */
void vidcomic_gunship_spin_joints_us(struct Moby *a0) {
    f32 v[4] __attribute__((aligned(16)));
    struct VidcomicGunshipVars *d;
    f32 r;

    d = a0->pvar;
    if (d->layer_80.active == 0) {
        joint_layer_hook(a0, 0, &d->layer_80);
    }
    qzero(v);
    r = angle_add_us(d->angle, DEG_TO_RAD(1100.0f) * NTSC_FRAME_TIME);
    d->angle = r;
    v[2] = r;
    matrix_from_angles_xyz_us(&d->layer_80.transform, v);
    r = angle_add_us(d->angle2, DEG_TO_RAD(370.0f) * NTSC_FRAME_TIME);
    d->angle2 = r;
    if (d->layer_C0.active == 0) {
        joint_layer_hook(a0, 1, &d->layer_C0);
    }
    qzero(v);
    v[1] = d->angle2;
    matrix_from_angles_xyz_us(&d->layer_C0.transform, v);
    if (d->layer_100.active == 0) {
        joint_layer_hook(a0, 2, &d->layer_100);
    }
    matrix_from_angles_xyz_us(&d->layer_100.transform, v);
}
/* localdecomp:end func_L34_00350F48 */
