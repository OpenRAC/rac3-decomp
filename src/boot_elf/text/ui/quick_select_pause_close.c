#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_001d4bc4.h"
#include "names/variants/boot_elf/text/ui/quick_select_pause_close.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 quick_select_pause_active(void);
extern void quick_select_pause_start_countdown_front(void);
extern void quick_select_pause_close(void);
extern void overlay_answer_clear(void);
/* --- end of declarations from other files --- */

/* declarations of 3E15B0.c's earlier functions (tools/port_from_us.py) */
extern void packet_wait_flags(s32);
extern void front_video_reset_gs_mode(void);
extern s32 video_wide_buffer[];
extern void gfx_init_buffers(s32, s32, s32, s32, s32, s32);
extern void screen_effects_init(void);
extern s32 overlay_dialog_state[];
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
extern OverlayDialog overlay_dialog_003E17D0;
extern OverlayBoxLayout overlay_loading_box_layout;
extern OverlayBoxLayout overlay_fade_box_layout;
extern char D_001D94F0[];
extern char D_001D94F8[];
extern char overlay_card_message_format[];
extern char overlay_countdown_format[];
extern s32 frame_counter_total;
extern u16 screen_height;
extern s32 game_mode_pending;
extern s32 save_card_step;
extern u8 save_card_is_load;
extern u8 front_end_active;
extern u8 D_001D5BDD;
extern f32 gui_y_scale;
extern s32 gui_aspect_mode;
extern char *progress_box_confirm_text;
extern char *progress_box_cancel_text;
extern char *progress_box_message;
extern u8 progress_box_icon_spacers;
extern s32 overlay_prompt_color_from;
extern s32 overlay_prompt_color_to;
extern u8 default_text_font[];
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
extern f32 overlay_camera_roll_rate;
extern f32 overlay_camera_matrix[];
extern void quaternion_from_axis_sine();
extern void front_mat3_from_quat();
extern void matrix_multiply();

extern void vec3_cross(void *, void *, void *);
extern u8 quick_select_orbit_axis[];

/* localdecomp:start func_003E4178 */
typedef struct { u8 pad[0x40]; s32 f40; u8 pad2[0x14]; s32 f58; } S_302D80;
extern S_302D80 overlay_dialog;
 
/* If the overlay is the quick-select pause and at its first step, moves it to the closing step. */
void quick_select_pause_close(void) {
    S_302D80 *overlay = &overlay_dialog;
    if (overlay->f40 == 7 && overlay->f58 == 1) {
        overlay->f58 = 2;
    }
}
/* localdecomp:end func_003E4178 */

/* localdecomp:start func_003E41A8 */
extern s32 overlay_dialog_state[];
/* Returns 1 while the overlay state is 7, the quick-select pause. */
s32 quick_select_pause_active(void) {
    return overlay_dialog_state[0] == 7;
}
/* localdecomp:end func_003E41A8 */

/* localdecomp:start func_003E41C0 */
extern s32 quick_select_close_delay;
/* Sets the quick-select pause's closing countdown, `quick_select_close_delay`, to 3 frames. */
void quick_select_pause_start_countdown_front(void) {
    quick_select_close_delay = 3;
}
/* localdecomp:end func_003E41C0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E41D0);

/* localdecomp:start func_003E41D8 */
extern s16 overlay_dialog_result[];
 
/* Clears the overlay's chosen result (the halfword at `overlay_dialog` + 0x84). */
void overlay_answer_clear(void) {
    overlay_dialog_result[0] = 0;
}
/* localdecomp:end func_003E41D8 */

/* localdecomp:start func_003E41E8 */
/* Returns the HUD sprite or text id of a digit: the digit plus 0xED1C. */
void *hud_digit_sprite_key(void *digit) {
    return (u8 *)digit + 0xED1C;
}
/* localdecomp:end func_003E41E8 */
