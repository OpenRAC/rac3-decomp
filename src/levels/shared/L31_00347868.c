#include "common.h"

/* localdecomp:start func_L31_00347868 */
typedef int u128_t __attribute__((mode(TI)));

extern void func_003C2880(u8 *a0);
extern void func_L01_004AA7E8(u8 *a0, s32 a1);

/* Handles a defeated vid-comic actor: removes it if bit 1 of its motion flags is set or bit 0 is
   clear (returns 1); otherwise puts it back at its saved position, hidden and silent, and
   returns 0. */
s32 func_L31_00347868(u8 *moby, u8 *motion) {
    s32 flags = *(s32 *)(motion + 32);
    *(s32 *)(motion + 32) = flags & ~4;
    if ((flags & 2) || (motion[32] ^ 1) & 1) {
        func_003C2880(moby);
        return 1;
    }
    *(u128_t *)(moby + 16) = *(u128_t *)motion;
    *(u16 *)(moby + 52) = (*(u16 *)(moby + 52) | 0x41) & 0xEFFF;
    *(s32 *)(moby + 152) = 0;
    func_L01_004AA7E8(moby, 1);
    return 0;
}
/* localdecomp:end func_L31_00347868 */

/* localdecomp:start func_L31_003478E8 */
#include "vu0.h"

extern void func_L31_00347938(void *, void *, s32, vu0_v4 *, f32, f32, f32, f32, f32, f32, f32, s32);

/* Moves a vid-comic body under gravity z: builds the vertical axis and runs the general mover
   with the radius b as both cast length and center height. */
void func_L31_003478E8(void *moby, void *pos, s32 velocity, s32 unused, f32 gravity, f32 radius, f32 ground_speed_max, f32 air_speed_max, f32 fall_speed_max, f32 damping, f32 braking) {
    vu0_v4 axis;

    qzero(&axis);
    axis.z = gravity;
    func_L31_00347938(moby, pos, velocity, &axis, radius, ground_speed_max, air_speed_max, fall_speed_max, damping, braking, radius, 0);
}
/* localdecomp:end func_L31_003478E8 */
