#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L20_003D5FF0 */
extern void moby_joint_matrix(void *, s32, void *);
extern void moby_anim_advance(void *);
extern void moby_update_bounds(void *);
extern void mat3_normalize_columns(void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);

/* Places the boss's two attached mobys (pvars +0x2F8 and +0x2FC, probably its arm weapons) on
   joints 0 and 1 and copies each joint's orientation. The second one is tilted and mirrored. */
void final_boss_place_arms(struct Moby *moby)
{
    struct FinalBossVars *pvars = moby->pvar;
    vu0_q joint_matrix[4];

    moby_joint_matrix(moby, 0, joint_matrix);
    *(vu0_q *)&pvars->right_arm->position = joint_matrix[3];
    moby_anim_advance(&pvars->right_arm->bsphere);
    if ((pvars->right_arm->mode_flags & 4) == 0) {
        moby_update_bounds(&pvars->right_arm->bsphere);
    }
    *(vu0_q *)&pvars->right_arm->matrix[0] = joint_matrix[1];
    *(vu0_q *)&pvars->right_arm->matrix[1] = joint_matrix[2];
    *(vu0_q *)&pvars->right_arm->matrix[2] = joint_matrix[0];
    mat3_normalize_columns(pvars->right_arm->matrix);
    refresh_moby_spatial_bounds_from_basis(&pvars->right_arm->bsphere);
    pvars->right_arm->mode_flags |= 6;

    moby_joint_matrix(moby, 1, joint_matrix);
    *(vu0_q *)&pvars->left_arm->position = joint_matrix[3];
    moby_anim_advance(&pvars->left_arm->bsphere);
    if ((pvars->left_arm->mode_flags & 4) == 0) {
        moby_update_bounds(&pvars->right_arm->bsphere);
    }
    *(vu0_q *)&pvars->left_arm->matrix[0] = joint_matrix[1];
    *(vu0_q *)&pvars->left_arm->matrix[1] = joint_matrix[2];
    *(vu0_q *)&pvars->left_arm->matrix[2] = joint_matrix[0];
    vec_rotate_axis(pvars->left_arm->matrix, pvars->left_arm->matrix, &pvars->left_arm->matrix[1], DEG_TO_RAD(10.0f));
    vec_rotate_axis(&pvars->left_arm->matrix[2], &pvars->left_arm->matrix[2], &pvars->left_arm->matrix[1], DEG_TO_RAD(10.0f));
    vec_set_length(pvars->left_arm->matrix, pvars->left_arm->matrix, -1.0f);
    vec_set_length(&pvars->left_arm->matrix[1], &pvars->left_arm->matrix[1], -1.0f);
    vec_set_length(&pvars->left_arm->matrix[2], &pvars->left_arm->matrix[2], -1.0f);
    mat3_normalize_columns(pvars->left_arm->matrix);
    refresh_moby_spatial_bounds_from_basis(&pvars->left_arm->bsphere);
    pvars->left_arm->mode_flags |= 6;
}
/* localdecomp:end func_L20_003D5FF0 */
