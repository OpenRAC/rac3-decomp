#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_001d4bc4.h"
#include "names/variants/boot_elf/text/ui/hud_health_show_boot.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void hud_health_show(s32);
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
} S_3DBEC8;
extern S_3DBEC8 overlay_dialog_003E17D0;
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
typedef struct { u8 pad[0x40]; s32 f40; u8 pad2[0x14]; s32 f58; } OverlayDialog;
extern OverlayDialog overlay_dialog;
extern s32 overlay_dialog_state[];
extern s32 quick_select_close_delay;
extern s16 overlay_dialog_result[];
typedef struct { u8 pad[0xAA]; s16 xAA; } HudHealthMoby;
typedef struct { f32 f0; s16 h4; } VehicleHealthRecord;
typedef struct {
    u8 pad0[0x19E0];
    HudHealthMoby *x19E0;
    u8 pad19E4[0x25C4 - 0x19E4];
    s32 x25C4;
    u8 pad25C8[0x25E4 - 0x25C8];
    u8 x25E4;
    u8 pad25E5[0x2850 - 0x25E5];
    s32 x2850;
} HudHealthHero;
typedef struct { u8 pad[0x20]; u8 x20; } HudHealthItemFlags;
extern s32 hud_health_pulse_frames;
extern f32 hud_health_pulse_phase;
extern HudHealthHero hero_short[];
extern HudHealthItemFlags item_owned[];
extern s32 hero_max_health[];
extern s32 hud_health_max_text[2];
extern char hud_health_max_format[];
extern s32 moby_damage_record(HudHealthMoby *);
extern s32 colour_lerp(s32, s32, f32);
extern f32 fast_cos(f32);
extern void *hud_digit_sprite_key(s32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_visible_by_id(s32, s32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 gui_element_get_bounds(s32, f32 *, f32 *, f32 *, f32 *);
extern s32 libc_sprintf(void *, char *, s32);
typedef struct { u8 pad[0x28B4]; s32 a; s32 b; } HeroXpThresholds;
extern HeroXpThresholds hero;
extern s32 hero_xp[];
extern s32 func_00381C40();
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern u8 hero_has_nanopak[];
extern u8 story_flags[];
extern s32 gui_element_set_size_by_id(s32, f32, f32);
typedef struct { s32 x0, x4, x8, xC; } GuiManager;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } GuiElementVtable;
typedef struct { u8 pad[8]; GuiElementVtable *vt; u8 padC[0x3E]; s16 x4A; } GuiSpriteElement;
extern u8 hud_health_active;
extern u8 hud_health_layout_current;
extern u8 hud_health_layout_changed;
extern s32 gui_sprite_type_id;
extern s32 hud_health_max_text[2];
extern GuiManager gui_manager[];
extern s32 func_003E7768_003E4940(s32);
extern void fill_words(void *, s32, s32);
extern s32 gui_container_create(s32);
extern s32 text_get(s32);
extern s32 func_00392DF8(void);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_shadow_enabled(s32, s32);
extern s32 gui_element_set_alignment(s32, s32, s32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_sprite_set_corner_colours(s32, s32, s32, s32, s32);
extern s32 gui_model_set_model(s32, s32, s32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_shadow_offset_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 gui_element_set_text_by_id(s32, void *);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern void gui_screen_set_state(s32, s32);
extern void hud_health_draw(void);
extern GuiManager *gui_manager_init(GuiManager *);
extern s32 gui_manager_current_page(GuiManager *);
extern s32 gui_page_find_element(s32, s32);

/* localdecomp:start func_003E50C8 */
extern u8 hud_health_active;
extern u8 hud_health_disabled;
extern s32 hud_health_pulse_frames;
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 hud_health_screen_get(s32);
extern void hud_health_update();
/* While the health HUD's screen is up and not disabled (`hud_health_disabled`), sets its stay-on timer to
   the given number of frames, shows element 0x90000 if that is non-zero and runs one update. */
void hud_health_show(s32 frames) {
    if (hud_health_active != 0 && hud_health_disabled == 0) {
        hud_health_pulse_frames = frames;
        gui_element_set_flags_by_id(0x90000, 1, frames != 0);
        hud_health_update(hud_health_screen_get(0));
    }
}
/* localdecomp:end func_003E50C8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E5118);
