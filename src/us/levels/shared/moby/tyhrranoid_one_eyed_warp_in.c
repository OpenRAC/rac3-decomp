#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_moby_records.h"
#include "vu0.h"

/* localdecomp:start func_L01_00353158 */
extern s32 rand_int_us(s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void moby_set_state(void *, s32, s32);
extern void teleport_fade_start(void *, void *, void *, s32, s32, s32, s32, s32, u32, u32);

/* Initialises a moby at the given position: copies the position, sets its flags and ground height
 * (ground_height_below), randomises its animation blend, sets state 24 or 2 by a byte at 0x95, and
 * registers a call with colours 0x80FF40 and 0x108F10. */
void tyhrranoid_one_eyed_warp_in_us(struct TyhrranoidOneEyedRecord *m, vu0_v4 *position) {
    vu0_v4 copy;
    vu0_v4 *dest = (vu0_v4 *)m->unk_10;
    copy = *position;
    *dest = copy;
    m->unk_34 &= 0xFFBC;
    m->unk_34 |= ((struct TyhrranoidOneEyedWarpInRecord *)m->unk_24)->unk_44 & 0x1000;
    m->unk_98 = ((struct TyhrranoidOneEyedWarpInRecord *)m->unk_24)->unk_10;
    if (m->unk_43) moby_anim_blend_us(m, 0, rand_int_us(0, 10), 0);
    m->ground_z = raycast_down_height_us(dest, 0, 0, 0.5f);
    if (m->unk_95 == 9) moby_set_state(m, 24, -1);
    else moby_set_state(m, 2, 1);
    m->unk_31 = 0;
    m->unk_34 |= 1;
    teleport_fade_start(m, m->unk_10, (u8 *)m + 0xF0, 0, 2, 3, 45, 45, 0x80FF40, 0x108F10);
}
/* localdecomp:end func_L01_00353158 */
