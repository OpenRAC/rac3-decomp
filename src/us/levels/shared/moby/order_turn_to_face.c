#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00335C58 (src/levels/shared/L01_003355B8.c). */
#include "common.h"
typedef int u128_t __attribute__((mode(TI)));
extern u8 hero_us[];
extern u8 *moby_array_base_veldin_us;


/* localdecomp:start func_L01_00335630 */
extern u8 *level_cuboids_l01_us;
extern u8 *moby_array_base_veldin_us;
extern u8 hero_us[];
s32 order_turn_to_face_us(u8 *m, u8 *d, u8 *cfg, u8 *vt, s32 value)
{
    extern f32 func_00388A28(f32, f32);
    extern f32 func_00389468(f32, f32);
    if (!cfg[0x8f] && *(s32 *)(cfg + 0x64) != -1)
        *(u128_t *)(d + 0x4a0) = *(u128_t *)(level_cuboids_l01_us + (*(s32 *)(cfg + 0x64) << 7) + 0x30);
    else if (!cfg[0x8f] && *(s32 *)(cfg + 0x60) != -1)
        *(u128_t *)(d + 0x4a0) = *(u128_t *)(moby_array_base_veldin_us + (*(s32 *)(cfg + 0x60) << 8) + 0x10);
    else
        *(u128_t *)(d + 0x4a0) = *(u128_t *)(*(u8 **)(hero_us + 0x25c0) + 0x10);
    if (func_00389468(*(f32 *)(m + 0xf8),func_00388A28(*(f32 *)(d + 0x4a0)-*(f32 *)(m + 0x10),*(f32 *)(d + 0x4a4)-*(f32 *)(m + 0x14))) > 0.034906585f) {
        if (*(void (**)(u8 *, s32, s32))(vt + 0x2c))
            (*(void (**)(u8 *, s32, s32))(vt + 0x2c))(m,0,(value));
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00335630 */
