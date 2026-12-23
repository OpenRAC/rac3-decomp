#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L16_003F3DF8 */
#include "vu0.h"
extern u8 *D_001E015C;
extern void moby_sounds_stop(void *, s32);
extern f32 angle_add(f32, f32);
extern void vec_to_moby_space(void *, void *, void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Keeps the moby attached to a parent moby: on its first frame it records its position and
   rotation relative to the parent, and afterwards reapplies them. */
void attached_moby_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *parent = D_001E015C + *(s32 *)pvars * 256;
    vu0_v4 offset;

    if (parent == 0) {
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x43) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        moby_sounds_stop(moby, 1);
    }
    if (moby[0x20] == 0) {
        *(f32 *)(pvars + 0x10) = angle_add(*(f32 *)(moby + 0xF0), -*(f32 *)(parent + 0xF0));
        *(f32 *)(pvars + 0x14) = angle_add(*(f32 *)(moby + 0xF4), -*(f32 *)(parent + 0xF4));
        *(f32 *)(pvars + 0x18) = angle_add(*(f32 *)(moby + 0xF8), -*(f32 *)(parent + 0xF8));
        vec_sub_ba(&offset, moby + 0x10, parent + 0x10);
        vec_to_moby_space(parent, pvars + 0x20, &offset, 0);
        moby_set_state(moby, 1, -1);
    } else {
        vec_rotate_by_matrix(&offset, pvars + 0x20, parent + 0xC0);
        vec_add_ab(moby + 0x10, &offset, parent + 0x10);
        *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(pvars + 0x10), *(f32 *)(parent + 0xF0));
        *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(pvars + 0x14), *(f32 *)(parent + 0xF4));
        *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(pvars + 0x18), *(f32 *)(parent + 0xF8));
    }
}
/* localdecomp:end func_L16_003F3DF8 */
