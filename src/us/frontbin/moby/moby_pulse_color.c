#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U counterpart of func_003BD7A0. Uses the period in 60 Hz frames. */
/* localdecomp:start func_U_003B82C0 */
typedef struct {
    u8 pad[0x78];
    s32 color;
} FrontMobyColorPulseViewUs;

extern s32 level_frame_counter_us;
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);

void front_moby_pulse_color_us(FrontMobyColorPulseViewUs *p, s32 b, s32 g, s32 r, s32 a, s32 db, s32 dg, s32 dr, s32 period) {
    f32 v = fast_sin(((f32)(level_frame_counter_us % period) / (f32)period) * 2.0f * 3.1415927f + -3.1415927f);
    r += (s32)(v * dr) + dr / 2;
    g += (s32)(v * dg) + dg / 2;
    b += (s32)(v * db) + db / 2;
    p->color = colour_lerp(p->color, (a << 24) | (r << 16) | (g << 8) | b, 0.05f);
}
/* localdecomp:end func_U_003B82C0 */
