#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/effects/glow_init_mp.h"

/* localdecomp:start func_L39_0060D738 */
/* from this repo's `glow_init` (front end, same code) */
extern s32 vram_reserve(s32 *, s32);
extern void glow_build_blur_chain(void);
extern void glow_build_composite_chain(void);
__asm__(".extern D_L39_00241494, 16");
__asm__(".extern D_L39_002414A8, 16");
__asm__(".extern D_L39_002414AC, 16");
__asm__(".extern D_L39_00241474, 16");
extern s32 mp_glow_small_buffer, mp_glow_source_frame, mp_glow_capture_base, mp_glow_first_buffer;
extern s32 D_L39_00241494, D_L39_002414A8, D_L39_002414AC, screen_effect_ready_flags_mp;
extern s32 mp_draw_frame_base[];
/* Sets up the glow effect: assigns video memory addresses to its buffers, builds its two DMA
   chains and sets bit 0 of `screen_effect_ready_flags_mp`. */
void glow_init_mp(void) {
    s32 vram_next, r1, r2, r3;
    mp_glow_small_buffer = 0x3FA000;
    D_L39_00241494 = 0x3FE000;
    D_L39_002414AC = 0x400000;
    vram_next = 0x379000;
    r1 = vram_reserve(&vram_next, 0x40000);
    vram_next = 0x379000;
    mp_glow_capture_base = r1;
    r2 = vram_reserve(&vram_next, 0x40000);
    mp_glow_first_buffer = r2;
    r3 = vram_reserve(&vram_next, 0x40000);
    D_L39_002414A8 = r3;
    mp_glow_source_frame = mp_draw_frame_base[0];
    glow_build_blur_chain();
    glow_build_composite_chain();
    screen_effect_ready_flags_mp = screen_effect_ready_flags_mp | 1;
}
/* localdecomp:end func_L39_0060D738 */
