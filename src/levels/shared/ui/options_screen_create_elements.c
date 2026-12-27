#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/options_screen_create_elements.h"
#include "structs/ui_types.h"

typedef struct MissionImageLoader MissionImageLoader;

/* declared by functions of L01_0048B738.c, which this file was cut from */
extern s32 save_screen_text_buffer(s32);

/* localdecomp:start func_L01_004903F0 */
extern s32 gui_l01_container_create(s32);
extern void gui_container_set_flags(s32, s32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern void gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern void gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern void gui_text_create_shadowed(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void gui_text_box_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern void gui_element_set_text_scale(s32, f32);
extern void gui_element_set_shadow_offset(s32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern void gui_container_set_flags_l01(s32, s32, s32);
extern void gui_element_set_flags_level(s32, s32, s32);
extern void gui_container_add(s32, s32);
extern s32 text_get(s32);

/* Creates the GUI elements listed in a table ended by a zero id (the options screen's): by type
   a container (0), model (1), sprite (2), outline (3), shadowed text (4) or text box (5). It
   then applies each entry's alignment, hides those with flag 2 and adds each to its parent
   container. Flag 4 means the content is a text number. */
void options_screen_create_elements(PauseMenuElementDef *table) {
    s32 align_x = 3;
    s32 align_y = 3;
    s32 i = 0;
    PauseMenuElementDef *entry;

    while (table[i].element_id != 0) {
        entry = &table[i];
        switch (entry->type) {
        case 0:
            gui_l01_container_create(entry->element_id);
            if (entry->flags & 1) {
                gui_container_set_flags(entry->element_id, 1, 1);
                gui_element_set_position(entry->element_id, entry->x, entry->y);
                gui_element_set_size(entry->element_id, entry->width, entry->height);
            }
            break;
        case 1:
            gui_model_create(entry->element_id, entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 0.0f);
            break;
        case 2:
            gui_sprite_create(entry->element_id, entry->colour, entry->x, entry->y, entry->width, entry->height, entry->content);
            break;
        case 3:
            gui_outline_create(entry->element_id, entry->colour, entry->x, entry->y, entry->width, entry->height, entry->thickness, entry->thickness);
            break;
        case 4:
            gui_text_create_shadowed(entry->element_id, (entry->flags & 4) ? text_get(entry->content) : entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 0.005f, 0.005f);
            break;
        case 5:
            gui_text_box_create(entry->element_id, (entry->flags & 4) ? text_get(entry->content) : entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 1.0f);
            gui_element_set_text_scale(entry->element_id, entry->thickness);
            gui_element_set_shadow_offset(entry->element_id, entry->thickness * 0.005f, entry->thickness * 0.005f);
            gui_element_set_flags(entry->element_id, 0x40, 1);
            if (entry->flags & 8) gui_container_set_flags_l01(entry->element_id, 1, 1);
            break;
        }
        /* The two alignments are not reset between entries, so an axis with no bit set keeps the
           previous value. */
        if (entry->align != 0) {
            if (entry->align & 1) align_x = 1;
            else if (entry->align & 2) align_x = 2;
            if (entry->align & 8) align_y = 1;
            else if (entry->align & 0x10) align_y = 2;
            gui_element_set_flags_level(entry->element_id, align_x, align_y);
        }
        if (entry->flags & 2) gui_element_set_flags(entry->element_id, 1, 0);
        if (entry->parent_id != 0) gui_container_add(entry->parent_id, entry->element_id);
        i++;
    }
}
/* localdecomp:end func_L01_004903F0 */

/* localdecomp:start func_L01_004906D0 */
extern s32 options_screen_row_count;
extern f32 options_screen_menu_top_y;
extern f32 D_L01_001D8D80;
extern f32 options_screen_row_spacing;
extern f32 options_screen_list_left_x;
extern f32 options_screen_list_right_x;
extern f32 options_screen_label_column_width;
__asm__(".extern D_L01_001D8D60, 4");
__asm__(".extern D_L01_001D8D7C, 4");
__asm__(".extern D_L01_001D8D80, 4");
__asm__(".extern D_L01_001D8D84, 4");
__asm__(".extern D_L01_001D8D88, 4");
__asm__(".extern D_L01_001D8D8C, 4");
__asm__(".extern D_L01_001D8D90, 4");
extern s32 pause_menu_list_buffer_size(void);
extern s32 *list_widget_get(s32);
extern void list_widget_setup(s32 *, void *);
extern void list_widget_set_highlight(s32 *, s32, f32, f32, f32, f32, f32);
extern void list_widget_set_rect(s32 *, f32, f32, f32, f32);
extern void list_widget_set_panel_style(s32 *, s32, f32, f32, f32);
extern void list_widget_set_column_alignment(s32 *, s32, s32, s32);
extern void options_screen_refresh_rows(void);

/* Sets up the options screen's list of seven rows from a descriptor, with its highlight,
   rectangle, panel style and column alignment, then fills the rows. */
void options_screen_setup_list(void) {
    OptionsScreenCreateElementsOptionsListDesc desc;
    s32 visible_rows;
    s32 row_count;

    visible_rows = 7;
    options_screen_row_count = visible_rows;
    desc.unk_00 = pause_menu_list_buffer_size();
    desc.unk_04 = save_screen_text_buffer(0);
    row_count = options_screen_row_count;
    visible_rows = row_count < 9 ? row_count : 8;
    desc.unk_18 = 1.0f;
    desc.unk_1C = options_screen_menu_top_y;
    desc.unk_08 = 0x14;
    options_screen_row_spacing = (f32)(row_count + 1) * 0.0532f / (f32)row_count;
    desc.unk_20 = options_screen_row_spacing;
    desc.unk_24 = options_screen_list_left_x;
    desc.unk_28 = options_screen_list_right_x;
    desc.unk_2C = 1.0f;
    desc.unk_30 = 1.0f;
    desc.unk_34 = options_screen_label_column_width;
    desc.visible_rows = visible_rows;
    desc.unk_14 = 2;
    desc.row_count = row_count;
    desc.unk_38 = desc.unk_28 - desc.unk_24 - desc.unk_34;
    desc.unk_3C = 0;
    desc.unk_40 = 0;
    desc.unk_44 = 0;
    desc.unk_48 = 0;
    desc.unk_4C = 0;
    desc.unk_50 = 0;
    list_widget_setup(list_widget_get(0), &desc);
    list_widget_set_highlight(list_widget_get(0), 0, 0.5f, 0.817342f, 0.045f, 0.0425f, 0.35f);
    list_widget_set_rect(list_widget_get(0), 0.5f, 0.632204f, 0.817342f, 0.439128f);
    list_widget_set_panel_style(list_widget_get(0), 1, D_L01_001D8D80, 0.00666f, 0.03f);
    list_widget_set_column_alignment(list_widget_get(0), 0, 1, 3);
    list_widget_set_column_alignment(list_widget_get(0), 1, 2, 3);
    options_screen_refresh_rows();
}
/* localdecomp:end func_L01_004906D0 */
