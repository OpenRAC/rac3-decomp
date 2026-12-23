#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_003D7220 */
extern void func_0037E2F0(vu0_v4 *, f32, f32);
extern f32 func_0037E250(f32, f32);
extern void func_003886E8(vu0_v4 *, vu0_v4 *, f32);
extern s32 func_0037E208(s32, s32);
extern void func_L01_0046E4D8(vu0_v4 *, vu0_v4 *, s32);
extern f32 D_001DF518_sda;
extern s32 D_001DF514_sda;
extern s32 D_001DF510_sda;
__asm__(".extern D_001DF518_sda, 4");
__asm__(".extern D_001DF514_sda, 4");
__asm__(".extern D_001DF510_sda, 4");

void func_L01_003D7220(vu0_v4 *obj) {
    vu0_v4 pos;
    vu0_v4 vel;

    func_0037E2F0(&pos, 0.25f, 0.75f);
    vec_add_ab(&pos, &pos, obj);
    vec_sub_ba(&vel, &pos, obj);
    func_003886E8(&vel, &vel, func_0037E250(2.0f, 3.0f) * 0.0166666675f);
    vel.z += D_001DF518_sda;
    func_L01_0046E4D8(&pos, &vel, func_0037E208(D_001DF514_sda, D_001DF510_sda));
}
/* localdecomp:end func_L01_003D7220 */
