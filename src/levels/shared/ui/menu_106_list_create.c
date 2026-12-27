#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/menu_106_list_create.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"


/* declared by functions of L01_004A1910.c, which this file was cut from */
extern struct Menu106Rows menu_106_rows[];
extern s32 *list_widget_get(s32);
extern s32 text_get(s32);

/* localdecomp:start func_L01_004A1F78 */
extern char menu_106_label_format[];
extern s32 pause_menu_list_buffer_size(void);
extern s32 save_screen_text_buffer(s32);
extern s32 list_widget_setup();
extern void list_widget_set_highlight(void *, f32, f32, f32, f32, f32, s32);
extern void list_widget_set_rect(void *, f32, f32, f32, f32);
extern void list_widget_set_panel_style(void *, s32, f32, f32, f32);
extern void list_widget_set_row_state(void *, s32, s32);
extern s32 list_widget_cell(void *, s32, s32);
extern void libc_sprintf();

/* Creates the list widget of the menu titled with text 0x106 with a line per table row; locked
   rows are disabled and show text 0x1C8. */
void menu_106_list_create(void) {
    OptionsListDesc desc;
    s32 row_count;
    s32 row;

    for (row_count = 0; menu_106_rows[row_count].state > 0; row_count++);
    desc.buffer_size = pause_menu_list_buffer_size();
    desc.cell_buffer = save_screen_text_buffer(0);
    desc.parent_id = 0x14;
    desc.row_count = row_count;
    desc.visible_rows = row_count < 6 ? row_count : 5;
    desc.column_count = 1;
    desc.text_scale = 1.0f;
    desc.row_spacing = 0.09534f;
    desc.top_y = 0.722955f;
    desc.column_x[0] = 0.5f;
    desc.column_x[1] = 1.0f;
    desc.column_x[2] = 1.0f;
    desc.column_x[3] = 1.0f;
    desc.unk_34[0] = 0.795206f;
    desc.unk_34[1] = 0.0f;
    desc.unk_34[2] = 0.0f;
    desc.unk_34[3] = 0.0f;
    desc.unk_44[0] = 0.0f;
    desc.unk_44[1] = 0.0f;
    desc.unk_44[2] = 0.0f;
    desc.unk_44[3] = 0.0f;
    list_widget_setup(list_widget_get(0), &desc);
    list_widget_set_highlight(list_widget_get(0), 0.5f, 0.816536f, 0.045f, 0.0425f, 0.35f, 0);
    list_widget_set_rect(list_widget_get(0), 0.500369f, 0.764263f, 0.816536f, 0.165586f);
    list_widget_set_panel_style(list_widget_get(0), 1, 0.04767f, 0.00666f, 0.03f);
    for (row = 0; row < row_count; row++) {
        if (menu_106_rows[row].enabled) {
            list_widget_set_row_state(list_widget_get(0), row, 0);
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, row), menu_106_label_format, text_get(menu_106_rows[row].state));
        } else {
            list_widget_set_row_state(list_widget_get(0), row, 1);
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, row), menu_106_label_format, text_get(0x1C8));
        }
    }
}
/* localdecomp:end func_L01_004A1F78 */
