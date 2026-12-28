#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_3.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L34_00351028 */
extern f32 approach_eased_us(void *, void *, f32, f32, f32, f32);
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void vidcomic_gunship_spin_joints_us(void *);

/* Moves a moby sideways: eases its speed toward a target scaled by a direction value, turns its
 * heading toward 0 or pi, adds the speed to its x position, updates two animation rate values, then
 * calls `vidcomic_gunship_spin_joints_us`. */
void vidcomic_gunship_strafe_us(struct Moby *a0) {
    struct VidcomicGunshipVars *d;
    f32 c;

    d = a0->pvar;
    approach_eased_us(&d->pos_x, d->vel, (f32)d->unk_144 * d->unk_178, 0.013888889f, 0.013888889f, 0.0019444445f);
    c = 0.0f;
    if ((f32)d->unk_144 < 0.0f) {
        c = DEG_TO_RAD(180.0f);
    }
    angle_approach(&a0->rotation.z, &d->rate, 0, c, (DEG_TO_RAD(1000.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME);
    a0->position.x = a0->position.x + d->pos_x;
    moby_bob(a0, &d->phase, d->offset, 0.25f, DEG_TO_RAD(200.0f) * NTSC_FRAME_TIME, d->position_z);
    d->layer_0.target.y = fabs_asm(d->pos_x) * DEG_TO_RAD(27.0f) / d->unk_178;
    d->layer_0.target.x = -(d->rate * DEG_TO_RAD(30.0f)) / (DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME);
    vidcomic_gunship_spin_joints_us(a0);
}
/* localdecomp:end func_L34_00351028 */
