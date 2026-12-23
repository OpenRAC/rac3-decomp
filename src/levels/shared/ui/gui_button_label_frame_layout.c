#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_button_label_frame_layout.h"

/* localdecomp:start func_L39_005EB698 */
extern s32 gui_context_index(void);
extern s32 gui_element_get_position(s32, f32 *, f32 *);
extern s32 func_L01_00517448_005EB698(s32, s32 *, s32 *);
extern s32 gui_element_set_shadow_enabled(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
extern void font_select(s32);
extern s32 font_string_width(f32, s32, s32);
typedef struct { s32 f0; s32 f4; s32 f8; } S_005EB698;
extern S_005EB698 camera_option_values[];
extern s32 camera_button_label_texts[][3];
extern f32 mp_text_screen_width;
extern s32 D_001D85F8_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001D85F8_sda, 4");

/* Lays out the frame behind button label number p: sizes it to the label's text and alignment,
   placing the panel, its inner panel and a drop shadow. Labels 2 and 3 share one frame. */
void gui_button_label_frame_layout(s32 label) {
    f32 w = 0.0f;
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 h = 0.0f;
    s32 align_x, align_y;
    s32 element_id = D_001D85F8_sda[label];
    s32 context = gui_context_index();
    f32 a, b, c, d, e, m;
    f32 t;
    f32 u;
    f32 box_width;
    a = 0.008f;
    b = 0.002404f;
    e = 0.001953f;
    m = 0.01f;
    c = 0.015624f;
    d = 0.038464f;
    if ((u32)(label - 2) < 2) {
        f32 positions[4];
        positions[0] = 0.0f; positions[1] = 0.0f; positions[2] = 0.0f; positions[3] = 0.0f;
        gui_element_get_position(0x540012, &positions[0], &positions[1]);
        gui_element_get_position(0x540016, &positions[2], &positions[3]);
        align_x = 3;
        align_y = 3;
        font_select(1);
        u = (f32)font_string_width(1.0f, camera_button_label_texts[2][camera_option_values[context].f0], -1) / mp_text_screen_width;
        t = (f32)font_string_width(1.0f, camera_button_label_texts[3][camera_option_values[context].f0], -1) / mp_text_screen_width;
        w = (t < u) ? u : t;
        element_id = 0x540012;
        d = 0.086544f;
        x = (positions[0] + positions[2]) * 0.5f;
        y = (positions[1] + positions[3]) * 0.5f - b;
        gui_element_set_shadow_enabled(0x540016, 0);
    } else {
        gui_element_get_position(element_id, &x, &y);
        func_L01_00517448_005EB698(element_id, &align_x, &align_y);
        font_select(1);
        w = (f32)font_string_width(1.0f, camera_button_label_texts[label][camera_option_values[context].f0], -1) / mp_text_screen_width;
    }
    h = d + m;
    y = y - b;
    box_width = (c + a) + w;
    switch (align_x) {
    case 1:
        x += (box_width - a - c) * 0.5f;
        break;
    case 2:
        x -= (box_width - a - c) * 0.5f;
        break;
    }
    switch (align_y) {
    case 1:
        y += h * 0.5f;
        break;
    case 2:
        y -= h * 0.5f;
        break;
    }
    gui_element_set_shadow_enabled(element_id, 0);
    gui_element_set_position(element_id + 1, x, y);
    gui_element_set_size(element_id + 1, box_width, h);
    gui_element_set_position(element_id + 2, x, y);
    gui_element_set_size(element_id + 2, box_width - 0.008f, h - 0.01f);
    gui_element_set_position(element_id + 3, x + e * 4.0f, y + b * 4.0f);
    gui_element_set_size(element_id + 3, box_width, h);
    gui_l01_element_set_alignment(element_id + 1, 3, 3);
    gui_l01_element_set_alignment(element_id + 2, 3, 3);
    gui_l01_element_set_alignment(element_id + 3, 3, 3);
}
/* localdecomp:end func_L39_005EB698 */

/* localdecomp:start func_L39_005EBAF0 */
extern s32 gui_context_index(void);
extern s32 *list_widget_get(s32);
extern s32 list_widget_selected_row(s32 *);
extern void level_sound_play_mp(s32, s32, s32);
/* an alias: func_L39_005EBDA0 below declares `hero_local_get` with its own return type */
extern u8 *hero_local_get(s32 i);
typedef struct { u8 pad[0x74]; s32 speed[4][4]; } S_005EBAF0_A;
typedef struct { s32 t[4][8]; } S_005EBAF0_B;
extern s32 camera_options_mode[] __attribute__((section(".sdata")));
extern S_005EBAF0_A mp_player_settings;
extern S_005EBAF0_B net_camera_speeds;

/* When the slider row is selected, lowers or raises the current camera mode's speed by 2 within
   0 to 100 on Left or Right, and copies it to the player slot's speed. */
void camera_options_adjust_speed(s32 buttons) {
    s32 context = 0;
    s32 player = 0;
    switch (gui_context_index()) {
    case 0: context = 0; break;
    case 1: context = 1; break;
    case 2: context = 2; break;
    case 3: context = 3; break;
    default: break;
    }
    player = gui_context_index();
    if (list_widget_selected_row(list_widget_get(context)) == 3) {
        if (buttons & 0x8000) {
            s32 speed = mp_player_settings.speed[camera_options_mode[player]][player] - 2;
            if (speed < 0) speed = 0;
            mp_player_settings.speed[camera_options_mode[player]][player] = speed;
            level_sound_play_mp(3, 0, 0);
        } else if (buttons & 0x2000) {
            s32 speed = mp_player_settings.speed[camera_options_mode[player]][player] + 2;
            mp_player_settings.speed[camera_options_mode[player]][player] = (speed > 100) ? 100 : speed;
            level_sound_play_mp(3, 0, 0);
        }
        net_camera_speeds.t[camera_options_mode[player]][*(s32 *)(hero_local_get(player) + 0x2544)] = mp_player_settings.speed[camera_options_mode[player]][player];
    }
}
/* localdecomp:end func_L39_005EBAF0 */

/* localdecomp:start func_L39_005EBCB8 */
extern s32 camera_options_mode[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00243CA4, 4");
__asm__(".extern D_L39_00243CA8, 4");
__asm__(".extern D_L39_00243CAC, 4");
extern f32 camera_slider_left_x;
extern f32 camera_slider_right_x;
extern f32 camera_slider_label_width;
extern s32 gui_context_index(void);
extern s32 gui_element_get_position(s32, f32 *, f32 *);
extern s32 gui_element_set_position(s32, f32, f32);

/* Moves the speed slider's knob (element 0x54003D) to match the current camera mode's speed. */
void camera_options_update_slider(void) {
    f32 position[2];
    s32 context;
    f32 fraction;
    f32 left_x;
    f32 k1;
    f32 k2;
    f32 z;
    context = gui_context_index();
    k1 = 0.012f;
    k2 = 0.007f;
    z = 0.0f;
    position[0] = z;
    position[1] = z;
    fraction = (f32)mp_player_settings.speed[camera_options_mode[context]][context] / 100.0f;
    gui_element_get_position(0x54003D, &position[0], &position[1]);
    left_x = camera_slider_left_x + camera_slider_label_width;
    position[0] = left_x + k2 + (camera_slider_right_x - left_x - k1) * fraction;
    gui_element_set_position(0x54003D, position[0], position[1]);
}
/* localdecomp:end func_L39_005EBCB8 */
