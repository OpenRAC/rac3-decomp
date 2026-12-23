#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/list_widget_set_colors.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void list_widget_update(void *, s32);
extern void list_widget_set_panel_style(void *, s32, f32, f32, f32);
extern void list_widget_set_column_alignment();
/* --- end of declarations from other files --- */

/* declarations of 3B9BD0.c's earlier functions */
extern void list_widget_set_colors();
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_visible_by_id(s32, s32);
extern s32 list_widget_text_id(void *p, s32 x, s32 y);
extern s32 list_widget_row_panel_id(s32 a0, s32 a1);

/* localdecomp:start func_003BA340 */
/* Sets the list's four cell colors, one per cell state 0 to 3. */
void list_widget_set_colors(void *list, s32 color0, s32 color1, s32 color2, s32 color3) {
    *(s32 *)((u8 *)list + 0x8c) = color0;
    *(s32 *)((u8 *)list + 0x90) = color1;
    *(s32 *)((u8 *)list + 0x94) = color2;
    *(s32 *)((u8 *)list + 0x98) = color3;
}
/* localdecomp:end func_003BA340 */

/* localdecomp:start func_003BA358 */
extern s32 list_widget_text_id(void *, s32, s32);
extern s32 gui_element_set_alignment(s32, s32, s32);
typedef struct { u8 p[0x10]; s32 n; } ListWidgetRowCount;
/* Sets the alignment (probably) of every row's text in the first two columns: mode 1 for column
   0 and mode 2 for column 1. */
void list_widget_set_column_alignment(ListWidgetRowCount *list) {
    s32 i, row_count;
    for (i = 0; ; ) {
        row_count = list->n + 2;
        if (i >= row_count) break;
        gui_element_set_alignment(list_widget_text_id(list, 0, i), 1, 3);
        gui_element_set_alignment(list_widget_text_id(list, 1, i), 2, 3);
        i++;
    }
}
/* localdecomp:end func_003BA358 */

LINKER_REMNANT("asm/remnants", func_003BA3E8);

/* localdecomp:start func_003BA3F0 */
extern s32 gui_element_set_visible_by_id(s32 arg0, s32 arg1);
/* Shows or hides the highlight's two end images according to the byte at +0xA8. */
void list_widget_show_highlight_ends(u8 *list) {
    gui_element_set_visible_by_id(0x4F00B0, list[0xA8]);
    gui_element_set_visible_by_id(0x4F00B1, list[0xA8]);
}
/* localdecomp:end func_003BA3F0 */

/* localdecomp:start func_003BA430 */
extern s32 list_widget_row_panel_id(s32, s32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_visible_by_id(s32, s32);
typedef struct { u8 p0[0x10]; s32 x10; u8 p14[0x4C]; f32 x60; u8 p64[0x10]; u8 x74; u8 p75[0x2B]; f32 xA0; f32 xA4; } S_4F;
/* Sizes and shows or hides the row panels: their width is the list width less the margin at
   +0xA0 (never below 0), their height is the value at +0xA4. */
void list_widget_update_panels(S_4F *list) {
    f32 width = list->x60 - list->xA0;
    s32 i;
    if (width < 0.0f) width = 0.0f;
    for (i = 0; i < list->x10 + 2; i++) {
        gui_element_set_size_by_id(list_widget_row_panel_id((s32)list, i), width, list->xA4);
        gui_element_set_visible_by_id(list_widget_row_panel_id((s32)list, i), list->x74);
    }
}
/* localdecomp:end func_003BA430 */

/* localdecomp:start func_003BA4E0 */
/* Stores the row panel settings: whether they are shown (+0x74), their vertical offset (+0x70),
   height (+0xA4) and margin (+0xA0). */
void list_widget_set_panel_style(void *list, s32 visible, f32 y_offset, f32 height, f32 margin) {
    __asm__ volatile (
        "sb $5, 0x74($4)\n"
        "swc1 $12, 0x70($4)\n"
        "swc1 $13, 0xa4($4)\n"
        :: "r"(list), "r"(visible)
    );
    *(f32 *)((u8 *)list + 0xa0) = margin;
}
/* localdecomp:end func_003BA4E0 */

/* localdecomp:start func_003BA4F8 */
extern void list_widget_update_panels();
extern void list_widget_finish_scroll(void *);
extern void list_widget_position_rows(void *);
extern void list_widget_handle_input(void *, s32);
extern void list_widget_refresh_cells(void *);
extern void gui_highlight_step_pulse();
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_model_set_frame_by_id(s32, f32);
extern s32 gui_element_set_visible_by_id(s32 arg0, s32 arg1);
extern s32 gui_element_set_size_by_id(s32, f32, f32);

/* Per-frame update of a list: animates and applies scrolling, refreshes texts, positions and
   panels, handles up and down when no scroll is in progress, and places the list's rectangle and
   highlight. */
void list_widget_update(void *list, s32 pressed) {
    list_widget_show_highlight_ends(list);
    list_widget_animate_scroll(list);
    list_widget_finish_scroll(list);
    list_widget_position_rows(list);
    list_widget_refresh_cells(list);
    list_widget_update_panels(list);
    gui_highlight_step_pulse();
    if ((*(s32 *)((u8 *)(list) + 0x1C)) == 0) {
        list_widget_handle_input(list, pressed);
    }
    gui_element_set_position_by_id(0x4F00A8, (*(f32 *)((u8 *)(list) + 0x7C)), (*(f32 *)((u8 *)(list) + 0x80)));
    gui_element_set_size_by_id(0x4F00A8, (*(f32 *)((u8 *)(list) + 0x84)), (*(f32 *)((u8 *)(list) + 0x88)));
    gui_element_set_position_by_id(0x4F00B3, (*(f32 *)((u8 *)(list) + 0x7C)), (*(f32 *)((u8 *)(list) + 0x80)));
    gui_element_set_size_by_id(0x4F00B3, (*(f32 *)((u8 *)(list) + 0x84)), (*(f32 *)((u8 *)(list) + 0x88)));
    gui_element_set_visible_by_id(0x4F00B3, (*(u8 *)((u8 *)(list) + 0xA9)));
    gui_model_set_frame_by_id(0x4F00B0, (*(f32 *)((u8 *)(list) + 0x6C)));
    gui_model_set_frame_by_id(0x4F00B1, (*(f32 *)((u8 *)(list) + 0x6C)));
    gui_element_set_size_by_id(0x4F00AF, (*(f32 *)((u8 *)(list) + 0x60)), (*(f32 *)((u8 *)(list) + 0x64)));
}
/* localdecomp:end func_003BA4F8 */
