#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/options_build_list.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 text_get();
extern void libc_sprintf();
extern s32 options_screen_state;
extern void options_build_list();
extern s32 D_001D89B0;
extern u8 options_message_buffer[];
extern s32 popup_open();
extern void popup_set_buttons();
extern void options_apply_display_mode(void);
extern s32 *list_widget_get(s32);
extern void options_refresh_values(void);
extern void *menu_buffer(s32);
typedef struct { s32 a, b, c, d; } OptionRow;
extern OptionRow options_list_rows[];
extern void *menu_buffer(s32 i);

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; f32 f18; f32 f1C; f32 f20; f32 a24[4]; f32 a34[4]; f32 a44[4]; } OptionListLayout;
extern s32 D_001D89C0;
extern s32 D_001D89C4;
extern s32 D_001D89C8;
extern s32 D_001D89CC;
extern f32 options_label_column_x;
extern f32 options_value_column_x;
extern f32 D_001D89E0;
extern char options_value_format[];
extern s32 *list_widget_get(s32);
extern s32 list_widget_setup();
extern void list_widget_set_highlight(s32 *arg0, float float1, float float2, float float3, float float4, float float5);
extern void list_widget_set_rect(void *, f32, f32, f32, f32);
extern void list_widget_set_panel_style(void *, s32, f32, f32, f32);
extern void list_widget_set_column_alignment();
extern s32 list_widget_cell_003B5D70(void *, s32, s32);
extern s32 text_get();
extern void libc_sprintf();
/* localdecomp:start func_003B5D70 */
__asm__(".extern D_001D89C0, 4");
__asm__(".extern D_001D89C4, 4");
__asm__(".extern D_001D89C8, 4");
__asm__(".extern D_001D89CC, 4");
__asm__(".extern D_001D89D8, 4");
__asm__(".extern D_001D89DC, 4");
__asm__(".extern D_001D89E0, 4");
/* Sets up the options list widget: one row for each entry of the options table, at most six
   visible, with each row's label. */
void options_build_list(void) {
    OptionListLayout list_desc;
    s32 row_count, cell, row;
    f32 c1 = 0.572f;
    f32 c2 = 0.08474667f;
    cell = 0;
    D_001D89C8 = -1;
    D_001D89CC = -1;
    D_001D89C0 = -1;
    D_001D89C4 = -1;
    for (row_count = 0; options_list_rows[row_count].a > 0; row_count++);
    list_desc.f0 = 0x9000;
    list_desc.f4 = (s32)menu_buffer(4);
    list_desc.f8 = 0x14;
    list_desc.fC = row_count;
    list_desc.f10 = row_count < 7 ? row_count : 6;
    list_desc.f14 = 2;
    list_desc.f18 = 1.0f;
    list_desc.f1C = c1;
    list_desc.f20 = c2;
    list_desc.a24[0] = options_label_column_x;
    list_desc.a24[1] = options_value_column_x;
    list_desc.a24[2] = 1.0f;
    list_desc.a24[3] = 1.0f;
    list_desc.a34[0] = D_001D89E0;
    list_desc.a34[1] = options_value_column_x - options_label_column_x - D_001D89E0;
    list_desc.a34[2] = 0.0f;
    list_desc.a34[3] = 0.0f;
    list_desc.a44[0] = 0.0f;
    list_desc.a44[1] = 0.0f;
    list_desc.a44[2] = 0.0f;
    list_desc.a44[3] = 0.0f;
    list_widget_setup(list_widget_get(0), &list_desc);
    ((void (*)(void *, s32, f32, f32, f32, f32, f32))list_widget_set_highlight)(list_widget_get(0), 0, 0.500369f, 0.816536f, 0.045f, 0.0425f, 0.35f);
    list_widget_set_rect(list_widget_get(0), 0.500369f, 0.698703f, 0.816536f, 0.314706f);
    list_widget_set_panel_style(list_widget_get(0), 1, 0.033f, 0.00666f, 0.03f);
    list_widget_set_column_alignment(list_widget_get(0), 0, 1, 3);
    list_widget_set_column_alignment(list_widget_get(0), 1, 2, 3);
    for (row = 0; row < row_count; row++) {
        libc_sprintf(list_widget_cell_003B5D70(list_widget_get(0), 0, cell++), options_value_format, text_get(options_list_rows[row].a));
    }
}
/* localdecomp:end func_003B5D70 */

/* localdecomp:start func_003B6018 */
extern u8 options_value_strings[];
extern s32 game_settings_b[];
extern char options_value_format[];
extern char options_label_format[];
extern s32 language_name_text_id(void);
extern s32 list_widget_cell(void *, s32, s32);
extern s32 gui_element_set_text_by_id(s32, s32);

/* Writes the current value of each option (on/off, sound mode, language) into the list, along
   with the labels, and sets the footer text. */
void options_refresh_values(void) {
    s32 i = 0;
    u8 *values = options_value_strings;
    u8 *options = (u8 *)game_settings_b;
    char *format = options_value_format;
    s32 on_text = 0x175;
    s32 off_text;
    u8 *p1 = values + 0x20;
    u8 *p2 = values + 0x40;
    u8 *p3 = values + 0x60;
    OptionRow *entry;
    u8 *value;
    void *cell;
    libc_sprintf(values, format, text_get(options[0xAD] == 0 ? 0x176 : on_text));
    off_text = 0x176;
    libc_sprintf(p1, format, text_get(options[6] ? on_text : off_text));
    libc_sprintf(p2, format, text_get(*(s32 *)(options + 8) ? 0x237 : 0x236));
    ((s32 (*)())libc_sprintf)(p3, format, text_get(language_name_text_id()));
    entry = options_list_rows;
    if (entry->a) {
      value = values;
      do {
        cell = (void *)list_widget_cell(list_widget_get(0), 0, i);
        libc_sprintf(cell, options_label_format, text_get(entry->a));
        entry++;
        cell = (void *)list_widget_cell(list_widget_get(0), 1, i);
        i++;
        ((s32 (*)())libc_sprintf)(cell, options_value_format, value);
        value += 0x20;
      } while (entry->a);
    }
    gui_element_set_text_by_id(0x1C0004, text_get(0x1EBD));
}
/* localdecomp:end func_003B6018 */

extern u8 options_list_rows_003B0A60[];
extern s32 *list_widget_get(s32);
extern u8 options_value_strings[];
extern u8 D_0037F810[1];
extern char options_value_format[];
extern char options_label_format[];
extern s32 game_settings_b[];
extern s32 text_get();
extern void libc_sprintf();
extern void gui_element_set_text_by_id_003B0A60();
extern void *list_widget_cell_003B0A60();

/* localdecomp:start func_003B61D0 */
extern s32 game_settings_b[];
extern void view_projection_setup();
 
/* Option action: toggles the widescreen setting and recomputes the view projection. */
void options_toggle_widescreen(void) {
    u8 *options = (u8 *)game_settings_b;
    options[0xAD] = options[0xAD] == 0;
    view_projection_setup();
}
/* localdecomp:end func_003B61D0 */

/* localdecomp:start func_003B6200 */
extern void options_reload_language(void);

/* Option action: steps to the next language and reloads the text. */
void options_next_language(void) {
    u8 *options = (u8 *)game_settings_b;
    if (options[0xB7] == 0) {
        options[0xB7] = 1;
    }
    options[0xB7] = (options[0xB7] + 1) % 6;
    options_reload_language();
}
/* localdecomp:end func_003B6200 */

extern s32 display_wide_buffer_enabled;
extern s32 D_001D89B0;
extern s32 options_screen_state;
extern u8 options_message_buffer[];
extern s32 text_get();
extern void libc_sprintf();
extern void options_apply_display_mode(void);
extern s32 popup_open();
extern void popup_set_buttons();
extern s32 game_settings_b[];
extern void options_reload_language(void);

/* localdecomp:start func_003B6250 */
extern u8 game_settings[];
/* Option action: toggles subtitles. Returns the new value. */
s32 options_toggle_subtitles(void) {
    u8 *options = &game_settings[0];
    s32 enabled = options[6] == 0;
    options[6] = enabled;
    return enabled;
}
/* localdecomp:end func_003B6250 */

/* localdecomp:start func_003B6268 */
extern s32 game_settings_b[];

/* Option action: toggles the word at +8 of the options block (probably stereo/mono sound) and
   returns the new value. */
s32 options_toggle_sound_mode(void) {
    s32 value = !game_settings_b[2];
    game_settings_b[2] = value;
    return value;
}
/* localdecomp:end func_003B6268 */
