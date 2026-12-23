#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);

/* localdecomp:start func_003BDB58 */
typedef struct { u8 pad[0x78]; s32 f78; } S_003BDB58;
extern s32 D_001D9D00;
extern f32 func_0038D490(f32);
extern s32 func_0038DFB8(s32, s32, f32);
/* Pulses a moby's color: each channel oscillates around its base value plus half its swing as a
   sine of the frame counter, and the color at +0x78 moves 6% of the way there on each call. The
   period is given in 60 Hz frames and scaled by 5/6 for PAL. */
void func_003BDB58(S_003BDB58 *moby, s32 red, s32 green, s32 blue, s32 alpha, s32 red_swing, s32 green_swing, s32 blue_swing, s32 period) {
    s32 pal_period = (period * 5 + 2) / 6;
    f32 wave = func_0038D490(((f32)(D_001D9D00 % pal_period) / (f32)pal_period) * 2.0f * 3.1415927f + -3.1415927f);
    blue += (s32)(wave * blue_swing) + blue_swing / 2;
    green += (s32)(wave * green_swing) + green_swing / 2;
    red += (s32)(wave * red_swing) + red_swing / 2;
    moby->f78 = func_0038DFB8(moby->f78, (alpha << 24) | (blue << 16) | (green << 8) | red, 0.06000000238418579f);
}
/* localdecomp:end func_003BDB58 */
