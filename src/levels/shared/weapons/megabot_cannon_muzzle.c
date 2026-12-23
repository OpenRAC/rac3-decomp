#include "names/levels/frontbin.h"
#include "names/levels/level_06.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "common.h"

/* declared by functions of L06_003506E0.c, which this file was cut from */
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;
typedef struct {
    Vec4 m[4];
} Mtx4;
extern void moby_joint_matrix(void *, s32, Mtx4 *);

/* localdecomp:start func_L06_00350C50 */
extern void vec_scale(void *, void *, f32);
__asm__(".extern D_L06_001DD2D0, 8");
extern s32 megabot_cannon_muzzle_joints[2];
/* Gets the muzzle of one turret cannon (side 0 or 1): the cannon's joint matrix, with two axes
   flipped for side 0, a muzzle position offset from the joint, and the direction the cannon
   points. */
void megabot_cannon_muzzle(u8 *moby, u8 *pvars, s32 side, u8 *joint_matrix, u8 *muzzle_position, u8 *muzzle_direction) {
    vu0_v4 offset;

    moby_joint_matrix(*(void **)(pvars + 0x260), megabot_cannon_muzzle_joints[side], (Mtx4 *)joint_matrix);
    if (side == 0) {
        vec_neg(joint_matrix + 0x10, joint_matrix + 0x10);
        vec_neg(joint_matrix, joint_matrix);
    }
    vec_scale(&offset, joint_matrix + 0x10, 0.5f);
    vec_add_ba(muzzle_position, &offset, joint_matrix + 0x30);
    vec_scale(&offset, joint_matrix + 0x20, 0.775f);
    vec_add_ba(muzzle_position, &offset, muzzle_position);
    if (side == 0) {
        vec_scale(&offset, joint_matrix, -0.3f);
        vec_add_ba(muzzle_position, &offset, muzzle_position);
    } else {
        vec_scale(&offset, joint_matrix, 0.3f);
        vec_add_ba(muzzle_position, &offset, muzzle_position);
    }
    *(vu0_q *)muzzle_direction = *(vu0_q *)(joint_matrix + 0x10);
}
/* localdecomp:end func_L06_00350C50 */
