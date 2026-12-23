#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/options_menu_apply.h"

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0xB2 - 0x36];
    s16 fB2;
    u8 padB4[0x100 - 0xB4];
} Type_004A3A90;

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x4B90 - 0x4958];
    u8 f4B90[1];
    u8 pad2[0x6D28 - 0x4B91];
    u8 fX[1];
} MenuDiscTableView;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 pad[3];
} Ent_0049AB20;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 f14;
    u8 pad[3];
} S_2EC7A8;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;
typedef struct {
    s32 v[12][3];
} OptionsButtonLabels;
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    u8 x14;
    u8 pad[3];
} UnlockMenuRow;
typedef struct {
    s32 offset;
    s32 data;
    u16 size;
    s16 kind;
    s16 arg1;
    s16 arg0;
} GuiLayoutEntry;
typedef struct {
    s32 count;
    GuiLayoutEntry entries[1];
} GuiLayoutTable;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 fC;
    u8 pad[11];
} S_2EC760_0049E648;

/* localdecomp:start func_L01_0049FBC8 */
typedef struct {
    u8 pad0[0x14];
    s32 a[3][4];
    s32 b[3][4];
    s32 c[3][4];
} OptionsCameraSettings;

extern s32 *list_widget_get(s32);
extern s32 list_widget_selected_row(s32 *);
extern s32 level_sound_play(s32, s32, s32);
extern void options_menu_load_0049FBC8(void);
extern u8 hero_body_kind[];
extern s32 options_rows_0049FBC8[][4][3];
extern s32 D_L01_001E0CD0_0049FBC8[2];
extern s32 D_L01_001D9570_0049FBC8;
__asm__(".extern D_L01_001D9570_0049FBC8, 4");
extern OptionsCameraSettings display_is_50hz;
extern s32 camera_invert_v_options[][8];
extern s32 camera_invert_h_options[][8];
extern s32 camera_speed_options[][8];

/* Changes the selected options row: steps its value forward, wrapping within its range (not for
   row 3, nor row 0 while `hero_body_kind` is 1), then writes all values back to the settings (camera
   setting, camera invert and speed, and the two other toggles). */
void options_menu_apply(void) {
    s32 i;
    s32 row;
    s32 view_setting;

    i = 0;
    row = list_widget_selected_row(list_widget_get(0));
    level_sound_play(3, 0, 0);
    if ((hero_body_kind[0] != 1 || row != 0) && row != 3) {
        options_rows_0049FBC8[row][0][0]++;
        if (options_rows_0049FBC8[row][0][2] < options_rows_0049FBC8[row][0][0]) {
            options_rows_0049FBC8[row][0][0] = options_rows_0049FBC8[row][0][1];
        }
    }
    /* Rows store {value, first value, last value}; control scheme values 1 and 2 map to camera
       settings 2 and 1. */
    switch (options_rows_0049FBC8[0][i][0]) {
    case 0:
        D_L01_001E0CD0_0049FBC8[i] = 0;
        break;
    case 1:
        D_L01_001E0CD0_0049FBC8[i] = 2;
        break;
    case 2:
        D_L01_001E0CD0_0049FBC8[i] = 1;
        break;
    }
    if (row == 0) {
        options_menu_load_0049FBC8();
    }
    view_setting = D_L01_001E0CD0_0049FBC8[i];
    display_is_50hz.a[view_setting][i] = options_rows_0049FBC8[1][i][0];
    display_is_50hz.b[view_setting][i] = options_rows_0049FBC8[2][i][0];
    ((u8 *)&display_is_50hz)[D_L01_001D9570_0049FBC8 + 0xAE] = options_rows_0049FBC8[4][i][0];
    ((u8 *)&display_is_50hz)[0xB6] = options_rows_0049FBC8[5][i][0];
    camera_invert_v_options[view_setting][0] = display_is_50hz.a[view_setting][i];
    camera_invert_h_options[view_setting][0] = display_is_50hz.b[view_setting][i];
    camera_speed_options[view_setting][0] = display_is_50hz.c[view_setting][i];
}
/* localdecomp:end func_L01_0049FBC8 */

/* localdecomp:start func_L01_0049FDF0 */
typedef struct { s32 buffer_size; s32 cell_buffer; s32 parent_id; s32 row_count; s32 visible_rows; s32 column_count; f32 text_scale; f32 top_y; f32 row_spacing; f32 column_x[4]; f32 a34[4]; f32 a44[4]; } OptionsListDesc;
extern f32 options_list_top_y;
extern f32 options_list_row_spacing;
extern f32 options_list_name_x;
extern f32 options_list_value_x;
extern f32 options_list_name_width;
__asm__(".extern D_L01_001D9578, 4");
__asm__(".extern D_L01_001D957C, 4");
__asm__(".extern D_L01_001D9580, 4");
__asm__(".extern D_L01_001D9584, 4");
__asm__(".extern D_L01_001D9588, 4");
extern char D_L01_001D9638[];
extern char D_L01_001D9640[];
extern char D_L01_001D9648[];
extern u8 hero_body_kind[];
extern s32 pause_menu_list_buffer_size(void);
extern s32 save_screen_text_buffer(s32);
extern s32 *list_widget_get(s32);
extern s32 list_widget_setup();
extern void list_widget_set_highlight(void *, f32, f32, f32, f32, f32, s32);
extern void list_widget_set_rect(void *, f32, f32, f32, f32);
extern void list_widget_set_panel_style(void *, s32, f32, f32, f32);
extern void list_widget_set_column_alignment();
extern void list_widget_set_column_font(void *, s32, s32);
extern void list_widget_set_row_state(void *, s32, s32);
extern s32 list_widget_cell(void *, s32, s32);
extern s32 text_get(s32);
extern void libc_sprintf_short();

/* Creates the options list widget: six rows in two columns, with option names in the first
   column and initial values in the second. */
void options_menu_list_create(void) {
    OptionsListDesc desc;
    desc.buffer_size = pause_menu_list_buffer_size();
    desc.cell_buffer = save_screen_text_buffer(1);
    desc.parent_id = 0x14;
    desc.row_count = 6;
    desc.visible_rows = 6;
    desc.column_count = 2;
    desc.text_scale = 1.0f;
    desc.top_y = options_list_top_y;
    desc.row_spacing = options_list_row_spacing;
    desc.column_x[0] = options_list_name_x;
    desc.column_x[1] = options_list_value_x;
    desc.column_x[2] = 1.0f;
    desc.column_x[3] = 1.0f;
    desc.a34[0] = options_list_name_width;
    desc.a34[1] = options_list_value_x - options_list_name_x - options_list_name_width;
    desc.a34[2] = 0.0f;
    desc.a34[3] = 0.0f;
    desc.a44[0] = 0.0f;
    desc.a44[1] = 0.0f;
    desc.a44[2] = 0.0f;
    desc.a44[3] = 0.0f;
    list_widget_setup(list_widget_get(0), &desc);
    list_widget_set_highlight(list_widget_get(0), 0.5f, 0.815505981f, 0.0450000018f, 0.0425000004f, 0.349999994f, 0);
    list_widget_set_panel_style(list_widget_get(0), 1, 0.023f, 0.00665999996f, 0.0299999993f);
    list_widget_set_rect(list_widget_get(0), 0.5f, 0.712166011f, 0.815505981f, 0.292499006f);
    list_widget_set_column_alignment(list_widget_get(0), 0, 1, 3);
    list_widget_set_column_alignment(list_widget_get(0), 1, 2, 3);
    list_widget_set_column_font(list_widget_get(0), 0, 1);
    list_widget_set_column_font(list_widget_get(0), 1, 1);
    if (hero_body_kind[0] == 1) {
        list_widget_set_row_state(list_widget_get(0), 0, 1);
    } else {
        list_widget_set_row_state(list_widget_get(0), 0, 0);
    }
    libc_sprintf_short(list_widget_cell(list_widget_get(0), 0, 0), D_L01_001D9638, text_get(0x15E3));
    libc_sprintf_short(list_widget_cell(list_widget_get(0), 0, 1), D_L01_001D9640, text_get(0x191));
    libc_sprintf_short(list_widget_cell(list_widget_get(0), 0, 2), D_L01_001D9640, text_get(0x190));
    libc_sprintf_short(list_widget_cell(list_widget_get(0), 0, 3), D_L01_001D9640, text_get(0x23C));
    libc_sprintf_short(list_widget_cell(list_widget_get(0), 0, 4), D_L01_001D9640, text_get(0x18F));
    libc_sprintf_short(list_widget_cell(list_widget_get(0), 0, 5), D_L01_001D9638, text_get(0x507));
    libc_sprintf_short(list_widget_cell(list_widget_get(0), 1, 0), D_L01_001D9638, text_get(0x1359));
    libc_sprintf_short(list_widget_cell(list_widget_get(0), 1, 1), D_L01_001D9638, text_get(0x192));
    libc_sprintf_short(list_widget_cell(list_widget_get(0), 1, 2), D_L01_001D9638, text_get(0x192));
    libc_sprintf_short(list_widget_cell(list_widget_get(0), 1, 3), D_L01_001D9648);
    libc_sprintf_short(list_widget_cell(list_widget_get(0), 1, 4), D_L01_001D9638, text_get(0x176));
    libc_sprintf_short(list_widget_cell(list_widget_get(0), 1, 5), D_L01_001D9638, text_get(0x176));
}
/* localdecomp:end func_L01_0049FDF0 */

/* localdecomp:start func_L01_004A02B8 */
extern MenuDiscTableView disc_toc[];
extern s32 options_menu_image_buffer;
__asm__(".extern D_L01_001D9590, 4");
extern void *buffer_pool_take(s32);
extern void *image_loader_get(s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);

/* Takes a pooled buffer and gives it, with the level's disc table, to image loader 0. */
void options_menu_image_load(void) {
    options_menu_image_buffer = (s32)buffer_pool_take(0);
    image_loader_configure(image_loader_get(0), options_menu_image_buffer, 0, disc_toc->f4954, (s32)disc_toc->f4B90);
}
/* localdecomp:end func_L01_004A02B8 */

/* localdecomp:start func_L01_004A0300 */
__asm__(".extern D_L01_001D9570_0049FBC8, 4");
typedef struct {
    u8 pad0[0x14];
    s32 a[3][4];
    s32 b[3][4];
    s32 c[3][4];
    u8 padA4[0xAE - 0xA4];
    u8 fAE[8];
    u8 fB6;
} OptionsSettingsView;
extern OptionsSettingsView display_is_50hz_004A0300;

/* Loads the current settings for the active camera setting into the option rows' values; camera
   speed is banded into low (below 50), middle (below 88) and high. */
void options_menu_load(void) {
    s32 i = 0;
    s32 view_setting = D_L01_001E0CD0_0049FBC8[i];

    options_rows_0049FBC8[1][i][0] = display_is_50hz_004A0300.a[view_setting][i];
    options_rows_0049FBC8[2][i][0] = display_is_50hz_004A0300.b[view_setting][i];
    D_L01_001D9570_0049FBC8 = 0;
    if (display_is_50hz_004A0300.c[view_setting][i] < 50) {
        options_rows_0049FBC8[3][i][0] = 0;
    } else if (display_is_50hz_004A0300.c[view_setting][i] < 88) {
        options_rows_0049FBC8[3][i][0] = 1;
    } else {
        options_rows_0049FBC8[3][i][0] = 2;
    }
    options_rows_0049FBC8[4][i][0] = display_is_50hz_004A0300.fAE[D_L01_001D9570_0049FBC8];
    options_rows_0049FBC8[5][i][0] = display_is_50hz_004A0300.fB6;
}
/* localdecomp:end func_L01_004A0300 */

/* localdecomp:start func_L01_004A03A8 */
extern s32 D_L01_001E0CC0[2];
extern u8 camera_setting[];
extern void hero_camera_set(s32);
extern void buffer_pool_release(s32);

/* Exit cleanup of the options menu: if the camera setting changed, stores and applies it; then
   shuts down image loader 0 and returns its buffer. */
void options_camera_set(void) {
    s32 view_setting;
    ImageLoader *loader;

    if (D_L01_001E0CD0_0049FBC8[0] != D_L01_001E0CC0[0]) {
        view_setting = 0;
        switch (D_L01_001E0CD0_0049FBC8[0]) {
        case 2: view_setting = 2; break;
        case 1: view_setting = 1; break;
        case 0: view_setting = 0; break;
        }
        camera_setting[0] = view_setting;
        hero_camera_set(view_setting);
    }
    loader = (ImageLoader *)image_loader_get(0);
    loader->vt->fn(loader);
    buffer_pool_release(options_menu_image_buffer);
}
/* localdecomp:end func_L01_004A03A8 */

/* localdecomp:start func_L01_004A0430 */
extern u8 *hero_pad;
extern void options_menu_adjust_camera_speed(s32);
extern void options_menu_apply_004A0430(void *);
extern void func_L01_004AAD58(s32, s32, s32);
extern void *pause_options_menu_get(s32);
extern void gui_screen_set_next_004A0430(void *);
extern void gui_screen_set_stopped_004A0430(void *);
/* Input handling of the options menu: left and right adjust the camera speed row, left, right or
   cross change the selected value, and triangle, select or start leaves the menu. */
void options_menu_input(void *screen) {
    s32 pressed = *(s32 *)(hero_pad + 0x1C4);
    options_menu_adjust_camera_speed(pressed);
    if (pressed & 0xA040) {
        options_menu_apply_004A0430(screen);
    } else if (pressed & 0x910) {
        func_L01_004AAD58(4, 0, 0);
        gui_screen_set_next_004A0430(pause_options_menu_get(0));
        gui_screen_set_stopped_004A0430(screen);
    }
}
/* localdecomp:end func_L01_004A0430 */

/* localdecomp:start func_L01_004A04B8 */
extern s32 options_menu_row_count;
__asm__(".extern D_L01_001D9574, 4");
extern s32 D_L01_00236AB8_004A04B8[6][3];
extern s32 libc_sprintf(char *, char *, ...);

/* Writes each option row's current value label into the list's second column; row 3, the camera
   speed slider, is skipped. */
void options_menu_refresh_values(void) {
    s32 row;
    s32 i = 0;

    for (row = 0; row < options_menu_row_count; row++) {
        if (row == 2 && D_L01_001E0CD0_0049FBC8 == 0) {
            libc_sprintf((char *)list_widget_cell(list_widget_get(0), 1, row), D_L01_001D9638, D_L01_00236AB8_004A04B8[row][options_rows_0049FBC8[row][i][0] ? 0 : 1]);
        } else if (row != 3) {
            libc_sprintf((char *)list_widget_cell(list_widget_get(0), 1, row), D_L01_001D9638, D_L01_00236AB8_004A04B8[row][options_rows_0049FBC8[row][i][0]]);
        }
    }
}
/* localdecomp:end func_L01_004A04B8 */

/* localdecomp:start func_L01_004A0608 */

extern s32 options_rows[];
extern OptionsButtonLabels options_button_label_texts;

extern s32 gui_element_set_text(s32 id, s32 v);

/* Sets twelve texts, probably the button labels of a control diagram, for the selected control
   scheme. */
void options_menu_refresh_button_labels(void) {
    gui_element_set_text(0x54000A, options_button_label_texts.v[0][options_rows[0]]);
    gui_element_set_text(0x54000E, options_button_label_texts.v[1][options_rows[0]]);
    gui_element_set_text(0x540012, options_button_label_texts.v[2][options_rows[0]]);
    gui_element_set_text(0x540016, options_button_label_texts.v[3][options_rows[0]]);
    gui_element_set_text(0x54001A, options_button_label_texts.v[4][options_rows[0]]);
    gui_element_set_text(0x54001E, options_button_label_texts.v[5][options_rows[0]]);
    gui_element_set_text(0x540022, options_button_label_texts.v[10][options_rows[0]]);
    gui_element_set_text(0x540026, options_button_label_texts.v[11][options_rows[0]]);
    gui_element_set_text(0x54002A, options_button_label_texts.v[8][options_rows[0]]);
    gui_element_set_text(0x54002E, options_button_label_texts.v[7][options_rows[0]]);
    gui_element_set_text(0x540032, options_button_label_texts.v[6][options_rows[0]]);
    gui_element_set_text(0x540036, options_button_label_texts.v[9][options_rows[0]]);
}
/* localdecomp:end func_L01_004A0608 */

/* localdecomp:start func_L01_004A0788 */
typedef struct {
    s32 v[12][3];
} S_236B80_004A0788;

extern s32 text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 D_L01_00236AB8_004A0788[6][3];
extern S_236B80_004A0788 options_button_label_texts_004A0788;
extern char D_L01_001D9650_004A0788[];
extern char D_L01_001D95A8_004A0788[8];
extern char D_L01_001D95B0_004A0788[8];
extern char D_L01_001D95D0_004A0788[8];
extern char D_L01_001D95F0_004A0788[8];
__asm__(".extern D_L01_001D95A8_004A0788, 8");
__asm__(".extern D_L01_001D95B0_004A0788, 8");
__asm__(".extern D_L01_001D95D0_004A0788, 8");
__asm__(".extern D_L01_001D95F0_004A0788, 8");

/* Fills the label tables: the three possible values of each option row and twelve texts
   (probably button labels) for each of the three control schemes. */
void options_menu_build_label_tables(void) {
    D_L01_00236AB8_004A0788[0][0] = (s32)text_get(0x1359);
    D_L01_00236AB8_004A0788[1][0] = (s32)text_get(0x192);
    D_L01_00236AB8_004A0788[2][0] = (s32)text_get(0x192);
    D_L01_00236AB8_004A0788[3][0] = (s32)text_get(0x23B);
    D_L01_00236AB8_004A0788[4][0] = (s32)text_get(0x176);
    D_L01_00236AB8_004A0788[5][0] = (s32)text_get(0x176);
    D_L01_00236AB8_004A0788[0][1] = (s32)text_get(0x1357);
    D_L01_00236AB8_004A0788[1][1] = (s32)text_get(0x193);
    D_L01_00236AB8_004A0788[2][1] = (s32)text_get(0x193);
    D_L01_00236AB8_004A0788[3][1] = (s32)text_get(0x23A);
    D_L01_00236AB8_004A0788[4][1] = (s32)text_get(0x175);
    D_L01_00236AB8_004A0788[5][1] = (s32)text_get(0x175);
    D_L01_00236AB8_004A0788[0][2] = (s32)text_get(0x1358);
    D_L01_00236AB8_004A0788[1][2] = (s32)text_get(0);
    D_L01_00236AB8_004A0788[2][2] = (s32)text_get(0);
    D_L01_00236AB8_004A0788[3][2] = (s32)text_get(0x239);
    D_L01_00236AB8_004A0788[4][2] = (s32)text_get(0);
    D_L01_00236AB8_004A0788[5][2] = (s32)text_get(0);
    libc_sprintf(D_L01_001D95B0_004A0788, D_L01_001D9650_004A0788, 0x16, text_get(0x1826));
    libc_sprintf(D_L01_001D95D0_004A0788, D_L01_001D9650_004A0788, 0x17, text_get(0x181D));
    options_button_label_texts_004A0788.v[0][0] = (s32)text_get(0x180D);
    options_button_label_texts_004A0788.v[1][0] = (s32)text_get(0x180A);
    options_button_label_texts_004A0788.v[2][0] = (s32)D_L01_001D95F0_004A0788;
    options_button_label_texts_004A0788.v[3][0] = (s32)text_get(0x180B);
    options_button_label_texts_004A0788.v[4][0] = (s32)text_get(0x1809);
    options_button_label_texts_004A0788.v[5][0] = (s32)text_get(0x181C);
    options_button_label_texts_004A0788.v[6][0] = (s32)text_get(0x180E);
    options_button_label_texts_004A0788.v[7][0] = (s32)text_get(0x194B);
    options_button_label_texts_004A0788.v[8][0] = (s32)text_get(0x1810);
    options_button_label_texts_004A0788.v[9][0] = (s32)text_get(0x1811);
    options_button_label_texts_004A0788.v[10][0] = (s32)text_get(0x180C);
    options_button_label_texts_004A0788.v[11][0] = (s32)text_get(0x8E6);
    options_button_label_texts_004A0788.v[0][1] = (s32)text_get(0x1816);
    options_button_label_texts_004A0788.v[1][1] = (s32)text_get(0x194B);
    options_button_label_texts_004A0788.v[2][1] = (s32)D_L01_001D95A8_004A0788;
    options_button_label_texts_004A0788.v[3][1] = (s32)text_get(0x1813);
    options_button_label_texts_004A0788.v[4][1] = (s32)text_get(0x181E);
    options_button_label_texts_004A0788.v[5][1] = (s32)text_get(0x181C);
    options_button_label_texts_004A0788.v[6][1] = (s32)text_get(0x1816);
    options_button_label_texts_004A0788.v[7][1] = (s32)text_get(0x194B);
    options_button_label_texts_004A0788.v[8][1] = (s32)text_get(0x1818);
    options_button_label_texts_004A0788.v[9][1] = (s32)text_get(0x1819);
    options_button_label_texts_004A0788.v[10][1] = (s32)text_get(0x1815);
    options_button_label_texts_004A0788.v[11][1] = (s32)text_get(0x8E6);
    options_button_label_texts_004A0788.v[0][2] = (s32)text_get(0x1820);
    options_button_label_texts_004A0788.v[1][2] = (s32)text_get(0x194B);
    options_button_label_texts_004A0788.v[2][2] = (s32)D_L01_001D95B0_004A0788;
    options_button_label_texts_004A0788.v[3][2] = (s32)D_L01_001D95D0_004A0788;
    options_button_label_texts_004A0788.v[4][2] = (s32)text_get(0x181E);
    options_button_label_texts_004A0788.v[5][2] = (s32)text_get(0x1825);
    options_button_label_texts_004A0788.v[6][2] = (s32)text_get(0x1820);
    options_button_label_texts_004A0788.v[7][2] = (s32)text_get(0x194B);
    options_button_label_texts_004A0788.v[8][2] = (s32)text_get(0x1822);
    options_button_label_texts_004A0788.v[9][2] = (s32)text_get(0x1823);
    options_button_label_texts_004A0788.v[10][2] = (s32)text_get(0x181F);
    options_button_label_texts_004A0788.v[11][2] = (s32)text_get(0x8E6);
}
/* localdecomp:end func_L01_004A0788 */

/* localdecomp:start func_L01_004A0A78 */
/* Does nothing. */
void options_menu_open_stub(void) {

}
/* localdecomp:end func_L01_004A0A78 */

/* localdecomp:start func_L01_004A0A80 */
extern void options_menu_layout_button_label(s32);

/* Lays out the frames of all twelve button labels. */
void options_menu_layout_button_labels(void) {
    options_menu_layout_button_label(0);
    options_menu_layout_button_label(1);
    options_menu_layout_button_label(2);
    options_menu_layout_button_label(3);
    options_menu_layout_button_label(4);
    options_menu_layout_button_label(5);
    options_menu_layout_button_label(6);
    options_menu_layout_button_label(7);
    options_menu_layout_button_label(8);
    options_menu_layout_button_label(9);
    options_menu_layout_button_label(10);
    options_menu_layout_button_label(11);
}
/* localdecomp:end func_L01_004A0A80 */

/* localdecomp:start func_L01_004A0AF8 */
typedef struct {
    s32 v[12][3];
} S_236B80_004A0AF8;

extern s32 options_rows_004A0AF8[];
extern S_236B80_004A0AF8 options_button_label_texts_004A0AF8;
extern f32 gui_screen_width_l01_004A0AF8;
extern s32 D_L01_001D95F8_004A0AF8[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D95F8_004A0AF8, 4");
extern s32 gui_element_get_position_004A0AF8(s32, f32 *, f32 *);
extern s32 gui_l01_element_set_alignment(s32, s32 *, s32 *);
extern s32 gui_element_set_shadow_enabled(s32, s32);
extern s32 gui_element_set_position_004A0AF8(s32, f32, f32);
extern void gui_element_set_size_004A0AF8(s32, f32, f32);
extern void func_L01_00516B90_004A0AF8(s32, s32, s32);
extern void font_select(s32);
extern s32 font_string_width(f32, s32, s32);

/* Sizes and places the frame behind one button label from the measured text width and the
   label's alignment. Indices 2 and 3 share one frame around the two labels. */
void options_menu_layout_button_label(s32 label_index) {
    f32 text_width = 0.0f;
    f32 frame_x = 0.0f;
    f32 frame_y = 0.0f;
    f32 frame_height = 0.0f;
    s32 align_x, align_y;
    s32 element_id = D_L01_001D95F8_004A0AF8[label_index];
    f32 pad_x, pad_y, margin_x, text_height, shadow_x, margin_y;
    f32 second_width;
    f32 first_width;
    f32 frame_width;
    pad_x = 0.00800000038f;
    pad_y = 0.00240399991f;
    shadow_x = 0.00195299997f;
    margin_y = 0.00999999978f;
    margin_x = 0.0156239998f;
    text_height = 0.0384639986f;
    if ((u32)(label_index - 2) < 2) {
        f32 positions[4];
        positions[0] = 0.0f; positions[1] = 0.0f; positions[2] = 0.0f; positions[3] = 0.0f;
        gui_element_get_position_004A0AF8(0x540012, &positions[0], &positions[1]);
        gui_element_get_position_004A0AF8(0x540016, &positions[2], &positions[3]);
        align_x = 3;
        align_y = 3;
        font_select(1);
        first_width = (f32)font_string_width(1.0f, options_button_label_texts_004A0AF8.v[2][options_rows_004A0AF8[0]], -1) / gui_screen_width_l01_004A0AF8;
        second_width = (f32)font_string_width(1.0f, options_button_label_texts_004A0AF8.v[3][options_rows_004A0AF8[0]], -1) / gui_screen_width_l01_004A0AF8;
        text_width = (second_width < first_width) ? first_width : second_width;
        element_id = 0x540012;
        text_height = 0.0865439996f;
        frame_x = (positions[0] + positions[2]) * 0.5f;
        frame_y = (positions[1] + positions[3]) * 0.5f - pad_y;
        gui_element_set_shadow_enabled(0x540016, 0);
    } else {
        gui_element_get_position_004A0AF8(element_id, &frame_x, &frame_y);
        gui_l01_element_set_alignment(element_id, &align_x, &align_y);
        font_select(1);
        text_width = (f32)font_string_width(1.0f, options_button_label_texts_004A0AF8.v[label_index][options_rows_004A0AF8[0]], -1) / gui_screen_width_l01_004A0AF8;
    }
    frame_height = text_height + margin_y;
    frame_y = frame_y - pad_y;
    frame_width = (margin_x + pad_x) + text_width;
    switch (align_x) {
    case 1:
        frame_x += (frame_width - pad_x - margin_x) * 0.5f;
        break;
    case 2:
        frame_x -= (frame_width - pad_x - margin_x) * 0.5f;
        break;
    }
    switch (align_y) {
    case 1:
        frame_y += frame_height * 0.5f;
        break;
    case 2:
        frame_y -= frame_height * 0.5f;
        break;
    }
    gui_element_set_shadow_enabled(element_id, 0);
    gui_element_set_position_004A0AF8(element_id + 1, frame_x, frame_y);
    gui_element_set_size_004A0AF8(element_id + 1, frame_width, frame_height);
    gui_element_set_position_004A0AF8(element_id + 2, frame_x, frame_y);
    gui_element_set_size_004A0AF8(element_id + 2, frame_width - 0.00800000038f, frame_height - 0.00999999978f);
    gui_element_set_position_004A0AF8(element_id + 3, frame_x + shadow_x * 4.0f, frame_y + pad_y * 4.0f);
    gui_element_set_size_004A0AF8(element_id + 3, frame_width, frame_height);
    func_L01_00516B90_004A0AF8(element_id + 1, 3, 3);
    func_L01_00516B90_004A0AF8(element_id + 2, 3, 3);
    func_L01_00516B90_004A0AF8(element_id + 3, 3, 3);
}
/* localdecomp:end func_L01_004A0AF8 */

/* localdecomp:start func_L01_004A0F28 */
/* With the camera speed row selected, left and right change the speed of the active camera
   setting by 2, kept within 0 to 100. */
void options_menu_adjust_camera_speed(s32 pressed) {
    s32 i = 0;

    if (list_widget_selected_row(list_widget_get(0)) == 3) {
        if (pressed & 0x8000) {
            display_is_50hz.c[D_L01_001E0CD0_0049FBC8[i]][i] = (display_is_50hz.c[D_L01_001E0CD0_0049FBC8[i]][i] - 2 < 0) ? 0 : display_is_50hz.c[D_L01_001E0CD0_0049FBC8[i]][i] - 2;
            level_sound_play(3, 0, 0);
        } else if (pressed & 0x2000) {
            display_is_50hz.c[D_L01_001E0CD0_0049FBC8[i]][i] = (display_is_50hz.c[D_L01_001E0CD0_0049FBC8[i]][i] + 2 > 100) ? 100 : display_is_50hz.c[D_L01_001E0CD0_0049FBC8[i]][i] + 2;
            level_sound_play(3, 0, 0);
        }
        camera_speed_options[D_L01_001E0CD0_0049FBC8[i]][i] = display_is_50hz.c[D_L01_001E0CD0_0049FBC8[i]][i];
    }
}
/* localdecomp:end func_L01_004A0F28 */

/* localdecomp:start func_L01_004A1050 */
typedef struct {
    u8 pad0[0x14];
    s32 a[3][4];
    s32 b[3][4];
    s32 c[3][4];
} S_143950_0049FBC8_004A1050;

extern s32 D_L01_001E0CD0_0049FBC8[2];
extern S_143950_0049FBC8_004A1050 display_is_50hz_004A1050;
extern f32 options_list_name_x_004A1050;
__asm__(".extern D_L01_001D9580_004A1050, 4");
extern f32 options_list_value_x_004A1050;
__asm__(".extern D_L01_001D9584_004A1050, 4");
extern f32 options_list_name_width_004A1050;
__asm__(".extern D_L01_001D9588_004A1050, 4");
extern void gui_element_get_position_004A1050(s32, f32 *, f32 *);
extern s32 gui_element_set_position_004A1050(s32, f32, f32);

/* Places the slider knob according to the camera speed (0 to 100). */
void options_menu_place_speed_slider(void) {
    f32 position[2];
    f32 fraction = (f32)display_is_50hz_004A1050.c[D_L01_001E0CD0_0049FBC8[0]][0] / 100.0f;
    f32 right_inset = 0.012f;
    f32 left_edge;

    position[1] = position[0] = 0.0f;
    gui_element_get_position_004A1050(0x54003D, &position[0], &position[1]);
    left_edge = options_list_name_x_004A1050 + options_list_name_width_004A1050;
    position[0] = left_edge + 0.007f + (options_list_value_x_004A1050 - left_edge - right_inset) * fraction;
    gui_element_set_position_004A1050(0x54003D, position[0], position[1]);
}
/* localdecomp:end func_L01_004A1050 */

LINKER_REMNANT("asm/levels", func_L01_004A1120);

/* localdecomp:start func_L01_004A1128 */
extern s32 menu_106_get_screen(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 menu_106_screen_record_ready;
extern s32 menu_106_screen_record[2];
__asm__(".extern D_L01_001E0CF8, 4");
__asm__(".extern D_L01_001E0CE0, 8");
extern void menu_106_enter();
extern void menu_106_exit();
extern void menu_106_update();
extern void menu_106_pre_draw_004A1128(void);
extern void menu_106_post_draw_004A1128();
/* Returns the screen record of the menu titled with text 0x106, constructing it with its enter,
   exit, update, pre-draw and post-draw callbacks on first use. */
s32 menu_106_get_screen(void) {
    if (menu_106_screen_record_ready == 0) {
        gui_screen_init(menu_106_screen_record, (s32)menu_106_enter, (s32)menu_106_exit, (s32)menu_106_update, (s32)menu_106_pre_draw_004A1128, (s32)menu_106_post_draw_004A1128);
        menu_106_screen_record_ready = 1;
    }
    return (s32)menu_106_screen_record;
}
/* localdecomp:end func_L01_004A1128 */

/* localdecomp:start func_L01_004A1180 */
typedef struct {
    s32 id;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    u8 enabled;
    u8 pad15[3];
} Entry_004A1180;

extern Entry_004A1180 menu_106_rows[];
extern f32 gui_screen_width_l01;
extern u8 menu_106_layout[];
extern s32 menu_106_selected_row;
extern s32 D_L01_001D965C;
extern s32 menu_106_shown_row;
__asm__(".extern D_L01_001D9660, 4");
__asm__(".extern D_L01_001D965C, 4");
__asm__(".extern D_L01_001D9658, 4");

extern void menu_106_images_load(void);
extern f32 lerp(f32, f32, f32);
extern void gui_frame_build(s32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_container_add_two(s32, s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern void menu_106_gui_create_from_table(void *);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_text_set_fit(s32, f32, f32);
extern s32 gui_slot_assign(s32, s32);
extern s32 gui_sprite_set_image_loader_by_id(s32, s32);
extern void menu_106_refresh_unlocks(void);
extern void menu_106_list_create(void);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_sprite_set_fade_frames_by_id(s32, s32, s32);
extern void menu_106_show_selection(void);

/* Enter callback of the menu titled with text 0x106: sets up the image loader, builds the frame
   (shrinking a title that is too wide), side prompts and layout, computes which rows are
   unlocked, builds the list, selects the first unlocked row and shows it. */
void menu_106_enter(void) {
    s32 i = 0;
    s32 title_shrunk = 0;
    s32 first_enabled;
    f32 title_width;
    f32 frame_width;
    f32 title_scale = 0.0f;
    f32 min_title_width = 0.0f;
    f32 max_title_width = 0.49f;
    f32 min_frame_width = 6.0f;
    f32 max_frame_width = 11.0f;
    Entry_004A1180 *first_row;
    Entry_004A1180 *row;

    menu_106_images_load();
    title_width = (f32)font_string_width(1.2f, text_get(0x106), -1) / gui_screen_width_l01;
    if (max_title_width < title_width) {
        title_scale = 0.588000059f / title_width;
        title_shrunk = 1;
        title_width = max_title_width;
    }
    title_width = (title_width - min_title_width) / (max_title_width - min_title_width);
    frame_width = lerp(min_frame_width, max_frame_width, title_width);
    if (max_frame_width < frame_width) {
        frame_width = max_frame_width;
    } else if (frame_width < min_frame_width) {
        frame_width = min_frame_width;
    }
    gui_frame_build(0x10, frame_width, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008,
                  text_get(0x106), 0xD0006, 0x124, 0xD0007, 0xCD5);
    gui_text_create(0xD0009, text_get(0x1B80), 0x8066CCFF, 0.035f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font(0xD0009, 1);
    gui_text_create(0xD000A, text_get(0x1B81), 0x8066CCFF, 0.97f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font(0xD000A, 1);
    gui_container_add_two(0xD000B, 0xD0009, 0xD000A);
    if (title_shrunk) {
        gui_element_set_size(0xD0005, title_scale, title_scale);
    }
    menu_106_gui_create_from_table(menu_106_layout);
    gui_text_set_shrink_to_fit(0x570005, 1);
    gui_text_set_fit(0x570005, 0.49f, 0.0f);
    gui_slot_assign(0x11, 0x570000);
    gui_element_set_font(0x570006, 1);
    gui_sprite_set_image_loader_by_id(0x570009, (s32)image_loader_get(0));
    menu_106_refresh_unlocks();
    menu_106_list_create();
    menu_106_selected_row = -1;
    first_row = &menu_106_rows[i];
    if (first_row->id) {
        first_enabled = -1;
        row = first_row;
        do {
            if (row->enabled) {
                first_enabled = i;
            }
            row++;
            i++;
        } while (row->id && first_enabled < 0);
        menu_106_selected_row = first_enabled;
    }
    if (menu_106_selected_row < 0 && D_L01_001D965C) {
        menu_106_selected_row = 0;
    }
    gui_element_set_visible(0x570009, 0);
    gui_element_set_sprite(0x570009, 0);
    gui_sprite_set_fade_frames_by_id(0x570009, 1, 8);
    menu_106_shown_row = -1;
    menu_106_show_selection();
}
/* localdecomp:end func_L01_004A1180 */

/* localdecomp:start func_L01_004A1520 */
extern void list_widget_update(void *, s32);
extern u8 *hero_pad;
extern void menu_106_show_selection(void);
extern void menu_106_handle_input(s32);
extern s32 pause_menu_close_requested(void);
extern void pause_menu_clear_close_request(void);
extern void gui_screen_set_stopped_004A1520(s32);
extern u8 D_L01_001D672C;
__asm__(".extern D_L01_001D672C, 16");
extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_next(s32);

/* Update callback of the menu titled with text 0x106: moves the list, refreshes the selected
   row, handles input and closes the screen when a close has been requested. */
void menu_106_update(s32 screen) {
    list_widget_update(list_widget_get(0), *(s32 *)(hero_pad + 0x1C4));
    menu_106_show_selection();
    menu_106_handle_input(screen);
    if (pause_menu_close_requested() != 0) {
        pause_menu_clear_close_request();
        gui_screen_set_stopped_004A1520(screen);
        if (D_L01_001D672C == 0) {
            gui_screen_set_next(pause_menu_exit_screen());
        }
    }
}
/* localdecomp:end func_L01_004A1520 */

/* localdecomp:start func_L01_004A15B0 */
extern void gui_slot_release(s32);
extern void menu_106_images_free(void);
extern void disc_read_update(s32);

/* Exit callback of the menu titled with text 0x106: frees its GUI slots and image loader, then
   waits for any pending disc read. */
void menu_106_exit(void) {
    gui_slot_release(16);
    gui_slot_release(17);
    gui_slot_release(20);
    menu_106_images_free();
    disc_read_update(1);
}
/* localdecomp:end func_L01_004A15B0 */

/* localdecomp:start func_L01_004A15F0 */
extern void pause_menu_screen_draw_empty();

/* Pre-draw callback of the menu screen: calls the shared pause menu hook `pause_menu_screen_draw_empty`,
   which is empty. */
void menu_106_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_004A15F0 */

/* localdecomp:start func_L01_004A1610 */
extern void pause_menu_screen_post_draw();

/* Post-draw callback of the menu screen: calls the shared pause menu hook `pause_menu_screen_post_draw`. */
void menu_106_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_004A1610 */
