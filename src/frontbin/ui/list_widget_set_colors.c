#include "common.h"
#include "names/frontbin.h"
#include "structs/frontbin_records.h"
#include "structs/boot_elf_records.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void list_widget_set_column_alignment();
/* --- end of declarations from other files --- */

extern void list_widget_update(struct ListWidgetRecord2 *, s32);
extern void list_widget_set_panel_style(struct ListWidgetRecord3 *, s32, f32, f32, f32);

/* declarations of 3B9BD0.c's earlier functions */
extern void list_widget_set_colors();
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_visible_by_id(s32, s32);
extern s32 list_widget_text_id(void *p, s32 x, s32 y);
extern s32 list_widget_row_panel_id(s32 a0, s32 a1);

/* localdecomp:start func_003BA340 */
/* Sets the list's four cell colors, one per cell state 0 to 3. */
void list_widget_set_colors(struct ListWidgetSetRecord3 *list, s32 color0, s32 color1, s32 color2, s32 color3) {
    list->color0 = color0;
    list->color1 = color1;
    list->color2 = color2;
    list->color3 = color3;
}
/* localdecomp:end func_003BA340 */

/* localdecomp:start func_003BA358 */
extern s32 list_widget_text_id(void *, s32, s32);
extern s32 gui_element_set_alignment(s32, s32, s32);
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
/* Shows or hides the highlight's two end images according to the byte. */
void list_widget_show_highlight_ends(struct ListWidgetRecord2 *list) {
    gui_element_set_visible_by_id(0x4F00B0, list->visible);
    gui_element_set_visible_by_id(0x4F00B1, list->visible);
}
/* localdecomp:end func_003BA3F0 */

/* localdecomp:start func_003BA430 */
extern s32 list_widget_row_panel_id(s32, s32);
/*
 * Sizes and shows or hides the row panels: their width is the list width less the margin (never
 * below 0), their height is the value.
 */
void list_widget_update_panels(ListMenuGetView *list) {
    f32 width = list->unk_60 - list->unk_A0;
    s32 i;
    if (width < 0.0f) width = 0.0f;
    for (i = 0; i < list->unk_10 + 2; i++) {
        gui_element_set_size_by_id(list_widget_row_panel_id((s32)list, i), width, list->height);
        gui_element_set_visible_by_id(list_widget_row_panel_id((s32)list, i), list->visible);
    }
}
/* localdecomp:end func_003BA430 */

/* localdecomp:start func_003BA4E0 */
/*
 * Stores the row panel settings: whether they are shown, their vertical offset, height and margin.
 */
void list_widget_set_panel_style(struct ListWidgetRecord3 *list, s32 visible, f32 y_offset, f32 height, f32 margin) {
    __asm__ volatile (
        "sb $5, 0x74($4)\n"
        "swc1 $12, 0x70($4)\n"
        "swc1 $13, 0xa4($4)\n"
        :: "r"(list), "r"(visible)
    );
    list->inset = margin;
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

/* Per-frame update of a list: animates and applies scrolling, refreshes texts, positions and
   panels, handles up and down when no scroll is in progress, and places the list's rectangle and
   highlight. */
void list_widget_update(struct ListWidgetRecord2 *list, s32 pressed) {
    list_widget_show_highlight_ends(list);
    list_widget_animate_scroll(list);
    list_widget_finish_scroll(list);
    list_widget_position_rows(list);
    list_widget_refresh_cells(list);
    list_widget_update_panels(list);
    gui_highlight_step_pulse();
    if ((list->scroll_state) == 0) {
        list_widget_handle_input(list, pressed);
    }
    gui_element_set_position_by_id(0x4F00A8, (list->unk_7C), (list->unk_80));
    gui_element_set_size_by_id(0x4F00A8, (list->width_84), (list->height_88));
    gui_element_set_position_by_id(0x4F00B3, (list->unk_7C), (list->unk_80));
    gui_element_set_size_by_id(0x4F00B3, (list->width_84), (list->height_88));
    gui_element_set_visible_by_id(0x4F00B3, (list->visible2));
    gui_model_set_frame_by_id(0x4F00B0, (list->frame));
    gui_model_set_frame_by_id(0x4F00B1, (list->frame));
    gui_element_set_size_by_id(0x4F00AF, (list->width_60), (list->height_64));
}
/* localdecomp:end func_003BA4F8 */
