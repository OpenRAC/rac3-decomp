#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L20_003D5FF0 */
typedef int q_003D5FF0 __attribute__((mode(TI)));
extern void moby_joint_matrix(void *, s32, void *);
extern void moby_anim_advance(void *);
extern void moby_update_bounds(void *);
extern void mat3_normalize_columns(void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);

/* Places the boss's two attached mobys (pvars +0x2F8 and +0x2FC, probably its arm weapons) on
   joints 0 and 1 and copies each joint's orientation. The second one is tilted and mirrored. */
void final_boss_place_arms(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    q_003D5FF0 joint_matrix[4];

    moby_joint_matrix(moby, 0, joint_matrix);
    *(q_003D5FF0 *)(*(u8 **)(pvars + 0x2F8) + 0x10) = joint_matrix[3];
    moby_anim_advance(*(u8 **)(pvars + 0x2F8));
    if ((*(u16 *)(*(u8 **)(pvars + 0x2F8) + 0x34) & 4) == 0) {
        moby_update_bounds(*(u8 **)(pvars + 0x2F8));
    }
    *(q_003D5FF0 *)(*(u8 **)(pvars + 0x2F8) + 0xC0) = joint_matrix[1];
    *(q_003D5FF0 *)(*(u8 **)(pvars + 0x2F8) + 0xD0) = joint_matrix[2];
    *(q_003D5FF0 *)(*(u8 **)(pvars + 0x2F8) + 0xE0) = joint_matrix[0];
    mat3_normalize_columns(*(u8 **)(pvars + 0x2F8) + 0xC0);
    refresh_moby_spatial_bounds_from_basis(*(u8 **)(pvars + 0x2F8));
    *(u16 *)(*(u8 **)(pvars + 0x2F8) + 0x34) |= 6;

    moby_joint_matrix(moby, 1, joint_matrix);
    *(q_003D5FF0 *)(*(u8 **)(pvars + 0x2FC) + 0x10) = joint_matrix[3];
    moby_anim_advance(*(u8 **)(pvars + 0x2FC));
    if ((*(u16 *)(*(u8 **)(pvars + 0x2FC) + 0x34) & 4) == 0) {
        moby_update_bounds(*(u8 **)(pvars + 0x2F8));
    }
    *(q_003D5FF0 *)(*(u8 **)(pvars + 0x2FC) + 0xC0) = joint_matrix[1];
    *(q_003D5FF0 *)(*(u8 **)(pvars + 0x2FC) + 0xD0) = joint_matrix[2];
    *(q_003D5FF0 *)(*(u8 **)(pvars + 0x2FC) + 0xE0) = joint_matrix[0];
    vec_rotate_axis(*(u8 **)(pvars + 0x2FC) + 0xC0, *(u8 **)(pvars + 0x2FC) + 0xC0, *(u8 **)(pvars + 0x2FC) + 0xD0, 0.17453292f);
    vec_rotate_axis(*(u8 **)(pvars + 0x2FC) + 0xE0, *(u8 **)(pvars + 0x2FC) + 0xE0, *(u8 **)(pvars + 0x2FC) + 0xD0, 0.17453292f);
    vec_set_length(*(u8 **)(pvars + 0x2FC) + 0xC0, *(u8 **)(pvars + 0x2FC) + 0xC0, -1.0f);
    vec_set_length(*(u8 **)(pvars + 0x2FC) + 0xD0, *(u8 **)(pvars + 0x2FC) + 0xD0, -1.0f);
    vec_set_length(*(u8 **)(pvars + 0x2FC) + 0xE0, *(u8 **)(pvars + 0x2FC) + 0xE0, -1.0f);
    mat3_normalize_columns(*(u8 **)(pvars + 0x2FC) + 0xC0);
    refresh_moby_spatial_bounds_from_basis(*(u8 **)(pvars + 0x2FC));
    *(u16 *)(*(u8 **)(pvars + 0x2FC) + 0x34) |= 6;
}
/* localdecomp:end func_L20_003D5FF0 */
