#include "common.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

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

/* Places the weapon moby on the boss's joint 1 with its first axis flipped, and hides it when
   the boss is hidden in sub-state 0. */
void boss_attach_weapon(u8 *boss) {
    u128_t joint_matrix[4];
    u8 *weapon = moby_array + (*(s32 *)(*(u8 **)(boss + 0x68) + 0xCD0) << 8);
    u8 *weapon_matrix;
    moby_joint_matrix(boss, 1, joint_matrix);
    *(u128_t *)(weapon + 0x10) = joint_matrix[3];
    vec_scale(joint_matrix, joint_matrix, -1.0f);
    moby_anim_advance(weapon);
    if (!(*(u16 *)(weapon + 0x34) & 4))
        moby_update_bounds(weapon);
    weapon_matrix = weapon + 0xC0;
    copy_matrix_rows3(weapon_matrix, joint_matrix);
    mat3_normalize_columns(weapon_matrix);
    refresh_moby_spatial_bounds_from_basis(weapon);
    if ((*(u16 *)(boss + 0x34) & 1) && boss[0x95] == 0)
        *(u16 *)(weapon + 0x34) |= 0x41;
    else
        *(u16 *)(weapon + 0x34) &= 0xFFBE;
    *(u16 *)(weapon + 0x34) |= 4;
}
/* localdecomp:end func_L09_003BF2F8 */
