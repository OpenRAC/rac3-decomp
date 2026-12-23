#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_options_list_layout.h"

/* declared by functions of L39_005E9FA0.c, which this file was cut from */
extern s32 gui_context_index(void);
extern s32 *list_widget_get(s32);

/* localdecomp:start func_L39_005EA240 */
typedef struct {
    s32 f0;
    void *cells;
    s32 f8;
    s32 fC;
    s32 visible_rows;
    s32 column_count;
    f32 f18;
    f32 top_y;
    f32 row_height;
    f32 a24[4];
    f32 a34[4];
    f32 a44[4];
} CameraListParams;

__asm__(".extern D_L39_00241120, 16");
extern s32 *mp_local_player_count;
extern s32 camera_option_choice_texts[];
extern char D_L39_00243D48[];
extern char D_L39_00243D50[];
extern char D_L39_00243D58[];
__asm__(".extern D_001D858C_sda, 4");
__asm__(".extern D_001D8590_sda, 4");
__asm__(".extern D_001D8594_sda, 4");
__asm__(".extern D_001D8598_sda, 4");
__asm__(".extern D_001D859C_sda, 4");
extern f32 D_001D858C_sda;
extern f32 D_001D8590_sda;
extern f32 camera_slider_left_x;
extern f32 camera_slider_right_x;
extern f32 camera_slider_label_width;

extern s32 gui_context_index(void);
extern void *mp_text_buffer_get(s32);
extern s32 *list_widget_get(s32);
extern s32 list_widget_init(void *, void *);
extern s32 gui_text_table_cell(void *, s32, s32);
extern void list_widget_set_highlight(void *, f32, f32, f32, f32, f32, s32);
extern void list_widget_set_panel_style(void *, s32, f32, f32, f32);
extern void list_widget_set_rect(void *, f32, f32, f32, f32);
extern void list_widget_set_column_alignment(void *, s32, s32, s32);
extern void list_widget_set_column_font(void *, s32, s32);
extern s32 text_get(s32);
extern s32 mp_sprintf(s32, char *, ...);
extern void mp_memset(void *, s32, s32);
extern void font_select(s32);
extern s32 font_string_width(s32, s32, f32);
extern void list_widget_fit_columns(f32, s32, s32, f32 *, f32 *);
extern void list_widget_set_text_size(void *, s32, s32, f32, f32);

/* Sets a list widget's highlight layout (center x, width, height, end image offset) with end
   image angle 0. */
static __inline__ void setFrame_005EA240(void *list, f32 x, f32 y, f32 width, f32 height, f32 end_offset) {
    list_widget_set_highlight(list, x, y, width, height, end_offset, 0);
}

/* Builds the five-row, two-column option list of the camera options screen and writes its
   labels. In split screen it also widens column 0 to the longest label, fits the text to the
   width and rebuilds the list with the new scale. */
void camera_options_list_layout(void) {
    CameraListParams params;
    f32 column_widths[4];
    f32 text_scale;
    f32 text_height;
    s32 context = 0;
    s32 player;
    s32 i;
    s32 widest;
    f32 list_y;
    f32 list_height;
    f32 list_x;

    switch (gui_context_index()) {
    case 0: context = 0; break;
    case 1: context = 1; break;
    case 2: context = 2; break;
    case 3: context = 3; break;
    }
    player = gui_context_index();
    list_y = 0.5f;
    list_height = 0.72764f;
    list_x = 0.5f;
    if (*mp_local_player_count >= 3) {
        list_y = 0.0f;
        list_height = 10.0f;
        switch (player) {
        case 0: case 2: list_x = 0.5f; break;
        case 1: case 3: list_x = 1.5f; break;
        }
    } else if (*mp_local_player_count >= 2) {
        list_y = 0.0f;
        list_height = 10.0f;
        switch (player) {
        case 0: list_x = 0.5f; break;
        case 1: list_x = 1.0f; break;
        }
    }
    D_001D8590_sda = 0.139494f;
    D_001D858C_sda = 0.221012f;
    params.f0 = 0x200;
    params.cells = mp_text_buffer_get(player);
    params.f8 = 20;
    params.fC = 5;
    params.visible_rows = 5;
    params.column_count = 2;
    params.f18 = 1.0f;
    params.top_y = D_001D858C_sda;
    params.row_height = D_001D8590_sda;
    params.a24[0] = camera_slider_left_x;
    params.a24[1] = camera_slider_right_x;
    params.a24[2] = 1.0f;
    params.a24[3] = 1.0f;
    params.a34[0] = camera_slider_label_width;
    params.a34[1] = camera_slider_right_x - camera_slider_left_x - camera_slider_label_width;
    params.a34[2] = 0.0f;
    params.a34[3] = 0.0f;
    params.a44[0] = 0.0f;
    params.a44[1] = 0.0f;
    params.a44[2] = 0.0f;
    params.a44[3] = 0.0f;
    list_widget_init(list_widget_get(context), &params);
    setFrame_005EA240(list_widget_get(context), list_x, 0.815506f, 0.045f, 0.0425f, 0.35f);
    list_widget_set_panel_style(list_widget_get(context), 1, 0.023f, 0.00666f, 0.03f);
    list_widget_set_rect(list_widget_get(context), list_x, list_y, 0.815506f, list_height);
    list_widget_set_column_alignment(list_widget_get(context), 0, 1, 3);
    list_widget_set_column_alignment(list_widget_get(context), 1, 2, 3);
    list_widget_set_column_font(list_widget_get(context), 0, 1);
    list_widget_set_column_font(list_widget_get(context), 1, 1);
    mp_sprintf(gui_text_table_cell(list_widget_get(context), 0, 0), D_L39_00243D48, text_get(0x15E3));
    mp_sprintf(gui_text_table_cell(list_widget_get(context), 0, 1), D_L39_00243D50, text_get(0x191));
    mp_sprintf(gui_text_table_cell(list_widget_get(context), 0, 2), D_L39_00243D50, text_get(0x190));
    mp_sprintf(gui_text_table_cell(list_widget_get(context), 0, 3), D_L39_00243D50, text_get(0x23C));
    mp_sprintf(gui_text_table_cell(list_widget_get(context), 0, 4), D_L39_00243D50, text_get(0x18F));
    mp_sprintf(gui_text_table_cell(list_widget_get(context), 1, 0), D_L39_00243D48, text_get(0x1359));
    mp_sprintf(gui_text_table_cell(list_widget_get(context), 1, 1), D_L39_00243D48, text_get(0x192));
    mp_sprintf(gui_text_table_cell(list_widget_get(context), 1, 2), D_L39_00243D48, text_get(0x192));
    mp_sprintf(gui_text_table_cell(list_widget_get(context), 1, 3), D_L39_00243D58);
    mp_sprintf(gui_text_table_cell(list_widget_get(context), 1, 4), D_L39_00243D48, text_get(0x176));
    if (*mp_local_player_count >= 2) {
                text_scale = 1.0f;
        mp_memset(column_widths, 0, 8);
        widest = 0;
        font_select(1);
        for (i = 0; i < 3; i++) {
            s32 t = font_string_width(camera_option_choice_texts[i], -1, 1.0f);
            if (widest < t) {
                widest = t;
                mp_sprintf(gui_text_table_cell(list_widget_get(context), 1, 0), D_L39_00243D48, camera_option_choice_texts[i]);
            }
        }
        list_widget_fit_columns(camera_slider_right_x - camera_slider_left_x, params.visible_rows, params.column_count, &text_scale, column_widths);
        camera_slider_label_width = 0.53f;
        if (text_scale > 1.0f) {
            text_scale = 1.0f;
        }
                text_height = text_scale;
        params.f18 = text_height;
        params.a34[0] = column_widths[0];
        params.a34[1] = column_widths[1];
        list_widget_init(list_widget_get(context), &params);
        setFrame_005EA240(list_widget_get(context), 0.5f, 0.815506f, 0.09f, 0.0425f, 0.35f);
        list_widget_set_panel_style(list_widget_get(context), 1, 0.023f, 0.00666f, 0.03f);
        list_widget_set_rect(list_widget_get(context), list_x, list_y, 0.815506f, list_height);
        list_widget_set_column_alignment(list_widget_get(context), 0, 1, 3);
        list_widget_set_column_alignment(list_widget_get(context), 1, 2, 3);
        list_widget_set_column_font(list_widget_get(context), 0, 1);
        list_widget_set_column_font(list_widget_get(context), 1, 1);
        mp_sprintf(gui_text_table_cell(list_widget_get(context), 0, 0), D_L39_00243D48, text_get(0x15E3));
        mp_sprintf(gui_text_table_cell(list_widget_get(context), 0, 1), D_L39_00243D50, text_get(0x191));
        mp_sprintf(gui_text_table_cell(list_widget_get(context), 0, 2), D_L39_00243D50, text_get(0x190));
        mp_sprintf(gui_text_table_cell(list_widget_get(context), 0, 3), D_L39_00243D50, text_get(0x23C));
        mp_sprintf(gui_text_table_cell(list_widget_get(context), 0, 4), D_L39_00243D50, text_get(0x18F));
        mp_sprintf(gui_text_table_cell(list_widget_get(context), 1, 0), D_L39_00243D48, text_get(0x1359));
        mp_sprintf(gui_text_table_cell(list_widget_get(context), 1, 1), D_L39_00243D48, text_get(0x192));
        mp_sprintf(gui_text_table_cell(list_widget_get(context), 1, 2), D_L39_00243D48, text_get(0x192));
        mp_sprintf(gui_text_table_cell(list_widget_get(context), 1, 3), D_L39_00243D58);
        mp_sprintf(gui_text_table_cell(list_widget_get(context), 1, 4), D_L39_00243D48, text_get(0x176));
        if (*mp_local_player_count >= 2) {
            text_height += text_height;
        }
        list_widget_set_text_size(list_widget_get(context), 0, 1, text_scale, text_height);
        list_widget_set_text_size(list_widget_get(context), 0, 2, text_scale, text_height);
        list_widget_set_text_size(list_widget_get(context), 0, 3, text_scale, text_height);
        list_widget_set_text_size(list_widget_get(context), 0, 4, text_scale, text_height);
        list_widget_set_text_size(list_widget_get(context), 0, 5, text_scale, text_height);
        list_widget_set_text_size(list_widget_get(context), 1, 1, text_scale, text_height);
        list_widget_set_text_size(list_widget_get(context), 1, 2, text_scale, text_height);
        list_widget_set_text_size(list_widget_get(context), 1, 3, text_scale, text_height);
        list_widget_set_text_size(list_widget_get(context), 1, 4, text_scale, text_height);
        list_widget_set_text_size(list_widget_get(context), 1, 5, text_scale, text_height);
    }
}
/* localdecomp:end func_L39_005EA240 */
