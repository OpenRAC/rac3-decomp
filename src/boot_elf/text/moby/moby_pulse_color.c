#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_pulse_color.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);

/* localdecomp:start func_003BDB58 */
typedef struct { u8 pad[0x78]; s32 f78; } MobyColorView;
extern s32 level_frame_counter;
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
/* Pulses a moby's color: each channel oscillates around its base value plus half its swing as a
   sine of the frame counter, and the color at +0x78 moves 6% of the way there on each call. The
   period is given in 60 Hz frames and scaled by 5/6 for PAL. */
void moby_pulse_color(MobyColorView *moby, s32 red, s32 green, s32 blue, s32 alpha, s32 red_swing, s32 green_swing, s32 blue_swing, s32 period) {
    s32 pal_period = (period * 5 + 2) / 6;
    f32 wave = fast_sin(((f32)(level_frame_counter % pal_period) / (f32)pal_period) * 2.0f * 3.1415927f + -3.1415927f);
    blue += (s32)(wave * blue_swing) + blue_swing / 2;
    green += (s32)(wave * green_swing) + green_swing / 2;
    red += (s32)(wave * red_swing) + red_swing / 2;
    moby->f78 = colour_lerp(moby->f78, (alpha << 24) | (blue << 16) | (green << 8) | red, 0.06000000238418579f);
}
/* localdecomp:end func_003BDB58 */
