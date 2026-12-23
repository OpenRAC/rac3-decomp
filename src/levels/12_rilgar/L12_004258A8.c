#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L12_004258A8 */
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C4C18(f32 *, f32);
extern s32 func_L01_003AEA58(s32, void *, void *, s32, f32);
extern s32 func_00382468(s32);
extern void func_L01_004AAC98(s32, s32, s32, s32);

/* Fires a bolt projectile from a random point near the moby: the offset is picked per axis
   between spread_min and spread_max and added to origin_offset, and the bolt flies roughly back
   against it. Half the time it plays a sound on the bolt. */
void func_L12_004258A8(u8 *moby, vu0_v4 *origin_offset, vu0_v4 *spread_min, vu0_v4 *spread_max) {
    vu0_v4 origin;
    vu0_v4 low;
    vu0_v4 high;
    vu0_v4 position;
    vu0_v4 offset;
    vu0_v4 velocity;
    s32 bolt;
    vu0_v4 *low_ptr;
    vu0_v4 *high_ptr;

    origin = *origin_offset;
    low = *spread_min;
    high = *spread_max;
    low_ptr = &low;
    high_ptr = &high;
    offset.x = func_003824E0(low_ptr->x, high_ptr->x);
    offset.y = func_003824E0(low_ptr->y, high_ptr->y);
    offset.z = func_003824E0(low_ptr->z, high_ptr->z);
    velocity = offset;
    func_0038CF68(&velocity, &velocity, -0.6f);
    func_003C4C18((f32 *)&velocity, 0.3f);
    vec_add_ba(&position, moby + 0x10, &offset);
    vec_add_ab(&position, &position, &origin);
    bolt = func_L01_003AEA58(0, &velocity, &position, 0, 0.0f);
    if (bolt != 0 && func_00382468(2) == 0) {
        func_L01_004AAC98(0, 0, bolt, 0x1F7C);
    }
}
/* localdecomp:end func_L12_004258A8 */
