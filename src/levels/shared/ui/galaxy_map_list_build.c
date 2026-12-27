#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/galaxy_map_list_build.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

typedef struct ImageLoaderObject ImageLoaderObject;

/* declared by functions of L01_004838A0.c, which this file was cut from */
extern s32 text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern int libc_sprintf(char *, char *, ...);
extern s32 list_widget_get(s32);

/* localdecomp:start func_L01_0048AAE8 */
extern void *mem_set(void *, s32, s32);
extern s32 galaxy_map_entry_count;
extern s32 galaxy_map_level_list[];
extern s32 galaxy_map_level_name_texts[];
extern struct GalaxyMapEntries galaxy_map_entries[];
extern struct LevelNameTextTable level_name_text_table[];
extern char galaxy_map_text_format[];
extern f32 galaxy_map_list_center_x;
extern f32 D_L01_001D8B30;
extern f32 D_L01_001D8B34;
extern f32 D_L01_001D8B38;
extern f32 D_L01_001D8B3C;
__asm__(".extern D_L01_001D8A3C, 4");
__asm__(".extern D_L01_001D8B2C, 4");
__asm__(".extern D_L01_001D8B30, 4");
__asm__(".extern D_L01_001D8B34, 4");
__asm__(".extern D_L01_001D8B38, 4");
__asm__(".extern D_L01_001D8B3C, 4");
extern s32 pause_menu_list_buffer_size(void);
extern s32 save_screen_text_buffer(s32);
extern void galaxy_map_travel(s32, s32);
extern void list_widget_setup(s32, void *);
extern void list_widget_set_highlight(s32, f32, f32, f32, f32, f32, s32);
extern void list_widget_set_rect(s32, f32, f32, f32, f32);
extern void list_widget_set_panel_style(s32, s32, f32, f32, f32);
extern void list_widget_set_column_font(s32, s32, s32);
extern void list_widget_set_row_state(s32, s32, s32);
extern char *list_widget_cell(s32, s32, s32);

static __inline__ s32 name_0048AAE8(s32 t) {
    if (t == 1 || t == 2 || t == 4 || t == 8 || t == 27 || t == 28 || t == 9 || t == 29 ||
        t == 5 || t == 13 || t == 23 || t == 10 || t == 18 || t == 14) {
        return t > 0 ? level_name_text_table[t % 60].unk_04 : level_name_text_table[1].unk_04;
    }
    return t > 0 ? level_name_text_table[t % 60].text : level_name_text_table[1].text;
}

/* Fills the planet table `galaxy_map_entries` from the levels listed in `galaxy_map_level_list`, leaving some level
   numbers out, then sets up the list widget and writes each entry's name into it. */
void galaxy_map_list_build(void) {
    ListWidgetDesc layout;
    s32 i = 0;
    s32 available = 1;
    s32 count;
    s32 level;

    galaxy_map_entry_count = 0;
    mem_set(galaxy_map_entries, 0x14A0, 0); /* size and fill value swapped, as in retail */
    for (; i < 60; i++) {
        level = galaxy_map_level_list[i];
        if (level == 0) {
            continue;
        }
        if (level == 1 || level == 28 || level == 27 || level == 6 || level == 29 || level == 23 || level == 26) {
            continue;
        }
        if (level == 20) {
            continue;
        }
        if (galaxy_map_entry_count < 0 && level >= 2) {
            galaxy_map_entry_count = 0;
        }
        count = galaxy_map_entry_count;
        galaxy_map_entry_count = count + 1;
        galaxy_map_entries[count].id = galaxy_map_level_list[i];
        *(s32 *)&galaxy_map_entries[count].name = galaxy_map_level_name_texts[galaxy_map_level_list[i] - 1];
        galaxy_map_entries[count].unk_AC = galaxy_map_travel;
        galaxy_map_entries[count].flag = available != 0;
    }
    layout.buffer_size = pause_menu_list_buffer_size() - 0x800;
    layout.cell_buffer = save_screen_text_buffer(1);
    layout.parent_id = 20;
    layout.row_count = galaxy_map_entry_count;
    layout.visible_rows = galaxy_map_entry_count < 8 ? galaxy_map_entry_count : 7;
    layout.column_count = 1;
    layout.text_scale = 1.0f;
    layout.list_width = 0.385096014f;
    layout.row_spacing = 0.0553999990f;
    layout.column_x[0] = galaxy_map_list_center_x;
    layout.column_x[1] = 1.0f;
    layout.column_x[2] = 1.0f;
    layout.column_x[3] = 1.0f;
    layout.unk_34[0] = D_L01_001D8B34 - (D_L01_001D8B3C + D_L01_001D8B3C);
    layout.unk_34[1] = 0;
    layout.unk_34[2] = 0;
    layout.unk_34[3] = 0;
    layout.unk_44[0] = 0;
    layout.unk_44[1] = 0;
    layout.unk_44[2] = 0;
    layout.unk_44[3] = 0;
    list_widget_setup(list_widget_get(0), &layout);
    list_widget_set_highlight(list_widget_get(0), galaxy_map_list_center_x, layout.unk_34[0], 0.0450000018f, 0.0425000004f, 0.349999994f, 0);
    list_widget_set_rect(list_widget_get(0), galaxy_map_list_center_x, D_L01_001D8B30, D_L01_001D8B34 - 0.008f, D_L01_001D8B38 - 0.01f);
    list_widget_set_panel_style(list_widget_get(0), 1, 0.0265f, 0.00666f, 0.03f);
    list_widget_set_column_font(list_widget_get(0), 0, 1);
    for (i = 0; i < galaxy_map_entry_count; i++) {
        list_widget_set_row_state(list_widget_get(0), i, 0);
        libc_sprintf(list_widget_cell(list_widget_get(0), 0, i), galaxy_map_text_format,
                      text_get(name_0048AAE8(galaxy_map_entries[i].id)));
    }
}
/* localdecomp:end func_L01_0048AAE8 */
