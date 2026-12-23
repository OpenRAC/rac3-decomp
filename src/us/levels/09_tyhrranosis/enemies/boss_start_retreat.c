#include "common.h"
#include "names/us/levels/level_09.h"

/* NTSC-U counterpart of func_L09_003BEC20 (src/levels/09_tyhrranosis/L09_003BE910.c) */
#include "vu0.h"
extern u8 *moby_array_base_tyhrranosis_us;
extern u8 *moby_array_base_tyhrranosis_us;
extern u8 camera_transform_tyhrranosis_us[];
extern void boss_plan_route(u8 *, s32, s32, s32, s32);
extern s32 func_0037E208(s32, s32);

/* localdecomp:start func_L09_003BD3A0 */
extern u8 *moby_array_base_tyhrranosis_us;
__asm__(".extern D_L09_001E011C, 16");
extern u8 camera_transform_tyhrranosis_us[];
__asm__(".extern D_L09_001E2C00, 16");
extern void boss_plan_route(u8 *, s32, s32, s32, s32);
extern s32 func_0037E208(s32, s32);

s32 boss_start_retreat(u8 *a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    u8 *p = *(u8 **)(a0 + 0x68);
    u8 *e = moby_array_base_tyhrranosis_us + (*(s32 *)(p + 0xCD0) << 8);
    u8 *g;
    p[0xD42] &= ~1;
    boss_plan_route(a0, a1, a2, a3, a4);
    *(s16 *)(p + 0xD38) = (f32)func_0037E208(5, 10) * 60.0f;
    *(s16 *)(p + 0xD30) = (f32)func_0037E208(15, 25) * 60.0f;
    *(s16 *)(p + 0xD34) = 0;
    p[0xD40] = 1;
    g = camera_transform_tyhrranosis_us;
    if (*(u8 **)(g + 0x144) == a0)
        *(u8 **)(g + 0x144) = 0;
    if (*(u8 **)(g + 0x144) == 0) {
        *(u8 **)(g + 0x144) = e;
        *(s32 *)(g + 0x148) = 0;
    }
    return 1;
}
/* localdecomp:end func_L09_003BD3A0 */
