#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/draw_screen_overlay.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/globals_render.h"



/* localdecomp:start func_L01_003EB750 */
extern struct ScreenState screen_state_l01;
extern s32 video_wide_buffer;
__asm__(".extern D_L01_001DF718, 4");
__asm__(".extern D_L01_001DF710, 4");
__asm__(".extern D_L01_001DF714, 4");
extern s32 screen_overlay_texture_id;
extern s32 screen_overlay_u_max;
extern s32 screen_overlay_v_max;
/* Draws a full-screen overlay: one texture (0x42) mirrored into the four quarters of the screen,
   then a second texture stretched over the whole of it. */
void draw_screen_overlay(void) {
    extern void gs_alpha_blend_state_add(void);
    extern void packet_set_gs_register(s32, unsigned long);
    extern unsigned long fx_tex0(s32);
    extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, unsigned long, unsigned long);
    unsigned long quarter_texture, overlay_texture;
    gs_alpha_blend_state_add();
    if (video_wide_buffer) {
        screen_overlay_texture_id = -1;
        screen_overlay_u_max = 236;
        screen_overlay_v_max = 240;
    }
    packet_set_gs_register(0x47, 0x513F1);
    packet_set_gs_register(0x42, 0x800000006AUL);
    quarter_texture = fx_tex0(0x42);
    fx_screen_rect_textured(0, 0, (s32)(screen_state_l01.width * 0.5f), (s32)(screen_state_l01.height * 0.5f), 0, 0, 255, 255, 0x647F7F7F, quarter_texture);
    fx_screen_rect_textured(screen_state_l01.width, 0, -(s32)(screen_state_l01.width * 0.5f), (s32)(screen_state_l01.height * 0.5f), 0, 0, 255, 255, 0x647F7F7F, quarter_texture);
    fx_screen_rect_textured(0, screen_state_l01.height, (s32)(screen_state_l01.width * 0.5f), -(s32)(screen_state_l01.height * 0.5f), 0, 0, 255, 255, 0x647F7F7F, quarter_texture);
    fx_screen_rect_textured(screen_state_l01.width, screen_state_l01.height, -(s32)(screen_state_l01.width * 0.5f), -(s32)(screen_state_l01.height * 0.5f), 0, 0, 255, 255, 0x647F7F7F, quarter_texture);
    packet_set_gs_register(0x42, 0x800000006AUL);
    packet_set_gs_register(0x42, 0x8000000054UL);
    overlay_texture = fx_tex0(screen_overlay_texture_id);
    fx_screen_rect_textured(0, 0, screen_state_l01.width, screen_state_l01.height, 10, 8, screen_overlay_u_max, screen_overlay_v_max, 0x7F6F6F6F, overlay_texture);
}
/* localdecomp:end func_L01_003EB750 */
