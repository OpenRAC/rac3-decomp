#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_00353158 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_00353158;
extern s32 func_0037E208(s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern void moby_set_state(void *, s32, s32);
extern void teleport_fade_start(void *, void *, void *, s32, s32, s32, s32, s32, u32, u32);

/* Initialises a moby at the given position: copies the position, sets its flags and ground height
 * (ground_height_below), randomises its animation blend, sets state 24 or 2 by a byte at 0x95, and
 * registers a call with colours 0x80FF40 and 0x108F10. */
void tyhrranoid_one_eyed_warp_in_us(u8 *m, Vec_00353158 *position) {
    Vec_00353158 copy;
    Vec_00353158 *dest = (Vec_00353158 *)(m + 0x10);
    copy = *position;
    *dest = copy;
    *(u16 *)(m + 0x34) &= 0xFFBC;
    *(u16 *)(m + 0x34) |= *(u16 *)(*(u8 **)(m + 0x24) + 0x44) & 0x1000;
    *(s32 *)(m + 0x98) = *(s32 *)(*(u8 **)(m + 0x24) + 0x10);
    if (m[0x43]) func_003BE4F0(m, 0, func_0037E208(0, 10), 0);
    *(f32 *)(m + 0x18) = func_003BE7F0(dest, 0, 0, 0.5f);
    if (m[0x95] == 9) moby_set_state(m, 24, -1);
    else moby_set_state(m, 2, 1);
    m[0x31] = 0;
    *(u16 *)(m + 0x34) |= 1;
    teleport_fade_start(m, m + 0x10, m + 0xF0, 0, 2, 3, 45, 45, 0x80FF40, 0x108F10);
}
/* localdecomp:end func_L01_00353158 */
