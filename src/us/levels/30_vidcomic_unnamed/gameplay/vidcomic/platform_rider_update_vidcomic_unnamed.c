#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_unnamed.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_003208B8 */
#include "vu0.h"


__asm__(".extern D_L30_001DF71C_003208B8, 16");
extern u8 *D_L30_001DF71C_003208B8;
extern void moby_set_state(void *, s32, s32);
extern s32 moby_carry_pose(struct Moby *, u8 *, u8 *, u8 *, u8 *, u8 *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 vec3_dot_us(void *, void *);
extern void moby_record_motion_us(void *, void *, void *, void *);

/*
 * Update of a moby carried by a platform: state 0 sets it up; state 1 finds how far the platform's
 * motion would take it sideways, turns that into its animation speed and feeds a forward vector of
 * that size to `moby_record_motion` to adjust its rotation.
 */
void platform_rider_update_vidcomic_unnamed_us(struct Moby *moby) {
    struct PlatformRiderUpdateVidcomicUnnamedVars *o = moby->pvar;
    vu0_v4 v;
    vu0_v4 w;
    vu0_v4 dir;
    vu0_v4 d;
    f32 dist;

    switch (moby->state) {
    case 0:
        o->unk_6C |= 4;
        moby->bangles = 3;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby_carry_pose(moby, D_L30_001DF71C_003208B8 + (o->moby_index << 8), &moby->position, &moby->rotation,
                          (u8 *)&v, (u8 *)&w);
        v.z = 0.0f;
        vec_sub_ba(&d, &v, &moby->position);
        v = d;
        dir = d;
        v.z = 0.0f;
        w.x = fast_cos_us(moby->rotation.z + DEG_TO_RAD(270.0f));
        w.y = fast_sin_us(moby->rotation.z + DEG_TO_RAD(270.0f));
        w.z = 0.0f;
        dist = vec3_dot_us(&v, &w);
        dir.x = fast_cos_us(moby->rotation.z) * (dist / 10.0f);
        dir.y = fast_sin_us(moby->rotation.z) * (dist / 10.0f);
        dir.z = 0.0f;
        moby_record_motion_us(o->unk_30, &dir, &moby->rotation, &moby->rotation);
        moby->anim_speed = dist / NTSC_FRAME_TIME;
        break;
    }
}
/* localdecomp:end func_L30_003208B8 */
