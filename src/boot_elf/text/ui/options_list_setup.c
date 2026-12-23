#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/options_list_setup.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void options_build_list();
extern void *menu_buffer(s32);
typedef struct { s32 a, b, c, d; } OptionRow;
extern OptionRow options_list_rows[];
/* --- end of declarations from other files --- */


extern void libc_sprintf();

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; f32 f18; f32 f1C; f32 f20; f32 a24[4]; f32 a34[4]; f32 a44[4]; } OptionListLayout;
extern s32 D_001D89C0;
extern s32 D_001D89C4;
extern s32 D_001D89C8;
extern s32 D_001D89CC;
extern f32 options_label_column_x;
extern f32 options_value_column_x;
extern f32 options_label_column_width;
extern char options_cell_format[];
extern s32 *list_widget_get(s32);
extern s32 list_widget_setup();
extern void list_widget_set_highlight(s32 *arg0, float float1, float float2, float float3, float float4, float float5);
extern void list_widget_set_rect(void *, f32, f32, f32, f32);
extern void list_widget_set_panel_style(void *, s32, f32, f32, f32);
extern void list_widget_set_column_alignment();
extern s32 list_widget_cell_003B6128(void *, s32, s32);
extern s32 text_get();
extern void libc_sprintf_short();
/* localdecomp:start func_003B6128 */
/* the copy of func_003B5D70 */
__asm__(".extern D_001D89C0, 4");
__asm__(".extern D_001D89C4, 4");
__asm__(".extern D_001D89C8, 4");
__asm__(".extern D_001D89CC, 4");
__asm__(".extern D_001D89D8, 4");
__asm__(".extern D_001D89DC, 4");
__asm__(".extern D_001D89E0, 4");
/* Sets up the two-column option list widget: up to six visible rows, its layout, colors and
   column alignment, and the label of each row from the `options_list_rows` table. */
void options_build_list(void) {
    OptionListLayout layout;
    s32 row_count, i, row;
    f32 c1 = 0.572f;
    f32 c2 = 0.08474667f;
    i = 0;
    D_001D89C8 = -1;
    D_001D89CC = -1;
    D_001D89C0 = -1;
    D_001D89C4 = -1;
    for (row_count = 0; options_list_rows[row_count].a > 0; row_count++);
    layout.f0 = 0x9000;
    layout.f4 = (s32)menu_buffer(4);
    layout.f8 = 0x14;
    layout.fC = row_count;
    layout.f10 = row_count < 7 ? row_count : 6;
    layout.f14 = 2;
    layout.f18 = 1.0f;
    layout.f1C = c1;
    layout.f20 = c2;
    layout.a24[0] = options_label_column_x;
    layout.a24[1] = options_value_column_x;
    layout.a24[2] = 1.0f;
    layout.a24[3] = 1.0f;
    layout.a34[0] = options_label_column_width;
    layout.a34[1] = options_value_column_x - options_label_column_x - options_label_column_width;
    layout.a34[2] = 0.0f;
    layout.a34[3] = 0.0f;
    layout.a44[0] = 0.0f;
    layout.a44[1] = 0.0f;
    layout.a44[2] = 0.0f;
    layout.a44[3] = 0.0f;
    list_widget_setup(list_widget_get(0), &layout);
    ((void (*)(void *, s32, f32, f32, f32, f32, f32))list_widget_set_highlight)(list_widget_get(0), 0, 0.500369f, 0.816536f, 0.045f, 0.0425f, 0.35f);
    list_widget_set_rect(list_widget_get(0), 0.500369f, 0.698703f, 0.816536f, 0.314706f);
    list_widget_set_panel_style(list_widget_get(0), 1, 0.033f, 0.00666f, 0.03f);
    list_widget_set_column_alignment(list_widget_get(0), 0, 1, 3);
    list_widget_set_column_alignment(list_widget_get(0), 1, 2, 3);
    for (row = 0; row < row_count; row++) {
        libc_sprintf(list_widget_cell_003B6128(list_widget_get(0), 0, i++), options_cell_format, text_get(options_list_rows[row].a));
    }
}
/* localdecomp:end func_003B6128 */

/* localdecomp:start func_003B63D0 */
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void options_refresh_values(void);
typedef struct { s32 a, b, c, d; } E_37B870_xr003B63D0;
extern E_37B870_xr003B63D0 options_list_rows_xr003B63D0[];
extern s32 language_name_text_id(void);
extern s32 list_widget_cell(void *, s32, s32);
extern s32 gui_element_set_text_by_id(s32, s32);
extern u8 options_value_texts[];
extern char options_label_format[];
extern s32 display_is_50hz_xr003B63D0[];

/* Refreshes the option list: formats the four current settings as text, writes each row's label
   and value into the list cells and sets the hint text. */
void options_refresh_values(void) {
    s32 i = 0;
    u8 *value_texts = options_value_texts;
    u8 *options = (u8 *)display_is_50hz_xr003B63D0;
    char *format = options_cell_format;
    s32 on_text_id = 0x175;
    s32 off_text_id;
    u8 *value1 = value_texts + 0x20;
    u8 *value2 = value_texts + 0x40;
    u8 *value3 = value_texts + 0x60;
    E_37B870_xr003B63D0 *row;
    u8 *value;
    void *cell;
    libc_sprintf(value_texts, format, text_get(options[0xAD] == 0 ? 0x176 : on_text_id));
    off_text_id = 0x176;
    libc_sprintf(value1, format, text_get(options[6] ? on_text_id : off_text_id));
    libc_sprintf(value2, format, text_get(*(s32 *)(options + 8) ? 0x237 : 0x236));
    ((s32 (*)())libc_sprintf)(value3, format, text_get(language_name_text_id()));
    row = options_list_rows_xr003B63D0;
    if (row->a) {
      value = value_texts;
      do {
        cell = (void *)list_widget_cell(list_widget_get(0), 0, i);
        libc_sprintf(cell, options_label_format, text_get(row->a));
        row++;
        cell = (void *)list_widget_cell(list_widget_get(0), 1, i);
        i++;
        ((s32 (*)())libc_sprintf)(cell, options_cell_format, value);
        value += 0x20;
      } while (row->a);
    }
    gui_element_set_text_by_id(0x1C0004, text_get(0x1EBD));
}
/* localdecomp:end func_003B63D0 */

extern u8 options_list_rows_003B6220[];
extern s32 *list_widget_get(s32);
extern u8 options_value_texts[];
extern u8 D_0037F810[1];
extern char options_cell_format[];
extern char options_label_format[];
extern s32 display_is_50hz_b[];
extern s32 text_get();
extern void libc_sprintf_short();
extern s32 language_name_text_id();
extern void gui_element_set_text_by_id_003B6220();
extern void *list_widget_cell_003B6220();

/* localdecomp:start func_003B6588 */
extern s32 display_is_50hz_b[];
extern void view_projection_setup();
 
/* Toggles the widescreen option and rebuilds the view projection. */
void options_toggle_widescreen(void) {
    u8 *options = (u8 *)display_is_50hz_b;
    options[0xAD] = options[0xAD] == 0;
    view_projection_setup();
}
/* localdecomp:end func_003B6588 */

/* localdecomp:start func_003B65B8 */
extern void options_reload_language_003B65B8(void);

/* Steps the text language to the next of six values (0 counts as 1) and reloads the strings. */
void options_next_language(void) {
    u8 *options = (u8 *)display_is_50hz_b;
    if (options[0xB7] == 0) {
        options[0xB7] = 1;
    }
    options[0xB7] = (options[0xB7] + 1) % 6;
    options_reload_language_003B65B8();
}
/* localdecomp:end func_003B65B8 */

extern s32 video_wide_buffer;
extern s32 progressive_confirm_seconds;
extern s32 options_screen_state;
extern u8 options_popup_text[];
extern s32 text_get();
extern void libc_sprintf_short();
extern void options_apply_display_mode(void);
extern s32 popup_open();
extern void popup_set_buttons();
extern s32 display_is_50hz_b[];
extern void options_reload_language(void);

/* localdecomp:start func_003B6608 */
extern u8 display_is_50hz[];
/* Toggles the on/off option byte at `display_is_50hz` + 6 and returns the new value. */
s32 options_toggle_subtitles(void) {
    u8 *options = &display_is_50hz[0];
    s32 enabled = options[6] == 0;
    options[6] = enabled;
    return enabled;
}
/* localdecomp:end func_003B6608 */

/* localdecomp:start func_003B6620 */
extern s32 display_is_50hz_b[];

/* Toggles the option word at `display_is_50hz` + 8, probably mono or stereo sound, and returns the new
   value. */
s32 options_toggle_sound_mode(void) {
    s32 new_value = !display_is_50hz_b[2];
    display_is_50hz_b[2] = new_value;
    return new_value;
}
/* localdecomp:end func_003B6620 */
