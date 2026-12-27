#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_options_screen_start.h"
#include "structs/pad.h"

/* localdecomp:start func_L39_005E4648 */
extern s32 mp_tip_box_left;
extern f32 mp_tip_box_height;
extern f32 mp_map_scroll_step;
extern f32 mp_splash_panorama_x;
extern f32 mp_splash_scroll_step;
extern f32 mp_splash_logo_left;
extern f32 mp_splash_logo_top;
__asm__(".extern D_001D8388_sda, 4");
__asm__(".extern D_001D8390_sda, 4");
__asm__(".extern D_001D8394_sda, 4");
__asm__(".extern D_001D8398_sda, 4");
__asm__(".extern D_001D839C_sda, 4");
__asm__(".extern D_001D83A0_sda, 4");
extern s32 mp_options_element_table[];
extern void particle_null_update(void);
extern void options_screen_create_elements(s32 *);
extern void gui_title_fit_by_text_id(s32, f32 *, f32 *);
extern s32 text_get(s32);
extern s32 gui_frame_build_mp(s32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void gui_element_set_size(s32, f32, f32);
extern s32 gui_slot_assign(s32, s32);
extern void mp_options_list_layout(void);
extern void gui_l01_container_create(s32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_container_add_six(s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_container_add_two(s32, s32, s32);
extern void mp_options_place_slider_knobs(void);

/* Returns the vertical position of an option screen row. */
static __inline__ f32 rowY_005E4648(s32 row_index) {
    return mp_tip_box_height + mp_map_scroll_step * row_index;
}

/* Start callback of the multiplayer options screen: creates the panel, the option list and two
   slider rows with their bars and knobs. */
void mp_options_screen_start(void) {
    f32 scale = 1.0f;
    f32 b = 0.0f;
    mp_tip_box_left = -1;
    particle_null_update();
    options_screen_create_elements(mp_options_element_table);
    gui_title_fit_by_text_id(0xCBD, &scale, &b);
    gui_frame_build_mp(0x10, b, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008, text_get(0xCBD), 0xD0006, 0xFF, 0xD0007, 0xCD5);
    gui_element_set_size(0xD0005, scale, scale);
    gui_slot_assign(0x11, 0x1E0000);
    mp_options_list_layout();
    gui_l01_container_create(0x1E0006);
    gui_outline_create(0x1E0009, 0x706EC8FF, mp_splash_panorama_x + mp_splash_logo_left, rowY_005E4648(1), 0.01953f, 0.040868f, 0.004f, 0.005f);
    gui_outline_create(0x1E0008, 0x332299DE, (mp_splash_panorama_x + mp_splash_logo_left + mp_splash_scroll_step) * 0.5f, rowY_005E4648(1), mp_splash_scroll_step - (mp_splash_panorama_x + mp_splash_logo_left), mp_splash_logo_top, 0.004f, 0.005f);
    gui_sprite_create(0x1E0007, 0x332299DE, 0, mp_splash_panorama_x + mp_splash_logo_left + 0.004f, rowY_005E4648(1), mp_splash_scroll_step - (mp_splash_panorama_x + mp_splash_logo_left) - 0.008f, mp_splash_logo_top - 0.01f);
    gui_l01_element_set_alignment(0x1E0007, 1, 3);
    gui_outline_create(0x1E000C, 0x706EC8FF, mp_splash_panorama_x + mp_splash_logo_left, rowY_005E4648(2), 0.01953f, 0.040868f, 0.004f, 0.005f);
    gui_outline_create(0x1E000B, 0x332299DE, (mp_splash_panorama_x + mp_splash_logo_left + mp_splash_scroll_step) * 0.5f, rowY_005E4648(2), mp_splash_scroll_step - (mp_splash_panorama_x + mp_splash_logo_left), mp_splash_logo_top, 0.004f, 0.005f);
    gui_sprite_create(0x1E000A, 0x332299DE, 0, mp_splash_panorama_x + mp_splash_logo_left + 0.004f, rowY_005E4648(2), mp_splash_scroll_step - (mp_splash_panorama_x + mp_splash_logo_left) - 0.008f, mp_splash_logo_top - 0.01f);
    gui_element_set_colour(0x1E0008, 0x331465B7);
    gui_element_set_colour(0x1E0007, 0x60000000);
    gui_element_set_colour(0x1E000B, 0x331465B7);
    gui_element_set_colour(0x1E000A, 0x60000000);
    gui_l01_element_set_alignment(0x1E000A, 1, 3);
    gui_container_add_six(0x1E0006, 0x1E0007, 0x1E0008, 0x1E000A, 0x1E0009, 0x1E000B, 0x1E000C);
    gui_container_add_two(0x1E0000, 0x1E0006, 0x1E000D);
    mp_options_place_slider_knobs();
}
/* localdecomp:end func_L39_005E4648 */

/* localdecomp:start func_L39_005E4A40 */
__asm__(".extern D_001D83A4_sda, 4");
extern s32 mp_splash_logo_width;
__asm__(".extern D_001D8384_sda, 4");
extern s32 mp_tip_box_width;
__asm__(".extern D_001D8380_sda, 4");
extern s32 mp_tip_box_top;
__asm__(".extern D_001D83E4_sda, 4");
extern s32 mp_weapon_grid_line_bottom;
__asm__(".extern D_001D83E8_sda, 4");
extern s32 mp_weapon_grid_line_left;
__asm__(".extern D_001D5A54_sda, 4");
extern struct Pad *mp_active_pad;
__asm__(".extern D_001D8378_sda, 4");
extern s32 mp_weapon_icon_uv_size;
extern s32 mp_video_mode_flag;
extern u8 D_002429AC;
extern u8 mp_video_mode_popup_text[];
extern u8 mp_weapon_grid_line_spacing[];
extern s32 gui_context_index(void);
extern u8 *hero_local_get(s32);
extern s32 popup_update_input(void);
extern s32 level_custom_gravity_get(void);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern s32 popup_open(s32, s32, s32, s32, s32);
extern void popup_set_buttons(s32, s32);
extern void options_apply_display_mode(void);
extern void popup_reset(void);
extern void display_position_adjust(s32, s32, s32);
extern void mp_request_slot_hold(s32, s32);
extern s32 menu_read_buttons_repeat(void);
extern s32 list_widget_get(s32);
extern void list_widget_update_mp(s32, s32);
extern s32 list_widget_selected_row(s32);
extern void mp_options_handle_buttons(void *, s32);
extern void mp_options_refresh_texts(void);
extern s32 func_L01_00432F50(void);
extern void temp_buffer_flag_clear_level(void);
extern void tyhrranoid_one_eyed_remove_quiet(void *);
extern s32 gui_empty_screen_get(void);
extern void gui_screen_set_next(s32);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2534];
    /* 0x2534 */ s32 unk_2534;
} MpOptionsScreenStartGuiContextIndex;

typedef struct {
    /* 0x000 */ u8 pad_00[0x1CC];
    /* 0x1CC */ s32 unk_1CC;
} MpOptionsScreenStartGuiContextIndexUnk2534;


/* Update callback of the multiplayer options screen: handles the video mode change with its
   timed confirmation and the screen position adjustment, otherwise runs the option list and
   sliders. */
void mp_options_screen_update(void *screen) {
    s32 list_index = 0;
    s32 buttons = 0;
    s32 context;
    s32 u1;
    s32 u2;
    s32 dir_x;
    s32 dir_y;
    s32 m;
    context = gui_context_index();
    ((MpOptionsScreenStartGuiContextIndexUnk2534 *)((MpOptionsScreenStartGuiContextIndex *)hero_local_get(gui_context_index()))->unk_2534)->unk_1CC = 2;
    switch (context) {
    case 0: list_index = 0; break;
    case 1: list_index = 1; break;
    case 2: list_index = 2; break;
    case 3: list_index = 3; break;
    default: break;
    }
    switch (mp_splash_logo_width) {
    case 1:
        if (popup_update_input() == 0) {
            switch (level_custom_gravity_get()) {
            case 1:
                mp_weapon_grid_line_left = mp_tip_box_top;
                mp_weapon_grid_line_bottom = mp_tip_box_width;
                mp_sprintf(mp_video_mode_popup_text, mp_weapon_grid_line_spacing, text_get(0x511), text_get(0x512), mp_weapon_grid_line_left, text_get(0x513));
                u1 = text_get(0x8E3);
                u2 = text_get(0x8DF);
                popup_open(0, u1, u2, (s32)mp_video_mode_popup_text, 0);
                popup_set_buttons(0x20, 0x10);
                mp_splash_logo_width = 2;
                break;
            case 2:
                mp_splash_logo_width = 0;
                break;
            }
        }
        break;
    case 2:
        mp_video_mode_flag = mp_video_mode_flag == 0;
        options_apply_display_mode();
        mp_splash_logo_width = 3;
        break;
    case 3:
        mp_sprintf(mp_video_mode_popup_text, mp_weapon_grid_line_spacing, text_get(0x511), text_get(0x512), mp_weapon_grid_line_left, text_get(0x513));
        if (popup_update_input() == 0) {
            switch (level_custom_gravity_get()) {
            case 1:
                mp_splash_logo_width = 0;
                break;
            case 2:
                mp_splash_logo_width = 4;
                break;
            }
        } else {
            if (--mp_weapon_grid_line_bottom <= 0) {
                if (--mp_weapon_grid_line_left <= 0) {
                    ((s32 (*)(void))popup_reset)();
                    mp_splash_logo_width = 4;
                }
                mp_weapon_grid_line_bottom = mp_tip_box_width;
            }
        }
        break;
    case 4:
        mp_video_mode_flag = mp_video_mode_flag == 0;
        options_apply_display_mode();
        mp_splash_logo_width = 0;
        break;
    case 5:
        if (popup_update_input() == 0) {
            mp_splash_logo_width = 0;
        } else {
            if (mp_active_pad->menu_pressed & 0x8000) dir_x = -1; else { m = mp_active_pad->menu_pressed & 0x2000; dir_x = m != 0; }
            if (mp_active_pad->menu_pressed & 0x1000) dir_y = -1; else { m = mp_active_pad->menu_pressed & 0x4000; dir_y = m != 0; }
            display_position_adjust(dir_x, dir_y, 1);
        }
        break;
    case 0:
        mp_request_slot_hold(context, 10);
        buttons = menu_read_buttons_repeat();
        list_widget_update_mp(list_widget_get(list_index), buttons);
        mp_weapon_icon_uv_size = list_widget_selected_row(list_widget_get(list_index));
        mp_options_handle_buttons(screen, buttons);
        mp_options_refresh_texts();
        mp_options_place_slider_knobs();
        break;
    }
    if (func_L01_00432F50() != 0) {
        temp_buffer_flag_clear_level();
        tyhrranoid_one_eyed_remove_quiet(screen);
        if (D_002429AC == 0) {
            gui_screen_set_next(gui_empty_screen_get());
        }
    }
}
/* localdecomp:end func_L39_005E4A40 */
