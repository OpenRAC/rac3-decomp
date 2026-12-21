#include "common.h"

/* localdecomp:start func_L41_0041B858 */
#include "vu0.h"
__asm__(".extern D_L41_00247748, 4");
extern s32 D_L41_00247748;
__asm__(".extern D_L41_0024774C, 4");
extern f32 D_L41_0024774C;
__asm__(".extern D_L41_00247750, 4");
extern f32 D_L41_00247750;
__asm__(".extern D_L41_00247754, 4");
extern f32 D_L41_00247754;
__asm__(".extern D_L41_00247758, 4");
extern f32 D_L41_00247758;
__asm__(".extern D_L41_0024775C, 4");
extern f32 D_L41_0024775C;
__asm__(".extern D_L41_00247760, 4");
extern f32 D_L41_00247760;
__asm__(".extern D_L41_00247764, 4");
extern f32 D_L41_00247764;
__asm__(".extern D_L41_00247768, 4");
extern f32 D_L41_00247768;
__asm__(".extern D_L41_0024776C, 4");
extern f32 D_L41_0024776C;
__asm__(".extern D_L41_00247770, 4");
extern f32 D_L41_00247770;
__asm__(".extern D_L41_00247774, 4");
extern f32 D_L41_00247774;
__asm__(".extern D_L41_00242930, 16");
extern vu0_v4 D_L41_00242930 __attribute__((section(".sdata")));
extern s32 func_L39_005BE900(vu0_v4 *, s32, f32);
extern f32 func_L39_005B4410(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L41_0041B350(vu0_v4 *, s32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L41_0041B6F0(vu0_v4 *);
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0xC0 - 0x20];
    vu0_v4 mC0;
    vu0_v4 mD0;
    vu0_v4 mE0;
} GeObj;
/* destructible_spark_burst: when the moby is on screen (sphere test 128), throws D_L41_00247748 sparks (func_L41_0041B350, then func_L41_0041B6F0) from points scattered round its position along its three axes, for a damaged machine.
 * @param moby the destructible */
void func_L41_0041B858(GeObj *moby) {
    vu0_v4 centre;
    vu0_v4 point;
    vu0_v4 offset;
    vu0_v4 step;
    s32 i;

    centre = moby->pos;
    centre.w = 5.0f;
    if (func_L39_005BE900(&centre, 0, 128.0f) == -1) {
        return;
    }
    for (i = 0; i < D_L41_00247748; i++) {
        func_0038CE20(&step, &moby->mC0, D_L41_00247768 + func_L39_005B4410(-D_L41_0024776C, D_L41_0024776C));
        vec_add_ab(&offset, &step, &D_L41_00242930);
        func_0038CE20(&step, &moby->mD0, func_L39_005B4410(-D_L41_00247770, D_L41_00247770));
        vec_add_ba(&offset, &step, &offset);
        func_0038CE20(&step, &moby->mE0, D_L41_00247764 + func_L39_005B4410(-D_L41_00247774, D_L41_00247774));
        vec_add_ba(&offset, &step, &offset);
        vec_add_ba(&point, &moby->pos, &offset);
        func_L41_0041B350(&point, 3, 16.0f, D_L41_0024774C, D_L41_00247750, D_L41_00247754, D_L41_00247758,
                          D_L41_0024775C, D_L41_00247760);
        func_L41_0041B6F0(&point);
    }
}
/* localdecomp:end func_L41_0041B858 */
