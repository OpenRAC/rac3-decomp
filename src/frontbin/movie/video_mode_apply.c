#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/video_mode_apply.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 overlay_state_get();
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/remnants", func_003E1340);

/* `video_mode_apply`: from the US C of func_003DBE20 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags. */


/* localdecomp:start func_003E1370 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 display_wide_buffer_enabled_003E1370;
__asm__(".extern D_001D5520_003E1370, 16");
extern void packet_wait_flags(s32);
extern void front_video_reset_gs_mode(void);
extern s32 display_wide_buffer_enabled[];
extern void gfx_init_buffers(s32, s32, s32, s32, s32, s32);
extern void screen_effects_init(void);
/* Sets up the display again for the current video mode: 640 pixels wide when `display_wide_buffer_enabled` is set
   (probably progressive scan), 512 otherwise. */
void video_mode_apply(void) {   /* same as `options_apply_display_mode` plus the call below */
    packet_wait_flags(1);
    front_video_reset_gs_mode();
    if (display_wide_buffer_enabled_003E1370 != 0) {
        gfx_init_buffers(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
    } else {
        gfx_init_buffers(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
    }
    screen_effects_init();
}
/* localdecomp:end func_003E1370 */

LINKER_REMNANT("asm/remnants", func_003E13E8);

/* localdecomp:start func_003E13F0 */
extern s32 front_overlay_dialog_state[];
 
/* Returns the current overlay state (the word at `overlay_state`+0x40). */
s32 overlay_state_get(void) {
    return front_overlay_dialog_state[0];
}
/* localdecomp:end func_003E13F0 */

LINKER_REMNANT("asm/remnants", func_003E1400);

typedef struct {
    s16 f0;
    u16 f2;
    s16 f4, f6, f8, fA, fC, fE;
    s16 f10;
    u16 f12;
    s16 f14, f16, f18, f1A;
} OverlayBoxLayout;
typedef struct {
    u8 pad0[0x40];
    s32 f40;
    s32 f44;
    u8 pad48[0x58 - 0x48];
    s32 f58;
    s32 f5C;
    s32 f60;
    u8 pad64[0x7C - 0x64];
    s16 f7C, f7E;
    s32 f80;
    u8 pad84[0x98 - 0x84];
} OverlayDialog;
extern OverlayDialog overlay_state;
extern OverlayBoxLayout popup_wait_box_layout;
extern OverlayBoxLayout popup_confirm_box_layout;
extern char front_popup_blank_prompt[];
extern char front_popup_empty_text[];
extern char popup_two_line_format[];
extern char popup_countdown_format[];
extern s32 frame_counter;
extern u16 front_screen_height;
extern s32 game_mode_pending;
extern s32 overlay_message_id;
extern u8 save_card_is_load;
extern u8 front_end_active;
extern u8 D_001D5BDD;
extern f32 gui_aspect_scale_x;
extern s32 gui_widescreen_enabled;
extern char *popup_confirm_label;
extern char *popup_cancel_label;
extern char *popup_body_text;
extern u8 D_001D94A8;
extern s32 confirm_text_color_start;
extern s32 confirm_text_color_end;
extern u8 gui_default_font[];
extern void fill_screen_rgba(s32, s32, s32, s32);
extern void begin_dma_section(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void text_get_alternate(s32);
extern s32 func_11BB58(void *, void *, s32);
extern s32 libc_strlen(void *);
extern void gui_draw_framed_message(OverlayBoxLayout *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
extern s32 hud_get_texture(s32, s32);
extern void hud_draw_sprite(s32, s32, s32, s32, s32, s32);
extern unsigned long hud_texture_tex0(s32);
extern void draw_rotated_quad(f32, f32, f32, f32, f32, s32, s32, unsigned long);
extern s32 func_0011A264(void *, s32, s32);
extern void font_select(s32);
extern void front_end_idle_reset(void);
extern s32 libc_sprintf();
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 font_draw_centered(s32, s32, s32, void *, s32);
extern long fx_tex0(s32);
extern void text_box_draw_shadowed(OverlayBoxLayout *, s32, void *, s32, long, void *);
extern void font_set_window_forward(OverlayBoxLayout *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void dma_close_draw_section(void);
