#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/depth_blur_build_downscale.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void screen_effects_init(void);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

extern s32 front_screen_effect_width_003D8FC0;
extern s32 front_screen_effect_height_003D8FC0;
extern s32 front_depth_blur_buffer_003D8FC0;
extern s32 front_depth_blur_source_buffer_003D8FC0;
extern s32 front_depth_blur_temp_buffer_003D8FC0;
extern s32 front_depth_blur_downsample_packet_size_003D8FC0;
extern u8 front_depth_blur_downsample_packet_003D8FC0[];
/* localdecomp:start func_003D8FC0 */
__asm__(".extern D_001D5634_003D8FC0_003D8FC0, 4");
extern s32 front_screen_effect_width_003D8FC0_003D8FC0;
extern s32 front_screen_effect_height_003D8FC0_003D8FC0;
extern s32 front_depth_blur_buffer_003D8FC0_003D8FC0;
extern s32 front_depth_blur_source_buffer_003D8FC0_003D8FC0;
extern s32 front_depth_blur_temp_buffer_003D8FC0_003D8FC0;
extern s32 front_depth_blur_downsample_packet_size_003D8FC0_003D8FC0;
extern u8 front_depth_blur_downsample_packet_003D8FC0_003D8FC0[];
extern void copy_buffer_scaled(u8 **, s32, s32, s32, s32, s32, s32);
extern void blur_buffer_256();
/* Builds a DMA chain at `front_depth_blur_downsample_packet` that shrinks the screen into a 256 by 256 buffer and blurs it
   twice; its length goes to `front_depth_blur_downsample_packet_size`. */
void depth_blur_build_downscale(void) {
    u8 *out;
    unsigned long *chain = (unsigned long *)front_depth_blur_downsample_packet_003D8FC0_003D8FC0;
    chain[0] = 0x5000000000000001UL;
    chain[1] = 0xEEEEEEEEEEEEEEEEUL;
    chain[2] = 0;
    chain[3] = 0x3F;
    chain[4] = 0xA0000000A0UL;
    chain[5] = 0x19;
    chain[6] = 0x100000000UL;
    chain[7] = 0x4F;
    chain[8] = 0x60;
    chain[9] = 0x15;
    chain[10] = 5;
    chain[11] = 9;
    out = front_depth_blur_downsample_packet_003D8FC0_003D8FC0 + 0x60;
    copy_buffer_scaled(&out, front_depth_blur_source_buffer_003D8FC0_003D8FC0, front_screen_effect_width_003D8FC0_003D8FC0, front_screen_effect_height_003D8FC0_003D8FC0, front_depth_blur_buffer_003D8FC0_003D8FC0, 0x100, 0x100);
    blur_buffer_256(&out, front_depth_blur_buffer_003D8FC0_003D8FC0, front_depth_blur_temp_buffer_003D8FC0_003D8FC0);
    blur_buffer_256(&out, front_depth_blur_buffer_003D8FC0_003D8FC0, front_depth_blur_temp_buffer_003D8FC0_003D8FC0);
    front_depth_blur_downsample_packet_size_003D8FC0_003D8FC0 = out - front_depth_blur_downsample_packet_003D8FC0_003D8FC0;
}
/* localdecomp:end func_003D8FC0 */

/* localdecomp:start func_003D9100 */
extern s32 front_screen_effect_width_003D9100;
__asm__(".extern D_001D5600_003D9100, 16");
extern s32 front_screen_effect_height_003D9100;
__asm__(".extern D_001D5604_003D9100, 16");
extern s32 front_depth_blur_buffer_003D9100;
__asm__(".extern D_001D5628_003D9100, 16");
extern s32 front_depth_blur_composite_packet_size_003D9100;
__asm__(".extern D_001D55FC_003D9100, 16");
extern u8 front_depth_blur_composite_packet[];
extern s32 front_emit_invert_depth();
extern s32 front_emit_depth_to_alpha();
extern s32 emit_depth_rectangle();
extern void draw_buffer_to_screen(u8 **, s32, s32, s32, s32, s32, s32);
/* Builds a DMA chain at `front_depth_blur_composite_packet` that probably marks distant pixels in the screen's alpha
   using the depth buffer, then draws the blurred copy over them by that alpha; its length goes
   to `front_depth_blur_composite_packet_size`. */
void depth_blur_build_composite(void) {
    u8 *out;
    out = front_depth_blur_composite_packet;
    front_emit_invert_depth(&out, front_screen_effect_width_003D9100, front_screen_effect_height_003D9100, front_screen_effect_width_003D9100 >> 6, 0, 0, (front_screen_effect_width_003D9100 + 1) << 4, (front_screen_effect_height_003D9100 + 1) << 4);
    front_emit_depth_to_alpha(&out, 1);
    emit_depth_rectangle(&out, front_screen_effect_width_003D9100, front_screen_effect_height_003D9100, front_screen_effect_width_003D9100 >> 6, 0, 0, (front_screen_effect_width_003D9100 + 1) << 4, (front_screen_effect_height_003D9100 + 1) << 4, 0xFF82FF);
    draw_buffer_to_screen(&out, front_depth_blur_buffer_003D9100, 0x100, 0x100, 0, 1, 0x80);
    front_depth_blur_composite_packet_size_003D9100 = (s32)out - (s32)front_depth_blur_composite_packet;
}
/* localdecomp:end func_003D9100 */

extern void depth_blur_build_downscale(void);
extern s32 front_depth_blur_temp_buffer;
extern s32 front_depth_blur_source_buffer;
extern s32 front_depth_blur_buffer;
extern s32 gs_frame_buffer_address[];
extern s32 front_screen_effect_ready_flags;
/* localdecomp:start func_003D91F0 */
__asm__(".extern D_001D5634_003D91F0, 4");
__asm__(".extern D_001D5630_003D91F0, 4");
extern s32 vram_reserve();
extern void depth_blur_build_downscale_003D91F0(void);
extern void depth_blur_build_composite_003D91F0(void);
extern s32 front_depth_blur_temp_buffer_003D91F0;
extern s32 front_depth_blur_source_buffer_003D91F0;
extern s32 front_depth_blur_buffer_003D91F0;
extern s32 gs_frame_buffer_address_003D91F0[];
extern s32 front_screen_effect_ready_flags_003D91F0;
/* Sets up the depth blur: assigns two VRAM buffers, builds both DMA chains and sets bit 1 of
   `front_screen_effect_ready_flags`. */
void depth_blur_init(void) {
    s32 vram_next[4];
    vram_next[0] = 0x37C000;
    front_depth_blur_temp_buffer_003D91F0 = vram_reserve(vram_next, 0x40000);
    front_depth_blur_buffer_003D91F0 = vram_reserve(vram_next, 0x40000);
    front_depth_blur_source_buffer_003D91F0 = gs_frame_buffer_address_003D91F0[0];
    depth_blur_build_downscale_003D91F0();
    depth_blur_build_composite_003D91F0();
    front_screen_effect_ready_flags_003D91F0 |= 2;
}
/* localdecomp:end func_003D91F0 */

/* localdecomp:start func_003D9260 */
/* PAL candidate for `depth_blur_draw` (frontbin).
 *
 * Retail reaches `front_depth_blur_downsample_packet_size`, `front_depth_blur_composite_packet_size` and `front_dma_cursor` through lui/lo, not
 * through $gp: the .extern size hints tell the assembler the globals are not
 * small data, so it expands the $gp access into lui + lw (or lui $at + sw).
 * The last store of the pointer is the one retail reaches through $gp (it
 * sits in the delay slot of the jr), so it uses a second name for the same
 * address, without a size hint.
 */

extern u32 *front_dma_cursor;
__asm__(".extern D_001DA050, 16");
extern u32 *front_dma_cursor_003D9260;
extern s32 front_depth_blur_downsample_packet_size;
__asm__(".extern D_001D55F8, 16");
extern s32 front_depth_blur_composite_packet_size;
__asm__(".extern D_001D55FC, 16");
extern u8 front_depth_blur_downsample_packet[];
extern u8 front_depth_blur_composite_packet[];

/* Appends references to the two depth blur chains to the frame's DMA chain. */
void depth_blur_draw(void) {
    front_dma_cursor[0] = (front_depth_blur_downsample_packet_size >> 4) | 0x30000000;
    front_dma_cursor[1] = (u32)front_depth_blur_downsample_packet;
    front_dma_cursor[2] = 0;
    front_dma_cursor[3] = (front_depth_blur_downsample_packet_size >> 4) | 0x50000000;
    front_dma_cursor += 4;
    front_dma_cursor[0] = (front_depth_blur_composite_packet_size >> 4) | 0x30000000;
    front_dma_cursor[1] = (u32)front_depth_blur_composite_packet;
    front_dma_cursor[2] = 0;
    front_dma_cursor[3] = (front_depth_blur_composite_packet_size >> 4) | 0x50000000;
    front_dma_cursor_003D9260 = front_dma_cursor + 4;
}
/* localdecomp:end func_003D9260 */

/* `screen_effects_init`: from the US C of func_003D3DC8 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags. */


/* localdecomp:start func_003D9338 */
extern s32 front_screen_effect_height_003D9338;
__asm__(".extern D_001D5604_003D9338, 16");
typedef struct { u8 pad[0x150]; s16 h150; s16 h152; } ScreenSizeRecord;
extern ScreenSizeRecord front_display_settings;
extern s32 front_screen_effect_height;
extern s32 front_screen_effect_width;
extern void glow_init();
extern void depth_blur_init();
/* Takes the screen width and height from `front_display_settings` and sets up the glow and depth blur effects
   for that size. */
void screen_effects_init(void) {
    ScreenSizeRecord *screen = &front_display_settings;
    front_screen_effect_width = screen->h150;
    /* retail reaches 0x001D5604 with lui $at + sw (not through $gp): with the
       default assembler no single declaration gives that mixed access, so the
       store goes through an alias declared sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs did). */
    front_screen_effect_height_003D9338 = screen->h152;
    glow_init();
    depth_blur_init();
}
/* localdecomp:end func_003D9338 */
