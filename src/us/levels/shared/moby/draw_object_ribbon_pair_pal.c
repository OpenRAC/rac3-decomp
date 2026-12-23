#include "common.h"
#include "names/us/levels/level_17.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L17_003B8B18 (src/levels/shared/L17_003B8400.c) */
/* localdecomp:start func_L17_003B6F58 */
extern f32 jagged_beam_scroll_us;
__asm__(".extern D_L17_001DE5DC, 4");
extern f32 jagged_beam_scroll_speed_us;
__asm__(".extern D_L17_001DE5E0, 4");
extern s32 D_L17_001DE5CC_003B6F58;
__asm__(".extern D_L17_001DE5CC_003B6F58, 4");
extern s32 jagged_beam_halo_alpha_us;
__asm__(".extern D_L17_001DE5D0, 4");
extern f32 jagged_beam_core_width_us;
__asm__(".extern D_L17_001DE5EC, 4");
extern f32 jagged_beam_halo_width_us;
__asm__(".extern D_L17_001DE5F0, 4");
extern f32 jagged_beam_end_extend_us;
__asm__(".extern D_L17_001DE608, 4");
extern s32 jagged_beam_second_core_alpha_us;
__asm__(".extern D_L17_001DE5F4, 4");
extern s32 jagged_beam_second_halo_alpha_us;
__asm__(".extern D_L17_001DE5F8, 4");
extern f32 D_L17_001DE5FC;
__asm__(".extern D_L17_001DE5FC, 4");
extern f32 jagged_beam_second_halo_width_us;
__asm__(".extern D_L17_001DE600, 4");
extern f32 jagged_beam_second_end_extend_us;
__asm__(".extern D_L17_001DE60C, 4");
extern u8 D_L17_002A3270_003B6F58[];
extern void jagged_beam_strip_draw(void *, s32, s32, s32, f32, f32, f32);

/* Scrolls a texture offset that wraps every 8 units, then calls `jagged_beam_strip_draw` twice with two
 * rows of a table (640 bytes per entry) and the current tuning values to draw the two layers. */
void func_L17_003B6F58(u8 *a0) {
    u8 *s = *(u8 **)(a0 + 0x68);
    f32 v = jagged_beam_scroll_us - jagged_beam_scroll_speed_us;
    jagged_beam_scroll_us = v;
    if (v <= -8.0f) {
        jagged_beam_scroll_us = v + 8.0f;
    }
    jagged_beam_strip_draw(D_L17_002A3270_003B6F58 + *(s32 *)(s + 0x38) * 640, D_L17_001DE5CC_003B6F58, jagged_beam_halo_alpha_us,
                      *(s32 *)(s + 0x2C) - 2, jagged_beam_core_width_us, jagged_beam_halo_width_us, jagged_beam_end_extend_us);
    jagged_beam_strip_draw(D_L17_002A3270_003B6F58 + 0x140 + *(s32 *)(s + 0x38) * 640, jagged_beam_second_core_alpha_us, jagged_beam_second_halo_alpha_us,
                      *(s32 *)(s + 0x2C), D_L17_001DE5FC, jagged_beam_second_halo_width_us, jagged_beam_second_end_extend_us);
}
/* localdecomp:end func_L17_003B6F58 */
