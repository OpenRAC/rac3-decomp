#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/list_menu_get.h"
#include "structs/boot_elf_records.h"
#include "structs/frontbin_records.h"
#include "structs/shared_ui_records.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void save_screen_request_close(void);
extern s32 save_screen_close_requested();
extern void save_screen_clear_close_request();
extern s32 *list_widget_get(s32);
extern s32 list_widget_selected_row(s32 *);
extern s32 list_widget_setup();
extern void list_widget_set_column_alignment();
extern void title_fit_by_text_id();
extern s32 save_screen_close_requested(void);
extern void save_screen_clear_close_request(void);
/* --- end of declarations from other files --- */

extern void list_widget_update(struct ListWidgetRecord *, s32);
extern void list_widget_set_highlight(struct ListWidgetRecord3 *arg0, float float1, float float2, float float3, float float4, float float5);
extern void list_widget_set_rect(struct ListWidgetRecord3 *, f32, f32, f32, f32);
extern void list_widget_set_panel_style(struct ListWidgetRecord3 *, s32, f32, f32, f32);
extern s32 list_widget_cell(struct ListWidgetSetRowStateList *, s32, s32);

/* localdecomp:start func_003B9F88 */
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
typedef struct {
    /* 0x00 */ s32 buffer_size;
    /* 0x04 */ s32 cell_buffer;
    /* 0x08 */ s32 parent_id;
    /* 0x0C */ s32 row_count;
    /* 0x10 */ s32 visible_rows;
    /* 0x14 */ s32 column_count;
    /* 0x18 */ f32 text_scale;
    /* 0x1C */ f32 top_y;
    /* 0x20 */ f32 row_spacing;
    /* 0x24 */ f32 column_x[4];
    /* 0x34 */ f32 unk_34[4];
    /* 0x44 */ f32 unk_44[4];
} ListWidgetParams;
extern void list_widget_build();
extern void fill_words();
extern void list_widget_set_colors();

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s32 unk_40;
} ListMenuGetRow;

/* Sets up a list from a description: size, position, text scale and column layout, then builds
   its widgets, clears the cell buffer and sets every cell's state to 0 with the default colors.
   Returns 0 without building if the cells do not fit the buffer (it still clears rows x columns
   bytes at the list's current buffer). */
s32 list_widget_setup(ListWidget *list, ListWidgetParams *desc) {
    s32 cell_bytes;
    s32 ok = 1;
    s32 column, row, k;
    list->unk_A8 = 0;
    list->unk_A9 = 0;
    { s32 t = desc->row_count * 0x44; cell_bytes = desc->column_count * t; }
    if (cell_bytes >= desc->buffer_size) {
        ok = 0;
    } else {
        list->top_row = 0;
        list->cursor = 0;
        list->row_count = desc->row_count;
        list->visible_rows = desc->visible_rows;
        list->column_count = desc->column_count;
        list->parent_id = desc->parent_id;
        list->scroll_state = 0;
        for (k = 0; k < 4; k++) {
            list->unk_20[k] = desc->column_x[k];
            list->unk_30[k] = desc->unk_44[k];
            list->unk_40[k] = desc->unk_34[k];
        }
        list->top_y = desc->top_y;
        list->row_spacing = desc->row_spacing;
        list->text_scale = desc->text_scale;
        list->cell_buffer = desc->cell_buffer;
        list_widget_build(list);
        list->unk_00 = 1;
    }
    fill_words(list->cell_buffer, 0, cell_bytes);
    for (column = 0; column < list->column_count; column++) {
        for (row = 0; row < list->row_count; row++) {
            ((ListMenuGetRow *)list_widget_cell(list, column, row))->unk_40 = 0;
        }
    }
    list_widget_set_colors(list, 0x8066CCFF, 0x80808080, 0x666690CC, 0x80FFFFFF);
    list->unk_58 = 0;
    return ok;
}
/* localdecomp:end func_003BA020 */

/* localdecomp:start func_003BA1E8 */
/*
 * Returns the address of the cell at (column, row): 0x44 bytes holding the text and, the cell
 * state.
 */
s32 list_widget_cell(struct ListWidgetSetRowStateList *list, s32 column, s32 row) {
    return list->unk_B0 + (list->unk_14 * row + column) * 0x44;
}
/* localdecomp:end func_003BA1E8 */

/* localdecomp:start func_003BA208 */
/* Returns the widget id of the text in the given column and on-screen row slot. */
s32 list_widget_text_id(struct ListWidgetSetColumnFontList *list, s32 column, s32 slot) {
    slot += 0x4F0000;
    return column * (list->unk_14 * list->unk_10) + slot;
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
s32 list_widget_release(struct ListWidgetReleaseList *list) {
    s32 removed = 0;
    if (list->unk_00 != 0) {
        list->unk_00 = 0;
        gui_slot_release_current_page(list->slot);
        removed = 1;
    }
    return removed;
}
/* localdecomp:end func_003BA248 */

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
#ifdef VERSION_ASIA
extern s32 func_003BA248(u8 *p);
extern void func_003E9808();
extern s32 func_003E89E8(s32, s32);
extern s32 func_003BA238(s32 a0, s32 a1);
extern s32 func_003E93A0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003BA208(void *p, s32 x, s32 y);
extern s32 func_003E8C50(s32, f32, f32);
extern s32 func_003E8D10(s32, s32);
extern s32 func_003E7E80(s32, s32);
extern s32 func_003BA228(s32 a0, s32 a1);
extern s32 func_003E92A8(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E8DC0(s32, s32, s32);
extern s32 func_003E7DD0(s32, s32);
extern s32 func_003E8700(s32, s32);
extern s32 gui_text_set_flag_by_id(s32, s32, s32);
void list_widget_build(ListWidgetBuildView *list) {
    s32 column, row;
    u32 k;
    f32 panel_width;
    func_003BA248((u8 *)list);
    func_003E9808(0x4F00A8);
    gui_element_set_size_by_id(0x4F00A8, 0.5f, 0.5f);
    gui_container_set_clip(0x4F00A8, 1);
    func_003E9808(0x4F00AE);
    func_003E89E8(0x4F00A8, 0x4F00AE);
    for (column = 0; column < list->unk_14; column++) {
        func_003E9808(func_003BA238((s32)list, column));
        func_003E89E8(0x4F00A8, func_003BA238((s32)list, column));
        for (row = 0; row < list->unk_10 + 2; row++) {
            func_003E93A0(func_003BA208(list, column, row), func_003BA1E8(list, column, row), 0x8066CCFF, list->unk_20[column], list->unk_50 + (f32)row * list->unk_54, list->unk_AC, list->unk_AC);
            gui_text_set_flag_by_id(func_003BA208(list, column, row), 2, 0);
            func_003E8C50(func_003BA208(list, column, row), list->unk_40[column], list->unk_30[column]);
            func_003E8D10(func_003BA208(list, column, row), 1);
            func_003E7E80(func_003BA208(list, column, row), 1);
            func_003E89E8(func_003BA238((s32)list, column), func_003BA208(list, column, row));
        }
    }
    panel_width = list->unk_60 - list->unk_A0;
    if (panel_width < 0.0f) panel_width = 0.0f;
    func_003E9808(0x4F00AD);
    func_003E89E8(0x4F00A8, 0x4F00AD);
    list->unk_9C = list->unk_10 + 3;
    for (k = 0; k < list->unk_9C; k++) {
        gui_sprite_create(func_003BA228((s32)list, k), 0x331465B7, list->image, list->unk_50 + (f32)(k - 1) * list->unk_54 + list->unk_70, panel_width, list->width, 0);
        func_003E89E8(0x4F00AD, func_003BA228((s32)list, k));
    }
    gui_sprite_create(0x4F00AF, 0x706EC8FF, 0.5f, 0.5f, 1.0f, 0.1f, 0);
    func_003E89E8(0x4F00AE, 0x4F00AF);
    func_003E92A8(0x4F00B0, 0x80, 0x331465B7, 0.5f, 0.5f, 1.0f, 0.6f, list->frame);
    func_003E92A8(0x4F00B1, 0x80, 0x331465B7, 0.5f, 0.5f, 1.0f, -0.6f, list->frame);
    func_003E8DC0(0x4F00AE, 0x4F00B0, 0x4F00B1);
    gui_sprite_create(0x4F00B3, 0x70000000, 0.5f, 0.5f, 0.25f, 0.25f, 0);
    func_003E7DD0(0x4F00B3, 0);
    func_003E89E8(0x4F00A8, 0x4F00B3);
    func_003E8700(list->slot, 0x4F00A8);
}
#else
/* Builds the list's widgets under its parent: a root panel, one container per column with a text
   widget per row slot (two more than are visible, for scrolling), the row bars, the highlight
   bar, two mirrored arrow images and a dim backdrop. */
void list_widget_build(ListWidgetBuildView *list) {
    s32 column, slot;
    u32 bar;
    f32 bar_width;
    list_widget_release(list);
    gui_container_create_by_id(0x4F00A8);
    gui_element_set_size_by_id(0x4F00A8, 0.5f, 0.5f);
    gui_container_set_clip(0x4F00A8, 1);
    gui_container_create_by_id(0x4F00AE);
    gui_container_add(0x4F00A8, 0x4F00AE);
    for (column = 0; column < list->unk_14; column++) {
        gui_container_create_by_id(list_widget_column_id((s32)list, column));
        gui_container_add(0x4F00A8, list_widget_column_id((s32)list, column));
        for (slot = 0; slot < list->unk_10 + 2; slot++) {
            gui_text_create(list_widget_text_id(list, column, slot), list_widget_cell(list, column, slot), 0x8066CCFF, list->unk_20[column], list->unk_50 + (f32)slot * list->unk_54, list->unk_AC, list->unk_AC);
            gui_text_set_fit(list_widget_text_id(list, column, slot), list->unk_40[column], list->unk_30[column]);
            gui_text_set_shrink_to_fit_by_id(list_widget_text_id(list, column, slot), 1);
            gui_element_set_shadow_enabled(list_widget_text_id(list, column, slot), 1);
            gui_container_add(list_widget_column_id((s32)list, column), list_widget_text_id(list, column, slot));
        }
    }
    bar_width = list->unk_60 - list->unk_A0;
    if (bar_width < 0.0f) bar_width = 0.0f;
    gui_container_create_by_id(0x4F00AD);
    gui_container_add(0x4F00A8, 0x4F00AD);
    list->unk_9C = list->unk_10 + 3;
    for (bar = 0; bar < list->unk_9C; bar++) {
        gui_sprite_create(list_widget_row_panel_id((s32)list, bar), 0x331465B7, list->image, list->unk_50 + (f32)(bar - 1) * list->unk_54 + list->unk_70, bar_width, list->width, 0);
        gui_container_add(0x4F00AD, list_widget_row_panel_id((s32)list, bar));
    }
    gui_sprite_create(0x4F00AF, 0x706EC8FF, 0.5f, 0.5f, 1.0f, 0.1f, 0);
    gui_container_add(0x4F00AE, 0x4F00AF);
    gui_model_create(0x4F00B0, 0x80, 0x331465B7, 0.5f, 0.5f, 1.0f, 0.6f, list->frame);
    gui_model_create(0x4F00B1, 0x80, 0x331465B7, 0.5f, 0.5f, 1.0f, -0.6f, list->frame);
    gui_container_add_two(0x4F00AE, 0x4F00B0, 0x4F00B1);
    gui_sprite_create(0x4F00B3, 0x70000000, 0.5f, 0.5f, 0.25f, 0.25f, 0);
    gui_element_set_visible_by_id(0x4F00B3, 0);
    gui_container_add(0x4F00A8, 0x4F00B3);
    gui_slot_assign(list->slot, 0x4F00A8);
}
#endif
/* localdecomp:end func_003BA280 */

/* localdecomp:start func_003BA6F8 */
/* Sets the four text colors used for cell states 0 to 3. */
void list_widget_set_colors(struct ListWidgetSetRecord2 *list, s32 color0, s32 color1, s32 color2, s32 color3) {
    list->color0 = color0;
    list->color1 = color1;
    list->color2 = color2;
    list->color3 = color3;
}
/* localdecomp:end func_003BA6F8 */

/* localdecomp:start func_003BA710 */
extern s32 list_widget_text_id(struct ListWidgetSetColumnFontList *, s32, s32);
extern s32 gui_element_set_alignment(s32, s32, s32);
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
/* Applies the list's arrows-visible byte to both arrow images. */
void list_widget_show_highlight_ends(struct ListWidgetRecord *list) {
    gui_element_set_visible_by_id(0x4F00B0, list->visible_A8);
    gui_element_set_visible_by_id(0x4F00B1, list->visible_A8);
}
/* localdecomp:end func_003BA7A8 */

/* localdecomp:start func_003BA7E8 */
extern s32 list_widget_row_panel_id(s32, s32);
/* Resizes the row bars (width is the highlight width less the inset) and shows or hides them. */
void list_widget_update_panels(ListMenuGetView *list) {
    f32 bar_width = list->unk_60 - list->unk_A0;
    s32 i;
    if (bar_width < 0.0f) bar_width = 0.0f;
    for (i = 0; i < list->unk_10 + 2; i++) {
        gui_element_set_size_by_id(list_widget_row_panel_id((s32)list, i), bar_width, list->height);
        gui_element_set_visible_by_id(list_widget_row_panel_id((s32)list, i), list->visible);
    }
}
/* localdecomp:end func_003BA7E8 */

/* localdecomp:start func_003BA898 */
/* Sets the row bar style: whether they show, their x offset, height and width inset. */
void list_widget_set_panel_style(struct ListWidgetRecord3 *list, s32 visible, f32 x_offset, f32 height, f32 inset) {
    list->x_offset = x_offset;
    list->height_A4 = height;
    list->inset = inset;
    *(&list->visible) = visible;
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

/* Updates the list each frame: advances the scroll animation, lays out and refreshes the cells
   and row bars, takes pad input when not scrolling, and applies the panel, backdrop, arrow and
   highlight placement. */
void list_widget_update(struct ListWidgetRecord *list, s32 buttons) {
    list_widget_show_highlight_ends(list);
    list_widget_animate_scroll(list);
    list_widget_finish_scroll(list);
    list_widget_position_rows(list);
    list_widget_refresh_cells(list);
    list_widget_update_panels(list);
    gui_highlight_step_pulse();
    if ((list->scroll_state) == 0) {
        list_widget_handle_input(list, buttons);
    }
    gui_element_set_position_by_id(0x4F00A8, (list->unk_7C), (list->unk_80));
    gui_element_set_size_by_id(0x4F00A8, (list->width_84), (list->height_88));
    gui_element_set_position_by_id(0x4F00B3, (list->unk_7C), (list->unk_80));
    gui_element_set_size_by_id(0x4F00B3, (list->width_84), (list->height_88));
    gui_element_set_visible_by_id(0x4F00B3, (list->visible_A9));
    gui_model_set_frame_by_id(0x4F00B0, (list->frame));
    gui_model_set_frame_by_id(0x4F00B1, (list->frame));
    gui_element_set_size_by_id(0x4F00AF, (list->width_60), (list->height_64));
}
/* localdecomp:end func_003BA8B0 */

/* localdecomp:start func_003BA9C0 */
/* Moves the scroll offset by one frame's step: down for states 1 and 3, up for 2 and 4, with 3
   and 4 four times faster. */
void list_widget_animate_scroll(struct ListWidgetRecord *list) {
    f32 step;
    f32 direction;
    s32 scroll_state;

    scroll_state = (list->scroll_state);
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
    (list->offset) = (f32) ((list->offset) + (direction * step));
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
  offset = ((struct ListWidgetRecord *) list)->offset;
  row_spacing = ((struct ListWidgetRecord *) list)->row_spacing;
  if ((row_spacing < offset) || (offset < (-row_spacing)))
  {
    scroll_state = ((struct ListWidgetRecord *) list)->scroll_state;
    switch (scroll_state)
    {
      case 3:

      case 1:
        next_top = (((struct ListWidgetRecord *) list)->next_top) + 1;
        ((struct ListWidgetRecord *) list)->next_top = next_top;
        new_top = next_top;
        break;

      default:
        prev_top = (((struct ListWidgetRecord *) list)->next_top) - 1;
        ((struct ListWidgetRecord *) list)->next_top = prev_top;
        new_top = prev_top;
        break;

    }

    row_count = ((struct ListWidgetRecord *) list)->row_count;
    clamped_top = (new_top > (-1)) ? (new_top) : (0);
    ((struct ListWidgetRecord *) list)->offset = 0.0f;
    ((struct ListWidgetRecord *) list)->scroll_state = 0;
    ((struct ListWidgetRecord *) list)->next_top = (s32) ((clamped_top < row_count) ? (clamped_top) : (row_count - 1));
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
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 visible_rows;
    /* 0x14 */ s32 column_count;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ f32 column_x[12];
    /* 0x50 */ f32 top_y;
    /* 0x54 */ f32 row_spacing;
    /* 0x58 */ f32 scroll_offset;
    /* 0x5C */ f32 highlight_x;
    /* 0x60 */ u8 unk_60[0x10];
    /* 0x70 */ f32 bar_x_offset;
    /* 0x74 */ u8 unk_74[4];
    /* 0x78 */ f32 highlight_y_offset;
    /* 0x7C */ u8 unk_7C[0x20];
    /* 0x9C */ u32 bar_count;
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
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 top_row;
    /* 0x08 */ s32 cursor;
    /* 0x0C */ s32 row_count;
    /* 0x10 */ s32 visible_rows;
    /* 0x14 */ u8 unk_14[8];
    /* 0x1C */ s32 scroll_state;
    /* 0x20 */ u8 unk_20[0x30];
    /* 0x50 */ f32 top_y;
    /* 0x54 */ f32 row_spacing;
    /* 0x58 */ u8 unk_58[4];
    /* 0x5C */ f32 highlight_x;
    /* 0x60 */ u8 unk_60[8];
    /* 0x68 */ f32 arrow_offset;
    /* 0x6C */ u8 unk_6C[0xC];
    /* 0x78 */ f32 highlight_y_offset;
} ListWidgetCursorView;
typedef struct {
    /* 0x00 */ u8 p[0x40];
    /* 0x40 */ s32 state;
} ListCellStateView;
/* Handles up (0x1000) and down (0x4000): moves the cursor past cells in state 4, starts a scroll
   when it leaves the visible rows, plays a sound, then moves the highlight and arrows to the
   cursor. */
void list_widget_handle_input(void *list, s32 buttons) {
    ListWidgetCursorView *menu = list;
    f32 top_y = menu->top_y;
    f32 row_spacing = menu->row_spacing;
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
void list_widget_set_highlight(struct ListWidgetRecord3 *list, float x, float width, float height, float arrow_offset, float arrow_value) {
    struct ListWidgetSetFloatPtr *floatPtr = list;
    
    floatPtr->width = width; // $f13 -> 0x60
    floatPtr->height = height; // $f14 -> 0x64
    floatPtr->arrow_offset = arrow_offset; // $f15 -> 0x68
    floatPtr->arrow_value = arrow_value; // $f16 -> 0x6c
    floatPtr->unk_5C = x; // $f12 -> 0x5c
    
    list->unk_78 = 0;          // $zero -> 0x78
}
/* localdecomp:end func_003BAF68 */

/* localdecomp:start func_003BAF88 */
/* Sets the list panel's position and size. */
void list_widget_set_rect(struct ListWidgetRecord3 *list, f32 x, f32 y, f32 width, f32 height) {
    list->unk_7C = x;
    list->unk_80 = y;
    list->width = width;
    list->height_88 = height;
}
/* localdecomp:end func_003BAF88 */

extern s32 gui_element_set_colour_by_id();
/* localdecomp:start func_003BAFA0 */
extern s32 list_widget_text_id();
/* Colors the text widget at (column b, slot c) according to the state of the cell at (column b,
   row d): states 1 and 4 share a color. */
void list_widget_color_cell(ListWidgetColors *list, s32 column, s32 slot, s32 row) {
    s32 widget_id;
    switch (((ListCellColorState *)list_widget_cell(list, column, row))->state) {
    case 0:
        widget_id = list_widget_text_id(list, column, slot);
        gui_element_set_colour_by_id(widget_id, list->unk_8C);
        break;
    case 1:
        widget_id = list_widget_text_id(list, column, slot);
        gui_element_set_colour_by_id(widget_id, list->unk_90);
        break;
    case 2:
        widget_id = list_widget_text_id(list, column, slot);
        gui_element_set_colour_by_id(widget_id, list->unk_94);
        break;
    case 3:
        widget_id = list_widget_text_id(list, column, slot);
        gui_element_set_colour_by_id(widget_id, list->unk_98);
        break;
    case 4:
        widget_id = list_widget_text_id(list, column, slot);
        gui_element_set_colour_by_id(widget_id, list->unk_90);
        break;
    }
}
/* localdecomp:end func_003BAFA0 */

/* localdecomp:start func_003BB090 */
extern s32 gui_element_set_flags_by_id();
extern s32 gui_element_set_text_by_id();
extern void list_widget_clamp_top_row(s32 *);
/* Refreshes the cell widgets after scrolling: each column's slots get the text and color of the
   rows from one above the top row to one below the last visible, and slots with no row are
   hidden. */
void list_widget_refresh_cells(void *list) {
    ListWidgetRefreshView *menu = list;
    s32 column;
    s32 row;
    s32 rows_left;
    s32 slot;
    s32 t;
    list_widget_clamp_top_row((s32 *)menu);
    for (column = 0; column < menu->unk_14; column++) {
        {
            row = menu->row;
            t = row - 1;
            rows_left = menu->rows_left;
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
                    if (row >= 0 && row < menu->unk_0C) {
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
            if (row != menu->unk_0C) {
                gui_element_set_flags_by_id(list_widget_text_id(menu, column, slot), 1, 1);
                if (row >= menu->unk_0C) row--;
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
