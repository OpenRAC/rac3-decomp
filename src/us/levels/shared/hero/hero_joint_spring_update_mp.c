#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_0063C1D8 */
#include "vu0.h"


extern s32 hero_part_moby_mp(u8 *, s32);
extern void moby_remove_joint_layer_us(void *, void *);
extern void joint_layer_hook(s32, s32, void *);
extern f32 angle_spring(f32 *, f32, f32 *, f32, f32, f32, s32);
extern void matrix_from_angles_xyz_us(void *, void *);

/* Updates one joint spring of the hero: eases its rotation towards the target and applies it and
   the scale to the joint of its moby, or detaches it once it is back at rest; then resets the
   target and scale. */
void hero_joint_spring_update_mp_us(u8 *a0, u8 *p) {
    MpHeroJointSpringMotion *s = (MpHeroJointSpringMotion *)p;
    s32 r = hero_part_moby_mp(a0, s->slot);

    if (r != 0) {
        if (s->rate == 0.0f && s->rate2 == 0.0f && s->rate3 == 0.0f && s->unk_AC == 1.0f
            && fabs_asm(s->angle_x) < 0.005f && fabs_asm(s->angle2_x) < 0.005f && fabs_asm(s->angle3_x) < 0.005f) {
            if (s->flag != 0) {
                moby_remove_joint_layer_us((void *)r, s);
            }
        } else {
            angle_spring(&s->angle_x, s->rate, &s->direction_x, s->target, s->unk_A8, 0.0f, 2);
            angle_spring(&s->angle2_x, s->rate2, &s->direction2_x, s->target, s->unk_A8, 0.0f, 2);
            angle_spring(&s->angle3_x, s->rate3, &s->direction3_x, s->target, s->unk_A8, 0.0f, 2);
            if (s->flag == 0) {
                joint_layer_hook(r, s->point, s);
            }
            matrix_from_angles_xyz_us(p + 0x10, &s->angle_x);
            s->unk_28 = s->unk_24 = s->unk_20 = s->unk_AC;
        }
        qzero(&s->rate);
        s->unk_AC = 1.0f;
    }
}
/* localdecomp:end func_L39_0063C1D8 */
