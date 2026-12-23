#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/list_menu_get.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void save_screen_request_close(void);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 save_screen_close_requested();
extern void save_screen_clear_close_request();
extern void list_widget_update(void *, s32);
extern s32 *list_widget_get(s32);
extern s32 list_widget_selected_row(s32 *);
extern s32 list_widget_setup();
extern void list_widget_set_highlight(s32 *arg0, float float1, float float2, float float3, float float4, float float5);
extern void list_widget_set_rect(void *, f32, f32, f32, f32);
extern void list_widget_set_panel_style(void *, s32, f32, f32, f32);
extern void list_widget_set_column_alignment();
extern s32 list_widget_cell(void *, s32, s32);
extern void title_fit_by_text_id();
extern s32 save_screen_close_requested(void);
extern void save_screen_clear_close_request(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B9F88 */
typedef struct { u8 b[0xB4]; } ListWidgetStorage;
extern ListWidgetStorage list_menu_pool[];
__asm__(".extern D_001DA1A8, 4");
extern s32 list_menu_pool_ready;
extern void list_widget_construct(ListWidgetStorage *);
/* Returns list menu idx (0 to 3), initializing all four on the first call. */
s32 *list_widget_get(s32 idx) {
    s32 i;
    ListWidgetStorage *list;
    if (list_menu_pool_ready == 0) {
        list = list_menu_pool;
        i = 3;
        do { list_widget_construct(list); i--; list++; } while (i != -1);
        list_menu_pool_ready = 1;
    }
    return (s32 *)&list_menu_pool[idx];
}
/* localdecomp:end func_003B9F88 */

/* localdecomp:start func_003BA010 */
/* Returns the selected row of the list: top row plus cursor row. */
s32 list_widget_selected_row(s32 *list) {
    return list[1] + list[2];
}
/* localdecomp:end func_003BA010 */

/* localdecomp:start func_003BA020 */
typedef struct { s32 buffer_size; s32 cell_buffer; s32 parent_id; s32 row_count; s32 visible_rows; s32 column_count; f32 text_scale; f32 top_y; f32 row_spacing; f32 a24[4]; f32 a34[4]; f32 a44[4]; } ListWidgetParams;
typedef struct { u8 f0; u8 p1[3]; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C; f32 a20[4]; f32 a30[4]; f32 a40[4]; f32 f50; f32 f54; s32 f58; u8 p5C[0x4C]; u8 fA8; u8 fA9; u8 pAA[2]; f32 fAC; s32 fB0; } ListWidget;
extern void list_widget_build();
extern void fill_words();
extern void list_widget_set_colors();
/* Sets up a list from a description: size, position, text scale and column layout, then builds
   its widgets, clears the cell buffer and sets every cell's state to 0 with the default colors.
   Returns 0 without building if the cells do not fit the buffer (it still clears rows x columns
   bytes at the list's current buffer). */
s32 list_widget_setup(ListWidget *list, ListWidgetParams *desc) {
    s32 cell_bytes;
    s32 ok = 1;
    s32 column, row, k;
    list->fA8 = 0;
    list->fA9 = 0;
    { s32 t = desc->row_count * 0x44; cell_bytes = desc->column_count * t; }
    if (cell_bytes >= desc->buffer_size) {
        ok = 0;
    } else {
        list->f4 = 0;
        list->f8 = 0;
        list->fC = desc->row_count;
        list->f10 = desc->visible_rows;
        list->f14 = desc->column_count;
        list->f18 = desc->parent_id;
        list->f1C = 0;
        for (k = 0; k < 4; k++) {
            list->a20[k] = desc->a24[k];
            list->a30[k] = desc->a44[k];
            list->a40[k] = desc->a34[k];
        }
        list->f50 = desc->top_y;
        list->f54 = desc->row_spacing;
        list->fAC = desc->text_scale;
        list->fB0 = desc->cell_buffer;
        list_widget_build(list);
        list->f0 = 1;
    }
    fill_words(list->fB0, 0, cell_bytes);
    for (column = 0; column < list->f14; column++) {
        for (row = 0; row < list->fC; row++) {
            *(s32 *)((u8 *)list_widget_cell(list, column, row) + 0x40) = 0;
        }
    }
    list_widget_set_colors(list, 0x8066CCFF, 0x80808080, 0x666690CC, 0x80FFFFFF);
    list->f58 = 0;
    return ok;
}
/* localdecomp:end func_003BA020 */

/* localdecomp:start func_003BA1E8 */
/* Returns the address of the cell at (column, row): 0x44 bytes holding the text and, at +0x40,
   the cell state. */
s32 list_widget_cell(void *list, s32 column, s32 row) {
    return *(s32 *)((u8 *)list + 0xB0) + (*(s32 *)((u8 *)list + 0x14) * row + column) * 0x44;
}
/* localdecomp:end func_003BA1E8 */

/* localdecomp:start func_003BA208 */
/* Returns the widget id of the text in the given column and on-screen row slot. */
s32 list_widget_text_id(void *list, s32 column, s32 slot) {
    slot += 0x4F0000;
    return column * (*(s32 *)((u8 *)list + 0x14) * *(s32 *)((u8 *)list + 0x10)) + slot;
}
/* localdecomp:end func_003BA208 */

/* localdecomp:start func_003BA228 */
/* Returns the widget id of the bar behind on-screen row slot a1. */
s32 list_widget_row_panel_id(s32 list, s32 slot) {
    return slot + 0x4F0048;
}
/* localdecomp:end func_003BA228 */

/* localdecomp:start func_003BA238 */
/* Returns the widget id of the container for column a1. */
s32 list_widget_column_id(s32 list, s32 column) {
    return column + 0x4F00A9;
}
/* localdecomp:end func_003BA238 */

/* localdecomp:start func_003BA248 */
extern s32 gui_slot_release_current_page();
 
/* Removes the list's widgets if they are built. Returns 1 if it did. */
s32 list_widget_release(u8 *list) {
    s32 removed = 0;
    if (list[0] != 0) {
        list[0] = 0;
        gui_slot_release_current_page(*(s32 *)(list + 0x18));
        removed = 1;
    }
    return removed;
}
/* localdecomp:end func_003BA248 */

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
/* localdecomp:start func_003BA280 */
/* Builds the list's widgets under its parent: a root panel, one container per column with a text
   widget per row slot (two more than are visible, for scrolling), the row bars, the highlight
   bar, two mirrored arrow images and a dim backdrop. */
void list_widget_build(ListWidgetBuildView *list) {
    s32 column, slot;
    u32 bar;
    f32 bar_width;
    list_widget_release((u8 *)list);
    gui_container_create_by_id(0x4F00A8);
    gui_element_set_size_by_id(0x4F00A8, 0.5f, 0.5f);
    gui_container_set_clip(0x4F00A8, 1);
    gui_container_create_by_id(0x4F00AE);
    gui_container_add(0x4F00A8, 0x4F00AE);
    for (column = 0; column < list->f14; column++) {
        gui_container_create_by_id(list_widget_column_id((s32)list, column));
        gui_container_add(0x4F00A8, list_widget_column_id((s32)list, column));
        for (slot = 0; slot < list->f10 + 2; slot++) {
            gui_text_create(list_widget_text_id(list, column, slot), list_widget_cell(list, column, slot), 0x8066CCFF, list->a20[column], list->f50 + (f32)slot * list->f54, list->fAC, list->fAC);
            gui_text_set_fit(list_widget_text_id(list, column, slot), list->a40[column], list->a30[column]);
            gui_text_set_shrink_to_fit_by_id(list_widget_text_id(list, column, slot), 1);
            gui_element_set_shadow_enabled(list_widget_text_id(list, column, slot), 1);
            gui_container_add(list_widget_column_id((s32)list, column), list_widget_text_id(list, column, slot));
        }
    }
    bar_width = list->f60 - list->fA0;
    if (bar_width < 0.0f) bar_width = 0.0f;
    gui_container_create_by_id(0x4F00AD);
    gui_container_add(0x4F00A8, 0x4F00AD);
    list->f9C = list->f10 + 3;
    for (bar = 0; bar < list->f9C; bar++) {
        gui_sprite_create(list_widget_row_panel_id((s32)list, bar), 0x331465B7, list->f5C, list->f50 + (f32)(bar - 1) * list->f54 + list->f70, bar_width, list->fA4, 0);
        gui_container_add(0x4F00AD, list_widget_row_panel_id((s32)list, bar));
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
/* localdecomp:end func_003BA280 */

/* localdecomp:start func_003BA6F8 */
/* Sets the four text colors used for cell states 0 to 3. */
void list_widget_set_colors(void *list, s32 color0, s32 color1, s32 color2, s32 color3) {
    *(s32 *)((u8 *)list + 0x8c) = color0;
    *(s32 *)((u8 *)list + 0x90) = color1;
    *(s32 *)((u8 *)list + 0x94) = color2;
    *(s32 *)((u8 *)list + 0x98) = color3;
}
/* localdecomp:end func_003BA6F8 */

/* localdecomp:start func_003BA710 */
extern s32 list_widget_text_id(void *, s32, s32);
extern s32 gui_element_set_alignment(s32, s32, s32);
typedef struct { u8 p[0x10]; s32 n; } ListWidgetRowCount;
/* Calls `gui_element_set_alignment` with (1, 3) on every row slot of column 0 and (2, 3) on every row slot of
   column 1, probably setting their text alignment. */
void list_widget_set_column_alignment(ListWidgetRowCount *list) {
    s32 i, slot_count;
    for (i = 0; ; ) {
        slot_count = list->n + 2;
        if (i >= slot_count) break;
        gui_element_set_alignment(list_widget_text_id(list, 0, i), 1, 3);
        gui_element_set_alignment(list_widget_text_id(list, 1, i), 2, 3);
        i++;
    }
}
/* localdecomp:end func_003BA710 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003BA7A0);

/* localdecomp:start func_003BA7A8 */
extern s32 gui_element_set_visible_by_id(s32 arg0, s32 arg1);
/* Applies the list's arrows-visible byte (+0xA8) to both arrow images. */
void list_widget_show_highlight_ends(u8 *list) {
    gui_element_set_visible_by_id(0x4F00B0, list[0xA8]);
    gui_element_set_visible_by_id(0x4F00B1, list[0xA8]);
}
/* localdecomp:end func_003BA7A8 */

/* localdecomp:start func_003BA7E8 */
extern s32 list_widget_row_panel_id(s32, s32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_visible_by_id(s32, s32);
typedef struct { u8 p0[0x10]; s32 x10; u8 p14[0x4C]; f32 x60; u8 p64[0x10]; u8 x74; u8 p75[0x2B]; f32 xA0; f32 xA4; } S_4F;
/* Resizes the row bars (width is the highlight width less the inset) and shows or hides them. */
void list_widget_update_panels(S_4F *list) {
    f32 bar_width = list->x60 - list->xA0;
    s32 i;
    if (bar_width < 0.0f) bar_width = 0.0f;
    for (i = 0; i < list->x10 + 2; i++) {
        gui_element_set_size_by_id(list_widget_row_panel_id((s32)list, i), bar_width, list->xA4);
        gui_element_set_visible_by_id(list_widget_row_panel_id((s32)list, i), list->x74);
    }
}
/* localdecomp:end func_003BA7E8 */

/* localdecomp:start func_003BA898 */
/* Sets the row bar style: whether they show, their x offset, height and width inset. */
void list_widget_set_panel_style(void *list, s32 visible, f32 x_offset, f32 height, f32 inset) {
    *(f32 *)((u8 *)list + 0x70) = x_offset;
    *(f32 *)((u8 *)list + 0xa4) = height;
    *(f32 *)((u8 *)list + 0xa0) = inset;
    *((u8 *)list + 0x74) = visible;
}
/* localdecomp:end func_003BA898 */

/* localdecomp:start func_003BA8B0 */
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

/* Updates the list each frame: advances the scroll animation, lays out and refreshes the cells
   and row bars, takes pad input when not scrolling, and applies the panel, backdrop, arrow and
   highlight placement. */
void list_widget_update(void *list, s32 buttons) {
    list_widget_show_highlight_ends(list);
    list_widget_animate_scroll(list);
    list_widget_finish_scroll(list);
    list_widget_position_rows(list);
    list_widget_refresh_cells(list);
    list_widget_update_panels(list);
    gui_highlight_step_pulse();
    if ((*(s32 *)((u8 *)(list) + 0x1C)) == 0) {
        list_widget_handle_input(list, buttons);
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
/* localdecomp:end func_003BA8B0 */

/* localdecomp:start func_003BA9C0 */
/* Moves the scroll offset by one frame's step: down for states 1 and 3, up for 2 and 4, with 3
   and 4 four times faster. */
void list_widget_animate_scroll(void *list) {
    f32 step;
    f32 direction;
    s32 scroll_state;

    scroll_state = (*(s32 *)((u8 *)(list) + 0x1C));
    step = 0.0048076925f;
    switch (scroll_state) {                              /* irregular */
    case 1:
        direction = -1.0f;
        break;
    case 3:
        direction = -1.0f;
        step = 0.01923077f;
        break;
    case 2:
        direction = 1.0f;
        break;
    case 4:
        direction = 1.0f;
        step = 0.01923077f;
        break;
    default:
        direction = 0.0f;
        break;
    }
    (*(f32 *)((u8 *)(list) + 0x58)) = (f32) ((*(f32 *)((u8 *)(list) + 0x58)) + (direction * step));
}
/* localdecomp:end func_003BA9C0 */

/* localdecomp:start func_003BAA88 */
/* Ends a scroll once the offset exceeds one row spacing: moves the top row by one in the scroll
   direction, keeps it in range and resets the offset and state. */
void list_widget_finish_scroll(void *list)
{
  f32 row_spacing;
  f32 offset;
  s32 prev_top;
  s32 next_top;
  s32 scroll_state;
  s32 row_count;
  s32 clamped_top;
  s32 new_top;
  offset = *((f32 *) (((u8 *) list) + 0x58));
  row_spacing = *((f32 *) (((u8 *) list) + 0x54));
  if ((row_spacing < offset) || (offset < (-row_spacing)))
  {
    scroll_state = *((s32 *) (((u8 *) list) + 0x1C));
    switch (scroll_state)
    {
      case 3:

      case 1:
        next_top = (*((s32 *) (((u8 *) list) + 4))) + 1;
        *((s32 *) (((u8 *) list) + 4)) = next_top;
        new_top = next_top;
        break;

      default:
        prev_top = (*((s32 *) (((u8 *) list) + 4))) - 1;
        *((s32 *) (((u8 *) list) + 4)) = prev_top;
        new_top = prev_top;
        break;

    }

    row_count = *((s32 *) (((u8 *) list) + 0xC));
    clamped_top = (new_top > (-1)) ? (new_top) : (0);
    *((f32 *) (((u8 *) list) + 0x58)) = 0.0f;
    *((s32 *) (((u8 *) list) + 0x1C)) = 0;
    *((s32 *) (((u8 *) list) + 4)) = (s32) ((clamped_top < row_count) ? (clamped_top) : (row_count - 1));
  }
}
/* localdecomp:end func_003BAA88 */

/* localdecomp:start func_003BAB28 */
/* Keeps the top row below the row count. */
void list_widget_clamp_top_row(s32 *list) {
    s32 row_count = list[3];
    if (list[1] >= row_count) {
        list[1] = row_count - 1;
    }
}
/* localdecomp:end func_003BAB28 */

/* localdecomp:start func_003BAB48 */
typedef struct {
    u8 p0[0x10]; s32 visible_rows; s32 column_count; u8 p18[8]; f32 column_x[12];
    f32 top_y; f32 row_spacing; f32 scroll_offset; f32 highlight_x; u8 p60[0x10]; f32 bar_x_offset; u8 p74[4]; f32 highlight_y_offset; u8 p7C[0x20]; u32 bar_count;
} ListWidgetTextLayout;
/* Positions every cell text widget, and the row bars, from the list's top y, scroll offset and
   row spacing. */
void list_widget_position_rows(void *list) {
    ListWidgetTextLayout *menu = list;
    s32 column;
    s32 slot;
    u32 bar;
    f32 y;
    for (column = 0; column < menu->column_count; column++) {
        y = menu->top_y + menu->scroll_offset - menu->row_spacing;
        for (slot = 0; slot < menu->visible_rows + 2; slot++) {
            gui_element_set_position_by_id(list_widget_text_id(menu, column, slot), menu->column_x[column], y + menu->row_spacing * slot - menu->highlight_y_offset);
        }
        if (column == 0) {
            for (bar = 0; bar < menu->bar_count; bar++) {
                gui_element_set_position_by_id(list_widget_row_panel_id((s32)menu, bar), menu->highlight_x, y + (f32)(bar - 1) * menu->row_spacing + menu->bar_x_offset);
            }
        }
    }
}
/* localdecomp:end func_003BAB48 */

/* localdecomp:start func_003BACD8 */
extern void level_sound_play(s32, s32, s32);
extern void gui_highlight_apply_pulse(s32);
typedef struct {
    u8 p0[4]; s32 top_row; s32 cursor; s32 row_count; s32 visible_rows; u8 p14[8]; s32 scroll_state; u8 p20[0x30];
    f32 f50; f32 f54; u8 p58[4]; f32 highlight_x; u8 p60[8]; f32 arrow_offset; u8 p6C[0xC]; f32 highlight_y_offset;
} ListWidgetCursorView;
typedef struct { u8 p[0x40]; s32 state; } ListCellStateView;
/* Handles up (0x1000) and down (0x4000): moves the cursor past cells in state 4, starts a scroll
   when it leaves the visible rows, plays a sound, then moves the highlight and arrows to the
   cursor. */
void list_widget_handle_input(void *list, s32 buttons) {
    ListWidgetCursorView *menu = list;
    f32 top_y = menu->f50;
    f32 row_spacing = menu->f54;
    f32 y;
    if (buttons & 0x1000) {
        s32 n, j, d;
        n = menu->top_row + menu->cursor;
        j = n - 1;
        if (n > 0) {
            while (j > 0 && ((ListCellStateView *)list_widget_cell(menu, 0, j))->state == 4) j--;
            if (((ListCellStateView *)list_widget_cell(menu, 0, j))->state != 4) {
                d = n - j;
                if (d <= menu->cursor + 1) {
                    menu->cursor = j - menu->top_row;
                } else {
                    s32 t;
                    t = menu->top_row + 1;
                    menu->top_row = t - (d - menu->cursor);
                    menu->cursor = -1;
                }
            }
        }
        ((s32 (*)(s32, s32, s32))level_sound_play)(3, 0, 0);
        if (menu->cursor < 0) {
            menu->cursor = 0;
            if (menu->top_row - 1 >= 0) menu->scroll_state = 2;
        }
    } else if (buttons & 0x4000) {
        s32 n, j, d;
        n = menu->top_row + menu->cursor;
        j = n + 1;
        if (n < menu->row_count - 1) {
            while (j < menu->row_count - 1 && ((ListCellStateView *)list_widget_cell(menu, 0, j))->state == 4) j++;
            if (((ListCellStateView *)list_widget_cell(menu, 0, j))->state != 4) {
                d = j - n;
                if (d <= menu->visible_rows - menu->cursor) {
                    menu->cursor = j - menu->top_row;
                } else {
                    menu->cursor = menu->visible_rows;
                    menu->top_row = j - menu->visible_rows;
                }
            }
        }
        ((s32 (*)(s32, s32, s32))level_sound_play)(3, 0, 0);
        if (menu->visible_rows - 1 < menu->cursor) {
            menu->cursor = menu->visible_rows - 1;
            {
                s32 t = menu->top_row + 1;
                if (!(menu->row_count - menu->visible_rows < t)) menu->scroll_state = 1;
            }
        }
    }
    y = top_y + (f32)menu->cursor * row_spacing;
    gui_element_set_position_by_id(0x4F00B0, menu->highlight_x, y - menu->arrow_offset);
    gui_element_set_position_by_id(0x4F00AF, menu->highlight_x, y - menu->highlight_y_offset);
    gui_element_set_position_by_id(0x4F00B1, menu->highlight_x, y + menu->arrow_offset);
    gui_highlight_apply_pulse(0x4F00AF);
}
/* localdecomp:end func_003BACD8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003BAF60);

/* localdecomp:start func_003BAF68 */
/* Sets the highlight bar's x, width and height and the arrows' offset and `gui_model_set_frame_by_id` value,
   and resets the highlight's y offset. */
void list_widget_set_highlight(s32 *list, float x, float width, float height, float arrow_offset, float arrow_value) {
    float *floatPtr = (float *)list;
    
    floatPtr[24] = width; // $f13 -> 0x60
    floatPtr[25] = height; // $f14 -> 0x64
    floatPtr[26] = arrow_offset; // $f15 -> 0x68
    floatPtr[27] = arrow_value; // $f16 -> 0x6c
    floatPtr[23] = x; // $f12 -> 0x5c
    
    list[30] = 0;          // $zero -> 0x78
}
/* localdecomp:end func_003BAF68 */

/* localdecomp:start func_003BAF88 */
/* Sets the list panel's position and size. */
void list_widget_set_rect(void *list, f32 x, f32 y, f32 width, f32 height) {
    *(f32 *)((u8 *)list + 0x7c) = x;
    *(f32 *)((u8 *)list + 0x80) = y;
    *(f32 *)((u8 *)list + 0x84) = width;
    *(f32 *)((u8 *)list + 0x88) = height;
}
/* localdecomp:end func_003BAF88 */

typedef struct { u8 p0[0x40]; s32 f40; } ListCellColorState;
typedef struct { u8 p0[0x8C]; s32 f8C; s32 f90; s32 f94; s32 f98; } ListWidgetColors;
extern s32 gui_element_set_colour_by_id();
/* localdecomp:start func_003BAFA0 */
extern s32 list_widget_text_id();
/* Colors the text widget at (column b, slot c) according to the state of the cell at (column b,
   row d): states 1 and 4 share a color. */
void list_widget_color_cell(ListWidgetColors *list, s32 column, s32 slot, s32 row) {
    s32 widget_id;
    switch (((ListCellColorState *)list_widget_cell(list, column, row))->f40) {
    case 0:
        widget_id = list_widget_text_id(list, column, slot);
        gui_element_set_colour_by_id(widget_id, list->f8C);
        break;
    case 1:
        widget_id = list_widget_text_id(list, column, slot);
        gui_element_set_colour_by_id(widget_id, list->f90);
        break;
    case 2:
        widget_id = list_widget_text_id(list, column, slot);
        gui_element_set_colour_by_id(widget_id, list->f94);
        break;
    case 3:
        widget_id = list_widget_text_id(list, column, slot);
        gui_element_set_colour_by_id(widget_id, list->f98);
        break;
    case 4:
        widget_id = list_widget_text_id(list, column, slot);
        gui_element_set_colour_by_id(widget_id, list->f90);
        break;
    }
}
/* localdecomp:end func_003BAFA0 */

/* localdecomp:start func_003BB090 */
typedef struct { u8 p0[4]; s32 f4; u8 p8[4]; s32 fC; s32 f10; s32 f14; } ListWidgetRefreshView;
extern s32 gui_element_set_flags_by_id();
extern s32 gui_element_set_text_by_id();
extern void list_widget_clamp_top_row(s32 *);
/* Refreshes the cell widgets after scrolling: each column's slots get the text and color of the
   rows from one above the top row to one below the last visible, and slots with no row are
   hidden. */
void list_widget_refresh_cells(void *list) {
    ListWidgetRefreshView *menu = (ListWidgetRefreshView *)list;
    s32 column;
    s32 row;
    s32 rows_left;
    s32 slot;
    s32 t;
    list_widget_clamp_top_row((s32 *)menu);
    for (column = 0; column < menu->f14; column++) {
        {
            row = menu->f4;
            t = row - 1;
            rows_left = menu->f10;
            if (t <= -1) t = 0;
            slot = list_widget_text_id(menu, column, 0);
            gui_element_set_text_by_id(slot, list_widget_cell(menu, column, t));
            list_widget_color_cell(menu, column, 0, t);
            if (row != 0) {
                gui_element_set_flags_by_id(list_widget_text_id(menu, column, 0), 1, 1);
            } else {
                gui_element_set_flags_by_id(list_widget_text_id(menu, column, 0), 1, 0);
            }
            slot = 1;
            if (rows_left > 0) {
                do {
                    if (row >= 0 && row < menu->fC) {
                        gui_element_set_flags_by_id(list_widget_text_id(menu, column, slot), 1, 1);
                        t = list_widget_text_id(menu, column, slot);
                        gui_element_set_text_by_id(t, list_widget_cell(menu, column, row));
                        list_widget_color_cell(menu, column, slot, row);
                    } else {
                        gui_element_set_flags_by_id(list_widget_text_id(menu, column, slot), 1, 0);
                    }
                    slot++;
                    rows_left--;
                    row++;
                } while (rows_left > 0);
            }
            if (row != menu->fC) {
                gui_element_set_flags_by_id(list_widget_text_id(menu, column, slot), 1, 1);
                if (row >= menu->fC) row--;
                t = list_widget_text_id(menu, column, slot);
                gui_element_set_text_by_id(t, list_widget_cell(menu, column, row));
                list_widget_color_cell(menu, column, slot, row);
            } else {
                gui_element_set_flags_by_id(list_widget_text_id(menu, column, slot), 1, 0);
            }
        }
    }
}
/* localdecomp:end func_003BB090 */

/* localdecomp:start func_003BB308 */
extern s32 text_get(s32);
extern void gui_title_fit(s32, s32, s32);
/* Looks up string a and passes it to `gui_title_fit` to get a text scale and width value. */
void title_fit_by_text_id(s32 string_id, s32 scale_out, s32 value_out) {
    gui_title_fit(text_get(string_id), scale_out, value_out);
}
/* localdecomp:end func_003BB308 */

extern s32 font_string_width(f32, s32, s32);
extern f32 lerp(f32, f32, f32);
extern f32 gui_screen_width;
/* localdecomp:start func_003BB348 */
extern s32 font_string_width(f32, s32, s32);
extern f32 lerp(f32, f32, f32);
extern f32 gui_screen_width;
/* For a string, writes a text scale of 1.2, reduced if the text would be wider than 0.49 of the
   screen, and a second value from 6 to 11 interpolated from that width. Does nothing for a null
   string. */
void gui_title_fit(s32 text, s32 pp, s32 qq) {
    f32 *scale_out = (f32 *)pp;
    f32 *value_out = (f32 *)qq;
    f32 r;
    f32 width_ratio;
    f32 scale;
    f32 max_ratio;
    f32 lo;
    f32 hi;
    if (text != 0) {
        max_ratio = 0.49f;
        width_ratio = (f32)font_string_width(1.2f, text, -1) / gui_screen_width;
        scale = 1.2f;
        lo = 6.0f;
        hi = 11.0f;
        if (max_ratio < width_ratio) {
            scale = 0.588000059f / width_ratio;
            width_ratio = max_ratio;
        }
        r = lerp(lo, hi, (width_ratio - 0.0f) / max_ratio);
        *value_out = r;
        if (hi < r) {
            *value_out = hi;
        } else if (r < lo) {
            *value_out = lo;
        }
        *scale_out = scale;
    }
}
/* localdecomp:end func_003BB348 */

extern s32 menu_close_requested[];

/* localdecomp:start func_003BB468 */
extern s32 menu_close_requested_003BB468;
/* Sets the byte flag `menu_close_requested`. */
void save_screen_request_close(void) {
    *(u8 *)&menu_close_requested_003BB468 = 1;
}
/* localdecomp:end func_003BB468 */

/* localdecomp:start func_003BB478 */
extern u8 menu_close_requested_003BB478;
/* Returns the byte flag `menu_close_requested`. */
s32 save_screen_close_requested(void) {
    return menu_close_requested_003BB478;
}
/* localdecomp:end func_003BB478 */

/* localdecomp:start func_003BB480 */
extern u8 menu_close_requested_003BB480;
/* Clears the byte flag `menu_close_requested`. */
void save_screen_clear_close_request(void) {
    menu_close_requested_003BB480 = 0;
}
/* localdecomp:end func_003BB480 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003BB488);
