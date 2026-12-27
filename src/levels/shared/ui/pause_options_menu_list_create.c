#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_options_menu_list_create.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"


/* declared by functions of L01_00491A30.c, which this file was cut from */
extern s32 list_widget_get(s32);

/* localdecomp:start func_L01_00492140 */
extern struct PauseOptionsRows pause_options_rows[];
extern s32 D_L01_001D8E08;
extern s32 D_L01_001D8E0C;
extern s32 D_L01_001D8E10;
extern s32 D_L01_001D8E14;
__asm__(".extern D_L01_001D8E08, 4");
__asm__(".extern D_L01_001D8E0C, 4");
__asm__(".extern D_L01_001D8E10, 4");
__asm__(".extern D_L01_001D8E14, 4");
extern f32 pause_options_menu_top_y;
extern f32 pause_options_menu_row_spacing;
__asm__(".extern D_L01_001D8E3C, 4");
__asm__(".extern D_L01_001D8E40, 4");
extern s32 level_current;
extern char pause_options_menu_label_format[];
extern s32 pause_menu_list_buffer_size(void);
extern s32 save_screen_text_buffer(s32);
extern void list_widget_setup(s32, ListWidgetDesc *);
extern void list_widget_set_highlight(s32, s32, f32, f32, f32, f32, f32);
extern void list_widget_set_rect(s32, f32, f32, f32, f32);
extern void list_widget_set_panel_style(s32, s32, f32, f32, f32);
extern char *list_widget_cell(s32, s32, s32);
extern s32 text_get(s32);
extern int libc_sprintf(char *, char *, ...);
extern void list_widget_set_row_state(s32, s32, s32);

/* layout as frontbin's `options_build_list` (same menu setup) */
void pause_options_menu_list_create(void) {
    ListWidgetDesc desc;
    s32 row_count = 0;
    s32 cell_row = 0;
    s32 j;
    s32 hidden;
    f32 center_x;
    f32 width;

    D_L01_001D8E10 = -1;
    D_L01_001D8E14 = -1;
    D_L01_001D8E08 = -1;
    D_L01_001D8E0C = -1;
    while (pause_options_rows[row_count].state > 0) {
        switch (pause_options_rows[row_count].state) {
        case 0x507: D_L01_001D8E10 = row_count; break;
        case 0x18D: D_L01_001D8E14 = row_count; break;
        case 0x18E: D_L01_001D8E08 = row_count; break;
        case 0x148: D_L01_001D8E0C = row_count; break;
        }
        row_count++;
    }
    if (level_current == 0x18) {
        pause_options_rows[0].unk_04 = 0;
    } else {
        pause_options_rows[0].unk_04 = 1;
    }
    center_x = 0.500369f;
    width = 0.816536f;
    desc.buffer_size = pause_menu_list_buffer_size();
    desc.cell_buffer = save_screen_text_buffer(0);
    desc.parent_id = 0x14;
    desc.row_count = row_count;
    desc.visible_rows = row_count < 7 ? row_count : 6;
    desc.column_count = 1;
    desc.text_scale = 1.0f;
    desc.list_width = pause_options_menu_top_y;
    desc.row_spacing = pause_options_menu_row_spacing;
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
    list_widget_set_highlight(list_widget_get(0), 0, center_x, width, 0.045f, 0.0425f, 0.35f);
    list_widget_set_rect(list_widget_get(0), center_x, 0.698703f, width, 0.314706f);
    list_widget_set_panel_style(list_widget_get(0), 1, 0.033f, 0.00666f, 0.03f);
    for (j = 0; j < row_count; j++) {
        libc_sprintf(list_widget_cell(list_widget_get(0), 0, cell_row++), pause_options_menu_label_format, text_get(pause_options_rows[j].state));
        hidden = !pause_options_rows[j].unk_04;
        list_widget_set_row_state(list_widget_get(0), j, hidden);
    }
}
/* localdecomp:end func_L01_00492140 */
