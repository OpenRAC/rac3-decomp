#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/globals_camera.h"
#include "structs/camera_types.h"
#include "structs/ui_types.h"


/* localdecomp:start func_L01_0049A348 */
extern s32 camera_help_entry_count;
__asm__(".extern D_L01_001D92EC, 4");
extern struct CameraHelpEntries *camera_help_entries;
__asm__(".extern D_L01_001D92E8, 4");
extern char camera_help_label_format[];
extern s32 pause_menu_list_buffer_size(void);
extern s32 save_screen_text_buffer(s32);
extern s32 *list_widget_get(s32);
extern s32 list_widget_setup();
extern void list_widget_set_highlight(void *, f32, f32, f32, f32, f32, s32);
extern void list_widget_set_rect(void *, f32, f32, f32, f32);
extern void list_widget_set_panel_style(void *, s32, f32, f32, f32);
extern s32 list_widget_cell(void *, s32, s32);
extern s32 text_get(s32);
extern s32 libc_sprintf(char *, char *, char *);

/* Sets up the list widget for the camera-dependent help list: one row per table entry, at most
   six visible, with each entry's name. */
void camera_help_list_create(void) {
    ListWidgetDesc desc;
    s32 row = 0;
    desc.buffer_size = pause_menu_list_buffer_size();
    desc.cell_buffer = save_screen_text_buffer(0);
    desc.parent_id = 0x14;
    desc.row_count = camera_help_entry_count;
    desc.visible_rows = camera_help_entry_count < 7 ? camera_help_entry_count : 6;
    desc.column_count = 1;
    desc.text_scale = 1.0f;
    desc.list_width = 0.563596f;
    desc.row_spacing = 0.054f;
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
    list_widget_set_rect(list_widget_get(0), 0.500369f, 0.700703f, 0.816536f, 0.312706f);
    list_widget_set_panel_style(list_widget_get(0), 1, 0.0265f, 0.00666f, 0.03f);
    for (; row < camera_help_entry_count; row++) {
        libc_sprintf((char *)list_widget_cell(list_widget_get(0), 0, row), camera_help_label_format, (char *)text_get(camera_help_entries[row].unk_00));
    }
}
/* localdecomp:end func_L01_0049A348 */
