#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"

extern s32 save_screen_text_buffer_us(s32);

/* localdecomp:start func_L01_0048CE58 */
extern s32 D_L01_001D8D90_0048CE58;
extern f32 options_screen_menu_top_y_us;
extern f32 D_L01_001D8DB0;
extern f32 options_screen_row_spacing_us;
extern f32 options_screen_list_left_x_us;
extern f32 options_screen_list_right_x_us;
extern f32 options_screen_label_column_width_us;
__asm__(".extern D_L01_001D8D90_0048CE58, 4");
__asm__(".extern D_L01_001D8DAC, 4");
__asm__(".extern D_L01_001D8DB0, 4");
__asm__(".extern D_L01_001D8DB4, 4");
__asm__(".extern D_L01_001D8DB8, 4");
__asm__(".extern D_L01_001D8DBC, 4");
__asm__(".extern D_L01_001D8DC0, 4");
extern s32 pause_menu_list_buffer_size(void);
extern s32 *list_widget_get_us(s32);
extern void list_widget_setup_us(s32 *, void *);
extern void list_widget_set_highlight_us(s32 *, s32, f32, f32, f32, f32, f32);
extern void list_widget_set_rect_us(s32 *, f32, f32, f32, f32);
extern void list_widget_set_panel_style_us(s32 *, s32, f32, f32, f32);
extern void list_widget_set_column_alignment_us(s32 *, s32, s32, s32);
extern void options_screen_refresh_rows(void);

/* Sets up the options screen's list of rows from a descriptor, with its highlight,
   rectangle, panel style and column alignment, then fills the rows. */
void options_screen_setup_list_us(void) {
    OptionsScreenCreateElementsOptionsListDesc d;
    s32 n;
    s32 x;

    D_L01_001D8D90_0048CE58 = ASIA_OR(7, 8);
    d.unk_00 = pause_menu_list_buffer_size();
    d.unk_04 = save_screen_text_buffer_us(0);
#ifdef VERSION_KR
    /* The Korean version spreads the rows over a fixed height. */
    x = D_L01_001D8D90_0048CE58;
    options_screen_row_spacing_us = (f32)(x + 1) * 0.0532f / (f32)x;
#endif
    d.unk_18 = 1.0f;
    d.unk_1C = options_screen_menu_top_y_us;
#ifdef VERSION_KR
    d.unk_08 = 0x14;
#endif
    d.unk_20 = options_screen_row_spacing_us;
#ifdef VERSION_JP
    d.unk_08 = 0x14;
    d.unk_14 = 2;
#endif
    d.unk_24 = options_screen_list_left_x_us;
    d.unk_28 = options_screen_list_right_x_us;
    d.unk_2C = 1.0f;
    d.unk_30 = 1.0f;
    d.unk_34 = options_screen_label_column_width_us;
    x = D_L01_001D8D90_0048CE58;
    n = x < 9 ? x : 8;
    d.visible_rows = n;
#ifndef VERSION_ASIA
    d.unk_08 = 0x14;
#endif
#ifndef VERSION_JP
    d.unk_14 = 2;
#endif
    d.row_count = x;
    d.unk_38 = d.unk_28 - d.unk_24 - d.unk_34;
    d.unk_3C = 0;
    d.unk_40 = 0;
    d.unk_44 = 0;
    d.unk_48 = 0;
    d.unk_4C = 0;
    d.unk_50 = 0;
    list_widget_setup_us(list_widget_get_us(0), &d);
    list_widget_set_highlight_us(list_widget_get_us(0), 0, 0.5f, 0.817342f, 0.045f, 0.0425f, 0.35f);
    list_widget_set_rect_us(list_widget_get_us(0), 0.5f, 0.632204f, 0.817342f, 0.439128f);
    list_widget_set_panel_style_us(list_widget_get_us(0), 1, D_L01_001D8DB0, 0.00666f, 0.03f);
    list_widget_set_column_alignment_us(list_widget_get_us(0), 0, 1, 3);
    list_widget_set_column_alignment_us(list_widget_get_us(0), 1, 2, 3);
    options_screen_refresh_rows();
}
/* localdecomp:end func_L01_0048CE58 */
