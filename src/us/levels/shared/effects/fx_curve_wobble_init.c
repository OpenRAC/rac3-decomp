#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_effects_records.h"

/*
 * NTSC-U version of `fx_curve_wobble_init` in src/levels/shared/effects/fx_warp_disc.c. Constants
 * changed from PAL to NTSC-U: 0.02 -> 0.0166667.
 */
/* localdecomp:start func_L01_0040A2D0 */
/* m2c3 */
s32 vec_random_direction_length(s32, f32, f32);               /* extern */

/* Sets up six random vectors at offsets 0x50-0xA0 of arg0 by calling `vec_random_direction_length`: two over
 * +-pi, then two from angle ranges and two from ranges in arg1, each range scaled to per-frame
 * values. */
void fx_curve_wobble_init_us(s32 curve, struct FxCurveWobbleParams *arg1) {
    vec_random_direction_length(curve + 0x50, -3.1415927f, 3.1415927f);
    vec_random_direction_length(curve + 0x60, -3.1415927f, 3.1415927f);
    vec_random_direction_length(curve + 0x70, (arg1->unk_08) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, (arg1->unk_0C) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    vec_random_direction_length(curve + 0x80, (arg1->unk_08) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, (arg1->unk_0C) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    vec_random_direction_length(curve + 0x90, (arg1->unk_10), (arg1->unk_14));
    vec_random_direction_length(curve + 0xA0, (arg1->unk_10), (arg1->unk_14));
}
/* localdecomp:end func_L01_0040A2D0 */
