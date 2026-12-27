#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_0063EA20 */
#include "vu0.h"


extern s32 hero_part_moby_mp(struct MpHero *, s32);
extern void moby_remove_joint_layer(void *, void *);
extern void joint_layer_hook(s32, s32, void *);
extern f32 angle_spring(f32 *, f32, f32 *, f32, f32, f32, s32);
extern void matrix_from_angles_xyz(void *, void *);

/* Updates one joint spring of the hero: eases its rotation towards the target and applies it and
   the scale to the joint of its moby, or detaches it once it is back at rest; then resets the
   target and scale. */
void hero_joint_spring_update_mp(struct MpHero *ratchet, u8 *spring_ptr) {
    MpHeroJointSpringMotion *spring = (MpHeroJointSpringMotion *)spring_ptr;
    s32 moby = hero_part_moby_mp(ratchet, spring->slot);

    if (moby != 0) {
        if (spring->rate == 0.0f && spring->rate2 == 0.0f && spring->rate3 == 0.0f && spring->unk_AC == 1.0f
            && fabs_asm(spring->angle_x) < 0.005f && fabs_asm(spring->angle2_x) < 0.005f && fabs_asm(spring->angle3_x) < 0.005f) {
            if (spring->flag != 0) {
                moby_remove_joint_layer((void *)moby, spring);
            }
        } else {
            angle_spring(&spring->angle_x, spring->rate, &spring->direction_x, spring->target * 1.44f, spring->unk_A8 * 1.44f, 0.0f, 2);
            angle_spring(&spring->angle2_x, spring->rate2, &spring->direction2_x, spring->target * 1.44f, spring->unk_A8 * 1.44f, 0.0f, 2);
            angle_spring(&spring->angle3_x, spring->rate3, &spring->direction3_x, spring->target * 1.44f, spring->unk_A8 * 1.44f, 0.0f, 2);
            if (spring->flag == 0) {
                joint_layer_hook(moby, spring->point, spring);
            }
            matrix_from_angles_xyz(spring_ptr + 0x10, &spring->angle_x);
            spring->unk_28 = spring->unk_24 = spring->unk_20 = spring->unk_AC;
        }
        qzero(&spring->rate);
        spring->unk_AC = 1.0f;
    }
}
/* localdecomp:end func_L39_0063EA20 */
