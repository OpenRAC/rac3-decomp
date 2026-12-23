#include "common.h"
#include "vu0.h"

LINKER_REMNANT("asm/levels", func_L05_00451140);

/* localdecomp:start func_L05_00451150 */
extern void func_003C3938(void *, s32, s32);
extern void func_003C29B0(u8 *);
extern void func_003C7DD8(void *);
extern u8 D_L05_001FD890[];
extern u8 *D_L05_001FCE40[];

/* Changes a moby into another class in place: swaps its class data and collision, keeps its
   relative scale and restarts animation 0. An id of -1 does nothing. */
void func_L05_00451150(u8 *moby, s32 moby_class) {

    if (moby_class != -1) {
        func_003C3938(moby, 0, 0);
        *(f32 *)(moby + 0x2C) = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        *(s16 *)(moby + 0xAA) = moby_class;
        moby[0x22] = D_L05_001FD890[(s16)moby_class];
        *(u8 **)(moby + 0x24) = D_L05_001FCE40[moby[0x22]];
        *(f32 *)(moby + 0x2C) = *(f32 *)(moby + 0x2C) * *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        moby[0x61] = 0xFF;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        func_003C3938(moby, 0, 0);
        func_003C29B0(moby);
        func_003C7DD8(moby);
    }
}
/* localdecomp:end func_L05_00451150 */

/* localdecomp:start func_L05_00451228 */
extern void func_0038CE20(void *, void *, f32);
extern float func_L05_00441508(float a, float b, float c);

/* Interpolates a pose: the position linearly from p to r and each of the three angles the short
   way from q to s, by fraction t. */
void func_L05_00451228(vu0_v4 *out_position, f32 *out_angles, vu0_v4 *from_position, f32 *from_angles, f32 fraction, vu0_v4 *to_position, f32 *to_angles) {
    vu0_v4 offset;
    vec_sub_ab(&offset, to_position, from_position);
    func_0038CE20(&offset, &offset, fraction);
    vec_add_ba(out_position, from_position, &offset);
    out_angles[2] = func_L05_00441508(from_angles[2], to_angles[2], fraction);
    out_angles[1] = func_L05_00441508(from_angles[1], to_angles[1], fraction);
    out_angles[0] = func_L05_00441508(from_angles[0], to_angles[0], fraction);
}
/* localdecomp:end func_L05_00451228 */
