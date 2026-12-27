#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `map_pulse_color_update` in src/levels/shared/ui/map_explored_save_exists.c.
 * Constants changed from PAL to NTSC-U: 0.025 -> 0.03.
 */
#include "vu0.h"

/* localdecomp:start func_L01_0042BC68 */
extern f32 D_L01_001D7148_0042BC68;
extern f32 D_L01_001D714C_0042BC68;
extern s32 D_L01_001D7150_0042BC68;
__asm__(".extern D_L01_001D7148_0042BC68, 4");
__asm__(".extern D_L01_001D714C_0042BC68, 4");
__asm__(".extern D_L01_001D7150_0042BC68, 4");
extern f32 quad_ease_out(f32 f12);
extern s32 colour_lerp_us(s32, s32, f32);

/* Bounces a 0..1 phase value back and forth at a fixed step, eases it with quad_ease_out and stores
 * a colour_lerp blend between two colours. */
void map_pulse_color_update_us(void) {
    f32 d;

    D_L01_001D7148_0042BC68 += D_L01_001D714C_0042BC68 * 0.0299999993f;
    d = D_L01_001D714C_0042BC68;
    if (D_L01_001D7148_0042BC68 < 0.0f || 1.0f < D_L01_001D7148_0042BC68) {
        d = -d;
    }
    D_L01_001D714C_0042BC68 = d;
    D_L01_001D7150_0042BC68 = colour_lerp_us(0x20, 0x2020FF, quad_ease_out(D_L01_001D7148_0042BC68));
}
/* localdecomp:end func_L01_0042BC68 */
