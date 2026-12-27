#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/depth_blur_init_mp.h"

/* localdecomp:start func_L39_0060EBF8 */
/* from the same shape as boot_elf's `depth_blur_init` */
__asm__(".extern D_001D5DAC_sda, 4");
__asm__(".extern D_L39_002414B0, 16");
__asm__(".extern D_L39_00241474, 16");
__asm__(".extern D_001D5DA8_sda, 4");
extern s32 mp_blur_second_buffer;
extern s32 mp_blur_source_frame;
extern s32 depth_blur_second_buffer_mp;
extern s32 screen_effect_ready_flags_mp;
extern s32 mp_draw_frame_base[];
extern s32 vram_reserve(s32 *, s32);
extern void depth_blur_build_downscale(void);
extern void depth_blur_build_composite(void);

/* Sets up the depth blur: assigns its two video memory buffers, builds both DMA chains and sets
   bit 1 of `screen_effect_ready_flags_mp`. */
void depth_blur_init_mp(void) {
    s32 vram_next[4];

    vram_next[0] = 0x37C000;
    mp_blur_second_buffer = vram_reserve(vram_next, 0x40000);
    depth_blur_second_buffer_mp = vram_reserve(vram_next, 0x40000);
    mp_blur_source_frame = mp_draw_frame_base[0];
    depth_blur_build_downscale();
    depth_blur_build_composite();
    screen_effect_ready_flags_mp |= 2;
}
/* localdecomp:end func_L39_0060EBF8 */
