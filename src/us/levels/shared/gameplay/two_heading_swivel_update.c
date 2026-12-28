#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L03_003B1100 */
extern u8 story_flag_20[];
extern void moby_remove_us(void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void moby_reset_heading(struct Moby *);
extern void moby_set_state(void *, s32, s32);
extern void angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern f32 angle_between_us(f32, f32);

/* Update of a moby that turns between two headings: state 1 swings back to its home yaw, state 2
   swings to the yaw at pvars+8 and sets pvars+4 once there. It removes itself if `story_flag_20`
   is set. */
void two_heading_swivel_update_us(struct Moby *m) {
    struct TwoHeadingSwivelVars *v = m->pvar;
    switch (m->state) {
    case 0:
        if (story_flag_20[0] != 0) {
            moby_remove_us(m);
            return;
        }
        mat3_from_euler_vu0_us(m->matrix, &m->rotation);
        v->unk_20 = m->matrix[0];
        v->rate_C = m->rotation.z;
        moby_reset_heading(m);
        moby_set_state(m, 1, -1);
        break;
    case 1:
        angle_approach(&m->rotation.z, v->rate_C, v, DEG_TO_RAD(3.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(420.0f) * NTSC_FRAME_TIME, 0);
        mat3_from_euler_vu0_us(m->matrix, &m->rotation);
        v->unk_04 = 0;
        break;
    case 2:
        angle_approach(&m->rotation.z, v->rate_8, v, DEG_TO_RAD(3.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(420.0f) * NTSC_FRAME_TIME, 0);
        mat3_from_euler_vu0_us(m->matrix, &m->rotation);
        v->unk_04 = angle_between_us(m->rotation.z, v->rate_8) < 0.05f;
        break;
    }
}
/* localdecomp:end func_L03_003B1100 */
