#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/list_widget_create_elements.h"

/* localdecomp:start func_L39_005E8108 */
extern void gui_text_set_flag_by_id(s32, s32, s32);
typedef struct ListWidget {
    u8 pad0[0x10];
    s32 visible_rows;
    s32 column_count;
    s32 gui_slot;
    s32 unk_1C;
    f32 column_x[4];
    u8 pad30[0x20];
    f32 top_y;
    f32 row_height;
    u8 pad58[0x44];
    s32 unk_9C;
    u8 padA0[0xC];
    f32 text_scale;
} ListWidget;

extern s32 list_widget_release(u8 *);
extern void pause_three_row_panel_post_draw(s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern void gui_container_set_clip(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 list_widget_column_container_id(s32, s32);
extern s32 list_widget_text_id(void *, s32, s32);
extern s32 gui_text_table_cell(void *, s32, s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_shadow_enabled(s32, s32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_slot_assign(s32, s32);

/* Creates a list widget's GUI elements: the root and highlight containers, one container per
   column, a shadowed text element for each column and visible row plus two spare rows for
   scrolling, and the highlight sprite; then puts the root in the list's GUI slot. */
void list_widget_create_elements(ListWidget *list) {
    s32 column;
    s32 row;

    list_widget_release((u8 *)list);
    pause_three_row_panel_post_draw(0x4F00A8);
    gui_element_set_size(0x4F00A8, 0.5f, 0.5f);
    gui_container_set_clip(0x4F00A8, 1);
    gui_element_set_flags(0x4F00A8, 0x2000, 1);
    pause_three_row_panel_post_draw(0x4F00AE);
    gui_container_add(0x4F00A8, 0x4F00AE);
    gui_element_set_flags(0x4F00AE, 0x2000, 1);
    for (column = 0; column < list->column_count; column++) {
        pause_three_row_panel_post_draw(list_widget_column_container_id((s32)list, column));
        gui_container_add(0x4F00A8, list_widget_column_container_id((s32)list, column));
        for (row = 0; row < list->visible_rows + 2; row++) {
            gui_text_create(list_widget_text_id(list, column, row), gui_text_table_cell(list, column, row), 0x8066CCFF, list->column_x[column],
                          list->top_y + (f32)row * list->row_height, list->text_scale, list->text_scale);
#ifdef VERSION_ASIA
            gui_text_set_flag_by_id(list_widget_text_id(list, column, row), 2, 0);
#endif
            gui_element_set_flags(list_widget_text_id(list, column, row), 0x2000, 1);
            gui_element_set_shadow_enabled(list_widget_text_id(list, column, row), 1);
            gui_container_add(list_widget_column_container_id((s32)list, column), list_widget_text_id(list, column, row));
        }
    }
    list->unk_9C = 0;
    gui_sprite_create(0x4F00AF, 0x706EC8FF, 0, 0.5f, 0.5f, 1.0f, 0.1f);
    gui_container_add(0x4F00AE, 0x4F00AF);
    gui_element_set_flags(0x4F00AF, 0x2000, 1);
    gui_slot_assign(list->gui_slot, 0x4F00A8);
}
/* localdecomp:end func_L39_005E8108 */
