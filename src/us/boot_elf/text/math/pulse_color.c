#include "common.h"
#include "names/us/boot_elf.h"

/*
 * NTSC-U version of `color_pulse_blend` in src/boot_elf/text/math/rand_below.c: the period is
 * frames itself, not (frames * 5 + 2) / 6.
 */
/* localdecomp:start func_U_003829F8 */
/* the same code as NTSC-U frontbin's `pulse_color_us` */
extern s32 pulse_color_counters_us[2];
extern s32 pulse_color_last_frames_us[2];
extern s32 mode_frame_count_us;
extern f32 fast_cos(f32);
extern s32 colour_lerp(s32, s32, f32);
__asm__(".extern D_U_001D9D88, 16");

/*
 * Returns a color that moves between two colors with a period in frames. Each index has its own
 * counter; mode 0 goes there and back in a line, mode 1 flashes with a sharp cosine.
 */
u32 pulse_color_boot_us(u32 a, u32 b, s32 frames, s32 idx, s32 reset, s32 mode) {
    s32 *last = &pulse_color_last_frames_us[idx];
    s32 *count = &pulse_color_counters_us[idx];
    s32 n;
    s32 m;
    f32 t;

    if (*last != mode_frame_count_us) {
        *last = mode_frame_count_us;
        (*count)++;
    }
    if (reset) {
        *count = 0;
    }
    n = frames;
    switch (mode) {
    case 0:
        m = *count % (n * 2);
        if (m >= n) {
            t = 1.0f - (f32)(m - n) / (f32)n;
        } else {
            t = (f32)m / (f32)n;
        }
        break;
    case 1:
        t = fast_cos((f32)(*count % n) / (f32)n * 3.1415925f);
        t = t * t;
        t = t * t;
        break;
    default:
        t = 0.5f;
        break;
    }
    return colour_lerp(b, a, t);
}
/* localdecomp:end func_U_003829F8 */
