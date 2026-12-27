#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/ui_types.h"

extern struct Pad *hero_pad[] __attribute__((section(".sdata")));

/* declared by functions of L01_0049BE80.c, which this file was cut from */
extern struct UnlockMenuEntries unlock_menu_entries[];
extern s32 *list_widget_get(s32);
extern s32 text_get(s32);

/* localdecomp:start func_L01_0049C338 */
extern s32 unlock_menu_has_locked_row;
__asm__(".extern D_L01_001D9400, 4");
extern char unlock_menu_label_format[];
extern s32 pause_menu_list_buffer_size(void);
extern s32 save_screen_text_buffer(s32);
extern void list_widget_setup(void *, ListWidgetDesc *);
extern void list_widget_set_highlight(void *, f32, f32, f32, f32, f32, s32);
extern void list_widget_set_rect(void *, f32, f32, f32, f32);
extern void list_widget_set_panel_style(void *, s32, f32, f32, f32);
extern void list_widget_set_row_state(void *, s32, s32);
extern s32 list_widget_cell(void *, s32, s32);
extern void libc_sprintf(s32, char *, s32);
extern void list_widget_select_row(s32 *, s32);

/* Sets up the list widget of the unlockable-entries menu: one row per entry, with locked ones
   greyed and named by string 0x1C8. If any is locked, row 1 is selected. */
void unlock_menu_list_create(void) {
    ListWidgetDesc desc;
    s32 entry_count;
    s32 row;
    f32 list_width;

    for (entry_count = 0; unlock_menu_entries[entry_count].title_text > 0; entry_count++) {
    }
    list_width = 0.699119985f;
    desc.buffer_size = pause_menu_list_buffer_size();
    desc.cell_buffer = save_screen_text_buffer(0);
    desc.parent_id = 0x14;
    desc.row_count = entry_count;
    desc.visible_rows = entry_count < 6 ? entry_count : 5;
    desc.column_count = 1;
    desc.text_scale = 1.0f;
    desc.list_width = list_width;
    desc.row_spacing = 0.0635600016f;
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
    list_widget_set_highlight(list_widget_get(0), 0.5f, 0.816536009f, 0.0450000018f, 0.0425000004f, 0.349999994f, 0);
    list_widget_set_rect(list_widget_get(0), 0.500369012f, 0.764262974f, 0.816536009f, 0.185586005f);
    list_widget_set_panel_style(list_widget_get(0), 1, 0.0329999998f, 0.00665999996f, 0.0299999993f);
    unlock_menu_has_locked_row = 0;
    for (row = 0; row < entry_count; row++) {
        if (unlock_menu_entries[row].unlocked) {
            list_widget_set_row_state(list_widget_get(0), row, 0);
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, row), unlock_menu_label_format, text_get(unlock_menu_entries[row].title_text));
        } else {
            unlock_menu_has_locked_row = 1;
            list_widget_set_row_state(list_widget_get(0), row, 1);
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, row), unlock_menu_label_format, text_get(0x1C8));
        }
    }
    if (unlock_menu_has_locked_row) {
        list_widget_select_row(list_widget_get(0), 1);
    }
}
/* localdecomp:end func_L01_0049C338 */
