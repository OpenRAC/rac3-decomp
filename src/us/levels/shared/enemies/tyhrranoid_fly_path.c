#include "common.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L13_003AEDD8 (src/levels/shared/L13_003AEB48.c): 0.02 -> 0.0166667 */
#include "vu0.h"
extern f32 tyhrranoid_hover_bob_height_us, tyhrranoid_hover_bob_rate_us, D_L13_001DE6EC_003ACFF0;
extern f32 tyhrranoid_hover_bob_height_us;
extern f32 tyhrranoid_hover_bob_rate_us;
extern f32 func_00389380(f32, f32);
extern f32 func_00388978(f32);
extern void moby_bank_with_velocity(u8 *, u8 *, f32);
extern f32 func_00388A28(f32, f32);

/* localdecomp:start func_L13_003ACFF0 */
extern s32 walker_follow_path_by_index(void *, s32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388978(f32);
extern f32 func_00388A28(f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern void moby_bank_with_velocity(u8 *, u8 *, f32);
extern f32 tyhrranoid_hover_bob_rate_us;
__asm__(".extern D_L13_001DE710, 4");
extern f32 tyhrranoid_hover_bob_height_us;
__asm__(".extern D_L13_001DE70C, 4");

s32 tyhrranoid_fly_path(u8 *obj, s32 arg1) {
    u8 *sub = *(u8 **)(obj + 0x68);
    s32 result;
    f32 a;

    *(f32 *)(obj + 0x18) -= *(f32 *)(sub + 0x3B4);
    result = walker_follow_path_by_index(obj, arg1);
    a = func_00389380(*(f32 *)(sub + 0x3B0), tyhrranoid_hover_bob_rate_us * 0.017453292f * 0.0166666675f);
    *(f32 *)(sub + 0x3B0) = a;
    *(f32 *)(sub + 0x3B4) = func_00388978(a) * tyhrranoid_hover_bob_height_us;
    *(f32 *)(obj + 0x18) += *(f32 *)(sub + 0x3B4);
    moby_bank_with_velocity(obj, sub + 0x1F0, *(f32 *)(sub + 0x204));
    walker_turn_towards(obj, func_00388A28(*(f32 *)(sub + 0x130) - *(f32 *)(obj + 0x10), *(f32 *)(sub + 0x134) - *(f32 *)(obj + 0x14)));
    return result;
}
/* localdecomp:end func_L13_003ACFF0 */
