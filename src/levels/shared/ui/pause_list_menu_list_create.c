#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"


/* declared by functions of L01_00492C80.c, which this file was cut from */
extern struct PauseListMenuRows pause_list_menu_rows[];
extern s32 list_widget_get(s32);

/* localdecomp:start func_L01_004931E0 */
extern f32 pause_list_menu_top_y;
extern f32 pause_list_menu_row_spacing;
__asm__(".extern D_L01_001D8E80, 4");
__asm__(".extern D_L01_001D8E84, 4");
extern char pause_list_menu_label_format[];
extern struct Hero hero;
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 level_visited[] __attribute__((section(".sdata")));
extern s32 pause_menu_list_buffer_size(void);
extern s32 save_screen_text_buffer(s32);
extern void list_widget_setup(s32, ListWidgetDesc *);
extern void list_widget_set_highlight_with_offset(s32, f32, f32, f32, f32, f32, f32, s32);
extern void list_widget_set_rect(s32, f32, f32, f32, f32);
extern void list_widget_set_panel_style(s32, s32, f32, f32, f32);
extern s32 challenge_mode_active(void);
extern void list_widget_set_row_state(s32, s32, s32);
extern char *text_get(s32);
extern char *list_widget_cell(s32, s32, s32);
extern s32 libc_sprintf(char *, char *, ...);

/* Sets up the `pause_list_menu_rows` menu's list and writes its rows. Row text 0x526 shows a replacement
   text outside challenge mode and is disabled on two levels until a flag is set; row 0x139E is
   disabled while hero +0x25E4 is nonzero. */
void pause_list_menu_list_create(void) {
    ListWidgetDesc desc;
    s32 row_count;
    s32 cell_row;
    s32 j;

    cell_row = 0;
    for (row_count = 0; pause_list_menu_rows[row_count].unk_00 > 0; row_count++)
        ;
    desc.buffer_size = pause_menu_list_buffer_size();
    desc.cell_buffer = save_screen_text_buffer(0);
    desc.parent_id = 0x14;
    desc.row_count = 4;
    desc.visible_rows = 4;
    desc.column_count = 1;
    desc.text_scale = 1.0f;
    desc.list_width = pause_list_menu_top_y;
    desc.row_spacing = pause_list_menu_row_spacing;
    desc.column_x[0] = 0.5f;
    desc.column_x[1] = 1.0f;
    desc.column_x[2] = 1.0f;
    desc.column_x[3] = 1.0f;
    desc.unk_34[0] = 0.79520601f;
    desc.unk_34[1] = 0.0f;
    desc.unk_34[2] = 0.0f;
    desc.unk_34[3] = 0.0f;
    desc.unk_44[0] = 0.0f;
    desc.unk_44[1] = 0.0f;
    desc.unk_44[2] = 0.0f;
    desc.unk_44[3] = 0.0f;
    list_widget_setup(list_widget_get(0), &desc);
    list_widget_set_highlight_with_offset(list_widget_get(0), 0.500369012f, 0.816536009f, 0.0649999976f, 0.00824999996f, 0.0425000004f, 0.349999994f, 0);
    list_widget_set_rect(list_widget_get(0), 0.500369012f, 0.698702991f, 0.816536009f, 0.304706007f);
    list_widget_set_panel_style(list_widget_get(0), 1, 0.0329999998f, 0.00665999996f, 0.0299999993f);
    for (j = 0; j < row_count; j++) {
        if (pause_list_menu_rows[j].unk_00 == 0x526 && !challenge_mode_active()) {
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, cell_row), pause_list_menu_label_format, text_get(0x16F));
            list_widget_set_row_state(list_widget_get(0), cell_row, 1);
        } else {
            pause_list_menu_rows[j].unk_04 = 1;
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, cell_row), pause_list_menu_label_format, text_get(pause_list_menu_rows[j].unk_00));
            if (pause_list_menu_rows[j].unk_00 == 0x526) {
                if ((level_current == 0x17 && level_visited[13] == 0) || (level_current == 0x1B && level_visited[28] == 0)) {
                    pause_list_menu_rows[j].unk_04 = 0;
                    list_widget_set_row_state(list_widget_get(0), cell_row, 1);
                }
            }
        }
        if (pause_list_menu_rows[j].unk_00 == 0x139E && (hero.body_kind != 0 ASIA_ONLY(|| level_current == 0x18))) {
            pause_list_menu_rows[j].unk_04 = 0;
            list_widget_set_row_state(list_widget_get(0), cell_row, 1);
        }
        cell_row++;
    }
}
/* localdecomp:end func_L01_004931E0 */
