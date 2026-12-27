#include "common.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L21_003FC9A8 */
__asm__(".extern D_001D6C24, 4");
__asm__(".extern D_001D6C28, 4");

extern void obani_flicker_quad_draw(f32, f32, f32, void *, s32, s32, s32, s32, s32);
extern s32 flicker_quad_scroll_offset_near;
extern s32 flicker_quad_scroll_offset_far;

/*
 * Draws two layers of the flickering quad with different sizes, scroll speeds and brightness.
 * Ps2EeAs only uses $gp for these if it knows they are small before the use.
 */
void obani_flicker_quad_layers_draw(void) {
    f32 z_scale = 0.005f;

    obani_flicker_quad_draw(-0.0005f, z_scale, 0.1f, &flicker_quad_scroll_offset_near, 1, 5, 5, 50, 30);
    obani_flicker_quad_draw(-0.0003f, z_scale, 0.5f, &flicker_quad_scroll_offset_far, 0, 13, 8, 5, 30);
}
/* localdecomp:end func_L21_003FC9A8 */
