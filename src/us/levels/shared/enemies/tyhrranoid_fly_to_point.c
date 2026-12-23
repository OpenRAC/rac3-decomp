#include "common.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L13_003AECE0 (src/levels/shared/L13_003AEB48.c): 0.02 -> 0.0166667 */
#include "vu0.h"
extern f32 tyhrranoid_hover_bob_height_us, tyhrranoid_hover_bob_rate_us, D_L13_001DE6EC_003ACEF8;

/* localdecomp:start func_L13_003ACEF8 */
__asm__(".extern D_L13_001DE70C, 4");
__asm__(".extern D_L13_001DE710, 4");
extern f32 tyhrranoid_hover_bob_height_us;
extern f32 tyhrranoid_hover_bob_rate_us;
extern s32 walker_step_facing_point(void *);
extern f32 func_00389380(f32, f32);
extern f32 func_00388978(f32);
extern void moby_bank_with_velocity(u8 *, u8 *, f32);
extern f32 func_00388A28(f32, f32);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);

s32 tyhrranoid_fly_to_point(u8 *o) {
    u8 *p;
    s32 r;
    f32 a;
    u8 *q = o + 0xF8;

    p = *(u8 **)(o + 0x68);
    *(f32 *)(o + 0x18) = *(f32 *)(o + 0x18) - *(f32 *)(p + 0x3B4);
    r = walker_step_facing_point(o);
    a = func_00389380(*(f32 *)(p + 0x3B0), tyhrranoid_hover_bob_rate_us * 0.017453292f * 0.0166666675f);
    *(f32 *)(p + 0x3B0) = a;
    *(f32 *)(p + 0x3B4) = func_00388978(a) * tyhrranoid_hover_bob_height_us;
    *(f32 *)(o + 0x18) = *(f32 *)(o + 0x18) + *(f32 *)(p + 0x3B4);
    moby_bank_with_velocity(o, p + 0x1F0, *(f32 *)(p + 0x204));
    a = func_00388A28(*(f32 *)(p + 0x130) - *(f32 *)(o + 0x10), *(f32 *)(p + 0x134) - *(f32 *)(o + 0x14));
    angle_approach(q, p + 0x204, 0, a, *(f32 *)(p + 0x164), *(f32 *)(p + 0x168), *(f32 *)(p + 0x16C));
    return r;
}
/* localdecomp:end func_L13_003ACEF8 */
