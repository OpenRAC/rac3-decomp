#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_001d4bc4.h"
#include "names/variants/boot_elf/text/ui/hud_health_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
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
} T_3DBEC8;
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
extern T_3DBEC8 overlay_loading_box_layout;
extern T_3DBEC8 overlay_fade_box_layout;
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
extern char *text_get_alternate(s32);
extern s32 func_11BB58(void *, void *, s32);
extern s32 libc_strlen(void *);
extern void gui_draw_framed_message(T_3DBEC8 *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
extern s32 hud_get_texture(s32, s32);
extern void hud_draw_sprite(s32, s32, s32, s32, s32, s32);
extern unsigned long hud_texture_tex0(s32);
extern void draw_rotated_quad(f32, f32, f32, f32, f32, s32, s32, unsigned long);
extern s32 func_0011A264(void *, s32, s32);
extern void font_select(s32);
extern void front_end_idle_reset(void);
extern void libc_sprintf();
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 font_draw_centered(s32, s32, s32, void *, s32);
extern long fx_tex0(s32);
extern void text_box_draw_shadowed(T_3DBEC8 *, s32, void *, s32, long, void *);
extern void font_set_window_forward(T_3DBEC8 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void dma_close_draw_section(void);
extern f32 overlay_camera_roll_rate;
extern f32 overlay_camera_matrix[];
extern void quaternion_from_axis_sine();
extern void front_mat3_from_quat();
extern void matrix_multiply();
typedef struct { u8 pad[0x40]; s32 f40; u8 pad2[0x14]; s32 f58; } S_302D80;
extern S_302D80 overlay_dialog;
extern s32 overlay_dialog_state[];
extern s32 quick_select_close_delay;
extern s16 overlay_dialog_result[];

typedef struct { u8 pad[0xAA]; s16 xAA; } M_3DE8F0;
typedef struct { f32 f0; s16 h4; } VehicleHealthRecord;
typedef struct {
    u8 pad0[0x19E0];
    M_3DE8F0 *x19E0;
    u8 pad19E4[0x25C4 - 0x19E4];
    s32 x25C4;
    u8 pad25C8[0x25E4 - 0x25C8];
    u8 x25E4;
    u8 pad25E5[0x2850 - 0x25E5];
    s32 x2850;
} W_3DE8F0;
typedef struct { u8 pad[0x20]; u8 x20; } F_3DE8F0;
extern s32 hud_health_pulse_frames;
extern f32 hud_health_pulse_phase;
extern W_3DE8F0 hero_short[];
extern F_3DE8F0 item_owned[];
extern s32 hero_max_health[];
extern s32 hud_health_max_text[2];
extern char hud_health_max_format[];
extern VehicleHealthRecord *moby_damage_record(M_3DE8F0 *);
extern s32 colour_lerp(s32, s32, f32);
extern f32 fast_cos(f32);
extern s32 hud_digit_sprite_key(s32);
extern void cap_f32_in_place(f32 *, f32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_visible_by_id(s32, s32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 gui_element_get_bounds(s32, f32 *, f32 *, f32 *, f32 *);
extern void libc_sprintf(void *, char *, s32);
/* localdecomp:start func_003E41F8 */
__asm__(".extern D_001D9550, 4");
__asm__(".extern D_001D9558, 4");
/* Updates the health HUD: splits the bar by health over maximum (or a vehicle's health when the
   hero drives one), sets the digit glyphs and the maximum text, lays them out, and makes them
   pulse red while health is under 15%. */
void hud_health_draw(void) {
    extern VehicleHealthRecord *moby_damage_record(M_3DE8F0 *);
    extern void cap_f32_in_place(f32 *, f32);
    extern s32 gui_element_set_size_by_id(s32, f32, f32);
    extern s32 gui_element_set_position_by_id(s32, f32, f32);
    extern s32 gui_element_set_visible_by_id(s32, s32);
    extern s32 hud_digit_sprite_key(s32);
    extern s32 gui_sprite_set_sprite_by_id(s32, s32);
    extern s32 gui_element_set_flags_by_id(s32, s32, s32);
    extern void libc_sprintf(void *, char *, s32);
    extern s32 gui_element_get_bounds(s32, f32 *, f32 *, f32 *, f32 *);
    extern f32 fast_cos(f32);
    extern s32 colour_lerp(s32, s32, f32);
    extern s32 gui_element_set_colour_by_id(s32, s32);
    s32 health_points = hero_short[0].x2850;
    s32 max_health;
    s32 initial;
    s32 ones_glyph, tens_glyph, hundreds_glyph, show_hundreds, digit, digit_colour;
    f32 filled_width, filled_width_2, x0, y, x1;
    f32 start, left, row_width, health_value, max_value, first, center, pulse_level;
    if ((u8)(hero_short[0].x25E4 ^ 1) == 0) initial = 4;
    else initial = hero_max_health[0];
    max_health = initial;
    if (hero_short[0].x25C4 == 0x31 && hero_short[0].x19E0 &&
        (hero_short[0].x19E0->xAA == 0x1A17 || hero_short[0].x19E0->xAA == 0x107E)) {
        VehicleHealthRecord *damage_record = moby_damage_record(hero_short[0].x19E0);
        if (damage_record) {
            health_points = (s32)(damage_record->f0 * 100.0f / damage_record->h4);
            max_health = 100;
        }
    }
    health_value = health_points;
    max_value = max_health;
    if (item_owned[0].x20 == 0) {
        filled_width = health_value / max_value * 0.230333f;
        cap_f32_in_place(&filled_width, 0.230333f);
        gui_element_set_size_by_id(0x9000A, 0.230333f - filled_width, 0.05f);
        gui_element_set_position_by_id(0x9000A, 0.615581036f, 0.0739995018f);
        gui_element_set_size_by_id(0x9000B, filled_width, 0.05f);
        gui_element_set_position_by_id(0x9000B, 0.385248005f, 0.0739995018f);
        gui_element_set_visible_by_id(0x90008, 0);
    } else {
        filled_width_2 = health_value / max_value * 0.226833001f;
        cap_f32_in_place(&filled_width_2, 0.226833001f);
        gui_element_set_size_by_id(0x9000A, 0.226833001f - filled_width_2, 0.05f);
        gui_element_set_position_by_id(0x9000A, 0.587747991f, 0.0739995018f);
        gui_element_set_size_by_id(0x9000B, filled_width_2, 0.05f);
        gui_element_set_position_by_id(0x9000B, 0.360915005f, 0.0739995018f);
        gui_element_set_visible_by_id(0x90008, 1);
        gui_element_set_position_by_id(0x90008, 0.598917007f, 0.074000001f);
    }
    digit = health_points / 10;
    ones_glyph = hud_digit_sprite_key(health_points % 10);
    tens_glyph = hud_digit_sprite_key(digit % 10);
    digit = (health_points / 100) % 10;
    show_hundreds = digit != 0;
    hundreds_glyph = hud_digit_sprite_key(digit);
    gui_sprite_set_sprite_by_id(0x90003, ones_glyph);
    gui_sprite_set_sprite_by_id(0x90004, tens_glyph);
    gui_sprite_set_sprite_by_id(0x90005, hundreds_glyph);
    gui_element_set_flags_by_id(0x90005, 1, show_hundreds);
    start = 0.0900000036f;
    if (show_hundreds) start = 0.135000005f;
    libc_sprintf(hud_health_max_text, hud_health_max_format, max_health);
    x0 = 0.0f;
    x1 = 0.0f;
    gui_element_get_bounds(0x90006, &x0, &y, &x1, &y);
    first = x0;
    row_width = start + (x1 - first);
    center = 0.5f;
    if (item_owned[0].x20) center = 0.475f;
    left = center - row_width * 0.5f;
    if (show_hundreds) {
        gui_element_set_position_by_id(0x90005, left, 0.074000001f);
        left += 0.045f;
    }
    gui_element_set_position_by_id(0x90004, left, 0.074000001f);
    left += 0.045f;
    gui_element_set_position_by_id(0x90003, left, 0.074000001f);
    gui_element_set_position_by_id(0x90006, left + 0.045f, 0.0689999983f);
    if (health_value < max_value * 0.15f) {
        hud_health_pulse_phase += 0.0600000024f;
        if (hud_health_pulse_phase >= 2.0f) hud_health_pulse_phase -= 2.0f;
        hud_health_pulse_frames++;
    } else {
        if (hud_health_pulse_phase > 1.0f) hud_health_pulse_phase = 2.0f - hud_health_pulse_phase;
        hud_health_pulse_phase *= 0.94f;
    }
    if (hud_health_pulse_phase > 1.0f) pulse_level = 2.0f - hud_health_pulse_phase;
    else pulse_level = hud_health_pulse_phase;
    digit_colour = colour_lerp(0x8066CCFF, 0x60202080, (1.0f - fast_cos(pulse_level * 3.14159274f)) * 0.5f);
    gui_element_set_colour_by_id(0x90003, digit_colour);
    gui_element_set_colour_by_id(0x90004, digit_colour);
    gui_element_set_colour_by_id(0x90005, digit_colour);
    gui_element_set_colour_by_id(0x90006, digit_colour);
}
/* localdecomp:end func_003E41F8 */

typedef struct { u8 pad[0x28B4]; s32 a; s32 b; } HeroXpThresholds;
extern HeroXpThresholds hero;
extern s32 hero_xp[];
extern void func_00381C40();
extern s32 gui_element_set_size_by_id(s32, f32, f32);
/* localdecomp:start func_003E47F8 */
/* Sets the width of the experience bar from the hero's experience (`hero_xp` / 32) between the
   current and next thresholds. */
void hud_health_xp_bar(void) {
    s32 level_start,level_end,unused_out;
    s32 xp=hero_xp[0] >> 5;
    f32 numerator,denominator,fraction;
    level_start=hero.b;
    level_end=hero.a;
    if(!level_start) {
        unused_out=0;
        func_00381C40(&level_start,&level_end,&unused_out);
    }
    numerator=(f32)(xp-level_start);
    denominator=(f32)(level_end-level_start);
    if(denominator<=0.0f)fraction=0.0f;
    else fraction=numerator/denominator;
    gui_element_set_size_by_id(0x90007,fraction*0.1285f,0.009f);
}
/* localdecomp:end func_003E47F8 */

/* localdecomp:start func_003E48C0 */
extern u8 hero_has_nanopak[];
extern u8 story_flags[];
extern s32 gui_element_set_size_by_id(s32, f32, f32);
/* While `hero_has_nanopak` is set, sizes HUD element 0x90008 by the ratio of the bytes at `story_flags` +
   0xD3 and + 0xD4. */
void hud_health_item_meter_update(void) {
    if (hero_has_nanopak[0]) {
        u8 *counts = story_flags;
        f32 fraction = 0.0f;
        if (counts[0xD4]) fraction = (f32)counts[0xD3] / (f32)counts[0xD4];
        gui_element_set_size_by_id(0x90008, fraction * 0.0430830009f, 0.0504160002f);
    }
}
/* localdecomp:end func_003E48C0 */

/* `hud_health_create` (from rac3-uya-decomp `hud_health_xp_bar`, commit 13cf5c5), names moved to PAL
   addresses where known. Matches the PAL retail bytes with this file's own compiler flags.
   PAL differs from the US draft in three float constants: 0.13f (was 0.1335f), 0.009f
   (was 0.008f), and 0.05f (was 0.049333f, in both `gui_sprite_create` calls, where it is shared). */


/* localdecomp:start func_003E4940 */
__asm__(".extern D_001D9554, 1");
__asm__(".extern D_001D955D, 1");
__asm__(".extern D_001D955C, 1");
__asm__(".extern D_001D9760, 4");
typedef struct { s32 x0, x4, x8, xC; } S_3DF038;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } GuiElementVtable;
typedef struct { u8 pad[8]; GuiElementVtable *vt; u8 padC[0x3E]; s16 x4A; } GuiSpriteElement;

extern u8 hud_health_active;
extern u8 hud_health_layout_current;
extern u8 hud_health_layout_changed;
extern s32 gui_sprite_type_id;
extern s32 hud_health_max_text[2];
extern S_3DF038 gui_manager[];

extern void func_003E7768_003E4940(s32);
extern void fill_words(void *, s32, s32);
extern void gui_container_create(s32);
extern s32 gui_create_model(s32);
extern s32 gui_create_sprite(s32);
extern s32 gui_create_text(s32);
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
extern S_3DF038 *gui_manager_init(S_3DF038 *);
extern s32 gui_manager_current_page(S_3DF038 *);
extern GuiSpriteElement *gui_page_find_element(s32, s32);

/* Creates the health HUD: the widgets 0x90000-0x9000C with their positions, sizes, colors and
   digit glyphs, attaches them to the root widget, then fills in the current values. */
void hud_health_create(s32 show_arg) {
    S_3DF038 *manager;
    S_3DF038 *ready_manager;
    GuiSpriteElement *widget;
    GuiSpriteElement *text_widget;

    hud_health_active = 1;
    func_003E7768_003E4940(1);
    fill_words(hud_health_max_text, 0, 8);
    gui_container_create(0x90000);
    gui_create_model(0x90001);
    gui_create_model(0x90002);
    gui_create_sprite(0x90003);
    gui_create_sprite(0x90004);
    gui_create_sprite(0x90005);
    gui_create_text(0x90006);
    gui_create_sprite(0x90007);
    gui_text_create(0x9000C, text_get(0x182D), 0x8066CCFF, 0.4285f, 0.1315f, 0.6f, 0.6f);
    gui_element_set_shadow_enabled(0x9000C, 1);
    gui_sprite_create(0x90008, 0x706EC8FF, 0, 0.598917f, 0.074f, 0.043083f, 0.050416f);
    gui_element_set_alignment(0x90008, 1, 3);
    gui_sprite_set_corner_colours(0x90008, 0x601465B7, 0x6066CCFF, 0x601465B7, 0x6066CCFF);
    gui_model_set_model(0x90002, func_00392DF8(), 0x8C);
    gui_model_set_model(0x90001, func_00392DF8(), 0x8D);
    gui_element_set_position_by_id(0x90003, 0.487997f, 0.074f);
    gui_element_set_position_by_id(0x90004, 0.440497f, 0.074f);
    gui_element_set_position_by_id(0x90005, 0.39347f, 0.074f);
    gui_element_set_position_by_id(0x90006, 0.627999f, 0.069f);
    gui_element_set_shadow_offset_by_id(0x90006, 0.003f, 0.003f);
    gui_element_set_font(0x90006, 1);
    gui_element_set_position_by_id(0x90007, 0.464136f, 0.13f);
    gui_element_set_size_by_id(0x90003, 0.035f, 0.035f);
    gui_element_set_size_by_id(0x90004, 0.035f, 0.035f);
    gui_element_set_size_by_id(0x90005, 0.035f, 0.035f);
    gui_element_set_size_by_id(0x90006, 1.0f, 1.0f);
    gui_element_set_size_by_id(0x90007, 0.0f, 0.009f);
    gui_element_set_colour_by_id(0x90001, 0x331465B7);
    gui_element_set_colour_by_id(0x90002, 0x332299DE);
    gui_element_set_colour_by_id(0x90003, 0x8066CCFF);
    gui_element_set_colour_by_id(0x90004, 0x8066CCFF);
    gui_element_set_colour_by_id(0x90005, 0x8066CCFF);
    gui_element_set_colour_by_id(0x90006, 0x8066CCFF);
    gui_element_set_colour_by_id(0x90007, 0x706EC8FF);
    gui_element_set_text_by_id(0x90006, hud_health_max_text);
    gui_element_set_alignment(0x90006, 1, 1);
    gui_element_set_alignment(0x90007, 1, 3);
    gui_element_set_flags_by_id(0x90006, 0x40, 1);
    gui_element_set_flags_by_id(0x90003, 0x40, 1);
    gui_element_set_flags_by_id(0x90004, 0x40, 1);
    gui_element_set_flags_by_id(0x90005, 0x40, 1);
    gui_element_set_alignment(0x90003, 1, 3);
    gui_element_set_alignment(0x90004, 1, 3);
    gui_element_set_alignment(0x90005, 1, 3);

    gui_sprite_set_sprite_by_id(0x90003, 0xED1C);
    manager = gui_manager;
    if (manager->x4) ready_manager = manager; else ready_manager = gui_manager_init(manager);
    widget = gui_page_find_element(gui_manager_current_page(ready_manager), 0x90003);
    text_widget = (widget != 0 && widget->vt->isA(widget, gui_sprite_type_id) != 0) ? widget : 0;
    text_widget->x4A = 0;

    gui_sprite_set_sprite_by_id(0x90004, 0xED1D);
    manager = gui_manager;
    if (manager->x4) ready_manager = manager; else ready_manager = gui_manager_init(manager);
    widget = gui_page_find_element(gui_manager_current_page(ready_manager), 0x90004);
    text_widget = (widget != 0 && widget->vt->isA(widget, gui_sprite_type_id) != 0) ? widget : 0;
    text_widget->x4A = 0;

    gui_sprite_set_sprite_by_id(0x90005, 0xED1E);
    manager = gui_manager;
    if (manager->x4) ready_manager = manager; else ready_manager = gui_manager_init(manager);
    widget = gui_page_find_element(gui_manager_current_page(ready_manager), 0x90005);
    text_widget = (widget != 0 && widget->vt->isA(widget, gui_sprite_type_id) != 0) ? widget : 0;
    text_widget->x4A = 0;

    gui_sprite_create(0x9000A, 0x59000000, 0, 0.61558104f, 0.0739995f, 0.230333f, 0.05f);
    gui_element_set_alignment(0x9000A, 2, 3);
    gui_sprite_create(0x9000B, 0x59000000, 0, 0.385248f, 0.0739995f, 0.230333f, 0.05f);
    gui_element_set_alignment(0x9000B, 1, 3);
    gui_sprite_set_corner_colours(0x9000B, 0x601465B7, 0x6066CCFF, 0x601465B7, 0x6066CCFF);
    gui_container_add(0x90000, 0x90001);
    gui_container_add(0x90000, 0x90002);
    gui_container_add(0x90000, 0x9000A);
    gui_container_add(0x90000, 0x9000B);
    gui_container_add(0x90000, 0x90006);
    gui_container_add(0x90000, 0x90007);
    gui_container_add(0x90000, 0x90008);
    gui_container_add(0x90000, 0x90003);
    gui_container_add(0x90000, 0x90004);
    gui_container_add(0x90000, 0x90005);
    gui_container_add(0x90000, 0x9000C);
    gui_slot_assign(7, 0x90000);
    gui_screen_set_state(show_arg, 1);
    hud_health_draw();
    func_003E7768_003E4940(0);
    hud_health_layout_current = 0;
    hud_health_layout_changed = 1;
}
/* localdecomp:end func_003E4940 */
