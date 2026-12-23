#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_0040C7A0 (src/levels/shared/L01_0040C3C0.c): 0.02 -> 0.0166667 */
/* localdecomp:start func_L01_0040A2D0 */
/* m2c3 */
s32 vec_random_direction_length(s32, f32, f32);               /* extern */

/* Sets up six random vectors at offsets 0x50-0xA0 of arg0 by calling `vec_random_direction_length`: two over
 * +-pi, then two from angle ranges and two from ranges in arg1, each range scaled to per-frame
 * values. */
void fx_curve_wobble_init_us(s32 arg0, void *arg1) {
    vec_random_direction_length(arg0 + 0x50, -3.1415927f, 3.1415927f);
    vec_random_direction_length(arg0 + 0x60, -3.1415927f, 3.1415927f);
    vec_random_direction_length(arg0 + 0x70, (*(f32 *)((u8 *)(arg1) + 8)) * 0.017453292f * 0.0166666675f, (*(f32 *)((u8 *)(arg1) + 0xC)) * 0.017453292f * 0.0166666675f);
    vec_random_direction_length(arg0 + 0x80, (*(f32 *)((u8 *)(arg1) + 8)) * 0.017453292f * 0.0166666675f, (*(f32 *)((u8 *)(arg1) + 0xC)) * 0.017453292f * 0.0166666675f);
    vec_random_direction_length(arg0 + 0x90, (*(f32 *)((u8 *)(arg1) + 0x10)), (*(f32 *)((u8 *)(arg1) + 0x14)));
    vec_random_direction_length(arg0 + 0xA0, (*(f32 *)((u8 *)(arg1) + 0x10)), (*(f32 *)((u8 *)(arg1) + 0x14)));
}
/* localdecomp:end func_L01_0040A2D0 */
