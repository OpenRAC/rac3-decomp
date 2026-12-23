#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/list_widget_build.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B9BD0.c's earlier functions */
extern void list_widget_build();
extern s32 list_widget_cell(void *p, s32 x, s32 y);
extern s32 list_widget_text_id(void *p, s32 x, s32 y);
extern s32 list_widget_row_panel_id(s32 a0, s32 a1);
extern s32 list_widget_column_id(s32 a0, s32 a1);
extern s32 list_widget_release(u8 *p);

typedef struct { u8 p0[0x10]; s32 f10; s32 f14; s32 f18; u8 p1C[4]; f32 a20[4]; f32 a30[4]; f32 a40[4]; f32 f50; f32 f54; u8 p58[4]; f32 f5C; f32 f60; u8 p64[8]; f32 f6C; f32 f70; u8 p74[0x28]; u32 f9C; f32 fA0; f32 fA4; u8 pA8[4]; f32 fAC; } ListWidgetBuildView;
extern void gui_container_create_by_id();
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern void gui_container_set_clip(s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_text_set_fit(s32, f32, f32);
extern s32 gui_text_set_shrink_to_fit_by_id(s32, s32);
extern s32 gui_element_set_shadow_enabled(s32, s32);
extern s32 gui_sprite_create(s32, u32, f32, f32, f32, f32, s32);
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_container_add_two(s32, s32, s32);
extern s32 gui_element_set_visible_by_id(s32, s32);
extern s32 gui_slot_assign(s32, s32);
/* localdecomp:start func_003B9EC8 */
/* Builds a list's GUI elements (column groups of text rows, row panels, the selection highlight
   with its two end images and a dimming overlay) and attaches them to its GUI slot. */
void list_widget_build(ListWidgetBuildView *list) {
    s32 column, row;
    u32 k;
    f32 panel_width;
    list_widget_release((u8 *)list);
    gui_container_create_by_id(0x4F00A8);
    gui_element_set_size_by_id(0x4F00A8, 0.5f, 0.5f);
    gui_container_set_clip(0x4F00A8, 1);
    gui_container_create_by_id(0x4F00AE);
    gui_container_add(0x4F00A8, 0x4F00AE);
    for (column = 0; column < list->f14; column++) {
        gui_container_create_by_id(list_widget_column_id((s32)list, column));
        gui_container_add(0x4F00A8, list_widget_column_id((s32)list, column));
        for (row = 0; row < list->f10 + 2; row++) {
            gui_text_create(list_widget_text_id(list, column, row), list_widget_cell(list, column, row), 0x8066CCFF, list->a20[column], list->f50 + (f32)row * list->f54, list->fAC, list->fAC);
            gui_text_set_fit(list_widget_text_id(list, column, row), list->a40[column], list->a30[column]);
            gui_text_set_shrink_to_fit_by_id(list_widget_text_id(list, column, row), 1);
            gui_element_set_shadow_enabled(list_widget_text_id(list, column, row), 1);
            gui_container_add(list_widget_column_id((s32)list, column), list_widget_text_id(list, column, row));
        }
    }
    panel_width = list->f60 - list->fA0;
    if (panel_width < 0.0f) panel_width = 0.0f;
    gui_container_create_by_id(0x4F00AD);
    gui_container_add(0x4F00A8, 0x4F00AD);
    list->f9C = list->f10 + 3;
    for (k = 0; k < list->f9C; k++) {
        gui_sprite_create(list_widget_row_panel_id((s32)list, k), 0x331465B7, list->f5C, list->f50 + (f32)(k - 1) * list->f54 + list->f70, panel_width, list->fA4, 0);
        gui_container_add(0x4F00AD, list_widget_row_panel_id((s32)list, k));
    }
    gui_sprite_create(0x4F00AF, 0x706EC8FF, 0.5f, 0.5f, 1.0f, 0.1f, 0);
    gui_container_add(0x4F00AE, 0x4F00AF);
    gui_model_create(0x4F00B0, 0x80, 0x331465B7, 0.5f, 0.5f, 1.0f, 0.6f, list->f6C);
    gui_model_create(0x4F00B1, 0x80, 0x331465B7, 0.5f, 0.5f, 1.0f, -0.6f, list->f6C);
    gui_container_add_two(0x4F00AE, 0x4F00B0, 0x4F00B1);
    gui_sprite_create(0x4F00B3, 0x70000000, 0.5f, 0.5f, 0.25f, 0.25f, 0);
    gui_element_set_visible_by_id(0x4F00B3, 0);
    gui_container_add(0x4F00A8, 0x4F00B3);
    gui_slot_assign(list->f18, 0x4F00A8);
}
/* localdecomp:end func_003B9EC8 */
