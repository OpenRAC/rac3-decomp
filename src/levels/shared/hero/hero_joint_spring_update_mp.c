#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0063EA20 */
#include "vu0.h"

typedef struct {
    u8 pad0;
    u8 flag;
    u8 pad1[0x1E];
    f32 f20, f24, f28;
    u8 pad2[0x14];
    f32 f40, f44, f48;
    u8 pad3[4];
    f32 f50, f54, f58;
    u8 pad4[4];
    f32 f60, f64, f68;
    u8 pad5[0x34];
    s16 sA0;
    s16 sA2;
    f32 fA4, fA8, fAC;
} MpHeroJointSpringMotion;

extern s32 hero_part_moby_mp(u8 *, s32);
extern void moby_remove_joint_layer(void *, void *);
extern void joint_layer_hook(s32, s32, void *);
extern f32 angle_spring(f32 *, f32, f32 *, f32, f32, f32, s32);
extern void matrix_from_angles_xyz(void *, void *);

/* Updates one joint spring of the hero: eases its rotation towards the target and applies it and
   the scale to the joint of its moby, or detaches it once it is back at rest; then resets the
   target and scale. */
void hero_joint_spring_update_mp(u8 *ratchet, u8 *spring_ptr) {
    MpHeroJointSpringMotion *spring = (MpHeroJointSpringMotion *)spring_ptr;
    s32 moby = hero_part_moby_mp(ratchet, spring->sA2);

    if (moby != 0) {
        if (spring->f60 == 0.0f && spring->f64 == 0.0f && spring->f68 == 0.0f && spring->fAC == 1.0f
            && fabs_asm(spring->f40) < 0.005f && fabs_asm(spring->f44) < 0.005f && fabs_asm(spring->f48) < 0.005f) {
            if (spring->flag != 0) {
                moby_remove_joint_layer((void *)moby, spring);
            }
        } else {
            angle_spring(&spring->f40, spring->f60, &spring->f50, spring->fA4 * 1.44f, spring->fA8 * 1.44f, 0.0f, 2);
            angle_spring(&spring->f44, spring->f64, &spring->f54, spring->fA4 * 1.44f, spring->fA8 * 1.44f, 0.0f, 2);
            angle_spring(&spring->f48, spring->f68, &spring->f58, spring->fA4 * 1.44f, spring->fA8 * 1.44f, 0.0f, 2);
            if (spring->flag == 0) {
                joint_layer_hook(moby, spring->sA0, spring);
            }
            matrix_from_angles_xyz(spring_ptr + 0x10, &spring->f40);
            spring->f28 = spring->f24 = spring->f20 = spring->fAC;
        }
        qzero(&spring->f60);
        spring->fAC = 1.0f;
    }
}
/* localdecomp:end func_L39_0063EA20 */
