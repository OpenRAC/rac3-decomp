#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "vu0.h"

LINKER_REMNANT("asm/levels", func_L05_00451140);

/* localdecomp:start func_L05_00451150 */
extern void moby_anim_cut(void *, s32, s32);
extern void moby_anim_keys(u8 *);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern u8 moby_class_slots_daxx[];
extern u8 *moby_class_table[];

/* Changes a moby into another class in place: swaps its class data and collision, keeps its
   relative scale and restarts animation 0. An id of -1 does nothing. */
void moby_change_class(u8 *moby, s32 moby_class) {

    if (moby_class != -1) {
        moby_anim_cut(moby, 0, 0);
        *(f32 *)(moby + 0x2C) = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        *(s16 *)(moby + 0xAA) = moby_class;
        moby[0x22] = moby_class_slots_daxx[(s16)moby_class];
        *(u8 **)(moby + 0x24) = moby_class_table[moby[0x22]];
        *(f32 *)(moby + 0x2C) = *(f32 *)(moby + 0x2C) * *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        moby[0x61] = 0xFF;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        moby_anim_cut(moby, 0, 0);
        moby_anim_keys(moby);
        refresh_moby_spatial_bounds_from_basis(moby);
    }
}
/* localdecomp:end func_L05_00451150 */

/* localdecomp:start func_L05_00451228 */
extern void vec_scale(void *, void *, f32);
extern float angle_lerp(float a, float b, float c);

/* Interpolates a pose: the position linearly from p to r and each of the three angles the short
   way from q to s, by fraction t. */
void pose_lerp(vu0_v4 *out_position, f32 *out_angles, vu0_v4 *from_position, f32 *from_angles, f32 fraction, vu0_v4 *to_position, f32 *to_angles) {
    vu0_v4 offset;
    vec_sub_ab(&offset, to_position, from_position);
    vec_scale(&offset, &offset, fraction);
    vec_add_ba(out_position, from_position, &offset);
    out_angles[2] = angle_lerp(from_angles[2], to_angles[2], fraction);
    out_angles[1] = angle_lerp(from_angles[1], to_angles[1], fraction);
    out_angles[0] = angle_lerp(from_angles[0], to_angles[0], fraction);
}
/* localdecomp:end func_L05_00451228 */
