#include "common.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L09_003BF2F8 */
extern u8 *moby_array;
__asm__(".extern D_L09_001E009C, 16");
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_scale(void *, void *, f32);
extern void moby_anim_advance(void *);
extern void moby_update_bounds(void *);
extern void copy_matrix_rows3(void *, void *);
extern void mat3_normalize_columns(void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);

typedef struct {
    /* 0x000 */ u8 pad_00[0xCD0];
    /* 0xCD0 */ s32 unk_CD0;
} BossAttachWeaponVars;


/* Places the weapon moby on the boss's joint 1 with its first axis flipped, and hides it when
   the boss is hidden in sub-state 0. */
void boss_attach_weapon(struct Moby *boss) {
    vu0_q joint_matrix[4];
    struct Moby *weapon = moby_array + (((BossAttachWeaponVars *)boss->pvar)->unk_CD0 << 8);
    u8 *weapon_matrix;
    moby_joint_matrix(boss, 1, joint_matrix);
    *(vu0_q *)&weapon->position = joint_matrix[3];
    vec_scale(joint_matrix, joint_matrix, -1.0f);
    moby_anim_advance(weapon);
    if (!(weapon->mode_flags & 4))
        moby_update_bounds(weapon);
    weapon_matrix = weapon->matrix;
    copy_matrix_rows3(weapon_matrix, joint_matrix);
    mat3_normalize_columns(weapon_matrix);
    refresh_moby_spatial_bounds_from_basis(weapon);
    if ((boss->mode_flags & 1) && boss->behavior == 0)
        weapon->mode_flags |= 0x41;
    else
        weapon->mode_flags &= 0xFFBE;
    weapon->mode_flags |= 4;
}
/* localdecomp:end func_L09_003BF2F8 */
