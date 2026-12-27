#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_unnamed.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_00320EE8 */
#include "vu0.h"


__asm__(".extern D_001DF71C, 16");
extern u8 *vidcomic_boss_moby_array_base;
extern void moby_set_state(void *, s32, s32);
extern s32 moby_carry_pose(struct Moby *, u8 *, u8 *, u8 *, u8 *, u8 *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec3_dot(void *, void *);
extern void moby_record_motion(void *, void *, void *, void *);

/*
 * Update of a moby carried by a platform: state 0 sets it up; state 1 finds how far the platform's
 * motion would take it sideways, turns that into its animation speed and feeds a forward vector of
 * that size to `moby_record_motion` to adjust its rotation.
 */
void platform_rider_update_vidcomic_unnamed(struct Moby *moby) {
    struct PlatformRiderUpdateVidcomicUnnamedVars *pvars = moby->pvar;
    vu0_v4 carried_move;
    vu0_v4 side_axis;
    vu0_v4 forward_move;
    vu0_v4 d;
    f32 side_move;

    switch (moby->state) {
    case 0:
        pvars->unk_6C |= 4;
        moby->bangles = 3;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby_carry_pose(moby, vidcomic_boss_moby_array_base + (pvars->moby_index << 8), &moby->position, &moby->rotation,
                          (u8 *)&carried_move, (u8 *)&side_axis);
        carried_move.z = 0.0f;
        vec_sub_ba(&d, &carried_move, &moby->position);
        carried_move = d;
        forward_move = d;
        carried_move.z = 0.0f;
        side_axis.x = fast_cos(moby->rotation.z + 4.712389f);
        side_axis.y = fast_sin(moby->rotation.z + 4.712389f);
        side_axis.z = 0.0f;
        side_move = vec3_dot(&carried_move, &side_axis);
        forward_move.x = fast_cos(moby->rotation.z) * (side_move / 10.0f);
        forward_move.y = fast_sin(moby->rotation.z) * (side_move / 10.0f);
        forward_move.z = 0.0f;
        moby_record_motion(pvars->unk_30, &forward_move, &moby->rotation, &moby->rotation);
        moby->anim_speed = side_move / 0.020000001f;
        break;
    }
}
/* localdecomp:end func_L30_00320EE8 */
